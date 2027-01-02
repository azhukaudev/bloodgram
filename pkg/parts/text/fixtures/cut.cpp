// Long texts, and the messages in which the original sends them.
//   tools/original api/api_text_entities.cpp,td_ui,td_scheme pkg/parts/text/fixtures/cut.cpp 1 > pkg/parts/text/fixtures/cut.txt
#include "api/api_text_entities.h"
#include "data/data_session.h"
#include "data/data_user.h"
#include "data/stickers/data_custom_emoji.h"
#include "history/history_item.h"
#include "history/history.h"
#include "main/main_session.h"
#include "ui/text/text_utilities.h"
#include "ui/widgets/fields/input_field.h"

#include <cstdio>
#include <random>

using namespace TextUtilities;
using Field = Ui::InputField;

namespace Ui::Emoji::internal { void Init(); }

DocumentId Data::ParseCustomEmojiData(QStringView data) { return data.toULongLong(); }
UserId Main::Session::userId() const { std::abort(); }
not_null<UserData*> Data::Session::user(UserId) { std::abort(); }
HistoryItem *Data::Session::messageWithPeer(PeerId) const { std::abort(); }
MTPInputPeer PeerData::input() const { std::abort(); }
Data::Session &PeerData::owner() const { std::abort(); }
MTPInputUser UserData::inputUser() const { std::abort(); }

namespace {

QByteArray Bytes(const EntitiesInText &entities) {
	auto buffer = mtpBuffer();
	MTP_vector<MTPMessageEntity>(Api::EntitiesToMTP(nullptr, entities, Api::ConvertOption::SkipLocal).v).write(buffer);
	return QByteArray(reinterpret_cast<const char*>(buffer.constData()), buffer.size() * 4).toHex();
}

// From apiwrap.cpp.
EntitiesInText PartEntities(const TextWithEntities &text, int start, int length) {
	auto result = Ui::Text::Mid(text, start, length).entities;
	const auto changedByCut = [&](EntityInText entity) {
		if (entity.type() != EntityType::Url && !EntityReplacesText(entity)) {
			return false;
		}
		entity.shiftRight(start);
		return !text.entities.contains(entity);
	};
	result.erase(ranges::remove_if(result, changedByCut), result.end());
	return result;
}

} // namespace

int main(int, char **argv) {
	Ui::Emoji::internal::Init();
	auto random = std::mt19937(std::stoul(argv[1]));
	const auto below = [&](int n) { return int(random() % n); };
	const auto parts = std::vector<QString>{
		u"a"_q, u"b c"_q, u"word"_q, u"й"_q, u" "_q, u". "_q, u", "_q, u"! "_q, u"; "_q, u"-"_q, u"\n"_q, u"\n\n"_q, u"  "_q,
		u"\U0001F600"_q, u"\u2764\uFE0F"_q, u"\U0001F468\u200D\U0001F469\u200D\U0001F467"_q, u"\U0001F1E9\U0001F1EA"_q,
		u"\U00010348"_q, u"e\u0301"_q, u"“"_q, u"…"_q, u"\u00a0"_q, u"\u3000"_q, u"\u200b"_q, u"\ufffc"_q, u"longerword"_q,
	};
	const auto links = std::vector<QString>{ u" t.me/abc "_q, u" #tag "_q, u" @durov "_q, u" https://a.b/c?d "_q, u" a@b.com "_q, u" /start "_q };
	for (auto i = 0; i != 400; ++i) {
		// The original loses the links it found when there are marks before them, so a text has the one or the other.
		const auto marked = below(3) != 0;
		// When a cut has to go through a link or a mark that does not allow it, the original puts all later ones at wrong
		// places for the next cut. So they are shorter than half a message here.
		const auto limit = marked ? 10 + below(40) : 36 + below(20);
		auto text = QString();
		for (auto n = below(60); n; --n) {
			text += (!marked && !below(3)) ? links[below(links.size())] : parts[below(parts.size())];
		}
		const auto size = int(text.size());
		struct Range { int from = 0; int till = 0; QString tag; };
		auto ranges = std::vector<Range>();
		for (auto n = (marked && size) ? below(7) : 0; n; --n) {
			const auto kind = below(10);
			const auto most = (kind < 4) ? size : std::max(limit / 2 - 6, 1);
			auto from = below(size), till = std::min(from + 1 + below(most), size);
			const auto inside = [&](int at) { return at < size && text[at].isLowSurrogate(); };
			if (inside(from) || inside(till)) continue;
			const auto id = below(2) + 1;
			const auto tag = std::vector<QString>{
				Field::kTagPre + u"cpp"_q, Field::kTagBlockquote, Field::kTagBlockquoteCollapsed, Field::kTagCode,
				Field::kTagBold, Field::kTagItalic, Field::kTagSpoiler, u"https://c.d/"_q,
				Field::CustomEmojiLink(QString::number(id * 5368324170671202286ULL)),
				Field::kTagUnderline,
			}[kind];
			const auto single = [](int kind) { return kind < 4 || kind == 7 || kind == 8; };
			if (single(kind) && ranges::any_of(ranges, [&](const Range &other) {
				return other.from < till && from < other.till;
			})) continue;
			if (ranges::any_of(ranges, [&](const Range &other) {
				return other.from < till && from < other.till && (other.tag == tag || (other.till - other.from) >= limit / 2 - 6);
			})) continue;
			ranges.push_back({ from, till, tag });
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

		// The rest is `ApiWrap::sendMessage`.
		auto left = TextWithEntities{ text, ConvertTextTagsToEntities(tags) };
		printf("%d|%s|%s|", limit, text.toUtf8().toHex().constData(), Bytes(left.entities).constData());
		PrepareForSending(left, TextParseLinks | TextParseHashtags | TextParseMentions | TextParseBotCommands);
		const auto original = (left.text.size() > limit && !left.entities.empty()) ? left : TextWithEntities();
		auto position = 0;
		auto sending = TextWithEntities();
		while (CutPart(sending, left, limit)) {
			Trim(left);
			Trim(sending);
			const auto length = int(sending.text.size());
			if (length > 0 && length < original.text.size()) {
				const auto start = int(original.text.indexOf(sending.text, position));
				sending.entities = PartEntities(original, start, length);
				position = start + length;
			}
			// We do not send what is only spaces.
			if (length > 0) printf("%s,%s;", sending.text.toUtf8().toHex().constData(), Bytes(sending.entities).constData());
		}
		printf("\n");
	}
}
