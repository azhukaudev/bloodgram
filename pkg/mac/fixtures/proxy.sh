#!/bin/bash
# Compares proxies with the original. The settings of this Mac stay as they are, and nothing leaves it.
#   pkg/mac/fixtures/proxy.sh 2000 11 12 13 14 15     2000 random settings with each seed
#   pkg/mac/fixtures/proxy.sh                         setup files from a server on this Mac, by macOS itself
set -euo pipefail
cd "$(dirname "$0")/../../.."
PATH="$HOME/.blood/bin:$PATH"
cpp=pkg/mac/fixtures/proxy.cpp
out=$(mktemp -d)
trap 'if [[ -n ${server:-} ]]; then kill $server; wait $server 2>/dev/null || true; fi; rm -rf "$out"' EXIT
if (($#)); then
    count=$1; shift
    for seed in "$@"; do tools/original td_lang $cpp "$seed" "$count" > "$out/$seed" 2> /dev/null & done
    wait
    for seed in "$@"; do
        [[ $(wc -l < "$out/$seed") -eq $count ]]
        echo "seed $seed: $(PROXY="$out/$seed" blood test mac -k "proxies are those of the original" | tail -1)"
    done
    exit
fi
python3 pkg/mac/fixtures/proxy.py > "$out/address" & server=$!
until [[ -s $out/address ]]; do sleep 0.1; done
address=$(cat "$out/address")
files=(); for f in seen tls many last name direct nothing broken gone; do files+=("$address/$f"); done
tools/original td_lang $cpp script "${files[@]}" > "$out/theirs" 2> /dev/null
SCRIPTS="$address" THEIRS="$out/theirs" blood test mac -k "setup files lead where the original goes" --show-output
