# Setup files for proxies, for proxy.sh. It listens on this Mac only and ends by itself after a minute. No file runs for ever: macOS
# would go on with it in a program of its own.
import http.server, os, threading, time
def names(what): return 'function FindProxyForURL(url, host) { return %s; }' % what
FILES = {
    '/seen': names('"SOCKS " + (url + "." + host).replace(/[^a-z0-9.]/g, "-") + ":50000"'),
    '/tls': names('"HTTPS p.example:443; PROXY p.example:3128"'),
    '/many': names('"SOCKS s.example:1080; PROXY p.example:3128; DIRECT"'),
    '/last': names('"PROXY p.example:3128; SOCKS5 s.example:50000"'),
    '/name': names('"SOCKS me:secret@s.example:1080"'),
    '/direct': names('"DIRECT; SOCKS s.example:1080"'),
    '/nothing': names('""'),
    '/broken': 'this is no script {',
}
class Server(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        if self.path == '/hangs': time.sleep(60)
        text = FILES.get(self.path)
        self.send_response(200 if text else 404)
        self.send_header('Content-Type', 'application/x-ns-proxy-autoconfig')
        self.end_headers()
        self.wfile.write((text or 'gone').encode())
    def log_message(self, *all): pass
server = http.server.ThreadingHTTPServer(('127.0.0.1', 0), Server)
threading.Timer(60, lambda: os._exit(0)).start()
print('http://127.0.0.1:%d' % server.server_port, flush=True)
server.serve_forever()
