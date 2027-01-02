#!/bin/bash
# Compares what the search asks with what the original asks, for keys and answers at random: plays each seed here, then in the
# scripted original of the lab (about 45 s, four at a time or JOBS=1), and runs the test on what that one asked.
#   app/search/fixtures/typing.sh 11 12 13 14 15          # compares
#   KEEP=1 app/search/fixtures/typing.sh 1 2 3            # and makes these the files of the test
set -euo pipefail
cd "$(dirname "$0")/../../.."
export lab=${BLOODGRAM_LAB:-$HOME/.config/bloodgram/lab}/oracle work=$(mktemp -d)
one() {
    REDGRAM_ORIGINAL=$work blood test app/search -k "somebody types for the original" --seeds "$1:1" > "$work/$1.log" 2>&1 &&
    "$lab/run.py" "$work/$1.json" --runs 1 --out "$work/run$1" > "$work/$1.log" 2>&1 &&
    python3 -I app/search/fixtures/typing.py "$work/$1.keys" "$work/run$1/run1/evidence/timeline.tsv" > "$work/typing_$1.txt" 2> "$work/$1.log" || { rm -f "$work/typing_$1.txt"; echo "seed $1:"; cat "$work/$1.log"; exit 1; }
    cat "$work/$1.log"
    rm -rf "$work/run$1"
}
export -f one
printf '%s\n' "$@" | xargs -P "${JOBS:-4}" -I SEED bash -c 'one SEED'
if [ -n "${KEEP:-}" ]; then
    rm -f app/search/fixtures/typing_*.txt
    cp "$work"/typing_*.txt app/search/fixtures/
fi
REDGRAM_ORIGINAL=$work blood test app/search -k "typing asks what the original asks" --show-output
