// The links that the original finds in random texts, for links_tests.blood. SEED changes the texts, COUNT their number.
//   tools/original td_ui pkg/parse/fixtures/links.cpp > pkg/parse/fixtures/links.txt
#include "ui/text/text_entity.h"
#include "ui/text/text.h"
#include "base/qthelp_url.h"
#include <QtCore/QStack>
#include <cstdio>
#include <cstdlib>
#include <random>

// `MessageLinksParser::parse` of chat_helpers/message_field.cpp, without the marks of the field.
static std::vector<std::pair<int, int>> Sites(const QString &text) {
	using namespace Ui::Text;
	auto result = std::vector<std::pair<int, int>>();
	const auto len = text.size();
	const QChar *start = text.unicode(), *end = start + text.size();
	for (auto offset = 0, matchOffset = offset; offset < len;) {
		auto m = qthelp::RegExpDomain().match(text, matchOffset);
		if (!m.hasMatch()) break;
		auto domainOffset = m.capturedStart();
		auto protocol = m.captured(1).toLower();
		auto topDomain = m.captured(3).toLower();
		auto isProtocolValid = protocol.isEmpty() || TextUtilities::IsValidProtocol(protocol);
		auto isTopDomainValid = !protocol.isEmpty() || TextUtilities::IsValidTopDomain(topDomain);
		if (protocol.isEmpty() && domainOffset > offset + 1 && *(start + domainOffset - 1) == QChar('@')) {
			auto forMailName = text.mid(offset, domainOffset - offset - 1);
			if (TextUtilities::RegExpMailNameAtEnd().match(forMailName).hasMatch()) {
				offset = matchOffset = m.capturedEnd();
				continue;
			}
		}
		if (!isProtocolValid || !isTopDomainValid) {
			offset = matchOffset = m.capturedEnd();
			continue;
		}
		QStack<const QChar*> parenth;
		const QChar *domainEnd = start + m.capturedEnd(), *p = domainEnd;
		for (; p < end; ++p) {
			QChar ch(*p);
			if (IsLinkEnd(ch)) {
				break;
			} else if (IsAlmostLinkEnd(ch)) {
				const QChar *endTest = p + 1;
				while (endTest < end && IsAlmostLinkEnd(*endTest)) ++endTest;
				if (endTest >= end || IsLinkEnd(*endTest)) break;
				p = endTest;
				ch = *p;
			}
			if (ch == '(' || ch == '[' || ch == '{' || ch == '<') {
				parenth.push(p);
			} else if (ch == ')' || ch == ']' || ch == '}' || ch == '>') {
				if (parenth.isEmpty()) break;
				const QChar *q = parenth.pop(), open(*q);
				if ((ch == ')' && open != '(') || (ch == ']' && open != '[') || (ch == '}' && open != '{') || (ch == '>' && open != '<')) {
					p = q;
					break;
				}
			}
		}
		if (p > domainEnd && domainEnd->unicode() != '/' && domainEnd->unicode() != '?') {
			matchOffset = domainEnd - start;
			continue;
		}
		result.push_back({ int(domainOffset), int(p - start) });
		offset = matchOffset = p - start;
	}
	return result;
}

int main() {
	const auto seed = getenv("SEED"), count = getenv("COUNT");
	auto random = std::mt19937(seed ? atoi(seed) : 1);
	const auto pick = [&](const auto &list) { return QString::fromUtf8(list[random() % std::size(list)]); };
	const char *words[] = { "telegram", "org", "com", "t.me", "ru", "рф", "co.uk", "http", "https", "tg", "ftp", "xyz", "localhost", "a", "b_c", "x-y", "Привет", "é", "9", "1234", "١٢", "ß", "ё", "Ё", "name", "COM", "xn--p1ai",
		"durov", "BotFather", "中文", "a̐", "_", "__", "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa", "abcdefghijklmnopqrstuvwxyzabcdef", "abcdefghijklmnopqrstuv", "txt", "127.0.0.1", "io" };
	const char *signs[] = { ".", ".", ".", "/", "/", "://", "://", "@", "@", "#", "#", ":", ":80", "?", "=", "&", "-", "_", "(", ")", "[", "]", "{", "}", "<", ">", ",", "!", "\"", "'", "$", "%", "+", "*", "`", "~", "|", "^", ";", "«", "»", "…", "\\",
		" ", " ", " ", " ", " ", "\n", "\t", "\xc2\xa0", "\xe2\x80\x89", "\xe2\x80\x8b", "\xef\xb8\x8f", "\xef\xbf\xbc", "\x10", "🙂", "\xc2\x85" };
	const char *links[] = { "http://", "https://telegram.org/", "@durov", "#tag", "/start", "/start@SomeBot", "a@b.com", "t.me/", "tg://resolve?domain=", "#tag@name", "@_a", "@a_", "@1a", "#12", "telegram.org" };
	// Few different ones, so that brackets, names and points meet more often.
	const char *dense[] = { "a.co", "a.co", "a.co/", "tg://a", "(", ")", "[", "]", "<", ">", ".", "?", "/", "@", "@a", "@1", "#ab", "#1", "/x", " ", "x", "_", "-", ":", "9" };
	for (auto i = 0; i != (count ? atoi(count) : 1500); ++i) {
		auto text = QString();
		const auto few = !(random() % 3);
		for (auto n = 1 + random() % 14; n > 0; --n) {
			if (few) {
				text += pick(dense);
				continue;
			}
			const auto what = random() % 12;
			text += (what < 5) ? pick(words) : (what < 10) ? pick(signs) : pick(links);
		}
		// In the original a line break may stand between a mailbox and its "@": `$` matches before one.
		text.replace("\n@", "@");
		// It cuts the emoji after a hashtag, a mention or a command in half. Another sign shows what is meant.
		auto units = text;
		units.replace(QString::fromUtf8("🙂"), QString::fromUtf8("\xef\xbf\xbc"));
		const auto at = [&](int offset) {
			auto bytes = 0, was = 0;
			for (auto k = 0; was < offset; ++k, ++was) {
				if (text[k].isHighSurrogate()) { bytes += 4; ++k; } else bytes += QString(text[k]).toUtf8().size();
			}
			return bytes;
		};
		const auto flags = int(random() % 8);
		printf("%s\t%d\t", text.toUtf8().toPercentEncoding(" /:?#@.").constData(), flags);
		const auto parsed = TextUtilities::ParseEntities(units, ((flags & 1) ? TextParseHashtags : 0) | ((flags & 2) ? TextParseMentions : 0) | ((flags & 4) ? TextParseBotCommands : 0));
		for (const auto &e : parsed.entities) {
			const auto kind = (e.type() == EntityType::Url) ? "Url" : (e.type() == EntityType::Email) ? "Email" : (e.type() == EntityType::Hashtag) ? "Hashtag" : (e.type() == EntityType::Mention) ? "Mention" : "Command";
			printf("%s %d %d,", kind, at(e.offset()), at(e.offset() + e.length()));
		}
		printf("\t");
		for (const auto &[from, till] : Sites(units)) printf("%d %d,", at(from), at(till));
		printf("\n");
	}
}
