// Writes config.txt: how the original looks for settings when the data centres cannot be reached. Nothing here reaches the
// network. The commands are
//   tools/original td_mtproto,td_scheme pkg/mtp/fixtures/config.cpp > pkg/mtp/fixtures/config.txt
//   pkg/mtp/fixtures/seeds.sh configs 300 11 12 13 14 15
// Lines that start with ">" are what happened, the others are what the original did.
#include "original.h"

#include <QtCore/QMutex>
#include <openssl/pem.h>

#include "base/random.h"
#include "base/bytes.h"
#include "base/const_string.h"
#include <QtCore/QReadWriteLock>
#define private public
#include "mtproto/mtproto_dc_options.h"
#undef private
#include "mtproto/details/mtproto_rsa_public_key.h"
#include "mtproto/facade.h"
#include "mtproto/mtp_instance.h"
#include "mtproto/mtproto_config.h"
#include "mtproto/mtproto_response.h"
#include "web.h"

// Made for this file with "openssl genrsa". It opens nothing.
constexpr auto kTestKey = "\
-----BEGIN RSA PRIVATE KEY-----\n\
MIIEpAIBAAKCAQEA6A9O5I42LVr8PIOAuxnmKUzGbbAu8+fSkw7HVi9x5bEkNid7\n\
+jGuo7vPG2HnrWSezj0Durx7P3kMZFc0hY8FLhJfq9UWtgpGjVDieHItQej68uUd\n\
sgn/mh/F6EiSdvaqDvq5re4wGXlMb8/i/7heNL16isMwAZxhnrC/HkwxT1bIfG1t\n\
Je22bKjNNva3updXUzn0FRHbrQKAVoewH8PJxsxDeCdAWi7tnwU3uO0TrbY6+315\n\
XS2TpIh5Lg5mpu4F0OKxhFy74p0iXEI+Doj5lrNoXS9WjkgOP2ZisCza7uSl1zVi\n\
Pa3Yr7Mv4sFUPI1rIv3ubRdBjkjkXieMt5akvwIDAQABAoIBABBb4+fgzpjr7RQn\n\
ARAvhzYqH2LkJKs1EHcld4/v0Eus7SyUI/1DO1h3iOYZRMfIbBmF25lyaA3VbrY0\n\
H5O6vVa+HNh0MSGsH8UeipiLE/2teuNcm3dNlSM8UitJ0mloghyEOEq2m9Vv45+O\n\
PCZizOFS6iyWDfBPIeKZ+x8bp+47wZDAuehQYbxPtxocuEk68KnzydOpV5LWgocJ\n\
+dMHTi7S51rJGA5wyhS82OMSAOXcNj9jHocjUgentm8jMyb6e9mjIU0MDwhuFbT3\n\
ccwv2jrrYBdQ7qbA15/hPJCMTnYL9N7vwwGhfstMZb3cqLPPOk3zK76p8RySIoj7\n\
RsCYgwECgYEA9bXEPWjloFsubD7Y+wDOOvSWc1vOs/UUUQQetpEtOO0t5ACZnu/e\n\
ifEdFAK6lqk8K36kjNrei6waJCxdMWnVDxMnxFZ11SkghAElvvr+Jwi4j3g7fZ1o\n\
3/oI6i9gX2Z+I/aiNLy2H7Ml+AWIYcJzGkTP2jT4kNXiuO4+pPNhzp8CgYEA8ccy\n\
5vsv3mWfbQ70mZkGZsr/f2yeg+mvYjbl704/nSTq8P6CnMlaVaGN1wbv/yFzZ7mA\n\
mmASrdFTLPPcFIlAtATvSyWgMSuScWoej0bfW2Cs4g3mcJBDO4eW2iZRvwEQIDFw\n\
txFz0f0KKxrtqtwS4mxk8/qheSt5gJkJDwEzFeECgYEA25bonKFEpr0WjfLU4+3i\n\
YVn5o3snDjk3QPhXon24VqnRW3UV1a81yT3M6PdPXho9BfoWgTORtG3Ipw9m8iRN\n\
Hz3VSmiiwjAROSf1XerefHAU0VN4h1jIQ3MnyHMyw8/LZ8ShTlRgx4/JnREEw6mO\n\
SKm6wJ6ajoY4K2HwZmaEwK0CgYEAh+92eBV8KW87foatEXrO9ZZmpk78pLALco3p\n\
I238KC8shMijyOEQkBqf8+iroOc+ym+qlaE0f1O0jw6gi09L+KrZm4eRFHQqBugi\n\
PG4dgHPPX91u1ZTWqC6oqwhmZ5yCY4dIlzURyFubjva575mCaJmG/QHKLaU60Am6\n\
5RvIjCECgYA+gr3r8fAbN4KQrxixbbrIVe/Na6f3m7iRUTLBVFJcnjX9wIZfx9Cb\n\
XLfWlsIFmEpGWLSa3tF1Mo8Qmnsfw77LuWgd8jLFFXLry8ipeg34fbvKF2xqPzuk\n\
tfjpGKOW30NfXjLQgv6Gtkehmn0mYQABpjkfbNXyHbDekI2vC+pLrw==\n\
-----END RSA PRIVATE KEY-----\n\
";
RSA *TestKey() {
	static const auto result = [] {
		const auto bio = BIO_new_mem_buf(kTestKey, -1);
		return PEM_read_bio_RSAPrivateKey(bio, nullptr, nullptr, nullptr);
	}();
	return result;
}
QByteArray TestPublicKey() {
	const auto bio = BIO_new(BIO_s_mem());
	PEM_write_bio_RSAPublicKey(bio, TestKey());
	char *data = nullptr;
	const auto size = BIO_get_mem_data(bio, &data);
	return QByteArray(data, size);
}

namespace base::scripted_unixtime {

constexpr auto kWall = 1700000000;
int32 shift = 0;
bool valid = false;
int32 http_now() { return kWall + shift; }
void http_update(int32 now) {
	shift = now - kWall;
	valid = true;
}

} // namespace base::scripted_unixtime

namespace MTP {

// Has only what a ConfigLoader asks for. It says what the loader wants from the sessions.
class FakeInstance {
public:
	void send(int32 id, ShiftedDcId dc) { printf("send %d %d\n", id, dc); }
	template <typename Request>
	mtpRequestId send(const Request &request, Fn<bool(const Response&)> done, FailHandler, ShiftedDcId dc) {
		Expects(mtpTypeId(request.type()) == mtpc_help_getConfig);
		send(++_last, dc);
		handlers[_last] = std::move(done);
		return _last;
	}
	void cancel(mtpRequestId id) {
		printf("drop %d\n", id);
		handlers.erase(id);
	}
	void killSession(ShiftedDcId dc) { printf("kill %d\n", dc); }
	bool isKeysDestroyer() const { return false; }
	bool isTestMode() const { return test; }
	DcId mainDcId() const { return main; }
	DcOptions &dcOptions() { return config.dcOptions(); }
	ConfigFields configValues() const { return ConfigFields(test ? Environment::Test : Environment::Production); }

	bool test = false;
	DcId main = 2;
	Config config{ Environment::Production };
	std::map<int32, Fn<bool(const Response&)>> handlers;

private:
	int32 _last = 0;

};

namespace details {

struct TestRsa {
	explicit TestRsa(bytes::const_span) : key(bytes::make_span(TestPublicKey())) {}
	bytes::vector decrypt(bytes::const_span data) { return key.decrypt(data); }
	RSAPublicKey key;
};

} // namespace details
} // namespace MTP

#define unixtime scripted_unixtime
#define RSAPublicKey(key) TestRsa(key)
#define Instance FakeInstance
#include "mtproto/special_config_request.cpp"
#include "mtproto/config_loader.cpp"
#undef Instance
#undef RSAPublicKey

using namespace MTP;
using namespace MTP::details;

namespace {

uint32 Any(uint32 till) {
	uint64 value = 0;
	DrawRandom(reinterpret_cast<uchar*>(&value), sizeof(value));
	return uint32(value % till);
}

// Draws of the test itself. What the original draws must not depend on how the events are chosen.
Script Choices;
uint32 Pick(uint32 till) {
	std::swap(Choices, Random);
	const auto result = Any(till);
	std::swap(Choices, Random);
	return result;
}

struct Address {
	int32 ip = 0;
	int port = 443;
	QByteArray secret;
};
struct Rule {
	QByteArray phones;
	int dc = 2;
	std::vector<Address> addresses;
};
enum class Flaw { None, Digest, Length, Unread, Type, Size, Garbage };

QByteArray Simple(int32 expires, const std::vector<Rule> &rules, Flaw flaw = Flaw::None) {
	auto list = QVector<MTPAccessPointRule>();
	for (const auto &rule : rules) {
		auto addresses = QVector<MTPIpPort>();
		for (const auto &address : rule.addresses) {
			addresses.push_back(address.secret.isEmpty()
				? MTP_ipPort(MTP_int(address.ip), MTP_int(address.port))
				: MTP_ipPortSecret(MTP_int(address.ip), MTP_int(address.port), MTP_bytes(address.secret)));
		}
		list.push_back(MTP_accessPointRule(
			MTP_bytes(rule.phones),
			MTP_int(rule.dc),
			MTP_vector<MTPIpPort>(addresses)));
	}
	auto buffer = mtpBuffer();
	buffer.push_back(0);
	MTPhelp_ConfigSimple(MTP_help_configSimple(MTP_int(expires - 100), MTP_int(expires), MTP_vector<MTPAccessPointRule>(list))).write(buffer);
	buffer[0] = buffer.size() * 4 + (flaw == Flaw::Length ? 2 : flaw == Flaw::Unread ? 4 : 0);
	if (flaw == Flaw::Type) buffer[1] = 77;
	if (buffer.size() > 52) return Simple(expires, std::vector<Rule>(rules.begin(), rules.end() - 1), flaw);
	while (buffer.size() < 52) buffer.push_back(mtpPrime(Pick(1 << 30)));

	auto plain = Bytes(256);
	for (auto i = 0; i != 32; ++i) plain[i] = uchar(Pick(i ? 256 : 64));
	memcpy(plain.data() + 32, buffer.constData(), 208);
	const auto hash = openssl::Sha256(bytes::make_span(reinterpret_cast<const bytes::type*>(plain.data() + 32), 208));
	memcpy(plain.data() + 240, hash.data(), 16);
	if (flaw == Flaw::Digest) plain[250] ^= 1;
	const auto context = EVP_CIPHER_CTX_new();
	auto written = 0;
	EVP_EncryptInit_ex(context, EVP_aes_256_cbc(), nullptr, plain.data(), plain.data() + 16);
	EVP_CIPHER_CTX_set_padding(context, 0);
	EVP_EncryptUpdate(context, plain.data() + 32, &written, plain.data() + 32, 224);
	EVP_CIPHER_CTX_free(context);
	auto sealed = QByteArray(256, 0);
	// This draws random bytes too, and the original must not miss them.
	const auto kept = Random;
	RSA_private_encrypt(256, plain.data(), reinterpret_cast<uchar*>(sealed.data()), TestKey(), RSA_NO_PADDING);
	Random = kept;
	auto result = sealed.toBase64();
	if (flaw == Flaw::Size) result = result.mid(4);
	if (flaw == Flaw::Garbage) result = QByteArray(344, 'A');
	return result;
}

// As the servers for names and as FireStore give it.
QByteArray AsText(const QByteArray &simple, int first) {
	const auto entry = [](const QByteArray &data, int type) {
		return R"({"name":"apv3.stel.com.","type":)" + QByteArray::number(type) + R"(,"TTL":300,"data":"\")" + data + R"(\""})";
	};
	return R"({"Status":0,"Answer":[)"
		+ entry(simple.mid(first), 16) + ","
		+ entry("not this", 1) + ","
		+ entry(simple.mid(0, first), 16) + "]}";
}
QByteArray AsStore(const QByteArray &simple) {
	return R"({"name":"a","fields":{"data":{"stringValue":")" + simple.mid(0, 100) + "\\n" + simple.mid(100) + R"("}}})";
}

struct Place {
	int dc = 0;
	int flags = 0;
	std::string ip;
	int port = 443;
	QByteArray secret;
};

mtpBuffer Settings(const std::vector<Place> &options, bool cut = false) {
	auto list = QVector<MTPDcOption>();
	for (const auto &option : options) {
		using Flag = MTPDdcOption::Flag;
		list.push_back(MTP_dcOption(
			MTP_flags(Flag(option.flags) | (option.secret.isEmpty() ? Flag(0) : Flag::f_secret)),
			MTP_int(option.dc),
			MTP_string(option.ip),
			MTP_int(option.port),
			MTP_bytes(option.secret)));
	}
	auto result = mtpBuffer();
	result.push_back(mtpc_config);
	for (const auto value : { 0, 1000, 2000, int(mtpc_boolFalse), 2 }) result.push_back(value);
	MTPVector<MTPDcOption>(MTP_vector<MTPDcOption>(list)).write(result);
	// All numbers are zero and all texts empty.
	for (auto i = 0; i != (cut ? 20 : 26); ++i) result.push_back(0);
	return result;
}

const std::vector<Place> Known = {
	{ 1, 0, "10.0.1.1" },
	{ 1, 1, "2001:db8::1" },
	{ 2, 16, "10.0.2.1" },
	{ 2, 2, "10.0.2.2", 80 },
	{ 4, 0, "10.0.4.1" },
	{ 203, 8, "10.0.203.1" },
};
const std::vector<Place> Fresh = {
	{ 2, 0, "10.0.2.1" },
	{ 2, 0, "10.0.2.1" },
	{ 5, 4, "10.0.5.1", 443, "0123456789abcdef" },
	{ 1, 0, "10.0.1.1", 5222 },
};

void ShowTime() {
	printf("clock %d %d\n", base::scripted_unixtime::http_now(), base::scripted_unixtime::valid ? 1 : 0);
}

struct Loading {
	FakeInstance instance;
	std::unique_ptr<ConfigLoader> loader;
	std::string was;

	Loading(int main, const char *phone, bool proxy, bool test) {
		instance.test = test;
		instance.main = main;
		set(Known);
		was = options();
		printf("> load %d %s %d %d %s\n", main, Hex(QByteArray(phone)).c_str(), proxy ? 1 : 0, test ? 1 : 0, was.c_str());
		loader = std::make_unique<ConfigLoader>(&instance, QString::fromUtf8(phone), [](const MTPConfig &) {
			printf("done\n");
		}, [](const Error &, const Response &) { return false; }, proxy);
		loader->load();
		end();
	}
	~Loading() {
		printf("> end\n");
		loader = nullptr;
		end();
	}
	void set(const std::vector<Place> &places) {
		const auto buffer = Settings(places);
		auto from = buffer.constData();
		auto result = MTPConfig();
		Expects(result.read(from, from + buffer.size()));
		instance.dcOptions().setFromList(result.c_config().vdc_options());
	}
	std::string options() {
		auto result = std::string();
		for (const auto &[dc, list] : instance.dcOptions()._data) {
			for (const auto &one : list) {
				result += (result.empty() ? "" : ",") + std::to_string(dc) + '/' + std::to_string(int(one.flags)) + '/' + one.ip
					+ '/' + std::to_string(one.port) + '/' + Hex(one.secret);
			}
		}
		return result;
	}
	void end() {
		Settle();
		Requests.sayDropped();
		if (const auto now = options(); was != now) {
			was = now;
			printf("options %s\n", now.c_str());
		}
		ShowTime();
	}
	void wait(int ms) {
		printf("> wait %d\n", ms);
		Wait(ms);
		end();
	}
	void web(int number, bool ok, const QByteArray &date, const QByteArray &body) {
		printf("> web %d %d %s %s\n", number, ok ? 1 : 0, Hex(date).c_str(), Hex(body).c_str());
		Requests.open[number]->finish(ok, date, body);
		end();
	}
	void answer(int id, const mtpBuffer &body) {
		const auto done = instance.handlers.find(id);
		if (done == instance.handlers.end()) return;
		printf("> answer %d %s\n", id, Hex(QByteArray::fromRawData(reinterpret_cast<const char*>(body.constData()), body.size() * 4)).c_str());
		const auto handler = std::move(done->second);
		instance.handlers.erase(done);
		if (!handler(Response{ .reply = body, .requestId = id })) printf("bad\n");
		end();
	}
	void phone(const char *phone) {
		printf("> phone %s\n", Hex(QByteArray(phone)).c_str());
		loader->setPhone(QString::fromUtf8(phone));
		end();
	}
	void proxy(bool enabled) {
		printf("> proxy %d\n", enabled ? 1 : 0);
		loader->setProxyEnabled(enabled);
		end();
	}
	void main(int dc) {
		printf("> main %d\n", dc);
		instance.main = dc;
		end();
	}
};

struct Timing {
	std::unique_ptr<SpecialConfigRequest> request;

	explicit Timing(bool test) {
		printf("> time %d\n", test ? 1 : 0);
		request = std::make_unique<SpecialConfigRequest>([] { printf("done\n"); }, test, ConfigFields(test ? Environment::Test : Environment::Production).txtDomainString);
		end();
	}
	~Timing() {
		printf("> end\n");
		request = nullptr;
		end();
	}
	void end() {
		Settle();
		Requests.sayDropped();
		ShowTime();
	}
	void wait(int ms) {
		printf("> wait %d\n", ms);
		Wait(ms);
		end();
	}
	void web(int number, bool ok, const QByteArray &date, const QByteArray &body) {
		printf("> web %d %d %s %s\n", number, ok ? 1 : 0, Hex(date).c_str(), Hex(body).c_str());
		Requests.open[number]->finish(ok, date, body);
		end();
	}
};

void Begin(const char *name, uint64 state) {
	Random = Script{ .state = state };
	Choices = Script{ .state = state * 7919 + 1 };
	Time = Timers();
	Requests = Web();
	base::scripted_unixtime::shift = 0;
	base::scripted_unixtime::valid = false;
	printf("case config %s %llu\n", name, (unsigned long long)state);
}

// Good and bad ones.
const QByteArray Dates[] = {
	"Tue, 14 Nov 2023 22:13:20 GMT",
	"Wed, 10 Jul 2019 14:33:38 GMT",
	"Thu, 29 Feb 2024 23:59:59 GMT",
	"so Mon, 01 Jan 2024 00:00:00 GMT or so",
	"Tue, 01 Jan 2036 00:00:00 GMT",
	"",
	"Thu, 30 Feb 2024 10:00:00 GMT",
	"Thu, 09 Feb 2024 24:00:00 GMT",
	"Thu, 09 Feb 2024 10:60:00 GMT",
	"Thu, 09 feb 2024 10:00:00 GMT",
	"Thu, 9 Feb 2024 10:00:00 GMT",
	"Thu, 09 Feb 2024 10:00:00 CET",
	"Thu, 09 Feb 0000 10:00:00 GMT",
	"Th, 09 Feb 2024 10:00:00 GMT",
	"__1, 09 Dec 2023 10:00:00 GMT, Thu, 09 Feb 2024 10:00:00 GMT",
};
constexpr auto kNow = base::scripted_unixtime::kWall;

const std::vector<Rule> Rules = {
	{ "", 2, { { 0x0A000901 }, { 0x0A000902, 80 } } },
	{ "+7,+380", 4, { { int32(0xC0A80101), 5222, "0123456789abcdef" } } },
	{ "+,-79", 1, { { 0x0A000903 }, { 0x0A000901 } } },
};

QByteArray AnyBody(int kind) {
	const auto wrong = Pick(8);
	if (!wrong) {
		const QByteArray list[] = { "", "no json", "[]", "{}", R"({"fields":5})", R"({"fields":{"data":{"stringValue":7}}})", R"({"Answer":[{"data":"abc","type":16}]})" };
		return list[Pick(std::size(list))];
	}
	auto rules = std::vector<Rule>();
	const QByteArray phones[] = { "", "+7", "+49,+7", "+,-49", "-7,+", "+4917", "7", "-,+7", "+7,,-79", "+\xd0\xb0" };
	for (auto i = Pick(4); i; --i) {
		auto rule = Rule{ phones[Pick(std::size(phones))], int(1 + Pick(5)) };
		for (auto j = Pick(3); j; --j) {
			rule.addresses.push_back({ int32(0x0A000900 + Pick(6)), Pick(3) ? 443 : 80, Pick(4) ? "" : "0123456789abcdef" });
		}
		rules.push_back(rule);
	}
	const auto flaw = Pick(6) ? Flaw::None : Flaw(1 + Pick(6));
	const auto simple = Simple(kNow + (Pick(6) ? 100000 : int(Pick(3)) - 1), rules, flaw);
	const auto store = Pick(10) ? (kind == 1) : (kind != 1);
	const int sizes[] = { 0, 100, 172, 250 };
	return store ? AsStore(simple) : AsText(simple, sizes[Pick(4)]);
}

QByteArray AnyDate() { return Pick(3) ? QByteArray() : Dates[Pick(std::size(Dates))]; }

template <typename World>
bool AnyWeb(World &world) {
	if (Requests.open.empty()) return false;
	auto i = Requests.open.begin();
	std::advance(i, Pick(Requests.open.size()));
	const auto store = i->second->request().url().path().contains("documents");
	const auto ok = Pick(5) != 0;
	const auto date = AnyDate();
	world.web(i->first, ok, date, AnyBody(store ? 1 : 0));
	return true;
}

void AnyLoading(uint64 seed) {
	Begin("random", seed);
	const char *phones[] = { "", "+7 999 123-45-67", "4917012345", "79", "+380 (44)" };
	auto world = Loading(1 + Pick(6), phones[Pick(5)], !Pick(5), !Pick(8));
	for (auto i = 0; i != 40; ++i) {
		const auto what = Pick(20);
		if (what < 8) {
			const int steps[] = { 1, 2, 799, 800, 1600, 2400, 6000, 8000, 8001, 20000 };
			world.wait(steps[Pick(std::size(steps))]);
		} else if (what < 15) {
			AnyWeb(world);
		} else if (what < 17) {
			if (world.instance.handlers.empty()) continue;
			auto j = world.instance.handlers.begin();
			std::advance(j, Pick(world.instance.handlers.size()));
			world.answer(j->first, Settings(Pick(4) ? (Pick(2) ? Fresh : Known) : std::vector<Place>(), !Pick(6)));
		} else if (what == 17) {
			world.phone(phones[Pick(5)]);
		} else if (what == 18) {
			world.proxy(!Pick(3));
		} else {
			world.main(1 + Pick(6));
		}
	}
}

void AnyTiming(uint64 seed) {
	Begin("random-time", seed);
	auto world = Timing(!Pick(4));
	for (auto i = 0; i != 4; ++i) {
		if (Pick(2)) world.wait(Pick(2) ? 799 : 801); else AnyWeb(world);
	}
}

void All() {
	printf("key %s\n", Hex(TestPublicKey()).c_str());
	printf("original-key %s\n", Hex(QByteArray(kPublicKey.data(), kPublicKey.size())).c_str());
	{
		Begin("nobody-answers", 1);
		auto world = Loading(2, "+7 999 1234567", false, false);
		for (auto i = 0; i != 10; ++i) world.wait(4000);
	}
	{
		Begin("special", 2);
		auto world = Loading(2, "+7 999 1234567", false, false);
		world.wait(8000);
		world.web(1, true, {}, AsText(Simple(kNow + 5, Rules), 172));
		world.wait(1);
		world.answer(3, Settings(Fresh));
		for (auto i = 0; i != 5; ++i) world.wait(6000);
	}
	{
		Begin("special-answers", 3);
		auto world = Loading(4, "49 170", false, false);
		world.wait(8800);
		world.web(2, true, Dates[0], AsStore(Simple(kNow, Rules)));
		world.wait(1);
		world.answer(3, Settings({}));
		world.wait(5000);
		world.phone("7");
		world.wait(800);
	}
	{
		Begin("proxy", 4);
		auto world = Loading(2, "7", true, false);
		world.wait(8000);
		world.proxy(false);
		world.wait(8000);
		world.proxy(true);
		world.wait(8000);
	}
	{
		Begin("test-mode", 5);
		auto world = Loading(2, "7", false, true);
		world.wait(16000);
	}
	auto number = 0;
	for (const auto flaw : { Flaw::None, Flaw::Digest, Flaw::Length, Flaw::Unread, Flaw::Type, Flaw::Size, Flaw::Garbage }) {
		Begin(("flaw-" + std::to_string(number)).c_str(), 100 + number);
		auto world = Loading(2, "7", false, false);
		world.wait(8000);
		world.web(1, true, {}, AsStore(Simple(kNow + 5, Rules, flaw)));
		world.wait(1);
		++number;
	}
	for (const auto seconds : { -1, 0 }) {
		Begin(seconds ? "expired" : "last-second", 200 - seconds);
		auto world = Loading(2, "7", false, false);
		world.wait(8000);
		world.web(1, true, {}, AsStore(Simple(kNow + seconds, Rules)));
		world.wait(1);
	}
	number = 0;
	for (const auto &date : Dates) {
		Begin(("date-" + std::to_string(number)).c_str(), 300 + number);
		auto world = Timing(false);
		world.web(1, true, date, "{}");
		world.wait(800);
		++number;
	}
	{
		Begin("no-time", 400);
		auto world = Timing(false);
		world.wait(800);
		world.web(1, false, Dates[0], "");
		world.web(2, true, {}, "");
	}
}

} // namespace

int main(int argc, char *argv[]) {
	auto application = QCoreApplication(argc, argv);
	ScriptRandom();
	if (argc > 1) {
		printf("key %s\n", Hex(TestPublicKey()).c_str());
		for (auto i = 2; i + 1 < argc; i += 2) {
			const auto seed = std::stoull(argv[i]);
			for (auto j = 0; j != std::stoi(argv[i + 1]); ++j) {
				AnyLoading(seed * 1000003 + j);
				AnyTiming(seed * 2000003 + j);
			}
		}
		return 0;
	}
	All();
	return 0;
}
