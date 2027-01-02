// Writes tunnel.txt: a socket of Qt goes through an HTTP proxy made here, as the original's sockets do when macOS is set to
// use one. The command is
// tools/original td_mtproto pkg/mtp/fixtures/tunnel.cpp > pkg/mtp/fixtures/tunnel.txt
// Each case: its name, where the socket wants to go, what the proxy answers, what the proxy got, what became of it, and
// what the socket read. All in hex but the first two and the end.
#include "original.h"

#include <QtCore/QCoreApplication>
#include <QtCore/QElapsedTimer>
#include <QtNetwork/QNetworkProxy>
#include <QtNetwork/QTcpServer>
#include <QtNetwork/QTcpSocket>

int main(int argc, char *argv[]) {
	QCoreApplication app(argc, argv);
	const auto four = "149.154.167.40", six = "2001:67c:4e8:f002::a";
	struct Case { const char *name; const char *host; QByteArray answer; };
	const auto cases = std::vector<Case>{
		{ "ok", four, "HTTP/1.1 200 Connection established\r\n\r\n" },
		{ "ipv6", six, "HTTP/1.1 200 Connection established\r\n\r\n" },
		{ "server-speaks", four, "HTTP/1.1 200 OK\r\nVia: x\r\n\r\nabc" },
		{ "with-body", four, "HTTP/1.1 200 OK\r\nContent-Length: 4\r\n\r\nbodyabc" },
		{ "empty-body", four, "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\nabc" },
		{ "odd-length", four, "HTTP/1.1 200 OK\r\nContent-Length: x\r\n\r\nabc" },
		{ "chunked", four, "HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\nabc" },
		{ "closes", four, "HTTP/1.1 200 OK\r\nConnection: close\r\n\r\nabc" },
		{ "old", four, "HTTP/1.0 200 OK\r\n\r\nabc" },
		{ "no-reason", four, "HTTP/1.1 200\r\n\r\nabc" },
		{ "line-feeds", four, "HTTP/1.1 200 OK\nA: b\n\nabc" },
		{ "blank-first", four, "\r\nHTTP/1.1 200 OK\r\n\r\nabc" },
		{ "created", four, "HTTP/1.1 201 Created\r\n\r\n" },
		{ "continue", four, "HTTP/1.1 100 Continue\r\n\r\nHTTP/1.1 200 OK\r\n\r\n" },
		{ "moved", four, "HTTP/1.1 302 Found\r\nLocation: http://a/\r\nContent-Length: 0\r\n\r\n" },
		{ "password", four, "HTTP/1.1 407 No\r\nProxy-Authenticate: Basic realm=\"x\"\r\nContent-Length: 0\r\n\r\n" },
		{ "password-close", four, "HTTP/1.1 407 No\r\nProxy-Authenticate: Basic realm=\"x\"\r\nConnection: close\r\nContent-Length: 0\r\n\r\n" },
		{ "forbidden", four, "HTTP/1.1 403 Forbidden\r\nContent-Length: 2\r\n\r\nno" },
		{ "bad-gateway", four, "HTTP/1.1 502 Bad Gateway\r\n\r\n" },
		{ "no-http", four, "SSH-2.0-x\r\n\r\n" },
		{ "half", four, "HTTP/1.1 200 OK\r\nVia" },
	};
	for (const auto &x : cases) {
		QTcpServer server;
		server.listen(QHostAddress::LocalHost);
		QTcpSocket socket;
		socket.setProxy(QNetworkProxy(QNetworkProxy::HttpProxy, "127.0.0.1", server.serverPort()));
		auto end = std::string("waits");
		QByteArray got, read;
		QObject::connect(&socket, &QTcpSocket::connected, [&] { end = "open"; });
		QObject::connect(&socket, &QTcpSocket::errorOccurred, [&](QAbstractSocket::SocketError) { end = "failed"; });
		QObject::connect(&socket, &QTcpSocket::readyRead, [&] { read += socket.readAll(); });
		QTcpSocket *guest = nullptr;
		auto answered = false;
		QObject::connect(&server, &QTcpServer::newConnection, [&] { while (const auto next = server.nextPendingConnection()) guest = next; });
		socket.connectToHost(x.host, 443);
		QElapsedTimer quiet;
		for (quiet.start(); quiet.elapsed() < 150;) {
			QCoreApplication::processEvents(QEventLoop::AllEvents, 5);
			if (!guest) continue;
			const auto more = guest->readAll();
			if (more.isEmpty()) continue;
			got += more;
			quiet.restart();
			if (!answered && got.endsWith("\r\n\r\n")) {
				answered = true;
				guest->write(x.answer);
			}
		}
		printf("%s %s %s %s %s %s\n", x.name, x.host, Hex(x.answer).c_str(), Hex(got).c_str(), end.c_str(), Hex(read).c_str());
	}
}
