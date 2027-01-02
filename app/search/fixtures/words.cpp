// The words that find a chat, for words_tests.blood:
//   tools/original core/utils.cpp app/search/fixtures/words.cpp > app/search/fixtures/words.txt
#include "core/utils.h"
#include "config.h"
#include "ui/text/text_entity.h"
#include <cstdio>

// PeerData::fillNames of what `names` holds: the name first.
static QStringList index(const QStringList &names) {
	auto list = QStringList();
	for (const auto &name : names) if (!name.isEmpty()) list.push_back(TextUtilities::RemoveAccents(name));
	if (!list.isEmpty() && cRussianLetters().match(list.front()).hasMatch()) {
		list.insert(1, TextUtilities::RemoveAccents(translitRusEng(list.front())));
	}
	auto all = list.join(' ');
	all += ' ' + rusKeyboardLayoutSwitch(all);
	auto words = TextUtilities::PrepareSearchWords(all);
	words.removeDuplicates();
	words.sort();
	return words;
}

int main(int argc, char **argv) {
	if (argc > 1) { // The letters that lose something.
		for (auto c = 128u; c != 0x20000u; ++c) {
			if (c >= 0xD800 && c < 0xE000) continue;
			const auto low = QString::fromUcs4((const char32_t*)&c, 1).toLower();
			const auto bare = TextUtilities::RemoveAccents(low);
			if (bare != low) printf("%s\t%s\t%x\n", bare.toUtf8().constData(), low.toUtf8().constData(), c);
		}
		return 0;
	}
	for (const auto text : {
		"Ann Lee\tannlee", "Zoë O'Brien-Łukasz\tzoe_b", "Александр\t", "АЛЕКСАНДР Пушкин\t", "Филипп\t", "Гай\t", "ильин\t", "Ильин Пётр\tpetr99",
		"Юлия Ксенофонтова\t", "Дмитрий Выйский\t", "ДМИТРИЙ ЫЙ\t", "Йод Май Подъезд Соловьев Ёлка\t", "Їжак Євген Ґанок Ўсё Щука Хор Цапля Чай\t", "Ghbdtn vbh\t",
		"Привет, мир! [раз] {два}\t", "«Telegram» „News“ ‘x’\tnews.today", "  \t", "@@ -- !!\t", "한국어 日本語\t", "نوعة café\t", "ＦＵＬＬ ｗｉｄｔｈ\t", "İstanbul ISPARTA ıhlamur\t",
		"Straße Æther œuvre þorn ŋ\t", "a\u00A0b \u2003c\t", "e\u0301te\u0301 n\u0303\t", "👨‍👩‍👧 Family 🇩🇪\t", "5 o'clock: 10%/2 #tag $USD\t", "Saved Messages\t\tSaved messages\tGespeichertes",
	}) {
		const auto s = QString::fromUtf8(text);
		printf("N\t%s\t%s\n", s.toUtf8().toHex().constData(), index(s.split('\t')).join('\n').toUtf8().toHex().constData());
	}
	// Each letter between two others, 256 at a time. Left out are the blocks where Qt does not know all letters of today.
	for (auto block = 0u; block != 0x200u; ++block) {
		if (ranges::contains(std::array{ 0x5u, 0xBu, 0x1Au, 0xA7u, 0xABu, 0xFEu, 0x1DFu }, block) || (block >= 0xD8 && block < 0xE0)) continue;
		auto sum = 2166136261u;
		for (auto c = std::max(block << 8, 1u); c != (block + 1) << 8; ++c) {
			const auto words = TextUtilities::PrepareSearchWords("a" + QString::fromUcs4((const char32_t*)&c, 1) + "b").join('\n').toUtf8();
			for (const auto b : words) sum = (sum ^ uchar(b)) * 16777619u;
			sum = (sum ^ 255u) * 16777619u;
		}
		printf("C\t%u\t%u\n", block, sum);
	}
}
