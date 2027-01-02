// Writes resolve.txt: how the original finds the addresses of a proxy that has a name, and how a connection goes through
// them. Nothing here reaches the network. The commands are
//   tools/original td_mtproto,td_scheme pkg/mtp/fixtures/resolve.cpp > pkg/mtp/fixtures/resolve.txt
//   pkg/mtp/fixtures/seeds.sh names 300 11 12 13 14 15
// Lines that start with ">" are what happened, the others are what the original did.
#include "original.h"

#include <QtCore/QMutex>

#include "mtproto/connection_abstract.h"
#include "mtproto/connection_tcp.h"
#include "mtproto/connection_http.h"
#include "mtproto/mtp_instance.h"
#include "mtproto/session.h"
#include "../../out/Telegram/Telegram_autogen/QMYL6IM7TV/moc_connection_abstract.cpp"
#include "../../out/Telegram/Telegram_autogen/QMYL6IM7TV/moc_mtp_instance.cpp"
#include "web.h"

void Ask(const QString &host) { printf("ask %s\n", Hex(host.toUtf8()).c_str()); }
void Good(const QString &host, const QString &ip) {
	printf("good %s %s\n", Hex(host.toUtf8()).c_str(), Hex(ip.toUtf8()).c_str());
}

#define private public
// Only a signal of the instance is real here. These two are its methods.
#define resolveProxyDomain(host) objectName(); Ask(host)
#define setGoodProxyDomain(host, ip) objectName(); Good(host, ip)
#include "mtproto/connection_abstract.cpp"
#include "mtproto/connection_resolving.cpp"
#undef resolveProxyDomain
#undef setGoodProxyDomain
#include "mtproto/details/mtproto_domain_resolver.cpp"
#undef private

using namespace MTP;
using namespace MTP::details;

namespace {

uint32 Any(uint32 till) {
	uint64 value = 0;
	DrawRandom(reinterpret_cast<uchar*>(&value), sizeof(value));
	return uint32(value % till);
}

std::string Text(const QString &value) { return Hex(value.toUtf8()); }

std::string List(const QStringList &list) {
	auto result = std::string();
	for (const auto &item : list) result += (result.empty() ? "" : ",") + Text(item);
	return result.empty() ? "-" : result;
}

// The answers of a DNS server, good and bad ones.
const QByteArray Answers[] = {
	"",
	"no json",
	"[]",
	"{}",
	R"({"Status":3})",
	R"({"Answer":{}})",
	R"({"Answer":[]})",
	R"({"Answer":[1,{"TTL":5},{"data":7}]})",
	R"({"Status":0,"Answer":[{"name":"a.","type":1,"TTL":60,"data":"10.0.0.1"}]})",
	R"({"Status":0,"Answer":[{"name":"a.","type":1,"TTL":299,"data":"10.0.0.1"},{"name":"a.","type":1,"TTL":3,"data":"10.0.0.2"}]})",
	R"({"Answer":[{"data":"10.0.0.3"}]})",
	R"({"Answer":[{"data":"10.0.0.2","TTL":20.6},{"data":"10.0.0.1","TTL":1000000}, 5, {"data":"b.example.","TTL":100,"type":5}]})",
	R"({"Answer":[{"data":"2001:db8::1","TTL":15}]})",
	R"({"Answer":[{"data":"2001:db8::1","TTL":"15"},{"data":"2001:db8::2","TTL":-4}]})",
	"\n{ \"Answer\" : [ { \"data\" : \"10.0.0.\\u0034\", \"TTL\" : 3e1 } ] } ",
	R"({"Answer":[{"data":"10.0.0.1","TTL":60}]} more)",
};

struct Resolving {
	DomainResolver resolver{ [](const QString &host, const QStringList &ips, crl::time expireAt) {
		printf("result %s %lld %s\n", Text(host).c_str(), (long long)expireAt, List(ips).c_str());
	} };

	void end() {
		Settle();
		Requests.sayDropped();
	}
	void resolve(const char *host) {
		printf("> resolve %s\n", Hex(QByteArray(host)).c_str());
		resolver.resolve(QString::fromUtf8(host));
		end();
	}
	void wait(int ms) {
		printf("> wait %d\n", ms);
		Wait(ms);
		end();
	}
	void answer(int number, const QByteArray &body, bool ok = true) {
		printf("> answer %d %d %s\n", number, ok ? 1 : 0, Hex(body).c_str());
		Requests.open[number]->finish(ok, {}, body);
		end();
	}
};

void Begin(const char *what, const std::string &name, uint64 state) {
	Random = Script{ .state = state };
	Time = Timers();
	Requests = Web();
	printf("case %s %s %llu\n", what, name.c_str(), (unsigned long long)state);
}

void RandomNames(uint64 seed) {
	Begin("names", "random", seed);
	auto script = Random;
	// What the original draws must not depend on how the events are chosen.
	const auto any = [&](uint32 till) {
		std::swap(script, Random);
		const auto result = Any(till);
		std::swap(script, Random);
		return result;
	};
	script.state = seed * 7919 + 1;
	auto names = Resolving();
	for (auto i = 0; i != 40; ++i) {
		const auto what = any(10);
		if (what < 2) {
			names.resolve(any(3) ? "proxy.example" : "other.example");
		} else if (what < 5) {
			const uint32 steps[] = { 1, 799, 800, 801, 1600, 10000, 30000, 300000 };
			names.wait(steps[any(8)]);
		} else if (!Requests.open.empty()) {
			auto j = Requests.open.begin();
			std::advance(j, any(Requests.open.size()));
			names.answer(j->first, Answers[any(any(2) ? std::size(Answers) : 8)], any(4) != 0);
		}
	}
	Settle();
	Requests.dropped.clear();
}

void AllNames() {
	{
		Begin("names", "all-attempts", 1);
		auto names = Resolving();
		names.resolve("proxy.example");
		names.resolve("proxy.example");
		for (auto i = 0; i != 6; ++i) names.wait(800);
		for (auto i = 1; i != 13; ++i) names.answer(i, "");
		names.resolve("proxy.example");
	}
	auto number = 0;
	for (const auto &answer : Answers) {
		Begin("names", "answer-" + std::to_string(++number), 100 + number);
		auto names = Resolving();
		names.resolve("proxy.example");
		names.answer(1, answer);
		names.wait(10);
		names.answer(2, answer, false);
		names.wait(9000);
		names.resolve("proxy.example");
		names.wait(300000);
	}
	{
		// What an address of a page makes of a strange name.
		Begin("names", "strange", 200);
		auto names = Resolving();
		names.resolve("a b\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~z");
		names.resolve("\xd0\xbf\xd1\x80\xd0\xbe\xd0\xba\xd1\x81\xd0\xb8.\xd1\x80\xd1\x84 \xf0\x9f\x98\x80");
		names.resolve("");
	}
	Settle();
}

struct FakeChild;
struct Children {
	FakeChild *now = nullptr;
	int last = 0;
} Child;

struct FakeChild : AbstractConnection {
	explicit FakeChild(const ProxyData &proxy) : AbstractConnection(QThread::currentThread(), proxy), number(++Child.last) {
		Child.now = this;
		printf("child %d %s\n", number, Text(proxy.host).c_str());
	}
	~FakeChild() { if (Child.now == this) Child.now = nullptr; }
	ConnectionPointer clone(const ProxyData &proxy) override { return ConnectionPointer::New<FakeChild>(proxy); }
	crl::time pingTime() const override { return 0; }
	crl::time fullConnectTimeout() const override { return 0; }
	void sendData(mtpBuffer &&buffer) override {}
	void disconnectFromServer() override {}
	void connectToServer(const QString &ip, int port, const bytes::vector &secret, int16 dc) override {
		connecting = true;
		printf("start %d\n", number);
	}
	void timedOut() override { printf("timeout %d\n", number); }
	bool isConnected() const override { return false; }
	int32 debugState() const override { return 0; }
	QString transport() const override { return {}; }
	QString tag() const override { return {}; }
	int number = 0;
	bool connecting = false;
};

struct Connecting {
	Instance *instance = nullptr;
	std::unique_ptr<ResolvingConnection> connection;
	bool over = false;
	QString host = "proxy.example";

	Connecting(const QStringList &ips, int64 expire, ProxyData::Type type = ProxyData::Type::Socks5) {
		// Everything but the signal of this object is missing.
		instance = reinterpret_cast<Instance*>(new (operator new(sizeof(Instance))) QObject());
		Child = {};
		auto proxy = ProxyData{ .type = type, .host = host, .port = 443 };
		for (const auto &ip : ips) proxy.resolvedIPs.push_back(ip);
		proxy.resolvedExpireAt = expire;
		printf("> new %s %lld\n", List(ips).c_str(), (long long)expire);
		auto child = ConnectionPointer::New<FakeChild>(proxy);
		connection = std::make_unique<ResolvingConnection>(instance, QThread::currentThread(), proxy, std::move(child));
		QObject::connect(connection.get(), &AbstractConnection::connected, [] { printf("connected\n"); });
		QObject::connect(connection.get(), &AbstractConnection::disconnected, [=, this] { printf("disconnected\n"); over = true; });
		QObject::connect(connection.get(), &AbstractConnection::error, [=, this](qint32 code) { printf("error %d\n", int(code)); over = true; });
		QObject::connect(connection.get(), &AbstractConnection::floodReceived, [] { printf("flood\n"); });
		connection->connectToServer("149.154.167.40", 443, {}, 2);
		end();
	}
	~Connecting() {
		connection = nullptr;
		Settle();
	}
	void end() {
		Settle();
		printf("full %d\n", int(connection->fullConnectTimeout()));
	}
	void resolved(const QString &host, const QStringList &ips, int64 expire) {
		if (over) return;
		printf("> resolved %s %s %lld\n", Text(host).c_str(), List(ips).c_str(), (long long)expire);
		instance->proxyDomainResolved(host, ips, expire);
		end();
	}
	void child(const char *what, int code = 0) {
		if (over || !Child.now) return;
		printf("> %s %d\n", what, code);
		const auto name = std::string(what);
		if (name == "error") Child.now->error(code);
		if (name == "connected") Child.now->connected();
		if (name == "disconnected") Child.now->disconnected();
		end();
	}
	void wait(int ms) {
		if (over) return;
		printf("> wait %d\n", ms);
		Wait(ms);
		end();
	}
};

void RandomConnection(uint64 seed) {
	Begin("connection", "random", seed);
	const auto list = [] {
		auto result = QStringList();
		for (auto i = Any(4); i != 0; --i) result.push_back(QString("10.0.0.%1").arg(1 + Any(4)));
		return result;
	};
	const auto known = Any(2) ? list() : QStringList();
	auto connection = Connecting(known, Any(2) ? 99999 + Any(3) : 0);
	for (auto i = 0; i != 12; ++i) {
		const auto what = Any(12);
		if (what < 4) {
			connection.resolved(Any(5) ? "proxy.example" : "other.example", list(), 200000 + Any(1000));
		} else if (what < 7) {
			const int codes[] = { -499, -429, -404, -444 };
			connection.child("error", codes[Any(4)]);
		} else if (what == 7) {
			connection.child("disconnected");
		} else if (what == 8) {
			connection.child("connected");
		} else {
			const int steps[] = { 1, 2000, 3999, 4000, 9000 };
			connection.wait(steps[Any(5)]);
		}
	}
}

void AllConnections() {
	{
		Begin("connection", "by-name", 1);
		auto connection = Connecting({}, 0);
		connection.child("connected");
		connection.resolved("proxy.example", { "10.0.0.1" }, 200000);
		connection.child("disconnected");
	}
	{
		Begin("connection", "name-fails-first", 2);
		auto connection = Connecting({}, 0);
		connection.child("error", -444);
		connection.resolved("proxy.example", {}, 0);
	}
	{
		Begin("connection", "lookup-fails-first", 3);
		auto connection = Connecting({}, 0);
		connection.resolved("proxy.example", {}, 0);
		connection.child("error", -404);
	}
	{
		Begin("connection", "each-address", 4);
		auto connection = Connecting({}, 0);
		connection.child("error", -429);
		connection.resolved("proxy.example", { "10.0.0.1", "10.0.0.2", "10.0.0.3" }, 200000);
		connection.wait(3999);
		connection.wait(1);
		connection.child("error", -429);
		connection.child("connected");
		connection.wait(9000);
		connection.child("error", -404);
	}
	{
		Begin("connection", "known", 5);
		auto connection = Connecting({ "10.0.0.1", "10.0.0.2" }, 200000);
		connection.resolved("proxy.example", { "10.0.0.7" }, 200000);
		connection.wait(4000);
		connection.wait(4000);
	}
	{
		Begin("connection", "old-list", 6);
		auto connection = Connecting({ "10.0.0.1", "10.0.0.2", "10.0.0.3" }, 99999);
		connection.child("error", -499);
		connection.resolved("proxy.example", { "10.0.0.1", "10.0.0.4" }, 200000);
		connection.child("error", -499);
	}
	{
		Begin("connection", "shorter-list", 7);
		auto connection = Connecting({ "10.0.0.1", "10.0.0.2", "10.0.0.3" }, 0);
		connection.child("error", -499);
		connection.resolved("proxy.example", { "10.0.0.1" }, 200000);
	}
}

} // namespace

int main(int argc, char *argv[]) {
	auto application = QCoreApplication(argc, argv);
	ScriptRandom();
	if (argc > 1) {
		for (auto i = 2; i + 1 < argc; i += 2) {
			const auto seed = std::stoull(argv[i]);
			for (auto j = 0; j != std::stoi(argv[i + 1]); ++j) {
				RandomNames(seed * 1000003 + j);
				for (auto k = 0; k != 4; ++k) RandomConnection(seed * 2000003 + j * 4 + k);
			}
		}
		return 0;
	}
	AllNames();
	AllConnections();
	return 0;
}
