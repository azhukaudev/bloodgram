// Texts with signs such as `**` and `> `, and what a field of the original makes of them when a message is sent.
//   tools/original api/api_text_entities.cpp,td_ui,td_scheme pkg/parts/text/fixtures/typed.cpp 1 > pkg/parts/text/fixtures/typed.txt
// The field is never shown, and the program does not come to the front.
#include "api/api_text_entities.h"
#include "base/integration.h"
#include "data/data_session.h"
#include "data/data_user.h"
#include "data/stickers/data_custom_emoji.h"
#include "history/history_item.h"
#include "history/history.h"
#include "main/main_session.h"
#include "styles/style_widgets.h"
#include "ui/effects/animations.h"
#include "ui/emoji_config.cpp"
#include "ui/integration.h"
#include "ui/style/style_core.h"
#include "ui/widgets/fields/input_field.h"

#include <QtWidgets/QApplication>
#include <cstdio>
#include <random>

using namespace TextUtilities;
using Field = Ui::InputField;

namespace crl { rpl::producer<> on_main_update_requests() { return rpl::never<>(); } }

DocumentId Data::ParseCustomEmojiData(QStringView data) { return data.toULongLong(); }
UserId Main::Session::userId() const { std::abort(); }
not_null<UserData*> Data::Session::user(UserId) { std::abort(); }
HistoryItem *Data::Session::messageWithPeer(PeerId) const { std::abort(); }
MTPInputPeer PeerData::input() const { std::abort(); }
Data::Session &PeerData::owner() const { std::abort(); }
MTPInputUser UserData::inputUser() const { std::abort(); }

namespace {

struct Base final : base::Integration {
	using Integration::Integration;
	void enterFromEventLoop(FnMut<void()> &&method) override { method(); }
	bool logSkipDebug() override { return true; }
	void logMessageDebug(const QString &) override {}
	void logMessage(const QString &) override {}
};

struct Interface final : Ui::Integration {
	void postponeCall(FnMut<void()> &&callable) override { callable(); }
	void registerLeaveSubscription(not_null<QWidget*>) override {}
	void unregisterLeaveSubscription(not_null<QWidget*>) override {}
	QString emojiCacheFolder() override { return QString(); }
	QString fontsCacheFolder() override { return QString(); }
	QString openglCheckFilePath() override { return QString(); }
	QString angleBackendFilePath() override { return QString(); }
	void touchCounterIncrement() override {}
	int touchCounterNow() override { return 0; }
};

struct Range {
	char kind = 0;
	int from = 0;
	int till = 0;
	QString data; // for the test
	QString tag; // for the original
};

QByteArray Bytes(const EntitiesInText &entities) {
	auto buffer = mtpBuffer();
	MTP_vector<MTPMessageEntity>(Api::EntitiesToMTP(nullptr, entities, Api::ConvertOption::SkipLocal).v).write(buffer);
	return QByteArray(reinterpret_cast<const char*>(buffer.constData()), buffer.size() * 4).toHex();
}

} // namespace

int main(int argc, char **argv) {
	qputenv("QT_QPA_PLATFORM", "cocoa");
	qputenv("QT_MAC_DISABLE_FOREGROUND_APPLICATION_TRANSFORM", "1");
	auto app = QApplication(argc, argv);
	style::SetDevicePixelRatio(1);
	auto base = Base(argc, argv);
	base::Integration::Set(&base);
	auto interface = Interface();
	Ui::Integration::Set(&interface);
	auto animations = Ui::Animations::Manager();
	style::StartManager(100);
	// `Ui::Emoji::Init` without the pictures.
	Ui::Emoji::internal::Init();
	Ui::Emoji::SizeNormal = Ui::Emoji::SizeLarge = st::emojiSize;

	auto random = std::mt19937(std::stoul(argv[1]));
	const auto below = [&](int n) { return int(random() % n); };
	const auto signs = std::vector<QString>{ u"**"_q, u"__"_q, u"~~"_q, u"`"_q, u"```"_q, u"||"_q };
	const auto rest = std::vector<QString>{
		u"a"_q, u"b c"_q, u"word"_q, u"й"_q, u"\U0001F600"_q, u"\u2764\uFE0F"_q, u"\U00010348"_q, u" "_q, u"\n"_q, u"\n\n"_q,
		u"*"_q, u"_"_q, u"~"_q, u"|"_q, u"."_q, u"/"_q, u"("_q, u"«"_q, u"…"_q, u"\u00a0"_q, u"\u2028"_q, u"#"_q,
		u"cpp\n"_q, u"C++\n"_q, u"\n> "_q, u"\n>"_q, u"> "_q, u"\n\\> "_q, u"\\"_q, u"\n> word"_q, u"\n>\n"_q,
		u" t.me/a"_q, u"https://a.b/"_q, u"a@b.com"_q, u"/x "_q,
	};
	for (auto i = 0; i != 1500; ++i) {
		auto text = QString();
		const auto quotes = !below(3);
		for (auto n = below(16); n; --n) {
			text += (quotes && below(3))
				? rest[24 + below(7)]
				: below(2)
				? signs[below(4) ? below(6) : 0]
				: rest[below(rest.size())];
		}
		if (quotes && below(2)) text = u"> "_q + text;
		const auto size = int(text.size());
		auto ranges = std::vector<Range>();
		for (auto n = (size && !below(3)) ? below(4) : 0; n; --n) {
			auto range = Range{ "bius~cpql"[below(9)], below(size + 1), below(size + 1) };
			if (range.from > range.till) std::swap(range.from, range.till);
			const auto inside = [&](int at) { return at < size && (text[at].isLowSurrogate() || text[at] == QChar(0xFE0F)); };
			if (range.from == range.till || inside(range.from) || inside(range.till)) continue;
			const auto busy = ranges::any_of(ranges, [&](const Range &other) {
				return other.kind == range.kind
					|| QString("cpq").contains(other.kind)
					|| QString("cpq").contains(range.kind);
			});
			if (busy) continue;
			switch (range.kind) {
			case 'b': range.tag = Field::kTagBold; break;
			case 'i': range.tag = Field::kTagItalic; break;
			case 'u': range.tag = Field::kTagUnderline; break;
			case '~': range.tag = Field::kTagStrikeOut; break;
			case 's': range.tag = Field::kTagSpoiler; break;
			case 'c': range.tag = Field::kTagCode; break;
			case 'p': range.tag = Field::kTagPre; break;
			case 'q': range.data = "0"; range.tag = Field::kTagBlockquote; break;
			case 'l': range.data = range.tag = u"https://c.d/"_q; break;
			}
			ranges.push_back(range);
		}
		auto tags = TextWithTags::Tags();
		for (auto at = 0; at != size; ++at) {
			auto list = QList<QStringView>();
			for (const auto &range : ranges) {
				if (range.from <= at && at < range.till) list.push_back(range.tag);
			}
			const auto id = JoinTag(list);
			if (id.isEmpty()) continue;
			if (!tags.isEmpty() && tags.back().offset + tags.back().length == at && tags.back().id == id) {
				++tags.back().length;
			} else {
				tags.push_back({ at, 1, id });
			}
		}

		auto field = Field(nullptr, st::defaultInputField, Field::Mode::MultiLine, nullptr, TextWithTags());
		field.setMarkdownReplacesEnabled(true);
		field.setTextWithTags({ text, tags });
		// The field can change a text that is put into it. What counts is what it holds then.
		const auto held = field.getTextWithTags();
		const auto was = below(8) ? QString() : QString("a\n> b");
		const auto sent = field.getTextWithAppliedMarkdown(was);
		printf("%s|%s|%s|%s|%s\n",
			held.text.toUtf8().toHex().constData(),
			Bytes(ConvertTextTagsToEntities(held.tags)).constData(),
			was.toUtf8().toHex().constData(),
			sent.text.toUtf8().toHex().constData(),
			Bytes(ConvertTextTagsToEntities(sent.tags)).constData());
	}
	fflush(stdout);
	std::_Exit(0);
}
