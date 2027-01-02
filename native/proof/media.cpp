// The media door's reference: the original's own objects, as the lab compiled them, on the same archives.
// ffmpeg_utility.cpp opens containers and codecs, the loaders of media/audio read the sound, and FFmpeg does the rest.
//   tools/original media/audio/media_audio_ffmpeg_loader.cpp,... native/proof/media.cpp install <where>
//   <where> probe|video|sound|write <list> <shard> <shards>
#include "media/audio/media_child_ffmpeg_loader.h"
#include "base/options.h"
#include "core/file_location.h"

extern "C" {
#include <libavutil/hwcontext.h>
#include <libavutil/imgutils.h>
#include <libavutil/pixdesc.h>
}

#include "proof.hpp"

#include <unistd.h>

using namespace FFmpeg;

// The loaders ask only for the name. The original's file also has bookmarks of the sandbox.
namespace Core {
FileLocation::FileLocation(const QString &name) : fname(name) {}
const QString &FileLocation::name() const { return fname; }
bool FileLocation::accessEnable() const { return true; }
void FileLocation::accessDisable() const {}
} // namespace Core

namespace {

struct Bytes {
	const std::string &data;
	int64_t at = 0;
	static int Read(void *opaque, uint8_t *out, int size) {
		const auto that = static_cast<Bytes*>(opaque);
		const auto count = std::min(int64_t(size), int64_t(that->data.size()) - that->at);
		if (count <= 0) return AVERROR_EOF;
		memcpy(out, that->data.data() + that->at, count);
		that->at += count;
		return int(count);
	}
	static int64_t Seek(void *opaque, int64_t offset, int whence) {
		const auto that = static_cast<Bytes*>(opaque);
		const auto size = int64_t(that->data.size());
		if (whence == AVSEEK_SIZE) return size;
		const auto to = (whence == SEEK_SET) ? offset : (whence == SEEK_CUR) ? that->at + offset : (whence == SEEK_END) ? size + offset : -1;
		return (to < 0 || to > size) ? -1 : (that->at = to);
	}
};

FormatPointer Open(Bytes &bytes, bool ignoreEditList = false, bool seekable = true, bool info = true) {
	auto result = MakeFormatPointer(&bytes, &Bytes::Read, nullptr, &Bytes::Seek, { .ignoreEditList = ignoreEditList, .seekable = seekable });
	if (result && info) avformat_find_stream_info(result.get(), nullptr);
	return result;
}

const char *S(const std::string &text) { return text.c_str(); }

// ---- probe

std::string Hex(const std::string &bytes) {
	auto sha = Sha();
	sha.add(bytes.data(), bytes.size());
	return sha.hex();
}

std::string Tag(AVDictionary *from, const char *key) {
	const auto tag = av_dict_get(from, key, nullptr, 0);
	return tag ? (Hex(tag->value) + "/" + std::to_string(strlen(tag->value))) : "none";
}

std::string Packets(AVFormatContext *format, int limit) {
	auto sha = Sha();
	auto count = 0;
	auto times = std::string();
	auto packet = av_packet_alloc();
	auto code = 0;
	while (count < limit && (code = av_read_frame(format, packet)) >= 0) {
		sha.add(packet->data, packet->size);
		const int64_t info[] = { packet->stream_index, packet->flags, packet->pts, packet->dts, packet->duration, packet->size };
		sha.add(info, sizeof(info));
		++count;
		av_packet_unref(packet);
	}
	av_packet_free(&packet);
	return std::to_string(count) + " packets, end " + std::to_string(code) + " " + sha.hex();
}

void Probe(const std::string &path) {
	const auto file = ReadFile(path);
	for (const auto mode : { 0, 1, 2, 3 }) {
		auto bytes = Bytes{ file };
		const auto format = Open(bytes, mode == 1, mode != 2, mode != 3);
		if (!format) {
			printf("%s mode %d refused\n", S(path), mode);
			continue;
		}
		printf("%s mode %d %s, %u streams, %lld\n", S(path), mode, format->iformat->name, format->nb_streams, (long long)format->duration);
		for (const auto key : { "title", "ARTIST", "album", "major_brand", "comment" }) {
			printf(" %s %s\n", key, S(Tag(format->metadata, key)));
		}
		for (auto i = 0u; i != format->nb_streams; ++i) {
			const auto s = format->streams[i];
			const auto p = s->codecpar;
			const auto first = avformat_index_get_entry(s, 0);
			const auto rate = av_guess_frame_rate(format.get(), s, nullptr);
			printf(" %u: %d %d %dx%d %d/%d %d, %d, %d %d, %d, %d %d %d %d, %d/%d %d/%d %d/%d, %lld %lld %lld %lld %s %s\n", i,
				p->codec_type, p->codec_id, p->width, p->height, p->sample_rate, p->ch_layout.nb_channels, p->format,
				(s->disposition & AV_DISPOSITION_ATTACHED_PIC) ? 1 : 0, p->initial_padding, p->video_delay,
				ReadRotationFromMetadata(s), p->color_range, p->color_primaries, p->color_trc, p->color_space,
				s->time_base.num, s->time_base.den, s->sample_aspect_ratio.num, s->sample_aspect_ratio.den, rate.num, rate.den,
				(long long)s->duration, (long long)s->start_time, (long long)p->bit_rate, (long long)(first ? first->timestamp : AV_NOPTS_VALUE),
				(first && (first->flags & AVINDEX_KEYFRAME)) ? "key" : "no", S(Tag(s->metadata, "alpha_mode")));
			if (s->attached_pic.size > 0) {
				printf(" picture %s\n", S(Hex(std::string((const char*)s->attached_pic.data, s->attached_pic.size))));
			}
		}
		printf(" best %d %d\n", std::max(-1, av_find_best_stream(format.get(), AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0)),
			std::max(-1, av_find_best_stream(format.get(), AVMEDIA_TYPE_AUDIO, -1, -1, nullptr, 0)));
		printf(" all: %s\n", S(Packets(format.get(), 1 << 30)));
		for (const auto part : { 0, 2, 1 }) {
			if (!format->nb_streams) break;
			const auto s = format->streams[0];
			const auto to = (s->duration > 0) ? (s->duration * part / 3) : 0;
			const auto code = av_seek_frame(format.get(), 0, to, part ? AVSEEK_FLAG_BACKWARD : 0);
			printf(" seek %d: %s\n", (code < 0) ? code : 0, S(Packets(format.get(), 5)));
		}
	}
}

// ---- video

struct Planes {
	Sha sha;
	void add(const AVFrame *frame) {
		const auto format = AVPixelFormat(frame->format);
		const auto description = av_pix_fmt_desc_get(format);
		for (auto plane = 0; plane != 4 && frame->data[plane]; ++plane) {
			const auto bytes = av_image_get_linesize(format, frame->width, plane);
			if (bytes <= 0) break;
			const auto rows = (plane == 1 || plane == 2) ? AV_CEIL_RSHIFT(frame->height, description->log2_chroma_h) : frame->height;
			for (auto y = 0; y != rows; ++y) sha.add(frame->data[plane] + ptrdiff_t(y) * frame->linesize[plane], bytes);
		}
	}
};

void Video(const std::string &path) {
	const auto file = ReadFile(path);
	// With more threads the original itself draws a damaged H.264 file differently every time.
	const auto damaged = path.find("damaged_") != std::string::npos || path.find("header_") != std::string::npos;
	base::options::lookup<int>(kOptionFFmpegThreadCount).set(damaged ? 1 : 0);
	for (const auto hw : { false, true }) {
		auto bytes = Bytes{ file };
		const auto format = Open(bytes);
		const auto index = format ? av_find_best_stream(format.get(), AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0) : -1;
		if (index < 0) {
			printf("%s no video\n", S(path));
			return;
		}
		const auto stream = format->streams[index];
		auto codec = MakeCodecPointer({ .parameters = stream->codecpar, .timeBase = stream->time_base, .hwAllowed = hw, .videoMaxArea = 1920 * 1088 });
		if (!codec) {
			printf("%s hw %d no decoder\n", S(path), hw);
			continue;
		}
		printf("%s hw %d %d %d\n", S(path), hw, codec->codec_id, codec->pix_fmt);
		auto planes = Planes();
		auto small = Planes();
		auto times = Sha();
		auto count = 0, cards = 0, errors = 0, last = 0;
		auto scaler = SwscalePointer();
		const auto receive = [&] {
			for (;;) {
				auto frame = MakeFramePointer();
				last = avcodec_receive_frame(codec.get(), frame.get());
				if (last < 0) return;
				if (frame->hw_frames_ctx) {
					++cards;
					auto memory = MakeFramePointer();
					last = av_hwframe_transfer_data(memory.get(), frame.get(), 0);
					if (last < 0) return;
					memory->pts = frame->pts;
					memory->best_effort_timestamp = frame->best_effort_timestamp;
					frame = std::move(memory);
				}
				if (!count) printf(" first %dx%d %d\n", frame->width, frame->height, frame->format);
				++count;
				planes.add(frame.get());
				const int64_t time[] = { frame->pts, frame->best_effort_timestamp, frame->width, frame->height, frame->format };
				times.add(time, sizeof(time));
				const auto size = (count % 7 == 3) ? QSize(97, 61) : QSize(frame->width, frame->height);
				scaler = MakeSwscalePointer(frame.get(), size, &scaler);
				auto to = MakeFramePointer();
				to->width = size.width();
				to->height = size.height();
				to->format = AV_PIX_FMT_BGRA;
				av_frame_get_buffer(to.get(), kAlignImageBy);
				sws_scale(scaler.get(), frame->data, frame->linesize, 0, frame->height, to->data, to->linesize);
				small.add(to.get());
			}
		};
		const auto send = [&](const AVPacket *packet) {
			auto code = avcodec_send_packet(codec.get(), packet);
			if (code == AVERROR(ENOSYS) && hw) {
				codec = MakeCodecPointer({ .parameters = stream->codecpar, .timeBase = stream->time_base, .videoMaxArea = 1920 * 1088 });
				code = avcodec_send_packet(codec.get(), packet);
			}
			if (code < 0) ++errors;
			receive();
		};
		const auto packet = av_packet_alloc();
		while (av_read_frame(format.get(), packet) >= 0) {
			if (packet->stream_index == index) send(packet);
			av_packet_unref(packet);
		}
		av_packet_free(&const_cast<AVPacket*&>(packet));
		send(nullptr);
		printf(" %d frames, %d from the card, %d errors, end %d, times %s\n planes %s\n scaled %s\n", count, cards, errors, last,
			S(times.hex()), S(planes.sha.hex()), S(small.sha.hex()));
	}
}

// ---- sound

using Loader = Media::AudioPlayerLoader;

struct Drained {
	std::string line;
	int64_t samples = 0;
	bool over = false;
};

Drained Drain(Loader &loader, int limit = 1 << 30) {
	auto sha = Sha();
	auto parts = 0;
	auto bytes = int64_t();
	auto path = Sha();
	auto end = 0;
	while (parts < limit) {
		const auto result = loader.readMore();
		if (const auto data = std::get_if<bytes::const_span>(&result)) {
			sha.add(data->data(), data->size());
			bytes += data->size();
			++parts;
			end = 0;
			path.add("d", 1);
			continue;
		}
		end = 1 + int(std::get<Loader::ReadError>(result));
		const auto letter = char('0' + end);
		path.add(&letter, 1);
		if (end != 2 && end != 3) break;
	}
	char text[256];
	snprintf(text, sizeof(text), "%d parts, %lld bytes, end %d, steps %.16s, %s", parts, (long long)bytes, end, S(path.hex()), S(sha.hex()));
	return { text, bytes / loader.sampleSize(), end == 5 };
}

// As the player does when its speed changes: forget what was heard, read the rest again at the new speed.
void Play(Loader &loader, int64_t position, double speed) {
	for (const auto next : { 1.7, 0.2, 1. }) {
		const auto part = Drain(loader, 6);
		printf("  %s\n", S(part.line));
		if (part.over) return; // It reads nothing any more, and the original asserts if it is asked to forget more.
		loader.dropFramesTill(position + int64_t(double(part.samples) * speed));
		position = loader.startReadingQueuedFrames(next);
		speed = std::clamp(next, 0.5, 2.5);
		printf("  again at %.1f from %lld\n", speed, (long long)position);
	}
	printf("  %s\n", S(Drain(loader).line));
}

void Sound(const std::string &path) {
	const auto file = ReadFile(path);
	const auto location = Core::FileLocation(QString::fromStdString(path));
	for (const auto [memory, rate, position, speed] : {
			std::tuple(false, 48000, 0, 1.), std::tuple(true, 48000, 0, 1.7), std::tuple(false, 48000, 700, 0.5),
			std::tuple(true, 44100, 300, 1.), std::tuple(false, 48000, 100000, 2.5) }) {
		auto loader = Media::FFMpegLoader(memory ? Core::FileLocation() : location,
			memory ? QByteArray(file.data(), file.size()) : QByteArray(), bytes::vector(), rate);
		if (!loader.open(position, speed)) {
			printf("%s %d %d %d %.1f refused\n", S(path), memory, rate, position, speed);
			continue;
		}
		printf("%s %d %d %d %.1f: %lld %lld %d %d\n", S(path), memory, rate, position, speed,
			(long long)loader.duration(), (long long)loader.startedAtSample(), loader.format(), loader.sampleSize());
		Play(loader, loader.startedAtSample(), speed);
	}
	for (const auto speed : { 1., 1.5 }) {
		auto bytes = Bytes{ file };
		const auto format = Open(bytes);
		const auto index = format ? av_find_best_stream(format.get(), AVMEDIA_TYPE_AUDIO, -1, -1, nullptr, 0) : -1;
		if (index < 0) return;
		const auto stream = format->streams[index];
		auto codec = MakeCodecPointer({ .parameters = stream->codecpar, .timeBase = stream->time_base });
		if (!codec) return;
		auto first = MakeFramePointer();
		auto packets = std::deque<Packet>();
		const auto next = [&](Packet &packet) {
			while (av_read_frame(format.get(), &packet.fields()) >= 0) {
				if (packet.fields().stream_index == index) return true;
				av_packet_unref(&packet.fields());
			}
			packet.release();
			return false;
		};
		auto code = AVERROR(EAGAIN);
		while (code == AVERROR(EAGAIN)) {
			auto packet = Packet();
			const auto more = next(packet);
			avcodec_send_packet(codec.get(), more ? &packet.fields() : nullptr);
			code = avcodec_receive_frame(codec.get(), first.get());
		}
		if (code < 0) {
			printf("%s child: no first frame %d\n", S(path), code);
			continue;
		}
		auto data = std::make_unique<Media::ExternalSoundData>();
		data->codec = std::move(codec);
		data->frame = std::move(first);
		data->duration = 12345;
		auto loader = Media::ChildFFMpegLoader(std::move(data), 48000);
		loader.open(250, speed);
		printf("%s child %.1f: %lld %lld %d %d\n", S(path), speed, (long long)loader.duration(), (long long)loader.startedAtSample(), loader.format(), loader.sampleSize());
		for (auto more = true; more;) {
			for (auto i = 0; i != 9 && more; ++i) {
				auto packet = Packet();
				more = next(packet);
				auto part = std::deque<Packet>();
				part.push_back(std::move(packet));
				loader.enqueuePackets(std::move(part));
			}
			printf("  %s %d\n", S(Drain(loader, 4).line), loader.eofReached() ? 1 : 0);
		}
		Play(loader, 0, speed);
	}
}

// ---- write

struct Written {
	std::string data;
	int64_t at = 0;
	static int Write(void *opaque, const uint8_t *from, int size) {
		const auto that = static_cast<Written*>(opaque);
		if (that->at + size > int64_t(that->data.size())) that->data.resize(that->at + size);
		memcpy(that->data.data() + that->at, from, size);
		that->at += size;
		return size;
	}
	static int64_t Seek(void *opaque, int64_t offset, int whence) {
		const auto that = static_cast<Written*>(opaque);
		const auto size = int64_t(that->data.size());
		if (whence == AVSEEK_SIZE) return size;
		const auto to = (whence == SEEK_SET) ? offset : (whence == SEEK_CUR) ? that->at + offset : size + offset;
		return (to < 0 || to > size) ? -1 : (that->at = to);
	}
};

uint32_t Pixel(int x, int y, int frame, bool alpha) {
	const auto r = uint32_t(x * 3 + frame * 7) & 0xFF, g = uint32_t(y * 5 + frame * 3) & 0xFF, b = uint32_t(x * y / 7 + frame) & 0xFF;
	return ((alpha ? (uint32_t(x + y + frame * 4) & 0xFF) : 0xFFu) << 24) | (r << 16) | (g << 8) | b;
}

// Two soft square waves, in whole numbers so that Blood makes the same ones.
int16_t Tone(int at, int channel) {
	const auto a = (at / (55 + channel * 14)) % 2 ? 6000 : -6000;
	return int16_t(a + (at * 37 + channel * 11) % 2001 - 1000);
}

FramePointer Picture(int width, int height, int index, bool alpha) {
	auto frame = MakeFramePointer();
	frame->width = width;
	frame->height = height;
	frame->format = AV_PIX_FMT_BGRA;
	av_frame_get_buffer(frame.get(), kAlignImageBy);
	for (auto y = 0; y != height; ++y) {
		const auto row = reinterpret_cast<uint32_t*>(frame->data[0] + y * frame->linesize[0]);
		for (auto x = 0; x != width; ++x) row[x] = Pixel(x, y, index, alpha);
	}
	return frame;
}

FramePointer SoundFrame(AVSampleFormat format, int rate, int channels, int from, int samples) {
	auto frame = MakeFramePointer();
	frame->format = format;
	frame->sample_rate = rate;
	frame->nb_samples = samples;
	av_channel_layout_default(&frame->ch_layout, channels);
	av_frame_get_buffer(frame.get(), 0);
	for (auto c = 0; c != channels; ++c) {
		for (auto i = 0; i != samples; ++i) {
			const auto value = Tone(from + i, c);
			if (format == AV_SAMPLE_FMT_FLTP) reinterpret_cast<float*>(frame->extended_data[c])[i] = float(value) / 32768.f;
			else reinterpret_cast<int16_t*>(frame->extended_data[0])[i * channels + c] = value;
		}
	}
	return frame;
}

struct Encoder {
	AVFormatContext *format = nullptr;
	AVStream *stream = nullptr;
	CodecPointer codec;
	Encoder(AVFormatContext *format, const char *name) : format(format) {
		const auto found = avcodec_find_encoder_by_name(name);
		stream = avformat_new_stream(format, found);
		codec = CodecPointer(avcodec_alloc_context3(found));
	}
	void open(bool header) {
		if (header && (format->oformat->flags & AVFMT_GLOBALHEADER)) codec->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
		check(avcodec_open2(codec.get(), codec->codec, nullptr));
		check(avcodec_parameters_from_context(stream->codecpar, codec.get()));
	}
	static void check(int code) {
		if (code < 0) printf("  failed %d\n", code);
	}
	void encode(AVFrame *frame) {
		check(avcodec_send_frame(codec.get(), frame));
		for (;;) {
			auto packet = av_packet_alloc();
			const auto code = avcodec_receive_packet(codec.get(), packet);
			if (code < 0) {
				av_packet_free(&packet);
				if (code != AVERROR(EAGAIN) && code != AVERROR_EOF) check(code);
				return;
			}
			packet->stream_index = stream->index;
			av_packet_rescale_ts(packet, codec->time_base, stream->time_base);
			check(av_interleaved_write_frame(format, packet));
			av_packet_free(&packet);
		}
	}
};

void Done(const char *what, AVFormatContext *format, Written &written) {
	Encoder::check(av_write_trailer(format));
	avio_flush(format->pb);
	printf("%s: %zu bytes %s\n", what, written.data.size(), S(Hex(written.data)));
}

FormatPointer NewOutput(Written &written, const char *format) {
	return MakeWriteFormatPointer(&written, nullptr, &Written::Write, &Written::Seek, format);
}

void Header(AVFormatContext *format, std::initializer_list<std::pair<const char*, const char*>> values = {}) {
	auto options = static_cast<AVDictionary*>(nullptr);
	for (const auto &[key, value] : values) av_dict_set(&options, key, value, 0);
	Encoder::check(avformat_write_header(format, &options));
	av_dict_free(&options);
}

// Voice messages, as in media_audio_capture.cpp.
void WriteVoice() {
	auto written = Written();
	const auto format = NewOutput(written, "opus");
	auto voice = Encoder(format.get(), "libopus");
	voice.codec->sample_fmt = AV_SAMPLE_FMT_FLTP;
	voice.codec->bit_rate = 32000;
	voice.codec->sample_rate = 48000;
	av_channel_layout_default(&voice.codec->ch_layout, 1);
	voice.open(true);
	Header(format.get(), { { "fflags", "+bitexact" } }); // Else the serial number is random.
	const auto size = voice.codec->frame_size;
	for (auto i = 0; i != 100; ++i) {
		const auto frame = SoundFrame(AV_SAMPLE_FMT_FLTP, 48000, 1, i * size, size);
		frame->pts = i * size;
		voice.encode(frame.get());
	}
	voice.encode(nullptr);
	Done("voice", format.get(), written);
}

// Round videos and video exports: OpenH264 and AAC in MP4.
void WriteMovie(bool file) {
	auto written = Written();
	const auto path = QDir::tempPath() + "/redgram_proof_" + QString::number(getpid()) + ".mp4";
	const auto name = path.toUtf8();
	auto raw = static_cast<AVFormatContext*>(nullptr);
	if (file) {
		avformat_alloc_output_context2(&raw, nullptr, "mp4", name.constData());
		Encoder::check(avio_open(&raw->pb, name.constData(), AVIO_FLAG_WRITE));
	}
	const auto format = file ? FormatPointer(raw) : NewOutput(written, "mp4");
	auto video = Encoder(format.get(), "libopenh264");
	const auto width = 176, height = 144;
	video.codec->width = width;
	video.codec->height = height;
	video.codec->pix_fmt = AV_PIX_FMT_YUV420P;
	video.codec->time_base = { 1, 30 };
	video.codec->framerate = { 30, 1 };
	video.codec->bit_rate = 400000;
	video.codec->gop_size = 12;
	video.codec->color_range = AVCOL_RANGE_MPEG;
	video.codec->color_primaries = AVCOL_PRI_BT709;
	video.codec->color_trc = AVCOL_TRC_BT709;
	video.codec->colorspace = AVCOL_SPC_BT709;
	video.open(true);
	video.stream->time_base = { 1, 30 };
	video.stream->avg_frame_rate = { 30, 1 };
	auto sound = Encoder(format.get(), "aac");
	sound.codec->sample_fmt = AV_SAMPLE_FMT_FLTP;
	sound.codec->bit_rate = 64000;
	sound.codec->sample_rate = 48000;
	av_channel_layout_default(&sound.codec->ch_layout, 2);
	sound.codec->time_base = { 1, 48000 };
	sound.open(true);
	if (file) Header(format.get(), { { "movflags", "+faststart" }, { "brand", "mp42" } }); // Only a path can be opened again.
	else Header(format.get(), { { "movflags", "+frag_keyframe+empty_moov+default_base_moof" } });
	auto scaler = SwscalePointer();
	const auto size = sound.codec->frame_size;
	for (auto i = 0; i != 45; ++i) {
		const auto picture = Picture(width, height, i, false);
		scaler = MakeSwscalePointer({ width, height }, AV_PIX_FMT_BGRA, { width, height }, AV_PIX_FMT_YUV420P, &scaler);
		auto to = MakeFramePointer();
		to->width = width;
		to->height = height;
		to->format = AV_PIX_FMT_YUV420P;
		av_frame_get_buffer(to.get(), kAlignImageBy);
		sws_scale(scaler.get(), picture->data, picture->linesize, 0, height, to->data, to->linesize);
		to->pts = i;
		video.encode(to.get());
		const auto piece = SoundFrame(AV_SAMPLE_FMT_FLTP, 48000, 2, i * size, size);
		piece->pts = i * size;
		sound.encode(piece.get());
	}
	video.encode(nullptr);
	sound.encode(nullptr);
	if (!file) return Done("movie", format.get(), written);
	Encoder::check(av_write_trailer(format.get()));
	avio_closep(&format->pb);
	written.data = ReadFile(name.constData());
	QFile::remove(path);
	printf("movie file: %zu bytes %s\n", written.data.size(), S(Hex(written.data)));
}

// Animated stickers from the photo editor: VP9 with alpha in WebM.
void WriteSticker() {
	auto written = Written();
	const auto format = NewOutput(written, "webm");
	auto video = Encoder(format.get(), "libvpx-vp9");
	const auto width = 128, height = 96;
	video.codec->width = width;
	video.codec->height = height;
	video.codec->pix_fmt = AV_PIX_FMT_YUVA420P;
	video.codec->time_base = { 1, 30 };
	video.codec->framerate = { 30, 1 };
	video.codec->bit_rate = 0;
	av_opt_set(video.codec->priv_data, "crf", "30", 0);
	av_opt_set(video.codec->priv_data, "auto-alt-ref", "0", 0);
	video.open(true);
	Header(format.get(), { { "fflags", "+bitexact" } });
	auto scaler = SwscalePointer();
	for (auto i = 0; i != 20; ++i) {
		const auto picture = Picture(width, height, i, true);
		scaler = MakeSwscalePointer({ width, height }, AV_PIX_FMT_BGRA, { width, height }, AV_PIX_FMT_YUVA420P, &scaler);
		auto to = MakeFramePointer();
		to->width = width;
		to->height = height;
		to->format = AV_PIX_FMT_YUVA420P;
		av_frame_get_buffer(to.get(), kAlignImageBy);
		sws_scale(scaler.get(), picture->data, picture->linesize, 0, height, to->data, to->linesize);
		to->pts = i;
		video.encode(to.get());
	}
	video.encode(nullptr);
	Done("sticker", format.get(), written);
}

// A recording as WAV, through the resampler.
void WriteWave() {
	auto written = Written();
	const auto format = NewOutput(written, "wav");
	auto sound = Encoder(format.get(), "pcm_s16le");
	sound.codec->sample_fmt = AV_SAMPLE_FMT_S16;
	sound.codec->sample_rate = 16000;
	av_channel_layout_default(&sound.codec->ch_layout, 1);
	sound.open(true);
	Header(format.get());
	auto resampler = SwresamplePointer();
	auto stereo = AVChannelLayout(AV_CHANNEL_LAYOUT_STEREO);
	auto mono = AVChannelLayout(AV_CHANNEL_LAYOUT_MONO);
	auto at = int64_t();
	for (auto i = 0; i <= 50; ++i) {
		const auto from = (i < 50) ? SoundFrame(AV_SAMPLE_FMT_S16, 44100, 2, i * 1000, 1000) : nullptr;
		resampler = MakeSwresamplePointer(&stereo, AV_SAMPLE_FMT_S16, 44100, &mono, AV_SAMPLE_FMT_S16, 16000, &resampler);
		const auto upper = swr_get_out_samples(resampler.get(), from ? 1000 : 0);
		if (upper <= 0) continue;
		auto to = MakeFramePointer();
		to->format = AV_SAMPLE_FMT_S16;
		to->sample_rate = 16000;
		to->nb_samples = upper;
		av_channel_layout_default(&to->ch_layout, 1);
		av_frame_get_buffer(to.get(), 0);
		const auto count = swr_convert(resampler.get(), to->extended_data, upper, from ? const_cast<const uint8_t**>(from->extended_data) : nullptr, from ? 1000 : 0);
		if (count <= 0) continue;
		to->nb_samples = count;
		to->pts = at;
		at += count;
		sound.encode(to.get());
	}
	sound.encode(nullptr);
	Done("wave", format.get(), written);
}

// The packets of a file in a new MP4, as when a video loses its sound or a track is cut out.
void WriteCopy(const std::string &path) {
	const auto file = ReadFile(path);
	auto bytes = Bytes{ file };
	const auto input = Open(bytes);
	const auto index = input ? av_find_best_stream(input.get(), AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0) : -1;
	if (index < 0) {
		printf("%s nothing to copy\n", S(path));
		return;
	}
	auto written = Written();
	const auto format = NewOutput(written, "mp4");
	const auto from = input->streams[index];
	const auto to = avformat_new_stream(format.get(), nullptr);
	avcodec_parameters_copy(to->codecpar, from->codecpar);
	to->codecpar->codec_tag = 0;
	to->time_base = from->time_base;
	auto code = avformat_write_header(format.get(), nullptr);
	if (code < 0) {
		printf("%s copy refused %d\n", S(path), code);
		return;
	}
	auto packet = av_packet_alloc();
	auto errors = 0;
	while (av_read_frame(input.get(), packet) >= 0) {
		if (packet->stream_index == index) {
			packet->stream_index = 0;
			av_packet_rescale_ts(packet, from->time_base, to->time_base);
			packet->pos = -1;
			if (av_write_frame(format.get(), packet) < 0) ++errors;
		}
		av_packet_unref(packet);
	}
	av_packet_free(&packet);
	av_write_frame(format.get(), nullptr);
	printf("%d errors, ", errors);
	Done(S(path + " copy"), format.get(), written);
}

} // namespace

int main(int argc, char **argv) {
	const auto what = std::string(argv[1]);
	if (what == "install") return QFile::copy(QString::fromLocal8Bit(argv[0]), QString::fromLocal8Bit(argv[2])) ? 0 : 1;
	const auto shard = size_t(atoi(argv[3])), shards = size_t(atoi(argv[4]));
	av_log_set_level(AV_LOG_QUIET);
	if (what == "write") {
		if (shard == 0 % shards) WriteVoice();
		if (shard == 1 % shards) WriteMovie(false), WriteMovie(true);
		if (shard == 2 % shards) WriteSticker();
		if (shard == 3 % shards) WriteWave();
	}
	auto index = size_t();
	for (const auto &path : Lines(ReadFile(argv[2]))) {
		if (index++ % shards != shard || path.empty()) continue;
		if (what == "probe") Probe(path);
		else if (what == "video") Video(path);
		else if (what == "sound") Sound(path);
		else WriteCopy(path);
	}
	return argc ? 0 : 1;
}
