#!/bin/bash
# Fills pkg/native/<area>/vendor/lib (not in git): pinned archives plus the door from native/doors/<area>.
#   native/build.sh            every area
#   native/build.sh crypto     one area
#   native/build.sh --sanitize asan|tsan [area]...
#                              the same with the sanitizers of Clang in the libraries and in the doors, for tools/sanitize. All of it
#                              stays in ~/.cache/bloodgram/sanitized/asan|tsan; what the program links is not touched.
#
# With BLOODGRAM_SOURCES, a missing library is built from the sources in that folder and not from the addresses in native/pins.toml:
# the archive that lies beside each release, unpacked. The compiler of Rust and the build tools still come from the network.
#
# The archives come from the first of these folders that exists:
#   $REDGRAM_LIBRARIES
#   ~/.config/bloodgram/lab/oracle/Libraries
#   ~/.cache/bloodgram/Libraries, where a missing library is cloned and built as native/pins.toml says
# A library whose hash in native/pins.toml is `source` is never taken from the lab: it is built in the last folder.
set -euo pipefail
cd "$(dirname "$0")/.."

# The libraries keep the real folder that they were built in, and `nameless` has to find it there. So no links here.
real() { (cd "$1" 2>/dev/null && pwd -P) || echo "$1"; }

lab=$(real "$HOME/.config/bloodgram/lab/oracle/Libraries")
cache=$(real "$HOME/.cache/bloodgram/Libraries")
libraries="${REDGRAM_LIBRARIES:-$([ -d "$lab" ] && echo "$lab" || echo "$cache")}"

into=pkg/native checks=
[ "${1:-}" != --sanitize ] || {
    case "${2:-}" in
        # The runtime of ASan has the one of UBSan inside, so both look at one build.
        asan) checks="-fsanitize=address,undefined -fno-sanitize=function" ;;
        tsan) checks="-fsanitize=thread" ;;
        *) echo "native/build.sh: --sanitize asan or tsan" >&2; exit 1 ;;
    esac
    libraries="$HOME/.cache/bloodgram/sanitized/$2" into="$HOME/.cache/bloodgram/sanitized/$2/native"
    checks="$checks -fno-omit-frame-pointer -g1"
    sanitizer=$2
    shift 2
}

sources="${BLOODGRAM_SOURCES:+$(cd "$BLOODGRAM_SOURCES" && pwd)}"

die() { echo "native/build.sh: $*" >&2; exit 1; }

# pin <library> <key>
pin() {
    awk -v section="[$1]" -v key="$2" '
        /^\[/ { on = ($0 == section) }
        on && text { if ($0 == "\"\"\"") exit; print; next }
        on && $0 == key " = \"\"\"" { text = 1; next }
        on && index($0, key " = \"") == 1 { sub(/^[^"]*"/, ""); sub(/"$/, ""); print; exit }
    ' native/pins.toml
}

# Gets the pinned source of <library> into the libraries folder, after the libraries it needs beside it.
fetch() {
    local lib=$1 dir="$libraries/$1" other from
    for other in $(pin "$lib" needs); do
        [ "$(cat "$libraries/$other/.redgram-source" 2>/dev/null)" = "$(pin "$other" commit)" ] || fetch "$other"
    done
    rm -rf "$dir"
    git init -q "$dir"
    [ -z "$(pin "$lib" source)" ] || {
        from=$(pin "$lib" source)
        git -C "$dir" remote add origin "${sources:+file://}${sources:-$from}${sources:+/$lib.git}"
        git -C "$dir" fetch -q --depth 1 origin "$(pin "$lib" commit)"
        GIT_LFS_SKIP_SMUDGE=1 git -C "$dir" checkout -q FETCH_HEAD
    }
    [ -z "$(pin "$lib" file)" ] || {
        from=$(pin "$lib" file)
        curl -fsSL -o "$dir.tar.gz" "${sources:+file://}${sources:-${from%/*}}/${from##*/}"
        [ "$(shasum -a 256 "$dir.tar.gz" | cut -d' ' -f1)" = "$(pin "$lib" sha256)" ] || die "${from##*/} is not the pinned file"
        tar -xzf "$dir.tar.gz" -C "$dir" --strip-components=1
        rm "$dir.tar.gz"
    }
    recipe "$lib" prepare
    # What is ours comes last, on top of what the original changes. One that does not fit any more ends the build.
    for other in $(ours "$lib"); do git -C "$dir" apply "$PWD/$other" || die "$other does not fit $lib"; done
    pin "$lib" commit > "$dir/.redgram-source"
}

# ours <library>: our changes of it, in order.
ours() { [ ! -d "native/patches/$1" ] || find "native/patches/$1" -name '*.patch' | sort; }

# recipe <library> <key>: runs shell commands from pins.toml inside the clone.
recipe() {
    local dir="$libraries/$1" text
    text=$(pin "$1" "$2")
    [ -n "$text" ] || return 0
    [ -z "$checks" ] || [ "$2" != build ] || text=$(in_c "$text" "$(pin "$1" plain)")
    (
        cd "$dir"
        export USED_PREFIX="$libraries/local" MIN_VER="-mmacosx-version-min=12.0" JOBS="-j$(sysctl -n hw.ncpu)"
        export UNGUARDED="-Werror=unguarded-availability-new"
        export THIRDPARTY_DIR="$libraries/ThirdParty" MACOSX_DEPLOYMENT_TARGET=12.0
        [ -z "$checks" ] || export PATH="$libraries/bin:$PATH" THIRDPARTY_DIR="$cache/ThirdParty"
        # Rust has no switch for this in a release, and its ASan counts its versions otherwise than Apple's.
        [ "${sanitizer:-}" != asan ] || export RUSTC_BOOTSTRAP=1 RUSTFLAGS="-Zsanitizer=address -Cllvm-args=-asan-guard-against-version-mismatch=0"
        "$OLDPWD/tools/heavy" bash -euo pipefail -c "$text" > "$2.log" 2>&1
    ) || die "$1 failed, see $dir/$2.log"
}

# in_c <build> <words>: the same build without assembly, which no sanitizer sees. `plain` in native/pins.toml has the words.
in_c() {
    [ -z "$2" ] || grep -qE '^(cmake -B|.*[^a-z]cmake -B|meson setup|\./[Cc]onfigure)' <<< "$1" || die "no place for $2"
    awk -v words="$2" '!done && match($0, /cmake -B [^ ]+|meson setup|\.\/[Cc]onfigure/) {
        end = RSTART + RLENGTH; $0 = substr($0, 1, end - 1) " " words substr($0, end); done = 1
    } { print }' <<< "$1"
}

# compilers: `cc` and its other names with the sanitizers, for the recipes, and `blood-cc` for BLOOD_CC, which takes the archives from
# here in place of those of the checkout.
compilers() {
    local name
    mkdir -p "$libraries/bin"
    for name in cc gcc clang c++ g++ clang++; do
        printf '#!/bin/sh\nexec /usr/bin/%s %s "$@"\n' "$([[ $name = *++ ]] && echo clang++ || echo clang)" "$checks" > "$libraries/bin/$name"
    done
    cat > "$libraries/bin/blood-cc" <<END
#!/bin/bash
for a; do
    case "\$a" in -L*/pkg/native/*/vendor/lib) a="-L$into/\${a##*/pkg/native/}" ;; esac
    all+=("\$a")
done
exec /usr/bin/clang "\${all[@]}"
END
    chmod +x "$libraries"/bin/*
}

# Builds a library from its pinned source. Never inside the lab: others compare against that folder.
from_source() {
    [ "$libraries" != "$lab" ] || die "$1 is missing from the lab"
    [ -n "$(pin "$1" build)" ] || die "native/pins.toml does not say how to build $1"
    echo "building $1 from source in $libraries/$1"
    mkdir -p "$libraries"
    fetch "$1"
    recipe "$1" build
    named "$1"
    made_of "$1" > "$libraries/$1/.redgram-built"
}

# named <library>: somebody compares `version` with the newest release, so it has to be what the source calls itself. A number of
# commits after it, as in 8.1.4-54, is not checked: that needs the whole history.
named() {
    local version file
    version=$(pin "$1" version) file=$(pin "$1" says)
    [ -z "$file" ] || sed 's/\./_/g' "$libraries/$1/$file" | grep -qwF -- "$(sed 's/-.*//; s/\./_/g' <<< "$version")" || die "$1 is not $version, see $libraries/$1/$file"
}

# made_of <library>: another recipe, another change or another commit of what it needs gives another line.
made_of() {
    local lib key
    for lib in "$1" $(pin "$1" needs) $(pin "$1" links); do
        for key in archives commit sha256 prepare build ${checks:+plain}; do pin "$lib" $key; done
        for key in $(ours "$lib"); do cat "$key"; done
    done | { cat; [ -z "$checks" ] || echo "$checks"; } | shasum -a 256 | cut -d' ' -f1
}

# home <library>: the folder that it comes from.
home() {
    [ "$libraries" != "$lab" ] || [[ "$(pin "$1" archives)" != *=source ]] || { echo "$cache"; return; }
    echo "$libraries"
}

# take <library> <area>: checks the archives of a library and copies them. A copy shares its disk blocks.
take() {
    local lib=$1 out="$into/$2/vendor/lib" entry file libraries=$libraries built
    libraries=$(home "$lib")
    built="$libraries/$lib/.redgram-built"
    [ ! -s "$built" ] || [ "$(cat "$built")" = "$(made_of "$lib")" ] || from_source "$lib"
    for entry in $(pin "$lib" archives); do
        file="$libraries/${entry%=*}"
        [ -f "$file" ] || from_source "$lib"
        [ -f "$file" ] || die "$lib did not make $file"
        if [ -s "$built" ]; then
            [ "${entry#*=}" = source ] || echo "$lib: built here from source, so its hash differs from the pinned one"
        elif [ "$(shasum -a 256 "$file" | cut -d' ' -f1)" != "${entry#*=}" ]; then
            die "$file is not the pinned archive"
        fi
        [ -z "$checks" ] || { put "$file" "$out/$(basename "$file")"; [ "$lib-$sanitizer" = tdesktop_rust-tsan ] || checked "$file"; continue; }
        put "$(nameless "$file")" "$out/$(basename "$file")"
    done
}

# checked <archive>: a sanitizer says nothing about code that was built without it.
# The Rust libraries are not built for TSan: their standard library would have to be built, too, and they start no threads.
checked() {
    [ "$(nm -u "$1" 2>/dev/null | grep -c "^___${sanitizer}_")" -gt 0 ] || die "$1 was built without $sanitizer"
}

# nameless <archive>: prints where the same archive is without the folder that it was built in, and without the person's home
# folder. The libraries keep them for messages, and OpenSSL looks there for its settings. /var/empty belongs to the system and
# stays empty. The length has to be the same: nothing in the archive moves. All checkouts share the blocks of one copy.
nameless() {
    local copy
    copy="$HOME/.cache/bloodgram/nameless-1/$(shasum -a 256 "$1" | cut -d' ' -f1)/$(basename "$1")"
    [ -f "$copy" ] || {
        mkdir -p "$(dirname "$copy")"
        LC_ALL=C perl -0777 -pe '
            BEGIN { ($folder, $home) = (shift, shift) }
            sub empty { my $n = length($_[0]); $n < 10 ? "/" x $n : "/var/empty" . "/" x ($n - 10) }
            for my $path ($folder, $home) { my $to = empty($path); s/\Q$path\E/$to/g }
        ' "$libraries" "$HOME" "$1" > "$copy.$$"
        [ "$(stat -f %z "$1")" = "$(stat -f %z "$copy.$$")" ] || die "$1 changed its size"
        mv "$copy.$$" "$copy"
    }
    echo "$copy"
}

# put <from> <to>: leaves an equal file alone, so nothing relinks.
put() {
    mkdir -p "$(dirname "$2")"
    cmp -s "$1" "$2" || { rm -f "$2"; cp -c "$1" "$2" 2>/dev/null || cp "$1" "$2"; }
}

# door <area> <flags>: compiles native/doors/<area> into librg_<area>.a.
door() {
    local area=$1 work file objects=(); shift
    work=$(mktemp -d)
    for file in native/doors/"$area"/*.{c,cpp,mm}; do
        [ -f "$file" ] || continue
        objects+=("$work/$(basename "$file").o")
        xcrun clang -arch arm64 -mmacosx-version-min=15.0 -O2 -Wall -Wextra -Werror $checks "$@" -c "$file" -o "${objects[${#objects[@]}-1]}"
    done
    ZERO_AR_DATE=1 xcrun libtool -static -D -o "$work/door.a" "${objects[@]}"
    [ -z "$checks" ] || checked "$work/door.a"
    put "$work/door.a" "$into/$area/vendor/lib/librg_$area.a"
    rm -rf "$work"
}

area_crypto() {
    take openssl3 crypto
    door crypto -std=c11 -Wno-deprecated-declarations -I "$libraries/openssl3/include"
}

area_rust() {
    take tdesktop_rust rust
    local include="$libraries/local/include"
    door rust -std=c++20 -Wno-missing-designated-field-initializers -I "$include/tlottie" -I "$include/tmarkdown" -I "$include/tmath"
}

area_media() {
    local lib
    for lib in opus dav1d openh264 libvpx ffmpeg; do take $lib media; done
    door media -std=c++20 -I "$(home ffmpeg)/local/include"
}

area_audio() {
    take openal-soft audio
    door audio -std=c++20 -DAL_LIBTYPE_STATIC -DAL_ALEXT_PROTOTYPES -I "$libraries/local/include/AL"
}

area_image() {
    local lib
    for lib in mozjpeg libwebp; do take $lib image; done
    door image -std=c++20 -I "$libraries/local/include"
}

area_web() { door web -std=c++20 -fobjc-arc; }

areas=(
    crypto
    rust
    media
    audio
    image
    web
)
[ -z "$checks" ] || compilers
[ $# -gt 0 ] || set -- "${areas[@]}"
for area in "$@"; do
    [ "$(type -t "area_$area")" = function ] || die "no area named $area"
    "area_$area"
    echo "$area: ready"
done
