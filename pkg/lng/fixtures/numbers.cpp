// The numbers of lang/lang_tag.cpp, for lng_tests.blood:
//   tools/original td_lang pkg/lng/fixtures/numbers.cpp > pkg/lng/fixtures/numbers.txt
#include "lang/lang_tag.h"
#include "lang_auto.h"
#include <QtCore/QLocale>
#include <cstdio>

namespace Lang::details { bool IsNonDefaultPlural(ushort) { return true; } }

static uint32_t mixed(uint32_t h, int64 v) { return (h ^ uint32_t(v)) * 16777619u; }
static uint32_t text(uint32_t h, const QString &s) {
	for (const auto ch : s) h = (h ^ ch.unicode()) * 16777619u;
	return (h ^ 0x10000u) * 16777619u;
}

int main() {
	QLocale::setDefault(QLocale(QLocale::English, QLocale::UnitedStates));
	for (const auto code : { "en", "ru", "ar", "lv", "pl", "mo", "fil" }) {
		Lang::UpdatePluralRules(QString::fromLatin1(code));
		auto plural = 2166136261u, shorts = 2166136261u;
		for (const auto type : { lt_count, lt_count_short, lt_count_decimal }) {
			for (auto k = int64(0); k != 4000; ++k) {
				for (const auto v : { double(k), double(-k), k / 7., k / 8. - 100., double(k * k * k * 37), k * 0.0000004, k * 1000. + 0.5 }) {
					const auto r = Lang::Plural(Lang::kPluralKeyBaseForCloudValue, v, type);
					// The original makes a shortened number ten times too large and picks the form of that one.
					plural = text(mixed(plural, (type == lt_count_short) ? 0 : r.keyShift), r.replacement);
				}
			}
		}
		for (auto k = int64(0); k != 4000; ++k) {
			for (const auto v : { k, k * k * 13, -k * k * k * 37, k * 999999937 }) {
				for (const auto onlyK : { false, true }) {
					const auto r = Lang::FormatCountToShort(v, onlyK);
					shorts = text(mixed(shorts, r.shortened), r.string);
				}
				shorts = text(shorts, Lang::FormatCountDecimal(v));
			}
		}
		printf("%s %u %u\n", code, plural, shorts);
	}
}
