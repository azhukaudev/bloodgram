// Writes http.txt: the original's HttpConnection talks through a proxy made here, over real sockets. The command is
// tools/original td_mtproto,td_scheme pkg/mtp/fixtures/http.cpp > pkg/mtp/fixtures/http.txt
// The proxies here lead nowhere: the server behind them is this program. Lines that start with ">" are what the server
// and the program did, the others are what the connection did.
#include "original.h"

#include <QtCore/QMutex>

#define private public
#include "mtproto/connection_abstract.cpp"
#include "mtproto/connection_http.cpp"
#undef private
#include "../../out/Telegram/Telegram_autogen/QMYL6IM7TV/moc_connection_abstract.cpp"

#include <QtCore/QCoreApplication>
#include <QtCore/QElapsedTimer>
#include <QtCore/QTimer>
#include <QtNetwork/QTcpServer>
#include <QtNetwork/QTcpSocket>
#include <Security/Security.h>

// Qt looks for the password of a proxy in the keychain of whoever runs this. There is nothing here.
extern "C" OSStatus SecItemCopyMatching(CFDictionaryRef, CFTypeRef*) { return errSecItemNotFound; }

using namespace MTP;
using namespace MTP::details;

namespace {

QElapsedTimer Quiet;

// Until nothing has happened for a while.
void Pump(int ms = 120) {
	Quiet.start();
	while (Quiet.elapsed() < ms) QCoreApplication::processEvents(QEventLoop::AllEvents, 5);
}

void Say(const char *format, auto ...args) {
	printf(format, args...);
	if (Quiet.isValid()) Quiet.restart();
}

// Of whoever runs this, so it stays out of the file. It has to be an English one.
QByteArray Locale() { return QLocale::system().name().replace('_', '-').toLatin1(); }

QByteArray Head(const char *status, int length, const char *more = "") {
	return QByteArray("HTTP/1.1 ") + status + "\r\n" + more + "Content-Length: " + QByteArray::number(length) + "\r\n\r\n";
}

struct Guest {
	QTcpSocket *socket = nullptr;
	int number = 0;
	int step = 0;
	QByteArray input;
};

struct World {
	World(const char *name, ProxyData::Type type, const char *user, const char *password, std::vector<QByteArray> socks = {})
	: socks(std::move(socks)) {
		static auto state = 0;
		Random = Script{ .state = uint64(++state) };
		Say("case %s %d %s %s %s\n", name, state, (type == ProxyData::Type::Http) ? "http" : "socks5", Hex(QByteArray(user)).c_str(), Hex(QByteArray(password)).c_str());
		server.listen(QHostAddress::LocalHost);
		QObject::connect(&server, &QTcpServer::newConnection, [=, this] {
			// Qt opens the next socket before anybody needs it.
			if (over) return;
			const auto guest = new Guest{ server.nextPendingConnection(), ++guests };
			Say("open %d\n", guest->number);
			QObject::connect(guest->socket, &QTcpSocket::readyRead, [=, this] { read(guest); });
		});
		auto proxy = ProxyData{ .type = type, .host = "127.0.0.1", .port = server.serverPort() };
		proxy.user = QString::fromUtf8(user);
		proxy.password = QString::fromUtf8(password);
		connection = std::make_unique<HttpConnection>(QThread::currentThread(), proxy);
		QObject::connect(connection.get(), &AbstractConnection::connected, [] { Say("connected\n"); });
		QObject::connect(connection.get(), &AbstractConnection::error, [=, this](qint32 code) {
			Say("error %d\n", int(code));
			// A session drops the connection now.
			connection->disconnectFromServer();
			over = true;
		});
		QObject::connect(connection.get(), &AbstractConnection::receivedData, [=, this] {
			for (const auto &packet : base::take(connection->received())) Say("packet %d\n", int(packet.size() * 4));
			Say("wait %d\n", connection->needHttpWait() ? 1 : 0);
		});
	}
	~World() {
		connection->disconnectFromServer();
		connection = nullptr;
		Pump(20);
	}
	void start(const char *address = "149.154.167.40") {
		Say("> start %s\n", address);
		connection->connectToServer(address, 443, {}, 2);
		Pump();
	}
	void send(int size) {
		if (over) return;
		Say("> send %d\n", size);
		auto packet = mtpBuffer(2 + size / 4);
		connection->sendData(std::move(packet));
		Pump();
	}
	void read(Guest *guest) {
		guest->input.append(guest->socket->readAll());
		if (guest->step < int(socks.size())) {
			Say("in %d %s\n", guest->number, Hex(base::take(guest->input)).c_str());
			const auto answer = socks[guest->step++];
			Say("> out %d %s\n", guest->number, Hex(answer).c_str());
			guest->socket->write(answer);
			return;
		}
		const auto end = guest->input.indexOf("\r\n\r\n");
		if (end < 0) return;
		const auto head = guest->input.left(end + 4);
		const auto from = head.toLower().indexOf("content-length: ");
		const auto length = (from < 0) ? 0 : head.mid(from + 16, head.indexOf("\r\n", from) - from - 16).toInt();
		if (guest->input.size() < end + 4 + length) return;
		const auto body = guest->input.mid(end + 4, length);
		guest->input.remove(0, end + 4 + length);
		Say("request %d %d\n", guest->number, int(body.size()));
		for (const auto &line : head.left(end).split('\n')) Say("| %s\n", line.trimmed().replace(Locale(), "en-XX").constData());
		if (answers.empty()) return;
		auto answer = answers.front();
		answers.pop_front();
		if (answer == "hold") {
			held = guest;
			return;
		} else if (answer == "close") {
			Say("> close %d\n", guest->number);
			return guest->socket->disconnectFromHost();
		} else if (answer == "pq") {
			Say("> pq %d\n", guest->number);
			auto packet = QByteArray(8, char(0)) + QByteArray::fromHex("0100000000000060") + QByteArray::fromHex("4c000000");
			packet += QByteArray::fromHex("63241605") + body.mid(24, 16) + QByteArray(16, 's') + QByteArray::fromHex("0817ed48941a08f981000000")
				+ QByteArray::fromHex("15c4b51c01000000") + QByteArray(8, 'f');
			packet[16] = char(packet.size() - 20);
			answer = Head("200 OK", int(packet.size())) + packet;
		}
		// Not from here: Qt tells of new data only once this returns.
		auto delay = 0;
		for (const auto &part : answer.split('^')) QTimer::singleShot(delay += 5, guest->socket, [=] {
			if (!part.contains("ssssssssssssssss")) Say("> out %d %s\n", guest->number, Hex(part).c_str());
			guest->socket->write(part);
		});
		if (answer.contains("Connection: close")) QTimer::singleShot(delay + 5, guest->socket, [=] {
			Say("> close %d\n", guest->number);
			guest->socket->disconnectFromHost();
		});
	}
	void release(const QByteArray &answer) {
		const auto guest = base::take(held);
		Say("> out %d %s\n", guest->number, Hex(answer).c_str());
		guest->socket->write(answer);
		Pump();
	}

	QTcpServer server;
	int guests = 0;
	bool over = false;
	Guest *held = nullptr;
	std::vector<QByteArray> socks;
	std::deque<QByteArray> answers;
	std::unique_ptr<HttpConnection> connection;
};

const auto kOpen = QByteArray::fromHex("05000001000000000000");
QByteArray Data(int size) { return Head("200 OK", size) + QByteArray(size, 'd'); }

} // namespace

int main(int argc, char *argv[]) {
	auto app = QCoreApplication(argc, argv);
	setvbuf(stdout, nullptr, _IOLBF, 0);
	ScriptRandom();
	using Type = ProxyData::Type;
	const auto x = [](const char *hex) { return QByteArray::fromHex(hex); };
	{
		auto w = World("socks", Type::Socks5, "", "", { x("0500"), kOpen });
		w.answers = { "pq", Data(40), Data(40) };
		w.start();
		w.send(100);
		w.send(24);
	}
	{
		auto w = World("socks-password", Type::Socks5, "u\xc3\xbcser", "pass", { x("0502"), x("0100"), kOpen });
		w.answers = { "pq" };
		w.start();
	}
	{
		auto w = World("socks-user-only", Type::Socks5, "user", "", { x("0502"), x("0100"), kOpen });
		w.start();
	}
	{
		auto w = World("socks-password-only", Type::Socks5, "", "pass", { x("0500"), kOpen });
		w.start();
	}
	const auto refuse = [&](const char *name, std::vector<QByteArray> socks, const char *user = "") {
		auto w = World(name, Type::Socks5, user, "", std::move(socks));
		w.start();
	};
	refuse("socks-version", { x("0400") });
	refuse("socks-no-method", { x("05ff") });
	refuse("socks-user-not-wanted", { x("0500"), kOpen }, "user");
	refuse("socks-wrong-password", { x("0502"), x("0101") }, "user");
	refuse("socks-name", { x("0500"), x("0500000304") + "name" + x("0050") });
	refuse("socks-v6", { x("0500"), x("05000004") + QByteArray(18, 'a') });
	refuse("socks-bad-type", { x("0500"), x("05000002000000000000") });
	{
		auto w = World("many", Type::Socks5, "", "", { x("0500"), kOpen });
		w.answers = { "pq", "hold", Data(40), Data(80) };
		w.start();
		w.send(100);
		w.send(200);
		w.send(300);
		w.release(Data(44));
		w.answers = { "hold", "hold", "hold", "hold" };
		for (auto i = 0; i != 4; ++i) w.send(400 + 4 * i);
	}
	const auto answered = [&](const char *name, const QByteArray &answer) {
		auto w = World(name, Type::Socks5, "", "", { x("0500"), kOpen });
		w.answers = { "pq", answer, Data(40) };
		w.start();
		w.send(100);
		w.send(200);
	};
	answered("status-404", Head("404 Not Found", 4) + "none");
	answered("status-500", Head("500 Oops", 0));
	answered("status-204", "HTTP/1.1 204 No Content\r\n\r\n");
	answered("status-429", Head("429 Too Many", 0));
	answered("status-100", "HTTP/1.1 100 Continue\r\n\r\n" + Data(40));
	answered("empty", Data(0));
	answered("size-6", Data(6));
	answered("size-42", Data(42));
	answered("size-4", Data(4));
	answered("size-8", Data(8));
	answered("closed", "close");
	answered("close-after", Head("200 OK", 40, "Connection: close\r\n") + QByteArray(40, 'd'));
	answered("no-length", "HTTP/1.1 200 OK\r\nConnection: close\r\n\r\n" + QByteArray(40, 'd'));
	answered("chunked", "HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n10\r\n" + QByteArray(16, 'd') + "\r\n^18;x=y\r\n" + QByteArray(24, 'd') + "\r\n0\r\n\r\n");
	answered("pieces", "HTTP/1.1 20^0 OK\r\nContent-Le^ngth: 40\r^\n\r\n^" + QByteArray(39, 'd') + "^d");
	answered("old-http", "HTTP/1.0 200 OK\r\nContent-Length: 40\r\n\r\n" + QByteArray(40, 'd'));
	answered("short", "HTTP/1.1 200 OK\r\nContent-Length: 80\r\nConnection: close\r\n\r\n" + QByteArray(40, 'd'));
	answered("no-http", "trash\r\n\r\n");
	// This is how the test data centre answers. The original cannot read it, the port can.
	answered("two-spaces", "HTTP/1.0  200 OK\r\nConnection: close\r\nContent-Length: 40\r\n\r\n" + QByteArray(40, 'd'));
	{
		auto w = World("bad-pq", Type::Socks5, "", "", { x("0500"), kOpen });
		w.answers = { Data(40) };
		w.start();
	}
	{
		auto w = World("empty-pq", Type::Socks5, "", "", { x("0500"), kOpen });
		w.answers = { Data(0) };
		w.start();
	}
	{
		auto w = World("proxy", Type::Http, "", "");
		w.answers = { "pq", Data(40) };
		w.start("2001:67c:4e8:f002::a");
		w.send(100);
	}
	const auto basic = Head("407 Proxy Authentication Required", 4, "Proxy-Authenticate: Basic realm=\"a b\"\r\n") + "none";
	{
		auto w = World("proxy-basic", Type::Http, "u\xc3\xbcser", "pass");
		w.answers = { basic, "pq", Data(40), Data(40) };
		w.start();
		w.send(100);
		w.send(200);
	}
	{
		auto w = World("proxy-wrong", Type::Http, "user", "wrong");
		w.answers = { basic, basic, basic };
		w.start();
	}
	{
		auto w = World("proxy-no-user", Type::Http, "", "");
		w.answers = { basic, basic, basic };
		w.start();
	}
	for (const auto more : { ", qop=\"auth\", opaque=\"xyz\"", "", ", qop=\"auth\", algorithm=MD5-sess", ", algorithm=MD5, qop=\"auth,auth-int\"" }) {
		auto w = World("proxy-digest", Type::Http, "user", "pass");
		const auto digest = Head("407 Proxy Authentication Required", 0,
			(QByteArray("Proxy-Authenticate: Digest realm=\"a, b\", nonce=\"abc=\"") + more + "\r\n").constData());
		w.answers = { digest, "pq", Data(40) };
		w.start();
		w.send(100);
	}
	{
		auto w = World("proxy-403", Type::Http, "user", "pass");
		w.answers = { Head("403 Forbidden", 0) };
		w.start();
	}
}
