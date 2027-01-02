// Texts with marks, and what the original makes of them: the entities of a draft, and text and entities of a message.
//   tools/original api/api_text_entities.cpp,td_ui,td_scheme pkg/parts/text/fixtures/send.cpp 1 > pkg/parts/text/fixtures/send.txt
#include "api/api_text_entities.h"
#include "data/data_session.h"
#include "data/data_user.h"
#include "data/stickers/data_custom_emoji.h"
#include "history/history_item.h"
#include "history/history.h"
#include "main/main_session.h"
#include "ui/widgets/fields/input_field.h"

#include <cstdio>
#include <random>

using namespace TextUtilities;
using Field = Ui::InputField;

// From data_custom_emoji.cpp.
DocumentId Data::ParseCustomEmojiData(QStringView data) { return data.toULongLong(); }

// Only a mention without a name needs a session. There is none here, so `Bytes` writes those itself.
UserId Main::Session::userId() const { std::abort(); }
not_null<UserData*> Data::Session::user(UserId) { std::abort(); }
HistoryItem *Data::Session::messageWithPeer(PeerId) const { std::abort(); }
MTPInputPeer PeerData::input() const { std::abort(); }
Data::Session &PeerData::owner() const { std::abort(); }
MTPInputUser UserData::inputUser() const { std::abort(); }

namespace {

struct Range {
	char kind = 0;
	int from = 0;
	int till = 0;
	QString data; // for the test
	QStringList tags; // for the original
};

QByteArray Bytes(const EntitiesInText &entities) {
	auto all = QVector<MTPMessageEntity>();
	for (const auto &entity : entities) {
		if (entity.type() == EntityType::MentionName) {
			const auto user = MentionNameDataToFields(entity.data());
			if (entity.length() > 0) {
				all.push_back(MTP_inputMessageEntityMentionName(
					MTP_int(entity.offset()),
					MTP_int(entity.length()),
					MTP_inputUser(MTP_long(user.userId), MTP_long(user.accessHash))));
			}
		} else {
			all += Api::EntitiesToMTP(nullptr, { entity }, Api::ConvertOption::SkipLocal).v;
		}
	}
	auto buffer = mtpBuffer();
	MTP_vector<MTPMessageEntity>(all).write(buffer);
	return QByteArray(reinterpret_cast<const char*>(buffer.constData()), buffer.size() * 4).toHex();
}

} // namespace

int main(int, char **argv) {
	auto random = std::mt19937(std::stoul(argv[1]));
	const auto below = [&](int n) { return int(random() % n); };
	const auto parts = std::vector<QString>{
		u"a"_q, u"b c"_q, u"word"_q, u"й"_q, u"€"_q, u"\U0001F600"_q, u"\u2764\uFE0F"_q, u"e\u0301"_q, u"\n"_q, u" "_q, u"  "_q,
		// Replaced, cut out or trimmed.
		u"\t"_q, u"\r"_q, u"\u0001"_q, u"\u0005"_q, u"\u000b"_q, u"\u0085"_q, u"\u009c"_q, u"\u00a0"_q, u"\u0333"_q, u"\u180e"_q,
		u"\u200b"_q, u"\u2028"_q, u"\u202d"_q, u"\u202e"_q, u"\u2003"_q, u"\u3000"_q, u"\ufe0e"_q, u"\ufffc"_q, u"\ufeff"_q,
	};
	for (auto i = 0; i != 1000; ++i) {
		auto text = QString();
		const auto plain = below(2) ? 11 : int(parts.size());
		for (auto n = below(14); n; --n) text += parts[below(plain)];
		const auto size = int(text.size());

		// Beside a tab or a '\r' the original moves the ends of marks to a wrong place, so there are none.
		const auto cut = [&](int at) { return at >= 0 && at < size && (text[at] == '\t' || text[at] == '\r'); };
		const auto good = [&](int at) {
			return !(at < size && text[at].isLowSurrogate()) && !cut(at - 1) && !cut(at);
		};
		auto ranges = std::vector<Range>();
		for (auto n = size ? below(7) : 0; n; --n) {
			auto range = Range{ "bius~cpqlme@d"[below(13)], below(size + 1), below(size + 1) };
			if (range.from > range.till) std::swap(range.from, range.till);
			if (range.from == range.till || !good(range.from) || !good(range.till)) continue;
			// One link at a time, one block of code, one quote, one custom emoji.
			const auto group = [](char kind) { return QString("lm@d").contains(kind) ? 'l' : kind; };
			const auto busy = ranges::any_of(ranges, [&](const Range &other) {
				return QString("lpqe").contains(group(range.kind))
					&& group(other.kind) == group(range.kind)
					&& other.from < range.till
					&& range.from < other.till;
			});
			if (busy) continue;
			const auto id = below(2) + 1;
			switch (range.kind) {
			case 'b': range.tags = { Field::kTagBold }; break;
			case 'i': range.tags = { Field::kTagItalic }; break;
			case 'u': range.tags = { Field::kTagUnderline }; break;
			case '~': range.tags = { Field::kTagStrikeOut }; break;
			case 's': range.tags = { Field::kTagSpoiler }; break;
			case 'c': range.tags = { Field::kTagCode }; break;
			case 'p':
				range.data = std::vector{ u""_q, u"cpp"_q, u"c++"_q }[below(3)];
				range.tags = { Field::kTagPre + range.data };
				break;
			case 'q':
				range.data = QString::number(id - 1);
				range.tags = { (id == 1) ? Field::kTagBlockquote : Field::kTagBlockquoteCollapsed };
				break;
			case 'l':
				range.data = std::vector{ u"https://a.b/?c=й"_q, u"a.b"_q, u"tg:x"_q, u"#top"_q, u"#"_q, u"word"_q, u"Internal:a.b"_q }[below(7)];
				range.tags = { range.data };
				break;
			case 'm':
			case '@':
				range.kind = '@';
				range.data = QString::number(id);
				range.tags = { u"mention://%1.7:9"_q.arg(id) };
				break;
			case 'e':
				range.data = QString::number(id * 5368324170671202286ULL);
				range.tags = { Field::CustomEmojiLink(range.data) };
				break;
			case 'd': {
				const auto flags = below(3) ? below(64) : 0;
				range.data = u"%1:%2"_q.arg(1700000000 + id).arg(flags);
				range.tags = { Field::kCustomDateTagStart + QString::number(1700000000 + id) };
				if (flags) range.tags.push_back(FormattedDateMetaTag(range.data));
			} break;
			}
			ranges.push_back(range);
		}

		auto tags = TextWithTags::Tags();
		for (auto at = 0; at != size; ++at) {
			auto list = QStringList();
			for (const auto &range : ranges) {
				if (range.from <= at && at < range.till) list += range.tags;
			}
			list.removeDuplicates();
			list.sort();
			const auto id = list.join('\\');
			if (id.isEmpty()) continue;
			if (!tags.isEmpty() && tags.back().offset + tags.back().length == at && tags.back().id == id) {
				++tags.back().length;
			} else {
				tags.push_back({ at, 1, id });
			}
		}

		auto result = TextWithEntities{ text, ConvertTextTagsToEntities(tags) };
		const auto draft = Bytes(result.entities);
		PrepareForSending(result, 0);
		printf("%s|", text.toUtf8().toHex().constData());
		for (const auto &range : ranges) {
			printf("%c,%d,%d,%s;", range.kind, range.from, range.till, range.data.toUtf8().toHex().constData());
		}
		printf("|%s|%s|%s\n", draft.constData(), result.text.toUtf8().toHex().constData(), Bytes(result.entities).constData());
	}
}
