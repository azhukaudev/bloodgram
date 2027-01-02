// The server's half of creating a key, for the programs here. Include it after the original's sources.
#pragma once

#include <openssl/pem.h>
#include <openssl/sha.h>

using namespace MTP;
using namespace MTP::details;

namespace {

const auto kGood = QByteArray::fromHex(
	"c71caeb9c6b1c9048e6c522f70f13f73980d40238e3e21c14934d037563d930f"
	"48198a0aa7c14058229493d22530f4dbfa336f6e0ac925139543aed44cce7c37"
	"20fd51f69458705ac68cd4fe6b6b13abdc9746512969328454f18faf8c595f64"
	"2477fe96bb2a941d5bcd1d4ac8cc49880708fa9b378e3c4f3a9060bee67cf9a4"
	"a4a695811051907e162753b56b0f6b410dba74d8a84b2a14b3144e0ef1284754"
	"fd17ed950d5965b4b9dd46582db1178d169c6bc465b0d6ff9ca3928fef5b9ae4"
	"e418fc15e83ebea0f87fa9ff5eed70050ded2849f47bf959d956850ce929851f"
	"0d8115f635b105ee2e4e15d04b2454bf6f4fadf034b10403119cd8e3b92fcc5b");

template <typename Data>
bytes::const_span Span(const Data &data) {
	return { reinterpret_cast<const bytes::type*>(data.data()), std::size_t(data.size()) };
}

QByteArray Some(int size, uint32 seed) {
	const auto data = Generate(size, seed);
	return QByteArray(reinterpret_cast<const char*>(data.data()), data.size());
}

template <typename Data>
QByteArray Array(const Data &data) {
	return QByteArray(reinterpret_cast<const char*>(data.data()), data.size());
}

template <typename Type>
Type Read(const QByteArray &data) {
	auto result = Type();
	memcpy(&result, data.constData(), sizeof(Type));
	return result;
}

// A key made for this file and used nowhere else.
constexpr auto kServerN =
	"b9544ed89986dbd40bf63c7f6b0bd9a24a72132a7a7f433c2d8f552c6d221a78"
	"cec7f5bd0d16697bc896602902ef9a9971e676d62c030722cfee582ccc257bce"
	"e5127ca9b172f6c53d8609edcb94db99c3c7d163ac76568f54a1d699049d07c6"
	"686d61695f529f603d3799ef945793f19935e3780ea2c10b28926ae5834dffee"
	"2abd2228ca7bf7cf8d749601bcfbaa7fa6c443a368f98a11e6fd00ec7506a04c"
	"8ecaa235242ef2346eb06a3d918fb08a9e685d13fb4bd9ca4eeb62bffd7aa6bc"
	"2813135f1a338cf033fb099a0c8d17e7373e692aa67da0e02ee7a4b89769ffde"
	"c165cfbf0695c5cd064362e67862397954a5e3cbf50e6013c9e145f14f1488df";
constexpr auto kServerD =
	"1c8878632caff0a462fb143161dfbf30175a1ccd4b72d07d315e81f48710db16"
	"826f92cbfa79dadfadf048f9c773f04f7393d1f4036eabe8962ed1f083b5b9ac"
	"0ee49bc0dc8b20a71963cb9f8ada6e3cec4195614d2a23058a38287c0293d2a0"
	"9f6f47b21b74f308b4241d551f77a4556c0b39ec40049ac8070513e426251a23"
	"e39f12eb84fae1e7b5932ad51b7eb5458993ecd5dbe20e656c539152a2aa9e85"
	"057b83d6632c1764d57b5f0b14bb59c91d8f1920eb27790d5d01bc1c4835db3d"
	"6ac5d7d2f744b907d937cf8eece33cadee52234a9d5e6c65f2e5b68621253cb1"
	"3c9b8f37171de923affde846aad651aa9993175f6ce933e412a3a328b8946291";

RSA *ServerKey() {
	static const auto result = [] {
		const auto rsa = RSA_new();
		const auto number = [](const char *hex) {
			auto value = (BIGNUM*)nullptr;
			BN_hex2bn(&value, hex);
			return value;
		};
		RSA_set0_key(rsa, number(kServerN), number("10001"), number(kServerD));
		return rsa;
	}();
	return result;
}

uint64 ServerFingerprint = 0;
bool ServerTells = true; // Print the keys.

QByteArray ServerPem() {
	auto pem = BIO_new(BIO_s_mem());
	PEM_write_bio_RSAPublicKey(pem, ServerKey());
	char *text = nullptr;
	const auto length = BIO_get_mem_data(pem, &text);
	const auto result = QByteArray(text, length);
	ServerFingerprint = RSAPublicKey(Span(result)).fingerprint();
	return result;
}

// Makes the key of the server known for one data centre.
void AddServerKey(DcOptions &options, int dc = 2) {
	const auto config = MTP_cdnConfig(MTP_vector<MTPCdnPublicKey>(1, MTP_cdnPublicKey(MTP_int(dc), MTP_string(ServerPem().toStdString()))));
	options.setCDNConfig(config.c_cdnConfig());
}

// `Case` says how this server misbehaves. See connect.cpp for the fields.
template <typename Case>
class KeyServer final {
public:
	explicit KeyServer(const Case &data) : _case(data) {
	}

	QByteArray answer(const QByteArray &body) {
		// OpenSSL draws random bytes to hide the server's private key. They are not the client's.
		const auto guard = gsl::finally([was = Random] { Random = was; });
		const auto type = Read<uint32>(body);
		if (type == mtpc_req_pq || type == mtpc_req_pq_multi) {
			return sendPq(body.mid(4, 16));
		} else if (type == mtpc_req_DH_params) {
			return sendDh(body);
		} else if (type == mtpc_set_client_DH_params) {
			return sendDone(body);
		}
		Unexpected("Request.");
	}

	QByteArray made; // The last key.

private:
	struct Attempt {
		QByteArray nonce, serverNonce, newNonce, aesKey, aesIv, a;
		int retries = 0;
	};

	template <typename Type>
	static QByteArray Write(const Type &data) {
		auto buffer = mtpBuffer();
		tl::boxed<Type>(data).write(buffer); // With the constructor id.
		return QByteArray(reinterpret_cast<const char*>(buffer.constData()), buffer.size() * 4);
	}
	static MTPint128 Int128(const QByteArray &data) {
		return Read<MTPint128>(data);
	}

	QByteArray sendPq(const QByteArray &nonce) {
		_attempt = Attempt();
		_attempt.nonce = nonce;
		_attempt.serverNonce = Some(16, 900 + _case.state + _count);
		auto prints = QVector<MTPlong>();
		if (_case.unknownFirst || _count < _case.unknownCount) {
			prints.push_back(MTP_long(0x1122334455667788ULL));
		}
		if (_count >= _case.unknownCount) {
			prints.push_back(MTP_long(ServerFingerprint));
		}
		++_count;
		return Write(MTP_resPQ(
			Int128(nonce),
			Int128(_attempt.serverNonce),
			MTP_bytes(_case.pq),
			MTP_vector<MTPlong>(prints)));
	}
	QByteArray sendDh(const QByteArray &body) {
		auto request = MTPReq_DH_params();
		auto from = reinterpret_cast<const mtpPrime*>(body.constData()) + 1;
		const auto end = from + body.size() / 4 - 1;
		auto nonce = MTPint128(), serverNonce = MTPint128();
		auto p = MTPbytes(), q = MTPbytes(), encrypted = MTPbytes();
		auto print = MTPlong();
		Expects(nonce.read(from, end) && serverNonce.read(from, end) && p.read(from, end)
			&& q.read(from, end) && print.read(from, end) && encrypted.read(from, end));

		auto plain = QByteArray(256, char(0));
		RSA_private_decrypt(256, reinterpret_cast<const uchar*>(encrypted.v.constData()), reinterpret_cast<uchar*>(plain.data()), ServerKey(), RSA_NO_PADDING);
		const auto sealed = plain.mid(32);
		const auto hash = openssl::Sha256(Span(sealed));
		auto key = plain.mid(0, 32);
		for (auto i = 0; i != 32; ++i) {
			key[i] = char(uchar(key[i]) ^ uchar(hash[i]));
		}
		auto data = QByteArray(224, char(0));
		const auto iv = QByteArray(32, char(0));
		aesIgeDecryptRaw(sealed.constData(), data.data(), 224, key.constData(), iv.constData());
		std::reverse(data.begin(), data.begin() + 192);
		auto innerFrom = reinterpret_cast<const mtpPrime*>(data.constData());
		auto inner = MTPP_Q_inner_data();
		Expects(inner.read(innerFrom, innerFrom + 48));
		inner.match([&](const auto &data) {
			_attempt.newNonce = Array(bytes::object_as_span(&data.vnew_nonce()));
		});

		const auto &nn = _attempt.newNonce;
		const auto &sn = _attempt.serverNonce;
		const auto sha1 = [](const QByteArray &data) { return Array(openssl::Sha1(Span(data))); };
		_attempt.aesKey = sha1(nn + sn) + sha1(sn + nn).mid(0, 12);
		_attempt.aesIv = sha1(sn + nn).mid(12, 8) + sha1(nn + nn) + nn.mid(0, 4);
		_attempt.a = Some(256, 300 + _case.state);
		const auto ga = _case.ga.isEmpty()
			? Array(openssl::BigNum::ModExp(openssl::BigNum(3), openssl::BigNum(Span(_attempt.a)), openssl::BigNum(Span(kGood))).getBytes())
			: _case.ga;
		auto answer = Write(MTP_server_DH_inner_data(
			nonce,
			serverNonce,
			MTP_int(_case.g),
			MTP_bytes(_case.prime),
			MTP_bytes(ga),
			MTP_int(_case.serverTime)));
		if (_case.changeInner) {
			_case.changeInner(answer);
		}
		answer = sha1(answer) + answer;
		if (_case.wrongHash) {
			answer[5] = char(answer[5] ^ 1);
		}
		answer += Some((16 - answer.size() % 16) % 16, 78);
		auto out = QByteArray(answer.size(), char(0));
		aesIgeEncryptRaw(answer.constData(), out.data(), answer.size(), _attempt.aesKey.constData(), _attempt.aesIv.constData());
		return Write(MTP_server_DH_params_ok(nonce, serverNonce, MTP_bytes(out)));
	}
	QByteArray sendDone(const QByteArray &body) {
		auto from = reinterpret_cast<const mtpPrime*>(body.constData()) + 1;
		const auto end = from + body.size() / 4 - 1;
		auto nonce = MTPint128(), serverNonce = MTPint128();
		auto encrypted = MTPbytes();
		Expects(nonce.read(from, end) && serverNonce.read(from, end) && encrypted.read(from, end));
		auto data = QByteArray(encrypted.v.size(), char(0));
		aesIgeDecryptRaw(encrypted.v.constData(), data.data(), data.size(), _attempt.aesKey.constData(), _attempt.aesIv.constData());
		auto innerFrom = reinterpret_cast<const mtpPrime*>(data.constData()) + 5;
		auto inner = MTPClient_DH_Inner_Data();
		Expects(inner.read(innerFrom, innerFrom + (data.size() / 4 - 5)));
		const auto gb = inner.c_client_DH_inner_data().vg_b().v;
		const auto shared = openssl::BigNum::ModExp(openssl::BigNum(Span(gb)), openssl::BigNum(Span(_attempt.a)), openssl::BigNum(Span(kGood))).getBytes();
		auto key = AuthKey::Data();
		AuthKey::FillData(key, shared);
		const auto keyHash = Array(openssl::Sha1(key));
		const auto digest = [&](char mark) {
			return Int128(Array(openssl::Sha1(Span(_attempt.newNonce + QByteArray(1, mark) + keyHash.mid(0, 8)))).mid(4));
		};
		if (_attempt.retries++ < _case.retries) {
			return Write(MTP_dh_gen_retry(nonce, serverNonce, digest(2)));
		} else if (_case.fail) {
			return Write(MTP_dh_gen_fail(nonce, serverNonce, digest(3)));
		}
		made = Array(key);
		if (ServerTells) {
			printf("key %s\n", Hex(key).c_str());
		}
		return Write(MTP_dh_gen_ok(nonce, serverNonce, digest(1)));
	}

	const Case &_case;
	Attempt _attempt;
	int _count = 0;

};

} // namespace
