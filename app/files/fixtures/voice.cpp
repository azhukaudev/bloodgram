// The bars that the original counts for sound files that go as voice messages. `voice_tests.blood` looks at the same files:
//   P=media/audio/media_audio.cpp,media/audio/media_audio_ffmpeg_loader.cpp,media/audio/media_audio_loader.cpp,media/media_audio_waveform.cpp
//   P=$P,core/file_location.cpp,ffmpeg/ffmpeg_utility.cpp,td_ui
//   tools/original $P app/files/fixtures/voice.cpp $PWD $(cut -d' ' -f1 app/files/fixtures/voice.txt)
#include "stdafx.h"
#include "data/data_types.h"
#include "core/file_location.h"
#include "media/audio/media_audio.h"
#include "ui/chat/attach/attach_prepare.h"
#include <cstdio>
int main(int argc, char *argv[]) {
	for (auto i = 2; i != argc; ++i) {
		const auto path = QString::fromUtf8(argv[1]) + '/' + argv[i];
		const auto song = v::get<Ui::PreparedFileInformation::Song>(Media::Player::PrepareForSending(path, QByteArray()).media);
		printf("%s %d %lld ", argv[i], song.isOggOpus, (long long)song.duration);
		if (song.isOggOpus) {
			for (const auto value : audioCountWaveform(Core::FileLocation(path), QByteArray())) printf("%02x", value);
		}
		printf("\n");
	}
}
