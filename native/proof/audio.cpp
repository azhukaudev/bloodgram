// The audio door's reference: the same calls of OpenAL Soft as media_audio.cpp and media_audio_track.cpp make.
//   audio mixer|live <ignored> <shard> <shards>
#include "proof.hpp"

#include <al.h>
#include <alc.h>
#include <alext.h>

#include <algorithm>
#include <unistd.h>

namespace {

ALCdevice *Device = nullptr;
ALCcontext *Context = nullptr;

void Start(const ALCint *attributes) {
	Context = alcCreateContext(Device, attributes);
	alcMakeContextCurrent(Context);
	const ALfloat v[] = { 0.f, 0.f, -1.f, 0.f, 1.f, 0.f };
	alListener3f(AL_POSITION, 0.f, 0.f, 0.f);
	alListener3f(AL_VELOCITY, 0.f, 0.f, 0.f);
	alListenerfv(AL_ORIENTATION, v);
	alDistanceModel(AL_NONE);
}

void Close() {
	alcMakeContextCurrent(nullptr);
	alcDestroyContext(Context);
	alcCloseDevice(Device);
}

int Get(ALuint source, ALenum what) {
	auto result = ALint(what == AL_SOURCE_STATE ? AL_INITIAL : 0);
	alGetSourcei(source, what, &result);
	return result;
}

int64_t Tone(int64_t at, int64_t channel) {
	const auto a = (at / (55 + channel * 14)) % 2 ? 6000 : -6000;
	return a + (at * 37 + channel * 11) % 2001 - 1000;
}

std::vector<uint8_t> Samples(int format, int64_t from, int64_t count) {
	const auto channels = (format == AL_FORMAT_STEREO8 || format == AL_FORMAT_STEREO16) ? 2 : 1;
	const auto wide = (format == AL_FORMAT_MONO16 || format == AL_FORMAT_STEREO16);
	auto result = std::vector<uint8_t>();
	for (auto i = from; i != from + count; ++i) {
		for (auto c = 0; c != channels; ++c) {
			const auto value = Tone(i, c);
			if (wide) {
				result.push_back(uint8_t(value & 0xFF));
				result.push_back(uint8_t((value >> 8) & 0xFF));
			} else {
				result.push_back(uint8_t((value >> 8) + 128));
			}
		}
	}
	return result;
}

void Fill(ALuint buffer, int format, int64_t from, int64_t count, int rate) {
	const auto data = Samples(format, from, count);
	alBufferData(buffer, format, data.data(), ALsizei(data.size()), rate);
}

struct Ear {
	int channels = 0;
	Sha sha;
	std::string steps;
	void hear(ALuint source, int frequency) {
		auto part = std::vector<int16_t>(1024 * channels);
		alcRenderSamplesSOFT(Device, part.data(), 1024);
		sha.add(part.data(), part.size() * 2);
		ALdouble both[2] = { 0., 0. };
		alGetSourcedvSOFT(source, AL_SEC_OFFSET_LATENCY_SOFT, both);
		steps += std::to_string(Get(source, AL_SOURCE_STATE) - AL_INITIAL) + " " + std::to_string(Get(source, AL_BUFFERS_PROCESSED))
			+ " " + std::to_string(Get(source, AL_SAMPLE_OFFSET))
			+ " " + std::to_string(int64_t(std::max(both[0], 0.) * frequency)) + "+" + std::to_string(int64_t(std::max(both[1], 0.) * frequency)) + ", ";
	}
};

void Mixer(int frequency, int channels, int format, int rate) {
	Device = alcLoopbackOpenDeviceSOFT(nullptr);
	const ALCint attributes[] = {
		ALC_FORMAT_CHANNELS_SOFT, (channels == 2) ? ALC_STEREO_SOFT : ALC_MONO_SOFT,
		ALC_FORMAT_TYPE_SOFT, ALC_SHORT_SOFT,
		ALC_FREQUENCY, frequency,
		0,
	};
	Start(attributes);
	printf("device %d %d, sound %x %d\n", frequency, channels, format, rate);
	{ // Mixer::Track::createStream() and what the loaders do with it.
		ALuint source = 0, buffers[3] = {};
		alGenSources(1, &source);
		alSourcef(source, AL_PITCH, 1.f);
		alSource3f(source, AL_POSITION, 0, 0, 0);
		alSource3f(source, AL_VELOCITY, 0, 0, 0);
		alSourcei(source, AL_LOOPING, 0);
		alSourcei(source, AL_SOURCE_RELATIVE, 1);
		alSourcei(source, AL_ROLLOFF_FACTOR, 0);
		if (alIsExtensionPresent("AL_SOFT_direct_channels_remix")) {
			alSourcei(source, alGetEnumValue("AL_DIRECT_CHANNELS_SOFT"), alGetEnumValue("AL_REMIX_UNMATCHED_SOFT"));
		}
		alGenBuffers(3, buffers);
		auto ear = Ear{ channels };
		auto at = int64_t();
		for (const auto buffer : buffers) {
			Fill(buffer, format, at, 2400, rate);
			at += 2400;
			alSourceQueueBuffers(source, 1, &buffer);
		}
		alSourcei(source, AL_SAMPLE_OFFSET, 700);
		alSourcef(source, AL_GAIN, 0.7f);
		alSourcePlay(source);
		for (auto step = 0; step != 16; ++step) {
			if (step == 5) alSourcePause(source);
			if (step == 7) alSourcef(source, AL_GAIN, 0.2f), alSourcePlay(source);
			ear.hear(source, frequency);
			while (step < 10 && Get(source, AL_BUFFERS_PROCESSED) > 0) {
				auto buffer = ALuint();
				alSourceUnqueueBuffers(source, 1, &buffer);
				Fill(buffer, format, at, 2400, rate);
				at += 2400;
				alSourceQueueBuffers(source, 1, &buffer);
			}
		}
		alSourceStop(source);
		alSourcei(source, AL_BUFFER, AL_NONE);
		ear.hear(source, frequency);
		alDeleteBuffers(3, buffers);
		alDeleteSources(1, &source);
		printf(" stream %s%d, error %d, %s\n", ear.steps.c_str(), alIsSource(source), alGetError(), ear.sha.hex().c_str());
	}
	{ // CreateSource() and Track::playWithLooping().
		ALuint source = 0, buffer = 0;
		alGenSources(1, &source);
		alSourcef(source, AL_PITCH, 1.f);
		alSourcef(source, AL_GAIN, 1.f);
		alSource3f(source, AL_POSITION, 0, 0, 0);
		alSource3f(source, AL_VELOCITY, 0, 0, 0);
		alGenBuffers(1, &buffer);
		Fill(buffer, format, 0, 3000, rate);
		alSourcei(source, AL_BUFFER, ALint(buffer));
		alSourceStop(source);
		alSourcei(source, AL_LOOPING, 1);
		alSourcef(source, AL_GAIN, 0.3f);
		alSourcePlay(source);
		auto ear = Ear{ channels };
		for (auto step = 0; step != 12; ++step) {
			if (step == 6) alSourcei(source, AL_LOOPING, 0);
			ear.hear(source, frequency);
		}
		alSourceStop(source);
		alSourcei(source, AL_BUFFER, AL_NONE);
		alDeleteBuffers(1, &buffer);
		alDeleteSources(1, &source);
		alSourcePlay(12345);
		printf(" single %s%d, error %d, %s\n", ear.steps.c_str(), alIsSource(source), alGetError(), ear.sha.hex().c_str());
	}
	Close();
}

// Names of devices may hold the name of a person, so only their hashes are printed.
void Live() {
	for (const auto capture : { false, true }) {
		auto names = std::string();
		auto count = 0;
		for (auto at = alcGetString(nullptr, capture ? ALC_CAPTURE_DEVICE_SPECIFIER : ALC_ALL_DEVICES_SPECIFIER); *at; at += strlen(at) + 1) {
			names += at;
			names += '\n';
			++count;
		}
		const auto main = std::string(alcGetString(nullptr, capture ? ALC_CAPTURE_DEFAULT_DEVICE_SPECIFIER : ALC_DEFAULT_ALL_DEVICES_SPECIFIER));
		auto all = Sha(), one = Sha();
		all.add(names.data(), names.size());
		one.add(main.data(), main.size());
		printf("%d devices %s, default %s\n", count, all.hex().c_str(), one.hex().c_str());
	}
	Device = alcOpenDevice(nullptr);
	if (!Device) {
		printf("no device\n");
		return;
	}
	Start(nullptr);
	auto frequency = ALCint(), connected = ALCint();
	alcGetIntegerv(Device, ALC_FREQUENCY, 1, &frequency);
	alcGetIntegerv(Device, ALC_CONNECTED, 1, &connected);
	ALuint source = 0, buffer = 0;
	alGenSources(1, &source);
	alGenBuffers(1, &buffer);
	const auto silence = std::vector<uint8_t>(size_t(frequency / 10) * 4);
	alBufferData(buffer, AL_FORMAT_STEREO16, silence.data(), ALsizei(silence.size()), frequency);
	alSourceQueueBuffers(source, 1, &buffer);
	alSourcePlay(source);
	for (auto i = 0; i != 200 && Get(source, AL_SOURCE_STATE) == AL_PLAYING; ++i) usleep(10000);
	printf("open %d %d, silence played: %d %d\n", frequency, connected, Get(source, AL_SOURCE_STATE) - AL_INITIAL, Get(source, AL_BUFFERS_PROCESSED));
	alSourceStop(source);
	alDeleteSources(1, &source);
	alDeleteBuffers(1, &buffer);
	Close();
}

} // namespace

int main(int argc, char **argv) {
	if (argc < 5) return 2;
	const auto shard = atoi(argv[3]), shards = atoi(argv[4]);
	if (std::string(argv[1]) == "live") {
		if (!shard) Live();
		return 0;
	}
	auto index = 0;
	for (const auto [frequency, channels] : { std::pair(48000, 2), std::pair(44100, 2), std::pair(48000, 1) }) {
		for (const auto format : { AL_FORMAT_MONO8, AL_FORMAT_MONO16, AL_FORMAT_STEREO8, AL_FORMAT_STEREO16 }) {
			for (const auto rate : { 48000, 44100, 22050 }) {
				if (index++ % shards == shard) Mixer(frequency, channels, format, rate);
			}
		}
	}
	return 0;
}
