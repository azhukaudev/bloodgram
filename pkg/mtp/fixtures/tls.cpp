// Writes tls.txt: the original's TlsSocket talks to a server made here, over a socket made here. The command is
// tools/original td_mtproto,td_scheme pkg/mtp/fixtures/tls.cpp > pkg/mtp/fixtures/tls.txt
// "random SEED COUNT" at the end makes COUNT random cases instead. tls_random.txt is "random 1 60".
#include "original.h"

#include "base/openssl_help.h"

#include <QtCore/QCoreApplication>
#include <QtNetwork/QTcpSocket>

namespace {

time_t Unixtime = 1'800'000'000;

} // namespace

extern "C" time_t time(time_t *to) {
	if (to) *to = Unixtime;
	return Unixtime;
}
unsigned std::random_device::operator()() { return 4; }

// Stands where the original has its QTcpSocket. The signals are those of the real one.
class FakeSocket final : public QTcpSocket {
public:
	void connectToHost(const QString &address, int port) {}
	qint64 bytesAvailable() const { return input.size(); }
	QByteArray readAll() { return base::take(input); }
	qint64 write(const QByteArray &data) { output.append(data); return data.size(); }
	qint64 write(const char *data, qint64 size) { output.append(data, size); return size; }

	QByteArray input;
	QByteArray output;
};

#define private public
#define QTcpSocket FakeSocket
#include "mtproto/details/mtproto_tls_socket.cpp"
#undef QTcpSocket
#undef private

using namespace MTP::details;

namespace {

QByteArray Array(const Bytes &data) { return QByteArray(reinterpret_cast<const char*>(data.data()), int(data.size())); }

void Pump() {
	for (auto i = 0; i != 8; ++i) QCoreApplication::processEvents();
}

struct World {
	World(const char *name, const QByteArray &key, const QByteArray &domain, uint64 state) : key(key) {
		Random = Script{ .state = state };
		const auto secret = QByteArray(1, char(0xEE)) + key + domain;
		printf("case %s %s %lld %llu\n", name, Hex(secret).c_str(), (long long)(Unixtime), (unsigned long long)(state));
		socket = std::make_unique<TlsSocket>(QThread::currentThread(), bytes::make_vector(bytes::make_span(secret)), QNetworkProxy());
		socket->connected() | rpl::on_next([=, this] { printf("connected\n"); }, lifetime);
		socket->disconnected() | rpl::on_next([=, this] { printf("disconnected\n"); }, lifetime);
		socket->error() | rpl::on_next([=, this] { printf("error\n"); }, lifetime);
		socket->syncTimeRequests() | rpl::on_next([=, this] { printf("sync\n"); }, lifetime);
		socket->readyRead() | rpl::on_next([=, this] { read(); }, lifetime);
		socket->connectToHost(u"1.2.3.4"_q, 443);
	}
	void read() {
		do {
			auto buffer = bytes::vector(limit);
			const auto size = socket->read(bytes::make_span(buffer));
			printf("read %s\n", Hex(QByteArray(reinterpret_cast<const char*>(buffer.data()), int(size))).c_str());
		} while (socket->isConnected() && socket->hasBytesAvailable());
	}
	void open() {
		socket->_socket.connected();
		Pump();
		const auto hello = base::take(socket->_socket.output);
		digest = hello.mid(11, 32);
		printf("hello %d %s\n", Random.draws, Hex(hello).c_str());
	}
	void in(const QByteArray &data) {
		printf("> in %d %s\n", limit, Hex(data).c_str());
		socket->_socket.input.append(data);
		socket->_socket.readyRead();
		Pump();
	}
	void write(int prefix, int size, uint32 seed) {
		printf("> write %d %d %u\n", prefix, size, seed);
		const auto a = Generate(prefix, seed), b = Generate(size, seed + 1);
		socket->write(bytes::make_span(Array(a)), bytes::make_span(Array(b)));
		const auto wire = base::take(socket->_socket.output);
		const auto hash = openssl::Sha256(bytes::make_span(wire));
		printf("wire %d %s %s\n", int(wire.size()), Hex(wire.left(16)).c_str(), Hex(hash).c_str());
	}
	void fail() {
		printf("> fail\n");
		socket->_socket.errorOccurred(QAbstractSocket::RemoteHostClosedError);
		Pump();
	}
	static QByteArray record(const QByteArray &data, const char *head = "\x17\x03\x03") {
		auto result = QByteArray(head, 3);
		result.append(char(data.size() >> 8)).append(char(data.size() & 255));
		return result + data;
	}
	// The three records of a server, with the right digest.
	[[nodiscard]] QByteArray answer(int first, int last, bool good = true) const {
		auto result = record(Array(Generate(first, 5)), "\x16\x03\x03") + record("\x01"_q, "\x14\x03\x03") + record(Array(Generate(last, 6)));
		if (result.size() >= 43) {
			memset(result.data() + 11, 0, 32);
			const auto all = digest + result;
			const auto hash = openssl::HmacSha256(bytes::make_span(key), bytes::make_span(all));
			memcpy(result.data() + 11, hash.data(), 32);
			if (!good) result[20] = char(result[20] ^ 1);
		}
		return result;
	}

	QByteArray key, digest;
	std::unique_ptr<TlsSocket> socket;
	int limit = 65536;
	rpl::lifetime lifetime;
};

const auto kKey = QByteArray::fromHex("000102030405060708090a0b0c0d0e0f");

void InPieces(World &w, const QByteArray &data, int size) {
	for (auto from = 0; from < data.size(); from += size) w.in(data.mid(from, size));
}

void Fixed() {
	const auto data = [](int size, uint32 seed) { return World::record(Array(Generate(size, seed))); };
	for (const auto size : { 4, 11, 250, 400, 1000 }) {
		auto w = World("hello", kKey, Array(Generate(size, size)), size);
		w.open();
		w.fail();
	}
	{
		auto w = World("talk", kKey, "example.com", 1);
		w.fail();
		w.open();
	}
	{
		auto w = World("talk", kKey, "example.com", 2);
		w.write(64, 100, 1);
		w.open();
		w.write(64, 100, 1);
		w.in(w.answer(122, 300));
		w.write(64, 100, 1);
		for (const auto size : { 1, 2877, 2878, 2879, 5756, 5757, 100000 }) w.write(0, size, size);
		w.write(64, 2814, 3);
		w.write(64, 2815, 4);
		w.write(64, 9000, 5);
		w.in(data(10, 1));
		w.in(data(10, 1) + data(20, 2) + data(5, 3));
		w.in(data(0, 1) + data(0, 1) + data(3, 3) + data(0, 1) + data(3, 4));
		w.in(data(0, 1));
		InPieces(w, data(20, 2) + data(0, 1) + data(7, 2), 1);
		w.limit = 4;
		w.in(data(10, 1) + data(3, 2) + data(9, 5));
		w.in(data(10, 1).left(8));
		w.fail();
		w.in(data(10, 1));
	}
	{
		auto w = World("pieces", kKey, "example.com", 3);
		w.open();
		InPieces(w, w.answer(122, 60), 7);
		w.in(data(5, 1) + "\x15\x03\x03\x00\x01x"_q);
	}
	{
		auto w = World("data-after-hello", kKey, "example.com", 4);
		w.open();
		w.in(w.answer(122, 60) + data(5, 1));
		w.in(data(5, 2));
	}
	{
		auto w = World("trash-after-hello", kKey, "example.com", 5);
		w.open();
		w.in(w.answer(122, 60) + "trash!"_q);
		w.in(data(5, 2));
	}
	{
		auto w = World("bad-header", kKey, "example.com", 6);
		w.open();
		w.in(w.answer(122, 60));
		w.in("trash!"_q);
		w.in(data(5, 2));
		w.write(0, 10, 1);
	}
	for (const auto place : { 0, 1, 2, 11, 40, 130, 132, 134, 136, 137, 200 }) {
		auto w = World("bad-hello", kKey, "example.com", 100 + place);
		w.open();
		auto answer = w.answer(122, 90);
		answer[place] = char(answer[place] ^ 0x40);
		w.in(answer);
		w.in(data(5, 2));
	}
	for (const auto [first, last] : { std::pair(0, 0), std::pair(10, 5), std::pair(27, 0), std::pair(20, 9), std::pair(65535, 10), std::pair(100, 65500), std::pair(65500, 10), std::pair(38, 0) }) {
		auto w = World("sizes", kKey, "example.com", 200 + first + last);
		w.open();
		const auto answer = w.answer(first, last);
		w.in(answer.left(5));
		w.in(answer.mid(5, first + 11));
		w.in(answer.mid(5 + first + 11));
	}
	{
		auto w = World("closed-early", kKey, "example.com", 7);
		w.open();
		w.in(w.answer(122, 60).left(100));
		w.fail();
	}
}

void Any(uint32 seed, int count) {
	auto generator = std::mt19937(seed);
	const auto below = [&](int n) { return int(generator() % n); };
	const auto data = [&] { return World::record(Array(Generate(below(4) ? below(40) : 0, below(1000))), below(25) ? "\x17\x03\x03" : "\x17\x03\x01"); };
	const auto pieces = [&](World &w, const QByteArray &bytes) {
		for (auto from = 0; from < bytes.size();) {
			const auto size = below(3) ? int(bytes.size()) : 1 + below(60);
			w.limit = below(2) ? 65536 : 1 + below(20);
			w.in(bytes.mid(from, size));
			from += size;
		}
	};
	for (auto i = 0; i != count; ++i) {
		Unixtime = 1'700'000'000 + generator() % 200'000'000;
		auto w = World("random", Array(Generate(16, generator())), Array(Generate(4 + (below(12) ? below(60) : below(900)), generator())), generator());
		if (!below(20)) w.fail();
		w.open();
		auto answer = w.answer(below(8) ? 60 + below(100) : below(60), below(8) ? 40 + below(200) : below(40), below(12) != 0);
		if (!below(8)) answer[below(answer.size())] = char(generator());
		if (!below(6)) answer += data();
		pieces(w, answer);
		for (auto k = below(10); k; --k) {
			switch (below(5)) {
			case 0: w.write(w.socket->isConnected() && below(2) ? 64 : 0, 1 + (below(3) ? below(100) : below(9000)), generator()); break;
			case 1: if (!below(4)) w.fail(); break;
			default: {
				auto all = QByteArray();
				for (auto n = 1 + below(4); n; --n) all += data();
				if (!below(5)) all.chop(below(all.size()));
				pieces(w, all);
			} break;
			}
		}
	}
}

} // namespace

int main(int argc, char *argv[]) {
	auto application = QCoreApplication(argc, argv);
	ScriptRandom();
	if (argc > 3 && !strcmp(argv[1], "random")) {
		for (auto i = 2; i + 1 < argc; i += 2) {
			Any(atoi(argv[i]), atoi(argv[i + 1]));
		}
	} else {
		Fixed();
	}
}
