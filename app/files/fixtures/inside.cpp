// What the original finds in songs and films before it sends them. `inside_tests.blood` looks at the same files:
//   P=media/audio/media_audio.cpp,media/audio/media_audio_ffmpeg_loader.cpp,media/audio/media_audio_loader.cpp
//   P=$P,media/clip/media_clip_reader.cpp,media/clip/media_clip_ffmpeg.cpp,media/clip/media_clip_implementation.cpp
//   P=$P,media/clip/media_clip_check_streaming.cpp,core/file_location.cpp,ffmpeg/ffmpeg_utility.cpp,td_ui
//   tools/original $P app/files/fixtures/inside.cpp $PWD $(cut -d' ' -f1 app/files/fixtures/inside.txt)
#include "stdafx.h"
#include "data/data_types.h"
#include "media/clip/media_clip_reader.h"
#include "media/audio/media_audio.h"
#include "ui/chat/attach/attach_prepare.h"
#include <QtCore/QCoreApplication>
#include <cstdio>
int main(int argc, char *argv[]) {
	for (auto i = 2; i != argc; ++i) {
		const auto path = QString::fromUtf8(argv[1]) + '/' + argv[i];
		const auto film = v::get<Ui::PreparedFileInformation::Video>(Media::Clip::PrepareForSending(path, QByteArray()).media);
		const auto song = v::get<Ui::PreparedFileInformation::Song>(Media::Player::PrepareForSending(path, QByteArray()).media);
		printf("%s film %lld %dx%d sound %d streams %d gif %d song %lld %dx%d [%s] [%s]\n", argv[i],
			(long long)film.duration, film.thumbnail.width(), film.thumbnail.height(), film.hasAudio, film.supportsStreaming, film.isGifv,
			(long long)song.duration, song.cover.width(), song.cover.height(), song.title.toUtf8().constData(), song.performer.toUtf8().constData());
	}
}
