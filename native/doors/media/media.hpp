// Shared by the files of this door. The helpers follow Telegram/SourceFiles/ffmpeg/ffmpeg_utility.cpp.
#pragma once

#include "../common/handles.hpp"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/channel_layout.h>
#include <libavutil/opt.h>
#include <libswresample/swresample.h>
#include <libswscale/swscale.h>
}

#include <atomic>
#include <condition_variable>
#include <string>
#include <vector>

namespace rg {

constexpr auto kBlockSize = 4096;
constexpr auto kAlign = 64; // kAlignImageBy

// ---- where bytes come from

class Source {
public:
	virtual ~Source() = default;
	virtual int64_t size() const = 0;
	// Bytes read, 0 at the end, or an AVERROR.
	virtual int read(int64_t offset, uint8_t *out, int size) = 0;
	virtual bool seekable() const { return true; }
	virtual bool seeksPastEnd() const { return false; }
	// From any thread: what is being read ends with an error, and so does all that comes later.
	virtual void stop() { _stopped = true; }
	bool stopped() const { return _stopped; }

private:
	std::atomic<bool> _stopped = false;
};

struct Cursor {
	std::shared_ptr<Source> source;
	int64_t offset = 0;
	bool plain = false;

	// A file made by a stranger can send a demuxer around in a circle. An honest one gives each of its bytes once or a few times, so
	// whoever goes far beyond that gets an error, now and for ever.
	int64_t searched = 0; // Bytes that were read since the last packet, and a block for each jump.
	int64_t jumps = 0; // Since the last packet.
	int64_t given = 0; // In packets since the last seek.
	bool lost = false;
	bool spend(int64_t &sum, int64_t amount);
	bool ended() const { return lost || source->stopped(); }

	static int Read(void *opaque, uint8_t *out, int size);
	static int64_t Seek(void *opaque, int64_t offset, int whence);
};

// ---- objects behind the handles

struct Input {
	~Input();
	Cursor cursor;
	AVIOContext *io = nullptr;
	AVFormatContext *format = nullptr;
	std::mutex mutex;
};

struct Packet {
	Packet() : raw(av_packet_alloc()) {}
	~Packet() { av_packet_free(&raw); }
	AVPacket *raw = nullptr;
};

struct Frame {
	explicit Frame(AVFrame *raw = av_frame_alloc()) : raw(raw) {}
	~Frame() { av_frame_free(&raw); }
	AVFrame *raw = nullptr;
};

struct Decoder {
	~Decoder();
	AVCodecParameters *parameters = nullptr;
	AVCodecContext *context = nullptr;
	AVRational timeBase = {};
	int32_t threads = -1;
	int64_t maxArea = 0;
	bool softwareFallback = false;
	std::mutex mutex;
};

// Opens a source as MakeFormatPointer does, or, with `plain`, as the audio and clip loaders do.
// Nobody has asked for the stream info yet: three callers of the original never do.
std::shared_ptr<Input> OpenInput(std::shared_ptr<Source> source, bool plain, bool ignoreEditList, bool seekable, int32_t *code);
int Rotation(const AVStream *stream);
std::shared_ptr<Decoder> OpenDecoder(const AVStream *stream, bool hw, int32_t threads, int64_t maxArea, int32_t *code);

} // namespace rg
