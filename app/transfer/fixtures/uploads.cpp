// Drives the original's `Uploader` with made-up files, answers, errors and time, and writes down every request that it
// sends. `upload_tests.blood` plays the same stories. The file here is `8 2`:
// tools/original data/data_types.cpp,core/utils.cpp,td_scheme,td_mtproto app/transfer/fixtures/uploads.cpp SEED STORIES > app/transfer/fixtures/uploads.txt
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
#include "api/api_editing.h"
#include "api/api_send_progress.h"
#include "apiwrap.h"
#include "base/timer.h"
#include "boxes/abstract_box.h"
#include "boxes/premium_limits_box.h"
#include "core/application.h"
#include "core/file_location.h"
#include "data/data_document.h"
#include "data/data_document_media.h"
#include "data/data_photo.h"
#include "data/data_session.h"
#include "history/history.h"
#include "history/history_item.h"
#include "main/main_session.h"
#include "mtproto/facade.h"
#include "mtproto/mtproto_response.h"
#include "mtproto/sender.h"
#include "storage/localimageloader.h"
#include "lang/lang_keys.h"
#include "lang_subsets/storage/file_upload.cpp.h"

namespace {

crl::time Clock = 1000000;
std::deque<std::function<void()>> Later;

} // namespace

namespace crl {
inline time FakeNow() { return Clock; }
template <typename Guard, typename Method>
void FakeOnMain(const base::weak_ptr<Guard> &weak, Method method) { Later.push_back([=]() mutable { if (weak) method(); }); }
template <typename Guard, typename Method>
void FakeOnMain(Guard *guard, Method method) {
	Later.push_back([weak = base::make_weak(guard), method = std::move(method)]() mutable { if (weak) method(); });
}
template <typename Method>
void FakeOnMain(Method method) { Later.push_back(std::move(method)); }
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

namespace tr { inline constexpr auto FakeNow = now; }

#define now FakeNow
#define on_main FakeOnMain
#define Timer FakeTimer
#include "storage/file_upload.h"
#include "storage/file_upload.cpp"
#undef now
#undef on_main
#undef Timer
#undef private
#undef protected

namespace {

struct Sent { mtpRequestId id = 0; MTP::ResponseHandler callbacks; };
std::map<int, Sent> Waiting;
std::map<mtpRequestId, int> Numbers;
int LastNumber = 0;
rpl::event_stream<mtpRequestId> Floods;

uint32 Crc(const void *data, size_t size) { return crc32(0, reinterpret_cast<const Bytef*>(data), size); }

QByteArray Content(uint64 doc, int64 size) {
	auto result = QByteArray(int((size + 7) / 8 * 8), Qt::Uninitialized);
	for (auto i = int64(0); i * 8 < size; ++i) {
		const auto x = (doc * 1000003 + uint64(i)) * 11400714819323198485ULL;
		memcpy(result.data() + i * 8, &x, 8);
	}
	result.resize(int(size));
	return result;
}

uint32 Boxed(const MTPInputFile &value) {
	auto result = mtpBuffer();
	value.write(result);
	return Crc(result.constData(), result.size() * 4);
}

template <typename T>
T *Blank() { alignas(16) static char place[65536] = { 0 }; return reinterpret_cast<T*>(place); }

} // namespace

// What the uploader calls of the rest of the program.
namespace MTP {
void Instance::sendRequest(mtpRequestId id, details::SerializedRequest &&request, ResponseHandler &&callbacks, ShiftedDcId dc, crl::time, bool, mtpRequestId) {
	const auto ints = request->constData() + details::SerializedRequest::kMessageBodyPosition;
	const auto count = request->size() - details::SerializedRequest::kMessageBodyPosition;
	const auto number = ++LastNumber;
	Numbers[id] = number;
	Waiting[number] = Sent{ id, std::move(callbacks) };
	printf(" q%d,%d,%u", number, dc, Crc(ints, count * 4));
}
void Instance::cancel(mtpRequestId id) {
	if (!Numbers.contains(id) || !Waiting.contains(Numbers[id])) return;
	printf(" c%d", Numbers[id]);
	Waiting.erase(Numbers[id]);
}
void Instance::killSessionsByShift(ShiftedDcId shift) { printf(" k%d", int(shift)); }
rpl::producer<mtpRequestId> Instance::nonPremiumDelayedRequests() const { return rpl::never<mtpRequestId>(); }
rpl::producer<mtpRequestId> Instance::floodDelayedRequests() const { return Floods.events(); }
} // namespace MTP
mtpRequestId MTP::details::GetNextRequestId() { static auto last = 0; return ++last; }

Main::Session &ApiWrap::session() const { return *Blank<Main::Session>(); }
void ApiWrap::sendUploadedPhoto(FullMsgId id, Api::RemoteFileInfo info, Api::SendOptions) { printf(" =%d,%u,0", int(id.msg.bare), Boxed(info.file)); }
void ApiWrap::sendUploadedDocument(FullMsgId id, Api::RemoteFileInfo info, Api::SendOptions) { printf(" =%d,%u,%u", int(id.msg.bare), Boxed(info.file), info.thumb ? Boxed(*info.thumb) : 0); }

not_null<PhotoData*> Data::Session::photo(PhotoId) { return Blank<PhotoData>(); }
not_null<PhotoData*> Data::Session::processPhoto(const MTPPhoto &, const PreparedPhotoThumbs &) { return Blank<PhotoData>(); }
bool PhotoData::uploading() const { return uploadingData != nullptr; }
not_null<DocumentData*> Data::Session::document(DocumentId) { return Blank<DocumentData>(); }
not_null<DocumentData*> Data::Session::processDocument(const MTPDocument &, const MTPVector<MTPDocument> *) { return Blank<DocumentData>(); }
not_null<DocumentData*> Data::Session::processDocument(const MTPdocument &, const ImageWithLocation &) { return Blank<DocumentData>(); }
bool DocumentData::uploading() const { return uploadingData != nullptr; }
bool DocumentData::saveToCache() const { return true; }
void DocumentData::setDataAndCache(const QByteArray &, std::optional<uint8>) {}
std::shared_ptr<Data::DocumentMedia> DocumentData::activeMediaView() const { return nullptr; }
HistoryItem *Data::Session::message(FullMsgId) const { return nullptr; }
rpl::producer<> crl::on_main_update_requests() { return rpl::never<>(); }
// The stories never get here.
#define NEVER(name) asm(".globl " #name "\n" #name ": brk #1");
NEVER(__Z16FileSizeLimitBoxN3gsl8not_nullIPN2Ui10GenericBoxEEENS0_IPN4Main7SessionEEEyPKN5style13PremiumLimitsE)
NEVER(__Z23DocumentFileNameForSaveN3gsl8not_nullIPK12DocumentDataEEbRK7QStringRK4QDir)
NEVER(__ZN12DocumentData11setLocationERKN4Core12FileLocationE)
NEVER(__ZN12DocumentData12forceToCacheEb)
NEVER(__ZN2Ui14FormatSizeTextEx)
NEVER(__ZN2Ui8internal7showBoxE10object_ptrINS_10BoxContentEEN4base5flagsINS_11LayerOptionEEEN4anim4typeE)
NEVER(__ZN3Api19SendProgressManager6updateEN3gsl8not_nullIP7HistoryEE5MsgIdNS_16SendProgressTypeEi)
NEVER(__ZN3Api19SendProgressManager6updateEN3gsl8not_nullIP7HistoryEENS_16SendProgressTypeEi)
NEVER(__ZN3Api28EditMessageWithUploadedPhotoEP11HistoryItemNS_14RemoteFileInfoENS_11SendOptionsE)
NEVER(__ZN3Api31EditMessageWithUploadedDocumentEP11HistoryItemNS_14RemoteFileInfoENS_11SendOptionsE)
NEVER(__ZN4Core12FileLocationC1ERK7QString)
NEVER(__ZN4Core13IsMimeStickerERK7QString)
NEVER(__ZN4Core3AppEv)
NEVER(__ZN4Data13DocumentMedia12setThumbnailE6QImage)
NEVER(__ZN4Data13DocumentMedia16setGoodThumbnailE6QImage)
NEVER(__ZN4Data7Session18nextLocalMessageIdEv)
NEVER(__ZN4Data7Session18requestItemRepaintEN3gsl8not_nullIPK11HistoryItemEE5QRect)
NEVER(__ZN4Data7Session4peerE6PeerId)
NEVER(__ZN4Data7Session5cacheEv)
NEVER(__ZN4Lang10ReplaceTagI7QStringE7ReplaceEOS1_RKS1_i)
NEVER(__ZN4Lang26FindTagReplacementPositionERK7QStringt)
NEVER(__ZN4Lang7details7CurrentEt)
NEVER(__ZN5Media6Encode14TranscodeVideoERKNS0_11VideoSourceENSt3__18functionIFbdEEE)
NEVER(__ZN5Media6Encode3RunEONS0_3JobENSt3__18functionIFbdEEE)
NEVER(__ZN6Images17FromImageInMemoryERK6QImagePKc10QByteArray)
NEVER(__ZN7ApiWrap16sendUploadedFailE9FullMsgIdRK7QString)
NEVER(__ZN7Storage12WriteArchiveEONS_14ArchiveEntriesExNSt3__18functionIFbdEEE)
NEVER(__ZN7Storage7Account17writeFileLocationENSt3__14pairIyyEERKN4Core12FileLocationE)
NEVER(__ZNK11HistoryItem10replyToTopEv)
NEVER(__ZNK11HistoryItem11topicRootIdEv)
NEVER(__ZNK12DocumentData14isVideoMessageEv)
NEVER(__ZNK12DocumentData14isVoiceMessageEv)
NEVER(__ZNK12DocumentData15forbidsFileSaveEv)
NEVER(__ZNK12DocumentData18useStreamingLoaderEv)
NEVER(__ZNK12DocumentData21goodThumbnailCacheKeyEv)
NEVER(__ZNK12DocumentData5ownerEv)
NEVER(__ZNK12DocumentData6isGifvEv)
NEVER(__ZNK12DocumentData7isImageEv)
NEVER(__ZNK12DocumentData8mediaKeyEv)
NEVER(__ZNK4Core11Application31canSaveFileWithoutAskingForPathEv)
NEVER(__ZNK4Main7Session5localEv)
NEVER(__ZNK4Main7Session7premiumEv)
NEVER(__ZNK7History7isForumEv)
NEVER(__ZNK8PeerData11isMegagroupEv)
NEVER(__ZNK8PeerData5inputEv)

FilePrepareResult::FilePrepareResult(FilePrepareDescriptor &&d) : id(d.id), to(std::move(d.to)), type(d.type) {}
FilePrepareResult::~FilePrepareResult() = default;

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
	const auto slices = [](const QByteArray &bytes) {
		auto result = std::vector<QByteArray>();
		for (auto i = 0; i < bytes.size(); i += 32 * 1024) result.push_back(bytes.mid(i, 32 * 1024));
		return result;
	};
	const auto md5 = [](const QByteArray &bytes) { auto result = QByteArray(32, 0); hashMd5Hex(bytes.constData(), bytes.size(), result.data()); return result; };
	for (auto story = 0; story != (argc > 2 ? atoi(argv[2]) : 6); ++story) {
		Clock = 1000000;
		LastNumber = 0;
		Waiting.clear();
		auto uploader = std::make_unique<Storage::Uploader>(api);
		auto lifetime = rpl::lifetime();
		uploader->photoFailed() | rpl::on_next([](FullMsgId id) { printf(" x%d", int(id.msg.bare)); }, lifetime);
		uploader->documentFailed() | rpl::on_next([](FullMsgId id) { printf(" x%d", int(id.msg.bare)); }, lifetime);
		auto last = 0;
		printf("N\n");
		// Some connections are quick, some are not.
		const auto slow = below(3);
		const auto answers = 1 + below(20);
		auto left = uint64(0);
		for (auto step = 0; step != 500; ++step) {
			const auto what = left ? 40 + below(60) : below(100);
			left = left ? left - 1 : (what < 40 ? below(answers * 2) : 0);
			if (what < 10 || (uploader->_queue.empty() && what < 60)) {
				const auto id = ++last;
				const auto kind = below(4);
				const auto photo = (kind == 0);
				const auto size = int64(1 + (photo ? below(300000) : below(3) ? below(2000000) : below(6) ? below(12000000) : (28 * 1024 * 1024 + below(6 * 1024 * 1024))));
				const auto thumb = (kind == 1) ? int64(1 + below(60000)) : 0;
				printf("U %d %d %lld %lld", id, photo ? 1 : 0, (long long)size, (long long)thumb);
				auto file = std::make_shared<FilePrepareResult>(FilePrepareDescriptor{ .type = photo ? SendMediaType::Photo : SendMediaType::File, .id = uint64(1000 + id), .to = FileLoadTo(PeerId(1), Api::SendOptions(), FullReplyTo(), MsgId(0)) });
				const auto bytes = Content(id, size);
				file->filename = photo ? "photo" + QString::number(id) : "file" + QString::number(id) + ".bin";
				if (photo) {
					file->fileparts = slices(bytes);
					file->partssize = size;
					file->filemd5 = md5(bytes);
				} else {
					file->content = bytes;
					file->filesize = size;
				}
				if (thumb) {
					const auto small = Content(id + 500, thumb);
					file->thumbId = uint64(5000 + id);
					file->thumbname = "thumb.jpg";
					file->thumbparts = slices(small);
					file->thumbmd5 = md5(small);
				}
				uploader->upload(FullMsgId(PeerId(1), MsgId(id)), file);
				settle();
			} else if (what < 13 && !uploader->_queue.empty()) {
				const auto id = uploader->_queue[below(uploader->_queue.size())].itemId;
				const auto kind = below(5);
				if (kind < 2) { printf("X %d", int(id.msg.bare)); uploader->cancel(id);
				} else if (kind == 2) { printf("P %d", int(id.msg.bare)); uploader->pause(id);
				} else if (kind == 3) { printf("R"); uploader->unpause();
				} else if (!below(6)) { printf("Z"); uploader->cancelAll();
				} else continue;
				settle();
			} else if (what < 18 && uploader->_pausedId) {
				printf("R");
				uploader->unpause();
				settle();
			} else if (what < 40) {
				const auto ms = 1 + below(below(6) ? 400 : (slow == 2 ? 16000 : 4000));
				printf("T %llu", (unsigned long long)ms);
				const auto till = Clock + crl::time(ms);
				while (const auto timer = base::FakeTimer::Next(till)) {
					Clock = timer->due;
					timer->due = 0;
					timer->callback();
				}
				Clock = till;
				settle();
			} else if (!Waiting.empty()) {
				auto i = Waiting.begin();
				if (!below(3)) std::advance(i, below(Waiting.size()));
				const auto number = i->first;
				if (what == 99) {
					printf("D %d", number);
					Floods.fire_copy(i->second.id);
					settle();
					continue;
				}
				auto sent = std::move(i->second);
				Waiting.erase(i);
				const auto variant = below(120);
				if (variant == 0) {
					printf("E %d", number);
					sent.callbacks.fail(MTP::Error(MTP_rpc_error(MTP_int(400), MTP_string("FILE_PART_INVALID"))), MTP::Response{ .requestId = sent.id });
				} else {
					printf("A %d %d", number, variant == 1 ? 0 : 1);
					auto body = mtpBuffer();
					body.push_back(variant == 1 ? mtpc_boolFalse : mtpc_boolTrue);
					sent.callbacks.done(MTP::Response{ .reply = body, .requestId = sent.id });
				}
				settle();
			}
		}
		printf("Z");
		uploader->cancelAll();
		settle();
		lifetime.destroy();
		uploader = nullptr;
		Later.clear();
	}
}
