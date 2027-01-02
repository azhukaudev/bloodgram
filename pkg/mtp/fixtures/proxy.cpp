// Writes proxy.txt: what the original thinks of proxies. The command is
// tools/original td_mtproto,td_scheme pkg/mtp/fixtures/proxy.cpp > pkg/mtp/fixtures/proxy.txt
// "random SEED COUNT" at the end makes COUNT random ones instead. proxy_random.txt is "random 1 800".
#include "original.h"

#include "mtproto/mtproto_proxy_data.cpp"

#include <private/qipaddress_p.h>

using namespace MTP;

namespace {

using Type = ProxyData::Type;

void Say(const ProxyData &p) {
	const auto secret = (p.type == Type::Mtproto || p.type == Type::Web) ? p.secretFromMtprotoPassword() : bytes::vector();
	printf("proxy %d %s %u %s %s status %d resolve %d secret %s\n", int(p.type), Hex(p.host.toUtf8()).c_str(), p.port,
		Hex(p.user.toUtf8()).c_str(), Hex(p.password.toUtf8()).c_str(), int(p.status()), p.tryCustomResolve() ? 1 : 0,
		Hex(bytes::make_span(secret)).c_str());
}

void SayWeb(const QString &address, const QString &password) {
	auto p = ProxyData{ .type = Type::Web, .port = 443, .password = password };
	p.setWebAddress(address);
	const auto link = EncodeWebProxyLinkSecret(p);
	printf("web %s %s host %s path %s address %s link %s back %s %s\n", Hex(address.toUtf8()).c_str(), Hex(password.toUtf8()).c_str(),
		Hex(p.host.toUtf8()).c_str(), Hex(p.user.toUtf8()).c_str(), Hex(p.webAddress().toUtf8()).c_str(), Hex(link.toUtf8()).c_str(),
		Hex(DecodeWebProxyLinkSecret(link, true).toUtf8()).c_str(), Hex(DecodeWebProxyLinkSecret(password, false).toUtf8()).c_str());
	Say(p);
}

void SayIp(const QString &text) {
	auto ip = QIPAddressUtils::IPv4Address();
	const auto good = QIPAddressUtils::parseIp4(ip, text.constBegin(), text.constEnd());
	printf("ip %s %s\n", Hex(text.toUtf8()).c_str(), good ? QByteArray::number(ip).constData() : "-");
}

const auto kHosts = std::vector<QString>{
	u"1.2.3.4"_q, u"1.2.3.4\n"_q, u"1.2.3"_q, u"1.2.3.4.5"_q, u"1..3.4"_q, u"999.1.1.1"_q, u"::1"_q, u"2001:db8::1"_q,
	u"::ffff:1.2.3.4"_q, u"proxy.example.com"_q, u"localhost"_q, u"a:b.c"_q, u""_q, u"."_q, u"1.2.3.4 "_q,
};
const auto kPasswords = std::vector<QString>{
	u""_q, u"secret"_q, u"000102030405060708090a0b0c0d0e0f"_q, u"000102030405060708090A0B0C0D0E0F"_q,
	u"dd000102030405060708090a0b0c0d0e0f"_q, u"DD000102030405060708090a0b0c0d0e0f"_q, u"dc000102030405060708090a0b0c0d0e0f"_q,
	u"ee000102030405060708090a0b0c0d0e0f"_q, u"ee000102030405060708090a0b0c0d0e0f61"_q,
	u"ee000102030405060708090a0b0c0d0e0f612e6373"_q, u"Ee000102030405060708090a0b0c0d0e0f6578616d706c652e636f6d"_q,
	u"000102030405060708090a0b0c0d0e0f1"_q, u"000102030405060708090a0b0c0d0e0g"_q,
	u"AAECAwQFBgcICQoLDA0ODw"_q, u"AAECAwQFBgcICQoLDA0ODw=="_q, u"AAECAwQFBgcICQoLDA0ODw="_q, u"3QABAgMEBQYHCAkKCwwNDg8"_q,
	u"3QABAgMEBQYHCAkKCwwNDg8="_q, u"7gABAgMEBQYHCAkKCwwNDg9leGFtcGxlLmNvbQ"_q, u"eegABAgMEBQYHCAkKCwwNDg9leGFtcGxlLmNvbQ"_q,
	u"AAECAwQFBgcICQoLDA0OD+"_q, u"AAECAwQFBgcICQoLDA0OD-"_q, u"____________________-_"_q, u"cIVhlEBk_HMMv6RHNWLY7Fk"_q,
	u"cIVhlEBk_HMMv6RHNWLY7Fk="_q, u"cIVhlEBk_HMMv6RHNWLY7F=k"_q,
};
const auto kAddresses = std::vector<QString>{
	u"proxy.example.com"_q, u" Proxy.Example.COM "_q, u"HTTPS://Proxy.Example.COM/App/ "_q, u"http://proxy.example.com"_q,
	u"proxy.example.com/two/segments/"_q, u"proxy.example.com//"_q, u"proxy.example.com/a//b"_q, u"proxy.example.com/-lead"_q,
	u"proxy.example.com/with space"_q, u"localhost"_q, u"127.0.0.1"_q, u"127.1"_q, u"0x7f.1"_q, u"a.0x7f"_q, u"a.0x"_q, u"a.0X1f"_q,
	u"a.12b"_q, u"site.example:443"_q, u"site..example"_q, u".site.example"_q, u"site.example."_q, u"-a.example"_q, u"a-.example"_q,
	u"a_b.example"_q, u"a b.example"_q, u"a.b/?x"_q, u"a.b?x"_q, u"a.b#x"_q, u"u@a.b"_q, u"a.b/x?y"_q, u""_q, u"/x"_q, u"https://"_q,
	u"a.b/"_q, u"a.b/x/"_q, u"a%62.example"_q, QString(63, 'a') + u".example"_q, QString(64, 'a') + u".example"_q,
	u"a.b/"_q + QString(128, 'x'), u"a.b/"_q + QString(129, 'x'), QString(50, 'a') + ('.' + QString(50, 'b')).repeated(3) + '.' + QString(49, 'c'),
	QString(50, 'a') + ('.' + QString(50, 'b')).repeated(4),
	u"b\u00fccher.example"_q, u"B\u00dcCHER.Example/App"_q, u"bu\u0308cher.example"_q, u"stra\u00dfe.example"_q, u"STRA\u1e9eE.example"_q,
	u"xn--strae-oqa.example"_q, u"xn--bcher-kva.example"_q, u"XN--Bcher-KVA.example"_q, u"xn--.example"_q, u"xn--a.example"_q,
	u"xn--bcher-kv.example"_q, u"xn--abc-.example"_q, u"ab--cd.example"_q, u"a--b.example"_q, u"a--b\u00fc.example"_q, u"\u00fcb--c.example"_q,
	u"\u043f\u0440\u043e\u043a\u0441\u0438.\u0440\u0444"_q, u"\u041f\u0420\u041e\u041a\u0421\u0418.\u0420\u0424"_q, u"\u4ee3\u7406.\u4e2d\u56fd"_q,
	u"\u4ee3\u7406\u3002\u4e2d\u56fd"_q, u"\uff41\uff42.example"_q, u"\u0645\u062b\u0627\u0644.example"_q, u"\u05d0b.example"_q, u"\u05d01.example"_q,
	u"\u00fcb.example."_q, u".\u00fcb.example"_q, u"\u00fcb..example"_q, u"-\u00fcb.example"_q, u"\u00fcb-.example"_q, u"\u00fc_b.example"_q,
	u"\u00fc b.example"_q, u"a\u200db.example"_q, u"a\u00adb.example"_q, u"\u0301a.example"_q, u"\u2603.example"_q, u"\U0001f600.example"_q,
	u"\u00fc%62.example"_q, u"\u0661.example"_q, u"a.\uff11\uff12"_q, u"\u00bd.example"_q, u"\u2488.example"_q, u"\u017f.example"_q, u"\u0130.example"_q,
	QString(56, u'\u00fc') + u".example"_q, QString(60, u'\u00fc') + u".example"_q, u"\u03c3\u03c2.example"_q, u"\u00fc.example:443"_q, u"\u2260.example"_q,
};

} // namespace

int main(int argc, char *argv[]) {
	if (argc > 3 && !strcmp(argv[1], "random")) {
		for (auto pair = 2; pair + 1 < argc; pair += 2) {
			auto generator = std::mt19937(atoi(argv[pair]));
			const auto below = [&](int n) { return int(generator() % n); };
			const auto text = [&](const char *letters, int size) {
				auto result = QString();
				for (auto i = 0; i != size; ++i) {
					result.append(QChar::fromLatin1(letters[below(int(strlen(letters)))]));
				}
				return result;
			};
			const auto password = [&] {
				auto result = below(4) ? QString() : text("37deEDgvQafF", 2);
				const auto size = std::array{ 21, 22, 23, 24, 28, 30, 32, 34, 38, 42, 44, 60 }[below(12)];
				result += below(2) ? text("0123456789abcdefABCDEF", size) : text("ABCXYZabcxyz0189-_", size);
				if (!below(5)) result += '=';
				if (!below(8)) result += '=';
				if (!below(12)) result[below(result.size())] = "+/=. g"[below(6)];
				return result;
			};
			for (auto i = 0, count = atoi(argv[pair + 1]); i != count; ++i) {
				Say({ .type = Type(below(4)), .host = below(3) ? text("0123.", 1 + below(9)) : text("0a:.", below(6)), .port = uint32(below(4)), .user = text("ab", below(3)), .password = password() });
				auto address = QString(below(4) ? "" : "https://") + text("abAB01x", 1 + below(4)) + text("a0x.-.", below(5)) + '.' + text("abx0", 1 + below(4));
				if (below(2)) address += '/' + text("ab1/-_/", below(8));
				if (!below(6)) address += ' ';
				SayIp(below(2) ? text("0123456789.", 1 + below(14)) : text("001279abxXBf... +", 1 + below(12)));
				SayWeb(address, password());
			}
		}
		return 0;
	}
	for (auto type = 0; type != 5; ++type) {
		for (const auto &host : kHosts) {
			Say({ .type = Type(type), .host = host, .port = 443, .password = kPasswords[2] });
		}
	}
	for (const auto &password : kPasswords) {
		Say({ .type = Type::Mtproto, .host = u"a.b"_q, .port = 1, .password = password });
		SayWeb(u"a.b/c"_q, password);
	}
	Say({ .type = Type::Mtproto, .host = u"a.b"_q, .port = 0, .password = kPasswords[2] });
	Say({ .type = Type::Web, .host = u"a.b"_q, .port = 80, .password = kPasswords[2] });
	Say({ .type = Type::Web, .host = u"A.b"_q, .port = 443, .password = kPasswords[2] });
	Say({ .type = Type::Web, .host = u"a.b"_q, .port = 443, .user = u"/x"_q, .password = kPasswords[2] });
	for (const auto &ip : { u"1.2.3.4"_q, u"1.2.3"_q, u"1.2"_q, u"1"_q, u"4294967295"_q, u"4294967296"_q, u"1.16777215"_q, u"1.16777216"_q,
		u"1.2.65535"_q, u"1.2.65536"_q, u"256.1.1.1"_q, u"0x7f.1"_q, u"0b101.0b1"_q, u"0177.0.0.1"_q, u"08.1.1.1"_q, u"0x.1"_q, u"1."_q,
		u"1.2.3.4."_q, u"1.2.3.4.5"_q, u".1"_q, u"+1.+2. 3.4"_q, u"-1"_q, u"1 .2"_q, u"0XfF.0B1"_q, u"0"_q, u"00"_q }) {
		SayIp(ip);
	}
	for (const auto &address : kAddresses) {
		SayWeb(address, kPasswords[2]);
	}
}
