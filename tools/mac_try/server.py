"""server.py CERTIFICATE KEY: every https server of the world, on 127.0.0.1, for the locked page. Its first line is the port,
and then comes a line for each server that somebody wants to reach."""
import base64, hashlib, os, socket, ssl, sys, threading

PAGE = b"<!doctype html><html><head><title>bridge</title></head><body><script>external.invoke('page ' + location.pathname)</script></body></html>"
tls = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
tls.load_cert_chain(sys.argv[1], sys.argv[2])


def head(c):
    b = b""
    while b"\r\n\r\n" not in b:
        more = c.recv(4096)
        if not more: raise EOFError
        b += more
    lines = b.decode("latin-1").split("\r\n")
    return lines[0].split(" "), {k.lower(): v for k, _, v in (l.partition(": ") for l in lines[1:])}


def serve(c):
    try:
        (_, to, *_), _ = head(c)
        print(to, flush=True)
        c.sendall(b"HTTP/1.1 200 OK\r\n\r\n")
        c = tls.wrap_socket(c, server_side=True)
        (_, path, *_), h = head(c)
        if h.get("upgrade", "").lower() == "websocket":
            key = hashlib.sha1((h["sec-websocket-key"] + "258EAFA5-E914-47DA-95CA-C5AB0DC85B11").encode()).digest()
            c.sendall(b"HTTP/1.1 101 X\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: " + base64.b64encode(key) + b"\r\n\r\n")
            b = c.recv(4096)  # one short text, masked
            n = b[1] & 127
            text = bytes(x ^ b[2 + i % 4] for i, x in enumerate(b[6:6 + n]))
            c.sendall(bytes([0x81, n]) + text)
            c.recv(4096)
        elif path == "/moved":
            c.sendall(b"HTTP/1.1 302 X\r\nLocation: https://other.example/\r\nContent-Length: 0\r\nConnection: close\r\n\r\n")
        else:
            kind = b"text/plain" if path == "/text" else b"text/html"
            c.sendall(b"HTTP/1.1 200 OK\r\nContent-Type: %s\r\nContent-Length: %d\r\nConnection: close\r\n\r\n" % (kind, len(PAGE)) + PAGE)
    except (EOFError, OSError):
        pass
    finally:
        c.close()


s = socket.create_server(("127.0.0.1", 0))
print(s.getsockname()[1], flush=True)
threading.Timer(55, lambda: os._exit(0)).start()
while True: threading.Thread(target=serve, args=(s.accept()[0],), daemon=True).start()
