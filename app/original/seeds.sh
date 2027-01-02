#!/bin/bash
# Compares the requests of the data with those of the original, with random servers: plays each seed here, then in the scripted
# original of the lab (about 45 s, four at a time), and runs the test on what that one asked.
#   app/original/seeds.sh 11 12 13 14 15          # compares
#   KEEP=1 app/original/seeds.sh 1 2 3            # and makes these the files of the test
#
# About one seed in twenty has a `getPeerDialogs` without a partner. That is right: the original counts a message twice when it is told
# of it twice, and takes an old message for the newest one when the difference brings it late. We do neither.
# For the same reason a `getChannelDifference` with a range may be only ours: the late message stands behind the newer one there, the
# range runs backwards, and the original does not ask.
set -euo pipefail
cd "$(dirname "$0")/../.."
export lab=${BLOODGRAM_LAB:-$HOME/.config/bloodgram/lab}/oracle work=$(mktemp -d)
one() {
    REDGRAM_ORIGINAL=$work blood test app -k "a random server for the original" --seeds "$1:1" > "$work/$1.log" 2>&1 &&
    "$lab/run.py" "$work/$1.json" --runs 1 --out "$work/run$1" > "$work/$1.log" 2>&1 &&
    python3 app/original/merge.py "$work/$1.json" "$work/run$1/run1/evidence" > "$work/$1.txt" 2> "$work/$1.log" || { rm -f "$work/$1.txt"; echo "seed $1:"; cat "$work/$1.log"; exit 1; }
    rm -rf "$work/run$1"
}
export -f one
printf '%s\n' "$@" | xargs -P 4 -I SEED bash -c 'one SEED'
if [ -n "${KEEP:-}" ]; then
    rm -f app/original/*.txt
    cp "$work"/*.txt app/original/
fi
REDGRAM_ORIGINAL=$work blood test app -k "the same requests as the original" --show-output
