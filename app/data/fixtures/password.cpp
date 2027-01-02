// Writes password.txt: what the original's core_cloud_password.cpp answers.
//   tools/original td_mtproto,td_scheme,core/core_cloud_password.cpp app/data/fixtures/password.cpp > app/data/fixtures/password.txt
// "random SEED COUNT" at the end makes COUNT random cases instead.
#include "../../../pkg/mtp/fixtures/original.h"
#include "core/core_cloud_password.h"
#include "base/openssl_help.h"
#include "mtproto/mtproto_dh_utils.h"

using namespace openssl;

namespace {

const auto kGood = std::string(
	"c71caeb9c6b1c9048e6c522f70f13f73980d40238e3e21c14934d037563d930f"
	"48198a0aa7c14058229493d22530f4dbfa336f6e0ac925139543aed44cce7c37"
	"20fd51f69458705ac68cd4fe6b6b13abdc9746512969328454f18faf8c595f64"
	"2477fe96bb2a941d5bcd1d4ac8cc49880708fa9b378e3c4f3a9060bee67cf9a4"
	"a4a695811051907e162753b56b0f6b410dba74d8a84b2a14b3144e0ef1284754"
	"fd17ed950d5965b4b9dd46582db1178d169c6bc465b0d6ff9ca3928fef5b9ae4"
	"e418fc15e83ebea0f87fa9ff5eed70050ded2849f47bf959d956850ce929851f"
	"0d8115f635b105ee2e4e15d04b2454bf6f4fadf034b10403119cd8e3b92fcc5b");

bytes::vector FromHex(const std::string &hex) {
	const auto data = QByteArray::fromHex(QByteArray::fromStdString(hex));
	return bytes::make_vector(bytes::make_span(data));
}

bytes::vector Plain(int size, uint32 seed) {
	const auto data = Generate(size, seed);
	return bytes::make_vector(bytes::make_span(data));
}

bytes::vector Text(const std::string &text) {
	return bytes::make_vector(bytes::make_span(text.data(), text.size()));
}

template <typename Data>
std::string H(const Data &data) {
	return Hex(gsl::make_span(reinterpret_cast<const uchar*>(data.data()), data.size()));
}

struct Case {
	Core::CloudPasswordAlgoModPow algo;
	bytes::vector B;
	bytes::vector password;
	uint64 state = 0;
	std::vector<Bytes> first;
};

// "check" STATE FIRST SALT1 SALT2 G P B PASSWORD = A M1 DRAWS
void Check(const Case &c) {
	auto first = std::string();
	for (const auto &one : c.first) {
		first += (first.empty() ? "" : ",") + Hex(one);
	}
	printf("check %llu %s %s %s %d %s %s %s", c.state, first.empty() ? "-" : first.c_str(),
		H(c.algo.salt1).c_str(), H(c.algo.salt2).c_str(), c.algo.g, H(c.algo.p).c_str(), H(c.B).c_str(), H(c.password).c_str());
	auto request = Core::CloudPasswordCheckRequest{ 77, c.B, c.algo };
	const auto hash = Core::ComputeCloudPasswordHash(c.algo, c.password);
	Random = Script{ .state = c.state, .first = { c.first.begin(), c.first.end() } };
	const auto result = Core::ComputeCloudPasswordCheck(request, hash);
	if (!result) {
		printf(" - - 0\n");
		return;
	}
	const auto &data = result.result.c_inputCheckPasswordSRP();
	Expects(data.vsrp_id().v == 77);
	printf(" %s %s %d\n", H(data.vA().v).c_str(), H(data.vM1().v).c_str(), Random.draws);
}

// "make" STATE SALT1 SALT2 G P PASSWORD = SALT1 HASH
void Make(const Case &c) {
	printf("make %llu %s %s %d %s %s", c.state, H(c.algo.salt1).c_str(), H(c.algo.salt2).c_str(), c.algo.g, H(c.algo.p).c_str(), H(c.password).c_str());
	Random = Script{ .state = c.state };
	const auto algo = Core::ValidateNewCloudPasswordAlgo(Core::CloudPasswordAlgo(c.algo));
	const auto salt = v::get<Core::CloudPasswordAlgoModPow>(algo).salt1;
	const auto digest = Core::ComputeCloudPasswordDigest(algo, c.password);
	printf(" %s %s\n", H(salt).c_str(), H(digest.modpow).c_str());
}

// B for which g_b is `rest`.
bytes::vector Around(const Case &c, unsigned int rest) {
	const auto p = BigNum(c.algo.p);
	auto g = bytes::vector(256);
	g[255] = bytes::type(c.algo.g);
	const auto k = BigNum(Sha256(c.algo.p, g));
	const auto x = BigNum(Core::ComputeCloudPasswordHash(c.algo, c.password));
	const auto context = Context();
	const auto kg_x = BigNum::ModMul(k, BigNum::ModExp(BigNum(c.algo.g), x, p, context), p, context);
	return BigNum::ModSub(kg_x, BigNum::ModSub(BigNum(0u), BigNum(rest), p, context), p, context).getBytes();
}

Case Usual(uint32 seed) {
	return {
		.algo = { Plain(8 + 32, seed), Plain(16, seed + 1), 3, FromHex(kGood) },
		.B = bytes::vector(256),
		.password = Text("correct horse"),
		.state = seed,
	};
}

void Chosen() {
	const auto p = BigNum(FromHex(kGood));
	const auto below = [&](unsigned int by) { return BigNum::Sub(p, BigNum(by)).getBytes(); };
	auto c = Usual(5);
	c.B = Plain(256, 9);
	c.B[0] = bytes::type(0x55);
	Check(c);
	for (const auto g : { 1, 2, 4, 5, 6, 7, 8 }) {
		auto x = c;
		x.algo.g = g;
		Check(x);
		Make(x);
	}
	for (const auto &text : { "", " ", "\xd0\xbf\xd0\xb0\xd1\x80\xd0\xbe\xd0\xbb\xd1\x8c", "\xf0\x9f\x94\x91\xf0\x9f\x94\x91" }) {
		auto x = c;
		x.password = Text(text);
		Check(x);
		Make(x);
	}
	auto salts = c;
	salts.algo.salt1 = salts.algo.salt2 = {};
	Check(salts);
	Make(salts);
	for (const auto &B : { bytes::vector(), bytes::vector(256), Plain(1, 3), Plain(255, 3), below(0), below(1), below(2), bytes::vector(256, bytes::type(0xff)) }) {
		auto x = c;
		x.B = B;
		Check(x);
	}
	for (const auto rest : { 0u, 1u, 77u }) {
		auto x = c;
		x.B = Around(c, rest);
		Check(x);
	}
	// Powers that give a bad A are drawn again.
	auto again = c;
	auto one = Bytes(256), two = Bytes(256);
	one[255] = 1;
	two[254] = 4;
	again.first = { Bytes(256), one, two };
	Check(again);
	auto prime = c;
	prime.algo.p[255] = bytes::type(0x5d);
	Check(prime);
	Make(prime);
	prime.algo.p = bytes::vector(c.algo.p.begin(), c.algo.p.begin() + 255);
	Check(prime);
	Make(prime);
}

void Drawn(uint32 seed, int count) {
	auto generator = std::mt19937(seed);
	const auto below = [&](uint32 n) { return int(generator() % n); };
	for (auto i = 0; i != count; ++i) {
		auto c = Case{ .algo = { Plain(below(70), generator()), Plain(below(40), generator()), std::vector{ 3, 4, 5, 7 }[below(4)], FromHex(kGood) } };
		c.password = Plain(below(200), generator());
		for (auto &byte : c.password) {
			byte = bytes::type(32 + int(byte) % 95);
		}
		c.state = generator();
		c.B = Plain(256 - (below(3) ? 0 : below(20)), generator());
		if (below(2) && c.B.size() == 256) {
			c.B[0] = bytes::type(below(0xc7));
		}
		below(4) ? Check(c) : Make(c);
	}
}

} // namespace

int main(int argc, char *argv[]) {
	ScriptRandom();
	if (argc > 3 && !strcmp(argv[1], "random")) {
		Drawn(atoi(argv[2]), atoi(argv[3]));
	} else {
		Chosen();
	}
}
