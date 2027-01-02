// Drives the original's `Reader` with made-up reads and writes down what it asks for. `reader_tests.blood` plays the same
// story: tools/original media/streaming/media_streaming_loader.cpp pkg/parts/video/fixtures/reader.cpp SEED > pkg/parts/video/fixtures/reader.txt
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
#include "media/streaming/media_streaming_reader.cpp"
#undef private

using namespace Media::Streaming;

namespace {

std::map<uint64, QByteArray> Kept;
struct Asked { int entry = 0; int sizes = 0; };
std::vector<Asked> Reads;

// The bytes of every file: a long one starts like a short one.
QByteArray Content;

struct Fake final : Loader {
	explicit Fake(int64 size) : _size(size) {}
	Storage::Cache::Key baseCacheKey() const override { return { 1, 100 }; }
	int64 size() const override { return _size; }
	void load(int64 offset) override { printf(" L%lld", offset / kPartSize); asked.insert(offset); }
	void cancel(int64 offset) override { printf(" C%lld", offset / kPartSize); asked.erase(offset); }
	void resetPriorities() override { printf(" R"); }
	void setPriority(int) override {}
	void stop() override {}
	void tryRemoveFromQueue() override {}
	rpl::producer<LoadedPart> parts() const override { return stream.events(); }
	rpl::producer<SpeedEstimate> speedEstimate() const override { return rpl::never<SpeedEstimate>(); }
	void attachDownloader(not_null<Storage::StreamedFileDownloader*>) override {}
	void clearAttachedDownloader() override {}
	int64 _size = 0;
	std::set<int64> asked;
	rpl::event_stream<LoadedPart> stream;
};

} // namespace

// The cache answers when the story says so.
namespace Storage::Cache {
void Database::getWithSizes(const Key &key, std::vector<Key> &&keys, FnMut<void(QByteArray&&, std::vector<int>&&)> &&) {
	printf(" G%d,%d", int(key.low - 100), int(keys.size()));
	Reads.push_back({ int(key.low - 100), int(keys.size()) });
}
void Database::put(const Key &key, QByteArray &&value, FnMut<void(Error)> &&) {
	printf(" P%d,%lld,%lu", int(key.low - 100), (long long)value.size(), crc32(0, reinterpret_cast<const Bytef*>(value.constData()), value.size()));
	Kept[key.low - 100] = value;
}
void Database::sync() {}
} // namespace Storage::Cache

int main(int argc, char **argv) {
	auto state = uint64(argc > 1 ? atoll(argv[1]) : 1) * 7919 + 1;
	const auto below = [&](uint64 n) {
		state = state * 6364136223846793005ULL + 1442695040888963407ULL;
		return (state >> 33) % n;
	};
	Content.resize(70 * 1024 * 1024);
	for (auto i = int64(0), n = int64(Content.size() / 8); i != n; ++i) {
		const auto x = uint64(i + 1) * 11400714819323198485ULL;
		memcpy(Content.data() + i * 8, &x, 8);
	}
	static char out[8 * 1024 * 1024];
	alignas(16) static char place[4096] = { 0 };
	const auto cache = reinterpret_cast<Storage::Cache::Database*>(place);
	for (auto story = 0; story != (argc > 2 ? atoi(argv[2]) : 8); ++story) {
		const auto size = int64((story % 3 == 0) ? (1 + below(11 * 1024 * 1024)) : (10 * 1024 * 1024 + below(60 * 1024 * 1024)));
		const auto cached = (story % 4 != 3);
		Kept.clear();
		for (auto opened = 0; opened != 3; ++opened) {
			Reads.clear();
			printf("N %lld %d", size, cached ? 1 : 0);
			auto loader = std::make_unique<Fake>(size);
			const auto fake = loader.get();
			{
				auto reader = Reader(std::move(loader), cached ? cache : nullptr);
				printf("\n");
				reader.startStreaming();
				auto wake = crl::semaphore();
				auto offset = int64(0);
				auto amount = int64(0);
				auto header = int(3 + below(12));
				auto done = 0;
				const auto steps = 60 + int(below(120));
				for (auto step = 0; step != steps; ++step) {
					if (!amount) {
						// Mostly on, sometimes somewhere else, as a player seeks.
						if (done && !below(12)) offset = below(size);
						if (offset >= size) offset = 0;
						amount = std::min(int64(1 + below(below(4) ? 262144 : 6 * 1024 * 1024)), size - offset);
					}
					memset(out, 0, amount);
					printf("F %lld %lld", offset, amount);
					const auto result = reader.fill(offset, bytes::make_span(out, amount), &wake);
					printf(" =%d", int(result));
					if (result == Reader::FillState::Success) {
						if (memcmp(out, Content.constData() + offset, amount)) printf(" WRONG");
					}
					printf("\n");
					if (result == Reader::FillState::Failed) break;
					if (result == Reader::FillState::Success) {
						offset += amount;
						amount = 0;
						if (++done == header) { printf("H"); reader.headerDone(); printf("\n"); }
						continue;
					}
					// Something comes: an entry of the cache, some parts, or both.
					auto came = false;
					while (!Reads.empty() && (!came || below(2))) {
						const auto read = Reads.front();
						Reads.erase(Reads.begin());
						printf("K %d %d\n", read.entry, read.sizes);
						auto entry = ParseCacheEntry(bytes::make_span(Kept[read.entry]), read.entry, size);
						auto &to = *reader._cacheHelper;
						to.results.emplace(read.entry, std::move(entry.parts));
						if (!read.entry && entry.included) to.results.emplace(1, std::move(*entry.included));
						to.sizes.clear();
						for (auto i = 0; i != read.sizes; ++i) to.sizes.push_back(Kept.count(i + 1) ? Kept[i + 1].size() : 0);
						came = true;
						// The original has room for one answer at a time.
						reader.processCacheResults();
					}
					auto count = came ? below(3) : (1 + below(6));
					while (count-- && !fake->asked.empty()) {
						auto i = fake->asked.begin();
						if (!below(3)) std::advance(i, below(fake->asked.size()));
						const auto at = *i;
						fake->asked.erase(i);
						auto bytes = Content.mid(at, std::min(int64(Loader::kPartSize), size - at));
						const auto bad = !below(1500);
						if (bad) bytes.chop(1);
						printf("D %lld %d", at / Loader::kPartSize, bad ? 1 : 0);
						fake->stream.fire({ at, bytes });
						// It would look at it in the next `fill`, and forget it if there is none.
						reader.processLoadedParts();
						printf("\n");
					}
				}
				printf("E %d %d", reader.headerSize(), reader.fullInCache() ? 1 : 0);
				reader.stopStreaming(true);
			}
			printf("\n");
		}
	}
}
