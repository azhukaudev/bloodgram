#!/bin/bash
# Makes the media files of the proof with Homebrew's ffmpeg: every format the app plays, turned, with alpha,
# with tags and a cover, cut off and damaged. The pictures and the sound are made up.
#   native/proof/media_corpus.sh <folder>
set -euo pipefail
mkdir -p "$1"
cd "$1"
make() { SVT_LOG=1 ffmpeg -nostdin -v error -y -threads 2 "${@:1:$#-1}" -fflags +bitexact "${@: -1}" & }
flags=(-flags:v +bitexact -flags:a +bitexact -map_metadata -1)
picture=(-f lavfi -i "testsrc2=size=322x182:rate=25:duration=2")
tone=(-f lavfi -i "sine=frequency=440:sample_rate=44100:duration=2.3")
stereo=(-f lavfi -i "aevalsrc=0.4*sin(880*t)|0.3*sin(1320*t):sample_rate=48000:duration=2.3")
alpha="testsrc2=size=130x96:rate=30:duration=1,format=yuva420p,geq=lum='p(X,Y)':cb='p(X,Y)':cr='p(X,Y)':a='mod(X*3+N*9,256)'"

make "${picture[@]}" "${stereo[@]}" "${flags[@]}" -c:v libx264 -bf 2 -g 20 -pix_fmt yuv420p -c:a aac -movflags +faststart h264.mp4
make "${picture[@]}" "${flags[@]}" -c:v libx264 -pix_fmt yuv420p10le ten_bits.mp4
make "${picture[@]}" "${flags[@]}" -c:v libx264 -pix_fmt yuvj420p -color_range pc full_range.mp4
make "${picture[@]}" "${flags[@]}" -c:v libx265 -x265-params log-level=none:pools=2 -tag:v hvc1 -pix_fmt yuv420p hevc.mp4
make "${picture[@]}" "${flags[@]}" -c:v libsvtav1 -svtav1-params "lp=2" -pix_fmt yuv420p av1.mp4
make "${picture[@]}" "${stereo[@]}" "${flags[@]}" -c:v libvpx -b:v 300k -c:a libopus vp8.webm
make "${picture[@]}" "${flags[@]}" -c:v libvpx-vp9 -b:v 300k vp9.webm
make -f lavfi -i "$alpha" "${flags[@]}" -c:v libvpx-vp9 -auto-alt-ref 0 -b:v 200k alpha.webm
wait
make "${picture[@]}" "${flags[@]}" -c:v mpeg4 mpeg4.mp4
make "${picture[@]}" "${flags[@]}" -vf "scale=160:90" animation.gif
make "${tone[@]}" "${flags[@]}" -c:a libmp3lame mono.mp3
make "${stereo[@]}" "${flags[@]}" -c:a flac sound.flac
make "${stereo[@]}" "${flags[@]}" -c:a alac sound.m4a
make "${tone[@]}" "${flags[@]}" -c:a pcm_s16le mono16.wav
make "${tone[@]}" "${flags[@]}" -c:a pcm_u8 mono8.wav
make "${stereo[@]}" "${flags[@]}" -c:a pcm_u8 stereo8.wav
make "${stereo[@]}" "${flags[@]}" -c:a pcm_s16le stereo16.wav
make "${stereo[@]}" "${flags[@]}" -c:a pcm_f32le float.wav
make "${tone[@]}" "${flags[@]}" -ar 48000 -c:a libopus -b:a 24k voice.ogg
make "${stereo[@]}" "${flags[@]}" -c:a aac sound.aac
make -f lavfi -i "aevalsrc=0.2*sin(880*t)|0.2*sin(990*t)|0.2*sin(1100*t)|0.1*sin(100*t)|0.2*sin(1320*t)|0.2*sin(1540*t):c=5.1:s=48000:d=1.2" "${flags[@]}" -c:a flac six_channels.flac
make "${picture[@]}" "${flags[@]}" -frames:v 1 cover.png
wait
make -display_rotation 90 -i h264.mp4 -c copy turned.mp4
make -display_rotation 180 -i hevc.mp4 -c copy turned_hevc.mp4
make -ss 0.7 -i h264.mp4 -c copy edit_list.mp4
make -i h264.mp4 -c copy -movflags +frag_keyframe+empty_moov fragments.mp4
make -i h264.mp4 -c copy matroska.mkv
make -i mono.mp3 -i cover.png -map 0 -map 1 -c:a copy -c:v png -disposition:v attached_pic -id3v2_version 3 \
    -metadata title="Title Ёж 𝄞" -metadata artist="Artist" -metadata album="Album" song.mp3
make -i sound.m4a -i cover.png -map 0 -map 1 -c:a copy -c:v mjpeg -pix_fmt yuvj420p -disposition:v attached_pic \
    -metadata title="Song" -metadata artist="Someone" song.m4a
wait
rm cover.png

# damage <from> <to> <first byte> <step>: overwrites single bytes, always the same ones.
damage() {
    python3 -I - "$@" <<'P'
import sys
data = bytearray(open(sys.argv[1], 'rb').read())
for at in range(int(sys.argv[3]), len(data), int(sys.argv[4])):
    data[at] ^= (at * 73 + 41) & 0xFF
open(sys.argv[2], 'wb').write(data)
P
}
for file in h264.mp4 fragments.mp4 vp9.webm animation.gif mono.mp3 voice.ogg sound.flac song.m4a stereo16.wav; do
    head -c $(($(stat -f %z "$file") * 2 / 3)) "$file" > "cut_$file"
    damage "$file" "damaged_$file" 3000 1777
done
damage h264.mp4 header_h264.mp4 40 97
damage voice.ogg header_voice.ogg 5 61
: > empty.mp4
printf 'not a media file at all, only text\n' > text.mp3
printf '#EXTM3U\n#EXT-X-TARGETDURATION:1\n#EXTINF:1,\nfile:///etc/hosts\n' > list.mp3
