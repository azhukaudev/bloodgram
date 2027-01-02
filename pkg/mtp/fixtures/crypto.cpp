// Writes crypto.txt: what the original's own crypto code answers. See tools/original.
#include "original.h"
#include "mtproto/mtproto_dc_options.cpp"
#include "mtproto/mtproto_auth_key.h"
#include "mtproto/mtproto_dh_utils.h"
#include "storage/storage_encryption.h"
#include "base/openssl_help.h"

#include <openssl/bn.h>
#include <openssl/sha.h>

using namespace MTP;

namespace {

constexpr auto kBlock = 16;

const auto kGood = QByteArray::fromHex(
	"c71caeb9c6b1c9048e6c522f70f13f73980d40238e3e21c14934d037563d930f"
	"48198a0aa7c14058229493d22530f4dbfa336f6e0ac925139543aed44cce7c37"
	"20fd51f69458705ac68cd4fe6b6b13abdc9746512969328454f18faf8c595f64"
	"2477fe96bb2a941d5bcd1d4ac8cc49880708fa9b378e3c4f3a9060bee67cf9a4"
	"a4a695811051907e162753b56b0f6b410dba74d8a84b2a14b3144e0ef1284754"
	"fd17ed950d5965b4b9dd46582db1178d169c6bc465b0d6ff9ca3928fef5b9ae4"
	"e418fc15e83ebea0f87fa9ff5eed70050ded2849f47bf959d956850ce929851f"
	"0d8115f635b105ee2e4e15d04b2454bf6f4fadf034b10403119cd8e3b92fcc5b");

Bytes ToBytes(const QByteArray &data) {
	return Bytes(data.begin(), data.end());
}

Bytes ToBytes(const BIGNUM *number) {
	auto result = Bytes(BN_num_bytes(number));
	BN_bn2bin(number, result.data());
	return result;
}

template <typename Data>
bytes::const_span Span(const Data &data) {
	return { reinterpret_cast<const bytes::type*>(data.data()), std::size_t(data.size()) };
}

std::string Digest(const Bytes &data) {
	auto hash = Bytes(SHA256_DIGEST_LENGTH);
	SHA256(data.data(), data.size(), hash.data());
	return Hex(hash);
}

// 2^bits + add.
Bytes Power(int bits, int add = 0) {
	const auto number = BN_new();
	BN_set_bit(number, bits);
	(add < 0) ? BN_sub_word(number, -add) : BN_add_word(number, add);
	return ToBytes(number);
}

Bytes Minus(const Bytes &a, const Bytes &b) {
	const auto result = BN_new();
	BN_sub(result, BN_bin2bn(a.data(), a.size(), nullptr), BN_bin2bn(b.data(), b.size(), nullptr));
	return ToBytes(result);
}

// ige.continuation-state and ige-decrypt.continuation-state. The original's test shows that two calls
// equal one call of OpenSSL.
void Continuation(int first, int second) {
	const auto size = first + second;
	{
		const auto seed = 0x1CE + uint32(first);
		const auto key = Generate(32, seed * 4 + 1);
		const auto iv = Generate(32, seed * 4 + 2);
		const auto plain = Generate(size, seed * 4 + 3);
		auto result = Bytes(size);
		aesIgeEncryptRaw(plain.data(), result.data(), size, key.data(), iv.data());
		printf("ige-parts E %u %d %d %s\n", seed * 4 + 1, first, second, Digest(result).c_str());
	}
	{
		const auto seed = 0xD1CE + uint32(first);
		const auto key = Generate(32, seed);
		const auto iv = Generate(32, seed + 1);
		const auto encrypted = Generate(size, seed + 2);
		auto result = Bytes(size);
		aesIgeDecryptRaw(encrypted.data(), result.data(), size, key.data(), iv.data());
		printf("ige-parts D %u %d %d %s\n", seed, first, second, Digest(result).c_str());
	}
}

Bytes RandomCounter(uint32 seed) {
	return Generate(CTRState::IvecSize, 0xC7 + seed);
}

Bytes LowWordCarryCounter(uchar low) {
	auto result = RandomCounter(0x32);
	result[11] = 0x7E;
	result[12] = result[13] = result[14] = 0xFF;
	result[15] = low;
	return result;
}

Bytes FullCarryCounter(uchar low) {
	auto result = Bytes(CTRState::IvecSize, uchar(0xFF));
	result.back() = low;
	return result;
}

// The storage-ctr.* checks.
void StorageCtr(const Bytes &iv, int offset, const std::vector<int> &sizes, uint32 seed) {
	for (const auto size : sizes) {
		const auto key = Generate(32, seed * 2 + 1);
		auto data = Generate(size, seed * 2 + 2);
		Storage::CtrState(Span(key), Span(iv)).encrypt(
			bytes::make_span(reinterpret_cast<bytes::type*>(data.data()), data.size()),
			offset);
		printf("storage-ctr %s %d %d %u %s\n", Hex(iv).c_str(), offset, size, seed, Digest(data).c_str());
	}
}

void Keys() {
	for (auto seed = 100; seed != 108; ++seed) {
		auto data = AuthKey::Data();
		bytes::copy(data, Span(Generate(256, seed)));
		const auto key = AuthKey(AuthKey::Type::Generated, 2, data);
		auto msgKey = MTPint128();
		bytes::copy(bytes::object_as_span(&msgKey), Span(Generate(16, seed + 50)));
		printf("auth-key %d %llu", seed, static_cast<unsigned long long>(key.keyId()));
		for (const auto send : { true, false }) {
			auto aesKey = MTPint256(), aesIv = MTPint256();
			key.prepareAES(msgKey, aesKey, aesIv, send);
			const auto part = static_cast<const uchar*>(key.partForMsgKey(send));
			printf(" %s %s %s",
				Hex(bytes::object_as_span(&aesKey)).c_str(),
				Hex(bytes::object_as_span(&aesIv)).c_str(),
				Hex(Bytes(part, part + 32)).c_str());
			key.prepareAES_oldmtp(msgKey, aesKey, aesIv, send);
			printf(" %s %s",
				Hex(bytes::object_as_span(&aesKey)).c_str(),
				Hex(bytes::object_as_span(&aesIv)).c_str());
		}
		printf("\n");
	}
}

void Rsa() {
	const auto show = [](const char *name, const details::RSAPublicKey &key) {
		printf("rsa %s %llu %s %s\n", name, static_cast<unsigned long long>(key.fingerprint()),
			Hex(key.getN()).c_str(), Hex(key.getE()).c_str());
	};
	const auto test = details::RSAPublicKey(bytes::make_span(kTestPublicRSAKeys[0], strlen(kTestPublicRSAKeys[0])));
	const auto main = details::RSAPublicKey(bytes::make_span(kPublicRSAKeys[0], strlen(kPublicRSAKeys[0])));
	show("test", test);
	show("main", main);
	auto n = Bytes(3, 0), e = Bytes(5, 0);
	for (const auto byte : main.getN()) n.push_back(uchar(byte));
	for (const auto byte : main.getE()) e.push_back(uchar(byte));
	show("main-with-zeros", details::RSAPublicKey(Span(n), Span(e)));
}

void Prime(const Bytes &prime, int g) {
	printf("prime %s %d %d\n", Hex(prime).c_str(), g, IsPrimeAndGood(Span(prime), g) ? 1 : 0);
}

void Primes() {
	const auto good = ToBytes(kGood);
	const auto modp = ToBytes(BN_get_rfc3526_prime_2048(nullptr));
	const auto ffdhe = [] {
		// RFC 7919, group ffdhe2048.
		return ToBytes(QByteArray::fromHex(
			"ffffffffffffffffadf85458a2bb4a9aafdc5620273d3cf1d8b9c583ce2d3695"
			"a9e13641146433fbcc939dce249b3ef97d2fe363630c75d8f681b202aec4617a"
			"d3df1ed5d5fd65612433f51f5f066ed0856365553ded1af3b557135e7f57c935"
			"984f0c70e0e68b77e2a689daf3efe8721df158a136ade73530acca4f483a797a"
			"bc0ab182b324fb61d108a94bb2c8e3fbb96adab760d7f4681d4f42a3de394df4"
			"ae56ede76372bb190b07a7c8ee0a6d709e02fce1cdf7e2ecc03404cd28342f61"
			"9172fe9ce98583ff8e4f1232eef28183c3fe3b1b4c6fad733bb5fcbc2ec22005"
			"c58ef1837d1683b2c6f34a26c1b2effa886b423861285c97ffffffffffffffff"));
	}();
	for (const auto &prime : { good, modp, ffdhe }) {
		for (auto g = -1; g != 10; ++g) {
			Prime(prime, g);
		}
	}
	auto padded = good;
	padded.insert(padded.begin(), 0);
	Prime(padded, 3);
	Prime(padded, 2);
	auto longer = good;
	longer.insert(longer.begin(), 1);
	Prime(longer, 3);
	auto composite = good;
	composite.back() += 2;
	Prime(composite, 4);
	auto half = BN_bin2bn(good.data(), good.size(), nullptr);
	BN_rshift1(half, half);
	Prime(ToBytes(half), 4); // Prime, but one bit short.
	Prime({}, 4);
	Prime({ 7 }, 4);
	// Prime, but (p - 1) / 2 is not.
	const auto lonely = BN_new();
	BN_generate_prime_ex(lonely, 2048, 0, nullptr, nullptr, nullptr);
	Prime(ToBytes(lonely), 4);
}

void Firsts() {
	const auto good = ToBytes(kGood);
	const auto check = [](const Bytes &modexp, const Bytes &prime) {
		const auto result = IsGoodModExpFirst(openssl::BigNum(Span(modexp)), openssl::BigNum(Span(prime)));
		printf("first %s %s %d\n", Hex(modexp).c_str(), Hex(prime).c_str(), result ? 1 : 0);
	};
	auto padded = Bytes(3, 0);
	const auto middle = Generate(255, 7);
	padded.insert(padded.end(), middle.begin(), middle.end());
	auto over = good;
	over.insert(over.begin(), 1);
	for (const auto &value : std::vector<Bytes>{
		{}, { 0 }, { 1 }, { 2 }, Minus(good, { 1 }), good, Bytes(256, 0xFF), over, padded, middle,
		Power(1983, -1), Power(1983), Power(1984, -1), Power(1984),
		Minus(good, Power(1983, -1)), Minus(good, Power(1983)), Minus(good, Power(1984)),
	}) {
		check(value, good);
	}
	check(middle, {});
	check(middle, middle);
	check(middle, over);
}

void ModExp() {
	const auto good = ToBytes(kGood);
	const auto run = [&](int g, uint32 state, std::deque<Bytes> first = {}) {
		const auto seed = Generate(256, state + 500);
		Random = { .state = state, .first = first };
		const auto result = CreateModExp(g, Span(good), Span(seed));
		printf("create %d %u %d %s %s\n", g, state, Random.draws, Hex(result.randomPower).c_str(), Hex(result.modexp).c_str());
	};
	for (const auto g : { 2, 3, 4, 5, 6, 7 }) {
		run(g, g + 40);
	}
	// A draw equal to the seed gives the power 0 and then g_b = 1, so another draw follows.
	run(3, 60, { Generate(256, 560) });
	run(3, 61, { Generate(256, 561), Generate(256, 561) });
	// Two that are shorter than 256 bytes: a zero in front is not sent.
	for (auto state = uint32(100), found = uint32(0); found != 2; ++state) {
		Random = { .state = state };
		if (CreateModExp(3, Span(good), Span(Generate(256, state + 500))).modexp.size() < 256) {
			run(3, state);
			++found;
		}
	}

	const auto key = [&](const Bytes &first, const Bytes &power) {
		const auto result = CreateAuthKey(Span(first), Span(power), Span(good));
		auto data = AuthKey::Data();
		if (!result.empty()) {
			AuthKey::FillData(data, result);
		}
		printf("agree %s %s %d %s\n", Hex(first).c_str(), Hex(power).c_str(), int(result.size()),
			result.empty() ? "-" : Hex(data).c_str());
		return int(result.size());
	};
	const auto first = Generate(255, 9);
	key(first, Generate(256, 10));
	key({ 5 }, Generate(256, 10));
	key(Minus(good, { 1 }), Generate(256, 10));
	key(good, Generate(256, 10));
	key(first, {});
	// One key that has a zero in front.
	for (auto seed = uint32(11);; ++seed) {
		const auto power = Generate(256, seed);
		if (CreateAuthKey(Span(first), Span(power), Span(good)).size() < 256) {
			key(first, power);
			break;
		}
	}
}

} // namespace

int main() {
	ScriptRandom();
	Continuation(kBlock, kBlock);
	Continuation(64 * kBlock, 3 * kBlock);
	Continuation(67 * kBlock, 130 * kBlock);
	StorageCtr(RandomCounter(20), 0, {
		0, kBlock, 2 * kBlock, 4096 - kBlock, 4096, 4096 + kBlock,
		1023 * kBlock, 1024 * kBlock, 1025 * kBlock,
		2047 * kBlock, 2048 * kBlock, 2049 * kBlock,
		3071 * kBlock, 3072 * kBlock, 3073 * kBlock }, 20);
	StorageCtr(RandomCounter(21), kBlock, { kBlock, 4096 }, 21);
	StorageCtr(RandomCounter(22), 4096, { 65536 + kBlock }, 22);
	StorageCtr(RandomCounter(23), 512 * 1024, { 512 * 1024 }, 23);
	StorageCtr(LowWordCarryCounter(0xF0), 0, { 4096 }, 24);
	StorageCtr(LowWordCarryCounter(0xFF), 8 * kBlock, { 64 * 1024 }, 25);
	StorageCtr(FullCarryCounter(0xF0), 0, { 4096 }, 26);
	StorageCtr(FullCarryCounter(0xFF), 0, { 32 * 1024 }, 27);
	StorageCtr(FullCarryCounter(0xC0), 1024, { kBlock }, 28);
	StorageCtr(RandomCounter(29), 0, { kBlock + 4096 }, 29);
	StorageCtr(RandomCounter(30), 0, { (1024 + 77) * kBlock }, 30);
	StorageCtr(FullCarryCounter(0xF8), 0, { 309 * kBlock }, 31);
	Keys();
	Rsa();
	Primes();
	Firsts();
	ModExp();
}
