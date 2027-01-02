#!/bin/bash
# Compares random passwords with the original: records them, runs the test, and puts the file back.
#   app/data/fixtures/seeds.sh 100 11 12 13 14 15   # 100 with each seed
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
cd "$here/../../.."
count=$1; shift
file=$here/password_random.txt
old=$(mktemp)
cp "$file" "$old"
trap 'cp "$old" "$file"; rm "$old"' EXIT
for seed in "$@"; do
    tools/original td_mtproto,td_scheme,core/core_cloud_password.cpp "$here/password.cpp" random "$seed" "$count" 2>/dev/null
done > "$file"
wc -l < "$file"
blood test app -k "passwords: random"
