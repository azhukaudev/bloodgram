// Gives the original's `Instance::Private` made-up answers, errors and time, and writes down what it sends and whom it tells.
// `desk_tests.blood` plays the same stories. The file here is `1 3`:
// tools/original core/core_settings_proxy.cpp,td_scheme,td_mtproto app/net/fixtures/desk.cpp SEED STORIES > app/net/fixtures/desk.txt
#include <QtCore/QtCore>
#include <map>
#include <set>
#include <mutex>
#include <thread>
#include <atomic>
#include <future>
#include <deque>
#include <zlib.h>
#define private public
#define protected public
#include "mtproto/mtp_instance.h"
#include "mtproto/details/mtproto_dcenter.h"
#include "mtproto/special_config_request.h"
#include "mtproto/session.h"
#include "mtproto/mtproto_config.h"
#include "mtproto/mtproto_dc_options.h"
#include "mtproto/config_loader.h"
#include "mtproto/sender.h"
#include "storage/localstorage.h"
#include "main/main_account.h"
#include "core/application.h"
#include "core/core_settings.h"
#include "lang/lang_instance.h"
#include "lang/lang_cloud_manager.h"
#include "base/unixtime.h"
#include "base/call_delayed.h"
#include "base/timer.h"
#include "base/network_reachability.h"
#include "test/test_rpc_retry.h"

namespace { crl::time Clock = 1000000; }
namespace crl { inline time FakeNow() { return Clock; } }
namespace base::unixtime { inline TimeId FakeNow() { return 0; } }
namespace base {
struct FakeTimer {
	void setCallback(Fn<void()> f) { callback = std::move(f); }
	void callOnce(crl::time ms) { due = Clock + ms; }
	void cancel() { due = 0; }
	Fn<void()> callback;
	crl::time due = 0;
};
} // namespace base
namespace Core {
struct FakeSettings {
	SettingsProxy proxies;
	SettingsProxy &proxy() { return proxies; }
	QString customDeviceModel() { return QString(); }
	rpl::producer<QString> customDeviceModelChanges() { return rpl::never<QString>(); }
};
struct FakeApp {
	FakeSettings all;
	FakeSettings &settings() { return all; }
	rpl::producer<Application::ProxyChange> proxyChanges() { return rpl::never<Application::ProxyChange>(); }
	void refreshGlobalProxy() {}
	void badMtprotoConfigurationError(const MTP::ProxyData&) {}
};
FakeApp &TheApp() { static auto result = FakeApp(); return result; }
} // namespace Core

#define now FakeNow
#define Timer FakeTimer
#define App TheApp
#include "mtproto/mtp_instance.cpp"
#undef now
#undef Timer
#undef App
#undef private
#undef protected

namespace {

struct Known { int id = 0; mtpRequestId real = 0; int dc = 0; uint32 type = 0; };
std::vector<Known> All;
// What the server could answer now.
std::set<int> Flying;

int NumberOf(mtpRequestId real) {
	for (const auto &x : All) if (x.real == real) return x.id;
	All.push_back({ int(All.size()) + 1, real });
	return All.back().id;
}
void Gone(int dc) {
	for (auto &x : All) if (x.dc == dc) Flying.erase(x.id);
}

} // namespace

namespace MTP::details {
Session::Session(not_null<Instance*> instance, not_null<QThread*> thread, ShiftedDcId dc, not_null<Dcenter*> center)
: _instance(instance), _shiftedDcId(dc), _dc(center), _thread(thread) {}
Session::~Session() = default;
ShiftedDcId Session::getDcWithShift() const { return _shiftedDcId; }
void Session::sendPrepared(const SerializedRequest &request, crl::time) {
	const auto from = request->constData() + SerializedRequest::kMessageBodyPosition;
	const auto size = (request->size() - SerializedRequest::kMessageBodyPosition) * 4;
	const auto id = NumberOf(request->requestId);
	All[id - 1].dc = _shiftedDcId;
	All[id - 1].type = uint32(from[0]);
	Flying.insert(id);
	printf(" s%d,%d,%d,%u", id, _shiftedDcId, request->after ? NumberOf(request->after->requestId) : 0, uint32(crc32(0, (const Bytef*)from, size)));
}
void Session::cancel(mtpRequestId requestId) {
	if (Flying.erase(NumberOf(requestId))) printf(" c%d,%d", NumberOf(requestId), _shiftedDcId);
}
void Session::kill() { Gone(_shiftedDcId); }
void Session::setConnectionNotInited() { printf(" i%d", _shiftedDcId); }
void Session::prepareReInitConnection() {}
void Session::unpaused() {}
void Session::restart() {}
void Session::refreshOptions() {}
void Session::stop() {}
void Session::ping() {}
void Session::sendAnything(crl::time) {}
int Session::requestState(mtpRequestId) const { return 0; }
int Session::getState() const { return 0; }
QString Session::transport() const { return QString(); }
ConfigLoader::ConfigLoader(not_null<Instance*> instance, const QString&, Fn<void(const MTPConfig&)>, FailHandler, bool)
: _instance(instance) {}
ConfigLoader::~ConfigLoader() = default;
void ConfigLoader::load() {}
void ConfigLoader::setPhone(const QString&) {}
void ConfigLoader::setProxyEnabled(bool) {}
} // namespace MTP::details
void Test::RecordRpcRetry(int, const QString&, uint32) {}
rpl::producer<> MTP::details::unpaused() { return rpl::never<>(); }
// What Qt's `moc` writes.
const QMetaObject *MTP::Instance::metaObject() const { return &QObject::staticMetaObject; }
void *MTP::Instance::qt_metacast(const char*) { return nullptr; }
int MTP::Instance::qt_metacall(QMetaObject::Call, int, void**) { return -1; }
// The story never gets here.
void Lang::CloudManager::resetToDefault() { std::abort(); }
void Lang::CloudManager::setCurrentVersions(int, int) { std::abort(); }
void Lang::CloudManager::setSuggestedLanguage(const QString&) { std::abort(); }
Lang::CloudManager &Lang::CurrentCloudManager() { std::abort(); }
void Local::writeAutoupdatePrefix(const QString&) { std::abort(); }

int main(int argc, char **argv) {
	setvbuf(stdout, nullptr, _IOLBF, 0);
	auto application = QCoreApplication(argc, argv);
	auto state = uint64(argc > 1 ? atoll(argv[1]) : 1) * 7919 + 1;
	const auto below = [&](uint64 n) {
		state = state * 6364136223846793005ULL + 1442695040888963407ULL;
		return int((state >> 33) % n);
	};
	for (auto story = 0; story != (argc > 2 ? atoi(argv[2]) : 12); ++story) {
		Clock = 1000000;
		All.clear();
		Flying.clear();
		auto fields = MTP::Instance::Fields();
		fields.config = std::make_unique<MTP::Config>(MTP::Environment::Production);
		fields.mainDcId = 2;
		auto instance = MTP::Instance(MTP::Instance::Mode::Normal, std::move(fields));
		const auto p = instance._private.get();
		p->setGlobalFailHandler([](const MTP::Error&, const MTP::Response&) { printf(" o"); });
		auto lifetime = rpl::lifetime();
		p->floodDelayedRequests() | rpl::on_next([](mtpRequestId id) { printf(" d%d", NumberOf(id)); }, lifetime);
		p->writeKeysRequests() | rpl::on_next([&] { printf(" h%d", p->mainDcId()); }, lifetime);
		// Not those of the real network of this machine.
		const auto settle = [&] { QCoreApplication::sendPostedEvents(&instance); printf("\n"); };
		// The original loses what is on its way to either of these when the main data centre changes. We do not.
		const auto quiet = [&](int to, mtpRequestId but) {
			for (const auto &[id, dc] : p->_requestsByDc) if (id != but && (std::abs(dc) == p->mainDcId() || std::abs(dc) == to)) return false;
			return true;
		};
		printf("N\n");
		const auto dcs = std::array{ 0, 0, 0, 0, 1, 4, 10002, 160004, 170004, 160001, 170001, 320000, 330001 };
		for (auto step = 0; step != 400; ++step) {
			const auto what = below(100);
			if (what < 30 || All.empty()) {
				const auto n = int(All.size()) + 1;
				const auto dc = dcs[below(dcs.size())];
				auto after = 0;
				if (!below(3) && !All.empty()) after = std::max(1, n - 1 - below(4));
				const auto floods = !below(4);
				printf("A %d %d %d %d", n, dc, after, floods ? 1 : 0);
				const auto real = MTP::details::GetNextRequestId();
				NumberOf(real);
				instance.send(MTPPing(MTP_long(n)), MTP::ResponseHandler{ [=](const MTP::Response&) {
					printf(" a%d", n);
					return true;
				}, [=](const MTP::Error &error, const MTP::Response&) {
					if (MTP::IsDefaultHandledError(error) && !(floods && MTP::IsFloodError(error))) return false;
					printf(" e%d,%d,%s", n, error.code(), error.type().toUtf8().constData());
					return true;
				} }, dc, 0, after ? All[after - 1].real : 0, real);
				settle();
			} else if (what < 83 && !Flying.empty()) {
				auto i = Flying.begin();
				std::advance(i, below(Flying.size()));
				const auto x = All[*i - 1];
				const auto isExport = x.type == mtpc_auth_exportAuthorization;
				const auto isImport = x.type == mtpc_auth_importAuthorization;
				auto response = MTP::Response{ .requestId = x.real };
				if (below(100) < 45) {
					if (isExport) {
						MTP_auth_exportedAuthorization(MTP_long(x.id * 11), MTP_bytes("bytes" + QByteArray::number(x.id))).write(response.reply);
						response.reply.insert(response.reply.begin(), mtpc_auth_exportedAuthorization);
					} else if (isImport) {
						const auto user = MTP_userEmpty(MTP_long(5));
						response.reply.push_back(mtpc_auth_authorization);
						response.reply.push_back(0);
						response.reply.push_back(mtpc_userEmpty);
						response.reply.push_back(5);
						response.reply.push_back(0);
					} else {
						response.reply.push_back(mtpc_boolTrue);
					}
					Flying.erase(x.id);
					printf("D %d", x.id);
					p->processCallback(response);
					settle();
					continue;
				}
				struct Kind { int code; const char *type; };
				const auto kinds = std::array<Kind, 25>{ {
					{ 303, "FILE_MIGRATE_1" }, { 303, "FILE_MIGRATE_4" }, { 303, "USER_MIGRATE_4" }, { 303, "PHONE_MIGRATE_1" }, { 303, "NETWORK_MIGRATE_2" },
					{ 303, "FILE_MIGRATE_0" }, { 303, "STATS_MIGRATE_4" }, { 400, "MSG_WAIT_FAILED" }, { 400, "MSG_WAIT_TIMEOUT" }, { 500, "INTERNAL" }, { -503, "Timeout" }, { 500, "INTERNAL" },
					{ 420, "FLOOD_WAIT_3" }, { 420, "FLOOD_WAIT_20" }, { 420, "FLOOD_PREMIUM_WAIT_2" }, { 420, "SLOWMODE_WAIT_2" }, { 420, "SLOWMODE_WAIT_3" },
					{ 401, "AUTH_KEY_UNREGISTERED" }, { 401, "AUTH_KEY_UNREGISTERED" }, { 401, "SESSION_REVOKED" }, { 401, "AUTH_KEY_PERM_EMPTY" },
					{ 400, "FILE_ID_INVALID" }, { 400, "CONNECTION_NOT_INITED" }, { 400, "CONNECTION_LAYER_INVALID" }, { 400, "PEER_ID_INVALID" },
				} };
				const auto e = kinds[below(kinds.size())];
				const auto type = QByteArray(e.type);
				if (type.contains("_MIGRATE_")) {
					if (isExport || isImport) continue;
					const auto registered = p->queryRequestByDc(x.real);
					if (registered && *registered < 0 && !quiet(type.mid(type.lastIndexOf('_') + 1).toInt(), x.real)) continue;
				}
				// An import that waits for itself: ours fails.
				if (isImport && (e.code == 401 || type == "FILE_ID_INVALID")) continue;
				Flying.erase(x.id);
				printf("E %d %d %s", x.id, e.code, e.type);
				MTP_rpc_error(MTP_int(e.code), MTP_string(e.type)).write(response.reply);
				response.reply.insert(response.reply.begin(), mtpc_rpc_error);
				p->processCallback(response);
				settle();
			} else if (what < 91) {
				const auto ms = 100 + below(3) * 1700 + below(3) * 9000;
				Clock += ms;
				printf("T %d", ms);
				auto &timer = p->_checkDelayedTimer;
				if (timer.due && timer.due <= Clock) { timer.due = 0; timer.callback(); }
				settle();
			} else if (what < 95) {
				const auto id = 1 + below(All.size());
				if (All[id - 1].type == mtpc_auth_exportAuthorization || All[id - 1].type == mtpc_auth_importAuthorization) continue;
				printf("C %d", id);
				p->cancel(All[id - 1].real);
				settle();
			} else if (what < 99) {
				const auto dc = dcs[4 + below(dcs.size() - 4)];
				if (dc == p->mainDcId()) continue;
				printf("K %d", dc);
				if (!p->killSessionIfIdle(dc)) printf(" busy");
				settle();
			} else {
				const auto dc = std::array{ 1, 2, 4 }[below(3)];
				if (!quiet(dc, 0)) continue;
				printf("H %d", dc);
				p->setMainDcId(dc);
				settle();
			}
		}
	}
	return 0;
}
