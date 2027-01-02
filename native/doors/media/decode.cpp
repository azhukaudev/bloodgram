// Decoders and frames.
#include "media.hpp"
#include "../common/pool.hpp"

#include <cstring>

extern "C" {
#include <libavutil/hwcontext.h>
#include <libavutil/imgutils.h>
#include <libavutil/pixdesc.h>
}

namespace rg {
namespace {

constexpr auto kHwFormat = AV_PIX_FMT_VIDEOTOOLBOX;

bool HasHwConfig(const AVCodec *codec) {
	for (auto i = 0;; ++i) {
		const auto config = avcodec_get_hw_config(codec, i);
		if (!config) {
			return false;
		} else if ((config->methods & AV_CODEC_HW_CONFIG_METHOD_HW_DEVICE_CTX) && config->pix_fmt == kHwFormat) {
			return true;
		}
	}
}

bool InitHw(AVCodecContext *context) {
	const auto parent = static_cast<AVCodecContext*>(context->opaque);
	auto device = static_cast<AVBufferRef*>(nullptr);
	if (av_hwdevice_ctx_create(&device, AV_HWDEVICE_TYPE_VIDEOTOOLBOX, nullptr, nullptr, 0) < 0 || !device) {
		return false;
	}
	if (parent->hw_device_ctx) {
		av_buffer_unref(&parent->hw_device_ctx);
	}
	parent->hw_device_ctx = av_buffer_ref(device);
	av_buffer_unref(&device);
	context->hw_device_ctx = parent->hw_device_ctx;
	return true;
}

AVPixelFormat GetHwFormat(AVCodecContext *context, const AVPixelFormat *formats) {
	auto last = AV_PIX_FMT_NONE;
	auto has = false;
	for (auto p = formats; *p != AV_PIX_FMT_NONE; ++p) {
		has = has || (*p == kHwFormat);
		last = *p;
	}
	return (has && InitHw(context)) ? kHwFormat : last;
}

const AVCodec *FindDecoder(AVCodecID id, bool preferHw) {
	// Only libvpx-vp9 gives the alpha channel.
	if (id == AV_CODEC_ID_VP9) {
		return avcodec_find_decoder_by_name("libvpx-vp9");
	} else if (preferHw) {
		auto opaque = static_cast<void*>(nullptr);
		while (const auto codec = av_codec_iterate(&opaque)) {
			if (codec->id == id && av_codec_is_decoder(codec) && HasHwConfig(codec)) {
				return codec;
			}
		}
	}
	return avcodec_find_decoder(id);
}

// MakeCodecPointer.
AVCodecContext *MakeCodec(const Decoder &from, bool hw, int32_t *code) {
	auto context = avcodec_alloc_context3(nullptr);
	if (!context) {
		*code = AVERROR(ENOMEM);
		return nullptr;
	}
	if ((*code = avcodec_parameters_to_context(context, from.parameters)) < 0) {
		avcodec_free_context(&context);
		return nullptr;
	}
	context->pkt_timebase = from.timeBase;
	if (from.maxArea > 0 && context->codec_type == AVMEDIA_TYPE_VIDEO) {
		context->max_pixels = from.maxArea + from.maxArea / 32 + 64 * 1024; // MaxPixelsForAreaLimit
	}
	if (from.threads >= 0) {
		av_opt_set_int(context, "threads", from.threads, 0);
	}
	const auto codec = FindDecoder(context->codec_id, hw);
	if (!codec) {
		*code = AVERROR_DECODER_NOT_FOUND;
		avcodec_free_context(&context);
		return nullptr;
	}
	const auto software = hw ? FindDecoder(context->codec_id, false) : codec;
	if (hw) {
		context->get_format = GetHwFormat;
		context->opaque = context;
	}
	if ((*code = avcodec_open2(context, codec, nullptr)) < 0) {
		avcodec_free_context(&context);
		return (software && software != codec) ? MakeCodec(from, false, code) : nullptr;
	}
	*code = 0;
	return context;
}

} // namespace

Decoder::~Decoder() {
	avcodec_free_context(&context);
	avcodec_parameters_free(&parameters);
}

std::shared_ptr<Decoder> OpenDecoder(const AVStream *stream, bool hw, int32_t threads, int64_t maxArea, int32_t *code) {
	const auto result = std::make_shared<Decoder>();
	result->parameters = avcodec_parameters_alloc();
	*code = result->parameters ? avcodec_parameters_copy(result->parameters, stream->codecpar) : AVERROR(ENOMEM);
	if (*code < 0) {
		return nullptr;
	}
	result->timeBase = stream->time_base;
	result->threads = threads;
	result->maxArea = maxArea;
	result->context = MakeCodec(*result, hw, code);
	if (!result->context) {
		return nullptr;
	}
	result->softwareFallback = (result->context->codec != FindDecoder(result->context->codec_id, false));
	return result;
}

} // namespace rg

using namespace rg;

// The app writes these numbers down in pkg/native/media/media.blood.
static_assert(AV_PIX_FMT_YUV420P == 0 && AV_PIX_FMT_NV12 == 23 && AV_PIX_FMT_BGRA == 28 && AV_PIX_FMT_YUVA420P == 33);
static_assert(AV_PIX_FMT_YUVJ420P == 12 && AV_PIX_FMT_VIDEOTOOLBOX == 157 && AV_PIX_FMT_BGR0 == 121);
static_assert(AV_SAMPLE_FMT_U8 == 0 && AV_SAMPLE_FMT_S16 == 1 && AV_SAMPLE_FMT_U8P == 5 && AV_SAMPLE_FMT_S16P == 6 && AV_SAMPLE_FMT_FLTP == 8);
static_assert(AV_CODEC_ID_H264 == 27 && AV_CODEC_ID_VP9 == 167 && AV_CODEC_ID_HEVC == 173 && AV_CODEC_ID_AV1 == 225);
static_assert(AV_CODEC_ID_AAC == 86018 && AV_CODEC_ID_MP3 == 86017 && AV_CODEC_ID_OPUS == 86076);
static_assert(AVERROR_EOF == -541478725 && AVERROR_INVALIDDATA == -1094995529 && AVERROR_EXTERNAL == -542398533 && AVERROR(EAGAIN) == -35);

struct RgDecoderOptions {
	int32_t hw;
	int32_t threads;
	int64_t max_area;
};

struct RgDecoderInfo {
	int32_t codec;
	int32_t pixel_format;
	int32_t sample_format;
	int32_t rate;
	int32_t channels;
	int32_t software_fallback;
};

struct RgFrameInfo {
	int32_t width;
	int32_t height;
	int32_t format;
	int32_t samples;
	int32_t rate;
	int32_t channels;
	int32_t hw;
	int32_t key;
	int64_t pts;
	int64_t best_effort;
	int64_t packet_dts;
	int64_t duration;
};

static RgFrameInfo Info(const AVFrame *frame) {
	return {
		.width = frame->width,
		.height = frame->height,
		.format = frame->format,
		.samples = frame->nb_samples,
		.rate = frame->sample_rate,
		.channels = frame->ch_layout.nb_channels,
		.hw = frame->hw_frames_ctx ? 1 : 0,
		.key = (frame->flags & AV_FRAME_FLAG_KEY) ? 1 : 0,
		.pts = frame->pts,
		.best_effort = frame->best_effort_timestamp,
		.packet_dts = frame->pkt_dts,
		.duration = frame->duration,
	};
}

extern "C" uint64_t rg_decoder_new(uint64_t input_id, int32_t index, const RgDecoderOptions *options, RgDecoderInfo *info, int32_t *code) noexcept {
	const auto pool = AutoreleasePool();
	*code = AVERROR(EINVAL);
	return guarded(uint64_t(), [&]() -> uint64_t {
		const auto input = handles<Input>().get(input_id);
		if (!input) {
			return 0;
		}
		const auto lock = std::lock_guard(input->mutex);
		if (index < 0 || uint32_t(index) >= input->format->nb_streams) {
			return 0;
		}
		const auto result = OpenDecoder(input->format->streams[index], options->hw, options->threads, options->max_area, code);
		if (!result) {
			return 0;
		}
		const auto context = result->context;
		*info = {
			.codec = context->codec_id,
			.pixel_format = context->pix_fmt,
			.sample_format = context->sample_fmt,
			.rate = context->sample_rate,
			.channels = context->ch_layout.nb_channels,
			.software_fallback = result->softwareFallback ? 1 : 0,
		};
		return handles<Decoder>().add(result);
	});
}

// Sends a packet, or with 0 the end of the stream. The packet stays with the caller.
extern "C" int32_t rg_decoder_send(uint64_t id, uint64_t packet_id) noexcept {
	const auto pool = AutoreleasePool();
	return guarded(int32_t(AVERROR_EXTERNAL), [&]() -> int32_t {
		const auto decoder = handles<Decoder>().get(id);
		const auto packet = handles<Packet>().get(packet_id);
		if (!decoder || (packet_id && !packet)) {
			return AVERROR(EINVAL);
		}
		const auto lock = std::lock_guard(decoder->mutex);
		const auto native = (packet && packet->raw->data) ? packet->raw : nullptr;
		auto result = avcodec_send_packet(decoder->context, native);
		if (result == AVERROR(ENOSYS) && decoder->softwareFallback) {
			// A hardware-only decoder that got no hardware. As in ProcessPacket.
			decoder->softwareFallback = false;
			auto code = int32_t();
			if (const auto context = MakeCodec(*decoder, false, &code)) {
				avcodec_free_context(&decoder->context);
				decoder->context = context;
				result = avcodec_send_packet(context, native);
			}
		}
		return result;
	});
}

extern "C" uint64_t rg_decoder_receive(uint64_t id, RgFrameInfo *info, int32_t *code) noexcept {
	const auto pool = AutoreleasePool();
	*code = AVERROR(EINVAL);
	return guarded(uint64_t(), [&]() -> uint64_t {
		const auto decoder = handles<Decoder>().get(id);
		if (!decoder) {
			return 0;
		}
		const auto frame = std::make_shared<Frame>();
		const auto lock = std::lock_guard(decoder->mutex);
		*code = avcodec_receive_frame(decoder->context, frame->raw);
		if (*code < 0) {
			return 0;
		}
		*info = Info(frame->raw);
		return handles<Frame>().add(frame);
	});
}

extern "C" void rg_decoder_flush(uint64_t id) noexcept {
	const auto pool = AutoreleasePool();
	if (const auto decoder = handles<Decoder>().get(id)) {
		const auto lock = std::lock_guard(decoder->mutex);
		avcodec_flush_buffers(decoder->context);
	}
}

extern "C" void rg_decoder_free(uint64_t id) noexcept {
	const auto pool = AutoreleasePool();
	handles<Decoder>().take(id);
}

// ---- frames

// Bytes of a row and the number of rows of a plane, 0 for no such plane.
static size_t PlaneRow(const AVFrame *frame, int plane, size_t *rows) {
	*rows = 0;
	if (plane < 0 || !frame->extended_data) {
		return 0;
	}
	if (frame->nb_samples > 0) {
		const auto format = AVSampleFormat(frame->format);
		const auto planar = av_sample_fmt_is_planar(format);
		const auto channels = frame->ch_layout.nb_channels;
		if (plane >= (planar ? channels : 1) || !frame->extended_data[plane]) {
			return 0;
		}
		*rows = 1;
		return size_t(frame->nb_samples) * av_get_bytes_per_sample(format) * (planar ? 1 : channels);
	}
	const auto description = av_pix_fmt_desc_get(AVPixelFormat(frame->format));
	if (!description || (description->flags & AV_PIX_FMT_FLAG_HWACCEL) || plane >= 4 || !frame->data[plane]) {
		return 0;
	}
	const auto bytes = av_image_get_linesize(AVPixelFormat(frame->format), frame->width, plane);
	if (bytes <= 0) {
		return 0;
	}
	*rows = size_t(AV_CEIL_RSHIFT(frame->height, (plane == 1 || plane == 2) ? description->log2_chroma_h : 0));
	return size_t(bytes);
}

extern "C" int32_t rg_frame_plane(uint64_t id, int32_t plane, uint64_t *row_bytes, uint64_t *rows) noexcept {
	const auto frame = handles<Frame>().get(id);
	if (!frame) {
		return -1;
	}
	auto count = size_t();
	*row_bytes = PlaneRow(frame->raw, plane, &count);
	*rows = count;
	return *row_bytes ? 0 : -1;
}

// Copies the visible part of a plane into rows of `stride` bytes.
extern "C" int32_t rg_frame_copy(uint64_t id, int32_t plane, uint64_t stride, uint8_t *out, size_t out_len) noexcept {
	const auto frame = handles<Frame>().get(id);
	if (!frame) {
		return -1;
	}
	auto rows = size_t();
	const auto bytes = PlaneRow(frame->raw, plane, &rows);
	if (!bytes || stride < bytes || out_len < bytes || (rows - 1) > (out_len - bytes) / stride) {
		return -1;
	}
	const auto from = frame->raw->extended_data[plane];
	const auto step = (frame->raw->nb_samples > 0) ? ptrdiff_t() : ptrdiff_t(frame->raw->linesize[plane]);
	if (stride == bytes && step == ptrdiff_t(bytes)) {
		memcpy(out, from, bytes * rows);
	} else {
		for (auto y = size_t(0); y != rows; ++y) {
			memcpy(out + y * stride, from + ptrdiff_t(y) * step, bytes);
		}
	}
	return 0;
}

// Brings a hardware frame into memory. TransferFrame.
extern "C" uint64_t rg_frame_transfer(uint64_t id, RgFrameInfo *info, int32_t *code) noexcept {
	const auto pool = AutoreleasePool();
	*code = AVERROR(EINVAL);
	return guarded(uint64_t(), [&]() -> uint64_t {
		const auto frame = handles<Frame>().get(id);
		if (!frame || !frame->raw->hw_frames_ctx) {
			return 0;
		}
		const auto result = std::make_shared<Frame>();
		*code = av_hwframe_transfer_data(result->raw, frame->raw, 0);
		if (*code < 0) {
			return 0;
		}
		*info = Info(result->raw);
		return handles<Frame>().add(result);
	});
}

// The CVPixelBufferRef of a VideoToolbox frame, for Metal. It lives as long as the frame.
extern "C" uint64_t rg_frame_pixel_buffer(uint64_t id) noexcept {
	const auto frame = handles<Frame>().get(id);
	return (frame && frame->raw->format == AV_PIX_FMT_VIDEOTOOLBOX) ? reinterpret_cast<uint64_t>(frame->raw->data[3]) : 0;
}

// A picture of packed 32-bit BGRA rows, to scale and encode.
extern "C" uint64_t rg_frame_picture(uint32_t width, uint32_t height, const uint32_t *pixels, size_t pixels_len, RgFrameInfo *info) noexcept {
	return guarded(uint64_t(), [&]() -> uint64_t {
		if (!width || !height || width > 16384 || height > 16384 || pixels_len != size_t(width) * height) {
			return 0;
		}
		const auto frame = std::make_shared<Frame>();
		frame->raw->width = int(width);
		frame->raw->height = int(height);
		frame->raw->format = AV_PIX_FMT_BGRA;
		if (av_frame_get_buffer(frame->raw, kAlign) < 0) {
			return 0;
		}
		for (auto y = size_t(0); y != height; ++y) {
			memcpy(frame->raw->data[0] + ptrdiff_t(y) * frame->raw->linesize[0], pixels + y * width, size_t(width) * 4);
		}
		*info = Info(frame->raw);
		return handles<Frame>().add(frame);
	});
}

// Sound to encode. Planar formats come one channel after the other.
extern "C" uint64_t rg_frame_sound(int32_t format, int32_t rate, int32_t channels, const uint8_t *data, size_t data_len, RgFrameInfo *info) noexcept {
	return guarded(uint64_t(), [&]() -> uint64_t {
		const auto sample = av_get_bytes_per_sample(AVSampleFormat(format));
		if (sample <= 0 || channels < 1 || channels > 8 || !data_len || data_len % (size_t(sample) * channels)) {
			return 0;
		}
		const auto frame = std::make_shared<Frame>();
		frame->raw->format = format;
		frame->raw->sample_rate = rate;
		frame->raw->nb_samples = int(data_len / (size_t(sample) * channels));
		av_channel_layout_default(&frame->raw->ch_layout, channels);
		if (av_frame_get_buffer(frame->raw, 0) < 0) {
			return 0;
		}
		auto rows = size_t();
		for (auto plane = 0; const auto bytes = PlaneRow(frame->raw, plane, &rows); ++plane) {
			memcpy(frame->raw->extended_data[plane], data + size_t(plane) * bytes, bytes);
		}
		*info = Info(frame->raw);
		return handles<Frame>().add(frame);
	});
}

extern "C" int32_t rg_frame_set_pts(uint64_t id, int64_t pts) noexcept {
	const auto frame = handles<Frame>().get(id);
	if (!frame) {
		return -1;
	}
	frame->raw->pts = pts;
	return 0;
}

extern "C" void rg_frame_free(uint64_t id) noexcept {
	handles<Frame>().take(id);
}

// ---- pictures: MakeSwscalePointer and sws_scale

namespace {

struct Scaler {
	~Scaler() { sws_freeContext(raw); }
	SwsContext *raw = nullptr;
	int32_t key[6] = {}; // Compared here because FFmpeg changes the flags it is asked for.
	std::mutex mutex;
};

} // namespace

extern "C" uint64_t rg_scaler_new() noexcept {
	return guarded(uint64_t(), [] { return handles<Scaler>().add(std::make_shared<Scaler>()); });
}

extern "C" uint64_t rg_scaler_run(uint64_t id, uint64_t frame_id, int32_t width, int32_t height, int32_t format, RgFrameInfo *info) noexcept {
	return guarded(uint64_t(), [&]() -> uint64_t {
		const auto scaler = handles<Scaler>().get(id);
		const auto frame = handles<Frame>().get(frame_id);
		if (!scaler || !frame || width <= 0 || height <= 0 || !frame->raw->data[0]) {
			return 0;
		}
		const auto from = frame->raw;
		if (from->width <= 0 || from->height <= 0 || from->format <= AV_PIX_FMT_NONE || from->format >= AV_PIX_FMT_NB) {
			return 0;
		}
		const auto lock = std::lock_guard(scaler->mutex);
		const int32_t key[6] = { from->width, from->height, from->format, width, height, format };
		if (!scaler->raw || memcmp(key, scaler->key, sizeof(key))) {
			scaler->raw = sws_getCachedContext(scaler->raw, from->width, from->height, AVPixelFormat(from->format),
				width, height, AVPixelFormat(format), 0, nullptr, nullptr, nullptr);
			if (!scaler->raw) {
				return 0;
			}
			memcpy(scaler->key, key, sizeof(key));
		}
		const auto result = std::make_shared<Frame>();
		const auto to = result->raw;
		to->width = width;
		to->height = height;
		to->format = format;
		to->pts = from->pts;
		if (av_frame_get_buffer(to, kAlign) < 0
			|| sws_scale(scaler->raw, from->data, from->linesize, 0, from->height, to->data, to->linesize) != height) {
			return 0;
		}
		*info = Info(to);
		return handles<Frame>().add(result);
	});
}

extern "C" void rg_scaler_free(uint64_t id) noexcept {
	handles<Scaler>().take(id);
}

// ---- sound: MakeSwresamplePointer and swr_convert

namespace {

struct Resampler {
	~Resampler() { swr_free(&raw); }
	SwrContext *raw = nullptr;
	int32_t format = 0;
	int32_t rate = 0; // 0: that of each frame
	int32_t channels = 0;
	int32_t key[4] = {}; // source format, rate, channels and the rate asked for
	std::mutex mutex;
};

} // namespace

// Rate 0 keeps the rate of the sound that comes in.
extern "C" uint64_t rg_resampler_new(int32_t format, int32_t rate, int32_t channels) noexcept {
	return guarded(uint64_t(), [&]() -> uint64_t {
		if (channels < 1 || channels > 8 || av_get_bytes_per_sample(AVSampleFormat(format)) <= 0) {
			return 0;
		}
		const auto result = std::make_shared<Resampler>();
		result->format = format;
		result->rate = rate;
		result->channels = channels;
		return handles<Resampler>().add(result);
	});
}

// Converts a frame, or with 0 what is left inside. No frame and code 0: nothing came out yet.
extern "C" uint64_t rg_resampler_run(uint64_t id, uint64_t frame_id, RgFrameInfo *info, int32_t *code) noexcept {
	*code = AVERROR(EINVAL);
	return guarded(uint64_t(), [&]() -> uint64_t {
		const auto resampler = handles<Resampler>().get(id);
		const auto frame = handles<Frame>().get(frame_id);
		if (!resampler || (frame_id && !frame)) {
			return 0;
		}
		const auto lock = std::lock_guard(resampler->mutex);
		if (frame) {
			const auto from = frame->raw;
			const auto rate = resampler->rate ? resampler->rate : from->sample_rate;
			const int32_t key[4] = { from->format, from->sample_rate, from->ch_layout.nb_channels, rate };
			if (!resampler->raw || memcmp(key, resampler->key, sizeof(key))) {
				swr_free(&resampler->raw);
				auto layout = AVChannelLayout();
				av_channel_layout_default(&layout, resampler->channels);
				*code = swr_alloc_set_opts2(&resampler->raw, &layout, AVSampleFormat(resampler->format), rate,
					&from->ch_layout, AVSampleFormat(from->format), from->sample_rate, 0, nullptr);
				if (*code < 0 || (*code = swr_init(resampler->raw)) < 0) {
					swr_free(&resampler->raw);
					return 0;
				}
				memcpy(resampler->key, key, sizeof(key));
			}
		}
		if (!resampler->raw) {
			*code = 0;
			return 0;
		}
		const auto count = frame ? frame->raw->nb_samples : 0;
		const auto upper = swr_get_out_samples(resampler->raw, count);
		if (upper <= 0) {
			*code = upper;
			return 0;
		}
		const auto result = std::make_shared<Frame>();
		const auto to = result->raw;
		to->format = resampler->format;
		to->sample_rate = resampler->key[3];
		to->nb_samples = upper;
		av_channel_layout_default(&to->ch_layout, resampler->channels);
		if ((*code = av_frame_get_buffer(to, 0)) < 0) {
			return 0;
		}
		*code = swr_convert(resampler->raw, to->extended_data, upper,
			frame ? const_cast<const uint8_t**>(frame->raw->extended_data) : nullptr, count);
		if (*code <= 0) {
			return 0;
		}
		to->nb_samples = *code;
		*code = 0;
		*info = Info(to);
		return handles<Frame>().add(result);
	});
}

extern "C" void rg_resampler_free(uint64_t id) noexcept {
	handles<Resampler>().take(id);
}
