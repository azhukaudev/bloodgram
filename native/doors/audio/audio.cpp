// OpenAL Soft: one playback device, its sources and buffers, and recording. The steps are those of
// Telegram/SourceFiles/media/audio: media_audio.cpp, media_audio_track.cpp and media_audio_capture.cpp.
// OpenAL checks its own names, so sources and buffers stay plain numbers here.
#include "../common/handles.hpp"

#include <al.h>
#include <alc.h>
#include <alext.h>

#include <algorithm>
#include <cstring>
#include <string>

using namespace rg;

namespace {

std::mutex Mutex; // For the three below.
ALCdevice *Device = nullptr;
ALCcontext *Context = nullptr;
int Channels = 0; // Of a loopback device.

struct Capture {
	~Capture() {
		if (device) {
			alcCaptureCloseDevice(device);
		}
	}
	ALCdevice *device = nullptr;
	std::mutex mutex;
};

int64_t Copy(const char *from, size_t size, uint8_t *out, size_t out_len) {
	if (size && size <= out_len) {
		memcpy(out, from, size);
	}
	return int64_t(size);
}

void Close() {
	if (Context) {
		alcMakeContextCurrent(nullptr);
		alcDestroyContext(Context);
		Context = nullptr;
	}
	if (Device) {
		alcCloseDevice(Device);
		Device = nullptr;
	}
	Channels = 0;
}

// The end of CreatePlaybackDevice().
int32_t Start(const ALCint *attributes) {
	Context = alcCreateContext(Device, attributes);
	alcMakeContextCurrent(Context);
	if (alcGetError(Device) != ALC_NO_ERROR) {
		Close();
		return 0;
	}
	auto frequency = ALCint();
	alcGetIntegerv(Device, ALC_FREQUENCY, 1, &frequency);
	const ALfloat orientation[] = { 0.f, 0.f, -1.f, 0.f, 1.f, 0.f };
	alListener3f(AL_POSITION, 0.f, 0.f, 0.f);
	alListener3f(AL_VELOCITY, 0.f, 0.f, 0.f);
	alListenerfv(AL_ORIENTATION, orientation);
	alDistanceModel(AL_NONE);
	return (frequency > 0) ? frequency : 48000; // kDefaultFrequency
}

} // namespace

// Opens a playback device, with no name the default one. Its frequency, or 0. An open device stays.
extern "C" int32_t rg_audio_open(const uint8_t *name, size_t name_len) noexcept {
	return guarded(int32_t(), [&]() -> int32_t {
		const auto id = std::string(reinterpret_cast<const char*>(name), name_len);
		const auto lock = std::lock_guard(Mutex);
		if (Device) {
			return 0;
		}
		Device = alcOpenDevice(id.empty() ? nullptr : id.c_str());
		return Device ? Start(nullptr) : 0;
	});
}

// A device that plays nowhere: rg_audio_render gives what it would play, 16-bit samples of 1 or 2 channels.
extern "C" int32_t rg_audio_open_loopback(int32_t frequency, int32_t channels) noexcept {
	return guarded(int32_t(), [&]() -> int32_t {
		const auto lock = std::lock_guard(Mutex);
		if (Device || (channels != 1 && channels != 2) || frequency < 8000 || frequency > 192000) {
			return 0;
		}
		Device = alcLoopbackOpenDeviceSOFT(nullptr);
		const ALCint attributes[] = {
			ALC_FORMAT_CHANNELS_SOFT, (channels == 2) ? ALC_STEREO_SOFT : ALC_MONO_SOFT,
			ALC_FORMAT_TYPE_SOFT, ALC_SHORT_SOFT,
			ALC_FREQUENCY, frequency,
			0,
		};
		const auto result = Device ? Start(attributes) : 0;
		Channels = result ? channels : 0;
		return result;
	});
}

extern "C" int32_t rg_audio_render(int16_t *out, size_t out_len) noexcept {
	const auto lock = std::lock_guard(Mutex);
	if (!Channels || !out_len || out_len % Channels) {
		return -1;
	}
	alcRenderSamplesSOFT(Device, out, ALCsizei(out_len / Channels));
	return 0;
}

extern "C" void rg_audio_close() noexcept {
	const auto lock = std::lock_guard(Mutex);
	Close();
}

// audioDeviceIsConnected()
extern "C" int32_t rg_audio_connected() noexcept {
	const auto lock = std::lock_guard(Mutex);
	if (!Device) {
		return 0;
	}
	auto connected = ALCint(1);
	if (alcIsExtensionPresent(nullptr, "ALC_EXT_disconnect")) {
		alcGetIntegerv(Device, alcGetEnumValue(nullptr, "ALC_CONNECTED"), 1, &connected);
	}
	return (alcGetError(Device) == ALC_NO_ERROR && connected) ? 1 : 0;
}

// alGetError(): the first error since the last call, 0 for none.
extern "C" int32_t rg_audio_error() noexcept {
	return alGetError();
}

// The names of all devices, each with a zero after it.
extern "C" int64_t rg_audio_devices(int32_t capture, uint8_t *out, size_t out_len) noexcept {
	const auto lock = std::lock_guard(Mutex);
	const auto from = alcGetString(nullptr, capture ? ALC_CAPTURE_DEVICE_SPECIFIER : ALC_ALL_DEVICES_SPECIFIER);
	if (!from) {
		return 0;
	}
	auto till = from;
	while (*till) {
		till += strlen(till) + 1;
	}
	return Copy(from, size_t(till - from), out, out_len);
}

// EnvironmentOpenAL::DefaultId(): the list is read first, because that finds new devices.
extern "C" int64_t rg_audio_default_device(int32_t capture, uint8_t *out, size_t out_len) noexcept {
	const auto lock = std::lock_guard(Mutex);
	alcGetString(nullptr, capture ? ALC_CAPTURE_DEVICE_SPECIFIER : ALC_ALL_DEVICES_SPECIFIER);
	const auto from = alcGetString(nullptr, capture ? ALC_CAPTURE_DEFAULT_DEVICE_SPECIFIER : ALC_DEFAULT_ALL_DEVICES_SPECIFIER);
	return from ? Copy(from, strlen(from), out, out_len) : 0;
}

// ---- sources

// Mixer::Track::createStream(), or without `stream` CreateSource() of a sound that has one buffer.
extern "C" uint32_t rg_audio_source_new(int32_t stream) noexcept {
	auto source = ALuint();
	alGenSources(1, &source);
	alSourcef(source, AL_PITCH, 1.f);
	if (!stream) {
		alSourcef(source, AL_GAIN, 1.f);
	}
	alSource3f(source, AL_POSITION, 0, 0, 0);
	alSource3f(source, AL_VELOCITY, 0, 0, 0);
	if (stream) {
		alSourcei(source, AL_LOOPING, 0);
		alSourcei(source, AL_SOURCE_RELATIVE, 1);
		alSourcei(source, AL_ROLLOFF_FACTOR, 0);
		if (alIsExtensionPresent("AL_SOFT_direct_channels_remix")) {
			alSourcei(source, alGetEnumValue("AL_DIRECT_CHANNELS_SOFT"), alGetEnumValue("AL_REMIX_UNMATCHED_SOFT"));
		}
	}
	return source;
}

extern "C" int32_t rg_audio_source_exists(uint32_t source) noexcept {
	return alIsSource(source);
}

extern "C" void rg_audio_source_free(uint32_t source) noexcept {
	alDeleteSources(1, &source);
}

extern "C" void rg_audio_source_gain(uint32_t source, float gain) noexcept {
	alSourcef(source, AL_GAIN, gain);
}

extern "C" void rg_audio_source_loop(uint32_t source, int32_t loop) noexcept {
	alSourcei(source, AL_LOOPING, loop ? 1 : 0);
}

extern "C" void rg_audio_source_seek(uint32_t source, int32_t sample) noexcept {
	alSourcei(source, AL_SAMPLE_OFFSET, sample);
}

// 0 takes all buffers away.
extern "C" void rg_audio_source_buffer(uint32_t source, uint32_t buffer) noexcept {
	alSourcei(source, AL_BUFFER, ALint(buffer));
}

extern "C" void rg_audio_source_play(uint32_t source) noexcept {
	alSourcePlay(source);
}

extern "C" void rg_audio_source_pause(uint32_t source) noexcept {
	alSourcePause(source);
}

extern "C" void rg_audio_source_stop(uint32_t source) noexcept {
	alSourceStop(source);
}

extern "C" void rg_audio_source_queue(uint32_t source, uint32_t buffer) noexcept {
	alSourceQueueBuffers(source, 1, &buffer);
}

extern "C" uint32_t rg_audio_source_unqueue(uint32_t source) noexcept {
	auto buffer = ALuint();
	alSourceUnqueueBuffers(source, 1, &buffer);
	return buffer;
}

extern "C" int32_t rg_audio_source_state(uint32_t source) noexcept {
	auto result = ALint(AL_INITIAL);
	alGetSourcei(source, AL_SOURCE_STATE, &result);
	return result;
}

extern "C" int32_t rg_audio_source_processed(uint32_t source) noexcept {
	auto result = ALint();
	alGetSourcei(source, AL_BUFFERS_PROCESSED, &result);
	return result;
}

extern "C" int32_t rg_audio_source_offset(uint32_t source) noexcept {
	auto result = ALint();
	alGetSourcei(source, AL_SAMPLE_OFFSET, &result);
	return result;
}

// alGetSourceOffsetLatency(), both in samples of `frequency`.
extern "C" void rg_audio_source_latency(uint32_t source, int32_t frequency, int64_t *offset, int64_t *latency) noexcept {
	static const auto get = alIsExtensionPresent("AL_SOFT_source_latency")
		? reinterpret_cast<LPALGETSOURCEDVSOFT>(alGetProcAddress("alGetSourcedvSOFT"))
		: nullptr;
	if (get) {
		ALdouble both[2] = { 0., 0. };
		get(source, alGetEnumValue("AL_SEC_OFFSET_LATENCY_SOFT"), both);
		*offset = int64_t(std::max(both[0], 0.) * frequency);
		*latency = int64_t(std::max(both[1], 0.) * frequency);
	} else {
		*offset = rg_audio_source_offset(source);
		*latency = 0;
	}
}

// ---- buffers

extern "C" uint32_t rg_audio_buffer_new() noexcept {
	auto buffer = ALuint();
	alGenBuffers(1, &buffer);
	return buffer;
}

extern "C" void rg_audio_buffer_free(uint32_t buffer) noexcept {
	alDeleteBuffers(1, &buffer);
}

extern "C" void rg_audio_buffer_data(uint32_t buffer, int32_t format, const uint8_t *data, size_t size, int32_t frequency) noexcept {
	alBufferData(buffer, format, data, ALsizei(size), frequency);
}

// ---- recording: 16-bit mono

extern "C" uint64_t rg_audio_capture_start(const uint8_t *name, size_t name_len, int32_t frequency, int32_t samples) noexcept {
	return guarded(uint64_t(), [&]() -> uint64_t {
		const auto id = std::string(reinterpret_cast<const char*>(name), name_len);
		const auto result = std::make_shared<Capture>();
		result->device = alcCaptureOpenDevice(id.empty() ? nullptr : id.c_str(), ALCuint(frequency), AL_FORMAT_MONO16, samples);
		if (!result->device) {
			return 0;
		}
		alcCaptureStart(result->device);
		return (alcGetError(result->device) == ALC_NO_ERROR) ? handles<Capture>().add(result) : 0;
	});
}

// Samples that wait, or -1 for an error.
extern "C" int32_t rg_audio_capture_ready(uint64_t id) noexcept {
	const auto capture = handles<Capture>().get(id);
	if (!capture) {
		return -1;
	}
	const auto lock = std::lock_guard(capture->mutex);
	auto samples = ALCint();
	alcGetIntegerv(capture->device, ALC_CAPTURE_SAMPLES, 1, &samples);
	return (alcGetError(capture->device) == ALC_NO_ERROR) ? samples : -1;
}

extern "C" int32_t rg_audio_capture_read(uint64_t id, int16_t *out, size_t out_len) noexcept {
	const auto capture = handles<Capture>().get(id);
	if (!capture) {
		return -1;
	}
	const auto lock = std::lock_guard(capture->mutex);
	alcCaptureSamples(capture->device, out, ALCsizei(out_len));
	return (alcGetError(capture->device) == ALC_NO_ERROR) ? 0 : -1;
}

// The samples that wait can still be read.
extern "C" void rg_audio_capture_stop(uint64_t id) noexcept {
	if (const auto capture = handles<Capture>().get(id)) {
		const auto lock = std::lock_guard(capture->mutex);
		alcCaptureStop(capture->device);
	}
}

extern "C" void rg_audio_capture_free(uint64_t id) noexcept {
	handles<Capture>().take(id);
}
