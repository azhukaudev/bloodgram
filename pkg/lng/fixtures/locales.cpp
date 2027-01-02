// How the original writes numbers in other languages, for lng_tests.blood:
//   tools/original td_lang pkg/lng/fixtures/locales.cpp > pkg/lng/fixtures/locales.txt
#include "lang/lang_tag.h"
#include "lang_auto.h"
#include "core/credits_amount.h"
#include <QtCore/QLocale>
#include <QtCore/private/qlocale_p.h>
#include <cstdio>
#include <set>

namespace Lang::details { bool IsNonDefaultPlural(ushort) { return true; } }

static uint32_t text(uint32_t h, const QString &s) {
	for (const auto ch : s) h = (h ^ ch.unicode()) * 16777619u;
	return (h ^ 0x10000u) * 16777619u;
}

int main() {
	auto seen = std::set<QString>();
	for (const auto &locale : QLocale::matchingLocales(QLocale::AnyLanguage, QLocale::AnyScript, QLocale::AnyTerritory)) {
		const auto g = QLocalePrivate::get(locale)->m_data->groupSizes();
		const auto fields = QStringList{ locale.zeroDigit(), locale.decimalPoint(), locale.groupSeparator(), locale.negativeSign(),
			QString::number(g.first), QString::number(g.higher), QString::number(g.least) }.join('\t');
		// One locale for each way to write numbers. C leaves out the groups, which no system locale does.
		if (locale.language() == QLocale::C || !seen.emplace(fields).second) continue;
		QLocale::setDefault(locale);
		auto h = 2166136261u;
		for (auto k = int64(0); k != 60; ++k) {
			const auto x = double(k);
			for (const auto v : { k * k * k * k * 37, -k * 997, k * 99999999937 }) h = text(h, Lang::FormatCountDecimal(v));
			// Where a digit takes two units the original cuts the last zero in half.
			if (locale.zeroDigit().size() > 1) continue;
			for (const auto v : { x, -x / 8., x * x * x * 1234.5678, x * 0.0000004, x * 100000. + 0.1 }) {
				h = text(h, Lang::FormatExactCountDecimal(v));
				h = text(h, Lang::FormatExactCountDecimal(base::SafeRound(v * 100.) / 100.));
				h = text(h, Lang::Plural(Lang::kPluralKeyBaseForCloudValue, v, lt_count_decimal).replacement);
			}
			for (const auto whole : { k, k * 2500, -k * 7000 }) h = text(h, Lang::FormatCreditsAmountToShort(CreditsAmount(whole, 250'000'000)).string);
		}
		printf("%s\t%s\t%u\n", locale.name().toUtf8().constData(), fields.toUtf8().constData(), h);
	}
}
