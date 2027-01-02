#!/bin/bash
# Runs the same work through the doors from Blood and through the libraries from C, and compares the output.
#   native/prove.sh rust|media|audio|image
# The corpora are in the lab, so this needs the lab. `blood test native.proof` checks a small part of the same
# work against pkg/native/proof/fixtures/<area>/*.lines, which this script writes from the C side.
set -euo pipefail
cd "$(dirname "$0")/.."
PATH="$HOME/.blood/bin:$PATH"

L="$HOME/.config/bloodgram/lab/oracle/Libraries"
original="$HOME/.config/bloodgram/original"
shards=$(sysctl -n hw.perflevel0.logicalcpu)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

# compare <area> <what> <list>
compare() {
    local side i jobs=() c="$work/$1-$2.c" blood="$work/$1-$2.blood"
    for side in c blood; do
        for ((i = 0; i < shards; i++)); do
            if [ $side = c ]; then "$work/$1" "$2" "$3" $i "$shards" > "$c.$i" & else "$work/proof" "$1" "$2" "$3" $i "$shards" > "$blood.$i" & fi
            jobs+=($!)
        done
        for i in "${jobs[@]}"; do wait "$i" || { echo "$1 $2: a $side run failed" >&2; exit 1; }; done
        jobs=()
    done
    for ((i = 0; i < shards; i++)); do
        cmp "$c.$i" "$blood.$i" || { diff "$c.$i" "$blood.$i" | head -6; exit 1; }
    done
    cat "$c".* > "$c"
    [ -s "$c" ] || { echo "$1 $2: nothing ran" >&2; exit 1; }
    echo "$1 $2: $(wc -l < "$c" | tr -d ' ') lines equal, sha256 of all $(shasum -a 256 "$c" | cut -c1-16)"
}

# lines <area> <what> <file...>: writes the fixture's expected lines.
lines() {
    local out="pkg/native/proof/fixtures/$1/$2"
    printf '%s\n' "${@:3}" > "$out.list"
    "$work/$1" "$2" "$out.list" 0 1 > "$out.lines"
}

build() {
    native/build.sh "$1"
    xcrun clang++ -arch arm64 -std=c++20 -O2 -Wall -Werror native/proof/"$1".cpp -o "$work/$1" "${@:2}"
    build_proof
}

build_proof() { tools/heavy blood build native.proof.main -o "$work/proof"; }

prove_rust() {
    local include="$L/local/include"
    build rust -I "$include/tlottie" -I "$include/tmarkdown" -I "$include/tmath" -Wno-missing-field-initializers \
        "$L/local/lib/libtdesktop_rust.a" -framework CoreFoundation -liconv -lz
    native/proof/files.sh lottie > "$work/lottie.txt"
    ls "$L"/tmarkdown/corpus/*.mdc > "$work/markdown.txt"
    for file in "$L"/tmath/corpus/*.jsonl; do
        python3 native/proof/tex_records.py "$file" "$work/$(basename "$file").records"
        echo "$work/$(basename "$file").records" >> "$work/math.txt"
    done
    local f=pkg/native/proof/fixtures/rust
    lines rust lottie $f/*.tgs $f/skin.json
    lines rust markdown $f/markdown.records
    lines rust math $f/math.records
    compare rust lottie "$work/lottie.txt"
    compare rust markdown "$work/markdown.txt"
    compare rust math "$work/math.txt"
}

# The reference is the original's own compiled code: tools/original links it, and the program copies itself out.
prove_media() {
    local a=media/audio list="$work/media.txt" f=pkg/native/proof/fixtures/media what
    native/build.sh media
    tools/original $a/media_audio_ffmpeg_loader.cpp,$a/media_child_ffmpeg_loader.cpp,$a/media_audio_loader.cpp \
        native/proof/media.cpp install "$work/media" 2> "$work/link.log" || { cat "$work/link.log" >&2; exit 1; }
    build_proof
    native/proof/media_corpus.sh "$work/corpus"
    native/proof/files.sh media "$work/corpus" > "$list"
    for what in probe video sound write; do
        lines media $what $f/*.{mp4,mp3,ogg,webm}
        compare media $what "$list" 2> "$work/$what.log" || { tail -5 "$work/$what.log" >&2; exit 1; }
    done
}

# The reference reads and writes with the original's own Qt. It also makes the files no tool here can write.
# Files we write must be equal. Pictures we read come from ImageIO, so there the script says how far they are.
prove_image() {
    local f=pkg/native/proof/fixtures/image c="$work/pictures" p=/System/Library/ColorSync/Profiles what n=0 file
    native/build.sh image
    tools/original td_ui native/proof/image.cpp install "$work/image" 2> "$work/link.log" || { cat "$work/link.log" >&2; exit 1; }
    build_proof
    mkdir "$c" "$work/raw"
    "$work/image" make "$c"
    python3 native/proof/image_corpus.py "$c"
    cmp "$c/srgb.icc" $f/srgb.icc
    {
        ls "$c"/*.{jpg,webp,avif,heic,jxl} "$c"/work/*.png
        native/proof/files.sh image
    } | while IFS= read -r file; do printf '%s\t%s/raw/%05d.raw\n' "$file" "$work" $((n++)); done > "$work/read.txt"
    grep "$c/[^/]*\.\(jpg\|webp\)	" "$work/read.txt" | cut -f2 | sed "s#\$#	$f/srgb.icc#" > "$work/write.txt"
    { ls "$c"/*.jpg; find "$original"/Telegram/Resources "$L"/mozjpeg/testimages -name '*.jp*g'; } > "$work/progressive.txt"

    for file in $f/*.{jpg,webp,avif,heic,jxl}; do printf '%s\t%s.raw\n' "$file" "$file"; done > "$work/fixtures.txt"
    "$work/image" read "$work/fixtures.txt" 0 1
    lines image write $f/{turned.jpg,alpha.webp}.raw"	$f/srgb.icc"
    lines image progressive $f/{turned,cut}.jpg 2> /dev/null

    each image read "$work/read.txt"
    each proof image read "$work/read.txt" > "$work/read.result"
    how_close "whole files" "/pictures/\(cut\|hurt\)" -v
    how_close "cut off and damaged" "/pictures/\(cut\|hurt\)"
    cp "$work/read.result" "${TMPDIR:-/tmp}/redgram-image-read.txt"
    echo "each picture: ${TMPDIR:-/tmp}/redgram-image-read.txt"
    for what in write progressive; do
        compare image $what "$work/$what.txt" 2> "$work/$what.log" || { tail -5 "$work/$what.log" >&2; exit 1; }
    done
}

# each <program> <arguments>: one run for each shard.
each() {
    local i jobs=()
    for ((i = 0; i < shards; i++)); do
        "$work/$1" "${@:2}" $i "$shards" 2> /dev/null > "$work/each.$i" & jobs+=($!)
    done
    for i in "${jobs[@]}"; do wait "$i" || { echo "$*: a run failed" >&2; exit 1; }; done
    cat "$work"/each.*
    rm "$work"/each.*
}

how_close() {
    grep ${3:-} "$2" "$work/read.result" | awk -v what="$1" '
        { n[$1]++ }
        $1 == "both" { all++; if ($2 <= 3) near++; if ($3 <= 1000) even++; if ($4 != "-") other[$4]++ }
        END {
            printf "image read, %s:", what
            for (k in n) printf " %s %d", k, n[k]
            printf "; of both: %d differ by 3 at most, %d by 1 on average", near, even
            for (k in other) printf ", other %s %d", k, other[k]
            print ""
        }'
}

prove_audio() {
    build audio -DAL_LIBTYPE_STATIC -DAL_ALEXT_PROTOTYPES -I "$L/local/include/AL" "$L/local/lib/libopenal.a" \
        -framework AudioToolbox -framework AudioUnit -framework CoreAudio -framework CoreFoundation -framework ApplicationServices
    : > "$work/none"
    lines audio mixer
    compare audio mixer "$work/none"
    compare audio live "$work/none"
}

for area in "$@"; do "prove_$area"; done
