#!/bin/bash
# native/proof/broken.sh <proof> <media|image|lottie> <rounds> <file>: says what a sanitizer found, or nothing. For tools/sanitize.
log=$(mktemp); trap 'rm -f "$log" "$log.list"' EXIT
echo "$4" > "$log.list"
perl -e 'alarm shift; exec @ARGV' 600 "$1" damaged "$2" "$log.list" 0 1 1 "$3" > "$log" 2>&1
code=$?
[ $code = 0 ] && ! grep -aqE 'runtime error:|ERROR: AddressSanitizer' "$log" || { echo "$4: exit $code"; grep -avE '^\[' "$log" | head -40; }
