#!/bin/zsh
# tools/mac_try/run.sh [SCRIPT...]    builds the program and runs its scripts at the same time, about 10 seconds
# It needs a screen that is on. Its windows open behind all others.
cd ${0:a:h}/../..
export PATH="$HOME/.blood/bin:$PATH"
out=$(mktemp -d); trap 'rm -rf $out' EXIT
app=$out/mac_try.app; mkdir -p $app/Contents/MacOS
# A binary that is there already can be given in MAC_TRY.
if [[ -n $MAC_TRY ]]; then cp $MAC_TRY $app/Contents/MacOS/mac_try
else tools/heavy blood build mac_try.main -o $app/Contents/MacOS/mac_try || exit 1; fi
cat > $app/Contents/Info.plist <<P
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
<key>CFBundleIdentifier</key><string>io.github.bloodgram.lab</string><key>CFBundleName</key><string>mac_try</string>
<key>CFBundleExecutable</key><string>mac_try</string><key>CFBundlePackageType</key><string>APPL</string>
<key>CFBundleShortVersionString</key><string>0.0.1</string><key>CFBundleVersion</key><string>1</string>
<key>LSMinimumSystemVersion</key><string>15.0</string><key>LSUIElement</key><true/>
<key>NSCameraUsageDescription</key><string>Nothing: the answer is always no.</string>
<key>NSAppTransportSecurity</key><dict><key>NSExceptionDomains</key><dict>
<key>bridge.example</key><dict><key>NSExceptionAllowsInsecureHTTPLoads</key><true/></dict></dict></dict>
</dict></plist>
P
codesign --force --sign - $app 2>/dev/null
all=($@); (( $#all )) || all=(menu tray system choose save sight opened drop pinch pull note page locked media person quit quit_appkit quit_hidden quit_held)
if (( $all[(Ie)locked] )); then
    openssl req -x509 -newkey ec -pkeyopt ec_paramgen_curve:prime256v1 -nodes -days 2 -subj /CN=bridge.example -addext subjectAltName=DNS:bridge.example \
        -keyout $out/key.pem -out $out/cert.pem 2>/dev/null
    python3 tools/mac_try/server.py $out/cert.pem $out/key.pem > $out/server & server=$!
    trap 'kill $server 2>/dev/null; rm -rf $out' EXIT
    until [[ -s $out/server ]]; do sleep 0.1; done
fi
for s in $all; do
    file=(); [[ $s = opened ]] && file=(README.md)
    # Started without `open -g`, macOS would bring it to the front.
    open -g -n -W --env SERVER=$(head -1 $out/server 2>/dev/null) --stderr $out/$s.log -a $app $file --args $s & tries+=($!)
done
wait $tries
bad=0
for s in $all; do
    echo "== $s"; grep -v sandbox_extension_consume $out/$s.log # macOS says that about files of its own
    grep -q '^[1-9][0-9]* steps, 0 bad$' $out/$s.log && ! grep -q FAIL $out/$s.log || bad=1
done
# The locked page may reach one server only.
if [[ -n $server ]]; then
    reached=$(sed 1d $out/server | sort -u | tr '\n' ' '); echo "the locked page reached: $reached"
    [[ $reached = "bridge.example:443 " ]] || bad=1
fi
exit $bad
