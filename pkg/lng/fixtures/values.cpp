// Sizes, times, money and phone numbers as the original writes them, for values_tests.blood. SEED changes the values.
//   tools/original wallet/wallet_fiat.cpp,ui/text/format_values.cpp,ui/controls/ton_common.cpp,core/credits_amount.cpp,data/components/credits.cpp,info/channel_statistics/earn/earn_format.cpp,countries/countries_instance.cpp,td_lang,td_scheme pkg/lng/fixtures/values.cpp > pkg/lng/fixtures/values.txt
#include "scheme.h"
#include "lang/lang_keys.h"
#include "lang/lang_tag.h"
#include "lang_auto_keys.h"
#include "lang/lang_instance.h"
#include "core/credits_amount.h"
#include "countries/countries_instance.h"
#include "info/channel_statistics/earn/earn_format.h"
#include "ui/controls/ton_common.h"
#include "ui/text/format_values.h"
#include "wallet/wallet_fiat.h"
#include <QtCore/QLocale>
#include <QtCore/QSize>
#include <cstdio>
#include <cstdlib>
#include <random>

namespace Lang {
bool details::IsNonDefaultPlural(ushort) { return true; }
QString details::Current(ushort key) { return GetOriginalValue(key); }
}

static void Line(const char *kind, const QStringList &fields) { printf("%s\t%s\n", kind, fields.join('\t').toUtf8().constData()); }
static QString N(int64 n) { return QString::number(n); }
static QString D(double x) { return QString::number(x, 'g', 17); }
// The original writes "-0 Stars" for less than a millionth below zero.
static QString Zero(QString s) { return s.startsWith("-0 ") ? s.mid(1) : s; }

int main() {
	const auto seed = getenv("SEED");
	auto random = std::mt19937_64(seed ? atoi(seed) : 1);
	const auto upTo = [&](int64 n) { return int64(random() % uint64(n)); };
	// Any size is as likely as any other one.
	const auto any = [&](int bits) { return upTo(int64(1) << upTo(bits + 1)); };
	const auto pick = [&](const auto &list) { return list[upTo(std::size(list))]; };
	const auto digits = [&](int count) { auto s = QString(); while (count-- > 0) s += QChar('0' + int(upTo(10))); return s; };

	QLocale::setDefault(QLocale(QLocale::English, QLocale::UnitedStates));
	for (auto i = 0; i != 300; ++i) {
		const auto size = any(40), ready = upTo(size + 1);
		Line("size", { N(size), N(ready), Ui::FormatSizeText(size), Ui::FormatDownloadText(ready, size), Ui::FormatProgressText(ready, size) });
		const auto units = std::vector<int64>{ 1, 60, 3600, 86400, 86400 * 7, 86400 * 31, 86400 * 365 };
		const auto s = (i % 3) ? pick(units) * upTo(40) : any(26), other = any(16);
		// From one to four weeks the original counts days from seconds, and says "2 weeks 0 days" when some are left over.
		const auto whole = (s >= 86400 * 7 && s < 86400 * 31) ? s - s % 86400 : s;
		Line("time", { N(s), N(other), N(size), Ui::FormatDurationText(s), Ui::FormatDurationWords(s), Ui::FormatDurationWordsSlowmode(s), Ui::FormatDurationAndSizeText(s, size), Ui::FormatGifAndSizeText(size),
			Ui::FormatPlayedText(other, s), Ui::FormatTTL(whole), Ui::FormatTTLAfter(s), Ui::FormatTTLTiny(s), Ui::FormatTTLBadge(s), Ui::FormatMuteFor(whole), Ui::FormatMuteForTiny(s), Ui::FormatResetCloudPasswordIn(whole) });
	}

	for (const auto &code : QString(
			"AED AFN ALL AMD ARS AUD AZN BAM BDT BGN BHD BND BOB BRL BYN CAD CHF CLP CNY COP CRC CZK DKK DOP DZD EGP ETB EUR GBP GEL GHS GTQ HKD HNL HRK HUF IDR ILS "
			"INR IQD IRR ISK JMD JOD JPY KES KGS KRW KZT LBP LKR MAD MDL MMK MNT MOP MUR MVR MXN MYR MZN NGN NIO NOK NPR NZD PAB PEN PHP PKR PLN PYG QAR RON RSD RUB "
			"SAR SEK SGD SYP THB TJS TRY TTD TWD TZS UAH UGX USD UYU UZS VEF VND YER ZAR VUV WST XAF XCD XOF XPF ZMW ANG RWF PGK TOP SBD SCR SHP SLL SOS SRD STD SVC "
			"SZL AOA AWG BBD BIF BMD BSD BWP BZD CDF CVE DJF FJD FKP GIP GMD GNF GYD HTG KHR KMF KYD LAK LRD LSL MGA MKD MWK NAD CLF KWD LYD OMR TND UYI MRO").split(' ')) {
		Line("currency", { code, Ui::CurrencyEnglishName(code), Ui::KnownCurrency(code) ? "known" : "", Ui::FillAmountAndCurrency(-1234567, code), Ui::FillAmountAndCurrency(500000, code) });
	}
	for (const auto &name : { "en_US", "de_DE", "pl_PL", "ar_EG", "sv_SE", "en_IN" }) {
		const auto l = QLocale(QString::fromLatin1(name));
		QLocale::setDefault(l);
		const auto numbers = std::map<QString, QStringList>{ { "pl_PL", { "2", "3", "3" } }, { "en_IN", { "1", "2", "3" } } };
		const auto sizes = numbers.contains(name) ? numbers.at(name) : QStringList{ "1", "3", "3" };
		Line("locale", QStringList{ name, l.zeroDigit(), l.decimalPoint(), l.groupSeparator(), l.negativeSign() } + sizes);
		const auto currencies = std::vector<const char*>{ "USD", "EUR", "JPY", "BHD", "DKK", "IRR", "KGS", "CHF", "BRL", "VND", "INR", "XTR", "AFN", "UAH", "RUB", "ISK", "JOD", "TON", "XOF", "AED" };
		for (auto i = 0; i != 150; ++i) {
			// A larger amount of money loses its last digits in the original, which divides it as a float.
			const auto amount = (upTo(3) ? 1 : -1) * any(45) * (upTo(3) ? 1 : 100);
			const auto currency = QString::fromLatin1(pick(currencies));
			Line("money", { N(amount), currency, Ui::FillAmountAndCurrency(amount, currency), Ui::FillAmountAndCurrency(amount, currency, true) });
			const auto nanos = (upTo(4) ? 1 : -1) * ((upTo(3)) ? any(60) : upTo(5000) * 100'000'000);
			const auto rate = Wallet::FiatRate{ (currency == "XTR") ? u"USD"_q : currency, upTo(20) ? any(40) / 1000000. : 0. };
			const auto places = int(upTo(7)) - 1;
			Line("fiat", { N(nanos), rate.currency, D(rate.perGram), N(places), Wallet::FormatFiat(nanos, rate, places), Wallet::FormatFiat(nanos, rate, places, true), Wallet::FormatFiatAmount(nanos, rate, places) });
			const auto part = int(upTo(6));
			const auto stars = CreditsAmount(nanos / 1'000'000'000, nanos % 1'000'000'000);
			Line("grams", { N(nanos), N(part), Wallet::GramMinorPart(nanos, part), Zero(PrepareCreditsAmountText(CreditsAmount(stars.whole(), stars.nano(), CreditsType::Ton))),
				Zero(PrepareCreditsAmountText(stars)), Lang::FormatCreditsAmountToShort(stars).string });
			const auto price = (1 + upTo(300)) / 100.;
			const auto after = int(upTo(4));
			Line("usd", { D(stars.value() * price), N(after ? after : 2), Info::ChannelEarn::ToUsd(stars, price, after) });
		}
	}
	// These two ask the system for its point, so they are the same for every locale.
	Line("point", { Ui::TonAmountSeparator(), QLocale::system().groupSeparator(), QLocale::system().negativeSign() });
	for (auto i = 0; i != 200; ++i) {
		const auto nanos = (upTo(4) ? 1 : -1) * ((upTo(3)) ? any(62) : upTo(5000) * 100'000'000);
		const auto full = Ui::FormatTonAmount(nanos).full;
		Line("ton", { N(nanos), full, Ui::FormatTonAmount(nanos, Ui::TonFormatFlag::Simple).full, tr::lng_action_gram_transfer_amount(tr::now, lt_count, nanos / float64(Ui::kNanosInOne), lt_amount, full) });
		auto typed = digits(upTo(12));
		if (upTo(5)) typed += pick(std::vector<const char*>{ ".", "," }) + digits(upTo(4) ? upTo(11) : 0);
		if (!upTo(6)) typed += QString(int(upTo(14)), '0');
		if (!upTo(9)) typed.insert(upTo(typed.size() + 1), pick(std::vector<const char*>{ ".", ",", "x", "-" }));
		// The largest whole number with a part after it does not fit any more, and the original does not notice.
		if (typed.startsWith("9223372036")) continue;
		// The original reads a minus too, and then every caller refuses the amount.
		const auto parsed = typed.startsWith('-') ? std::nullopt : Ui::ParseTonAmountString(typed);
		Line("typed", { typed, parsed ? N(*parsed) : QString() });
	}

	// First the built-in list, with the empty prefix that the server sends for a code without any. Then others.
	for (auto round = 0; round != 8; ++round) {
		auto list = std::vector<Countries::Info>();
		if (!round) {
			list = Countries::CountriesInstance().list();
			for (auto &info : list) for (auto &code : info.codes) if (code.prefixes.empty()) code.prefixes.push_back(QString());
			Line("built_in", {});
			for (const auto &info : list) Line("country", { info.name, info.iso2, info.alternativeName, info.codes[0].callingCode, info.codes[0].prefixes[0], info.codes[0].patterns.empty() ? QString() : info.codes[0].patterns[0], N(info.codes.size() + info.codes[0].prefixes.size() + info.codes[0].patterns.size()) });
		} else {
			Line("list", {});
			for (auto i = 0; i != 25; ++i) {
				const auto iso = QString() + QChar('A' + i) + QChar('A' + int(upTo(26)));
				auto info = Countries::Info{ .name = "Land " + N(i), .iso2 = iso };
				for (auto k = upTo(3); k >= 0; --k) {
					auto code = Countries::CallingCodeInfo{ .callingCode = N(1 + upTo(upTo(2) ? 9 : 200)) };
					for (auto n = upTo(3); n > 0; --n) code.prefixes.push_back(digits(1 + upTo(2)));
					if (code.prefixes.empty()) code.prefixes.push_back(QString());
					for (auto n = upTo(4); n > 0; --n) {
						auto pattern = QString();
						for (auto j = 2 + upTo(9); j > 0; --j) {
							pattern += upTo(6) ? QChar('X') : QChar('0' + int(upTo(4)));
							if (j > 1 && !upTo(3)) pattern += ' ';
						}
						code.patterns.push_back(pattern);
					}
					Line("code", { info.name, iso, code.callingCode, QStringList(code.prefixes.begin(), code.prefixes.end()).join(','), QStringList(code.patterns.begin(), code.patterns.end()).join(',') });
					info.codes.push_back(code);
				}
				list.push_back(info);
			}
		}
		const auto copy = list;
		auto &all = Countries::Instance();
		all.setList(std::move(list));
		for (auto i = 0; i != (round ? 60 : 300); ++i) {
			const auto &codes = pick(copy).codes;
			auto phone = (upTo(5) ? pick(codes).callingCode : QString()) + digits(upTo(12));
			for (auto &ch : phone) if (round && ch > '3' && !upTo(2)) ch = QChar('0' + int(upTo(4)));
			const auto raw = phone;
			if (!upTo(3)) phone.insert(0, '+');
			if (!upTo(5) && !phone.isEmpty()) phone.insert(1 + upTo(phone.size()), ' ');
			auto groups = QStringList();
			for (const auto n : Countries::Groups(raw)) groups.push_back(N(n));
			Line("phone", { phone, raw, Ui::FormatPhone(phone), groups.join(','), Countries::ExtractPhoneCode(raw), all.validPhoneCode(raw), all.countryISO2ByPhone(raw), all.countryNameByISO2(all.countryISO2ByPhone(raw)),
				all.flagEmojiByISO2(all.countryISO2ByPhone(raw)) });
		}
	}
}
