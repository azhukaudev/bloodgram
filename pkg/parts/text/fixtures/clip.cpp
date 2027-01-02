// What the original puts on the clipboard for a text, and what it takes from the HTML of others.
//   tools/original api/api_text_entities.cpp,td_ui,td_scheme pkg/parts/text/fixtures/clip.cpp SEED [TIMES] > FILE
// clip.txt has seed 1. TIMES makes the list longer.
#include "api/api_text_entities.h"
#include "data/data_session.h"
#include "data/data_user.h"
#include "data/stickers/data_custom_emoji.h"
#include "history/history_item.h"
#include "history/history.h"
#include "main/main_session.h"
#include "ui/basic_click_handlers.h"
#include "ui/integration.h"
#include "ui/text/text_html_tags.h"
#include "ui/widgets/fields/input_field.cpp"

#include <QtCore/QMimeData>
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

QByteArray Hex(const QString &text) { return text.toUtf8().toHex(); }

QByteArray Bytes(const TextWithTags::Tags &tags) {
	auto buffer = mtpBuffer();
	const auto entities = ConvertTextTagsToEntities(tags);
	MTP_vector<MTPMessageEntity>(Api::EntitiesToMTP(nullptr, entities, Api::ConvertOption::SkipLocal).v).write(buffer);
	return QByteArray(reinterpret_cast<const char*>(buffer.constData()), buffer.size() * 4).toHex();
}

QByteArray Listed(const TextWithTags::Tags &tags) {
	auto result = QByteArray();
	for (const auto &tag : tags) {
		result += QByteArray::number(tag.offset) + ',' + QByteArray::number(tag.length) + ',' + Hex(tag.id) + ';';
	}
	return result;
}

// The part of `insertFromMimeDataInner` that reads HTML.
TextWithTags Pasted(const QString &html, const QString &plain) {
	auto parsed = TextWithTagsFromHtml(html, false);
	if (!parsed || !Ui::HtmlTextMatchesPlainTextStart(parsed->text, plain)) return { plain };
	Ui::TrimFullCoverageTags(*parsed);
	return parsed->tags.isEmpty() ? TextWithTags{ plain } : *parsed;
}

} // namespace

int main(int argc, char **argv) {
	auto interface = Interface();
	Ui::Integration::Set(&interface);
	auto random = std::mt19937(std::stoul(argv[1]));
	const auto times = (argc > 2) ? std::stoi(argv[2]) : 1;
	const auto below = [&](int n) { return int(random() % n); };

	// c|text|marks|text of the copy|HTML|tags|the tags as entities
	const auto words = std::vector<QString>{
		u"a"_q, u"b c"_q, u"word"_q, u"й"_q, u"\U0001F600"_q, u" "_q, u"  "_q, u"\n"_q, u"<b>&\""_q, u"'"_q, u"\u00a0"_q,
		u"t.me/a"_q, u"https://a.b/"_q, u"a@b.com"_q, u"https://a.b/ü?x=1&y=2"_q, u"site.ton"_q, u"https://Exämple.com"_q, u"a.b:80/c"_q,
	};
	const auto addresses = std::vector<QString>{ u"https://c.d/"_q, u"https://a.b/?x=\"1\"&y=<2>"_q, u"tg://user?id=5"_q, u"#part"_q, u"c@d.com"_q };
	for (auto i = 0; i != 200 * times; ++i) {
		auto text = QString();
		auto places = std::vector<int>{ 0 };
		for (auto n = 1 + below(9); n; --n) {
			text += words[below(words.size())];
			places.push_back(int(text.size()));
		}
		struct Range { char kind; int from, till; QString data; };
		auto ranges = std::vector<Range>();
		for (auto n = below(6); n; --n) {
			const auto one = below(places.size()), two = below(places.size());
			auto range = Range{ "bius~cpqQleud"[below(13)], places[std::min(one, two)], places[std::max(one, two)] };
			if (range.from == range.till) continue;
			// The server lets code stand only alone or in a quote, and one link at a time.
			const auto group = [](char kind) { return QString("cp").contains(kind) ? 1 : QString("qQ").contains(kind) ? 2 : QString("led").contains(kind) ? 3 : 0; };
			const auto busy = ranges::any_of(ranges, [&](const Range &other) {
				if (other.till <= range.from || range.till <= other.from) return false;
				const auto a = group(range.kind), b = group(other.kind);
				if (a == 1 && b == 2) return range.kind == 'p' || range.from < other.from || range.till > other.till;
				if (a == 2 && b == 1) return other.kind == 'p' || other.from < range.from || other.till > range.till;
				return a == b ? (a != 0 || range.kind == other.kind) : (a == 1 || b == 1);
			});
			if (busy || (QString("ed").contains(range.kind) && std::abs(one - two) != 1)) continue;
			const auto touches = ranges::any_of(ranges, [&](const Range &other) {
				return group(range.kind) == group(other.kind) && (other.till == range.from || other.from == range.till);
			});
			if (touches) continue;
			const auto visible = text.mid(range.from, range.till - range.from);
			switch (range.kind) {
			case 'Q': range.kind = 'q'; range.data = u"1"_q; break;
			case 'p': range.data = below(2) ? u"c++"_q : below(2) ? u"no name"_q : QString(); break;
			case 'l': range.data = (below(3) || std::abs(one - two) != 1) ? addresses[below(addresses.size())] : UrlClickHandler::EncodeForOpening(visible); break;
			case 'e': range.data = QString::number(1 + below(3)); break;
			case 'd': range.data = below(2) ? u"1700000000:0"_q : u"1700000000:34"_q; break;
			}
			if (range.kind == 'l' && (range.data.contains('\\') || !(range.data.contains('.') || range.data.contains(':') || range.data.startsWith('#')))) continue;
			ranges.push_back(range);
		}
		ranges::stable_sort(ranges, [](const Range &a, const Range &b) { return a.from != b.from ? a.from < b.from : a.till > b.till; });
		auto rich = TextWithEntities{ text };
		auto marks = QByteArray();
		for (const auto &range : ranges) {
			const auto type = [&] {
				switch (range.kind) {
				case 'b': return EntityType::Bold;
				case 'i': return EntityType::Italic;
				case 'u': return EntityType::Underline;
				case '~': return EntityType::StrikeOut;
				case 's': return EntityType::Spoiler;
				case 'c': return EntityType::Code;
				case 'p': return EntityType::Pre;
				case 'l': return EntityType::CustomUrl;
				case 'e': return EntityType::CustomEmoji;
				case 'd': return EntityType::FormattedDate;
				default: return EntityType::Blockquote;
				}
			}();
			rich.entities.push_back({ type, range.from, range.till - range.from, range.data });
			marks += QByteArray(1, range.kind) + ',' + QByteArray::number(range.from) + ',' + QByteArray::number(range.till) + ',' + Hex(range.data) + ';';
		}
		const auto data = MimeDataFromText(TextForMimeData::WithExpandedLinks(rich));
		const auto tags = DeserializeTags(data->data(TagsMimeType()), int(text.size()));
		printf("c|%s|%s|%s|%s|%s|%s\n", Hex(text).constData(), marks.constData(), Hex(data->text()).constData(),
			Hex(data->html()).constData(), Listed(tags).constData(), Bytes(tags).constData());
	}

	// p|HTML|plain text|text|the tags as entities
	const auto pieces = std::vector<QString>{
		u"a"_q, u"b c"_q, u"word "_q, u" "_q, u"\n  "_q, u"й"_q, u"&amp;&lt;b&gt;"_q, u"&nbsp;"_q, u"&#x1F600;"_q, u"&#33;"_q, u"&unknown;"_q, u"\r\n"_q,
		u"@name "_q, u"https://a.b"_q, u"a@b.com"_q,
		u"<b>"_q, u"</b>"_q, u"<strong>"_q, u"</strong>"_q, u"<i>"_q, u"</i>"_q, u"<EM>"_q, u"</EM>"_q, u"<u>"_q, u"</u>"_q, u"<s>"_q, u"</s>"_q, u"<del>"_q, u"</del>"_q,
		u"<tg-spoiler>"_q, u"</tg-spoiler>"_q, u"<code>"_q, u"</code>"_q, u"<pre>"_q, u"</pre>"_q, u"<blockquote>"_q, u"</blockquote>"_q,
		u"<p>"_q, u"</p>"_q, u"<div>"_q, u"</div>"_q, u"<li>"_q, u"</li>"_q, u"<br>"_q, u"<br/>"_q, u"<br class=\"Apple-interchange-newline\">"_q,
		u"<a href=\"https://a.b\">"_q, u"<a href='https://c.d/?x=1&amp;y=2'>"_q, u"<a href=mailto:a@b.com>"_q, u"<a name=x>"_q, u"</a>"_q, u"</a>"_q,
		u"<span style=\"font-weight: 700; font-style:italic\">"_q, u"<span style='font-weight:400;text-decoration:none'>"_q,
		u"<b style=\"font-weight:normal\">"_q, u"<span class=\"s1 other\">"_q, u"<span class=s2>"_q, u"<span class=\"tg-spoiler\">"_q,
		u"<span style=\"TEXT-DECORATION: underline line-through !important\">"_q, u"</span>"_q, u"</span>"_q,
		u"<!-- <b> -->"_q, u"<img src=x>"_q, u"<script>"_q, u"</script>"_q, u"<span hidden>"_q, u"<div style=\"display: none\">"_q, u"<wbr>"_q, u"<b/>"_q,
	};
	for (auto i = 0; i != 400 * times; ++i) {
		auto html = below(3) ? QString() : u"<html><head><style type=\"text/css\"><!-- p.p1, span.s1 {font-weight: bold} .s2 {text-decoration: underline; font-style: \"a;b\"} --></style></head><body>"_q;
		for (auto n = 1 + below(16); n; --n) html += pieces[below(pieces.size())];
		const auto plain = below(5) ? u"plain"_q : u"@name plain"_q;
		const auto pasted = Pasted(html, plain);
		printf("p|%s|%s|%s|%s\n", Hex(html).constData(), Hex(plain).constData(), Hex(pasted.text).constData(), Bytes(pasted.tags).constData());
	}
	fflush(stdout);
	std::_Exit(0);
}
