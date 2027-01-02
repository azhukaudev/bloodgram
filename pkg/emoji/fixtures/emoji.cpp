// What lib_ui answers about its emoji: a line for each topic, with the number of answers and their FNV-1a hash.
// With an argument it prints the answers of that topic instead.
//   tools/original td_ui pkg/emoji/fixtures/emoji.cpp > pkg/emoji/fixtures/emoji.txt
#include "ui/emoji_config.h"
#include "emoji_suggestions_helper.h"
#include "ui/text/text_utilities.h"
#include "ui/widgets/fields/input_field.h"

#include <cstdio>
#include <string>

using namespace Ui::Emoji;

namespace {

std::string Wanted;

struct Topic {
	std::string name;
	uint64 hash = 14695981039346656037ULL;
	int count = 0;

	void add(const QString &line) {
		const auto bytes = (line + '\n').toUtf8();
		if (Wanted == name) fwrite(bytes.data(), 1, bytes.size(), stdout);
		for (const auto c : bytes) hash = (hash ^ uchar(c)) * 1099511628211ULL;
		++count;
	}
	~Topic() {
		if (Wanted.empty()) printf("%s %d %016llx\n", name.c_str(), count, (unsigned long long)hash);
	}
};

QString Found(QString text) {
	auto length = 0;
	const auto emoji = Find(text, &length);
	return emoji ? u"%1 %2"_q.arg(emoji->index()).arg(text.left(length).toUtf8().size()) : u"-"_q;
}

} // namespace

int main(int argc, char *argv[]) {
	if (argc > 1) Wanted = argv[1];
	internal::Init();
	const auto count = internal::FullCount();
	{
		auto t = Topic{ "items" };
		for (auto i = 0; i != count; ++i) {
			const auto e = internal::ByIndex(i);
			auto line = u"%1 %2 %3 %4"_q.arg(e->id(), e->text(), e->nonColoredId()).arg(int(e->colored()));
			for (auto v = 1; v <= e->variantsCount(); ++v) line += ' ' + e->variant(v)->id();
			t.add(line);
		}
	}
	{
		auto t = Topic{ "sections" };
		for (auto s = int(Section::People); s <= int(Section::Symbols); ++s) {
			t.add(QString::number(GetSectionCount(Section(s))));
			for (const auto e : GetSection(Section(s))) t.add(QString::number(e->index()));
		}
	}
	{
		auto t = Topic{ "usual" };
		for (const auto e : GetDefaultRecent()) t.add(e->id());
	}
	{
		auto t = Topic{ "smileys" };
		for (const auto &[text, index] : internal::GetReplacementPairs()) t.add(text + ' ' + QString::number(index));
	}
	{
		auto t = Topic{ "codes" };
		for (const auto &r : internal::GetAllReplacements()) t.add(QStringFromUTF16(r.emoji) + ' ' + QStringFromUTF16(r.replacement));
	}
	{
		auto t = Topic{ "find" };
		for (auto i = 0; i != count; ++i) {
			const auto id = internal::ByIndex(i)->id();
			const auto next = internal::ByIndex((i + 1) % count)->id();
			auto bare = id;
			bare.remove(QChar(kPostfix));
			auto full = QString();
			for (const auto c : bare.toUcs4()) full += QString::fromUcs4(reinterpret_cast<const char32_t*>(&c), 1) + QChar(kPostfix);
			const auto first = bare[0].isHighSurrogate() ? 2 : 1;
			for (const auto &text : { id, bare, full, id + QChar(kPostfix), id + 'x', id + next, bare.mid(first) }) t.add(Found(text));
			for (auto n = 0; n < bare.size(); ++n) if (bare.left(n).isValidUtf16()) t.add(Found(bare.left(n)));
		}
	}
	{
		// Texts made of the parts that long emoji have.
		auto t = Topic{ "mixed" };
		const auto parts = std::vector<QString>{
			u"\uFE0F"_q, u"\u200D"_q, u"\U0001F468"_q, u"\U0001F469"_q, u"\U0001F9D1"_q, u"\U0001F467"_q, u"\U0001F466"_q,
			u"\U0001F3FB"_q, u"\U0001F3FC"_q, u"\U0001F3FF"_q, u"\u2764"_q, u"\U0001F48B"_q, u"\u2640"_q, u"\u2642"_q,
			u"\U0001F91D"_q, u"\U0001FAF1"_q, u"\U0001FAF2"_q, u"\U0001F46B"_q, u"\U0001F1E8"_q, u"\U0001F1F5"_q,
			u"\u00A9"_q, u"\u2122"_q, u"7"_q, u"\u20E3"_q, u"\u200D\u2764\uFE0F\u200D"_q,
		};
		const auto given = getenv("SEED");
		auto seed = uint32(given ? atoi(given) : 1);
		const auto next = [&](uint32 n) {
			seed = seed * 1664525U + 1013904223U;
			return (seed >> 16) % n;
		};
		for (auto i = 0; i != 40000; ++i) {
			auto text = QString();
			for (auto n = next(9) + 1; n; --n) text += parts[next(uint32(parts.size()))];
			t.add(Found(text));
			t.add(TextUtilities::RemoveEmoji(text));
		}
	}
	{
		// `InputField::processInstantReplaces`, which needs a window, for the last character of `text`.
		const auto typed = [](const Ui::InstantReplaces &replaces, const QString &text) {
			auto node = &replaces.reverseMap;
			auto i = text.size();
			while (node->text.isEmpty()) {
				if (!i) return u"-"_q;
				const auto next = node->tail.find(text[--i]);
				if (next == end(node->tail)) return u"-"_q;
				node = &next->second;
			}
			if (text.back() == ':' && i > 0 && text[i - 1] == ':') return u"-"_q;
			return QString::number(text.size() - i) + ' ' + node->text;
		};
		auto t = Topic{ "typed" };
		auto list = QStringList{ u"--"_q, u"<<"_q, u">>"_q, u":shrug:"_q, u":o "_q, u"xD "_q, u"-"_q, u":"_q, u"x"_q };
		for (const auto &[text, index] : internal::GetReplacementPairs()) list.push_back(text);
		for (const auto &r : internal::GetAllReplacements()) list.push_back(QStringFromUTF16(r.replacement));
		for (const auto &what : list) {
			for (const auto &before : { u""_q, u"a "_q, u":"_q, u"\u0439:)"_q }) {
				t.add(typed(Ui::InstantReplaces::Default(), before + what));
				t.add(typed(Ui::InstantReplaces::TextOnly(), before + what));
			}
		}
	}
	{
		auto t = Topic{ "suggestions" };
		const auto ask = [&](const QString &query) {
			auto line = query;
			for (const auto &s : GetSuggestions(QStringToUTF16(query))) {
				line += ' ' + QStringFromUTF16(s.emoji()) + QStringFromUTF16(s.replacement());
			}
			t.add(line);
		};
		const auto letters = u"abcdefghijklmnopqrstuvwxyz0123456789+-_"_q;
		for (const auto a : letters) {
			ask(QString(a));
			for (const auto b : letters) ask(QString(a) + b);
		}
		auto i = 0;
		for (const auto &r : internal::GetAllReplacements()) {
			if (i++ % 9) continue;
			const auto code = QStringFromUTF16(r.replacement);
			for (auto n = 3; n <= code.size(); ++n) ask(code.left(n));
			for (auto n = 2; n < code.size(); n += 3) ask(code.mid(n) + code.mid(1, n));
		}
		ask(QString());
		ask(u":Joy"_q);
		ask(u"\u0439joy"_q);
	}
}
