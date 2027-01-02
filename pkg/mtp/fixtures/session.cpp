// Writes session.txt: the original's sessions talk to a server made here. Time, random bytes and connections are
// scripted. Lines that start with ">" are what the program did to the sessions, the others are what they did.
// tools/original mtproto/session.cpp,mtproto/connection_resolving.cpp,td_mtproto,td_scheme pkg/mtp/fixtures/session.cpp > pkg/mtp/fixtures/session.txt
// What a session remembers ("is") and sends stands there as the start of a SHA-256. With one more argument, "full",
// it is written out: put that file in the place of session.txt to see where the port differs.
// "random SEED N" at the end draws N steps instead. random.txt is "random 3 800", and seeds.sh compares other seeds.
#include "original.h"

#include <QtCore/QCoreApplication>
#include <QtCore/QEventLoop>
#include <QtCore/QMutex>
#include <QtCore/QTimerEvent>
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

// Timers of the original with a scripted start.
namespace Timers {
struct Entry { QObject *object = nullptr; crl::time next = 0; int interval = 0; };
std::map<int, Entry> List;
int LastId = 0;
int Start(QObject *object, int interval) {
	List.emplace(++LastId, Entry{ object, crl::now() + interval, interval });
	return LastId;
}
void Stop(int id) { List.erase(id); }
} // namespace Timers

#define private public
#define protected public
#include "base/timer.h"
#include "base/concurrent_timer.h"
#include "base/unixtime.h"
#define startTimer(timeout, type) Timers::Start(this, timeout)
#define killTimer(id) Timers::Stop(id)
#include "base/timer.cpp"
#undef startTimer
#undef killTimer
#include "base/unixtime.cpp"

// The parts of the app that a session asks.
#include "core/application.h"
#include "core/core_settings.h"
#include "platform/platform_integration.h"
namespace Fake {
struct Proxy {
	MTP::ProxyData data;
	bool ipv6 = true;
	const MTP::ProxyData &selected() const { return data; }
	bool isEnabled() const { return data.type != MTP::ProxyData::Type::None; }
	bool tryIPv6() const { return ipv6; }
};
struct Settings {
	Proxy value;
	const Proxy &proxy() const { return value; }
};
struct Integration {
	rpl::event_stream<> checks;
	rpl::producer<> connectionCheckRequests() const { return checks.events(); }
};
struct App {
	Settings value;
	Integration integration;
	const Settings &settings() const { return value; }
	const Integration &platformIntegration() const { return integration; }
};
std::unique_ptr<App> Now;
} // namespace Fake
namespace Core {
const Fake::App &FakeApp() { return *Fake::Now; }
} // namespace Core
#define App() FakeApp()
#include "mtproto/connection_tcp.h"
#include "mtproto/connection_http.h"
#include "mtproto/details/mtproto_abstract_socket.h"
#include "mtproto/mtproto_config.h"
#include "mtproto/facade.h"
#include "mtproto/session.cpp"
#undef App
#include "mtproto/session_private.cpp"
#include "mtproto/details/mtproto_dcenter.cpp"
#include "mtproto/connection_abstract.cpp"
#include "mtproto/facade.cpp"
#undef private
#undef protected
#include "../../out/Telegram/Telegram_autogen/QMYL6IM7TV/moc_mtp_instance.cpp"
#include "../../out/Telegram/Telegram_autogen/QMYL6IM7TV/moc_connection_abstract.cpp"

#include "server.h"

namespace Test {
bool HoldRequest(not_null<MTP::Instance*>, const MTP::details::SerializedRequest &) { return false; }
SendingScope::SendingScope(not_null<MTP::Instance*>) {}
SendingScope::~SendingScope() {}
} // namespace Test

namespace {

class Application final : public QCoreApplication {
public:
	using QCoreApplication::QCoreApplication;
	bool notify(QObject *receiver, QEvent *event) override {
		++Events;
		return QCoreApplication::notify(receiver, event);
	}
	static inline int Events = 0;
};

struct Link {
	AbstractConnection *object = nullptr;
	bool http = false, needHttpWait = false, opened = false, closed = false, connected = false;
	int64 ping = 0;
};
std::vector<Link> Links; // Number 1 is the first.

Link &Of(const AbstractConnection *object) {
	// The memory of an old one may be used again.
	for (auto i = Links.rbegin(); i != Links.rend(); ++i) {
		if (i->object == object) {
			return *i;
		}
	}
	Unexpected("Link.");
}
int Number(const AbstractConnection *object) { return int(&Of(object) - Links.data()) + 1; }

bool Full = false;

template <typename Data>
std::string Brief(const Data &data) {
	return Full ? Hex(data) : Hex(bytes::make_span(openssl::Sha256(Span(data))).subspan(0, 8));
}

std::string Text(const QString &text) { return Hex(text.toUtf8()); }
void Open(AbstractConnection *object, const QString &ip, int port, const bytes::vector &secret, int16 dc);
void Sent(AbstractConnection *object, mtpBuffer &&buffer);

void Close(AbstractConnection *object) {
	Of(object).closed = true;
	printf("close %d\n", Number(object));
}

} // namespace

// Connections that only write down what they are told.
namespace MTP::details {

class TcpConnection::Protocol {};
TcpConnection::TcpConnection(not_null<Instance*> instance, QThread *thread, const ProxyData &proxy)
: AbstractConnection(thread, proxy), _instance(instance) {
	Links.push_back({ .object = this });
}
TcpConnection::~TcpConnection() = default;
ConnectionPointer TcpConnection::clone(const ProxyData &) { Unexpected("Clone."); }
crl::time TcpConnection::pingTime() const { return Of(this).ping; }
crl::time TcpConnection::fullConnectTimeout() const { return 8000; }
void TcpConnection::sendData(mtpBuffer &&buffer) { Sent(this, std::move(buffer)); }
void TcpConnection::disconnectFromServer() { Close(this); }
void TcpConnection::connectToServer(const QString &ip, int port, const bytes::vector &secret, int16 dc) { Open(this, ip, port, secret, dc); }
void TcpConnection::timedOut() { printf("timeout %d\n", Number(this)); }
bool TcpConnection::isConnected() const { return Of(this).connected; }
int32 TcpConnection::debugState() const { return 0; }
QString TcpConnection::transport() const { return QString(); }
QString TcpConnection::tag() const { return QString(); }

HttpConnection::HttpConnection(QThread *thread, const ProxyData &proxy) : AbstractConnection(thread, proxy) {
	Links.push_back({ .object = this, .http = true });
}
ConnectionPointer HttpConnection::clone(const ProxyData &) { Unexpected("Clone."); }
crl::time HttpConnection::pingTime() const { return Of(this).ping; }
crl::time HttpConnection::fullConnectTimeout() const { return 8000; }
void HttpConnection::sendData(mtpBuffer &&buffer) { Sent(this, std::move(buffer)); }
void HttpConnection::disconnectFromServer() { Close(this); }
void HttpConnection::connectToServer(const QString &ip, int port, const bytes::vector &secret, int16 dc) { Open(this, ip, port, secret, dc); }
bool HttpConnection::isConnected() const { return Of(this).connected; }
bool HttpConnection::usingHttpWait() { return true; }
bool HttpConnection::needHttpWait() { return Of(this).needHttpWait; }
int32 HttpConnection::debugState() const { return 0; }
QString HttpConnection::transport() const { return QString(); }
QString HttpConnection::tag() const { return QString(); }

} // namespace MTP::details

namespace MTP {

// What a session asks from the instance. The bodies that do more than print are those of mtp_instance.cpp.
class Instance::Private {
public:
	Private(Mode mode, Environment environment) : destroyer(mode == Mode::KeysDestroyer), options(environment) {
	}
	const bool destroyer = false;
	DcOptions options;
	base::flat_map<DcId, crl::time> hints;
	crl::time lastHint = 0;
	std::set<mtpRequestId> callbacks;
	std::map<mtpRequestId, SerializedRequest> requests;
	base::flat_map<DcId, std::unique_ptr<Dcenter>> dcenters;
	std::vector<std::unique_ptr<Session>> sessions;
	std::vector<std::unique_ptr<Session>> killed;
	rpl::event_stream<DcId> temporaryKeyChanged;

	Session *find(ShiftedDcId id) const {
		for (const auto &session : sessions) {
			if (session->getDcWithShift() == id) {
				return session.get();
			}
		}
		return nullptr;
	}
	// The original's `_sessions` is a map with the number of the data centre as the key.
	base::flat_map<ShiftedDcId, Session*> sorted() const {
		auto result = base::flat_map<ShiftedDcId, Session*>();
		for (const auto &session : sessions) {
			result.emplace(session->getDcWithShift(), session.get());
		}
		return result;
	}
};

Instance::Fields::Fields() = default;
Instance::Fields::Fields(Fields &&other) = default;
Instance::Fields::~Fields() = default;
Instance::Instance(Mode mode, Fields &&fields)
: _private(std::make_unique<Private>(mode, fields.mainDcId ? Environment::Test : Environment::Production)) {
}
Instance::~Instance() = default;
QString Instance::systemLangCode() const { return u"en-US"_q; }
QString Instance::cloudLangCode() const { return u"de"_q; }
QString Instance::langPackName() const { return u"tdesktop"_q; }
QString Instance::deviceModel() const { return u"Some Mac"_q; }
QString Instance::systemVersion() const { return u"macOS 27.3"_q; }
DcOptions &Instance::dcOptions() const { return _private->options; }
bool Instance::isTestMode() const { return _private->options.isTestMode(); }
bool Instance::isKeysDestroyer() const { return _private->destroyer; }
crl::time Instance::connectTimeoutHint(DcId dcId) const {
	const auto i = _private->hints.find(dcId);
	return (i != end(_private->hints)) ? std::max(i->second, _private->lastHint) : _private->lastHint;
}
void Instance::setConnectTimeoutHint(DcId dcId, crl::time timeout) {
	_private->hints[dcId] = timeout;
	_private->lastHint = timeout;
}
void Instance::dcTemporaryKeyChanged(DcId dcId) {
	printf("temporary %d\n", dcId);
	_private->temporaryKeyChanged.fire_copy(dcId);
}
rpl::producer<DcId> Instance::dcTemporaryKeyChanged() const { return _private->temporaryKeyChanged.events(); }
void Instance::dcPersistentKeyChanged(DcId dcId, const AuthKeyPtr &key) {
	printf("persistent %d %llu\n", dcId, (unsigned long long)(key ? key->keyId() : 0));
	_private->temporaryKeyChanged.fire_copy(dcId);
}
void Instance::keyDestroyedOnServer(ShiftedDcId shiftedDcId, uint64 keyId) {
	printf("destroyed %d %llu\n", shiftedDcId, (unsigned long long)(keyId));
	const auto dcId = BareDcId(shiftedDcId);
	const auto i = _private->dcenters.find(dcId);
	if (i != end(_private->dcenters) && i->second->destroyConfirmedForgottenKey(keyId)) {
		dcPersistentKeyChanged(dcId, nullptr);
	}
	for (const auto &[shifted, session] : _private->sorted()) {
		if (BareDcId(shifted) == dcId) {
			session->restart();
		}
	}
}
void Instance::keyWasPossiblyDestroyed(ShiftedDcId shiftedDcId) {
	InvokeQueued(this, [=] { printf("possibly %d\n", shiftedDcId); });
}
void Instance::onStateChange(ShiftedDcId shiftedDcId, int32 state) { printf("state %d %d\n", shiftedDcId, state); }
void Instance::onSessionReset(ShiftedDcId shiftedDcId) { printf("reset %d\n", shiftedDcId); }
bool Instance::hasCallback(mtpRequestId requestId) const { return _private->callbacks.contains(requestId); }
void Instance::requestConfig() { printf("config\n"); }
void Instance::requestConfigIfOld() { printf("config-old\n"); }
void Instance::requestCDNConfig() { printf("config-cdn\n"); }
void Instance::resolveProxyDomain(const QString &host) { Unexpected("Name of a proxy."); }
void Instance::setGoodProxyDomain(const QString &host, const QString &ip) {}
void Instance::syncHttpUnixtime() { printf("sync\n"); }
void Instance::badConfigurationError(const ProxyData &proxy) { printf("bad-proxy %s\n", Text(proxy.host).c_str()); }
void Instance::restartedByTimeout(ShiftedDcId shiftedDcId) { printf("restarted %d\n", shiftedDcId); }
namespace {
std::string Reply(const Response &response) {
	const auto &reply = response.reply;
	const auto size = reply.size() * 4;
	const auto data = bytes::make_span(reinterpret_cast<const bytes::type*>(reply.constData()), size);
	return std::to_string(response.outerMsgId) + ' ' + ((size > 2048) ? Hex(openssl::Sha256(data)) : Hex(data));
}
} // namespace
void Instance::processCallback(const Response &response) { printf("answer %d %s\n", response.requestId, Reply(response).c_str()); }
void Instance::processUpdate(const Response &response) { printf("update %s\n", Reply(response).c_str()); }

} // namespace MTP

namespace {

template <typename Type>
QByteArray Raw(const Type &data) {
	return QByteArray(reinterpret_cast<const char*>(&data), sizeof(Type));
}
template <typename Type>
QByteArray Boxed(const Type &data) {
	auto buffer = mtpBuffer();
	tl::boxed<Type>(data).write(buffer);
	return QByteArray(reinterpret_cast<const char*>(buffer.constData()), buffer.size() * 4);
}
QVector<MTPlong> Longs(const std::vector<uint64> &ids) {
	auto result = QVector<MTPlong>();
	for (const auto id : ids) {
		result.push_back(MTP_long(id));
	}
	return result;
}
QByteArray FromHex(const char *hex) { return QByteArray::fromHex(hex); }

// What the client sent under a key.
struct Message {
	int link = 0;
	uint64 key = 0, salt = 0, session = 0, id = 0, container = 0;
	uint32 seq = 0;
	QByteArray body;
	uint32 type() const { return Read<uint32>(body); }
};

// How a packet of the server differs from a good one.
struct Say {
	uint64 id = 0; // Zero for the next one.
	bool ack = true;
	uint64 salt = 0; // Zero for the one that the client uses.
	uint64 session = 0;
	int64 late = 0; // The message is this many seconds old.
	int padding = 0;
	Fn<void(QByteArray &plain)> change;
	Fn<void(QByteArray &packet)> changePacket;
};

struct Options {
	const char *name = "";
	uint32 state = 0;
	bool test = true;
	bool destroyer = false;
	bool ipv6 = true;
	bool preferIPv6 = false;
	const char *zone = "UTC";
	int zoneSeconds = 0;
	ProxyData proxy;
	bool noAddress = false;

	// What the server does by itself.
	bool connect = true;
	bool onlyHttp = false;
	bool keys = true;
	bool bind = true;
	bool pong = true;
	int delay = 20; // Milliseconds before each answer.
	TimeId serverShift = 0;

	// For KeyServer.
	QByteArray pq = FromHex("0100040003"); // Small, as connect.cpp has the big ones.
	bool unknownFirst = false;
	int unknownCount = 0;
	QByteArray prime = kGood;
	int g = 3;
	QByteArray ga;
	int retries = 0;
	bool fail = false;
	TimeId serverTime = 0;
	Fn<void(QByteArray &inner)> changeInner;
	bool wrongHash = false;
};

struct Ask {
	crl::time wait = 0;
	mtpRequestId after = 0;
	bool layer = true;
	bool callback = true;
};

using Flag = MTPDdcOption::Flag;

class World;
World *Current = nullptr;

class World {
public:
	explicit World(Options options) : o(std::move(options)) {
		Current = this;
		Clock::Unixtime = 1'800'000'000;
		Clock::Ticks += 24'000'000 + 12'345;
		Clock::Ticks -= Clock::Ticks % 24'000;
		o.serverTime = Clock::Unixtime + o.serverShift;
		base::unixtime::ValueShift = 0;
		base::unixtime::ValueUpdated = false;
		std::destroy_at(&base::unixtime::GlobalMsgIdManager);
		new (&base::unixtime::GlobalMsgIdManager) base::unixtime::MsgIdManager();
		SyncTimeRequestDuration = kFastRequestDuration;
		OptionPreferIPv6.set(o.preferIPv6);
		qputenv("TZ", o.zone);
		tzset();
		Random = { .state = o.state };
		Links.clear();
		Fake::Now = std::make_unique<Fake::App>();
		Fake::Now->value.value.ipv6 = o.ipv6;
		printf("> case %s %u %d %d %d %d %d %llu\n", o.name, o.state, o.test ? 1 : 0, o.destroyer ? 1 : 0, o.ipv6 ? 1 : 0,
			o.preferIPv6 ? 1 : 0, o.zoneSeconds, (unsigned long long)(Clock::Ticks));
		setProxy(o.proxy);
		auto fields = Instance::Fields();
		fields.mainDcId = o.test ? 1 : 0;
		instance = std::make_unique<Instance>(o.destroyer ? Instance::Mode::KeysDestroyer : Instance::Mode::Normal, std::move(fields));
		const auto pem = ServerPem();
		p().options._data.clear();
		p().options._publicKeys.clear();
		p().options._publicKeys.emplace(ServerFingerprint, RSAPublicKey(Span(pem)));
		if (!o.noAddress) {
			address(2, 0, "10.0.0.2", 443);
		}
	}
	~World() {
		while (!p().sessions.empty()) {
			kill(p().sessions.back()->getDcWithShift());
		}
		printf("end %d\n", int(base::unixtime::now() - Clock::Unixtime));
		instance = nullptr;
		Timers::List.clear(); // Qt stops the timer of an object that is gone.
		Current = nullptr;
	}

	// What the app does.
	void address(int dc, uint32 flags, const char *ip, int port, QByteArray secret = {}) {
		printf("> address %d %u %s %d %s\n", dc, flags, ip, port, Hex(secret).c_str());
		p().options.constructAddOne(dc, Flag(flags), ip, port, bytes::make_vector(Span(secret)));
	}
	void setProxy(const ProxyData &proxy) {
		Fake::Now->value.value.data = proxy;
		printf("> proxy %d %s %u %s %s\n", int(proxy.type), Text(proxy.host).c_str(), proxy.port, Text(proxy.user).c_str(), Text(proxy.password).c_str());
	}
	void key(int dc, uint32 seed) {
		const auto data = Generate(256, seed);
		auto array = AuthKey::Data();
		memcpy(array.data(), data.data(), 256);
		const auto made = std::make_shared<AuthKey>(AuthKey::Type::ReadFromFile, dc, array);
		printf("> key %d %u\n", dc, seed);
		keys[made->keyId()] = made;
		p().dcenters.emplace(dc, std::make_unique<Dcenter>(dc, AuthKeyPtr(made)));
	}
	void start(ShiftedDcId id) {
		printf("> start %d\n", id);
		const auto bare = BareDcId(id);
		const auto dc = isTemporaryDcId(bare) ? getRealIdFromTemporaryDcId(bare) : bare;
		if (!p().dcenters.contains(dc)) {
			p().dcenters.emplace(dc, std::make_unique<Dcenter>(dc, nullptr));
		}
		p().sessions.push_back(std::make_unique<Session>(instance.get(), QThread::currentThread(), id, p().dcenters.find(dc)->second.get()));
		pump();
	}
	void request(ShiftedDcId dc, mtpRequestId id, const QByteArray &body, Ask ask = {}) {
		// A long one is known by its seed, see Body().
		const auto seed = Read<uint32>(body) - 0x0a000000;
		printf("> request %d %d %lld %d %d %d %s\n", dc, id, (long long)(ask.wait), ask.after, ask.layer ? 1 : 0, ask.callback ? 1 : 0,
			(body.size() > 256) ? ("*" + std::to_string(seed) + "*" + std::to_string(body.size() / 4)).c_str() : Hex(body).c_str());
		auto request = SerializedRequest::Prepare(body.size() / 4);
		request->resize(request->size() + body.size() / 4);
		memcpy(request->data() + 8, body.constData(), body.size());
		request->requestId = id;
		if (ask.callback) {
			p().callbacks.emplace(id);
		}
		p().requests.emplace(id, request);
		request->lastSentTime = crl::now();
		request->needsLayer = ask.layer;
		if (ask.after) {
			request->after = p().requests[ask.after];
		}
		p().find(dc)->sendPrepared(request, ask.wait);
		pump();
	}
	void cancel(ShiftedDcId dc, mtpRequestId id) {
		printf("> cancel %d %d\n", dc, id);
		p().find(dc)->cancel(id);
		pump();
	}
	void restart(ShiftedDcId dc) {
		printf("> restart %d\n", dc);
		p().find(dc)->restart();
		pump();
	}
	void initAgain(ShiftedDcId dc, bool andRestart) {
		printf("> init %d %d\n", dc, andRestart ? 1 : 0);
		p().find(dc)->prepareReInitConnection();
		if (andRestart) {
			p().find(dc)->setConnectionNotInited();
			p().find(dc)->restart();
		}
		pump();
	}
	void ping(ShiftedDcId dc) {
		printf("> ping %d\n", dc);
		p().find(dc)->ping();
		pump();
	}
	void stop(ShiftedDcId dc, bool andPump = true) {
		printf("> stop %d %d\n", dc, andPump ? 1 : 0);
		p().find(dc)->stop();
		if (andPump) {
			pump();
		}
	}
	void anything(ShiftedDcId dc, crl::time wait) {
		printf("> anything %d %lld\n", dc, (long long)(wait));
		p().find(dc)->sendAnything(wait);
		pump();
	}
	void kill(ShiftedDcId dc) {
		printf("> kill %d\n", dc);
		auto &list = p().sessions;
		const auto i = ranges::find(list, dc, [](const auto &session) { return session->getDcWithShift(); });
		(*i)->kill();
		p().killed.push_back(std::move(*i));
		list.erase(i);
		InvokeQueued(instance.get(), [=, this] { p().killed.clear(); });
		pump();
	}
	void check() {
		printf("> check\n");
		Fake::Now->integration.checks.fire({});
		pump();
	}
	void optionsChanged(int dc) {
		printf("> options %d\n", dc);
		p().options._changed.fire_copy(dc);
		pump();
	}
	void cdnKeys(int dc) {
		printf("> cdn-keys %d\n", dc);
		AddServerKey(p().options, dc); // Tells the sessions too.
		pump();
	}
	void pause(bool paused) {
		printf("> pause %d\n", paused ? 1 : 0);
		if (paused) {
			MTP::details::pause();
		} else {
			MTP::details::unpause();
			for (const auto &[dc, session] : p().sorted()) {
				session->unpaused();
			}
		}
		pump();
	}
	void ask(ShiftedDcId dc, mtpRequestId id) {
		printf("> ask %d %d\n", dc, id);
		printf("asked %d %d\n", p().find(dc)->getState(), p().find(dc)->requestState(id));
	}

	// What the network does. A closed connection says nothing.
	static bool gone(int link) { return link < 1 || Links[link - 1].closed; }
	void connected(int link, int64 ping = 50) {
		if (gone(link)) {
			return;
		}
		auto &data = Links[link - 1];
		const auto object = data.object;
		auto answer = QByteArray();
		if (object->_checkForKeyCreation) {
			answer = server(link).answer(QByteArray(Raw(uint32(mtpc_req_pq_multi)) + Some(16, 7000 + link)));
			auto from = reinterpret_cast<const mtpPrime*>(answer.constData());
			auto parsed = MTPResPQ();
			Expects(parsed.read(from, from + answer.size() / 4));
			object->_checkAnswer = parsed;
		}
		data.connected = true;
		data.ping = ping;
		printf("> connected %d %lld %s\n", link, (long long)(ping), Hex(answer).c_str());
		object->connected();
		pump();
	}
	void lost(int link) {
		if (gone(link)) {
			return;
		}
		printf("> lost %d\n", link);
		Links[link - 1].object->disconnected();
		pump();
	}
	void error(int link, int code) {
		if (gone(link)) {
			return;
		}
		printf("> error %d %d\n", link, code);
		Links[link - 1].object->error(code);
		pump();
	}
	void flood(int link) {
		if (gone(link)) {
			return;
		}
		printf("> flood %d\n", link);
		Links[link - 1].object->floodReceived();
		pump();
	}
	void some(int link) {
		if (gone(link)) {
			return;
		}
		printf("> some %d\n", link);
		Links[link - 1].object->receivedSome();
		pump();
	}
	void http(int link, bool needs) {
		printf("> http %d %d\n", link, needs ? 1 : 0);
		Links[link - 1].needHttpWait = needs;
	}
	void receive(int link, const QByteArray &packet) {
		if (gone(link)) {
			return;
		}
		printf("> in %d %s\n", link, Hex(packet).c_str());
		auto buffer = mtpBuffer(packet.size() / 4);
		memcpy(buffer.data(), packet.constData(), buffer.size() * 4);
		const auto object = Links[link - 1].object;
		object->receivedSome();
		if (!Links[link - 1].closed) {
			object->received().push_back(std::move(buffer));
			object->receivedData();
		}
		pump();
	}

	// What the server says to the last session that wrote.
	uint64 say(const QByteArray &body, Say how = {}) { return sayTo(last, body, how); }
	uint64 sayTo(const Message &to, const QByteArray &body, Say how = {}) {
		const auto id = how.id ? how.id : nextId(how.late);
		auto plain = Raw(how.salt ? how.salt : to.salt ? to.salt : uint64(0x5a175a175a17ULL)) + Raw(how.session ? how.session : to.session) + Raw(id)
			+ Raw(uint32(how.ack ? 1 : 0)) + Raw(uint32(body.size())) + body;
		plain += Some(how.padding ? how.padding : (12 + (16 - (plain.size() + 12) % 16) % 16), ++_said);
		if (how.change) {
			how.change(plain);
		}
		const auto &key = *keys.at(to.key);
		const auto large = Array(openssl::Sha256(bytes::make_span(reinterpret_cast<const bytes::type*>(key.partForMsgKey(false)), 32), Span(plain)));
		const auto msgKey = large.mid(8, 16);
		auto aesKey = MTPint256(), aesIv = MTPint256();
		key.prepareAES(Read<MTPint128>(msgKey), aesKey, aesIv, false);
		auto sealed = QByteArray(plain.size() / 16 * 16, char(0));
		aesIgeEncryptRaw(plain.constData(), sealed.data(), sealed.size(), &aesKey, &aesIv);
		auto packet = Raw(to.key) + msgKey + sealed;
		if (how.changePacket) {
			how.changePacket(packet);
		}
		receive(to.link, packet);
		return id;
	}
	uint64 nextId(int64 late = 0) {
		return (uint64(Clock::Unixtime + o.serverShift - late) << 32) + 4 * ++_ids + 1;
	}
	static QByteArray Result(uint64 id, const QByteArray &body) { return Raw(uint32(mtpc_rpc_result)) + Raw(id) + body; }
	static QByteArray Pong(const Message &ping) {
		return Boxed(MTP_pong(MTP_long(ping.id), MTP_long(Read<uint64>(ping.body.mid(4)))));
	}
	static QByteArray Error(int code, const char *type) {
		return Boxed(MTP_rpc_error(MTP_int(code), MTP_string(type)));
	}
	static QByteArray Bad(uint64 id, int code, int seq = 0) {
		return Boxed(MTP_bad_msg_notification(MTP_long(id), MTP_int(seq), MTP_int(code)));
	}
	static QByteArray BadSalt(uint64 id, uint64 salt) {
		return Boxed(MTP_bad_server_salt(MTP_long(id), MTP_int(0), MTP_int(48), MTP_long(salt)));
	}
	static QByteArray Acks(const std::vector<uint64> &ids) { return Boxed(MTP_msgs_ack(MTP_vector<MTPlong>(Longs(ids)))); }
	// Each message has an id, a number and a body.
	QByteArray container(const std::vector<QByteArray> &bodies, bool ack = true) {
		auto result = Raw(uint32(mtpc_msg_container)) + Raw(uint32(bodies.size()));
		for (const auto &body : bodies) {
			result += Raw(nextId()) + Raw(uint32(ack ? 1 : 0)) + Raw(uint32(body.size())) + body;
		}
		return result;
	}
	static QByteArray Packed(const QByteArray &data, int level = 6) {
		auto stream = z_stream();
		Expects(deflateInit2(&stream, level, Z_DEFLATED, 16 + MAX_WBITS, 8, Z_DEFAULT_STRATEGY) == Z_OK);
		auto result = QByteArray(data.size() + 1024, char(0));
		stream.next_in = reinterpret_cast<Bytef*>(const_cast<char*>(data.constData()));
		stream.avail_in = data.size();
		stream.next_out = reinterpret_cast<Bytef*>(result.data());
		stream.avail_out = result.size();
		Expects(deflate(&stream, Z_FINISH) == Z_STREAM_END);
		result.resize(result.size() - stream.avail_out);
		deflateEnd(&stream);
		return Gzip(result);
	}
	static QByteArray Gzip(const QByteArray &packed) {
		auto buffer = mtpBuffer();
		buffer.push_back(mtpc_gzip_packed);
		MTP_bytes(packed).write(buffer);
		return QByteArray(reinterpret_cast<const char*>(buffer.constData()), buffer.size() * 4);
	}

	// Time goes on, and the server answers.
	void run(crl::time ms) {
		const auto till = crl::now() + ms;
		while (true) {
			if (serve()) {
				continue;
			}
			const auto [session, index, next] = nextTimer();
			if (!session || next > till) {
				break;
			}
			go(next);
			printf("> timer %d %d %lld %llu\n", session->getDcWithShift(), index, (long long)(Clock::Unixtime), (unsigned long long)(Clock::Ticks));
			const auto timer = timerOf(session, index);
			const auto i = Timers::List.find(timer->_timerId);
			i->second.next = crl::now() + i->second.interval;
			timer->timerEvent(nullptr);
			pump();
		}
		go(till);
		at();
	}
	// The clock of the computer jumps, or the computer sleeps.
	void jump(int seconds) {
		Clock::Unixtime += seconds;
		at();
	}
	// The next message with this constructor that the client sent.
	Message take(uint32 type) {
		for (auto i = got.begin(); i != got.end(); ++i) {
			if (i->type() == type) {
				const auto result = *i;
				got.erase(i);
				return result;
			}
		}
		fprintf(stderr, "No message %08x in %s.\n", type, o.name);
		std::abort();
	}
	bool has(uint32 type) const {
		return ranges::any_of(got, [&](const Message &message) { return message.type() == type; });
	}
	// The next message that holds a request made by Body(seed), wrapped or not.
	Message takeBody(const QByteArray &body) {
		for (auto i = got.begin(); i != got.end(); ++i) {
			if (i->body.endsWith(body)) {
				const auto result = *i;
				got.erase(i);
				return result;
			}
		}
		fprintf(stderr, "No request in %s.\n", o.name);
		std::abort();
	}
	// Any answer shows that the connection lives.
	void calm() { say(Acks({ 1 }), { .ack = false }); }
	// Connects data centre 2 up to the point where requests go out.
	void ready(ShiftedDcId id = 2) {
		start(id);
		run(1000);
		got.clear();
	}

	void pump() {
		// A loop deletes objects in the order asked, as the threads of the app do.
		auto loop = QEventLoop();
		auto was = -1;
		const auto step = [&](auto &&self) -> void {
			if (std::exchange(was, Application::Events) + 1 == Application::Events) {
				loop.quit(); // Nothing happened but this.
			} else {
				InvokeQueued(&loop, [&] { self(self); });
			}
		};
		InvokeQueued(&loop, [&] { step(step); });
		loop.exec();
		dump();
	}
	Instance::Private &p() const { return *instance->_private; }
	KeyServer<Options> &server(int link) {
		auto &result = _servers[link];
		if (!result) {
			result = std::make_unique<KeyServer<Options>>(o);
		}
		return *result;
	}

	void opened(int link) { _open.push_back(link); }
	void sent(int link, const QByteArray &packet) {
		const auto id = Read<uint64>(packet);
		if (!id) {
			printf("send %d %s\n", link, Brief(packet).c_str());
			_plain.push_back({ link, packet.mid(20, Read<uint32>(packet.mid(16))) });
			return;
		}
		const auto i = keys.find(id);
		Expects(i != end(keys));
		auto aesKey = MTPint256(), aesIv = MTPint256();
		const auto msgKey = Read<MTPint128>(packet.mid(8));
		i->second->prepareAES(msgKey, aesKey, aesIv, true);
		auto plain = QByteArray(packet.size() - 24, char(0));
		aesIgeDecryptRaw(packet.constData() + 24, plain.data(), plain.size(), &aesKey, &aesIv);
		printf("seal %d %s %s\n", link, Hex(Array(openssl::Sha256(Span(packet))).mid(0, 8)).c_str(), Brief(plain).c_str());
		auto message = Message{
			.link = link, .key = id, .salt = Read<uint64>(plain), .session = Read<uint64>(plain.mid(8)),
			.id = Read<uint64>(plain.mid(16)), .seq = Read<uint32>(plain.mid(24)), .body = plain.mid(32, Read<uint32>(plain.mid(28))),
		};
		last = message;
		lastPacket = message.id;
		if (message.type() != mtpc_msg_container) {
			got.push_back(message);
			_unread.push_back(message);
			return;
		}
		auto from = 8;
		for (auto count = Read<uint32>(message.body.mid(4)); count; --count) {
			auto inner = message;
			inner.container = message.id;
			inner.id = Read<uint64>(message.body.mid(from));
			inner.seq = Read<uint32>(message.body.mid(from + 8));
			const auto size = Read<uint32>(message.body.mid(from + 12));
			inner.body = message.body.mid(from + 16, size);
			from += 16 + size;
			got.push_back(inner);
			_unread.push_back(inner);
		}
	}

	Options o;
	std::unique_ptr<Instance> instance;
	std::map<uint64, AuthKeyPtr> keys;
	std::deque<Message> got;
	Message last;
	uint64 lastPacket = 0;

private:
	void at() {
		printf("> at %lld %llu\n", (long long)(Clock::Unixtime), (unsigned long long)(Clock::Ticks));
	}
	void go(crl::time now) {
		const auto was = crl::now();
		if (now > was) {
			Clock::Unixtime += now / 1000 - was / 1000;
			Clock::Ticks += uint64(now - was) * 24'000;
		}
	}
	// One thing at a time, so that the order is always the same.
	bool serve() {
		while (!_open.empty() && o.connect) {
			const auto link = _open.front();
			_open.pop_front();
			const auto &data = Links[link - 1];
			if (!data.closed && !data.connected && (data.http || !o.onlyHttp)) {
				later();
				connected(link);
				return true;
			}
		}
		if (!_plain.empty() && o.keys) {
			const auto [link, body] = _plain.front();
			_plain.pop_front();
			later();
			auto &from = server(link);
			o.serverTime = Clock::Unixtime + o.serverShift;
			const auto answer = from.answer(body);
			if (!from.made.isEmpty()) {
				auto data = AuthKey::Data();
				memcpy(data.data(), from.made.constData(), 256);
				const auto made = std::make_shared<AuthKey>(AuthKey::Type::Generated, 2, data);
				keys[made->keyId()] = made;
				from.made = QByteArray();
			}
			receive(link, Raw(uint64(0)) + Raw(nextId()) + Raw(uint32(answer.size())) + answer);
			return true;
		}
		while (!_unread.empty()) {
			const auto message = _unread.front();
			_unread.pop_front();
			const auto type = message.type();
			if (o.bind && type == mtpc_auth_bindTempAuthKey) {
				later();
				sayTo(message, Result(message.id, Raw(uint32(mtpc_boolTrue))));
				return true;
			} else if (o.pong && (type == mtpc_ping || type == mtpc_ping_delay_disconnect)) {
				later();
				sayTo(message, Pong(message), { .ack = false });
				return true;
			}
		}
		return false;
	}
	void later() {
		go(crl::now() + o.delay);
		at();
	}
	static base::Timer *timerOf(Session *session, int index) {
		const auto worker = session->_private;
		switch (index) {
		case -1: return &session->_sender;
		case 0: return worker ? &worker->_retryTimer : nullptr;
		case 1: return worker ? &worker->_oldConnectionTimer : nullptr;
		case 2: return worker ? &worker->_waitForConnectedTimer : nullptr;
		case 3: return worker ? &worker->_waitForReceivedTimer : nullptr;
		case 4: return worker ? &worker->_waitForBetterTimer : nullptr;
		case 5: return worker ? &worker->_pingSender : nullptr;
		case 6: return worker ? &worker->_checkSentRequestsTimer : nullptr;
		case 7: return worker ? &worker->_clearOldContainersTimer : nullptr;
		}
		Unexpected("Timer.");
	}
	// Of two that are due together: the older session, then the order of the members.
	std::tuple<Session*, int, crl::time> nextTimer() const {
		auto result = std::tuple<Session*, int, crl::time>();
		for (const auto &session : p().sessions) {
			for (auto index = -1; index != 8; ++index) {
				const auto timer = timerOf(session.get(), index);
				if (timer && timer->isActive()) {
					const auto next = Timers::List.at(timer->_timerId).next;
					if (!std::get<0>(result) || next < std::get<2>(result)) {
						result = { session.get(), index, next };
					}
				}
			}
		}
		return result;
	}

	// All that a session remembers, if it changed.
	void dump() {
		for (const auto &session : p().sessions) {
			show(session->getDcWithShift(), describe(session.get()));
		}
		for (const auto &[id, dc] : p().dcenters) {
			const auto of = [](const AuthKeyPtr &key) { return std::to_string(key ? key->keyId() : 0) + ' '; };
			show(-id, of(dc->_persistentKey) + of(dc->_temporaryKeys[0]) + of(dc->_temporaryKeys[1])
				+ std::to_string(dc->_creatingKeys[0] ? 1 : 0) + std::to_string(dc->_creatingKeys[1] ? 1 : 0)
				+ std::to_string(dc->_connectionInited ? 1 : 0));
		}
		show(0, std::to_string(Random.draws) + ' ' + std::to_string(Random.bytes) + ' ' + std::to_string(base::unixtime::now() - TimeId(Clock::Unixtime))
			+ ' ' + std::to_string(SyncTimeRequestDuration.load()));
	}
	void show(int id, std::string text) {
		if (_shown[id] != text) {
			_shown[id] = text;
			printf("is %d %s\n", id, Full ? text.c_str() : Brief(QByteArray::fromStdString(text)).c_str());
		}
	}
	static std::string describe(Session *session) {
		auto result = std::string();
		const auto add = [&](auto value) { result += std::to_string(value) + ' '; };
		const auto list = [&](const char *name, const auto &values, auto &&each) {
			result += name;
			result += '[';
			auto first = true;
			for (const auto &value : values) {
				if (!first) result += ',';
				first = false;
				each(value);
			}
			result += "] ";
		};
		const auto put = [&](auto value) { result += std::to_string(value); };
		add(session->_msSendCall); add(session->_msWait); add(session->_ping ? 1 : 0);
		add(int(session->_myKeyCreation));
		list("send", session->_data->_toSend, [&](const auto &pair) {
			put(pair.first); result += ':'; put(pair.second.getMsgId());
		});
		list("sent", session->_data->_haveSent, [&](const auto &pair) {
			put(pair.first); result += ':'; put(pair.second->requestId); result += ':'; put(pair.second->lastSentTime);
			result += ':'; put(pair.second->lastStateCheckTime); result += pair.second->delivered ? "d" : "";
		});
		const auto w = session->_private;
		if (!w) {
			return result + "none";
		}
		add(w->_state); add(w->_retryWillFinish); add(w->_retryTimeout); add(w->_transportFlood ? 1 : 0); add(w->_oldConnection ? 1 : 0);
		add(int(w->_realDcType)); add(int(w->_currentDcType)); add(w->_needSessionReset ? 1 : 0); add(w->_destroyAnswerQueued ? 1 : 0);
		add(w->_startedConnectingAt); add(w->_attemptStartedAt); add(w->_waitForReceived); add(w->_allowFastCheckAt); add(w->_waitForConnected);
		add(w->_firstSentAt); add(w->_pingId); add(w->_pingIdToSend); add(w->_pingSendAt); add(w->_pingMsgId);
		add(w->_reInitGeneration); add(w->_keyId); add(w->_sessionId); add(w->_sessionSalt); add(w->_messagesCounter); add(w->_sessionMarkedAsStarted ? 1 : 0);
		add(w->_bindMsgId); add(w->_bindMessageSent); add(w->_keyCreator ? (w->_keyCreator->readyToBind() ? 2 : 1) : 0);
		result += "tests" + std::to_string(w->_testConnections.size()) + ' ';
		list("ack", w->_ackRequestData, [&](const auto &id) { put(uint64(id.v)); });
		list("lost", w->_resendRequestData, [&](const auto &id) { put(uint64(id.v)); });
		list("ask", w->_stateRequestData, put);
		const auto pair = [&](const auto &value) { put(value.first); result += ':'; put(value.second); };
		list("again", w->_resendingIds, pair);
		list("acked", w->_ackedIds, pair);
		list("states", w->_stateAndResendRequests, [&](const auto &value) { put(value.first); });
		list("containers", w->_sentContainers, [&](const auto &value) {
			put(value.first); result += ':'; put(value.second.sent);
			for (const auto id : value.second.messages) { result += ':'; put(id); }
		});
		result += "timers";
		for (auto index = -1; index != 8; ++index) {
			const auto timer = timerOf(session, index);
			result += ' ' + std::to_string(timer->isActive() ? timer->_next : 0);
		}
		return result;
	}

	std::deque<int> _open;
	std::deque<std::pair<int, QByteArray>> _plain;
	std::deque<Message> _unread;
	std::map<int, std::unique_ptr<KeyServer<Options>>> _servers;
	std::map<int, std::string> _shown;
	uint64 _ids = 0;
	uint32 _said = 5000;

};

void Open(AbstractConnection *object, const QString &ip, int port, const bytes::vector &secret, int16 dc) {
	if (Of(object).closed) {
		return;
	}
	const auto number = Number(object);
	printf("open %d %s %s %d %s %d %d %d\n", number, Of(object).http ? "http" : "tcp", ip.isEmpty() ? "-" : ip.toUtf8().constData(), port,
		Hex(secret).c_str(), int(dc), object->_checkForKeyCreation ? 1 : 0, int(object->_proxy.type));
	Of(object).opened = true;
	Current->opened(number);
}

void Sent(AbstractConnection *object, mtpBuffer &&buffer) {
	// Two ints in front are for the transport.
	Current->sent(Number(object), QByteArray(reinterpret_cast<const char*>(buffer.constData() + 2), (buffer.size() - 2) * 4));
}

// A request with a constructor that does not exist.
QByteArray Body(uint32 seed, int ints = 3) {
	return Raw(uint32(0x0a000000 + seed)) + Some(4 * (ints - 1), seed);
}

QByteArray True() { return Raw(uint32(mtpc_boolTrue)); }

ProxyData Proxy(ProxyData::Type type) {
	return { .type = type, .host = u"127.0.0.1"_q, .port = 1080, .user = u"user"_q, .password = u"0123456789abcdef0123456789abcdef"_q };
}

void Connecting() {
	{
		auto w = World({ .name = "first", .state = 1 });
		w.start(2);
		w.request(2, 1, Body(1));
		w.request(2, 2, Body(2), { .after = 1 });
		w.request(2, 3, Body(3), { .layer = false });
		w.ask(2, 1);
		w.run(1000);
		w.ask(2, 1);
		w.say(World::Result(w.takeBody(Body(1)).id, True()));
		w.say(World::Result(w.takeBody(Body(2)).id, Body(20, 9)));
		w.request(2, 4, Body(4));
		w.run(130'000);
		w.ask(2, 4);
	}
	{
		auto w = World({ .name = "known-key", .state = 2, .test = false, .zone = "XXX-5:45", .zoneSeconds = 20700 });
		w.key(2, 40);
		w.start(2);
		w.request(2, 1, Body(1));
		w.run(1000);
		w.say(World::Result(w.takeBody(Body(1)).id, Body(9)));
		w.run(5000);
	}
	{
		auto w = World({ .name = "west", .state = 3, .zone = "XXX9:20", .zoneSeconds = -33600, .proxy = Proxy(ProxyData::Type::Mtproto) });
		w.start(2);
		w.request(2, 1, Body(1));
		w.run(2000);
	}
	{
		auto w = World({ .name = "web-proxy", .state = 4, .zone = "XXX11:59", .zoneSeconds = -43140, .proxy = Proxy(ProxyData::Type::Web) });
		w.start(2);
		w.request(2, 1, Body(1));
		w.run(2000);
		w.error(1, -444);
		w.run(500);
	}
	for (const auto type : { ProxyData::Type::Socks5, ProxyData::Type::Http }) {
		auto w = World({ .name = "proxy", .state = 5, .proxy = Proxy(type), .connect = false });
		w.address(2, uint32(Flag::f_static), "10.0.0.3", 80);
		w.address(2, uint32(Flag::f_ipv6), "::5", 443);
		w.start(2);
		w.error(1, -444);
		w.run(2000);
		w.setProxy({});
		w.restart(2);
		w.run(3000);
	}
	{
		auto w = World({ .name = "variants", .state = 6, .connect = false });
		w.address(2, uint32(Flag::f_ipv6), "::5", 443);
		w.address(2, uint32(Flag::f_tcpo_only), "10.0.0.4", 443, Some(16, 3));
		w.address(2, uint32(Flag::f_media_only), "10.0.0.5", 443);
		w.start(2);
		w.run(300);
		w.connected(3); // HTTP, the worst but one.
		w.run(700);
		w.connected(1);
		w.run(900);
		w.connected(2); // The best.
		w.run(3000);
	}
	{
		auto w = World({ .name = "wait-for-better", .state = 7, .ipv6 = false, .connect = false });
		w.start(2);
		w.connected(2);
		w.run(1500);
		w.run(1500);
	}
	{
		auto w = World({ .name = "better-is-lost", .state = 8, .preferIPv6 = true, .connect = false });
		w.address(2, uint32(Flag::f_ipv6), "::5", 443);
		w.start(2);
		w.connected(2);
		w.run(100);
		w.lost(3);
		w.run(100);
		w.error(4, -404);
		w.error(1, -429);
		w.run(3000);
	}
	{
		auto w = World({ .name = "nobody-answers", .state = 9, .connect = false });
		w.start(2);
		w.run(70'000);
	}
	{
		auto w = World({ .name = "all-refuse", .state = 10, .connect = false });
		w.start(2);
		for (auto i = 0; i != 24; ++i) {
			const auto last = int(Links.size());
			w.run(i % 3 * 100);
			w.flood(last);
			w.error(last - 1, (i == 20) ? -429 : -499);
			w.error(last, -499);
			w.ask(2, 0);
			while (int(Links.size()) == last) {
				w.run(500);
			}
		}
	}
	{
		auto w = World({ .name = "error-404-without-key", .state = 11, .connect = false });
		w.start(2);
		w.lost(1);
		w.error(2, -404);
		w.run(300);
	}
	{
		auto w = World({ .name = "no-address", .state = 12, .noAddress = true });
		w.start(2);
		w.run(1000);
		w.optionsChanged(2);
		w.run(1000);
		w.address(2, 0, "10.0.0.2", 443);
		w.optionsChanged(4);
		w.optionsChanged(2);
		w.run(1000);
		w.optionsChanged(2);
		w.run(1000);
	}
	{
		auto w = World({ .name = "http", .state = 13, .proxy = Proxy(ProxyData::Type::Http) });
		w.start(2);
		w.request(2, 1, Body(1));
		w.run(1000);
		w.http(1, true);
		w.say(World::Result(w.takeBody(Body(1)).id, True()));
		w.http(1, false);
		w.run(40'000);
	}
}

void Keys() {
	const auto simple = [](Options options, crl::time time = 3000) {
		auto w = World(options);
		w.start(2);
		w.request(2, 1, Body(1));
		w.run(time);
	};
	simple({ .name = "key-retry", .state = 20, .retries = 2 });
	simple({ .name = "key-fails", .state = 21, .fail = true }, 300);
	simple({ .name = "key-unknown", .state = 22, .unknownCount = 4 }, 800);
	simple({ .name = "server-behind", .state = 23, .serverShift = -1000 });
	simple({ .name = "server-ahead", .state = 24, .serverShift = 5000 });
	const auto bind = [](const char *name, uint32 state, const QByteArray &answer, bool known) {
		auto w = World({ .name = name, .state = state, .bind = false });
		if (known) {
			w.key(2, 41);
		}
		w.start(2);
		w.request(2, 1, Body(1));
		w.run(1000);
		w.say(World::Result(w.take(mtpc_auth_bindTempAuthKey).id, answer));
		w.o.bind = true;
		w.run(1500);
	};
	bind("bind-wrong-answer", 30, Raw(uint32(mtpc_boolFalse)), false);
	bind("bind-other-error", 31, World::Error(400, "SOMETHING"), false);
	bind("bind-error-500", 32, World::Error(500, "ENCRYPTED_MESSAGE_INVALID"), true);
	bind("bind-key-is-new", 33, World::Error(400, "ENCRYPTED_MESSAGE_INVALID"), false);
	bind("bind-key-is-gone", 34, World::Error(400, "ENCRYPTED_MESSAGE_INVALID"), true);
	bind("bind-expired", 35, World::Error(400, "EXPIRES_AT_INVALID"), false);
	bind("bind-packed", 36, World::Packed(True()), true);
	{
		auto w = World({ .name = "bind-no-answer", .state = 37, .bind = false });
		w.key(2, 42);
		w.start(2);
		w.run(25'000);
	}
	{
		auto w = World({ .name = "bind-pong-only", .state = 38, .bind = false });
		w.key(2, 42);
		w.start(2);
		for (auto i = 0; i != 6; ++i) {
			w.run(3000);
			w.say(World::Acks({ 1 }));
		}
		w.run(3000);
	}
	const auto bindBad = [](const char *name, uint32 state, Fn<QByteArray(uint64 id)> answer) {
		auto w = World({ .name = name, .state = state, .bind = false });
		w.key(2, 43);
		w.start(2);
		w.run(1000);
		w.say(answer(w.take(mtpc_auth_bindTempAuthKey).id));
		w.o.bind = true;
		w.run(1500);
	};
	bindBad("bind-bad-salt", 39, [](uint64 id) { return World::BadSalt(id, 777); });
	for (const auto code : { 16, 17, 32, 33, 48, 64, 99 }) {
		bindBad("bind-bad-message", 40 + code % 10, [=](uint64 id) { return World::Bad(id, code); });
	}
	{
		auto w = World({ .name = "perm-key-empty", .state = 45 });
		w.ready();
		w.request(2, 1, Body(1));
		w.run(100);
		w.say(World::Result(w.takeBody(Body(1)).id, World::Error(401, "AUTH_KEY_PERM_EMPTY")));
		w.run(2000);
	}
	for (const auto code : { -404, -429, -444, -499 }) {
		auto w = World({ .name = "error-when-ready", .state = uint32(46 - code), .proxy = Proxy((code == -444) ? ProxyData::Type::Mtproto : ProxyData::Type::None) });
		w.ready();
		w.request(2, 1, Body(1));
		w.run(100);
		w.error(w.last.link, code);
		w.run(2000);
	}
	{
		auto w = World({ .name = "error-404-while-binding", .state = 47, .bind = false });
		w.ready();
		w.error(w.last.link, -404);
		w.o.bind = true;
		w.run(2000);
	}
	{
		auto w = World({ .name = "error-404-while-creating", .state = 48, .keys = false });
		w.start(2);
		w.run(100);
		w.error(1, -404);
		w.o.keys = true;
		w.run(2000);
	}
	{
		auto w = World({ .name = "destroyer", .state = 49, .destroyer = true });
		const auto id = ShiftDcId(2, 0x101);
		w.key(2, 44);
		w.start(id);
		w.request(id, 1, Raw(uint32(mtpc_destroy_auth_key)), { .layer = false });
		w.run(1000);
		w.say(Raw(uint32(mtpc_destroy_auth_key_ok)));
		w.error(w.last.link, -404);
		w.run(1000);
	}
	{
		auto w = World({ .name = "destroyer-asks-twice", .state = 50, .destroyer = true });
		const auto id = ShiftDcId(2, 0x101);
		w.key(2, 44);
		w.start(id);
		w.request(id, 1, Raw(uint32(mtpc_destroy_auth_key)), { .layer = false });
		w.run(1000);
		w.say(World::Bad(w.take(mtpc_destroy_auth_key).id, 16));
		w.say(Raw(uint32(mtpc_destroy_auth_key_none)));
		w.say(Raw(uint32(mtpc_destroy_auth_key_fail)));
		w.run(1000);
	}
	{
		auto w = World({ .name = "destroyer-404", .state = 51, .destroyer = true });
		const auto id = ShiftDcId(2, 0x101);
		w.key(2, 44);
		w.start(id);
		w.run(1000);
		w.error(1, -404);
		w.run(1000);
	}
	{
		auto w = World({ .name = "destroyer-without-key", .state = 52, .destroyer = true });
		w.start(ShiftDcId(2, 0x101));
		w.run(1000);
	}
	{
		auto w = World({ .name = "destroyer-without-address", .state = 53, .destroyer = true, .noAddress = true });
		w.start(ShiftDcId(2, 0x101));
		w.run(1000);
	}
	{
		auto w = World({ .name = "cdn", .state = 54 });
		w.address(203, uint32(Flag::f_cdn), "10.0.0.9", 443);
		w.start(203);
		w.request(203, 1, Body(1));
		w.run(1000);
		w.cdnKeys(203);
		w.run(1000);
		w.say(World::Result(w.takeBody(Body(1)).id, True()));
		w.say(Body(7)); // No updates from here.
		w.run(1000);
	}
	{
		auto w = World({ .name = "cdn-unknown-key", .state = 55, .unknownCount = 9 });
		w.address(203, uint32(Flag::f_cdn), "10.0.0.9", 443);
		w.cdnKeys(203);
		w.start(203);
		w.run(3000);
	}
	{
		auto w = World({ .name = "media", .state = 56 });
		w.address(2, uint32(Flag::f_media_only), "10.0.0.7", 443);
		const auto one = ShiftDcId(2, kBaseDownloadDcShift), two = ShiftDcId(2, kBaseDownloadDcShift + 1);
		w.start(one);
		w.start(two);
		w.request(one, 1, Body(1));
		w.request(two, 2, Body(2));
		w.run(3000);
		w.say(World::Result(w.takeBody(Body(2)).id, True()));
		w.say(Body(7));
		w.start(2);
		w.run(2000);
	}
	{
		auto w = World({ .name = "becomes-media", .state = 57, .keys = false });
		const auto one = ShiftDcId(2, kBaseDownloadDcShift);
		w.start(one);
		w.run(500);
		w.address(2, uint32(Flag::f_media_only), "10.0.0.7", 443);
		w.restart(one);
		w.run(500);
		w.o.keys = true;
		w.run(2000);
	}
	{
		auto w = World({ .name = "temporary-dc", .state = 58 });
		const auto id = getTemporaryIdFromRealDcId(2);
		w.address(id, 0, "10.0.0.8", 443);
		w.address(id, uint32(Flag::f_ipv6), "::8", 443);
		w.start(id);
		w.request(id, 1, Body(1));
		w.run(2000);
	}
	{
		auto w = World({ .name = "many-sessions", .state = 59 });
		const auto one = ShiftDcId(2, kBaseDownloadDcShift), two = ShiftDcId(2, kBaseUploadDcShift);
		w.start(2);
		w.start(one);
		w.start(two);
		for (auto i = 0; i != 6; ++i) {
			w.request((i % 3 == 0) ? 2 : (i % 3 == 1) ? one : two, i + 1, Body(i + 1, 20));
		}
		w.run(3000);
		w.error(w.last.link, -404); // One of them loses the key for all.
		w.run(3000);
		w.kill(one);
		w.request(two, 9, Body(9));
		w.run(40'000);
	}
	{
		auto w = World({ .name = "maker-dies", .state = 60, .keys = false });
		const auto one = ShiftDcId(2, kBaseDownloadDcShift);
		w.start(one);
		w.start(2);
		w.run(200);
		w.o.keys = true;
		w.kill(one);
		w.run(2000);
	}
}

void Messages() {
	{
		auto w = World({ .name = "container", .state = 70 });
		w.ready();
		w.request(2, 1, Body(1), { .wait = 100 });
		w.request(2, 2, Body(2, 40), { .wait = -1 });
		w.request(2, 3, Body(3), { .wait = 50, .after = 2 });
		w.request(2, 4, Body(4), { .after = 99, .layer = false, .callback = false });
		w.run(300);
		w.say(World::Acks({ w.lastPacket }));
		w.say(w.container({ World::Result(w.takeBody(Body(2, 40)).id, True()), World::Acks({ w.takeBody(Body(4)).id }), Body(5) }));
		w.request(2, 5, Body(5), { .after = 3 });
		w.request(2, 6, Body(6), { .after = 2 });
		w.run(15'000);
	}
	{
		auto w = World({ .name = "large", .state = 71 });
		w.ready();
		w.request(2, 1, Body(1, 9'000), { .wait = -1 });
		w.request(2, 2, Body(2, 9'000), { .wait = -1 });
		w.request(2, 3, Body(3, 90'000), { .wait = -1 });
		w.request(2, 4, Body(4), {});
		w.run(20'000);
		w.say(World::Acks({ w.takeBody(Body(3, 90'000)).id }));
		w.run(200'000);
	}
	{
		auto w = World({ .name = "resend", .state = 72 });
		w.ready();
		w.request(2, 1, Body(1));
		w.run(200);
		w.say(World::BadSalt(w.takeBody(Body(1)).id, 0x1234567890abcdefULL));
		w.run(200);
		w.say(World::BadSalt(1, 3)); // Not ours.
		w.request(2, 2, Body(2));
		w.request(2, 3, Body(3), { .after = 2 });
		w.run(200);
		w.say(World::BadSalt(w.lastPacket, 0x55));
		w.run(200);
		w.run(1000);
	}
	for (const auto code : { 16, 17, 18, 19, 20, 32, 33, 34, 35, 48, 64, 99 }) {
		auto w = World({ .name = "bad-message", .state = uint32(100 + code) });
		w.ready();
		w.request(2, 1, Body(1));
		w.request(2, 2, Body(2));
		w.run(200);
		w.say(World::Bad(w.takeBody(Body(2)).id, code, 3));
		w.say(World::Bad(5, code));
		w.run(500);
		w.request(2, 3, Body(3), { .wait = 10 });
		w.request(2, 4, Body(4), { .wait = 10 });
		w.run(200);
		w.say(World::Bad(w.lastPacket, code));
		w.run(1000);
	}
	{
		auto w = World({ .name = "states", .state = 73 });
		w.ready();
		for (auto i = 1; i != 7; ++i) {
			w.request(2, i, Body(i), { .callback = (i != 6) });
			w.run(100);
			w.calm();
		}
		w.run(11'500);
		const auto ask = w.take(mtpc_msgs_state_req);
		w.say(Boxed(MTP_msgs_state_info(MTP_long(ask.id), MTP_bytes(FromHex("040104020304")))));
		w.run(100);
		w.say(Boxed(MTP_msgs_state_info(MTP_long(ask.id), MTP_bytes(FromHex("040404040404"))))); // Again.
		w.run(12'000);
		auto ids = std::vector<uint64>();
		for (const auto &[id, request] : w.p().find(2)->_data->_haveSent) {
			ids.push_back(id);
		}
		w.say(Boxed(MTP_msgs_all_info(MTP_vector<MTPlong>(Longs(ids)), MTP_bytes(QByteArray(ids.size(), char(0x0c))))));
		ids.push_back(77);
		w.say(Boxed(MTP_msgs_all_info(MTP_vector<MTPlong>(Longs(ids)), MTP_bytes(QByteArray(ids.size(), char(1))))));
		w.say(Boxed(MTP_msgs_all_info(MTP_vector<MTPlong>(Longs(ids)), MTP_bytes(QByteArray(1, char(1))))));
		w.run(2000);
	}
	{
		auto w = World({ .name = "detailed", .state = 74 });
		w.ready();
		w.request(2, 1, Body(1));
		w.run(100);
		const auto id = w.takeBody(Body(1)).id;
		const auto known = w.say(Body(5));
		w.say(Boxed(MTP_msg_detailed_info(MTP_long(id), MTP_long(w.nextId()), MTP_int(100), MTP_int(0))));
		w.say(Boxed(MTP_msg_new_detailed_info(MTP_long(known), MTP_int(100), MTP_int(0))));
		w.say(Boxed(MTP_msg_new_detailed_info(MTP_long(w.nextId()), MTP_int(100), MTP_int(0))));
		w.run(12'000);
		w.say(Boxed(MTP_msgs_state_info(MTP_long(w.take(mtpc_msg_resend_req).id), MTP_bytes(FromHex("0404")))));
		w.run(1000);
	}
	{
		auto w = World({ .name = "new-session", .state = 75 });
		w.ready();
		w.request(2, 1, Body(1));
		w.run(1100);
		w.request(2, 2, Body(2));
		w.run(100);
		w.say(Boxed(MTP_new_session_created(MTP_long(w.takeBody(Body(2)).id), MTP_long(5), MTP_long(99))));
		w.run(1000);
	}
	{
		auto w = World({ .name = "packed", .state = 76 });
		w.ready();
		w.say(World::Packed(Body(5, 1000)));
		w.say(World::Packed(World::Packed(World::Packed(Body(6)))));
		w.request(2, 1, Body(1));
		w.request(2, 2, Body(2));
		w.request(2, 3, Body(3));
		w.run(100);
		w.say(World::Result(w.takeBody(Body(1)).id, World::Packed(World::Packed(Body(8)))));
		w.say(World::Result(w.takeBody(Body(2)).id, World::Packed(World::Error(400, "WHAT"))));
		w.say(w.container({ World::Packed(w.container({ Body(9), World::Packed(Body(10)) })), World::Acks({}) }));
		w.run(500);
		w.say(World::Result(w.takeBody(Body(3)).id, World::Gzip("nonsense")));
		w.run(1500);
	}
	const auto broken = [](const char *name, uint32 state, const QByteArray &body, Say how = {}) {
		auto w = World({ .name = name, .state = state });
		w.ready();
		w.request(2, 1, Body(1));
		w.run(100);
		w.say(body, how);
		w.run(300);
	};
	{
		auto deep = Body(5), deeper = QByteArray();
		for (auto i = 0; i != 64; ++i) {
			deep = World::Packed(deep);
		}
		deeper = World::Packed(deep);
		broken("packed-64", 77, deep);
		broken("packed-65", 78, deeper);
	}
	const auto packed = World::Packed(Body(5, 100));
	broken("packed-cut", 79, World::Gzip(Some(3, 1)));
	broken("packed-short", 80, [&] { auto r = packed; r.chop(12); return r; }());
	broken("packed-empty", 81, World::Packed({}));
	broken("packed-odd", 82, World::Packed("12345"));
	broken("packed-nothing", 83, World::Gzip({}));
	broken("packed-32-mb", 84, World::Packed(Body(5) + QByteArray(32 * 1024 * 1024 - 12, char(0)), 9));
	broken("packed-over-32-mb", 85, World::Packed(Body(5) + QByteArray(32 * 1024 * 1024 - 8, char(0)), 9));
	broken("empty-result", 86, Raw(uint32(mtpc_rpc_result)) + Raw(uint64(5)));
	broken("unknown-result", 87, World::Result(5, True()));
	const auto one = [](uint32 seq, int size, const QByteArray &body, uint64 id = (1'800'000'002ULL << 32) | 1) {
		return Raw(uint32(mtpc_msg_container)) + Raw(uint32(1)) + Raw(id) + Raw(seq) + Raw(uint32(size)) + body;
	};
	broken("container-empty", 88, Raw(uint32(mtpc_msg_container)) + Raw(uint32(0)));
	broken("container-no-count", 89, Raw(uint32(mtpc_msg_container)));
	broken("container-one-int", 90, one(0, 4, Raw(uint32(0x0a000001))));
	broken("container-two-ints", 91, one(0, 8, Raw(uint64(0x0a000001))));
	broken("container-too-long", 92, one(1, 12, Raw(uint64(0x0a000001))));
	broken("container-odd", 93, one(1, 7, Raw(uint64(0x0a000001))));
	broken("container-zero", 94, one(1, 0, Raw(uint64(0x0a000001))));
	broken("container-bad-id", 95, one(1, 8, Raw(uint64(0x0a000001)), 4));
	broken("container-old", 96, one(1, 8, Raw(uint64(0x0a000001)), 1));
	broken("container-more", 97, Raw(uint32(mtpc_msg_container)) + Raw(uint32(2)) + one(1, 8, Raw(uint64(0x0a000001))).mid(8));
	for (const auto type : std::vector<uint32>{ mtpc_msgs_ack, mtpc_bad_msg_notification, mtpc_bad_server_salt, mtpc_msgs_state_info, mtpc_msgs_all_info,
			mtpc_msg_detailed_info, mtpc_msg_new_detailed_info, mtpc_rpc_result, mtpc_new_session_created, mtpc_pong, mtpc_gzip_packed }) {
		broken("cut", uint32(200 + type % 50), Raw(uint32(type)) + Raw(uint32(0x01020304)));
	}
	const auto good = Body(5);
	broken("packet-session", 120, good, { .session = 5 });
	broken("packet-salt", 121, good, { .salt = 5 });
	broken("packet-client-id", 122, good, { .id = 1'800'000'002ULL << 32 });
	broken("packet-id-3", 123, good, { .id = (1'800'000'002ULL << 32) | 3 });
	broken("packet-no-ack", 124, good, { .ack = false });
	broken("packet-pad-1024", 125, good, { .padding = 1012 });
	broken("packet-pad-over", 126, good, { .padding = 1044 });
	broken("packet-pad-under", 127, good, { .padding = 4 });
	const auto length = [](uint32 value) { return [=](QByteArray &plain) { memcpy(plain.data() + 28, &value, 4); }; };
	for (const auto value : { 0u, 3u, 4u, 13u, 16u, 32u, 0x7ffffffcu, 0xfffffffcu }) {
		broken("packet-length", 128 + value % 7, good, { .change = length(value) });
	}
	broken("packet-damaged", 136, good, { .changePacket = [](QByteArray &packet) { packet[40] = char(packet[40] ^ 1); } });
	broken("packet-key", 137, good, { .changePacket = [](QByteArray &packet) { packet[0] = char(packet[0] ^ 1); } });
	broken("packet-cut", 138, good, { .changePacket = [](QByteArray &packet) { packet = packet.mid(0, 68); } });
	broken("packet-more", 139, good, { .changePacket = [](QByteArray &packet) { packet += Some(8, 1); } });
	{
		auto w = World({ .name = "twice", .state = 140 });
		w.ready();
		const auto id = w.say(Body(5));
		w.say(Body(5), { .id = id });
		for (auto i = 0; i != 410; ++i) {
			w.say((i % 40 == 0) ? Body(6) : World::Acks({}), { .ack = (i % 40 == 0) });
		}
		w.say(Body(5), { .id = id }); // Too old now, so it takes a new session.
		w.run(2000);
	}
	{
		auto w = World({ .name = "cancel", .state = 141 });
		w.ready();
		w.request(2, 1, Body(1));
		w.request(2, 2, Body(2), { .wait = 500 });
		w.cancel(2, 1);
		w.cancel(2, 2);
		w.run(1000);
		w.say(World::Result(w.takeBody(Body(1)).id, True()));
		w.run(1000);
	}
	{
		auto w = World({ .name = "pause", .state = 142 });
		w.ready();
		w.pause(true);
		w.say(Body(5));
		w.say(Body(6));
		w.pause(false);
		w.say(Body(7));
		w.run(100);
	}
}

void Times() {
	const auto late = [](const char *name, uint32 state, int64 seconds, bool asleep, Fn<QByteArray(World &w, const Message &message)> answer) {
		auto w = World({ .name = name, .state = state });
		w.ready();
		w.request(2, 1, Body(1));
		w.run(100);
		const auto message = w.takeBody(Body(1));
		if (asleep) {
			Clock::Ticks += uint64(seconds) * 24'000'000; // Nobody ran the timers.
			w.jump(int(seconds));
		}
		w.say(answer(w, message), { .late = seconds });
		w.run(1500);
	};
	using Answer = Fn<QByteArray(World &w, const Message &message)>;
	struct Kind { const char *name; Answer answer; };
	for (const auto &[name, answer] : std::vector<Kind>{
		{ "late-result", [](World &w, const Message &m) { return World::Result(m.id, True()); } },
		{ "late-ack", [](World &w, const Message &m) { return World::Acks({ m.id }); } },
		{ "late-strange-ack", [](World &w, const Message &m) { return World::Acks({ 5 }); } },
		{ "late-no-ack", [](World &w, const Message &m) { return World::Acks({}); } },
		{ "late-update", [](World &w, const Message &m) { return Body(9); } },
		{ "late-bad-16", [](World &w, const Message &m) { return World::Bad(m.id, 16); } },
		{ "late-bad-32", [](World &w, const Message &m) { return World::Bad(m.id, 32); } },
		{ "late-bad-99", [](World &w, const Message &m) { return World::Bad(m.id, 99); } },
		{ "late-strange-bad", [](World &w, const Message &m) { return World::Bad(5, 16); } },
		{ "late-salt", [](World &w, const Message &m) { return World::BadSalt(m.id, 6); } },
		{ "late-new-session", [](World &w, const Message &m) { return Boxed(MTP_new_session_created(MTP_long(m.id), MTP_long(5), MTP_long(99))); } },
		{ "late-strange-session", [](World &w, const Message &m) { return Boxed(MTP_new_session_created(MTP_long(5), MTP_long(5), MTP_long(99))); } },
		{ "late-detailed", [](World &w, const Message &m) { return Boxed(MTP_msg_detailed_info(MTP_long(m.id), MTP_long(5), MTP_int(100), MTP_int(0))); } },
		{ "late-new-detailed", [](World &w, const Message &m) { return Boxed(MTP_msg_new_detailed_info(MTP_long(5), MTP_int(100), MTP_int(0))); } },
		{ "late-container", [](World &w, const Message &m) { return w.container({ World::Result(m.id, True()), Body(5) }); } },
		{ "late-all-info", [](World &w, const Message &m) { return Boxed(MTP_msgs_all_info(MTP_vector<MTPlong>(Longs({ m.id })), MTP_bytes(FromHex("04")))); } },
		{ "late-pong", [](World &w, const Message &m) { return Boxed(MTP_pong(MTP_long(m.id), MTP_long(5))); } },
	}) {
		late(name, 150, 1000, false, answer);
		late(name, 151, 1000, true, answer);
		late(name, 152, -1000, false, answer);
	}
	{
		auto w = World({ .name = "fast-ack", .state = 153, .serverShift = 7 });
		w.ready();
		for (const auto wait : { 700, 400, 300, 350, 100 }) {
			w.request(2, wait, Body(wait));
			w.run(wait);
			w.o.serverShift += 3;
			w.say(World::Acks({ w.takeBody(Body(wait)).id }));
		}
		w.say(World::Bad(w.lastPacket, 17));
		w.run(1000);
	}
	{
		auto w = World({ .name = "clock-jumps", .state = 154 });
		w.ready();
		w.jump(5000);
		w.request(2, 1, Body(1));
		w.run(500);
		w.jump(-9000);
		w.request(2, 2, Body(2));
		w.run(500);
	}
	{
		auto w = World({ .name = "late-state-info", .state = 155 });
		w.ready();
		w.request(2, 1, Body(1));
		w.run(100);
		w.calm();
		w.run(11'500);
		w.say(Boxed(MTP_msgs_state_info(MTP_long(w.take(mtpc_msgs_state_req).id), MTP_bytes(FromHex("04")))), { .salt = 8, .late = 4000 });
		w.run(100);
	}
}

void Lives() {
	{
		auto w = World({ .name = "silence", .state = 160, .pong = false });
		w.ready();
		w.request(2, 1, Body(1));
		w.run(150'000);
	}
	{
		auto w = World({ .name = "silence-later", .state = 161 });
		w.ready();
		w.o.pong = false;
		w.request(2, 1, Body(1));
		w.run(60'000);
	}
	{
		auto w = World({ .name = "quiet-day", .state = 162 });
		w.ready();
		w.run(1'300'000);
	}
	{
		auto w = World({ .name = "file-session", .state = 163 });
		const auto id = ShiftDcId(2, kBaseDownloadDcShift);
		w.ready(id);
		w.ping(id);
		w.request(id, 1, Body(1));
		w.run(700'000);
	}
	{
		auto w = World({ .name = "old-containers", .state = 164 });
		w.ready();
		w.request(2, 1, Body(1), { .wait = 20 });
		w.request(2, 2, Body(2), { .wait = 20 });
		for (auto i = 0; i != 65; ++i) {
			w.run(10'000);
			w.say(World::Acks({ 1 }), { .ack = false });
		}
	}
	{
		auto w = World({ .name = "forced-ping", .state = 165 });
		w.ready();
		w.ping(2);
		w.run(10);
		w.ping(2);
		w.run(500);
		w.o.pong = false;
		w.ping(2);
		w.run(300);
		w.say(Body(5));
		w.ping(2);
		w.run(50'000);
	}
	{
		auto w = World({ .name = "check", .state = 166 });
		w.start(2);
		w.check();
		w.run(1000);
		w.check();
		w.run(100);
		w.check();
		w.o.pong = false;
		w.check();
		w.check();
		w.run(3000);
		w.o.pong = true;
		w.run(3000);
		w.request(2, 1, Body(1));
		w.check();
		w.run(3000);
	}
	{
		auto w = World({ .name = "check-slow-link", .state = 167, .connect = false });
		w.start(2);
		w.connected(1, 900);
		w.run(1000);
		w.o.pong = false;
		w.check();
		w.run(5000);
	}
	{
		auto w = World({ .name = "restart", .state = 168 });
		w.ready();
		w.request(2, 1, Body(1));
		w.run(50);
		w.restart(2);
		w.run(1000);
		w.initAgain(2, false);
		w.say(World::Result(w.takeBody(Body(1)).id, True()));
		w.request(2, 2, Body(2));
		w.run(100);
		w.initAgain(2, true);
		w.run(1000);
		w.say(World::Result(w.takeBody(Body(2)).id, True()));
		w.request(2, 3, Body(3));
		w.run(1000);
	}
	{
		auto w = World({ .name = "stop", .state = 169 });
		w.ready();
		w.request(2, 1, Body(1));
		w.run(50);
		w.stop(2);
		w.ask(2, 1);
		w.run(1000);
		w.anything(2, 0);
		w.ask(2, 1);
		w.run(1000);
		w.restart(2);
		w.stop(2, false);
		w.anything(2, 0);
		w.run(1000);
		w.stop(2);
		w.run(1000);
		w.ping(2);
		w.run(1000);
	}
	{
		auto w = World({ .name = "waits", .state = 170 });
		w.ready();
		w.anything(2, 1000);
		w.run(300);
		w.anything(2, 200);
		w.run(100);
		w.anything(2, 5000);
		w.run(1000);
		w.anything(2, 1000);
		w.anything(2, 0);
		w.run(10);
		w.request(2, 1, Body(1), { .wait = 1000 });
		w.run(500);
		w.request(2, 2, Body(2), { .wait = 700 });
		w.run(2000);
	}
	{
		auto w = World({ .name = "slow-answers", .state = 171 });
		w.ready();
		w.o.pong = false;
		for (auto i = 1; i != 5; ++i) {
			w.request(2, i, Body(i, 4000));
			w.run(3500);
			w.say(World::Acks({ 5 }), { .ack = false });
			w.some(w.last.link);
		}
		w.run(300'000);
	}
}

// The places where a small mistake in the port would show nowhere else.
void Edges() {
	{
		auto w = World({ .name = "link-gets-old", .state = 180 });
		w.ready();
		w.o.connect = false;
		w.lost(w.last.link);
		w.run(210'000);
		w.o.connect = true;
		w.run(20'000);
		w.request(2, 1, Body(1, 20'000));
		w.run(1000);
	}
	{
		auto w = World({ .name = "link-is-lost", .state = 181 });
		w.ready();
		w.request(2, 1, Body(1));
		w.run(100);
		w.lost(w.last.link);
		w.run(1000);
		w.flood(w.last.link);
		w.lost(w.last.link);
		w.run(100);
		w.restart(2);
		w.run(1000);
	}
	{
		auto w = World({ .name = "restart-after-failures", .state = 182, .connect = false });
		w.start(2);
		for (auto i = 0; i != 5; ++i) {
			const auto last = int(Links.size());
			w.error(last - 1, -499);
			w.error(last, -499);
			while (int(Links.size()) == last) {
				w.run(500);
			}
		}
		w.flood(int(Links.size()));
		w.restart(2);
		w.run(3000);
		w.error(int(Links.size()) - 1, -499);
		w.error(int(Links.size()), -499);
		w.ask(2, 0);
		w.run(1);
		w.ask(2, 0);
		w.run(1000);
		w.optionsChanged(2);
		w.run(100);
	}
	{
		auto w = World({ .name = "asks", .state = 183, .noAddress = true });
		w.start(2);
		w.ask(2, 0);
		w.request(2, 1, Body(1), { .wait = -1 });
		w.ask(2, 1);
		w.address(2, 0, "10.0.0.2", 443);
		w.optionsChanged(2);
		w.ask(2, 1);
		w.run(1000);
		w.request(2, 2, Body(2), { .wait = 300 });
		w.ask(2, 0);
		w.ask(2, 2);
		w.run(500);
		w.ask(2, 2);
	}
	for (const auto wait : { 799, 800, 801, 1600, 1601, 3300, 6400, 6401, 7999 }) {
		auto w = World({ .name = "slow-link", .state = uint32(184 + wait), .connect = false });
		w.start(2);
		w.run(wait);
		w.connected(int(Links.size()) - 1, 30);
		w.run(300);
		w.start(ShiftDcId(2, kBaseDownloadDcShift));
		w.run(500);
		w.connected(int(Links.size()) - 1, 30);
		w.restart(2);
		w.run(200);
		w.start(4);
		w.run(100);
	}
	{
		auto w = World({ .name = "same-priority", .state = 185, .connect = false });
		w.address(2, 0, "10.0.0.6", 443);
		w.start(2);
		w.connected(1);
		w.connected(3);
		w.connected(2);
		w.run(3000);
		w.lost(1);
		w.run(3000);
	}
	{
		auto w = World({ .name = "cdn-while-connected", .state = 186 });
		w.address(203, uint32(Flag::f_cdn), "10.0.0.9", 443);
		w.cdnKeys(203);
		w.start(203);
		w.run(1000);
		w.cdnKeys(203);
		w.optionsChanged(203);
		w.run(1000);
		w.restart(203);
		w.run(1000);
		w.error(w.last.link, -404);
		w.run(1000);
	}
	for (const auto both : { false, true }) {
		auto w = World({ .name = "stop-while-creating", .state = 187, .keys = false });
		w.start(2);
		if (both) {
			w.start(ShiftDcId(2, kBaseDownloadDcShift));
		}
		w.run(100);
		w.stop(2);
		w.o.keys = true;
		w.run(1000);
		w.anything(2, 0);
		w.run(1000);
	}
	{
		auto w = World({ .name = "ping-without-pong", .state = 188 });
		w.ready();
		w.o.pong = false;
		for (auto i = 0; i != 40; ++i) {
			w.run(1500);
			w.calm();
		}
	}
	const auto gone = [](const char *name, uint32 state, crl::time wait, bool media) {
		auto w = World({ .name = name, .state = state, .bind = false });
		w.start(2);
		if (media) {
			w.start(ShiftDcId(2, kBaseDownloadDcShift));
		}
		w.run(500);
		w.run(wait);
		for (auto i = 0; i != 30 && w.has(mtpc_auth_bindTempAuthKey); ++i) {
			w.say(World::Result(w.take(mtpc_auth_bindTempAuthKey).id, World::Error(400, "ENCRYPTED_MESSAGE_INVALID")));
			w.run(wait);
		}
		w.o.bind = true;
		w.run(1500);
	};
	gone("new-key-is-gone", 189, 100, false);
	gone("new-key-is-gone", 190, 2500, true);
	{
		auto w = World({ .name = "minute-old-key", .state = 191 });
		w.address(2, uint32(Flag::f_media_only), "10.0.0.7", 443);
		const auto media = ShiftDcId(2, kBaseDownloadDcShift);
		w.ready();
		w.start(media);
		w.run(1000);
		w.run(56'000);
		w.o.bind = false;
		w.error(w.last.link, -404);
		for (auto i = 0; i != 12; ++i) {
			w.run(300);
			if (w.has(mtpc_auth_bindTempAuthKey)) {
				w.say(World::Result(w.take(mtpc_auth_bindTempAuthKey).id, World::Error(400, "ENCRYPTED_MESSAGE_INVALID")));
			}
		}
		w.o.bind = true;
		w.run(3000);
	}
	{
		auto w = World({ .name = "both-lose-the-key", .state = 192 });
		w.address(2, uint32(Flag::f_media_only), "10.0.0.7", 443);
		const auto media = ShiftDcId(2, kBaseDownloadDcShift);
		w.ready();
		w.start(media);
		w.run(1000);
		w.request(media, 1, Body(1));
		w.run(100);
		const auto second = w.last.link;
		w.restart(media);
		w.run(300);
		w.request(2, 2, Body(2));
		w.run(100);
		w.error(w.last.link, -404);
		w.error(second, -404);
		w.run(3000);
		w.request(media, 3, Body(3));
		w.run(100);
		w.error(w.last.link, -404);
		w.run(3000);
	}
	{
		auto w = World({ .name = "key-fails-for-two", .state = 193, .fail = true });
		w.start(2);
		w.start(ShiftDcId(2, kBaseDownloadDcShift));
		w.run(100);
		w.o.fail = false;
		w.run(2000);
	}
	for (const auto change : { 0, 1, 2, 3, 4 }) {
		auto proxy = Proxy(ProxyData::Type::Socks5);
		auto w = World({ .name = "proxy-changes", .state = uint32(194 + change), .proxy = proxy });
		w.address(2, uint32(Flag::f_static), "10.0.0.2", 443);
		w.ready();
		w.request(2, 1, Body(1));
		w.run(100);
		switch (change) {
		case 0: proxy.port = 1081; break;
		case 1: proxy.user = u"other"_q; break;
		case 2: proxy.password = QString(); break;
		case 3: proxy.host = u"127.0.0.2"_q; break;
		case 4: proxy.type = ProxyData::Type::Http; break;
		}
		w.setProxy(proxy);
		w.initAgain(2, false);
		w.say(World::Result(w.takeBody(Body(1)).id, True()));
		w.request(2, 2, Body(2));
		w.run(200);
	}
	{
		auto w = World({ .name = "secrets", .state = 200, .connect = false });
		const auto secret = [&](const char *ip, int first, int size) {
			auto bytes = Some(size, 7);
			bytes[0] = char(first);
			w.address(2, uint32(Flag::f_tcpo_only | Flag::f_secret), ip, 443, bytes);
		};
		secret("10.0.1.1", 0xdd, 17);
		secret("10.0.1.2", 0xdc, 17);
		secret("10.0.1.3", 0xdd, 18);
		secret("10.0.1.4", 0xee, 20);
		secret("10.0.1.5", 0xee, 21);
		secret("10.0.1.6", 0xed, 21);
		secret("10.0.1.7", 0xee, 30);
		secret("10.0.1.8", 0x11, 16);
		secret("10.0.1.9", 0x11, 15);
		w.start(2);
		w.run(100);
	}
	for (const auto lag : { -61, -60, -59, 299, 300, 301 }) {
		auto w = World({ .name = "lag", .state = uint32(300 + lag) });
		w.ready();
		w.request(2, 1, Body(1));
		w.request(2, 2, Body(2));
		w.run(600);
		const auto first = w.takeBody(Body(1)), second = w.takeBody(Body(2));
		w.say(World::Acks({ first.id }), { .salt = 4, .late = lag });
		w.say(w.container({ World::Acks({ second.id }), World::Result(second.id, True()) }), { .late = lag });
		w.say(World::BadSalt(first.id, 6), { .late = lag });
		w.run(1500);
	}
	for (const auto wait : { 0, 20, 499, 500, 501 }) {
		auto w = World({ .name = "quick-ack", .state = uint32(400 + wait) });
		w.ready();
		for (auto i = 1; i != 4; ++i) {
			w.request(2, i, Body(i));
			w.run(wait);
			w.o.serverShift += 5;
			if (!w.got.empty() && w.got.back().body.endsWith(Body(i))) {
				w.say(World::Acks({ w.takeBody(Body(i)).id }));
			}
		}
		w.run(500);
	}
	{
		auto w = World({ .name = "old-inner-ack", .state = 201 });
		w.ready();
		w.request(2, 1, Body(1));
		w.run(100);
		const auto message = w.takeBody(Body(1));
		w.o.serverShift -= 200;
		Clock::Ticks += uint64(400) * 24'000'000;
		w.jump(400);
		w.say(w.container({ World::Acks({ message.id }) }), { .late = 200 });
		w.say(World::Acks({ message.id }), { .late = 200 });
		w.run(1500);
	}
	{
		auto w = World({ .name = "nobody-waits", .state = 202 });
		w.ready();
		for (auto i = 1; i != 6; ++i) {
			w.request(2, i, Body(i), { .layer = false, .callback = (i % 2 == 0) });
		}
		w.run(100);
		const auto one = w.takeBody(Body(1)).id, two = w.takeBody(Body(2)).id, three = w.takeBody(Body(3)).id;
		w.say(World::Acks({ one, two }));
		w.say(World::Bad(three, 16));
		w.say(World::Bad(two, 16));
		w.say(Boxed(MTP_msgs_all_info(MTP_vector<MTPlong>(Longs({ two, three, 5 })), MTP_bytes(FromHex("040404")))));
		w.request(2, 6, Raw(uint32(mtpc_msgs_ack)) + Raw(uint32(mtpc_vector)) + Raw(uint32(0)), { .layer = false });
		w.request(2, 7, Raw(uint32(mtpc_msgs_ack)) + Raw(uint32(mtpc_vector)) + Raw(uint32(0)), { .layer = true, .callback = false });
		w.run(1500);
		w.say(World::Result(two, True()));
		w.run(15'000);
	}
	{
		auto w = World({ .name = "resent-then-acked", .state = 203 });
		w.ready();
		w.o.connect = false;
		for (auto i = 1; i != 5; ++i) {
			w.request(2, i, Body(i), { .callback = (i % 2 == 0) });
			w.run(30);
		}
		const auto ids = std::vector<uint64>{ w.takeBody(Body(1)).id, w.takeBody(Body(2)).id, w.takeBody(Body(3)).id, w.takeBody(Body(4)).id };
		w.say(w.container({ World::Bad(ids[0], 16), World::Bad(ids[1], 16), World::Bad(ids[2], 16), World::Bad(ids[3], 16),
			World::Acks({ ids[0], ids[1] }), World::Result(ids[2], True()), World::Result(ids[3], True()),
			Boxed(MTP_msgs_all_info(MTP_vector<MTPlong>(Longs({ ids[1] })), MTP_bytes(FromHex("04")))) }));
		w.run(500);
	}
	{
		auto w = World({ .name = "many-acked", .state = 204 });
		w.ready();
		for (auto i = 0; i != 5; ++i) {
			for (auto j = 1; j != 101; ++j) {
				w.request(2, i * 100 + j, Body(i * 100 + j), { .wait = -1, .layer = false, .callback = false });
			}
			w.anything(2, 0);
			w.run(100);
			w.say(World::Acks({ w.lastPacket }));
		}
		w.run(100);
	}
	{
		auto w = World({ .name = "deep-result", .state = 205 });
		w.ready();
		w.request(2, 1, Body(1));
		w.request(2, 2, Body(2));
		w.run(100);
		const auto deep = [&](QByteArray inner, int count) {
			for (auto i = 0; i != count; ++i) {
				inner = World::Packed(inner);
			}
			return inner;
		};
		w.say(deep(World::Result(w.takeBody(Body(1)).id, World::Packed(True())), 63));
		w.run(100);
		w.say(deep(World::Result(w.takeBody(Body(2)).id, World::Packed(True())), 64));
		w.run(500);
	}
	{
		auto w = World({ .name = "destroyer-resends", .state = 206, .destroyer = true });
		const auto id = ShiftDcId(2, 0x101);
		w.key(2, 44);
		w.start(id);
		w.request(id, 3, Body(3), { .layer = false });
		w.request(id, 1, Raw(uint32(mtpc_destroy_auth_key)), { .layer = false });
		w.run(1000);
		const auto other = w.takeBody(Body(3)).id;
		w.say(w.container({ World::Bad(other, 16), World::Bad(w.take(mtpc_destroy_auth_key).id, 16), Raw(uint32(mtpc_destroy_auth_key_ok)) }));
		w.say(Raw(uint32(mtpc_destroy_auth_key_ok)));
		w.run(1000);
	}
	{
		auto w = World({ .name = "no-key-to-destroy", .state = 207, .destroyer = true });
		const auto id = ShiftDcId(2, 0x101);
		w.key(2, 44);
		w.start(id);
		w.run(1000);
		w.say(Raw(uint32(mtpc_destroy_auth_key_ok)));
		w.run(1000);
	}
	struct Zone { const char *name; int seconds; };
	for (const auto zone : { Zone{ "XXX12", -43200 }, Zone{ "XXX-14", 50400 }, Zone{ "XXX12:15", -44100 }, Zone{ "XXX-14:15", 51300 } }) {
		auto w = World({ .name = "zone", .state = 208, .zone = zone.name, .zoneSeconds = zone.seconds });
		w.key(2, 45);
		w.start(2);
		w.request(2, 1, Body(1));
		w.run(1000);
	}
	for (const auto ints : { 4080, 4085, 4086, 4087, 4088, 4089, 4090, 4096 }) {
		auto w = World({ .name = "exactly-full", .state = 209 });
		w.ready();
		w.request(2, 1, Body(1, ints), { .wait = -1 });
		w.request(2, 2, Body(2), { .wait = -1 });
		w.anything(2, 0);
		w.run(100);
	}
	{
		auto w = World({ .name = "bind-in-a-container", .state = 210, .bind = false });
		w.start(2);
		w.run(300);
		w.request(2, 1, Body(1));
		for (auto i = 0; i != 4; ++i) {
			w.run(3000);
			w.say(Body(5)); // Something to acknowledge.
		}
		w.run(9000);
		w.o.bind = true;
		w.run(3000);
	}
	{
		auto w = World({ .name = "bad-ping", .state = 211 });
		w.ready();
		w.o.pong = false;
		w.ping(2);
		w.run(100);
		w.say(World::Bad(w.take(mtpc_ping_delay_disconnect).id, 16));
		w.o.pong = true;
		w.ping(2);
		w.run(1000);
	}
	{
		auto w = World({ .name = "idle-check", .state = 212 });
		w.ready();
		w.o.pong = false;
		w.ping(2);
		w.run(10);
		w.calm();
		w.check();
		w.run(100);
		w.request(2, 1, Body(1));
		w.check();
		w.run(2000);
		w.check();
		w.run(40'000);
		w.calm();
		w.check();
		w.run(10'000);
	}
	{
		auto w = World({ .name = "idle-file-session", .state = 213 });
		const auto id = ShiftDcId(2, kBaseDownloadDcShift);
		w.ready(id);
		w.request(id, 1, Body(1));
		w.run(100);
		w.say(World::Result(w.takeBody(Body(1)).id, True()));
		w.run(200'000);
		w.request(id, 2, Body(2, 14'000));
		w.run(200);
		w.calm();
		w.request(id, 3, Body(3, 14'000));
		w.run(1000);
	}
	{
		auto w = World({ .name = "hint-of-another", .state = 214, .connect = false });
		w.address(4, 0, "10.0.0.4", 443);
		w.start(2);
		w.run(900);
		w.connected(int(Links.size()) - 1);
		w.start(4);
		w.run(300);
		w.connected(int(Links.size()) - 1);
		w.restart(2);
		w.run(100);
		w.connected(int(Links.size()) - 1);
		w.restart(2);
		w.restart(4);
		w.run(100);
	}
	{
		auto w = World({ .name = "never-tied", .state = 215 });
		w.ready();
		w.request(2, 1, Body(1));
		w.run(100);
		w.o.bind = false;
		w.error(w.last.link, -404);
		for (auto i = 0; i != 12; ++i) {
			w.run(2000);
			w.calm();
		}
		w.o.bind = true;
		w.run(3000);
	}
	{
		auto w = World({ .name = "bind-alone", .state = 216, .bind = false });
		w.start(2);
		w.run(1000);
		w.calm();
		for (auto i = 0; i != 5; ++i) {
			w.run(3000);
			w.calm();
		}
		const auto id = w.take(mtpc_auth_bindTempAuthKey).id;
		w.say(World::Bad(id, 16));
		w.run(1000);
		w.o.bind = true;
		w.run(20'000);
	}
	// Random steps found the next ones.
	{
		auto w = World({ .name = "room-for-nothing", .state = 217 });
		w.ready();
		w.request(2, 1, World::Acks({}), { .wait = -1 });
		w.request(2, 2, Body(2), { .wait = -1 });
		w.anything(2, 0);
		w.run(100);
	}
	{
		auto w = World({ .name = "packet-before-its-time", .state = 218, .connect = false });
		w.start(2);
		w.connected(2);
		w.receive(2, Some(88, 5));
		w.run(5000);
	}
	{
		auto w = World({ .name = "packet-before-its-time", .state = 220 });
		w.ready();
		w.o.connect = false;
		const auto id = ShiftDcId(2, kBaseDownloadDcShift);
		w.start(id);
		const auto slow = int(Links.size());
		w.connected(slow);
		w.receive(slow, Some(88, 5));
		w.run(1900);
		w.ping(id);
		w.run(3000);
	}
	for (const auto first : { Flag(0), Flag(Flag::f_cdn) }) {
		auto w = World({ .name = "cdn-by-its-first-address", .state = 219 });
		w.address(203, uint32(first), "10.0.0.9", 443);
		w.address(203, uint32(first) ^ uint32(Flag::f_cdn), "10.0.0.10", 443);
		w.address(203, uint32(Flag::f_cdn), "10.0.0.9", 443); // There already.
		w.cdnKeys(203);
		w.start(203);
		w.run(1000);
	}
}

// Draws steps from all that the cases above do.
class Chance {
public:
	explicit Chance(uint32 seed) : _generator(seed) {}
	uint32 any() { return uint32(_generator()); }
	int below(int count) { return int(any() % uint32(count)); }
	bool once(int in) { return !below(in); }
	template <typename Type>
	Type of(const std::vector<Type> &list) { return list[below(int(list.size()))]; }

private:
	std::mt19937 _generator;

};

class Life {
public:
	Life(Chance &chance, const std::string &name) : c(chance), _name(name), w(options()) {
		const auto addresses = c.below(5);
		for (auto i = 0; i != addresses; ++i) {
			address();
		}
		if (c.once(3)) {
			w.key(2, c.below(100));
		}
		if (w.o.destroyer || c.once(5)) {
			w.key(4, c.below(100));
		}
		start();
		if (!c.once(3)) {
			w.run(1000);
		}
	}
	~Life() {
		if (_paused) {
			w.pause(false); // All sessions share it.
		}
	}

	void step() {
		if (w.p().sessions.empty()) {
			start();
			return;
		}
		const auto kind = c.below(100);
		if (kind < 26) {
			w.run(wait());
		} else if (kind < 44) {
			request();
		} else if (kind < 70) {
			say();
		} else if (kind < 76) {
			network();
		} else if (kind < 84) {
			change();
		} else if (kind < 87) {
			start();
		} else if (kind < 88) {
			if (w.p().sessions.size() > 1) {
				w.kill(session());
			}
		} else if (kind < 90) {
			const auto dc = session();
			w.cancel(dc, someRequest());
		} else if (kind < 91) {
			w.restart(session());
		} else if (kind < 92) {
			const auto dc = session();
			w.initAgain(dc, c.once(2));
		} else if (kind < 94) {
			w.ping(session());
		} else if (kind < 95) {
			const auto dc = session();
			w.stop(dc, !c.once(3));
		} else if (kind < 97) {
			const auto dc = session();
			w.anything(dc, c.of<crl::time>({ 0, 0, 0, 10, 300, 5000 }));
		} else if (kind < 98) {
			w.check();
		} else {
			const auto dc = session();
			w.ask(dc, someRequest());
		}
		while (w.got.size() > 60) {
			w.got.pop_front();
		}
	}

private:
	Options options() {
		struct Zone { const char *name; int seconds; };
		const auto zone = c.of<Zone>({ { "UTC", 0 }, { "XXX-5:45", 20700 }, { "XXX9:20", -33600 }, { "XXX-14", 50400 } });
		auto result = Options{ .name = _name.c_str() };
		result.state = c.any();
		result.test = c.once(2);
		result.destroyer = c.once(12);
		result.ipv6 = !c.once(4);
		result.preferIPv6 = c.once(4);
		result.zone = zone.name;
		result.zoneSeconds = zone.seconds;
		result.proxy = proxy();
		result.onlyHttp = c.once(8);
		result.serverShift = c.of<int>({ 0, 0, 0, 0, 7, -61, 299, -1000, 5000 });
		result.unknownFirst = c.once(8);
		result.unknownCount = c.once(12) ? 1 : 0;
		result.retries = c.once(8) ? c.below(3) : 0;
		return result;
	}
	ProxyData proxy() {
		if (!c.once(6)) {
			return {};
		}
		auto result = Proxy(c.of<ProxyData::Type>({ ProxyData::Type::Socks5, ProxyData::Type::Http, ProxyData::Type::Mtproto, ProxyData::Type::Web }));
		result.port += c.below(2);
		return result;
	}
	void address() {
		const auto dc = c.of<int>({ 2, 2, 2, 4, 4, 203 });
		auto flags = uint32(0);
		const auto six = c.once(3);
		if (six) flags |= uint32(Flag::f_ipv6);
		if (dc != 203 && c.once(4)) flags |= uint32(Flag::f_media_only);
		if (c.once(4)) flags |= uint32(Flag::f_static);
		if (dc == 203) flags |= uint32(Flag::f_cdn);
		auto secret = QByteArray();
		if (c.once(4)) {
			flags |= uint32(Flag::f_tcpo_only);
			if (c.once(2)) {
				secret = Some(c.of<int>({ 16, 17, 21, 30 }), c.any());
				secret[0] = char(c.of<int>({ 0xdd, 0xee, 0x11 }));
				flags |= uint32(Flag::f_secret);
			}
		}
		const auto last = c.below(4) + 2;
		const auto ip = (six ? "::" : "10.0.1.") + std::to_string(last);
		w.address(dc, flags, ip.c_str(), c.of<int>({ 443, 443, 80, 5222 }), secret);
	}
	void start() {
		const auto cdn = !w.o.destroyer && c.once(10);
		if (cdn && !c.once(4)) {
			w.address(203, uint32(Flag::f_cdn), "10.0.0.9", 443);
		}
		const auto id = cdn
			? 203
			: w.o.destroyer
			? ShiftDcId(c.of<int>({ 2, 4 }), kDestroyKeyStartDcShift + c.below(3))
			: c.of<ShiftedDcId>({ 2, 2, 2, 4, getTemporaryIdFromRealDcId(2), ShiftDcId(2, kBaseDownloadDcShift), ShiftDcId(2, kBaseDownloadDcShift + 1),
				ShiftDcId(2, kBaseUploadDcShift), ShiftDcId(4, kBaseDownloadDcShift), ShiftDcId(2, kConfigDcShift), ShiftDcId(2, kGroupCallStreamDcShift) });
		if (!w.p().find(id)) {
			w.start(id);
		}
	}
	ShiftedDcId session() { return w.p().sessions[c.below(int(w.p().sessions.size()))]->getDcWithShift(); }
	int someRequest() { return _requests ? std::max(1, _requests - c.below(8)) : 0; }

	crl::time wait() {
		switch (c.below(12)) {
		case 0: return 0;
		case 1: return 1;
		case 2: case 3: return c.below(20);
		case 4: case 5: case 6: return c.below(600);
		case 7: case 8: return c.below(3000);
		case 9: return c.below(15'000);
		case 10: return c.below(70'000);
		}
		return c.once(4) ? c.below(700'000) : c.below(200);
	}
	void request() {
		const auto dc = session();
		const auto count = c.once(4) ? c.below(6) + 2 : 1;
		for (auto i = 0; i != count; ++i) {
			auto ask = Ask();
			ask.wait = c.of<crl::time>({ 0, 0, 0, -1, -1, 10, 50, 500, 1000 });
			ask.after = (_requests && c.once(6)) ? someRequest() : 0;
			ask.layer = !c.once(4);
			ask.callback = !c.once(6);
			const auto id = ++_requests;
			if (c.once(20)) {
				w.request(dc, id, World::Acks({}), ask);
			} else if (w.o.destroyer && c.once(2)) {
				w.request(dc, id, Raw(uint32(mtpc_destroy_auth_key)), ask);
			} else {
				const auto size = c.below(20);
				w.request(dc, id, Body(id, !size ? 4080 + c.below(20) : (size == 1) ? 9000 : (size < 6) ? 3 + c.below(300) : 3), ask);
			}
		}
	}

	// Connections that can still say something.
	int link(bool connected) {
		auto list = std::vector<int>();
		for (auto i = 0; i != int(Links.size()); ++i) {
			if (Links[i].opened && !Links[i].closed && Links[i].connected == connected) {
				list.push_back(i + 1);
			}
		}
		return list.empty() ? 0 : c.of(list);
	}
	void network() {
		if (const auto fresh = link(false); fresh && c.once(2)) {
			if (c.once(4)) {
				w.error(fresh, c.of<int>({ -404, -429, -444, -499, -499 }));
			} else if (c.once(6)) {
				w.lost(fresh);
			} else {
				w.connected(fresh, c.of<int64>({ 0, 30, 50, 900, 3000 }));
			}
			return;
		}
		const auto used = link(true);
		if (!used) {
			return;
		}
		switch (c.below(8)) {
		case 0: w.lost(used); break;
		case 1: w.error(used, c.of<int>({ -404, -429, -444, -499 })); break;
		case 2: w.flood(used); break;
		case 3: {
			auto junk = Some(8 + 4 * c.below(20), c.any());
			if (c.once(2)) {
				junk.replace(0, 8, QByteArray(8, char(0))); // As if there was no key.
			}
			w.receive(used, junk);
		} break;
		case 4: case 5: if (Links[used - 1].http) { w.http(used, c.once(2)); } break;
		default: w.some(used); break;
		}
	}
	// The surroundings.
	void change() {
		switch (c.below(18)) {
		case 0: case 1: w.o.connect = !w.o.connect; break;
		case 2: w.o.keys = !w.o.keys; break;
		case 3: case 4: w.o.bind = !w.o.bind; break;
		case 5: case 6: w.o.pong = !w.o.pong; break;
		case 7: w.o.delay = c.of<int>({ 1, 20, 20, 300, 2000 }); break;
		case 8: w.o.serverShift += c.of<int>({ -400, -5, 3, 5, 70, 1000 }); break;
		case 9: w.o.fail = !w.o.fail; break;
		case 10: w.jump(c.of<int>({ -9000, -40, -2, 1, 40, 5000 })); break;
		case 11: {
			const auto seconds = c.of<int>({ 2, 45, 400, 90'000 });
			Clock::Ticks += uint64(seconds) * 24'000'000; // Asleep.
			w.jump(seconds);
		} break;
		case 12: w.setProxy(proxy()); break;
		case 13: address(); break;
		case 14: w.optionsChanged(c.of<int>({ 2, 2, 4, 203 })); break;
		case 15: w.cdnKeys(203); break;
		case 16: case 17: w.pause(_paused = !_paused); break;
		}
		if (c.once(3)) { // Do not stay deaf for the rest of the life.
			w.o.connect = w.o.keys = w.o.bind = w.o.pong = true;
			w.o.fail = false;
		}
	}

	uint64 messageId() {
		const auto kind = c.below(12);
		if (!kind || w.got.empty()) {
			return c.once(2) ? 1 : (uint64(Clock::Unixtime) << 32) + 4 * c.below(1000);
		} else if (kind < 3) {
			return w.lastPacket;
		} else if (kind < 5) {
			return c.of(std::vector<Message>(w.got.begin(), w.got.end())).id;
		}
		const auto back = c.below(std::min(int(w.got.size()), 6));
		return w.got[w.got.size() - 1 - back].id;
	}
	std::vector<uint64> messageIds() {
		auto result = std::vector<uint64>();
		for (auto count = c.below(5); count; --count) {
			result.push_back(messageId());
		}
		return result;
	}
	uint64 told() { return _told.empty() ? w.nextId() : c.of(_told); }
	QByteArray states(int size) {
		auto result = QByteArray();
		for (auto i = 0; i != size; ++i) {
			result += char(c.of<int>({ 1, 2, 3, 4, 4, 4, 0x0c, 0x24, 0x84, 0 }));
		}
		return result;
	}
	QByteArray result() {
		switch (c.below(10)) {
		case 0: return World::Error(400, "WHAT");
		case 1: return World::Error(500, c.once(2) ? "MSG_WAIT_FAILED" : "INTERNAL");
		case 2: return c.once(3) ? World::Error(401, "AUTH_KEY_PERM_EMPTY") : World::Error(401, "SESSION_REVOKED");
		case 3: return World::Packed(True());
		case 4: return World::Packed(Body(c.below(1000), 3 + c.below(900)));
		case 5: return Raw(uint32(mtpc_boolFalse));
		case 6: return c.once(3) ? World::Error(400, "ENCRYPTED_MESSAGE_INVALID") : True();
		}
		return Body(c.below(1000), 1 + c.below(12));
	}
	QByteArray answer(int depth = 0) {
		switch (c.below(24)) {
		case 0: case 1: case 2: case 3: case 4: case 5: {
			const auto id = messageId();
			return World::Result(id, result());
		}
		case 6: case 7: case 8: return World::Acks(messageIds());
		case 9: {
			const auto id = messageId();
			const auto code = c.of<int>({ 16, 17, 18, 19, 20, 32, 33, 34, 35, 48, 64, 99 });
			return World::Bad(id, code, c.below(5));
		}
		case 10: {
			const auto id = messageId();
			return World::BadSalt(id, c.any());
		}
		case 11: {
			const auto first = messageId();
			return c.once(3) ? Boxed(MTP_new_session_created(MTP_long(first), MTP_long(c.below(4)), MTP_long(99))) : World::Acks({ first });
		}
		case 12: {
			const auto id = messageId();
			const auto answer = told();
			return Boxed(MTP_msg_detailed_info(MTP_long(id), MTP_long(answer), MTP_int(100), MTP_int(0)));
		}
		case 13: return Boxed(MTP_msg_new_detailed_info(MTP_long(told()), MTP_int(100), MTP_int(0)));
		case 14: case 15: {
			auto id = messageId();
			for (const auto &message : w.got) {
				if (message.type() == mtpc_msgs_state_req || message.type() == mtpc_msg_resend_req) {
					id = message.id;
				}
			}
			return Boxed(MTP_msgs_state_info(MTP_long(id), MTP_bytes(states(c.below(5)))));
		}
		case 16: {
			const auto ids = messageIds();
			const auto size = c.once(5) ? c.below(5) : int(ids.size());
			return Boxed(MTP_msgs_all_info(MTP_vector<MTPlong>(Longs(ids)), MTP_bytes(states(size))));
		}
		case 17: {
			const auto id = messageId();
			return Boxed(MTP_pong(MTP_long(id), MTP_long(c.below(3))));
		}
		case 18: case 19: {
			auto parts = std::vector<QByteArray>();
			for (auto count = (depth < 3) ? c.below(5) : 0; count; --count) {
				parts.push_back(answer(depth + 1));
			}
			return w.container(parts, !c.once(3));
		}
		case 20: return (depth < 3) ? World::Packed(answer(depth + 1)) : True();
		case 21: {
			if (!c.once(4)) {
				break;
			}
			const auto type = c.of<uint32>({ mtpc_msgs_ack, mtpc_bad_msg_notification, mtpc_bad_server_salt, mtpc_msgs_state_info, mtpc_msgs_all_info,
				mtpc_msg_detailed_info, mtpc_rpc_result, mtpc_new_session_created, mtpc_pong, mtpc_gzip_packed, mtpc_msg_container });
			return Raw(type) + Raw(c.any());
		}
		case 22: {
			if (!w.o.destroyer && !c.once(4)) {
				break;
			}
			return Raw(c.of<uint32>({ mtpc_destroy_auth_key_ok, mtpc_destroy_auth_key_none, mtpc_destroy_auth_key_fail }));
		}
		}
		return Body(c.below(1000), 1 + c.below(12));
	}
	void say() {
		auto alive = std::vector<Message>();
		for (const auto &message : w.got) {
			if (!World::gone(message.link)) {
				alive.push_back(message);
			}
		}
		if (alive.empty()) {
			w.run(100);
			return;
		}
		const auto to = c.once(6) ? c.of(alive) : alive.back();
		auto how = Say();
		how.ack = !c.once(3);
		if (c.once(4)) {
			switch (c.below(16)) {
			case 0: case 1: how.salt = 1 + c.below(5); break;
			case 2: how.session = 5; break;
			case 3: case 4: case 5: how.late = c.of<int>({ -1000, -61, -20, 20, 200, 301, 1000 }); break;
			case 6: case 7: case 8: how.id = told(); break;
			case 9: how.id = (uint64(Clock::Unixtime + w.o.serverShift) << 32) + c.below(4); break;
			case 10: how.padding = c.of<int>({ 4, 1012, 1044 }); break;
			case 11: {
				const auto size = c.of<uint32>({ 0, 3, 4, 16, 0x7ffffffc, 0xfffffffc });
				how.change = [=](QByteArray &plain) { memcpy(plain.data() + 28, &size, 4); };
			} break;
			case 12: {
				const auto at = c.below(60);
				how.changePacket = [=](QByteArray &packet) { packet[at] = char(packet[at] ^ 1); };
			} break;
			case 13: {
				const auto size = 4 * (2 + c.below(20));
				how.changePacket = [=](QByteArray &packet) { packet = packet.mid(0, size); };
			} break;
			}
		}
		const auto body = answer();
		_told.push_back(w.sayTo(to, body, how));
		if (_told.size() > 20) {
			_told.erase(_told.begin());
		}
	}

	Chance &c;
	const std::string _name;
	World w;
	int _requests = 0;
	bool _paused = false;
	std::vector<uint64> _told;

};

void Chaos(uint32 seed, int steps) {
	auto chance = Chance(seed);
	for (auto done = 0; done < steps;) {
		auto life = Life(chance, "seed-" + std::to_string(seed));
		for (auto left = std::min(steps - done, 20 + chance.below(180)); left; --left, ++done) {
			life.step();
		}
	}
}

} // namespace

int main(int argc, char *argv[]) {
	auto application = Application(argc, argv);
	ScriptRandom();
	ServerTells = false;
	auto next = 1;
	if (next < argc && !strcmp(argv[next], "full")) {
		Full = true;
		++next;
	}
	setvbuf(stdout, nullptr, _IOLBF, 1 << 16);
	if (next < argc && !strcmp(argv[next], "random")) {
		for (++next; next + 1 < argc; next += 2) {
			Chaos(uint32(atoll(argv[next])), atoi(argv[next + 1]));
		}
		return 0;
	}
	Connecting();
	Keys();
	Messages();
	Times();
	Lives();
	Edges();
}
