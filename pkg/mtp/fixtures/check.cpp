// Writes check.txt: how the original checks a proxy, with pretended connections. The commands are
//   tools/original mtproto/mtproto_proxy_data.cpp,td_mtproto,td_scheme pkg/mtp/fixtures/check.cpp > pkg/mtp/fixtures/check.txt
//   pkg/mtp/fixtures/seeds.sh checks 1000 11 12 13 14 15
// Lines that start with ">" are what happened, the others are what the original did.
#include "original.h"

#include "base/bytes.h"
#include <rpl/rpl.h>
#include <QtCore/QMutex>
#include <QtCore/QReadWriteLock>
#define private public
#include "mtproto/mtproto_dc_options.h"
#undef private
#include "mtproto/connection_abstract.h"
#include "mtproto/connection_tcp.h"
#include "mtproto/details/mtproto_web_proxy_socket.h"
#include "mtproto/facade.h"
#include "mtproto/mtproto_proxy_data.h"
#include "mtproto/web_proxy/web_proxy_transport.h"
#include "../../out/Telegram/Telegram_autogen/QMYL6IM7TV/moc_connection_abstract.cpp"
#include "web.h"
#include "mtproto/connection_abstract.cpp"

namespace MTP {

struct FakeInstance {
	DcOptions options = DcOptions(Environment::Test);
	DcId main = 2;
	DcId mainDcId() const { return main; }
	DcOptions &dcOptions() { return options; }
};

namespace WebProxy {
bool HasPage = false;
struct FakeTransport {
	static FakeTransport *ForCheck(const ProxyData &, rpl::lifetime &) {
		static auto result = FakeTransport();
		return HasPage ? &result : nullptr;
	}
};
} // namespace WebProxy

namespace details {

struct FakeWebSocket { FakeWebSocket(QThread *, WebProxy::FakeTransport *) {} };

struct FakeConnection;
std::map<int, FakeConnection*> Open;
int Last = 0;
bool Canceled = false; // Then the order in which connections close means nothing.

struct FakeConnection : AbstractConnection {
	FakeConnection(FakeInstance *, QThread *thread, const ProxyData &proxy, std::unique_ptr<FakeWebSocket> = nullptr) : AbstractConnection(thread, proxy) { Open[number = ++Last] = this; }
	static ConnectionPointer Create(FakeInstance *instance, DcOptions::Variants::Protocol protocol, QThread *thread, const bytes::vector &secret, const ProxyData &proxy) {
		auto result = ConnectionPointer::New<FakeConnection>(instance, thread, proxy);
		static_cast<FakeConnection*>(result.get())->http = (protocol == DcOptions::Variants::Http);
		return result;
	}
	ConnectionPointer clone(const ProxyData &) override { return {}; }
	crl::time pingTime() const override { return Time.now - started; }
	crl::time fullConnectTimeout() const override { return 0; }
	void sendData(mtpBuffer &&) override {}
	void disconnectFromServer() override {
		if (!Canceled) printf("gone %d\n", number);
		Open.erase(number);
	}
	void connectToServer(const QString &ip, int port, const bytes::vector &secret, int16 dc) override {
		started = Time.now;
		printf("start %d %s %s %d %s %d\n", number, http ? "http" : "tcp", ip.toUtf8().constData(), port, Hex(secret).c_str(), int(dc));
	}
	bool isConnected() const override { return false; }
	int32 debugState() const override { return 0; }
	QString transport() const override { return {}; }
	QString tag() const override { return {}; }
	int number = 0;
	bool http = false;
	crl::time started = 0;
};

} // namespace details
} // namespace MTP

#define Instance FakeInstance
#define AbstractConnection FakeConnection
#define TcpConnection FakeConnection
#define WebProxySocket FakeWebSocket
#define Transport FakeTransport
#include "mtproto/proxy_check.h"
#include "mtproto/proxy_check.cpp"
#undef Instance
#undef AbstractConnection
#undef TcpConnection

using namespace MTP;
using namespace MTP::details;

namespace {

uint32 Any(uint32 till) {
	uint64 value = 0;
	DrawRandom(reinterpret_cast<uchar*>(&value), sizeof(value));
	return uint32(value % till);
}

void Tell(const char *what, int number) {
	const auto i = Open.find(number);
	if (i == Open.end()) return;
	printf("> %s %d\n", what, number);
	const auto name = std::string(what);
	const auto connection = i->second;
	if (name == "connected") connection->connected();
	if (name == "disconnected") connection->disconnected();
	if (name == "error") connection->error(-404);
	Settle();
}

void Pass(int ms) {
	printf("> wait %d\n", ms);
	Wait(ms);
	Settle();
}

const char *kSecrets[] = { "", "000102030405060708090a0b0c0d0e0f", "dd000102030405060708090a0b0c0d0e0f", "ee000102030405060708090a0b0c0d0e0f6578616d706c652e6f7267", "0102" };
const char *kHosts[] = { "127.0.0.1", "proxy.example.com", "::1", "" };

void Check(uint64 seed) {
	Random = Script{ .state = seed };
	Time = Timers();
	Last = 0;
	printf("case %llu\n", (unsigned long long)seed);
	auto instance = std::make_unique<FakeInstance>();
	instance->options._data.clear();
	for (auto i = Any(12); i != 0; --i) {
		using Flag = MTPDdcOption::Flag;
		const auto id = 1 + int(Any(3));
		const auto v6 = !Any(3);
		auto flags = v6 ? MTPDdcOption::Flags(Flag::f_ipv6) : MTPDdcOption::Flags();
		if (!Any(5)) flags |= Flag::f_media_only;
		if (!Any(5)) flags |= Flag::f_tcpo_only;
		if (!Any(8)) flags |= Flag::f_cdn;
		const auto secret = QByteArray::fromHex(kSecrets[Any(3) ? 0 : Any(5)]);
		if (!secret.isEmpty()) flags |= Flag::f_secret;
		const auto ip = (v6 ? "2001:db8::" : "10.0.0.") + std::to_string(1 + Any(9));
		const auto port = Any(3) ? 443 : 80;
		printf("option %d %d %s %d %s\n", id, int(flags.value()), ip.c_str(), port, Hex(secret).c_str());
		instance->options.constructAddOne(id, flags, ip, port, bytes::make_vector(bytes::make_span(secret)));
	}
	instance->main = 1 + int(Any(3));
	using Type = ProxyData::Type;
	const Type types[] = { Type::None, Type::Socks5, Type::Http, Type::Mtproto, Type::Web };
	const auto type = Any(5);
	const auto host = kHosts[Any(2) ? (type == 4) : Any(4)];
	const auto secret = kSecrets[Any(5)];
	auto proxy = ProxyData{ .type = types[type], .host = host, .port = Any(9) ? 443u : 0u, .password = (type > 2) ? secret : "" };
	const auto v6 = Any(3) != 0;
	const auto timeout = Any(2) ? 0 : 2000;
	WebProxy::HasPage = Any(4) != 0;
	printf("> check %d %s %d %s %d %d %d %d\n", type, *host ? host : "-", int(proxy.port), proxy.password.isEmpty() ? "-" : secret, v6 ? 1 : 0, timeout, int(instance->main), WebProxy::HasPage ? 1 : 0);
	{
		auto lifetime = StartProxyCheck(instance.get(), proxy, v6, [](ProxyCheckResult result) {
			const char *names[] = { "not-tested", "unavailable", "available" };
			printf("%s %d\n", names[int(result.state)], result.ping);
		}, timeout);
		Settle();
		for (auto i = 0; i != 5; ++i) {
			const auto what = Any(10);
			if (what < 5) Pass((what < 3) ? 700 : 1999);
			else Tell((what < 7) ? "error" : (what < 9) ? "connected" : "disconnected", 1 + Any(2));
		}
		printf("> end\nleft %d\n", int(Open.size()));
		Canceled = true;
	}
	Settle();
	Expects(Open.empty());
	Canceled = false;
}

} // namespace

int main(int argc, char *argv[]) {
	auto application = QCoreApplication(argc, argv);
	ScriptRandom();
	if (argc > 1) {
		for (auto i = 2; i + 1 < argc; i += 2) {
			for (auto j = 0; j != std::stoi(argv[i + 1]); ++j) Check(std::stoull(argv[i]) * 1000003 + j);
		}
		return 0;
	}
	for (auto i = 0; i != 60; ++i) Check(i);
	return 0;
}
