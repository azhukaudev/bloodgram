// Sound ready for OpenAL: the loaders of Telegram/SourceFiles/media/audio, media_audio_ffmpeg_loader.cpp and
// media_child_ffmpeg_loader.cpp, function by function. They work on FFmpeg's structures from end to end.
#include "media.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <deque>

extern "C" {
#include <libavfilter/avfilter.h>
#include <libavfilter/buffersink.h>
#include <libavfilter/buffersrc.h>
}

namespace rg {
namespace {

// ReadError, with 0 for data.
enum class Read : int32_t { Data, Other, Retry, RetryNotQueued, Wait, EndOfFile };

// AL_FORMAT_*
constexpr auto kMono8 = 0x1100;
constexpr auto kMono16 = 0x1101;
constexpr auto kStereo8 = 0x1102;
constexpr auto kStereo16 = 0x1103;

bool EqualSpeeds(double a, double b) {
	return int(std::round(a * 10.)) == int(std::round(b * 10.));
}

void Unref(AVFrame *frame) {
	av_frame_free(&frame);
}
using FramePointer = std::unique_ptr<AVFrame, decltype(&Unref)>;

FramePointer MakeFrame(AVFrame *frame = av_frame_alloc()) {
	return FramePointer(frame, &Unref);
}

struct Queued {
	int64_t position = 0;
	int64_t samples = 0;
	FramePointer frame = MakeFrame(nullptr);
};

class Sound {
public:
	explicit Sound(int rate) : _dstRate(rate) {}
	~Sound() {
		avfilter_graph_free(&_graph);
		swr_free(&_swr);
	}

	bool openFile(std::shared_ptr<Input> input, int64_t positionMs, double speed);
	bool openChild(std::shared_ptr<Decoder> decoder, FramePointer first, int64_t durationMs, int64_t positionMs, double speed);

	Read read();
	void feed(std::shared_ptr<Packet> packet) { _packets.push_back(std::move(packet)); }
	void dropFramesTill(int64_t samples);
	int64_t startReadingQueued(double speed);

	int64_t duration() const { return _duration; }
	int64_t startedAt() const { return _startedAtSample; }
	int format() const { return _outputFormat; }
	int sampleSize() const { return _outputSampleSize; }
	bool eofReached() const { return _eofReached; }
	const uint8_t *data() const { return _data; }
	size_t size() const { return _size; }

	std::mutex mutex;

private:
	void initUsingContext(double speed);
	Read readFile();
	Read readChild();
	Read readFromReadyContext();
	Read readFromReadyFrame();
	Read readOrBufferForFilter(AVFrame *frame, int64_t samples);
	bool hasDesiredFormat(const AVFrame *frame) const;
	bool initResampleForFrame();
	bool ensureResampleSpace(int samples);
	void createSpeedFilter(double speed);
	Read give(const uint8_t *data, size_t size) {
		_data = data;
		_size = size;
		return Read::Data;
	}

	std::shared_ptr<Input> _input;
	std::shared_ptr<Decoder> _decoder;
	int _streamId = -1;

	FramePointer _first = MakeFrame(nullptr);
	std::deque<std::shared_ptr<Packet>> _packets;
	bool _eofReached = false;

	FramePointer _frame = MakeFrame();
	FramePointer _resampled = MakeFrame(nullptr);
	FramePointer _filtered = MakeFrame(nullptr);
	int _resampledCapacity = 0;
	bool _readTillEnd = false;

	int64_t _queuedSamples = 0;
	std::deque<Queued> _queue;
	int _queueIndex = -1;

	int _outputFormat = kStereo16;
	int _outputSampleSize = 4;
	int64_t _duration = 0;
	int64_t _startedAtSample = 0;

	SwrContext *_swr = nullptr;
	int _srcRate = 0;
	AVSampleFormat _srcFormat = AV_SAMPLE_FMT_NONE;
	const int _dstRate = 0;
	AVSampleFormat _dstFormat = AV_SAMPLE_FMT_S16;
	AVChannelLayout _srcLayout = AV_CHANNEL_LAYOUT_STEREO;
	AVChannelLayout _dstLayout = AV_CHANNEL_LAYOUT_STEREO;

	AVFilterGraph *_graph = nullptr;
	double _speed = 1.;
	AVFilterContext *_filterSrc = nullptr;
	AVFilterContext *_filterSink = nullptr;

	const uint8_t *_data = nullptr;
	size_t _size = 0;
};

bool Sound::openFile(std::shared_ptr<Input> input, int64_t positionMs, double speed) {
	_input = std::move(input);
	const auto format = _input->format;
	if (avformat_find_stream_info(format, nullptr) < 0) {
		return false;
	}
	const AVCodec *codec = nullptr; // Asked for, so that a stream without a decoder is not chosen.
	_streamId = av_find_best_stream(format, AVMEDIA_TYPE_AUDIO, -1, -1, &codec, 0);
	if (_streamId < 0) {
		return false;
	}
	const auto stream = format->streams[_streamId];
	const auto base = stream->time_base;
	_duration = (stream->duration != AV_NOPTS_VALUE)
		? (stream->duration * 1000 * base.num / base.den)
		: (format->duration * 1000 / AV_TIME_BASE);
	_startedAtSample = (positionMs * stream->codecpar->sample_rate) / 1000;
	auto code = int32_t();
	_decoder = OpenDecoder(stream, false, -1, 0, &code);
	if (!_decoder) {
		return false;
	}
	initUsingContext(speed);
	if (positionMs) {
		const auto timestamp = (positionMs * base.den) / (1000LL * base.num);
		if (av_seek_frame(format, _streamId, timestamp, AVSEEK_FLAG_ANY) < 0) {
			av_seek_frame(format, _streamId, timestamp, 0);
		}
	}
	return true;
}

bool Sound::openChild(std::shared_ptr<Decoder> decoder, FramePointer first, int64_t durationMs, int64_t positionMs, double speed) {
	_decoder = std::move(decoder);
	_first = std::move(first);
	_startedAtSample = (positionMs * _dstRate) / 1000;
	_duration = durationMs;
	initUsingContext(speed);
	return true;
}

void Sound::initUsingContext(double speed) {
	const auto context = _decoder->context;
	const AVChannelLayout mono = AV_CHANNEL_LAYOUT_MONO;
	const AVChannelLayout stereo = AV_CHANNEL_LAYOUT_STEREO;
	const auto keep = [&](int channels, int bytes, int format) {
		_dstFormat = _srcFormat;
		av_channel_layout_copy(&_dstLayout, &context->ch_layout);
		_outputSampleSize = channels * bytes;
		_outputFormat = format;
	};
	_srcFormat = context->sample_fmt;
	if (!av_channel_layout_compare(&context->ch_layout, &mono)) {
		if (_srcFormat == AV_SAMPLE_FMT_U8 || _srcFormat == AV_SAMPLE_FMT_U8P) {
			keep(1, 1, kMono8);
		} else if (_srcFormat == AV_SAMPLE_FMT_S16 || _srcFormat == AV_SAMPLE_FMT_S16P) {
			keep(1, 2, kMono16);
		}
	} else if (!av_channel_layout_compare(&context->ch_layout, &stereo)) {
		if (_srcFormat == AV_SAMPLE_FMT_U8) {
			keep(2, 1, kStereo8);
		} else if (_srcFormat == AV_SAMPLE_FMT_S16) {
			keep(2, 2, kStereo16);
		}
	}
	createSpeedFilter(speed);
}

Read Sound::read() {
	return _input ? readFile() : readChild();
}

Read Sound::readFile() {
	if (_readTillEnd) {
		return Read::EndOfFile;
	}
	const auto result = readFromReadyContext();
	if (result != Read::Wait) {
		if (result == Read::EndOfFile) {
			_readTillEnd = true;
		}
		return result;
	}
	const auto packet = Packet();
	const auto context = _decoder->context;
	const auto code = av_read_frame(_input->format, packet.raw);
	if (code < 0) {
		return (code == AVERROR_EOF && avcodec_send_packet(context, nullptr) >= 0) ? Read::Retry : Read::Other;
	}
	if (packet.raw->stream_index == _streamId && avcodec_send_packet(context, packet.raw) < 0) {
		// Invalid data too: a voice message is known that crashes swr_convert() when such a packet is skipped.
		return Read::Other;
	}
	return Read::Retry;
}

Read Sound::readChild() {
	if (_readTillEnd) {
		return Read::EndOfFile;
	}
	if (_first) {
		_frame = std::move(_first);
		_first = MakeFrame(nullptr);
		return readFromReadyFrame();
	}
	const auto result = readFromReadyContext();
	if (result != Read::Wait) {
		return result;
	}
	if (_packets.empty()) {
		if (!_eofReached) {
			return Read::Wait;
		}
		_readTillEnd = true;
		return Read::EndOfFile;
	}
	const auto packet = std::move(_packets.front());
	_packets.pop_front();
	const auto context = _decoder->context;
	_eofReached = !packet || !packet->raw->data;
	if (_eofReached) {
		avcodec_send_packet(context, nullptr);
		return Read::Retry;
	}
	const auto code = avcodec_send_packet(context, packet->raw);
	return (code >= 0 || code == AVERROR_INVALIDDATA) ? Read::Retry : Read::Other;
}

Read Sound::readFromReadyContext() {
	if (_graph) {
		av_frame_unref(_filtered.get());
		const auto code = av_buffersink_get_frame(_filterSink, _filtered.get());
		if (code >= 0) {
			return _filtered->nb_samples
				? give(_filtered->extended_data[0], size_t(_filtered->nb_samples) * _outputSampleSize)
				: Read::Retry;
		} else if (code == AVERROR_EOF) {
			return Read::EndOfFile;
		} else if (code != AVERROR(EAGAIN)) {
			return Read::Other;
		}
	}
	auto finished = false;
	if (_queueIndex == int(_queue.size())) {
		_queueIndex = -1;
		return Read::RetryNotQueued;
	} else if (_queueIndex >= 0) {
		const auto &queued = _queue[_queueIndex++];
		if (queued.frame) {
			return readOrBufferForFilter(queued.frame.get(), queued.samples);
		}
		finished = true;
	}
	const auto code = finished ? AVERROR_EOF : avcodec_receive_frame(_decoder->context, _frame.get());
	if (code >= 0) {
		return readFromReadyFrame();
	} else if (code == AVERROR_EOF) {
		if (_queueIndex < 0) {
			_queue.push_back({ .position = _startedAtSample + _queuedSamples });
		}
		return !_graph
			? Read::EndOfFile
			: (av_buffersrc_add_frame(_filterSrc, nullptr) >= 0)
			? Read::Retry
			: Read::Other;
	}
	return (code == AVERROR(EAGAIN)) ? Read::Wait : Read::Other;
}

bool Sound::hasDesiredFormat(const AVFrame *frame) const {
	return (frame->format == _dstFormat)
		&& (frame->sample_rate == _dstRate)
		&& !av_channel_layout_compare(&frame->ch_layout, &_dstLayout);
}

bool Sound::initResampleForFrame() {
	if (!_frame->ch_layout.nb_channels || _frame->format == -1) {
		return false;
	} else if (_swr) {
		if (_frame->format == _srcFormat
			&& _frame->sample_rate == _srcRate
			&& !av_channel_layout_compare(&_frame->ch_layout, &_srcLayout)) {
			return true;
		}
		swr_close(_swr);
	}
	_srcFormat = AVSampleFormat(_frame->format);
	av_channel_layout_copy(&_srcLayout, &_frame->ch_layout);
	_srcRate = _frame->sample_rate;
	if (swr_alloc_set_opts2(&_swr, &_dstLayout, _dstFormat, _dstRate, &_srcLayout, _srcFormat, _srcRate, 0, nullptr) < 0
		|| !_swr
		|| swr_init(_swr) < 0) {
		return false;
	}
	_resampled = MakeFrame(nullptr);
	_resampledCapacity = 0;
	return true;
}

bool Sound::ensureResampleSpace(int samples) {
	if (!_resampled) {
		_resampled = MakeFrame();
	} else if (_resampledCapacity < samples || !av_frame_is_writable(_resampled.get())) {
		av_frame_unref(_resampled.get());
	} else {
		return true;
	}
	const auto allocate = std::max(samples, int(av_rescale_rnd(kBlockSize / _outputSampleSize, _dstRate, _srcRate, AV_ROUND_UP)));
	_resampled->sample_rate = _dstRate;
	_resampled->format = _dstFormat;
	av_channel_layout_copy(&_resampled->ch_layout, &_dstLayout);
	_resampled->nb_samples = allocate;
	if (av_frame_get_buffer(_resampled.get(), 0) < 0) {
		return false;
	}
	_resampledCapacity = allocate;
	return true;
}

Read Sound::readFromReadyFrame() {
	const auto raw = _frame.get();
	if (hasDesiredFormat(raw)) {
		return raw->nb_samples ? readOrBufferForFilter(raw, raw->nb_samples) : Read::Retry;
	} else if (!initResampleForFrame()) {
		return Read::Other;
	}
	const auto most = int(av_rescale_rnd(swr_get_delay(_swr, _srcRate) + raw->nb_samples, _dstRate, _srcRate, AV_ROUND_UP));
	if (!ensureResampleSpace(most)) {
		return Read::Other;
	}
	const auto samples = swr_convert(_swr, _resampled->extended_data, most,
		const_cast<const uint8_t**>(raw->extended_data), raw->nb_samples);
	return (samples < 0) ? Read::Other : !samples ? Read::Retry : readOrBufferForFilter(_resampled.get(), samples);
}

Read Sound::readOrBufferForFilter(AVFrame *frame, int64_t samples) {
	if (_queueIndex < 0) {
		_queue.push_back({
			.position = _startedAtSample + _queuedSamples,
			.samples = samples,
			.frame = MakeFrame(av_frame_clone(frame)),
		});
		_queuedSamples += samples;
	}
	if (!_graph) {
		return give(frame->extended_data[0], size_t(samples) * _outputSampleSize);
	}
	const auto was = frame->nb_samples;
	frame->nb_samples = int(samples);
	const auto code = av_buffersrc_add_frame_flags(_filterSrc, frame, AV_BUFFERSRC_FLAG_KEEP_REF);
	frame->nb_samples = was;
	return (code < 0) ? Read::Other : Read::Retry;
}

void Sound::dropFramesTill(int64_t samples) {
	const auto after = std::find_if(_queue.begin(), _queue.end(), [&](const Queued &queued) {
		return queued.position > samples;
	});
	if (after == _queue.begin()) {
		return;
	}
	const auto erasing = int(after - _queue.begin()) - 1;
	if (erasing > 0) {
		if (_queueIndex >= 0) {
			_queueIndex = std::max(_queueIndex - erasing, 0); // The original asserts that it fits.
		}
		_queue.erase(_queue.begin(), _queue.begin() + erasing);
	}
}

int64_t Sound::startReadingQueued(double speed) {
	speed = std::clamp(speed, 0.5, 2.5); // kSpeedMin, kSpeedMax
	if (!EqualSpeeds(_speed, speed)) {
		avfilter_graph_free(&_graph);
		createSpeedFilter(speed);
		if (!_graph) {
			_filtered = MakeFrame(nullptr);
			_speed = 1.;
		}
	}
	if (_queue.empty()) {
		_queueIndex = -1;
		return -1;
	}
	_queueIndex = 0;
	_readTillEnd = false; // The original forgets it, and the sound ends when the speed changes in its last two seconds.
	return _queue.front().position;
}

void Sound::createSpeedFilter(double speed) {
	if (EqualSpeeds(speed, 1.)) {
		return;
	}
	const auto abuffer = avfilter_get_by_name("abuffer");
	const auto abuffersink = avfilter_get_by_name("abuffersink");
	const auto atempo = avfilter_get_by_name("atempo");
	auto graph = (abuffer && abuffersink && atempo) ? avfilter_graph_alloc() : nullptr;
	if (!graph) {
		return;
	}
	_filterSrc = avfilter_graph_alloc_filter(graph, abuffer, "src");
	const auto tempo = avfilter_graph_alloc_filter(graph, atempo, "atempo");
	_filterSink = avfilter_graph_alloc_filter(graph, abuffersink, "sink");
	if (_filterSrc && tempo && _filterSink) {
		char layout[64] = { 0 };
		av_channel_layout_describe(&_dstLayout, layout, sizeof(layout));
		av_opt_set(_filterSrc, "channel_layout", layout, AV_OPT_SEARCH_CHILDREN);
		av_opt_set_sample_fmt(_filterSrc, "sample_fmt", _dstFormat, AV_OPT_SEARCH_CHILDREN);
		av_opt_set_q(_filterSrc, "time_base", AVRational{ 1, _dstRate }, AV_OPT_SEARCH_CHILDREN);
		av_opt_set_int(_filterSrc, "sample_rate", _dstRate, AV_OPT_SEARCH_CHILDREN);
		av_opt_set_double(tempo, "tempo", speed, AV_OPT_SEARCH_CHILDREN);
		if (avfilter_init_str(_filterSrc, nullptr) >= 0
			&& avfilter_init_str(tempo, nullptr) >= 0
			&& avfilter_init_str(_filterSink, nullptr) >= 0
			&& avfilter_link(_filterSrc, 0, tempo, 0) >= 0
			&& avfilter_link(tempo, 0, _filterSink, 0) >= 0
			&& avfilter_graph_config(graph, nullptr) >= 0) {
			_graph = std::exchange(graph, nullptr);
			_filtered = MakeFrame();
			_speed = speed;
		}
	}
	avfilter_graph_free(&graph);
}

} // namespace
} // namespace rg

using namespace rg;

struct RgSoundInfo {
	int64_t duration;
	int64_t started_at;
	int32_t format;
	int32_t sample_size;
};

static uint64_t Add(const std::shared_ptr<Sound> &sound, RgSoundInfo *info) {
	*info = { sound->duration(), sound->startedAt(), sound->format(), sound->sampleSize() };
	return handles<Sound>().add(sound);
}

// Plays a file or bytes. FFMpegLoader.
extern "C" uint64_t rg_sound_open(uint64_t source_id, int32_t rate, int64_t position_ms, double speed, RgSoundInfo *info) noexcept {
	return guarded(uint64_t(), [&]() -> uint64_t {
		auto source = handles<Source>().get(source_id);
		if (!source || rate <= 0) {
			return 0;
		}
		auto code = int32_t();
		auto input = OpenInput(std::move(source), true, false, true, &code);
		const auto sound = std::make_shared<Sound>(rate);
		return (input && sound->openFile(std::move(input), position_ms, speed)) ? Add(sound, info) : 0;
	});
}

// Goes on after a decoder and its first frame. Both handles end here. ChildFFMpegLoader.
extern "C" uint64_t rg_sound_child(uint64_t decoder_id, uint64_t frame_id, int32_t rate, int64_t duration_ms, int64_t position_ms, double speed, RgSoundInfo *info) noexcept {
	return guarded(uint64_t(), [&]() -> uint64_t {
		auto decoder = handles<Decoder>().take(decoder_id);
		const auto frame = handles<Frame>().take(frame_id);
		if (!decoder || rate <= 0) {
			return 0;
		}
		const auto sound = std::make_shared<Sound>(rate);
		auto first = MakeFrame(frame ? av_frame_clone(frame->raw) : nullptr);
		return sound->openChild(std::move(decoder), std::move(first), duration_ms, position_ms, speed) ? Add(sound, info) : 0;
	});
}

// Runs `body(sound)` for a live sound.
template <typename Result, typename Body>
static Result WithSound(uint64_t id, Result failed, Body &&body) noexcept {
	return guarded(failed, [&]() -> Result {
		const auto sound = handles<Sound>().get(id);
		if (!sound) {
			return failed;
		}
		const auto lock = std::lock_guard(sound->mutex);
		return body(*sound);
	});
}

// The packet's handle ends here. 0 is the end of the stream.
extern "C" int32_t rg_sound_feed(uint64_t id, uint64_t packet_id) noexcept {
	return WithSound(id, int32_t(-1), [&](Sound &sound) {
		auto packet = handles<Packet>().take(packet_id);
		if (packet_id && !packet) {
			return -1;
		}
		sound.feed(std::move(packet));
		return 0;
	});
}

extern "C" int32_t rg_sound_read(uint64_t id, uint64_t *size) noexcept {
	return WithSound(id, int32_t(Read::Other), [&](Sound &sound) {
		const auto result = sound.read();
		*size = (result == Read::Data) ? sound.size() : 0;
		return int32_t(result);
	});
}

// The samples of the last read. Call it before the next one.
extern "C" int32_t rg_sound_take(uint64_t id, uint8_t *out, size_t out_len) noexcept {
	return WithSound(id, int32_t(-1), [&](Sound &sound) {
		if (out_len != sound.size()) {
			return -1;
		}
		memcpy(out, sound.data(), out_len);
		return 0;
	});
}

extern "C" int32_t rg_sound_eof_reached(uint64_t id) noexcept {
	return WithSound(id, int32_t(), [](Sound &sound) { return sound.eofReached() ? 1 : 0; });
}

extern "C" void rg_sound_drop_till(uint64_t id, int64_t samples) noexcept {
	WithSound(id, 0, [&](Sound &sound) {
		sound.dropFramesTill(samples);
		return 0;
	});
}

extern "C" int64_t rg_sound_restart(uint64_t id, double speed) noexcept {
	return WithSound(id, int64_t(-1), [&](Sound &sound) { return sound.startReadingQueued(speed); });
}

extern "C" void rg_sound_free(uint64_t id) noexcept {
	handles<Sound>().take(id);
}
