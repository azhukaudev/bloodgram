// What the original's recorder makes of sound that is always the same: `tape.txt`. The device is ours, everything behind it is the
// original's.
//   tools/original media/audio/media_audio_loader.cpp,ffmpeg/ffmpeg_utility.cpp,td_ui app/voice/fixtures/tape.cpp > app/voice/fixtures/tape.txt
#include "stdafx.h"
#include "base/timer.h"
#include "ffmpeg/ffmpeg_utility.h"
#include "media/audio/media_audio_capture_common.h"
#include "media/audio/media_audio_ffmpeg_loader.h"
#include "media/audio/media_audio_track.h"
#include "webrtc/webrtc_environment.h"
#include <al.h>
#include <alc.h>
#include <QtCore/QCoreApplication>
#include <cstdio>
#include <numbers>
#include <numeric>

namespace {

std::vector<short> Waiting;

ALCdevice *Open(const char*, unsigned, int, int) { return reinterpret_cast<ALCdevice*>(&Waiting); }
void Nothing(ALCdevice*) {}
void Count(ALCdevice*, int, int, int *to) { *to = int(Waiting.size()); }
void Take(ALCdevice*, void *to, int count) {
	memcpy(to, Waiting.data(), count * sizeof(short));
	Waiting.clear();
}
int NoError(ALCdevice*) { return ALC_NO_ERROR; }

} // namespace

#define alcCaptureOpenDevice Open
#define alcCaptureStart Nothing
#define alcCaptureStop Nothing
#define alcCaptureCloseDevice Nothing
#define alcCaptureSamples Take
#define alcGetIntegerv Count
#define alcGetError NoError
#define private public
#include "media/audio/media_audio_capture.cpp"
#undef private

namespace Logs {

bool DebugEnabled() { return false; }
bool started() { return true; }
bool WritingEntry() { return false; }
void writeMain(const QString &v) { fprintf(stderr, "%s\n", v.toUtf8().constData()); }
void writeDebug(const QString &v) {}

} // namespace Logs

namespace Media::Audio {

Instance &Current() { Unexpected("No device is chosen here."); }

} // namespace Media::Audio

namespace {

// `tone` of tape_tests.blood.
struct Tone {
	unsigned state = 7;
	int at = 0;
	int quiet = 0;

	short next() {
		state = state * 1103515245u + 12345u;
		const auto noise = int((state >> 16) & 0xFFFF) - 32768;
		const auto loud = (at / 4800) * 13 % 65;
		const auto i = at++;
		if (i < quiet) return 0;
		return short(700 + noise * loud / 200 + ((i / 60) % 2 ? 3000 : -3000) * loud / 64);
	}
};

// The number of the stream is random, and so are the check sums with it.
QByteArray Plain(QByteArray file) {
	for (auto i = 0; i + 27 <= file.size() && file.mid(i, 4) == "OggS";) {
		for (auto k = 14; k != 18; ++k) file[i + k] = 0;
		for (auto k = 22; k != 26; ++k) file[i + k] = 0;
		const auto count = uchar(file[i + 26]);
		auto size = 27 + count;
		for (auto k = 0; k != count; ++k) size += uchar(file[i + 27 + k]);
		i += size;
	}
	return file;
}

void Show(const char *name, const Media::Capture::Result &r) {
	const auto file = Plain(r.bytes);
	auto hash = 14695981039346656037ull;
	for (const auto byte : file) hash = (hash ^ uchar(byte)) * 1099511628211ull;
	printf("%s %lld %lld %016llx ", name, (long long)r.duration, (long long)file.size(), hash);
	for (const auto value : r.waveform) printf("%02x", uchar(value));
	printf("\n");
}

struct Machine {
	Media::Capture::Instance::Inner inner = QThread::currentThread();
	Tone tone;
	std::string levels;

	Machine() {
		inner.start({}, [=, this](Media::Capture::Update u) {
			levels += ' ' + std::to_string(u.samples) + ':' + std::to_string(u.level);
		}, [] { printf("failed\n"); }, nullptr, nullptr);
	}
	// The device gives as many as have come since the last time.
	void hear(int samples) {
		for (auto turn = 0; samples > 0; ++turn) {
			const auto count = std::min(samples, 2400 + turn * 977 % 1300);
			for (auto i = 0; i != count; ++i) Waiting.push_back(tone.next());
			samples -= count;
			inner.process();
		}
	}
	void stop(const char *name) {
		inner.stop([&](Media::Capture::Result &&r) { Show(name, r); });
	}
};

} // namespace

int main(int argc, char *argv[]) {
	const auto app = QCoreApplication(argc, argv);
	for (const auto &[name, samples] : { std::pair("less", 47999), std::pair("second", 48000), std::pair("some", 160001) }) {
		auto m = Machine();
		m.hear(samples);
		m.stop(name);
		printf("levels%s\n", m.levels.c_str());
	}
	{
		auto m = Machine();
		m.tone.quiet = 5000;
		m.hear(60000);
		m.stop("late");
	}
	{
		auto m = Machine();
		m.hear(100000);
		m.inner.pause(true, [](Media::Capture::Result &&r) { Show("held", r); });
		m.inner.pause(false, nullptr);
		m.hear(70000);
		m.stop("on");
	}
}
