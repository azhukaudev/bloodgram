// Encoders and the files they write.
#include "media.hpp"

#include <cstring>

namespace rg {
namespace {

struct Output {
	~Output() {
		if (format) {
			if (file) {
				avio_closep(&format->pb);
			}
			avformat_free_context(format);
		}
		if (io) {
			av_freep(&io->buffer);
			avio_context_free(&io);
		}
	}
	AVFormatContext *format = nullptr;
	AVIOContext *io = nullptr;
	bool file = false;
	std::vector<uint8_t> content;
	int64_t offset = 0;
	std::mutex mutex;

	static int Write(void *opaque, const uint8_t *data, int size) {
		const auto that = static_cast<Output*>(opaque);
		return guarded(int(AVERROR(ENOMEM)), [&] {
			if (size > 0) {
				if (that->offset + size > int64_t(that->content.size())) {
					that->content.resize(size_t(that->offset + size));
				}
				memcpy(that->content.data() + that->offset, data, size);
				that->offset += size;
			}
			return size;
		});
	}
	static int64_t Seek(void *opaque, int64_t offset, int whence) {
		const auto that = static_cast<Output*>(opaque);
		const auto size = int64_t(that->content.size());
		const auto to = (whence == SEEK_SET) ? offset : (whence == SEEK_CUR) ? (that->offset + offset) : (size + offset);
		if (whence == AVSEEK_SIZE) {
			return size;
		} else if ((whence != SEEK_SET && whence != SEEK_CUR && whence != SEEK_END) || to < 0 || to > size) {
			return -1;
		}
		return that->offset = to;
	}
};

struct Encoder {
	~Encoder() { avcodec_free_context(&context); }
	std::shared_ptr<Output> output;
	AVStream *stream = nullptr;
	AVCodecContext *context = nullptr;
	std::mutex mutex;
};

std::string String(const uint8_t *data, size_t size) {
	return std::string(reinterpret_cast<const char*>(data), size);
}

} // namespace
} // namespace rg

using namespace rg;

struct RgPacketInfo {
	int32_t stream;
	int32_t flags;
	int64_t pts;
	int64_t dts;
	int64_t duration;
	int64_t size;
};

struct RgEncoderOptions {
	int32_t width;
	int32_t height;
	int32_t pixel_format;
	int32_t gop;
	int32_t color[4]; // range, primaries, transfer, space
	int32_t sample_format;
	int32_t rate;
	int32_t channels;
	int32_t global_header; // set the flag if the container asks for it
	int32_t time_base[2]; // 0/0: FFmpeg's own
	int32_t frame_rate[2];
	int32_t stream_time_base[2]; // 0/0: leave it to the container
	int32_t stream_frame_rate[2];
	int64_t bit_rate;
};

struct RgEncoderInfo {
	int32_t stream;
	int32_t frame_size;
	int32_t variable_frame_size;
	int32_t time_base[2];
};

// Runs `body(output)` for a live output.
template <typename Result, typename Body>
static Result WithOutput(uint64_t id, Result failed, Body &&body) noexcept {
	return guarded(failed, [&]() -> Result {
		const auto output = handles<Output>().get(id);
		if (!output) {
			return failed;
		}
		const auto lock = std::lock_guard(output->mutex);
		return body(*output);
	});
}

// `format` is a muxer's name. Without a path the bytes stay in memory for rg_output_bytes.
extern "C" uint64_t rg_output_new(const uint8_t *format, size_t format_len, const uint8_t *path, size_t path_len, int32_t *code) noexcept {
	*code = AVERROR(EINVAL);
	return guarded(uint64_t(), [&]() -> uint64_t {
		const auto result = std::make_shared<Output>();
		const auto file = String(path, path_len);
		*code = avformat_alloc_output_context2(&result->format, nullptr, String(format, format_len).c_str(), file.empty() ? nullptr : file.c_str());
		if (*code < 0) {
			return 0;
		}
		if (!file.empty()) {
			result->file = true;
			if ((*code = avio_open(&result->format->pb, file.c_str(), AVIO_FLAG_WRITE)) < 0) {
				return 0;
			}
			return handles<Output>().add(result);
		}
		const auto buffer = static_cast<uint8_t*>(av_malloc(kBlockSize));
		result->io = buffer
			? avio_alloc_context(buffer, kBlockSize, 1, result.get(), nullptr, &Output::Write, &Output::Seek)
			: nullptr;
		if (!result->io) {
			av_free(buffer);
			*code = AVERROR(ENOMEM);
			return 0;
		}
		result->format->pb = result->io;
		result->format->flags |= AVFMT_FLAG_CUSTOM_IO;
		return handles<Output>().add(result);
	});
}

// Adds a stream that carries packets of an input as they are. Its index, or an AVERROR.
extern "C" int32_t rg_output_copy_stream(uint64_t id, uint64_t input_id, int32_t index) noexcept {
	return WithOutput(id, int32_t(AVERROR(EINVAL)), [&](Output &output) -> int32_t {
		const auto input = handles<Input>().get(input_id);
		if (!input) {
			return AVERROR(EINVAL);
		}
		const auto lock = std::lock_guard(input->mutex);
		if (index < 0 || uint32_t(index) >= input->format->nb_streams) {
			return AVERROR(EINVAL);
		}
		const auto from = input->format->streams[index];
		const auto to = avformat_new_stream(output.format, nullptr);
		if (!to) {
			return AVERROR(ENOMEM);
		}
		const auto code = avcodec_parameters_copy(to->codecpar, from->codecpar);
		if (code < 0) {
			return code;
		}
		to->codecpar->codec_tag = 0;
		to->time_base = from->time_base;
		return to->index;
	});
}

// Turns a stream as another one is turned. CopyDisplayMatrix.
extern "C" int32_t rg_output_copy_matrix(uint64_t id, int32_t stream, uint64_t input_id, int32_t index) noexcept {
	return WithOutput(id, int32_t(-1), [&](Output &output) -> int32_t {
		const auto input = handles<Input>().get(input_id);
		if (!input) {
			return -1;
		}
		const auto lock = std::lock_guard(input->mutex);
		if (index < 0 || uint32_t(index) >= input->format->nb_streams || stream < 0 || uint32_t(stream) >= output.format->nb_streams) {
			return -1;
		}
		const auto from = input->format->streams[index]->codecpar;
		const auto to = output.format->streams[stream]->codecpar;
		const auto matrix = av_packet_side_data_get(from->coded_side_data, from->nb_coded_side_data, AV_PKT_DATA_DISPLAYMATRIX);
		if (!matrix || !matrix->size) {
			return 0;
		}
		const auto copy = av_memdup(matrix->data, matrix->size);
		if (copy && !av_packet_side_data_add(&to->coded_side_data, &to->nb_coded_side_data, AV_PKT_DATA_DISPLAYMATRIX, copy, matrix->size, 0)) {
			av_free(copy);
		}
		return 0;
	});
}

// `options`: "movflags=+faststart:brand=mp42", or nothing.
extern "C" int32_t rg_output_header(uint64_t id, const uint8_t *options, size_t options_len) noexcept {
	return WithOutput(id, int32_t(AVERROR(EINVAL)), [&](Output &output) {
		auto parsed = static_cast<AVDictionary*>(nullptr);
		auto code = options_len ? av_dict_parse_string(&parsed, String(options, options_len).c_str(), "=", ":", 0) : 0;
		if (code >= 0) {
			code = avformat_write_header(output.format, &parsed);
		}
		av_dict_free(&parsed);
		return (code < 0) ? code : 0;
	});
}

extern "C" int32_t rg_output_time_base(uint64_t id, int32_t stream, int32_t *num, int32_t *den) noexcept {
	return WithOutput(id, int32_t(-1), [&](Output &output) {
		if (stream < 0 || uint32_t(stream) >= output.format->nb_streams) {
			return -1;
		}
		*num = output.format->streams[stream]->time_base.num;
		*den = output.format->streams[stream]->time_base.den;
		return 0;
	});
}

// The packet's handle ends here. Packet 0 flushes the container (av_write_frame only).
extern "C" int32_t rg_output_write(uint64_t id, uint64_t packet_id, int32_t interleaved) noexcept {
	return WithOutput(id, int32_t(AVERROR(EINVAL)), [&](Output &output) -> int32_t {
		const auto packet = handles<Packet>().take(packet_id);
		if (packet_id && !packet) {
			return AVERROR(EINVAL);
		}
		const auto raw = packet ? packet->raw : nullptr;
		const auto code = interleaved ? av_interleaved_write_frame(output.format, raw) : av_write_frame(output.format, raw);
		return (code < 0) ? code : 0;
	});
}

extern "C" int32_t rg_output_trailer(uint64_t id) noexcept {
	return WithOutput(id, int32_t(AVERROR(EINVAL)), [](Output &output) {
		auto code = av_write_trailer(output.format);
		if (output.file && code >= 0) {
			code = avio_closep(&output.format->pb);
		}
		return (code < 0) ? code : 0;
	});
}

extern "C" int64_t rg_output_bytes(uint64_t id, uint8_t *out, size_t out_len) noexcept {
	return WithOutput(id, int64_t(-1), [&](Output &output) {
		if (!output.content.empty() && output.content.size() <= out_len) {
			memcpy(out, output.content.data(), output.content.size());
		}
		return int64_t(output.content.size());
	});
}

extern "C" void rg_output_free(uint64_t id) noexcept {
	handles<Output>().take(id);
}

// Adds a stream with an encoder. `name` is the encoder's, `options` its private options: "crf=30:auto-alt-ref=0".
extern "C" uint64_t rg_encoder_new(uint64_t output_id, const uint8_t *name, size_t name_len, const uint8_t *options, size_t options_len,
		const RgEncoderOptions *setup, RgEncoderInfo *info, int32_t *code) noexcept {
	*code = AVERROR(EINVAL);
	return guarded(uint64_t(), [&]() -> uint64_t {
		const auto output = handles<Output>().get(output_id);
		if (!output) {
			return 0;
		}
		const auto lock = std::lock_guard(output->mutex);
		const auto codec = avcodec_find_encoder_by_name(String(name, name_len).c_str());
		if (!codec) {
			*code = AVERROR_ENCODER_NOT_FOUND;
			return 0;
		}
		const auto result = std::make_shared<Encoder>();
		result->output = output;
		result->stream = avformat_new_stream(output->format, codec);
		result->context = avcodec_alloc_context3(codec);
		if (!result->stream || !result->context) {
			*code = AVERROR(ENOMEM);
			return 0;
		}
		const auto context = result->context;
		const auto rational = [](const int32_t (&from)[2]) { return AVRational{ from[0], from[1] }; };
		if (codec->type == AVMEDIA_TYPE_VIDEO) {
			context->width = setup->width;
			context->height = setup->height;
			context->pix_fmt = AVPixelFormat(setup->pixel_format);
			context->framerate = rational(setup->frame_rate);
			if (setup->gop > 0) {
				context->gop_size = setup->gop;
			}
			context->color_range = AVColorRange(setup->color[0]);
			context->color_primaries = AVColorPrimaries(setup->color[1]);
			context->color_trc = AVColorTransferCharacteristic(setup->color[2]);
			context->colorspace = AVColorSpace(setup->color[3]);
		} else {
			context->sample_fmt = AVSampleFormat(setup->sample_format);
			context->sample_rate = setup->rate;
			av_channel_layout_default(&context->ch_layout, setup->channels);
		}
		if (setup->time_base[1]) {
			context->time_base = rational(setup->time_base);
		}
		if (setup->bit_rate >= 0) {
			context->bit_rate = setup->bit_rate;
		}
		if (setup->global_header && (output->format->oformat->flags & AVFMT_GLOBALHEADER)) {
			context->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
		}
		if (options_len && (*code = av_set_options_string(context->priv_data, String(options, options_len).c_str(), "=", ":")) < 0) {
			return 0;
		}
		if ((*code = avcodec_open2(context, codec, nullptr)) < 0
			|| (*code = avcodec_parameters_from_context(result->stream->codecpar, context)) < 0) {
			return 0;
		}
		if (setup->stream_time_base[1]) {
			result->stream->time_base = rational(setup->stream_time_base);
		}
		if (setup->stream_frame_rate[1]) {
			result->stream->avg_frame_rate = rational(setup->stream_frame_rate);
		}
		*code = 0;
		*info = {
			.stream = result->stream->index,
			.frame_size = context->frame_size,
			.variable_frame_size = (codec->capabilities & AV_CODEC_CAP_VARIABLE_FRAME_SIZE) ? 1 : 0,
			.time_base = { context->time_base.num, context->time_base.den },
		};
		return handles<Encoder>().add(result);
	});
}

// Sends a frame, or with 0 the end.
extern "C" int32_t rg_encoder_send(uint64_t id, uint64_t frame_id) noexcept {
	return guarded(int32_t(AVERROR_EXTERNAL), [&]() -> int32_t {
		const auto encoder = handles<Encoder>().get(id);
		const auto frame = handles<Frame>().get(frame_id);
		if (!encoder || (frame_id && !frame)) {
			return AVERROR(EINVAL);
		}
		const auto lock = std::lock_guard(encoder->mutex);
		return avcodec_send_frame(encoder->context, frame ? frame->raw : nullptr);
	});
}

// A packet of this encoder's stream, in the time base of the stream.
extern "C" uint64_t rg_encoder_receive(uint64_t id, RgPacketInfo *info, int32_t *code) noexcept {
	*code = AVERROR(EINVAL);
	return guarded(uint64_t(), [&]() -> uint64_t {
		const auto encoder = handles<Encoder>().get(id);
		if (!encoder) {
			return 0;
		}
		const auto packet = std::make_shared<Packet>();
		const auto lock = std::lock_guard(encoder->mutex);
		if ((*code = avcodec_receive_packet(encoder->context, packet->raw)) < 0) {
			return 0;
		}
		packet->raw->stream_index = encoder->stream->index;
		av_packet_rescale_ts(packet->raw, encoder->context->time_base, encoder->stream->time_base);
		const auto raw = packet->raw;
		*info = { raw->stream_index, raw->flags, raw->pts, raw->dts, raw->duration, raw->size };
		return handles<Packet>().add(packet);
	});
}

extern "C" void rg_encoder_free(uint64_t id) noexcept {
	handles<Encoder>().take(id);
}
