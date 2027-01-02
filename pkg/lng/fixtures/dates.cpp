// The original's words for days and times, for dates_tests.blood. SEED changes the moments.
//   tools/original data/data_peer_values.cpp,ui/text/format_values.cpp,td_lang,td_scheme pkg/lng/fixtures/dates.cpp > pkg/lng/fixtures/dates.txt
#include "scheme.h"
#include "lang/lang_keys.h"
#include "lang/lang_tag.h"
#include "lang/lang_instance.h"
#include "ui/text/format_values.h"
#include "data/data_peer_values.h"
#include "data/data_lastseen_status.h"
#include "base/unixtime.h"
#include <QtCore/QLocale>
#include <QtCore/QDateTime>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <random>

namespace Lang {
bool details::IsNonDefaultPlural(ushort) { return true; }
QString details::Current(ushort key) { return GetOriginalValue(key); }
}

static int64_t Now = 0;
// Qt and the original are linked in, so they take these clocks and not those of the system.
extern "C" time_t time(time_t *out) { if (out) *out = Now; return Now; }
extern "C" int clock_gettime(clockid_t id, timespec *out) {
	const auto other = (id == CLOCK_REALTIME) ? 0 : clock_gettime_nsec_np(id);
	*out = (id == CLOCK_REALTIME) ? timespec{ Now, 0 } : timespec{ time_t(other / 1000000000), long(other % 1000000000) };
	return 0;
}

// Patterns of Qt say AP where those of Unicode say a.
static QByteArray Pattern(QString s) {
	for (const auto half : { "AP", "ap", "Ap", "aP" }) s.replace(QString::fromLatin1(half), u"a"_q);
	return s.toUtf8();
}

int main() {
	const auto seed = getenv("SEED");
	auto random = std::mt19937(seed ? atoi(seed) : 1);
	const auto upTo = [&](int64_t n) { return int64_t(random() % uint64_t(n)); };
	for (const auto &[name, zone] : std::vector<std::pair<const char*, const char*>>{ { "en_US", "America/New_York" }, { "de_DE", "Europe/Berlin" }, { "ru_RU", "Asia/Kathmandu" },
			{ "ja_JP", "Asia/Tokyo" }, { "bn_BD", "Africa/Cairo" }, { "en_GB", "America/Sao_Paulo" }, { "ko_KR", "Pacific/Apia" } }) {
		setenv("TZ", zone, 1);
		tzset();
		const auto locale = QLocale(QString::fromLatin1(name));
		QLocale::setDefault(locale);
		printf("%s\t%s\t%s\t%s\t%s\t%s\t%s\n", name, zone, locale.zeroDigit().toUtf8().constData(), Pattern(locale.dateFormat(QLocale::ShortFormat)).constData(),
			Pattern(locale.timeFormat(QLocale::ShortFormat)).constData(), locale.amText().toUtf8().constData(), locale.pmText().toUtf8().constData());
		for (auto i = 0; i != 60; ++i) {
			if (i % 5 == 0) Now = 1400000000 + upTo(500000000);
			const auto ranges = std::array<int64_t, 6>{ 4000, 50000, 200000, 1000000, 40000000, 200000000 };
			const auto range = ranges[upTo(6)];
			// What is ahead happens too: a clock that is late, a message for later.
			const auto at = Now - upTo(range) + (upTo(4) ? 0 : upTo(range));
			const auto when = QDateTime::fromSecsSinceEpoch(at);
			const auto day = when.date();
			printf("\t%lld\t%lld", (long long)Now, (long long)at);
			for (const auto &text : { langDayOfMonth(day), langDayOfMonthFull(day), langDayOfMonthShort(day), langMonthFull(day), langDayOfWeek(day), langDayOfWeekFull(day.dayOfWeek()),
					langDateTime(when), langDateTimeFull(when), Ui::FormatDateTime(when), Ui::FormatDateTimeSavedFrom(when), Ui::FormatDialogsDate(when) }) printf("\t%s", text.toUtf8().constData());
			using Status = Data::LastseenStatus;
			auto statuses = std::vector<Status>{ Status::OnlineTill(at), Status::OnlineTill(at, true) };
			if (i < 5) for (const auto status : { Status::Recently(), Status::WithinWeek(), Status::WithinMonth(), Status::LongAgo(), Status::OnlineTill(i) }) statuses.push_back(status);
			for (const auto status : statuses) printf("\t%s %lld", Data::OnlineText(status, Now).toUtf8().constData(), (long long)Data::OnlineChangeTimeout(status, Now) / 1000);
			printf("\n");
		}
	}
}
