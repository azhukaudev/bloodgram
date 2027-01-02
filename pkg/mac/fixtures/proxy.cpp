// Which proxy the original takes from the settings of macOS, by the code of its Qt. The settings are made up, those of the Mac stay
// as they are and are not read.
//   tools/original td_lang pkg/mac/fixtures/proxy.cpp SEED COUNT > pkg/mac/fixtures/proxy.txt
//   tools/original td_lang pkg/mac/fixtures/proxy.cpp script ADDRESS      what a setup file at ADDRESS leads to
// A line: use host port, then the settings as "http HOST PORT", "https ..", "socks ..", "script -", "simple", "except ENTRY", then
// "= direct", "= http HOST PORT" or "= socks HOST PORT". Texts are in hex.
#include <CFNetwork/CFNetwork.h>

static CFDictionaryRef Settings;
static CFDictionaryRef MadeUp() { return (CFDictionaryRef)CFRetain(Settings); }
#define CFNetworkCopySystemProxySettings MadeUp
#include <QtNetwork/../../../../qt_6.12.1/qtbase/src/network/kernel/qnetworkproxy_darwin.cpp>
#undef CFNetworkCopySystemProxySettings

#include <cstdio>
#include <random>

namespace {

std::mt19937 Generator;
int Below(int n) { return int(Generator() % uint(n)); }
template <typename T> T One(const std::vector<T> &all) { return all[Below(int(all.size()))]; }
std::string Hex(const QString &s) { return s.isEmpty() ? "-" : s.toUtf8().toHex().toStdString(); }

QString Address() {
	const auto small = [] { return One<int>({ 0, 1, 10, 127, 128, 149, 154, 169, 192, 254, 255, Below(256) }); };
	return u"%1.%2.%3.%4"_s.arg(small()).arg(small()).arg(small()).arg(small());
}
QString Address6() {
	return One<QString>({ u"::1"_s, u"2001:b28:f23d:f001::a"_s, u"2001:67c:4e8:f002::a"_s, u"fe80::1"_s, u"::ffff:7f00:1"_s, u"::ffff:127.0.0.1"_s, u"fd00::%1"_s.arg(Below(65536), 0, 16) });
}
// Names that `QUrl` refuses, such as `x-.example`, are not here: the original never connects to them.
QString Name() {
	return One<QString>({ u"localhost"_s, u"localhost.lan"_s, u"localhosts"_s, u"telegram.org"_s, u"web.telegram.org"_s, u"printer"_s, u"a.local"_s, u"b.a.local"_s, u"x1.example.com"_s, u"xa.example.com"_s, u"x_1.example.com"_s, u"a"_s });
}
// An entry that may have to do with the host.
QString Entry(const QString &host) {
	auto s = host;
	switch (Below(12)) {
	case 0: return One<QString>({ u"*.local"_s, u"169.254/16"_s, u"*"_s, u""_s, u"/0"_s, u"/8"_s, u"."_s, u"::/0"_s, u"0.0.0.0/0"_s, u"10"_s, u"127.1"_s, u"1.2.3.4.5"_s, u"1..2"_s, u" 10.0/8 "_s, u"+10.+0"_s, u"fe80::/10"_s, u"**"_s, u"?"_s });
	case 1: return s.replace(Below(int(s.size())), 1, One<QString>({ u"*"_s, u"?"_s, u"[a-z0-9]"_s, u"[!a-f]"_s, u"[^x]"_s, u"[z-a]"_s, u"[x/]"_s, u"[ab"_s, u"[]a]"_s, u"[-1]"_s, u"[1-]"_s, u"[A-Z]"_s, u"[a-c-e]"_s, u"\\"_s, u"+"_s, u"[[]"_s, u"]"_s }));
	case 2: return s.toUpper();
	case 3: return s.left(Below(int(s.size()) + 1)) + '*';
	case 4: return '*' + s.mid(Below(int(s.size()) + 1));
	case 5: return s + '/' + QString::number(Below(host.contains(':') ? 132 : 35));
	case 6: return s.section('.', 0, Below(4)) + One<QString>({ u""_s, u"."_s, u"/%1"_s.arg(Below(34)) });
	case 7: return Address() + '/' + One<QString>({ u"255.0.0.0"_s, u"255.255.0.0"_s, u"255.255.255.255"_s, u"0.0.0.0"_s, u"255.0.255.0"_s, u"255.255.240.0"_s, u"255.255"_s, u"a.b"_s });
	case 8: return s.section('.', 0, 0) + ".0.0.0/255.0.0.0";
	case 9: return host.contains(':') ? (Address6() + '/' + QString::number(Below(130))) : (Address() + '/' + QString::number(Below(33)));
	case 10: return s.replace(Below(int(s.size())), 1, u"*"_s).replace(Below(int(s.size())), 1, u"*"_s);
	}
	return s;
}

void Set(CFMutableDictionaryRef d, const char *key, CFTypeRef value) {
	const auto name = CFStringCreateWithCString(nullptr, key, kCFStringEncodingUTF8);
	CFDictionarySetValue(d, name, value);
	CFRelease(name);
	CFRelease(value);
}
CFTypeRef Number(int n) { return CFNumberCreate(nullptr, kCFNumberIntType, &n); }
CFTypeRef Text(const QString &s) { return s.toCFString(); }

QString Kind(const QNetworkProxy &p) {
	return (p.type() == QNetworkProxy::NoProxy) ? u"direct"_s : (p.type() == QNetworkProxy::HttpProxy) ? u"http"_s : (p.type() == QNetworkProxy::Socks5Proxy) ? u"socks"_s : u"other"_s;
}
QNetworkProxy Ask(int use, const QString &host, int port) {
	const auto at = host.contains(':') ? ('[' + host + ']') : host;
	const auto tail = port ? (':' + QString::number(port)) : QString();
	return QNetworkProxyFactory::proxyForQuery(use
		? QNetworkProxyQuery(QUrl((use == 1 ? u"http://"_s : u"https://"_s) + at + tail + u"/api"_s))
		: QNetworkProxyQuery(host, port, QString(), QNetworkProxyQuery::TcpSocket)).front();
}

void Random() {
	const auto use = Below(3);
	const auto host = One<QString>({ Address(), Address(), Address6(), Name(), Name() });
	const auto port = One<int>({ 443, 80, 5222, 1 + Below(65535) });
	printf("%s %s %d", (use == 0) ? "tcp" : (use == 1) ? "http" : "https", Hex(host).c_str(), port);
	const auto d = CFDictionaryCreateMutable(nullptr, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
	for (const auto &[say, name] : { std::pair("http", "HTTP"), std::pair("https", "HTTPS"), std::pair("socks", "SOCKS") }) {
		const auto state = Below(5); // 0, 1: nothing, 2: switched off
		if (state < 2) continue;
		const auto at = One<QString>({ u"proxy.example"_s, u"10.0.0.1"_s });
		const auto n = One<int>({ 0, 1080, 3128, 50000, 65535 });
		Set(d, (std::string(name) + "Enable").c_str(), Number(state == 2 ? 0 : 1));
		Set(d, (std::string(name) + "Proxy").c_str(), Text(at));
		Set(d, (std::string(name) + "Port").c_str(), Number(n));
		if (state > 2) printf(" %s %s %d", say, Hex(at).c_str(), n);
	}
	if (Below(3) == 0) {
		const auto on = Below(3);
		Set(d, "ExcludeSimpleHostnames", Number(on ? 1 : 0));
		if (on) printf(" simple");
	}
	if (Below(4)) {
		const auto list = CFArrayCreateMutable(nullptr, 0, &kCFTypeArrayCallBacks);
		for (auto i = Below(3); i >= 0; --i) {
			const auto entry = Entry(host);
			const auto text = Text(entry);
			CFArrayAppendValue(list, text);
			CFRelease(text);
			printf(" except %s", Hex(entry).c_str());
		}
		Set(d, "ExceptionsList", list);
	}
	Settings = d;
	const auto p = Ask(use, host, port);
	printf(" = %s", Kind(p).toUtf8().constData());
	if (p.type() != QNetworkProxy::NoProxy) printf(" %s %d", Hex(p.hostName()).c_str(), p.port());
	printf("\n");
	CFRelease(d);
}

void AskScript(const QString &address) {
	const auto d = CFDictionaryCreateMutable(nullptr, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
	Set(d, "ProxyAutoConfigEnable", Number(1));
	Set(d, "ProxyAutoConfigURLString", Text(address));
	Settings = d;
	for (const auto use : { 0, 1, 2 }) for (const auto &host : { u"149.154.167.51"_s, u"2001:b28:f23d:f001::a"_s, u"telegram.org"_s }) {
		const auto p = Ask(use, host, use == 2 ? 0 : 443);
		printf("%d %s %s", use, host.toUtf8().constData(), Kind(p).toUtf8().constData());
		if (p.type() != QNetworkProxy::NoProxy) printf(" %s %d [%s] [%s]", p.hostName().toUtf8().constData(), p.port(), p.user().toUtf8().constData(), p.password().toUtf8().constData());
		printf("\n");
	}
}

} // namespace

int main(int argc, char *argv[]) {
	QNetworkProxyFactory::setUseSystemConfiguration(true);
	if (argc > 2 && !strcmp(argv[1], "script")) {
		for (auto i = 2; i < argc; ++i) AskScript(QString::fromUtf8(argv[i]));
		return 0;
	}
	Generator.seed(uint(atoi(argv[1])));
	for (auto i = atoi(argv[2]); i > 0; --i) Random();
}
