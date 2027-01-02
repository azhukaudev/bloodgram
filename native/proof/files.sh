#!/bin/bash
# native/proof/files.sh media|image|lottie [<folder of media_corpus.sh>]: the files of the original and of its libraries, one in a line.
L="$HOME/.config/bloodgram/lab/oracle/Libraries"
original="$HOME/.config/bloodgram/original"
case $1 in
    media) ls "$2"/* "$original"/Telegram/Resources/sounds/*.mp3 "$L"/tg_owt/src/sdk/objc/unittests/foreman.mp4 ;;
    image)
        find "$original"/Telegram/Resources "$L"/qt_*/qtbase/tests/auto/gui/image "$L"/qt_*/qtimageformats/tests "$L"/libavif/{tests/data,android_jni} \
            "$L"/libheif/{tests,fuzzing,examples} "$L"/libjxl/testdata "$L"/mozjpeg/testimages -type f \
            \( -name '*.jp*g' -o -name '*.webp' -o -name '*.png' -o -name '*.gif' -o -name '*.bmp' -o -name '*.avif*' -o -name '*.hei*' -o -name '*.jxl' -o -path '*corpus*' \) | sort ;;
    lottie) find "$original/Telegram/Resources/animations" -name '*.tgs' | sort ;;
esac
