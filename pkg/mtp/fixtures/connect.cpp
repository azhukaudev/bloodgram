// Writes connect.txt: the original connects to a server made here, over a socket made here, and creates keys.
// Every byte in both directions is written down. The command is
// tools/original td_mtproto,td_scheme pkg/mtp/fixtures/connect.cpp > pkg/mtp/fixtures/connect.txt
#include "original.h"

#include <QtCore/QCoreApplication>
#include <QtCore/QMutex>
#include <mach/mach_time.h>

namespace Clock {
time_t Unixtime = 1'800'000'000;
uint64 Ticks = 24'000'000'000ULL;
} // namespace Clock

// The linker takes these instead of those of the system.
extern "C" time_t time(time_t *to) {
	if (to) *to = Clock::Unixtime;
	return Clock::Unixtime;
}
extern "C" uint64_t mach_absolute_time() { return Clock::Ticks; }
extern "C" uint64_t mach_continuous_time() { return Clock::Ticks; }
unsigned std::random_device::operator()() { return 4; }

#define private public
#include "base/unixtime.cpp"
#include "mtproto/connection_abstract.cpp"
#include "mtproto/connection_tcp.cpp"
#include "mtproto/details/mtproto_dc_key_creator.cpp"
#undef private
#include "mtproto/details/mtproto_web_proxy_socket.cpp"
#include "mtproto/details/mtproto_tcp_socket.h"
#include "mtproto/mtproto_dc_options.h"
#include "../../out/Telegram/Telegram_autogen/QMYL6IM7TV/moc_connection_abstract.cpp"

#include "server.h"

// The proxy through a web page is not used here.
namespace MTP::WebProxy {

Transport *Transport::Instance() { return nullptr; }
uint32 Transport::NextStreamId() { return 0; }
void Transport::registerStream(uint32, StreamHandlers) {}
void Transport::sendData(uint32, QByteArray) {}
void Transport::grantWindow(uint32, uint32) {}
void Transport::closeStream(uint32) {}

} // namespace MTP::WebProxy

using namespace MTP;
using namespace MTP::details;

namespace {

struct Case {
	const char *name = "";
	uint32 state = 0;
	QByteArray secret;
	int16 dc = 2;
	bool persistent = false;
	bool check = false;
	int chunk = 0; // Give the bytes of the server in pieces of this size.
	QByteArray pq = QByteArray::fromHex("17ed48941a08f981");
	bool unknownFirst = false;
	int unknownCount = 0; // This many answers have no known key.
	QByteArray prime = kGood;
	int g = 3;
	QByteArray ga;
	int retries = 0;
	bool fail = false;
	TimeId serverTime = 1'800'000'100;
	Fn<void(int step, QByteArray &answer)> change; // Changes an answer before it is packed.
	Fn<void(int step, QByteArray &packet)> changePacket;
	Fn<void(QByteArray &inner)> changeInner;
	bool wrongHash = false;
	std::deque<Bytes> first;
};

class Socket final : public AbstractSocket {
public:
	explicit Socket(const Case &data) : AbstractSocket(QThread::currentThread()), _case(data), _keys(data) {
	}

	void connectToHost(const QString &address, int port) override {
	}
	bool isGoodStartNonce(bytes::const_span nonce) override {
		return TcpSocket(QThread::currentThread(), QNetworkProxy()).isGoodStartNonce(nonce);
	}
	void timedOut() override {
	}
	bool isConnected() override {
		return true;
	}
	bool hasBytesAvailable() override {
		return !_input.isEmpty();
	}
	int64 read(bytes::span buffer) override {
		const auto size = std::min(int64(buffer.size()), int64(_input.size()));
		memcpy(buffer.data(), _input.constData(), size);
		_input.remove(0, size);
		return size;
	}
	void write(bytes::const_span prefix, bytes::const_span buffer) override {
		printf("out %s %s\n", Hex(prefix).c_str(), Hex(buffer).c_str());
		if (!prefix.empty()) {
			start(Array(prefix));
		}
		auto data = Array(buffer);
		_fromClient.encrypt(data);
		receive(data);
	}
	int32 debugState() override {
		return 0;
	}
	QString debugPostfix() const override {
		return QString();
	}

	void open() {
		_connected.fire({});
	}
	bool step() {
		if (_answers.empty()) {
			return false;
		}
		const auto answer = _answers.front();
		_answers.pop_front();
		const auto chunk = _case.chunk ? _case.chunk : int(answer.size());
		for (auto from = 0; from < answer.size(); from += chunk) {
			Clock::Ticks += 24'000 * 37 + 12'345;
			Clock::Unixtime += 1;
			const auto part = answer.mid(from, chunk);
			printf("in %lld %llu %s\n", (long long)(Clock::Unixtime), (unsigned long long)(Clock::Ticks), Hex(part).c_str());
			_input.append(part);
			_readyRead.fire({});
		}
		return true;
	}
	void sendRaw(QByteArray data) {
		_toClient.encrypt(data);
		_answers.push_back(data);
	}

private:
	struct Stream {
		QByteArray key;
		CTRState state;
		void encrypt(QByteArray &data) {
			aesCtrEncrypt(bytes::make_detached_span(data), key.constData(), &state);
		}
	};

	QByteArray streamKey(const QByteArray &source) {
		return _case.secret.isEmpty()
			? source
			: Array(openssl::Sha256(Span(source + (_case.secret.size() == 16 ? _case.secret : _case.secret.mid(1, 16)))));
	}
	void start(const QByteArray &prefix) {
		auto back = prefix.mid(8, 48);
		std::reverse(back.begin(), back.end());
		_fromClient.key = streamKey(prefix.mid(8, 32));
		memcpy(_fromClient.state.ivec, prefix.constData() + 40, 16);
		_toClient.key = streamKey(back.mid(0, 32));
		memcpy(_toClient.state.ivec, back.constData() + 32, 16);
		auto whole = prefix;
		_fromClient.encrypt(whole);
	}
	bool padded() const {
		return _case.secret.size() > 16;
	}

	void receive(const QByteArray &data) {
		const auto header = padded() ? 4 : (uchar(data[0]) == 0x7F) ? 4 : 1;
		const auto packet = data.mid(header);
		Expects(Read<uint64>(packet) == 0);
		const auto body = packet.mid(20);
		auto answer = _keys.answer(body);
		++_step;
		if (_case.change) {
			_case.change(_step, answer);
		}
		auto full = QByteArray(20, char(0));
		const auto msgId = (uint64(_case.serverTime) << 32) | 1;
		memcpy(full.data() + 8, &msgId, 8);
		const auto size = uint32(answer.size());
		memcpy(full.data() + 16, &size, 4);
		full += answer;
		if (_case.changePacket) {
			_case.changePacket(_step, full);
		}
		sendPacket(full);
	}
	void sendPacket(QByteArray full) {
		if (padded()) {
			full += Some(full.size() % 16, 77);
			const auto size = uint32(full.size());
			full = QByteArray(reinterpret_cast<const char*>(&size), 4) + full;
		} else if (full.size() / 4 < 0x7F) {
			full = QByteArray(1, char(full.size() / 4)) + full;
		} else {
			const auto size = (uint32(full.size() / 4) << 8) | 0x7F;
			full = QByteArray(reinterpret_cast<const char*>(&size), 4) + full;
		}
		sendRaw(full);
	}

private:
	const Case &_case;
	Stream _fromClient, _toClient;
	QByteArray _input;
	std::deque<QByteArray> _answers;
	KeyServer<Case> _keys;
	int _step = 0;

};

void ResetTime() {
	Clock::Unixtime = 1'800'000'000;
	Clock::Ticks += 24'000'000;
	base::unixtime::ValueShift = 0;
	base::unixtime::ValueUpdated = false;
	std::destroy_at(&base::unixtime::GlobalMsgIdManager);
	new (&base::unixtime::GlobalMsgIdManager) base::unixtime::MsgIdManager();
}

void Run(Case data) {
	ResetTime();
	Random = { .state = data.state, .first = data.first };
	printf("case %s %u %s %d %d %d %llu\n", data.name, data.state, Hex(data.secret).c_str(), int(data.dc), data.persistent ? 1 : 0, data.check ? 1 : 0, (unsigned long long)(Clock::Ticks));

	auto options = DcOptions(Environment::Test);
	AddServerKey(options);

	const auto instance = reinterpret_cast<Instance*>(&options); // Never used.
	auto owned = std::make_unique<Socket>(data);
	const auto socket = owned.get();
	auto connection = std::make_unique<TcpConnection>(instance, QThread::currentThread(), ProxyData(), std::move(owned));
	connection->setCheckForKeyCreation(data.check);
	auto creator = std::unique_ptr<DcKeyCreator>();
	auto over = false;
	const auto key = [](const char *name, const AuthKeyPtr &key, uint64 salt) {
		if (key) {
			printf("%s %llu %d %llu\n", name, (unsigned long long)(key->keyId()), int(key->dcId()), (unsigned long long)(salt));
		}
	};
	QObject::connect(connection.get(), &AbstractConnection::connected, [&] {
		printf("connected %lld\n", (long long)(connection->pingTime()));
		creator = std::make_unique<DcKeyCreator>(2, data.dc, connection.get(), &options, DcKeyCreator::Delegate{
			.done = [&](base::expected<DcKeyResult, DcKeyError> result) {
				over = true;
				if (!result) {
					printf("failed %s\n", (result.error() == DcKeyError::UnknownPublicKey) ? "key" : "other");
					return;
				}
				key("temporary", result->temporaryKey, result->temporaryServerSalt);
				key("persistent", result->persistentKey, result->persistentServerSalt);
			},
			.sentSome = [](uint64 size) { printf("sent %llu\n", (unsigned long long)(size)); },
		}, DcKeyRequest{ .temporaryExpiresIn = 86400, .persistentNeeded = data.persistent });
	});
	QObject::connect(connection.get(), &AbstractConnection::receivedSome, [] { printf("some\n"); });
	QObject::connect(connection.get(), &AbstractConnection::error, [&](qint32 code) {
		printf("error %d\n", code);
		over = true;
	});
	connection->connectToServer("127.0.0.1", 443, bytes::make_vector(Span(data.secret)), data.dc);
	socket->open();
	while (!over && socket->step()) {
	}
	printf("end %d %d %d\n", Random.draws, Random.bytes, int(base::unixtime::now() - Clock::Unixtime));
}

QByteArray FromHex(const char *hex) {
	return QByteArray::fromHex(hex);
}

void Runs() {
	const auto dd = QByteArray(1, char(0xDD)) + Some(16, 5);
	const auto ee = QByteArray(1, char(0xEE)) + Some(16, 6) + "example.org";
	Run({ .name = "temporary", .state = 1 });
	Run({ .name = "both", .state = 2, .persistent = true });
	Run({ .name = "both-from-check", .state = 3, .persistent = true, .check = true });
	Run({ .name = "obfuscated", .state = 4, .secret = Some(16, 4), .dc = -2, .check = true });
	Run({ .name = "padded", .state = 5, .secret = dd, .dc = 10002 });
	Run({ .name = "padded-disguised", .state = 6, .secret = ee, .dc = -10002, .persistent = true });
	Run({ .name = "chunks-1", .state = 7, .chunk = 101 });
	Run({ .name = "chunks-padded", .state = 8, .secret = dd, .chunk = 3 });
	Run({ .name = "retry-1", .state = 9, .retries = 1 });
	Run({ .name = "retry-4", .state = 10, .retries = 4 });
	Run({ .name = "retry-5", .state = 11, .retries = 5 });
	Run({ .name = "gen-fail", .state = 12, .fail = true });
	Run({ .name = "second-key", .state = 13, .unknownFirst = true });
	Run({ .name = "no-key", .state = 14, .unknownCount = 9 });
	Run({ .name = "no-key-in-check", .state = 15, .check = true, .unknownCount = 1 });
	Run({ .name = "no-key-twice", .state = 16, .check = true, .unknownCount = 2 });
	Run({ .name = "behind-time", .state = 17, .serverTime = 1'799'999'000 });
	Run({ .name = "pq-prime", .state = 18, .pq = FromHex("00000007") });
	Run({ .name = "pq-empty", .state = 19, .pq = QByteArray() });
	Run({ .name = "bad-prime", .state = 21, .prime = [] { auto r = kGood; r[255] = char(uchar(r[255]) + 2); return r; }() });
	Run({ .name = "bad-g", .state = 22, .g = 2 });
	Run({ .name = "bad-g-a", .state = 23, .ga = FromHex("01") });
	Run({ .name = "bad-start-nonce", .state = 24, .first = { Generate(16, 1), Bytes{ 0 }, Bytes(64, 0xEF), Bytes(64, 0xDD), Generate(64, 2) } });
	const auto flip = [](int step, int at) {
		return [=](int now, QByteArray &data) {
			if (now == step) {
				const auto i = (at < 0) ? (data.size() + at) : at;
				data[i] = char(uchar(data[i]) ^ 1);
			}
		};
	};
	// Step 1 answers the check of the connection, 2 to 4 the key creator.
	struct Flip { const char *name; int step; int at; };
	for (const auto &[name, step, at] : std::vector<Flip>{
		{ "check-id", 1, 0 }, { "check-nonce", 1, 4 },
		{ "pq-id", 2, 0 }, { "pq-nonce", 2, 4 },
		{ "dh-id", 3, 0 }, { "dh-nonce", 3, 4 }, { "dh-server-nonce", 3, 20 }, { "dh-data", 3, 100 }, { "dh-hash", 3, 41 },
		{ "gen-id", 4, 0 }, { "gen-nonce", 4, 4 }, { "gen-server-nonce", 4, 20 }, { "gen-hash", 4, -1 },
	}) {
		Run({ .name = name, .state = uint32(30 + step * 5 + at % 7), .change = flip(step, at) });
	}
	Run({ .name = "retry-hash", .state = 80, .retries = 1, .change = flip(4, -1) });
	Run({ .name = "inner-nonce", .state = 81, .changeInner = [](QByteArray &data) { data[4] = char(data[4] ^ 1); } });
	Run({ .name = "inner-server-nonce", .state = 82, .changeInner = [](QByteArray &data) { data[20] = char(data[20] ^ 1); } });
	Run({ .name = "inner-id", .state = 83, .changeInner = [](QByteArray &data) { data[0] = char(data[0] ^ 1); } });
	Run({ .name = "inner-hash", .state = 89, .wrongHash = true });
	Run({ .name = "dh-short", .state = 84, .change = [](int step, QByteArray &data) {
		if (step == 3) { data = data.mid(0, 36) + FromHex("10") + Some(16, 3) + FromHex("000000"); }
	} });
	Run({ .name = "dh-odd", .state = 85, .change = [](int step, QByteArray &data) {
		if (step == 3) { data = data.mid(0, 36) + FromHex("23") + Some(35, 3); }
	} });
	const auto dhFail = [](bool good) {
		return [=](int step, QByteArray &data) {
			if (step == 3) { data = FromHex("5d04cb79") + data.mid(4, 32) + Some(16, good ? 4 : 5); }
		};
	};
	Run({ .name = "dh-fail", .state = 86, .change = dhFail(true) });
	// The answer of an earlier step comes again.
	Run({ .name = "pq-twice", .state = 87, .change = [saved = std::make_shared<QByteArray>()](int step, QByteArray &data) {
		if (step == 2) { *saved = data; } else if (step == 3) { data = *saved; }
	} });
	Run({ .name = "dh-twice", .state = 88, .change = [saved = std::make_shared<QByteArray>()](int step, QByteArray &data) {
		if (step == 3) { *saved = data; } else if (step == 4) { data = *saved; }
	} });
	struct Pack { const char *name; Fn<void(QByteArray &)> change; };
	for (const auto &[name, change] : std::vector<Pack>{
		{ "packet-key-id", [](QByteArray &data) { data[0] = 1; } },
		{ "packet-msg-id", [](QByteArray &data) { data[8] = 3; } },
		{ "packet-length-0", [](QByteArray &data) { data[16] = data[17] = 0; } },
		{ "packet-length-odd", [](QByteArray &data) { data[16] = char(data[16] + 1); } },
		{ "packet-length-over", [](QByteArray &data) { data[16] = char(data[16] + 4); } },
		{ "packet-more", [](QByteArray &data) { data += Some(400, 9); } },
		{ "packet-short", [](QByteArray &data) { data = data.mid(0, 20); } },
		{ "packet-code", [](QByteArray &data) { data = FromHex("6cfeffff"); } },
		{ "packet-code-two", [](QByteArray &data) { data = FromHex("53feffff01000000"); } },
		{ "packet-nothing", [](QByteArray &data) { data = FromHex("00000000"); } },
	}) {
		for (const auto when : { 1, 3 }) {
			for (const auto &secret : { QByteArray(), dd }) {
				Run({ .name = name, .state = uint32(100 + when), .secret = secret, .changePacket = [=, change = change](int step, QByteArray &data) {
					if (step == when) { change(data); }
				} });
			}
		}
	}
}

void Lengths() {
	const auto dd = QByteArray(1, char(0xDD)) + Some(16, 5);
	for (const auto &[secret, name] : { std::pair{ QByteArray(), "plain" }, std::pair{ dd, "padded" } }) {
		const auto protocol = TcpConnection::Protocol::Create(Span(secret));
		for (const auto hex : {
			"", "00", "01", "7e", "7f", "7f0000", "7f000000", "7f7e0000", "7f7f0000", "7fffffff", "80", "ef", "ff",
			"00000000", "03000000", "04000000", "fbffff03", "fcffff03", "fcffffff", "ffffffff", "040000",
		}) {
			printf("length %s %s %d\n", name, *hex ? hex : "-", protocol->readPacketLength(Span(FromHex(hex))));
		}
		for (const auto ints : { 1, 0x7E, 0x7F, 0x80, 0x100, 0x12345 }) {
			Random = { .state = uint32(ints) };
			auto buffer = mtpBuffer(2 + ints);
			for (auto i = 0; i != ints; ++i) {
				buffer[2 + i] = i * 1234567;
			}
			const auto result = protocol->finalizePacket(buffer);
			printf("finalize %s %d %d %d %s\n", name, ints, Random.draws, int(result.size()), Hex(openssl::Sha256(result)).c_str());
		}
	}
}

void Pqs() {
	const auto run = [](const char *hex, uint32 state) {
		Random = { .state = state };
		const auto result = FactorizePQ(FromHex(hex));
		printf("pq %u %s %s %s %d\n", state, *hex ? hex : "-", Hex(result.p).c_str(), Hex(result.q).c_str(), Random.draws);
	};
	auto state = uint32(0);
	for (const auto hex : {
		"17ed48941a08f981", "", "00", "01", "02", "03", "04", "06", "0f", "19", "23", "65", "77", "00000000000f",
		"7fffffffffffffe7", // A prime.
		"4000000000000000", "7ffffffd00000003", "3fffffff80000001",
	}) {
		run(hex, ++state);
	}
	const auto big = [](std::vector<const char*> factors) {
		auto result = openssl::BigNum(1);
		for (const auto factor : factors) {
			result = openssl::BigNum::Mul(result, openssl::BigNum(Span(FromHex(factor))));
		}
		static auto kept = std::deque<std::string>();
		kept.push_back(Hex(result.getBytes()));
		return kept.back().c_str();
	};
	run("8000000000000000", ++state);
	run("ffffffffffffffff", ++state);
	run("8000000000000001", ++state);
	run("000000000000000015", ++state); // Nine bytes, but small.
	run(big({ "fffffffb", "ffffffef" }), ++state);
	run(big({ "0100000f", "0123456789abcdef" }), ++state);
	run(big({ "010001", "1000000000000003" }), ++state); // p has 3 bytes, a small pq would give 4.
	run(big({ "fb", "fffffffffffffffb" }), ++state);
	run(big({ "03", "ffffffffffffffc5" }), ++state);
	run(big({ "3b9aca07", "3b9aca09", "3b9aca15" }), ++state);
	run(big({ "010001", "010001", "010001", "010001", "010001" }), ++state);
}

void Times() {
	ResetTime();
	printf("clock %lld %llu\n", (long long)(Clock::Unixtime), (unsigned long long)(Clock::Ticks));
	auto generator = std::mt19937(33);
	for (auto i = 0; i != 400; ++i) {
		const auto passed = generator() % 100'000'000;
		Clock::Ticks += passed;
		Clock::Unixtime += (generator() % 8 == 0) ? int(generator() % 9) - 3 : 0;
		const auto kind = generator() % 6;
		const auto value = TimeId(Clock::Unixtime + int(generator() % 13) - 6);
		const auto force = (generator() % 5 == 0);
		if (kind == 0) {
			base::unixtime::update(value, force);
		} else if (kind == 1) {
			base::unixtime::http_update(value);
		} else if (kind == 2 && force) {
			base::unixtime::http_invalidate();
		}
		const auto id = base::unixtime::mtproto_msg_id();
		printf("time %lld %llu %d %d %d %llu %d %d %d\n", (long long)(Clock::Unixtime), (unsigned long long)(Clock::Ticks),
			int(kind), value, force ? 1 : 0, (unsigned long long)(id),
			base::unixtime::now(), base::unixtime::http_now(), base::unixtime::http_valid() ? 1 : 0);
	}
}

// Connections that nobody chose: how the server cuts its bytes, and one thing or two that it gets wrong.
void Chances(uint32 seed, int count) {
	auto generator = std::mt19937(seed);
	const auto one = [&](int n) { return int(generator() % n); };
	const auto smallPq = [&] {
		const auto value = one(20) ? uint64(4097 + 2 * one(500'000)) * uint64(4097 + 2 * one(500'000)) : uint64(one(300));
		auto result = QByteArray();
		for (auto shift = 40; shift >= 0; shift -= 8) {
			const auto byte = uchar(value >> shift);
			if (byte || !result.isEmpty()) {
				result.push_back(char(byte));
			}
		}
		return result;
	};
	for (auto i = 0; i != count; ++i) {
		auto data = Case{ .name = "random", .state = uint32(generator()) };
		const auto secret = one(4);
		data.secret = (secret == 1)
			? Some(16, generator())
			: (secret == 2)
			? (QByteArray(1, char(0xDD)) + Some(16, generator()))
			: (secret == 3)
			? (QByteArray(1, char(0xEE)) + Some(16, generator()) + "example.org")
			: QByteArray();
		data.dc = int16((1 + one(5) + (one(2) ? 10000 : 0)) * (one(3) ? 1 : -1));
		data.persistent = one(2);
		data.check = one(2);
		data.chunk = one(3) ? (1 + one(one(2) ? 8 : 300)) : 0;
		data.retries = one(4) ? 0 : one(7);
		data.fail = !one(12);
		data.unknownFirst = one(2);
		data.unknownCount = one(8) ? 0 : (1 + one(3));
		data.serverTime = 1'800'000'000 + one(2000) - 1000;
		data.pq = smallPq();
		const auto step = 1 + one(8);
		const auto at = one(1 << 16);
		const auto bit = char(1 << one(8));
		const auto wrong = one(10);
		if (wrong == 0) {
			data.change = [=](int now, QByteArray &answer) {
				// Another length of pq could give a number that takes hours to split.
				if (now == step && at % answer.size() != 36) {
					answer[at % answer.size()] = char(answer[at % answer.size()] ^ bit);
				}
			};
		} else if (wrong == 1) {
			// The prime and g stay: OpenSSL asks its own random numbers about others.
			data.changeInner = [=](QByteArray &inner) {
				const auto place = at % (inner.size() - 264);
				const auto index = (place < 36) ? place : (place + 264);
				inner[index] = char(inner[index] ^ bit);
			};
		} else if (wrong == 2) {
			data.changePacket = [=](int now, QByteArray &packet) {
				if (now == step) {
					packet[at % 20] = char(packet[at % 20] ^ bit);
				}
			};
		} else if (wrong == 3) {
			const auto ints = one(40);
			const auto longer = one(2);
			data.changePacket = [=](int now, QByteArray &packet) {
				if (now == step) {
					packet = longer ? (packet + Some(ints * 4, at)) : packet.mid(0, 4 + ints * 4);
				}
			};
		} else if (wrong == 4) {
			const auto packetWithCode = Some(4 + 4 * one(2), one(3) ? generator() : 0);
			data.changePacket = [=](int now, QByteArray &packet) {
				if (now == step) {
					packet = packetWithCode;
				}
			};
		}
		Run(std::move(data));
	}
}

} // namespace

// Without arguments all that somebody chose. "random SEED COUNT ..." gives that many connections for each seed.
int main(int argc, char *argv[]) {
	auto application = QCoreApplication(argc, argv);
	ScriptRandom();
	if (argc > 1 && !strcmp(argv[1], "random")) {
		for (auto i = 2; i + 1 < argc; i += 2) {
			Chances(uint32(strtoul(argv[i], nullptr, 10)), atoi(argv[i + 1]));
		}
		return 0;
	}
	Times();
	Lengths();
	Pqs();
	Runs();
}
