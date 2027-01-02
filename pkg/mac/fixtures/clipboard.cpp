// What Telegram Desktop puts on the clipboard, by its own code and that of its Qt, on a pasteboard with another name.
//   tools/original td_ui pkg/mac/fixtures/clipboard.cpp SEED > pkg/mac/fixtures/clipboard.txt
//   tools/original td_ui pkg/mac/fixtures/clipboard.cpp write BOARD     leaves a text and files there, and a picture on BOARD.picture
//   tools/original td_ui pkg/mac/fixtures/clipboard.cpp read BOARD      says what it finds
// clipboard.sh runs the last two.
#include "ui/text/text_entity.h"
#include "ui/integration.h"

#include <QtCore/QMimeData>
#include <QtCore/QUrl>
#include <QtGui/QImage>
#include <QtGui/6.12.1/QtGui/private/qmacmimeregistry_p.h>
#include <QtGui/../../../../qt_6.12.1/qtbase/src/plugins/platforms/cocoa/qmacclipboard.h>

#include <cstdio>
#include <random>
#include <unistd.h>

namespace crl {
rpl::producer<> on_main_update_requests() { return rpl::never<>(); }
} // namespace crl

namespace {

class Nothing final : public Ui::Integration {
public:
	void postponeCall(FnMut<void()> &&callable) override {}
	void registerLeaveSubscription(not_null<QWidget*> widget) override {}
	void unregisterLeaveSubscription(not_null<QWidget*> widget) override {}
	QString emojiCacheFolder() override { return QString(); }
	QString fontsCacheFolder() override { return QString(); }
	void touchCounterIncrement() override {}
	int touchCounterNow() override { return 0; }
	QString openglCheckFilePath() override { return QString(); }
	QString angleBackendFilePath() override { return QString(); }
};

QByteArray Hex(const QByteArray &b) { return b.isEmpty() ? QByteArray("-") : b.toHex(); }

QByteArray On(PasteboardRef board, const char *uti) {
	PasteboardItemID item = nullptr;
	PasteboardGetItemIdentifier(board, 1, &item);
	const auto name = CFStringCreateWithCString(nullptr, uti, kCFStringEncodingUTF8);
	CFDataRef data = nullptr;
	PasteboardCopyItemFlavorData(board, item, name, &data);
	CFRelease(name);
	return data ? QByteArray::fromCFData(data) : QByteArray();
}

TextWithTags Random(std::mt19937 &r) {
	static const auto kParts = QStringList{
		u"a"_q, u" "_q, u"\n"_q, u"ä"_q, u"你"_q, u"👍🏽"_q, u"é"_q, u"<b>&\""_q, u"word"_q };
	static const auto kIds = QStringList{
		u"**"_q, u"__"_q, u"^^"_q, u"~~"_q, u"||"_q, u"`"_q, u"```cpp"_q, u">"_q, u">^"_q,
		u"https://example.com/ü?a=1&b=2"_q, u"mention://user.777:12345"_q,
		u"custom-emoji://5368324170671202286"_q, u"**\\__"_q };
	auto result = TextWithTags();
	for (auto n = 1 + r() % 12; n; --n) {
		result.text += kParts[r() % kParts.size()];
	}
	const auto size = int(result.text.size());
	for (auto at = int(r() % 3); at < size;) {
		const auto length = std::min(int(1 + r() % 5), size - at);
		result.tags.push_back({ at, length, kIds[r() % kIds.size()] });
		at += length + int(r() % 3);
	}
	return result;
}

} // namespace

int main(int argc, char *argv[]) {
	Nothing nothing;
	Ui::Integration::Set(&nothing);
	QMacMimeRegistry::initializeMimeTypes();

	const auto what = QString(argv[1]);
	if (what == u"write"_q || what == u"read"_q) {
		const auto name = QString(argv[2]).toCFString();
		QMacPasteboard board(name);
		if (what == u"read"_q) {
			board.sync();
			const auto data = board.mimeData();
			printf("text %s\n", data->text().toUtf8().constData());
			printf("html %s\n", data->html().toUtf8().constData());
			const auto text = QString::fromUtf8(data->data(TextUtilities::TagsTextMimeType()));
			for (const auto &tag : TextUtilities::DeserializeTags(data->data(TextUtilities::TagsMimeType()), text.size())) {
				printf("tag %d %d %s\n", int(tag.offset), int(tag.length), tag.id.toUtf8().constData());
			}
			if (data->hasImage()) {
				const auto image = qvariant_cast<QImage>(data->imageData());
				printf("picture %dx%d %08x\n", image.width(), image.height(), image.pixel(0, 0));
			}
			printf("jpeg %d %d\n", int(data->hasFormat("application/x-td-use-jpeg")), int(data->data("image/jpeg").size()));
			for (const auto &url : data->urls()) printf("file %s\n", url.toLocalFile().toUtf8().constData());
			board.clear();
			return 0;
		}
		auto mime = TextUtilities::MimeDataFromText(TextWithTags{
			u"see 👍 this"_q, { { 4, 2, u"custom-emoji://5"_q }, { 7, 4, u"https://example.com"_q } } });
		mime->setUrls({ QUrl::fromLocalFile("/a b/ü.txt"), QUrl::fromLocalFile("/c") });
		board.setMimeData(mime.release());
		auto image = QImage(3, 2, QImage::Format_RGB32);
		image.fill(QColor(10, 200, 30));
		mime = std::make_unique<QMimeData>();
		mime->setImageData(image);
		const auto pictureName = (QString(argv[2]) + u".picture"_q).toCFString();
		QMacPasteboard(pictureName).setMimeData(mime.release());
		return 0;
	}
	auto random = std::mt19937(what.toUInt());
	const auto name = u"bloodgram.fixture.%1"_q.arg(getpid()).toCFString();
	QMacPasteboard board(name);
	for (auto i = 0; i != 100; ++i) {
		auto text = Random(random);
		auto line = Hex(text.text.toUtf8()) + ' ' + QByteArray::number(int(text.tags.size()));
		for (const auto &tag : text.tags) {
			line += ' ' + QByteArray::number(tag.offset) + ' ' + QByteArray::number(tag.length) + ' ' + Hex(tag.id.toUtf8());
		}
		board.setMimeData(TextUtilities::MimeDataFromText(std::move(text)).release());
		line += ' ' + Hex(On(board.pasteBoard(), "com.trolltech.anymime.application--x-td-field-tags"));
		printf("%s\n", line.constData());
	}
	board.clear();
}
