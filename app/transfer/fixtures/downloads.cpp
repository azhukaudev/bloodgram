// Drives the original's `DownloadManagerMtproto` with made-up files, answers, errors and time, and writes down every
// request that it sends. `transfer_tests.blood` plays the same stories. The file here is `1 2`:
// tools/original media/streaming/media_streaming_loader.cpp,ui/image/image_location.cpp,data/data_types.cpp,data/data_file_origin.cpp,td_scheme,td_mtproto app/transfer/fixtures/downloads.cpp SEED STORIES > app/transfer/fixtures/downloads.txt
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
#include "apiwrap.h"
#include "base/openssl_help.h"
#include "base/timer.h"
#include "data/data_document.h"
#include "data/data_session.h"
#include "main/main_session.h"
#include "mtproto/facade.h"
#include "mtproto/mtproto_auth_key.h"
#include "mtproto/mtproto_response.h"
#include "mtproto/sender.h"
#include "media/streaming/media_streaming_loader.h"
#include "storage/streamed_file_downloader.h"
#include "storage/cache/storage_cache_types.h"

namespace {

crl::time Clock = 1000000;
std::deque<std::function<void()>> Later;

} // namespace

namespace crl {
inline time FakeNow() { return Clock; }
template <typename Guard, typename Method>
void FakeOnMain(Guard *guard, Method method) {
	Later.push_back([weak = base::make_weak(guard), method = std::move(method)]() mutable { if (weak) method(); });
}
} // namespace crl

namespace base {
// Fires when the story lets time pass.
struct FakeTimer {
	explicit FakeTimer(Fn<void()> callback) : callback(std::move(callback)) { All.insert(this); }
	~FakeTimer() { All.erase(this); }
	void callOnce(crl::time ms) { due = Clock + ms; order = ++Last; }
	void cancel() { due = 0; }
	bool isActive() const { return due != 0; }
	static FakeTimer *Next(crl::time till) {
		auto result = (FakeTimer*)nullptr;
		for (const auto timer : All) {
			if (timer->due && timer->due <= till && (!result || std::tie(timer->due, timer->order) < std::tie(result->due, result->order))) result = timer;
		}
		return result;
	}
	static inline std::set<FakeTimer*> All;
	static inline int Last = 0;
	Fn<void()> callback;
	crl::time due = 0;
	int order = 0;
};
} // namespace base

#define now FakeNow
#define on_main FakeOnMain
#define Timer FakeTimer
#include "storage/download_manager_mtproto.cpp"
#include "media/streaming/media_streaming_loader_mtproto.cpp"
#undef now
#undef on_main
#undef Timer
#undef private
#undef protected

using namespace Media::Streaming;

namespace {

constexpr auto kPart = int64(Storage::kDownloadPartSize);

struct Sent {
	mtpRequestId id = 0;
	int dc = 0;
	uint32 type = 0;
	int64 offset = 0;
	uint64 doc = 0;
	MTP::ResponseHandler callbacks;
};
std::map<int, Sent> Waiting;
std::map<mtpRequestId, int> Numbers;
int LastNumber = 0;
rpl::event_stream<MTP::ShiftedDcId> Restarts;
rpl::event_stream<mtpRequestId> Floods;
struct Reference { base::weak_ptr<Storage::DownloadMtprotoTask> task; mtpRequestId id = 0; QByteArray current; };
std::map<int, Reference> References;

uint32 Crc(const void *data, size_t size) { return crc32(0, reinterpret_cast<const Bytef*>(data), size); }
// The whole content is compared here, so the story needs only its ends.
uint32 Ends(const QByteArray &b) {
	const auto n = std::min(int(b.size()), 64);
	return crc32(Crc(b.constData(), n), reinterpret_cast<const Bytef*>(b.constData() + b.size() - n), n);
}

QByteArray Content(uint64 doc, int64 offset, int64 size) {
	auto result = QByteArray(int((size + 7) / 8 * 8), Qt::Uninitialized);
	for (auto i = int64(0); i * 8 < size; ++i) {
		const auto x = (doc * 1000003 + uint64(offset / 8 + i)) * 11400714819323198485ULL;
		memcpy(result.data() + i * 8, &x, 8);
	}
	result.resize(int(size));
	return result;
}
QByteArray CdnToken(uint64 doc, int n) { return "token" + QByteArray::number(qulonglong(doc)) + "-" + QByteArray::number(n); }
QByteArray CdnKey(uint64 doc) { return Content(doc + 5000, 0, 32); }
QByteArray CdnIv(uint64 doc) { return Content(doc + 6000, 0, 16); }

} // namespace

// What the manager calls of the rest of the program.
namespace MTP {
void Instance::sendRequest(mtpRequestId id, details::SerializedRequest &&request, ResponseHandler &&callbacks, ShiftedDcId dc, crl::time, bool, mtpRequestId) {
	const auto ints = request->constData() + details::SerializedRequest::kMessageBodyPosition;
	const auto count = request->size() - details::SerializedRequest::kMessageBodyPosition;
	const auto number = ++LastNumber;
	Numbers[id] = number;
	Waiting[number] = Sent{ id, dc, uint32(ints[0]), 0, 0, std::move(callbacks) };
	printf(" q%d,%d,%u", number, dc, Crc(ints, count * 4));
}
void Instance::cancel(mtpRequestId id) {
	if (!Numbers.contains(id) || !Waiting.contains(Numbers[id])) return;
	printf(" c%d", Numbers[id]);
	Waiting.erase(Numbers[id]);
}
bool Instance::killSessionIfIdle(ShiftedDcId dc) { printf(" k%d", dc); return true; }
rpl::producer<ShiftedDcId> Instance::restartsByTimeout() const { return Restarts.events(); }
rpl::producer<mtpRequestId> Instance::nonPremiumDelayedRequests() const { return rpl::never<mtpRequestId>(); }
rpl::producer<mtpRequestId> Instance::floodDelayedRequests() const { return Floods.events(); }
} // namespace MTP

namespace { Storage::DownloadManagerMtproto *Manager = nullptr; }
Main::Session &ApiWrap::session() const { static char place[65536]; return *reinterpret_cast<Main::Session*>(place); }
void ApiWrap::refreshFileReference(Data::FileOrigin, not_null<Storage::DownloadMtprotoTask*> task, int requestId, const QByteArray &current) {
	References[Numbers[requestId]] = Reference{ base::make_weak(task.get()), requestId, current };
	printf(" w%d", Numbers[requestId]);
}
UserId Main::Session::userId() const { return UserId(1); }
mtpRequestId MTP::details::GetNextRequestId() { static auto last = 0; return ++last; }
// The story never gets here.
not_null<DocumentData*> Data::Session::document(DocumentId) { std::abort(); }
MTPInputDocument DocumentData::mtpInput() const { std::abort(); }
QByteArray Storage::StreamedFileDownloader::readLoadedPart(int64) { std::abort(); }

namespace {

// `mtpFileLoader` with `FileLoader`, without files and without the cache.
struct File final : Storage::DownloadMtprotoTask {
	File(int id, not_null<Storage::DownloadManagerMtproto*> owner, const StorageFileLocation &location, uint64 doc, int64 load, int64 full)
	: DownloadMtprotoTask(owner, location, Data::FileOrigin()), id(id), doc(doc), load(load), full(full) {}
	bool readyToRequest() const override { return !last && (full != 0 || !haveSentRequests()) && (!full || next < load); }
	int64 takeNextRequestOffset() override { const auto result = next; next += kPart; return result; }
	bool feedPart(int64 offset, const QByteArray &bytes) override {
		if (!bytes.isEmpty()) {
			if (offset > data.size()) { skipped += offset - data.size(); data.resize(offset); }
			if (offset == data.size()) data.append(bytes); else {
				skipped -= bytes.size();
				if (offset + bytes.size() > data.size()) data.resize(offset + bytes.size());
				memcpy(data.data() + offset, bytes.constData(), bytes.size());
			}
		}
		if (bytes.isEmpty() || (bytes.size() % 1024)) last = true;
		if (haveSentRequests() || (!last && (!full || next < load))) return true;
		removeFromQueue();
		if (skipped) { cancelOnFail(); return false; }
		if (data != Content(doc, 0, data.size())) printf(" WRONG");
		printf(" =%d,%d,%u", id, int(data.size()), Ends(data));
		drop();
		return true;
	}
	void cancelOnFail() override { cancelAllRequests(); printf(" x%d", id); drop(); }
	void drop();
	int id = 0;
	uint64 doc = 0;
	int64 load = 0, full = 0, next = 0, skipped = 0;
	bool last = false;
	QByteArray data;
};
std::map<int, std::unique_ptr<File>> Files;
void File::drop() { const auto me = std::move(Files[id]); Files.erase(id); }

// With the number of its type in front.
template <typename T>
mtpBuffer Boxed(const T &value) {
	auto result = mtpBuffer();
	tl::boxed<T>(value).write(result);
	return result;
}

struct Video {
	std::unique_ptr<LoaderMtproto> loader;
	uint64 doc = 0;
	rpl::lifetime lifetime;
};
std::map<int, Video> Videos;

} // namespace

int main(int argc, char **argv) {
	auto state = uint64(argc > 1 ? atoll(argv[1]) : 1) * 7919 + 1;
	const auto below = [&](uint64 n) {
		state = state * 6364136223846793005ULL + 1442695040888963407ULL;
		return (state >> 33) % n;
	};
	alignas(16) static char network[4096] = { 0 };
	alignas(16) static char place[65536] = { 0 };
	new (place) MTP::Sender(reinterpret_cast<MTP::Instance*>(network));
	const auto api = reinterpret_cast<ApiWrap*>(place);
	const auto settle = [&] {
		while (!Later.empty()) { auto f = std::move(Later.front()); Later.pop_front(); f(); }
		printf("\n");
	};
	for (auto story = 0; story != (argc > 2 ? atoi(argv[2]) : 6); ++story) {
		Clock = 1000000;
		LastNumber = 0;
		Waiting.clear();
		References.clear();
		auto manager = std::make_unique<Storage::DownloadManagerMtproto>(api);
		Manager = manager.get();
		memcpy((void*)&api->session()._downloader, &Manager, sizeof(Manager));
		auto last = 0;
		auto lastDoc = uint64(100);
		struct Known { uint64 doc = 0; int64 size = 0; };
		std::map<uint64, int64> sizes;
		printf("N\n");
		// Some stories are quick, some slow, and some have a bad time in the middle.
		const auto slow = below(3);
		const auto troubles = below(3) * 4;
		// How many answers come between two other things.
		const auto answers = 1 + below(14);
		auto left = uint64(0);
		for (auto step = 0; step != 900; ++step) {
			const auto rest = left ? 60 + below(40) : below(100);
			left = left ? left - 1 : (rest < 60 ? below(answers * 2) : 0);
			const auto what = rest;
			const auto trouble = (step > 300 && step < 600) ? troubles : (troubles ? 1 : 0);
			if (what < 8 || (Files.empty() && Videos.empty())) {
				const auto dc = int(1 + below(2));
				const auto doc = ++lastDoc;
				const auto size = int64(1 + below(below(3) ? 400000 : 10000000));
				sizes[doc] = size;
				const auto location = StorageFileLocation(dc, UserId(1), MTP_inputDocumentFileLocation(
					MTP_long(doc), MTP_long(doc * 7), MTP_bytes("ref" + QByteArray::number(qulonglong(doc))), MTP_string("")));
				const auto id = ++last;
				if (below(3)) {
					const auto full = below(6) ? size : 0;
					const auto load = (full && !below(8)) ? std::min(kPart * int64(1 + below(4)), size) : full;
					printf("F %d %d %llu %lld %lld %lld", id, dc, (unsigned long long)doc, size, load, full);
					auto file = std::make_unique<File>(id, Manager, location, doc, load, full);
					const auto raw = file.get();
					Files[id] = std::move(file);
					raw->addToQueue();
				} else {
					printf("V %d %d %llu %lld", id, dc, (unsigned long long)doc, size);
					auto &video = Videos[id];
					video.doc = doc;
					video.loader = std::make_unique<LoaderMtproto>(Manager, location, size, Data::FileOrigin());
					video.loader->parts() | rpl::on_next([=](const LoadedPart &part) {
						if (part.offset == LoadedPart::kFailedOffset) { printf(" !%d", id); return; }
						if (part.bytes != Content(doc, part.offset, part.bytes.size())) printf(" WRONG");
						printf(" +%d,%lld,%lld,%u", id, part.offset / kPart, (long long)part.bytes.size(), Ends(part.bytes));
					}, video.lifetime);
					video.loader->speedEstimate() | rpl::on_next([=](const SpeedEstimate &speed) {
						printf(" s%d,%d,%d", id, speed.bytesPerSecond, speed.unreliable ? 1 : 0);
					}, video.lifetime);
				}
				settle();
			} else if (what < 28 && !Videos.empty()) {
				auto i = Videos.begin();
				std::advance(i, below(Videos.size()));
				const auto parts = (sizes[i->second.doc] + kPart - 1) / kPart;
				const auto part = below(parts);
				const auto loader = i->second.loader.get();
				const auto kind = below(20);
				if (kind < 14) {
					const auto count = 1 + below(8);
					printf("L %d %llu %llu", i->first, (unsigned long long)part, (unsigned long long)std::min(uint64(count), uint64(parts - part)));
					for (auto k = part; k != std::min(uint64(part + count), uint64(parts)); ++k) loader->load(k * kPart);
				} else if (kind < 16) { printf("C %d %llu", i->first, (unsigned long long)part); loader->cancel(part * kPart);
				} else if (kind == 16) { printf("R %d", i->first); loader->resetPriorities();
				} else if (kind == 17) { const auto to = int(below(3)); printf("P %d %d", i->first, to); loader->setPriority(to);
				} else if (kind == 18) { printf("S %d", i->first); loader->stop();
				} else { printf("Q %d", i->first); loader->tryRemoveFromQueue(); }
				settle();
			} else if (what < 30) {
				if (Files.size() + Videos.size() < 3) continue;
				const auto video = !Videos.empty() && (Files.empty() || below(2));
				if (video) {
					auto i = Videos.begin();
					std::advance(i, below(Videos.size()));
					printf("X %d", i->first);
					Videos.erase(i);
				} else {
					auto i = Files.begin();
					std::advance(i, below(Files.size()));
					printf("X %d", i->first);
					const auto me = std::move(i->second);
					Files.erase(i);
				}
				settle();
			} else if (what < 45) {
				const auto ms = 1 + below(below(6) ? 400 : (slow == 2 ? 12000 : 3000));
				printf("T %llu", (unsigned long long)ms);
				const auto till = Clock + crl::time(ms);
				while (const auto timer = base::FakeTimer::Next(till)) {
					Clock = timer->due;
					timer->due = 0;
					timer->callback();
				}
				Clock = till;
				settle();
			} else if (what < 45 + trouble) {
				const auto dc = int(1 + below(2)), index = int(below(4));
				printf("B %d %d", dc, index);
				Restarts.fire(MTP::downloadDcId(dc, index));
				settle();
			} else if (what < 60 && !References.empty()) {
				const auto [number, wanted] = *References.begin();
				References.erase(References.begin());
				const auto changed = below(3) ? 1 : 0;
				printf("W %d %d", number, changed);
				if (const auto task = wanted.task.get()) {
					auto updates = Data::UpdatedFileReferences();
					if (changed) updates.data.emplace(Data::DocumentFileLocationId{ task->objectId() }, wanted.current + "x");
					task->refreshFileReferenceFrom(updates, wanted.id, wanted.current);
				}
				settle();
			} else if (!Waiting.empty()) {
				auto i = Waiting.begin();
				if (!below(3)) std::advance(i, below(Waiting.size()));
				const auto number = i->first;
				if (what > 97) {
					printf("D %d", number);
					Floods.fire_copy(i->second.id);
					settle();
					continue;
				}
				auto sent = std::move(i->second);
				Waiting.erase(i);
				// Find out what was asked for.
				auto task = (Storage::DownloadMtprotoTask*)nullptr;
				for (const auto &[id, file] : Files) if (file->_sentRequests.contains(sent.id)) task = file.get();
				for (const auto &[id, video] : Videos) if (video.loader->_sentRequests.contains(sent.id)) task = video.loader.get();
				const auto offset = task->_sentRequests.find(sent.id)->second.offset;
				const auto doc = task->objectId();
				const auto have = std::clamp(sizes[doc] - offset, int64(0), kPart);
				auto body = mtpBuffer();
				const auto variant = below(60);
				if (variant < 2) {
					const auto errors = std::array<const char*, 4>{ "FILE_REFERENCE_EXPIRED", "FILE_TOKEN_INVALID", "REQUEST_TOKEN_INVALID", "LOCATION_INVALID" };
					const auto error = below(4);
					printf("E %d %llu", number, (unsigned long long)error);
					const auto response = MTP::Response{ .requestId = sent.id };
					auto handler = std::move(sent.callbacks);
					handler.fail(MTP::Error(MTP_rpc_error(MTP_int(400), MTP_string(errors[error]))), response);
					settle();
					continue;
				}
				const auto hashes = [&](int64 from, int count, bool bad) {
					auto result = QVector<MTPFileHash>();
					for (auto k = 0; k != count; ++k) {
						const auto at = from + k * kPart;
						const auto size = std::clamp(sizes[doc] - at, int64(0), kPart);
						const auto plain = Content(doc, at, size);
						auto hash = openssl::Sha256(bytes::make_span(plain));
						if (bad) hash[0] ^= bytes::type(1);
						result.push_back(MTP_fileHash(MTP_long(at), MTP_int(kPart), MTP_bytes(hash)));
					}
					return MTP_vector<MTPFileHash>(result);
				};
				auto mode = 0, extra = 0;
				if (sent.type == mtpc_upload_getFile) {
					if (variant < 5) {
						mode = 1;
						extra = int(below(4));
						body = Boxed(MTP_upload_fileCdnRedirect(MTP_int(203), MTP_bytes(CdnToken(doc, extra / 2)), MTP_bytes(CdnKey(doc)), MTP_bytes(CdnIv(doc)), hashes(offset, extra, false)));
					} else if (variant == 5 && !below(4)) {
						mode = 2;
						body = Boxed(MTP_upload_file(MTP_storage_fileUnknown(), MTP_int(0), MTP_bytes(QByteArray(int(kPart + 1), 'a'))));
					} else body = Boxed(MTP_upload_file(MTP_storage_fileUnknown(), MTP_int(0), MTP_bytes(Content(doc, offset, have))));
				} else if (sent.type == mtpc_upload_getCdnFile) {
					if (variant < 8) {
						mode = 1;
						body = Boxed(MTP_upload_cdnFileReuploadNeeded(MTP_bytes(QByteArray("again") + QByteArray::number(number))));
					} else {
						mode = (variant == 8 && !below(4)) ? 2 : 0;
						auto data = Content(doc, offset, have);
						auto state = MTP::CTRState();
						const auto iv = CdnIv(doc);
						memcpy(state.ivec, iv.constData(), 16);
						const auto counter = uint32(offset >> 4);
						for (auto k = 0; k != 4; ++k) state.ivec[15 - k] = uchar(counter >> (8 * k));
						MTP::aesCtrEncrypt(bytes::make_detached_span(data), CdnKey(doc).constData(), &state);
						if (mode == 2 && have) data[0] = char(data[0] ^ 1);
						extra = int(Crc(data.constData(), data.size()) & 0xffffff);
						body = Boxed(MTP_upload_cdnFile(MTP_bytes(data)));
					}
				} else {
					// Hashes, after `reuploadCdnFile` or `getCdnFileHashes`.
					mode = (variant < 5) ? 1 : 0;
					extra = (variant == 5) ? 0 : int(1 + below(5));
					body = Boxed(hashes(offset, extra, mode == 1));
				}
				printf("A %d %d %d", number, mode, extra);
				auto handler = std::move(sent.callbacks);
				handler.done(MTP::Response{ .reply = body, .requestId = sent.id });
				settle();
			}
		}
		printf("Z");
		while (!Files.empty()) { const auto me = std::move(Files.begin()->second); Files.erase(Files.begin()); }
		Videos.clear();
		settle();
		manager = nullptr;
		Later.clear();
	}
}
