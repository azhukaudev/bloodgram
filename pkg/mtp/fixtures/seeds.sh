#!/bin/bash
# Compares random steps with the original: records them, runs the test, and puts the file back.
#   pkg/mtp/fixtures/seeds.sh 1000 11 12 13 14 15              # sessions: 1000 steps with each seed
#   FULL=1 pkg/mtp/fixtures/seeds.sh 1000 12                   # says what a session remembers, and not only its hash
#   pkg/mtp/fixtures/seeds.sh connections 100 11 12 13 14 15   # 100 connections and servers with each seed
#   pkg/mtp/fixtures/seeds.sh proxies 2000 11 12 13 14 15      # 2000 proxies with each seed
#   pkg/mtp/fixtures/seeds.sh tls 200 11 12 13 14 15           # 200 disguised connections with each seed
#   pkg/mtp/fixtures/seeds.sh names 200 11 12 13 14 15         # 200 programs that look for names, and 800 connections
#   pkg/mtp/fixtures/seeds.sh configs 200 11 12 13 14 15       # 200 programs that look for settings, and 200 for the time
#   pkg/mtp/fixtures/seeds.sh web 200 11 12 13 14 15           # 200 proxies of type "Web" with each seed
#   pkg/mtp/fixtures/seeds.sh checks 2000 11 12 13 14 15       # 2000 checks of a proxy with each seed
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
cd "$here/../../.."
what=sessions
case $1 in sessions | connections | proxies | tls | names | configs | web | checks) what=$1; shift ;; esac
steps=$1; shift
pairs=()
for seed in "$@"; do pairs+=("$seed" "$steps"); done
case $what in
    sessions)
        file=$here/random.txt test="sessions: random" input='^> '
        record=(mtproto/session.cpp,mtproto/connection_resolving.cpp,td_mtproto,td_scheme "$here/session.cpp" ${FULL:+full}) ;;
    connections)
        file=$here/connect_random.txt test="random servers" input='^in '
        record=(td_mtproto,td_scheme "$here/connect.cpp") ;;
    proxies)
        file=$here/proxy_random.txt test="proxies: random" input='^proxy '
        record=(td_mtproto,td_scheme "$here/proxy.cpp") ;;
    tls)
        file=$here/tls_random.txt test="tls: random" input='^> '
        record=(td_mtproto,td_scheme "$here/tls.cpp") ;;
    names)
        file=$here/resolve_random.txt test="names: random" input='^> '
        record=(td_mtproto,td_scheme "$here/resolve.cpp") ;;
    configs)
        file=$here/config_random.txt test="configs: random" input='^> '
        record=(td_mtproto,td_scheme "$here/config.cpp") ;;
    checks)
        file=$here/check.txt test="checks: as the original" input='^> '
        record=(mtproto/mtproto_proxy_data.cpp,td_mtproto,td_scheme "$here/check.cpp") ;;
    web)
        file=$here/web_proxy_random.txt test="web proxy: random" input='^> '
        record=(mtproto/web_proxy/web_proxy_webview.cpp,mtproto/mtproto_proxy_data.cpp,td_mtproto,td_scheme "$here/web_proxy.cpp") ;;
esac
old=$(mktemp)
cp "$file" "$old"
trap 'cp "$old" "$file"; rm "$old"' EXIT
tools/original "${record[@]}" random "${pairs[@]}" > "$file" 2> /dev/null
grep -c "$input" "$file" | sed 's/$/ lines of input/'
blood test mtp -k "$test" --show-output
