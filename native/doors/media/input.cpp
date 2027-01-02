// Sources, containers and packets.
#include "media.hpp"

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cmath>
#include <cstring>

extern "C" {
#include <libavutil/display.h>
}

namespace rg {
namespace {

constexpr auto kMaxSingleRead = 8 * 1024 * 1024; // kMaxSingleReadAmount
constexpr auto kMostTimes = 4; // So many times the size of the file, and kSpare for a small one.
constexpr auto kSpare = 16 * 1024 * 1024;
constexpr auto kMostJumps = 100'000;
constexpr auto kPacketCost = 32;
constexpr auto kEmptyPacketCost = 1024;

class BytesSource final : public Source {
public:
	BytesSource(const uint8_t *data, size_t size) : _data(data, data + size) {}
	int64_t size() const override { return int64_t(_data.size()); }
	int read(int64_t offset, uint8_t *out, int size) override {
		const auto left = this->size() - offset;
		const auto count = int(std::min(int64_t(size), left));
		if (count > 0) {
			memcpy(out, _data.data() + offset, count);
		}
		return std::max(count, 0);
	}

private:
	const std::vector<uint8_t> _data;
};

class FileSource final : public Source {
public:
	explicit FileSource(std::string path) : _path(std::move(path)) {}
	~FileSource() {
		if (_descriptor >= 0) {
			close(_descriptor);
		}
	}
	// Whoever needs the first byte opens it, and that can take as long as the disk takes.
	bool opens() const {
		std::call_once(_once, [&] { _descriptor = open(_path.c_str(), O_RDONLY | O_CLOEXEC); });
		return _descriptor >= 0;
	}
	int64_t size() const override {
		struct stat info;
		return (!opens() || fstat(_descriptor, &info)) ? 0 : int64_t(info.st_size);
	}
	int read(int64_t offset, uint8_t *out, int size) override {
		if (!opens()) {
			return 0;
		}
		auto got = ssize_t();
		do {
			got = pread(_descriptor, out, size_t(size), offset);
		} while (got < 0 && errno == EINTR);
		return (got < 0) ? AVERROR(EIO) : int(got);
	}
	bool seeksPastEnd() const override { return true; }

private:
	const std::string _path;
	mutable std::once_flag _once;
	mutable int _descriptor = -1;
};

// The same bytes for one more reader, which can be stopped alone.
class SharedSource final : public Source {
public:
	explicit SharedSource(std::shared_ptr<Source> from) : _from(std::move(from)) {}
	int64_t size() const override { return _from->size(); }
	int read(int64_t offset, uint8_t *out, int size) override { return _from->read(offset, out, size); }
	bool seekable() const override { return _from->seekable(); }
	bool seeksPastEnd() const override { return _from->seeksPastEnd(); }

private:
	const std::shared_ptr<Source> _from;
};

} // namespace

// Blood owns the bytes and may still be loading them. `want` runs on the thread that reads, with no lock held,
// so Blood may answer inside it, or later from any thread.
class RemoteSource final : public Source {
public:
	using Want = void (*)(uint64_t token, int64_t offset, int32_t amount);

	RemoteSource(int64_t size, bool seekable, uint64_t token, Want want)
	: _size(size), _seekable(seekable), _token(token), _want(want) {}

	int64_t size() const override { return _size; }
	bool seekable() const override { return _seekable; }
	int read(int64_t offset, uint8_t *out, int size) override {
		const auto amount = std::min(_size - offset, int64_t(size));
		{
			const auto lock = std::lock_guard(_mutex);
			if (stopped() || amount > kMaxSingleRead) {
				return AVERROR_EXTERNAL;
			} else if (amount <= 0) {
				return 0;
			}
			_out = out;
			_amount = amount;
		}
		_want(_token, offset, int32_t(amount));
		auto lock = std::unique_lock(_mutex);
		_changed.wait(lock, [&] { return stopped() || !_out; });
		_out = nullptr;
		return stopped() ? AVERROR_EXTERNAL : int(amount);
	}
	bool give(const uint8_t *data, size_t size) {
		const auto lock = std::lock_guard(_mutex);
		if (!_out || int64_t(size) != _amount) {
			return false;
		}
		memcpy(_out, data, size);
		_out = nullptr;
		_changed.notify_all();
		return true;
	}
	void stop() override {
		const auto lock = std::lock_guard(_mutex);
		Source::stop();
		_changed.notify_all();
	}

private:
	const int64_t _size;
	const bool _seekable;
	const uint64_t _token;
	const Want _want;
	mutable std::mutex _mutex;
	std::condition_variable _changed;
	uint8_t *_out = nullptr;
	int64_t _amount = 0;
};

bool Cursor::spend(int64_t &sum, int64_t amount) {
	sum += amount;
	lost = lost || (sum > kMostTimes * source->size() + kSpare);
	return !ended();
}

int Cursor::Read(void *opaque, uint8_t *out, int size) {
	const auto that = static_cast<Cursor*>(opaque);
	return guarded(int(AVERROR_EXTERNAL), [&]() -> int {
		if (!that->spend(that->searched, kBlockSize)) {
			return AVERROR_EXTERNAL;
		}
		const auto got = that->source->read(that->offset, out, size);
		if (got <= 0) {
			return !got ? AVERROR_EOF : that->plain ? AVERROR_EXTERNAL : got;
		}
		that->offset += got;
		that->searched += std::max(got - kBlockSize, 0);
		return got;
	});
}

int64_t Cursor::Seek(void *opaque, int64_t offset, int whence) {
	const auto that = static_cast<Cursor*>(opaque);
	return guarded(int64_t(-1), [&]() -> int64_t {
		const auto size = that->source->size();
		auto to = int64_t(-1);
		switch (whence) {
		case SEEK_SET: to = offset; break;
		case SEEK_CUR: to = that->offset + offset; break;
		case SEEK_END: to = size + offset; break;
		case AVSEEK_SIZE: return size;
		}
		// QFile::seek() goes past the end, and only the plain loaders pass that on.
		const auto anywhere = that->plain && that->source->seeksPastEnd();
		that->lost = that->lost || (++that->jumps > kMostJumps);
		if (!that->spend(that->searched, kBlockSize) || !that->source->seekable() || to < 0 || (to > size && !anywhere)) {
			return -1;
		}
		return that->offset = to;
	});
}

Input::~Input() {
	if (format) {
		avformat_close_input(&format);
	}
	if (io) {
		av_freep(&io->buffer);
		avio_context_free(&io);
	}
}

std::shared_ptr<Input> OpenInput(std::shared_ptr<Source> source, bool plain, bool ignoreEditList, bool seekable, int32_t *code) {
	const auto result = std::make_shared<Input>();
	result->cursor.source = std::move(source);
	result->cursor.plain = plain;
	auto buffer = static_cast<uint8_t*>(av_malloc(kBlockSize));
	result->io = buffer
		? avio_alloc_context(buffer, kBlockSize, 0, &result->cursor, &Cursor::Read, nullptr, &Cursor::Seek)
		: nullptr;
	if (!result->io) {
		av_free(buffer);
		*code = AVERROR(ENOMEM);
		return nullptr;
	}
	if (!plain) {
		result->io->seekable = seekable;
	}
	result->format = avformat_alloc_context();
	if (!result->format) {
		*code = AVERROR(ENOMEM);
		return nullptr;
	}
	result->format->pb = result->io;
	result->format->flags |= AVFMT_FLAG_CUSTOM_IO;
	// No demuxer may open a network address or a local file that the media names. See RestrictToCustomIO.
	av_opt_set(result->format, "protocol_whitelist", "", 0);
	auto options = static_cast<AVDictionary*>(nullptr);
	if (!plain) {
		av_dict_set(&options, "usetoc", "1", 0);
		if (ignoreEditList) {
			av_dict_set(&options, "ignore_editlist", "1", 0);
		}
	}
	*code = avformat_open_input(&result->format, nullptr, nullptr, &options);
	av_dict_free(&options);
	if (*code < 0) {
		result->format = nullptr; // Freed inside.
		return nullptr;
	}
	if (result->cursor.ended()) {
		*code = AVERROR_EXTERNAL;
		return nullptr;
	}
	result->cursor.searched = result->cursor.jumps = 0;
	if (!plain && seekable) {
		result->format->flags |= AVFMT_FLAG_FAST_SEEK;
	}
	return result;
}

int Rotation(const AVStream *stream) {
	const auto normalized = [](int64_t rotation) {
		const auto result = int((rotation % 360 + 360) % 360);
		return (result == 90 || result == 180 || result == 270) ? result : 0;
	};
	const auto matrix = av_packet_side_data_get(
		stream->codecpar->coded_side_data,
		stream->codecpar->nb_coded_side_data,
		AV_PKT_DATA_DISPLAYMATRIX);
	if (matrix) {
		const auto angle = av_display_rotation_get(reinterpret_cast<const int32_t*>(matrix->data));
		if (std::isfinite(angle)) {
			if (const auto result = normalized(-int64_t(std::round(angle)))) {
				return result;
			}
		}
	}
	const auto tag = av_dict_get(stream->metadata, "rotate", nullptr, 0);
	if (tag && *tag->value) {
		auto end = static_cast<char*>(nullptr);
		errno = 0;
		const auto rotation = strtol(tag->value, &end, 10);
		while (*end && isspace(static_cast<unsigned char>(*end))) {
			++end;
		}
		if (!errno && !*end && end != tag->value && rotation == int(rotation)) {
			return normalized(rotation);
		}
	}
	return 0;
}

} // namespace rg

using namespace rg;

struct RgStreamInfo {
	int32_t type;
	int32_t codec;
	int32_t width;
	int32_t height;
	int32_t rate;
	int32_t channels;
	int32_t format;
	int32_t attached_picture;
	int32_t rotation;
	int32_t initial_padding;
	int32_t video_delay;
	int32_t first_is_key;
	int32_t color[4];
	int32_t time_base[2];
	int32_t aspect[2];
	int32_t frame_rate[2];
	int64_t duration;
	int64_t start;
	int64_t bit_rate;
	int64_t first_index;
};

struct RgPacketInfo {
	int32_t stream;
	int32_t flags;
	int64_t pts;
	int64_t dts;
	int64_t duration;
	int64_t size;
};

static RgPacketInfo Info(const AVPacket *packet) {
	return { packet->stream_index, packet->flags, packet->pts, packet->dts, packet->duration, packet->size };
}

static int64_t Text(const char *from, uint8_t *out, size_t out_len) {
	if (!from) {
		return -1;
	}
	const auto len = strlen(from);
	if (len <= out_len) {
		memcpy(out, from, len);
	}
	return int64_t(len);
}

extern "C" int64_t rg_media_error(int32_t code, uint8_t *out, size_t out_len) noexcept {
	char text[AV_ERROR_MAX_STRING_SIZE] = { 0 };
	return Text(av_make_error_string(text, sizeof(text), code), out, out_len);
}

// av_rescale_rnd, av_rescale_q: value * b / c in 128 bits. `rounding` is AVRounding.
extern "C" int64_t rg_media_rescale(int64_t value, int64_t b, int64_t c, int32_t rounding) noexcept {
	return av_rescale_rnd(value, b, c, AVRounding(rounding));
}

extern "C" uint64_t rg_source_bytes(const uint8_t *data, size_t size) noexcept {
	return guarded(uint64_t(), [&] { return handles<Source>().add(std::make_shared<BytesSource>(data, size)); });
}

extern "C" uint64_t rg_source_file(const uint8_t *path, size_t path_len) noexcept {
	return guarded(uint64_t(), [&]() -> uint64_t {
		const auto source = std::make_shared<FileSource>(std::string(reinterpret_cast<const char*>(path), path_len));
		return source->opens() ? handles<Source>().add(source) : 0;
	});
}

// Opened by the thread that reads it first. One that cannot be opened is empty then.
extern "C" uint64_t rg_source_later(const uint8_t *path, size_t path_len) noexcept {
	return guarded(uint64_t(), [&] {
		return handles<Source>().add(std::make_shared<FileSource>(std::string(reinterpret_cast<const char*>(path), path_len)));
	});
}

// The same bytes with a stop of their own.
extern "C" uint64_t rg_source_share(uint64_t id) noexcept {
	return guarded(uint64_t(), [&]() -> uint64_t {
		auto source = handles<Source>().get(id);
		return source ? handles<Source>().add(std::make_shared<SharedSource>(std::move(source))) : 0;
	});
}

extern "C" uint64_t rg_source_remote(int64_t size, int32_t seekable, uint64_t token, RemoteSource::Want want) noexcept {
	return guarded(uint64_t(), [&] {
		return handles<Source>().add(std::make_shared<RemoteSource>(size, seekable, token, want));
	});
}

extern "C" int32_t rg_source_give(uint64_t id, const uint8_t *data, size_t size) noexcept {
	const auto source = std::dynamic_pointer_cast<RemoteSource>(handles<Source>().get(id));
	return (source && source->give(data, size)) ? 0 : -1;
}

extern "C" void rg_source_stop(uint64_t id) noexcept {
	if (const auto source = handles<Source>().get(id)) {
		source->stop();
	}
}

extern "C" void rg_source_free(uint64_t id) noexcept {
	handles<Source>().take(id);
}

extern "C" uint64_t rg_input_open(uint64_t source_id, int32_t plain, int32_t ignore_edit_list, int32_t seekable, int32_t *code) noexcept {
	return guarded(uint64_t(), [&]() -> uint64_t {
		auto source = handles<Source>().get(source_id);
		if (!source) {
			*code = AVERROR(EINVAL);
			return 0;
		}
		const auto input = OpenInput(std::move(source), plain, ignore_edit_list, seekable, code);
		return input ? handles<Input>().add(input) : 0;
	});
}

extern "C" void rg_input_free(uint64_t id) noexcept {
	handles<Input>().take(id);
}

// Runs `body(format)` for a live input.
template <typename Result, typename Body>
static Result WithInput(uint64_t id, Result failed, Body &&body) noexcept {
	return guarded(failed, [&]() -> Result {
		const auto input = handles<Input>().get(id);
		if (!input) {
			return failed;
		}
		const auto lock = std::lock_guard(input->mutex);
		return body(input->format);
	});
}

template <typename Result, typename Body>
static Result WithStream(uint64_t id, int32_t index, Result failed, Body &&body) noexcept {
	return WithInput(id, failed, [&](AVFormatContext *format) -> Result {
		return (index >= 0 && uint32_t(index) < format->nb_streams) ? body(format, format->streams[index]) : failed;
	});
}

// Runs `body(format, cursor)`. When the input has ended meanwhile, FFmpeg may call that the end of the file, or a success.
template <typename Body>
static int32_t WithCursor(uint64_t id, Body &&body) noexcept {
	return WithInput(id, int32_t(AVERROR_EXTERNAL), [&](AVFormatContext *format) -> int32_t {
		auto &cursor = *static_cast<Cursor*>(format->pb->opaque);
		const auto result = cursor.ended() ? AVERROR_EXTERNAL : body(format, cursor);
		if (result >= 0) {
			cursor.searched = cursor.jumps = 0;
		}
		return cursor.ended() ? AVERROR_EXTERNAL : result;
	});
}

extern "C" int32_t rg_input_find_info(uint64_t id) noexcept {
	return WithCursor(id, [](AVFormatContext *format, Cursor&) { return avformat_find_stream_info(format, nullptr); });
}

extern "C" int32_t rg_input_info(uint64_t id, uint32_t *streams, int64_t *duration) noexcept {
	return WithInput(id, int32_t(-1), [&](AVFormatContext *format) {
		*streams = format->nb_streams;
		*duration = format->duration;
		return 0;
	});
}

extern "C" int64_t rg_input_name(uint64_t id, uint8_t *out, size_t out_len) noexcept {
	return WithInput(id, int64_t(-1), [&](AVFormatContext *format) { return Text(format->iformat->name, out, out_len); });
}

extern "C" int32_t rg_input_best(uint64_t id, int32_t type) noexcept {
	return WithInput(id, int32_t(-1), [&](AVFormatContext *format) {
		return av_find_best_stream(format, AVMediaType(type), -1, -1, nullptr, 0);
	});
}

extern "C" int32_t rg_input_stream(uint64_t id, int32_t index, RgStreamInfo *info) noexcept {
	return WithStream(id, index, int32_t(-1), [&](AVFormatContext *format, AVStream *stream) {
		const auto from = stream->codecpar;
		const auto first = avformat_index_get_entry(stream, 0);
		const auto rate = av_guess_frame_rate(format, stream, nullptr);
		*info = {
			.type = from->codec_type,
			.codec = from->codec_id,
			.width = from->width,
			.height = from->height,
			.rate = from->sample_rate,
			.channels = from->ch_layout.nb_channels,
			.format = from->format,
			.attached_picture = (stream->disposition & AV_DISPOSITION_ATTACHED_PIC) ? 1 : 0,
			.rotation = Rotation(stream),
			.initial_padding = from->initial_padding,
			.video_delay = from->video_delay,
			.first_is_key = (first && (first->flags & AVINDEX_KEYFRAME)) ? 1 : 0,
			.color = { from->color_range, from->color_primaries, from->color_trc, from->color_space },
			.time_base = { stream->time_base.num, stream->time_base.den },
			.aspect = { stream->sample_aspect_ratio.num, stream->sample_aspect_ratio.den },
			.frame_rate = { rate.num, rate.den },
			.duration = stream->duration,
			.start = stream->start_time,
			.bit_rate = from->bit_rate,
			.first_index = first ? first->timestamp : AV_NOPTS_VALUE,
		};
		return 0;
	});
}

// The tag of a stream, or of the file with index -1. The length, or -1 for none.
extern "C" int64_t rg_input_tag(uint64_t id, int32_t index, const uint8_t *key, size_t key_len, uint8_t *out, size_t out_len) noexcept {
	return WithInput(id, int64_t(-1), [&](AVFormatContext *format) -> int64_t {
		if (index >= int32_t(format->nb_streams)) {
			return -1;
		}
		const auto name = std::string(reinterpret_cast<const char*>(key), key_len);
		const auto tag = av_dict_get((index < 0) ? format->metadata : format->streams[index]->metadata, name.c_str(), nullptr, 0);
		return tag ? Text(tag->value, out, out_len) : -1;
	});
}

// The cover of a song, as it is in the file.
extern "C" int64_t rg_input_picture(uint64_t id, int32_t index, uint8_t *out, size_t out_len) noexcept {
	return WithStream(id, index, int64_t(-1), [&](AVFormatContext*, AVStream *stream) -> int64_t {
		const auto &picture = stream->attached_pic;
		if (picture.size > 0 && size_t(picture.size) <= out_len) {
			memcpy(out, picture.data, picture.size);
		}
		return picture.size;
	});
}

extern "C" uint64_t rg_input_read(uint64_t id, RgPacketInfo *info, int32_t *code) noexcept {
	auto result = uint64_t();
	*code = WithCursor(id, [&](AVFormatContext *format, Cursor &cursor) -> int {
		const auto packet = std::make_shared<Packet>();
		const auto error = packet->raw ? av_read_frame(format, packet->raw) : AVERROR(ENOMEM);
		if (error < 0) {
			return error;
		} else if (!cursor.spend(cursor.given, packet->raw->size ? packet->raw->size + kPacketCost : kEmptyPacketCost)) {
			return AVERROR_EXTERNAL;
		}
		*info = Info(packet->raw);
		result = handles<Packet>().add(packet);
		return error;
	});
	// Somebody may have stopped the source in the last moment.
	if (*code < 0 && result) {
		handles<Packet>().take(std::exchange(result, 0));
	}
	return result;
}

extern "C" int32_t rg_input_seek(uint64_t id, int32_t stream, int64_t timestamp, int32_t flags) noexcept {
	return WithCursor(id, [&](AVFormatContext *format, Cursor &cursor) {
		cursor.given = 0;
		return av_seek_frame(format, stream, timestamp, flags);
	});
}

// Back to the start, by every way the clip reader and the sticker generator try.
extern "C" int32_t rg_input_rewind(uint64_t id, int32_t stream) noexcept {
	return WithCursor(id, [&](AVFormatContext *format, Cursor &cursor) {
		cursor.given = 0;
		auto result = avformat_seek_file(format, stream, INT64_MIN, 0, INT64_MAX, 0);
		for (const auto flags : { AVSEEK_FLAG_BYTE, AVSEEK_FLAG_FRAME, 0 }) {
			if (result >= 0) {
				break;
			}
			result = av_seek_frame(format, stream, 0, flags);
		}
		return result;
	});
}

extern "C" int64_t rg_packet_bytes(uint64_t id, uint8_t *out, size_t out_len) noexcept {
	const auto packet = handles<Packet>().get(id);
	if (!packet) {
		return -1;
	}
	if (packet->raw->size > 0 && size_t(packet->raw->size) <= out_len) {
		memcpy(out, packet->raw->data, packet->raw->size);
	}
	return packet->raw->size;
}

extern "C" int32_t rg_packet_set(uint64_t id, const RgPacketInfo *info) noexcept {
	const auto packet = handles<Packet>().get(id);
	if (!packet) {
		return -1;
	}
	packet->raw->stream_index = info->stream;
	packet->raw->pts = info->pts;
	packet->raw->dts = info->dts;
	packet->raw->duration = info->duration;
	packet->raw->pos = -1;
	return 0;
}

extern "C" void rg_packet_free(uint64_t id) noexcept {
	handles<Packet>().take(id);
}
