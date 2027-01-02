// Writes web_proxy.txt: how the original carries connections through a hidden page. The page here is a pretended one. The
// commands are
//   tools/original mtproto/web_proxy/web_proxy_webview.cpp,mtproto/mtproto_proxy_data.cpp,td_mtproto,td_scheme pkg/mtp/fixtures/web_proxy.cpp > pkg/mtp/fixtures/web_proxy.txt
//   pkg/mtp/fixtures/seeds.sh web 200 11 12 13 14 15
// Lines that start with ">" are what happened, the others are what the original did. More than 12 of them become a hash.
#include "original.h"

#include "base/bytes.h"
#include "base/debug_log.h"
#include "base/flat_map.h"
#include "base/flat_set.h"
#include "base/random.h"
#include "core/file_utilities.h"
#include "mtproto/mtproto_proxy_data.h"
#include "webview/webview_embed.h"

#include <QtCore/QCryptographicHash>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QMap>
#include <QtCore/QThread>
#include <QtCore/QTimer>
#include <QtCore/QUrl>
#include <QtNetwork/QHostAddress>
#include <QtNetwork/QTcpServer>
#include <QtNetwork/QTcpSocket>
#include <rpl/event_stream.h>
#include <atomic>
#include <unistd.h>

#include "web.h"

namespace {

std::vector<std::string> Said;

template <typename ...Args>
void Say(const char *format, Args ...args) {
	const auto size = snprintf(nullptr, 0, format, args...);
	auto text = std::string(size + 1, 0);
	snprintf(text.data(), text.size(), format, args...);
	text.pop_back();
	Said.push_back(std::move(text));
}

std::string Short(const QByteArray &data) {
	return std::to_string(data.size()) + ":" + QCryptographicHash::hash(data, QCryptographicHash::Sha1).toHex().left(8).toStdString();
}

void Tell() {
	auto all = QByteArray();
	for (const auto &line : Said) all += QByteArray::fromStdString(line) + '\n';
	if (Said.size() > 12 && !getenv("FULL")) {
		printf("lines %d %s\n", int(Said.size()), Short(all).c_str());
	} else {
		printf("%s", all.constData());
	}
	Said.clear();
}

struct Page {
	std::string url;
	Fn<void(Webview::Message)> message;
	Fn<void(bool)> done;
	uint64 waiting = 0; // The write that the page has not answered.
	int stage = 0;
};
std::map<int, Page> Pages;
int LastPage = 0;
bool Broken = false;

} // namespace

namespace Webview {

bool FakeHiddenSupported() { return true; }

class FakeWindow {
public:
	FakeWindow(QWidget *, WindowConfig config) : _valid(!Broken), _origin(config.restrictedOrigin) {
		Expects(config.safe && config.mode == WindowMode::Hidden);
		if (_valid) Pages[_number = ++LastPage];
	}
	~FakeWindow() {
		if (!_valid) return;
		Say("gone %d", _number);
		Pages.erase(_number);
	}
	bool valid() const { return _valid; }
	void setMessageHandler(Fn<void(Message)> handler) { Pages[_number].message = std::move(handler); }
	void setNavigationPolicyHandler(Fn<bool(QString,bool)> handler) {}
	void setNavigationDoneHandler(Fn<void(bool)> handler) { Pages[_number].done = std::move(handler); }
	void init(const QByteArray &js) { _script = js; }
	void navigate(const QString &url) {
		Expects(url.startsWith(_origin + '/'));
		Pages[_number].url = url.toStdString();
		Say("open %d %s %s", _number, url.toUtf8().constData(), Short(_script).c_str());
	}
	void eval(const QByteArray &js) {
		const auto receive = QByteArray("window.TelegramWebProxy?.receive(");
		if (!js.startsWith(receive)) return Say("run %d %s", _number, js.constData());
		const auto comma = js.indexOf(',');
		Pages[_number].waiting = js.mid(receive.size(), comma - receive.size()).toULongLong();
		const auto data = js.mid(comma + 2, js.size() - comma - 4);
		Expects(js.endsWith("')"));
		Say("write %d %lld %s", _number, Pages[_number].waiting, (data.size() > 64) ? Short(data).c_str() : data.constData());
	}

private:
	bool _valid = false;
	QString _origin;
	QByteArray _script;
	int _number = 0;

};

} // namespace Webview

class ScriptedQTimer : public QTimer {
public:
	~ScriptedQTimer() { stop(); }
	void setSingleShot(bool single) { _single = single; }
	void start(int64 interval) {
		stop();
		_number = Time.add(interval, [=, this] {
			_number = 0;
			if (!_single) start(interval);
			void *none[] = { nullptr };
			QMetaObject::activate(this, &QTimer::staticMetaObject, 0, none);
		});
	}
	void stop() { if (_number) Time.remove(base::take(_number)); }
	template <typename Callback>
	static void singleShot(int delay, const QObject *context, Callback callback) {
		Time.add(delay, [guard = QPointer<const QObject>(context), callback] { if (guard) callback(); });
	}

private:
	bool _single = false;
	int _number = 0;

};

// All of it stays on one thread, where calls to another one run at once.
struct SameThread : QThread {
	void start() {}
	void quit() {}
	void wait() {}
};

std::string Link; // The secret in it.
namespace File {
void OpenUrl(const QString &url) {
	Link = url.mid(url.indexOf('#') + 1).toStdString();
	Say("browse %s", url.toUtf8().constData());
}
} // namespace File

// They lie in memory in the order they came: the original goes through them in the order of their addresses.
class FakeSocket : public QTcpSocket {
public:
	explicit FakeSocket(int number) : _number(number) {}
	~FakeSocket();
	static void *operator new(size_t size) {
		static auto next = static_cast<char*>(malloc(1 << 30));
		const auto result = next;
		next += (size + 15) & ~size_t(15);
		return result;
	}
	static void operator delete(void *) {}

	QHostAddress peerAddress() const { return QHostAddress(QHostAddress::LocalHost); }
	SocketState state() const { return _state; }
	qint64 bytesAvailable() const override { return _input.size(); }
	qint64 bytesToWrite() const override { return _unsent; }
	QByteArray read(qint64 size) {
		const auto result = _input.left(size);
		_input.remove(0, result.size());
		return result;
	}
	void write(QByteArray data) {
		if (_state == UnconnectedState) return;
		if (data.startsWith("HTTP/")) {
			const auto end = data.indexOf("\r\n\r\n") + 4;
			const auto body = data.mid(end).replace("Telegram Desktop", "Bloodgram"); // Our page has our name.
			auto head = data.left(end).replace("Content-Length: " + QByteArray::number(data.size() - end), "Content-Length: " + QByteArray::number(body.size()));
			data = head + body;
			Say("to %d %s %s", _number, head.replace("\r\n", "|").constData(), Short(body).c_str());
		} else if (uchar(data[0]) == 0x81) {
			const auto from = data.indexOf('{');
			Say("to %d %s %s", _number, data.left(from).toHex().constData(), data.mid(from).constData());
		} else {
			Say("to %d %s", _number, (data.size() > 64) ? Short(data).c_str() : data.toHex().constData());
		}
		_unsent += data.size();
	}
	void disconnectFromHost() override {
		if (_state != ConnectedState) return;
		if (_unsent) _state = ClosingState; else drop();
	}
	void abort() { if (_state != UnconnectedState) drop(); }
	void deleteLater() {
		if (_state != UnconnectedState) sayDrop();
		QObject::deleteLater();
	}

	void come(const QByteArray &data) {
		if (_state != ConnectedState) return;
		_input += data;
		readyRead();
	}
	bool take(int64 size) {
		size = std::min(size, _unsent);
		if (!size) return false;
		_unsent -= size;
		bytesWritten(size);
		if (_state == ClosingState && !_unsent) drop();
		return true;
	}
	void leave() {
		_state = UnconnectedState;
		disconnected();
	}

private:
	void sayDrop() {
		_state = UnconnectedState;
		Say("drop %d", _number);
	}
	void drop() {
		sayDrop();
		disconnected();
	}

	int _number = 0;
	SocketState _state = ConnectedState;
	QByteArray _input;
	int64 _unsent = 0;

};
std::map<int, FakeSocket*> Sockets;
int LastSocket = 0;
FakeSocket::~FakeSocket() { Sockets.erase(_number); }

class FakeServer;
FakeServer *Listening = nullptr;
int LastPort = 0;
bool Refused = false;
class FakeServer : public QTcpServer {
public:
	~FakeServer() { close(); }
	bool isListening() const { return Listening == this; }
	bool listen(QHostAddress address, int port) {
		Expects(address == QHostAddress(QHostAddress::LocalHost) && !port);
		Say("listen");
		if (Refused) return false;
		Listening = this;
		_port = 40000 + ++LastPort;
		return true;
	}
	quint16 serverPort() const { return _port; }
	void close() {
		if (!isListening()) return;
		Say("stop");
		Listening = nullptr;
	}
	bool hasPendingConnections() const override { return _next != nullptr; }
	FakeSocket *nextPendingConnection() override { return base::take(_next); }
	void join() {
		_next = new FakeSocket(++LastSocket);
		Sockets[LastSocket] = _next;
		void *none[] = { nullptr };
		const auto meta = &QTcpServer::staticMetaObject;
		QMetaObject::activate(this, meta, meta->indexOfSignal("newConnection()") - meta->methodOffset(), none);
	}

private:
	int _port = 0;
	FakeSocket *_next = nullptr;

};

#undef _DEBUG
#define Window FakeWindow
#define HiddenSupported FakeHiddenSupported
#define QTimer ScriptedQTimer
#define QThread SameThread
#define QTcpServer FakeServer
#define QTcpSocket FakeSocket
#define BlockingQueuedConnection DirectConnection
#define moveToThread(thread) objectName()
#undef Q_OBJECT
#define Q_OBJECT
QString gWorkingDir;
#include "mtproto/web_proxy/web_proxy_frame.cpp"
#include "mtproto/web_proxy/web_proxy_webview.cpp"
#define RandomUrlToken TransportUrlToken // Both files have one.
#include "mtproto/web_proxy/web_proxy_transport.cpp"
#undef Window

using namespace MTP;
using namespace MTP::WebProxy;

namespace {

std::mt19937_64 Generator;
uint64 Pick(uint64 below) { return Generator() % below; }

QObject *Context = nullptr;
std::map<uint32, int64> Owed; // What came for a stream and is not granted yet.
uint32 LastStream = 0;
int Used = 0; // The proxy in `Hosts`.
std::map<int, int> Guests; // How far the clients of our server are.
struct Check { Transport *transport = nullptr; rpl::lifetime lifetime; };
std::map<uint32, Check> Checks; // By their stream.
Transport *Of(uint32 id) {
	const auto i = Checks.find(id);
	return (i != Checks.end()) ? i->second.transport : Transport::Instance();
}

void Begin(const char *name, uint64 seed) {
	Checks.clear();
	Transport::Shutdown();
	Settle();
	Time.list.clear();
	Time.now = 100000;
	Settle();
	Pages.clear();
	Said.clear();
	auto &global = Global();
	global.webviewGeneration = 0;
	global.webviewFailures = 0;
	global.webviewRetryDelay = kWebviewRetryMinTimeout;
	global.webviewDisabled = false;
	Link.clear();
	LastSocket = LastPort = 0;
	Refused = false;
	Guests.clear();
	LastPage = 0;
	LastStream = 0;
	Broken = false;
	Owed.clear();
	delete Context;
	Context = new QObject();
	Random = Script();
	Random.state = seed;
	Generator.seed(seed);
	printf("case web %s %lld\n", name, seed);
}

void Done() {
	Settle();
	Tell();
}

ProxyData Proxy(const char *host, const char *path, const char *secret) {
	auto result = ProxyData();
	result.type = ProxyData::Type::Web;
	result.host = host;
	result.port = 443;
	result.user = path;
	result.password = secret;
	Expects(result.valid());
	return result;
}

const char *Hosts[][3] = {
	{ "proxy.example.com", "", "000102030405060708090a0b0c0d0e0f" },
	{ "proxy.example.com", "a/b-c_d", "000102030405060708090a0b0c0d0e0f" },
	{ "xn--bcher-kva.example", "", "dd000102030405060708090a0b0c0d0e0f" },
};

void Use(int i) {
	const auto [host, path, secret] = Hosts[Used = i];
	printf("> use %s %s %s\n", host, *path ? path : "-", secret);
	Transport::Activate(Proxy(host, path, secret));
	Done();
}
void Off() {
	printf("> off\n");
	Transport::Deactivate();
	Done();
}
void Break(bool broken) {
	printf("> broken %d\n", broken ? 1 : 0);
	Broken = broken;
	Done();
}
void Browse(int i) {
	const auto [host, path, secret] = Hosts[i];
	printf("> browser %s %s %s\n", host, *path ? path : "-", secret);
	Transport::OpenBrowser(Proxy(host, path, secret));
	Done();
}
void Refuse(bool refused) {
	printf("> refuse %d\n", refused ? 1 : 0);
	Refused = refused;
	Done();
}
void Toggle() {
	printf("> toggle\n");
	const auto off = Transport::ToggleWebviewDisabled();
	Settle();
	Say("off %d", off ? 1 : 0);
	Done();
}
void Pass(int64 ms) {
	printf("> wait %lld\n", ms);
	Wait(ms);
	Done();
}

void DoOpen(uint32 id) {
	Of(id)->registerStream(id, {
		.context = Context,
		.connected = [=] { Say("connected %u", id); },
		.data = [=](QByteArray data) { Owed[id] += data.size(); Say("data %u %s", id, Short(data).c_str()); },
		.disconnected = [=] { Say("disconnected %u", id); },
		.failed = [=] { Say("failed %u", id); },
	});
	Settle();
}
uint32 Open() {
	printf("> open %u\n", ++LastStream);
	DoOpen(LastStream);
	Done();
	return LastStream;
}
// `ProxyChecker`: the stream closes before the transport goes.
uint32 CheckProxy(int i) {
	const auto [host, path, secret] = Hosts[i];
	const auto id = ++LastStream;
	printf("> check %s %s %s\n", host, *path ? path : "-", secret);
	auto &check = Checks[id];
	check.transport = Transport::ForCheck(Proxy(host, path, secret), check.lifetime);
	if (check.transport) {
		DoOpen(id);
	} else {
		Checks.erase(id);
		Say("none");
		if (Global().webviewDisabled) --LastStream; // We only know about other reasons once the stream has its number.
	}
	Done();
	return id;
}
void Close(uint32 id) {
	printf("> close %u\n", id);
	Of(id)->closeStream(id);
	Checks.erase(id);
	Done();
}
QByteArray Filled(int size, uint32 seed) {
	auto result = QByteArray(size, 0);
	if (size == 4) return WindowPayload(seed);
	for (auto i = 0; i != size; ++i) result[i] = char(uchar(seed + i * 7));
	return result;
}
void Send(uint32 id, int size, uint32 seed = 1) {
	printf("> send %u %d %u\n", id, size, seed);
	Of(id)->sendData(id, Filled(size, seed));
	Done();
}
void Grant(uint32 id, uint32 amount) {
	printf("> grant %u %u\n", id, amount);
	Of(id)->grantWindow(id, amount);
	Owed[id] -= amount;
	Done();
}

void DoMessage(int page, const std::string &from, const std::string &text) {
	const auto i = Pages.find(page);
	if (i != Pages.end() && i->second.message) {
		const auto handler = i->second.message;
		handler({ text, (from == "=") ? i->second.url : (from == "-") ? std::string() : from });
	}
	Settle();
}
void Message(int page, const std::string &text, const std::string &from = "=") {
	printf("> say %d %s %s\n", page, from.c_str(), text.c_str());
	DoMessage(page, from, text);
	Done();
}
void Long(int page, int size) {
	printf("> long %d %d\n", page, size);
	DoMessage(page, "=", "c{}" + std::string(size - 3, ' '));
	Done();
}
struct Piece { int type = 0; uint32 stream = 0; int size = 0; uint32 seed = 0; };
// Also frames that are too big for the original's own function.
QByteArray Raw(const Piece &x) {
	return QByteArray(1, char(x.type)) + WindowPayload(x.stream).mid(1) + WindowPayload(x.size) + Filled(x.size, x.seed);
}
void Repeat(int page, int times, const Piece &x) {
	printf("> repeat %d %d:%u:%d:%u %d\n", page, x.type, x.stream, x.size, x.seed, times);
	DoMessage(page, "=", "b" + Raw(x).repeated(times).toBase64().toStdString());
	Done();
}
void Frames(int page, const std::vector<Piece> &list) {
	auto text = std::string();
	auto bytes = QByteArray();
	for (const auto &x : list) {
		char part[64];
		snprintf(part, sizeof(part), "%s%d:%u:%d:%u", text.empty() ? "" : ",", x.type, x.stream, x.size, x.seed);
		text += part;
		bytes += Raw(x);
	}
	printf("> frames %d %s\n", page, text.c_str());
	DoMessage(page, "=", "b" + bytes.toBase64().toStdString());
	Done();
}
void DoAck(int page, int times) {
	for (auto i = 0; i != times; ++i) {
		const auto j = Pages.find(page);
		if (j == Pages.end() || !j->second.waiting) break;
		DoMessage(page, "=", "a" + std::to_string(base::take(j->second.waiting)));
	}
}
// Clients of our own server.
int Join() {
	if (!Listening) return 0;
	printf("> join\n");
	Listening->join();
	Done();
	return LastSocket;
}
void DoCome(int client, const QByteArray &data, int cut) {
	for (const auto &part : { data.left(cut), data.mid(cut) }) {
		if (!part.isEmpty() && Sockets.contains(client)) Sockets[client]->come(part);
		Settle();
	}
	Done();
}
// "|" ends a line, "^" does that in a wrong way.
void Http(int client, const std::string &text, int cut = 0) {
	printf("> http %d %d %s\n", client, cut, text.c_str());
	DoCome(client, QByteArray::fromStdString(text).replace("|", "\r\n").replace("^", "\n"), cut);
}
void Blob(int client, int size) {
	printf("> blob %d %d\n", client, size);
	DoCome(client, QByteArray(size, 'a'), 0);
}
// `form`: 0 as it should be, 1 without a mask, 2 and 3 with a longer size than needed, 4 with a size below zero.
struct Shape { int first = 0x81; int form = 0; int cut = 0; };
QByteArray Shaped(QByteArray payload, const Shape &x, uint32 mask) {
	auto result = QByteArray(1, char(x.first));
	const auto size = uint64(payload.size());
	const auto masked = (x.form == 1) ? 0 : 0x80;
	if (x.form >= 3 || size > 0xFFFF) {
		result += char(masked | 127);
		for (auto shift = 56; shift >= 0; shift -= 8) result += char(((x.form == 4) ? ~size : size) >> shift);
	} else if (x.form == 2 || size > 125) {
		result += char(masked | 126);
		result += char(size >> 8);
		result += char(size);
	} else {
		result += char(masked | size);
	}
	if (!masked) return result + payload;
	const auto key = WindowPayload(mask);
	for (auto i = 0; i != size; ++i) payload[i] = char(payload[i] ^ key[i % 4]);
	return result + key + payload;
}
void DoSocket(int client, const Shape &x, const char *kind, const std::string &text, const QByteArray &payload) {
	const auto mask = uint32(client * 0x01020408 + payload.size());
	printf("> ws %d %d %d %d %u %s %s\n", client, x.cut, x.first, x.form, mask, kind, text.c_str());
	DoCome(client, Shaped(payload, x, mask), x.cut);
}
void Text(int client, const std::string &text, const Shape &x = {}) { DoSocket(client, x, "text", text, QByteArray::fromStdString(text)); }
void Filler(int client, int size, const Shape &x) { DoSocket(client, x, "fill", std::to_string(size), QByteArray(size, ' ')); }
void Binary(int client, const std::vector<Piece> &list, const Shape &x = { 0x82 }) {
	auto text = std::string();
	auto bytes = QByteArray();
	for (const auto &piece : list) {
		text += (text.empty() ? "" : ",") + std::to_string(piece.type) + ":" + std::to_string(piece.stream) + ":" + std::to_string(piece.size) + ":" + std::to_string(piece.seed);
		bytes += Raw(piece);
	}
	DoSocket(client, x, "frames", text, bytes);
}
// The system takes what we wrote, also what we write because of that.
void Drain(int client, int size, int times = 1) {
	printf("> drain %d %d %d\n", client, size, times);
	for (auto i = 0; i != times; ++i) {
		if (!Sockets.contains(client) || !Sockets[client]->take(size)) break;
	}
	Done();
}
void Leave(int client) {
	printf("> leave %d\n", client);
	if (Sockets.contains(client)) Sockets[client]->leave();
	Done();
}
constexpr auto kAll = 1 << 30;
std::string Local() { return "127.0.0.1:" + std::to_string(40000 + LastPort); }
std::string PageRequest() { return "GET / HTTP/1.1|Host: " + Local() + "|Accept: */*||"; }
std::string SocketRequest() {
	return "GET /transport HTTP/1.1|Host: " + Local() + "|Connection: keep-alive, Upgrade|Upgrade: websocket|Origin: http://" + Local()
		+ "|Sec-WebSocket-Version: 13|Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==||";
}
std::string Auth(const std::string &browser = "Some Browser 1") { return "{\"t\":\"auth\",\"token\":\"" + Link + "\",\"browser\":\"" + browser + "\"}"; }

void GuestStep(int client) {
	switch (Guests[client]++) {
	case 0: return Http(client, SocketRequest());
	case 1: return Text(client, Auth());
	case 2: return Binary(client, { { 0x11 } });
	}
	Drain(client, 1 + Pick(3000000), 1 + Pick(3));
}
// Opens the browser, which comes in.
int Guest(int steps) {
	Browse(Used);
	const auto client = Join();
	for (auto i = 0; i != steps; ++i) GuestStep(client);
	return client;
}

// Answers writes, also those that come because of an answer.
void Ack(int page, int times) {
	printf("> ack %d %d\n", page, times);
	DoAck(page, times);
	Done();
}
void Loaded(int page, bool ok) {
	printf("> loaded %d %d\n", page, ok ? 1 : 0);
	const auto i = Pages.find(page);
	if (i != Pages.end() && i->second.done) {
		const auto handler = i->second.done;
		handler(ok);
	}
	Done();
}
// Streams that open and close again.
void Churn(int page, int times) {
	printf("> churn %d %d\n", page, times);
	for (auto i = 0; i != times; ++i) {
		DoOpen(++LastStream);
		DoAck(page, 9);
		Transport::Instance()->closeStream(LastStream);
		Settle();
		DoAck(page, 9);
	}
	Done();
}

std::string Nonce(int page) {
	const auto &url = Pages[page].url;
	return url.substr(url.find("#android=") + 9);
}
std::string Init(int page) { return "c{\"t\":\"tproxy-android-init\",\"v\":1,\"nonce\":\"" + Nonce(page) + "\"}"; }

void Step(int page) {
	const auto stage = Pages[page].stage++;
	switch (stage) {
	case 0: return Message(page, "h");
	case 1: return Message(page, Init(page));
	case 2: return Ack(page, 1);
	case 3: return Frames(page, { { 0x11 } });
	}
	Ack(page, 1 + Pick(20));
}
void Ready(int page) { for (auto i = 0; i != 4; ++i) Step(page); }

constexpr auto kFroms = 15;
constexpr auto kFlaws = 41;
void Flaw(int page, int i) {
	const auto url = Pages[page].url;
	const std::string froms[] = {
		"-", "https://proxy.example.com/", "https://proxy.example.com:443/", "https://proxy.example.com:444/",
		"http://proxy.example.com/", "https://user@proxy.example.com/", "https://evil.example/", "https://proxy.example.com/a/b-c_d/",
		"https://proxy.example.com/other", "https://proxy.example.com/#x", "https://proxy.example.com/?bridge=x",
		url.substr(0, url.find('#')), url + "x", "about:blank", "https://PROXY.example.com/",
	};
	const std::string texts[] = {
		"hh", "f", "a", "a1", "a99", "ax", "x", "b", "b!", "bAAAA", "bEQAAAAAAAAA=", "b%%", "c", "c[]", "c{", "c{\"t\":\"close\"}", "c{\"t\":1}", "c{}",
		"c{\"t\":\"status\",\"state\":\"failed\"}", "c{\"t\":\"status\"}", "c{\"t\":\"status\",\"state\":\"connected\"}",
		"c{\"t\":\"status\",\"state\":\"reconnecting\"}", "c{\"t\":\"tproxy-android-init\",\"v\":2}", "c{\"t\":\"tproxy-android-init\",\"v\":1,\"nonce\":\"x\"}",
		"c{\"t\":\"traffic\",\"up\":5,\"down\":7}", Init(page),
	};
	static_assert(std::size(froms) == kFroms && kFroms + std::size(texts) == kFlaws);
	if (i < std::size(froms)) Message(page, "h", froms[i]); else Message(page, texts[i - std::size(froms)]);
}

constexpr auto kRequests = 39;
void BadRequest(int client, int i) {
	const auto host = "Host: " + Local() + "|";
	const auto with = [](std::string from, const std::string &what, const std::string &to) {
		const auto at = from.find(what);
		Expects(at != std::string::npos);
		return from.replace(at, what.size(), to);
	};
	const auto page = PageRequest();
	const auto socket = SocketRequest();
	const std::string list[] = {
		"||", " ||", "GET / HTTP/1.0|" + host + "|", "POST / HTTP/1.1|" + host + "|", "GET  / HTTP/1.1|" + host + "|", "  GET / HTTP/1.1  |" + host + "|", "get / HTTP/1.1|" + host + "|",
		"GET / HTTP/1.1||", "GET / HTTP/1.1|Host: localhost:40001||", "GET / HTTP/1.1|Host: evil.example||", "GET / HTTP/1.1|Host: 127.0.0.1||",
		"GET / HTTP/1.1|" + host + host + "|", "GET / HTTP/1.1|" + host + "hOST: x||", "GET / HTTP/1.1|" + host + "none||", "GET / HTTP/1.1|" + host + ": none||", "GET / HTTP/1.1|" + host + " : none||",
		"GET / HTTP/1.1|" + host + "Content-Length: 0||", "GET / HTTP/1.1|" + host + "Transfer-Encoding: x||", "GET / HTTP/1.1|  hoSt :  " + Local() + "  ||", "GET / HTTP/1.1^" + host + "|",
		"GET /? HTTP/1.1|" + host + "|", "GET /transport HTTP/1.1|" + host + "|", page + page,
		with(socket, "Upgrade: websocket", "Upgrade: WebSocket"), with(socket, "Upgrade: websocket", "Upgrade: h2c"), with(socket, "keep-alive, Upgrade", "keep-alive"), with(socket, "keep-alive, Upgrade", " UPGRADE ,x"),
		with(socket, "keep-alive, Upgrade", "upgraded"), with(socket, "Version: 13", "Version: 8"), with(socket, "Origin: http", "Origin: https"), with(socket, "Origin: http://127.0.0.1", "Origin: http://localhost"),
		with(socket, "Origin", "Other"), with(socket, "bXBsZSBub25jZQ==", "bXBsZSBub25j"), with(socket, "dGhl", "dG!l"), with(socket, "dGhl", "dG-l"), with(socket, "Sec-WebSocket-Key", "Key"), with(socket, "dGhl", "+/hl"),
		with(socket, "/transport", "/transport/"), with(socket, "GET", "PUT"),
	};
	static_assert(std::size(list) == kRequests);
	Http(client, list[i]);
}

constexpr auto kMessages = 41;
void BadMessage(int client, int i) {
	const auto text = [&](const std::string &text, const Shape &x = {}) { return [=] { Text(client, text, x); }; };
	const auto fill = [&](int size, const Shape &x) { return [=] { Filler(client, size, x); }; };
	const auto state = [&](const char *value) { return text(std::string("{\"t\":\"status\",\"state\":\"") + value + "\"}"); };
	const Fn<void()> list[] = {
		text("{}"), text("[]"), text("{"), text(""), text("{\"t\":\"auth\"}"), text("{\"t\":\"auth\",\"token\":\"\"}"), text("{\"t\":\"auth\",\"token\":\"x\"}"), text(Auth("Other")), text("{\"t\":\"status\"}"),
		state("failed"), state("connecting"), state("reconnecting"), state("connected"), state("other"),
		text("{}", { 0x81, 1 }), text("{}", { 0xC1 }), text("{}", { 0x91 }), fill(5, { 0x82, 2 }), fill(5, { 0x82, 3 }), fill(5, { 0x82, 4 }), fill(125, { 0x82, 2 }), fill(65535, { 0x82, 3 }), fill(126, { 0x89 }), fill(5, { 0x09 }), fill(5, { 0x83 }), fill(5, { 0x8B }),
		fill(0, { 0x89 }), fill(125, { 0x89 }), fill(9, { 0x8A }), fill(0, { 0x88 }), fill(1, { 0x88 }), fill(2, { 0x88 }), fill(125, { 0x88 }), fill(5, { 0x80 }), fill(5, { 0x00 }), fill(0, { 0x82 }), fill(3, { 0x82 }),
		fill(2097152, { 0x81 }), fill(2097153, { 0x82 }), [=] { Binary(client, { { 0x1F } }); }, [=] { Binary(client, { { 0x05, 0, 3 }, { 0x11 } }); },
	};
	static_assert(std::size(list) == kMessages);
	list[i]();
}

uint32 AnyStream() { return 1 + Pick(LastStream ? LastStream : 1); }

Piece AnyPiece() {
	const auto id = AnyStream();
	const auto seed = uint32(Pick(256));
	const int sizes[] = { 1, 90, 1000, 65536, 262144, 300000, 1048576 };
	const uint32 amounts[] = { 1, 1000, 65536, 262144, 4194304, 4294967295u };
	const auto what = Pick(60);
	if (what < 32) return { 0x02, id, sizes[Pick(std::size(sizes))], seed };
	if (what < 46) return { 0x04, id, 4, amounts[Pick(std::size(amounts))] };
	if (what < 50) return { 0x05, 0, int(Pick(65)), seed };
	if (what < 54) return { 0x03, id };
	const Piece bad[] = {
		{ 0x02, id, 0 }, { 0x04, id, 4, 0 }, { 0x04, id, 5 }, { 0x05, 0, 65 }, { 0x03, id, 1 }, { 0x1F }, { 0x11 }, { 0x01, id }, { 0x10 },
		{ 0x02, LastStream + 1, 1 }, { 0x02, 0, 1 }, { 0x06, 0, 1 }, { 0x05, id, 1 },
	};
	return Pick(4) ? Piece{ 0x05, 0, 8, seed } : bad[Pick(std::size(bad))];
}

void AnyGuestStep() {
	const int sizes[] = { 1, 100, 70000, 3000000, kAll };
	const auto client = 1 + int(Pick(LastSocket + 1));
	const auto last = LastSocket;
	const auto what = Pick(100);
	if (!Transport::Instance() || what < 3) {
		Browse(Pick(9) ? Used : int(Pick(std::size(Hosts))));
	} else if (what < 13) {
		if (!Listening) Browse(Used);
		if (Join() && Pick(3)) GuestStep(LastSocket);
	} else if (what < 45) {
		if (last) GuestStep(last);
	} else if (what < 65) {
		if (Guests[last] < 3) return;
		auto list = std::vector<Piece>(1 + Pick(3));
		for (auto &x : list) x = AnyPiece();
		Binary(last, list, { 0x82, 0, int(Pick(2) * Pick(20)) });
	} else if (what < 85) {
		Drain(Pick(3) ? last : client, sizes[Pick(std::size(sizes))], 1 + Pick(4));
	} else if (what < 88) {
		Leave(Pick(3) ? last : client);
	} else if (what < 90) {
		Http(client, PageRequest(), Pick(30));
	} else if (what < 92) {
		BadRequest(client, Pick(kRequests));
	} else if (what < 97) {
		BadMessage(Pick(3) ? last : client, Pick(kMessages));
	} else if (what < 98) {
		Refuse(!Pick(3));
	} else {
		Toggle();
	}
}

void AnyStep() {
	const int64 waits[] = { 1, 19, 20, 21, 199, 200, 1000, 1000, 2000, 2999, 3000, 9999, 10000, 30000 };
	const int sizes[] = { 1, 500, 500, 30000, 65535, 65536, 65537, 200000, 1048576, 3000000 };
	const auto page = (LastPage && !Pick(3)) ? 1 + int(Pick(LastPage)) : LastPage;
	const auto here = page && Pages.contains(page) && Pages[page].message;
	const auto stage = here ? Pages[page].stage : 0;
	const auto what = Pick(100);
	if (!Pick(3)) return AnyGuestStep();
	if (!Transport::Instance() || what < 1) {
		Use(Pick(std::size(Hosts)));
	} else if (what < 2) {
		Off();
	} else if (what < 3) {
		Break(!Pick(3));
	} else if (what < 35) {
		if (here) Step(page); else Pass(2000);
	} else if (what < 55) {
		if (stage < 4) return;
		auto list = std::vector<Piece>(1 + Pick(3));
		for (auto &x : list) x = AnyPiece();
		Frames(page, list);
	} else if (what < 70) {
		Send(AnyStream(), sizes[Pick(std::size(sizes))], Pick(256));
	} else if (what < 77) {
		const auto id = AnyStream();
		const auto owed = Owed[id];
		if (owed > 0) Grant(id, (Pick(2) || owed < 3) ? owed : owed / 3);
		else if (!Pick(20)) Grant(id, 1);
	} else if (what < 82) {
		Open();
	} else if (what < 84) {
		CheckProxy(Pick(std::size(Hosts)));
	} else if (what < 88) {
		Close(AnyStream());
	} else if (what < 98) {
		Pass(waits[Pick(std::size(waits) - (Pick(6) ? 3 : 0))]);
		if (here && Pick(8)) Message(page, "h");
	} else if (here) {
		if (Pick(5)) Flaw(page, Pick(kFlaws)); else Loaded(page, Pick(2));
	}
}

void All() {
	{
		Begin("good", 1);
		Use(0);
		Open();
		Loaded(1, true);
		Ready(1);
		Send(1, 64);
		Send(1, 100);
		Ack(1, 9);
		Open();
		Frames(1, { { 0x02, 1, 100, 5 }, { 0x05, 0, 8, 1 }, { 0x02, 2, 70000, 6 } });
		Grant(1, 100);
		Grant(2, 70000);
		Pass(19);
		Pass(1);
		Ack(1, 9);
		Close(1);
		Frames(1, { { 0x02, 1, 3, 1 }, { 0x04, 1, 4, 9 }, { 0x03, 1 } });
		Frames(1, { { 0x03, 2 } });
		Send(2, 5);
		Off();
		Pass(200);
	}
	for (auto i = 1; i != 3; ++i) {
		Begin(("proxy-" + std::to_string(i)).c_str(), 10 + i);
		Use(i);
		Ready(1);
		Use(0);
		Use(0);
		Pass(200);
	}
	{
		// Three times nobody answers, then the original asks for the browser, and still tries again.
		Begin("silence", 20);
		Use(0);
		Open();
		for (auto i = 0; i != 12; ++i) Pass(10000);
	}
	{
		Begin("slow", 21);
		Use(0);
		for (auto i = 0; i != 6; ++i) {
			Message(1, "c{\"t\":\"status\",\"state\":\"connecting\"}");
			Pass(9000);
		}
	}
	{
		Begin("no-page", 22);
		Break(true);
		Use(0);
		Open();
		Pass(30000);
		Break(false);
		Pass(30000);
		Ready(1);
	}
	{
		// More waits than fits at once: 4 MiB, with room for the small frames.
		Begin("full", 23);
		Use(0);
		Ready(1);
		Open();
		Open();
		Frames(1, { { 0x04, 1, 4, 4294967295u }, { 0x04, 1, 4, 5 } });
		for (auto i = 0; i != 3; ++i) Send(1, 2000000, i);
		Send(2, 3);
		Ack(1, 40);
		Ack(1, 300);
		Send(1, 9000000);
	}
	{
		// The other side takes 4 MiB before it asks for more.
		Begin("window", 24);
		Use(0);
		Ready(1);
		Open();
		for (auto i = 0; i != 5; ++i) Send(1, 1000000, i);
		Ack(1, 1000);
		Frames(1, { { 0x04, 1, 4, 100 } });
		Ack(1, 5);
		for (auto i = 0; i != 5; ++i) Frames(1, { { 0x02, 1, 1048576, uint32(i) } });
	}
	{
		Begin("grants", 25);
		Use(0);
		Ready(1);
		Open();
		Frames(1, { { 0x02, 1, 262143, 1 }, { 0x02, 1, 2, 1 } });
		Grant(1, 262143);
		Grant(1, 1);
		Grant(1, 1);
		Pass(20);
		Ack(1, 9);
		Grant(1, 1);
	}
	{
		Begin("late-grant", 36);
		Use(0);
		Ready(1);
		Open();
		Ack(1, 9);
		Frames(1, { { 0x02, 1, 9, 1 } });
		Grant(1, 4);
		Pass(12);
		Grant(1, 5);
		Pass(7);
		Pass(1);
	}
	{
		// 512 frames go to the page, then 64 KiB wait, then it is too much.
		Begin("many-pings", 37);
		Use(0);
		Ready(1);
		Repeat(1, 1422, { 0x05, 0, 64 });
		Frames(1, { { 0x05 }, { 0x05 } });
		Frames(1, { { 0x05 } });
		Open();
		Pass(2000);
		Ready(2);
		Frames(2, { { 0x05, 0, 65 } });
	}
	{
		Begin("one-full", 26);
		Use(0);
		Open();
		for (auto i = 0; i != 209; ++i) Send(1, 40000, i);
		Send(1, 28608);
		Send(1, 1);
	}
	{
		Begin("many-small", 27);
		Use(0);
		Ready(1);
		for (auto i = 0; i != 470; ++i) Open();
		for (auto i = 0; i != 60; ++i) Send(1 + i, 70000);
		Ack(1, 3000);
	}
	{
		Begin("too-many-small", 28);
		Use(0);
		Ready(1);
		for (auto i = 0; i != 1600; ++i) Open();
		Pass(1);
	}
	{
		// 64 MiB for all.
		Begin("all-full", 29);
		Use(0);
		for (auto i = 0; i != 9; ++i) Open();
		for (auto i = 0; i != 9; ++i) Send(1 + i, 8000000);
		Close(1);
		Send(9, 8000000);
	}
	{
		Begin("stuck", 30);
		Use(0);
		Ready(1);
		Open();
		for (auto i = 0; i != 4; ++i) {
			Pass(3000);
			Message(1, "h");
		}
	}
	{
		Begin("forgotten-stream", 31);
		Use(0);
		Ready(1);
		Churn(1, 4096);
		Frames(1, { { 0x03, 1 } });
		Churn(1, 1);
		Frames(1, { { 0x03, 1 } });
	}
	{
		Begin("old-timer", 32);
		Use(0);
		Message(1, "f");
		Use(1);
		Message(2, "f");
		Use(0);
		Pass(1000);
		Message(3, "f");
		for (auto i = 0; i != 5; ++i) Pass(1000);
	}
	{
		Begin("bye", 33);
		Use(0);
		Ready(1);
		Open();
		Frames(1, { { 0x1F }, { 0x05, 0, 1 } });
		Open();
		Pass(2000);
		Ready(2);
	}
	{
		Begin("sizes", 34);
		Use(0);
		Long(1, 2 * 1024 * 1024);
		Ready(1);
		Long(1, 2 * 1024 * 1024 + 1);
	}
	{
		// A piece that is partly sent takes nothing more.
		Begin("part", 38);
		Use(0);
		Ready(1);
		Open();
		for (auto i = 0; i != 4; ++i) Send(1, 1048576 - (i ? 0 : 100));
		Ack(1, 1000);
		Send(1, 200);
		Ack(1, 9);
		Send(1, 50);
		Send(1, 60);
		Frames(1, { { 0x04, 1, 4, 1000 } });
		Ack(1, 9);
	}
	{
		Begin("batch", 39);
		Use(0);
		Ready(1);
		Open();
		Open();
		Close(1);
		Repeat(1, 4096, { 0x03, 1 });
		Repeat(1, 1, { 0x02, 2, 1048576 });
		Repeat(1, 4097, { 0x03, 1 });
		Pass(2000);
		Ready(2);
		Open();
		Repeat(2, 1, { 0x02, 3, 1048577 });
	}
	{
		Begin("browser", 40);
		Toggle();
		Use(1);
		Open();
		Send(1, 64);
		Browse(0);
		const auto tab = Guest(0);
		Http(tab, PageRequest());
		Drain(tab, 100);
		Drain(tab, kAll);
		const auto client = Join();
		for (auto i = 0; i != 2; ++i) GuestStep(client);
		Drain(client, kAll);
		Text(client, "{\"t\":\"status\",\"state\":\"connected\"}");
		GuestStep(client);
		Text(client, "{\"t\":\"status\",\"state\":\"connected\"}");
		Drain(client, kAll);
		Open();
		Binary(client, { { 0x02, 1, 100, 5 }, { 0x05, 0, 8, 1 }, { 0x02, 2, 70000, 6 } });
		Grant(2, 70000);
		Pass(20);
		Send(2, 200000);
		Close(1);
		Drain(client, 5, 3);
		Drain(client, kAll);
		Leave(client);
		Open();
		Off();
	}
	for (const auto was : { 0, 1, 2, 3, 4 }) {
		// The page works again while the browser is somewhere.
		Begin("page-again", 41 + was);
		Use(0);
		Open();
		const auto client = Guest(was);
		if (was == 4) Drain(client, kAll);
		Ready(1);
		Text(client, "{}");
		Drain(client, kAll);
		Pass(10000);
		Guest(2);
		Off();
	}
	{
		// It never reads the goodbye.
		Begin("page-again-stuck", 70);
		Use(0);
		const auto client = Guest(3);
		Ready(1);
		// A person can ask for the browser when nobody needs it.
		Drain(Guest(2), kAll);
		Pass(9999);
		Pass(1);
		Drain(client, kAll);
	}
	{
		// The new tab begins anew: no old frames, and no old streams.
		Begin("new-tab", 73);
		Toggle();
		Use(0);
		Open();
		const auto client = Guest(3);
		Send(1, 4194304);
		Binary(client, std::vector<Piece>(1000, { 0x05, 0, 64 }));
		Close(1);
		const auto next = Guest(3);
		Drain(next, kAll);
		Binary(next, { { 0x03, 1 } });
	}
	{
		// Without pages nobody tries them again.
		Begin("browser-failed", 74);
		Toggle();
		Use(0);
		BadMessage(Guest(3), 9);
		Drain(LastSocket, kAll);
		Pass(40000);
	}
	{
		Begin("browser-idle", 71);
		Toggle();
		Use(0);
		Open();
		const auto client = Guest(3);
		Drain(client, kAll);
		Pass(30000);
		Pass(30000);
		Send(1, 100);
		Pass(29999);
		Pass(1);
	}
	{
		// The page fails again and again, and the browser goes on.
		Begin("browser-and-page", 72);
		Use(0);
		Open();
		const auto client = Guest(3);
		for (auto i = 1; i != 5; ++i) {
			Message(LastPage, "f");
			Pass(10000);
			Drain(client, kAll);
		}
		Send(1, 100);
		Message(LastPage, "h");
		Leave(client);
	}
	for (const auto was : { 0, 1, 2, 3 }) {
		// A second tab, and the proxy changes.
		Begin("two-tabs", 46 + was);
		Use(0);
		Open();
		const auto first = Guest(was);
		const auto second = Guest(3);
		Open();
		Text(first, "{\"t\":\"status\",\"state\":\"connected\"}");
		Drain(first, kAll);
		Drain(second, kAll);
		Send(2, 10);
		Use(1);
		Drain(second, kAll);
		Guest(3);
	}
	{
		Begin("links", 50);
		Use(0);
		Refuse(true);
		Browse(0);
		Refuse(false);
		Browse(0);
		Pass(100000);
		const auto old = Auth();
		const auto one = Guest(1);
		Text(one, old);
		Drain(one, kAll);
		Pass(299999);
		const auto two = Join();
		GuestStep(two);
		const auto late = Auth();
		Pass(1);
		Text(two, late);
		Drain(two, kAll);
		const auto three = Guest(2);
		const auto used = Auth();
		Guest(1);
		Text(LastSocket, used);
		Pass(9999);
		Pass(1);
		Pass(20000);
		Drain(three, kAll);
	}
	{
		Begin("many-clients", 51);
		Use(0);
		Browse(0);
		for (auto i = 0; i != 34; ++i) Join();
		Leave(3);
		Join();
		Join();
		Pass(9999);
		Pass(1);
	}
	for (const auto stage : { 1, 2, 3 }) {
		// Nobody says that the site works, or the system takes nothing.
		Begin("browser-stuck", 52 + stage);
		Toggle();
		Use(0);
		Open();
		const auto client = Guest(stage);
		Pass(10000);
		Drain(client, 1);
		Pass(19999);
		Pass(1);
		Send(1, 100);
		Pass(9999);
		Pass(1);
		Pass(30000);
		Drain(client, kAll);
		Guest(3);
	}
	{
		// 4 MiB for the socket with its headers, and room in it for the small frames.
		Begin("browser-full", 56);
		Toggle();
		Use(0);
		Open();
		Open();
		const auto client = Guest(3);
		Drain(client, kAll);
		Binary(client, { { 0x04, 1, 4, 4294967295u } });
		for (auto i = 0; i != 3; ++i) Send(1, 2000000, i);
		Send(2, 3);
		Drain(client, 65546);
		Drain(client, 100, 9);
		for (auto i = 0; i != 3; ++i) Binary(client, std::vector<Piece>(400, { 0x05, 0, 64 }));
		Filler(client, 125, { 0x89 });
		Drain(client, 1000, 3);
		Drain(client, 1000000, 9);
	}
	for (const auto room : { 73, 74 }) {
		// A small frame of 72 bytes, with 2 for the WebSocket.
		Begin("browser-last-bytes", room);
		Toggle();
		Use(0);
		Open();
		const auto client = Guest(3);
		Send(1, 4194304);
		const auto left = [=] { return 4194304 - int(Sockets[client]->bytesToWrite()); };
		Binary(client, std::vector<Piece>(left() / 74, { 0x05, 0, 64 }));
		if (left() < room) Drain(client, room - left()); else Filler(client, left() - room - 2, { 0x89 });
		Binary(client, { { 0x05, 0, 64 } });
		Binary(client, { { 0x05, 0, 64 } });
		Drain(client, kAll);
	}
	for (const auto full : { false, true }) {
		// Too many small frames, and then a small one of the WebSocket itself.
		Begin("browser-pings", 57 + (full ? 1 : 0));
		Toggle();
		Use(0);
		Open();
		const auto client = Guest(3);
		Send(1, 4194304);
		if (full) for (auto i = 0; i != 7; ++i) Binary(client, std::vector<Piece>(125, { 0x05, 0, 64 }));
		for (auto i = 0; i != 900; ++i) {
			if (!Sockets.contains(client) || !Listening && full && i > 80) break;
			Filler(client, 125, { 0x89 });
		}
		Binary(client, std::vector<Piece>(900, { 0x05, 0, 64 }));
		Drain(client, kAll);
		Guest(3);
	}
	{
		Begin("pieces", 59);
		Use(0);
		const auto client = Guest(1);
		const auto auth = Auth();
		Text(client, auth.substr(0, 20), { 0x01 });
		Filler(client, 5, { 0x89 });
		Text(client, auth.substr(20, 10), { 0x00, 0, 3 });
		Text(client, auth.substr(30), { 0x80, 0, 9 });
		Filler(client, 5, { 0x89 });
		Binary(client, { { 0x11 } }, { 0x82, 0, 1 });
		Binary(client, { { 0x05, 0, 60000 } }, { 0x82, 0, 3 });
		const auto other = Guest(3);
		Filler(other, 2000000, { 0x02 });
		Filler(other, 97152, { 0x00 });
		Filler(other, 1, { 0x00 });
		Drain(other, kAll);
		const auto third = Guest(3);
		Filler(third, 5, { 0x02 });
		Filler(third, 5, { 0x02 });
		const auto large = Guest(3);
		Binary(large, { { 0x02, 9, 65535 } });
		const auto small = Guest(1);
		Filler(small, 60000, { 0x89 });
	}
	{
		Begin("names", 60);
		Use(2);
		const auto cyrillic = std::string("\xd0\x96");
		const auto smile = std::string("\xf0\x9f\x98\x80");
		auto text = std::string();
		for (auto i = 0; i != 100; ++i) text += cyrillic;
		for (auto i = 0; i != 100; ++i) text += smile;
		for (const auto &name : { text, std::string(200, 'x'), std::string() }) {
			const auto client = Guest(1);
			Text(client, Auth(name));
			Binary(client, { { 0x11 } });
		}
	}
	for (const auto size : { 16384, 16385, 40000 }) {
		Begin("long-request", 61);
		Use(0);
		const auto client = Guest(0);
		Http(client, "GET / HTTP/1.1|Host: " + Local() + "|X: " + std::string(size - 45, 'x') + "||");
		Drain(client, kAll);
		const auto other = Join();
		Blob(other, size);
		Http(other, "||");
	}
	{
		Begin("together", 62);
		Use(0);
		const auto client = Guest(0);
		Http(client, SocketRequest() + "x", 20);
		Http(client, "yz");
		const auto other = Join();
		Http(other, PageRequest(), 5);
		Http(other, PageRequest());
	}
	{
		Begin("toggle", 63);
		Use(0);
		Open();
		Ready(1);
		Toggle();
		Guest(3);
		Toggle();
		Ready(2);
		Toggle();
		Pass(2000);
		Off();
		Toggle();
		Toggle();
		Use(1);
		Toggle();
		Message(3, "f");
		Toggle();
		Pass(2000);
		Toggle();
	}
	for (auto i = 0; i != kRequests; ++i) {
		Begin(("request-" + std::to_string(i)).c_str(), 64);
		Use(0);
		const auto client = Guest(0);
		BadRequest(client, i);
		Drain(client, kAll);
	}
	for (const auto steps : { 1, 2, 3 }) {
		for (auto i = 0; i != kMessages; ++i) {
			Begin(("message-" + std::to_string(i)).c_str(), 65);
			Use(0);
			Open();
			if (steps == 3) Toggle();
			const auto client = Guest(steps);
			BadMessage(client, i);
			Open();
			Drain(client, kAll);
			Filler(client, 3, { 0x89 });
			Pass(2000);
		}
	}
	for (const auto used : { 0, 1, 2, 3 }) {
		// With no proxy, with this one before and after its page works, and with another one.
		Begin(("check-" + std::to_string(used)).c_str(), 80);
		if (used) Use(used == 3 ? 1 : 0);
		if (used > 1) Ready(1);
		const auto id = CheckProxy(0);
		const auto page = LastPage;
		if (used != 2) Ready(page);
		Send(id, 100);
		Ack(page, 9);
		Frames(page, { { 0x02, id, 300000 }, { 0x04, id, 4, 1000 } });
		Grant(id, 1000);
		Pass(20);
		Ack(page, 9);
		if (used) Open();
		Close(id);
		Message(page, "h");
		Pass(199);
		Pass(1);
		Pass(30000);
	}
	for (const auto broken : { false, true }) {
		Begin("check-none", 84);
		if (broken) Break(true); else Toggle();
		CheckProxy(0);
		Use(1);
		CheckProxy(1);
		if (broken) Break(false); else Toggle();
		const auto id = CheckProxy(1);
		Pass(2000);
		Close(id);
	}
	for (const auto steps : { 0, 1, 2, 3, 4 }) {
		// It ends by itself at any time, or nobody answers.
		Begin("check-ends", 86 + steps);
		Use(1);
		const auto first = CheckProxy(0);
		const auto page = LastPage;
		for (auto i = 0; i != steps; ++i) Step(page);
		Send(first, 5);
		Close(first);
		Pass(200);
		const auto second = CheckProxy(0);
		for (auto i = 0; i != steps; ++i) Step(page + 1);
		Send(second, 5);
		Pass(9999);
		Pass(1);
		Pass(20000);
		Pass(30000);
		Send(second, 5);
		Close(second);
		Pass(200);
	}
	for (const auto what : { 0, 1, 2, 3 }) {
		Begin("check-fails", 92 + what);
		Use(1);
		const auto id = CheckProxy(0);
		const auto page = LastPage;
		Ready(page);
		if (what == 0) Loaded(page, false);
		if (what == 1) Frames(page, { { 0x10 } });
		if (what == 2) Frames(page, { { 0x1F } });
		if (what == 3) Frames(page, { { 0x02, id, 0 } });
		Send(id, 5);
		Frames(page, { { 0x05, 0, 8 } });
		Pass(5000);
		Close(id);
		Pass(200);
	}
	{
		// Two at once, while the settings change.
		Begin("checks", 97);
		const auto first = CheckProxy(0);
		const auto second = CheckProxy(2);
		Ready(1);
		Use(0);
		Ready(2);
		Send(first, 100);
		Send(second, 200);
		Frames(1, { { 0x02, first, 1000 } });
		Frames(2, { { 0x02, second, 1000 } });
		Grant(second, 1000);
		Grant(first, 1000);
		Toggle();
		Pass(20);
		Off();
		Ack(2, 9);
		Ack(1, 9);
		Close(first);
		Send(second, 7);
		Pass(200);
		Close(second);
		Pass(200);
	}
	for (const auto steps : { 0, 1, 3, 4 }) {
		for (auto i = 0; i != kFlaws; ++i) {
			// Who speaks matters at any time in the same way.
			const auto from = (i < kFroms);
			if (from && (steps & 1)) continue;
			Begin(("flaw-" + std::to_string(i)).c_str(), 100 + steps);
			Use((from && steps) ? 1 : 0);
			for (auto j = 0; j != steps; ++j) Step(1);
			Flaw(1, i);
			Step(1);
			Pass(2000);
		}
	}
}

void Any(uint64 seed) {
	Begin("random", seed);
	if (Pick(2)) Toggle(); // Without pages the browser gets further.
	Use(Pick(std::size(Hosts)));
	for (auto i = 0; i != 60; ++i) AnyStep();
}

} // namespace

int main(int argc, char *argv[]) {
	auto application = QCoreApplication(argc, argv);
	ScriptRandom();
	auto lifetime = rpl::lifetime();
	Transport::StateChanges() | rpl::on_next([=](const Transport::StateChange &change) {
		const char *names[] = { "idle", "browser", "connecting", "connected", "failed" };
		Say("state %s %s %s", change.proxy.webAddress().toUtf8().constData(), names[int(change.state)], change.browser.isEmpty() ? "-" : change.browser.toUtf8().constData());
	}, lifetime);
	if (argc > 1) {
		for (auto i = 2; i + 1 < argc; i += 2) {
			const auto seed = std::stoull(argv[i]);
			for (auto j = 0; j != std::stoi(argv[i + 1]); ++j) Any(seed * 1000003 + j);
		}
	} else {
		printf("script %s\n", Hex(BridgeScript()).c_str());
		All();
	}
	fflush(stdout);
	_exit(0);
}
