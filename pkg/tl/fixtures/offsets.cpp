// Texts as the server may send them, how the original shows them, and places in them.
//   tools/original td_ui pkg/tl/fixtures/offsets.cpp 1 > pkg/tl/fixtures/offsets.txt
#include <QtCore/QString>
#include <algorithm>
#include <cstdio>
#include <random>

int main(int, char **argv) {
	auto random = std::mt19937(std::stoul(argv[1]));
	const auto below = [&](int n) { return int(random() % n); };
	const auto parts = std::vector<QByteArray>{
		"a", "b c", "\n", "\xD0\xB9", "\xE2\x82\xAC", "\xF0\x9F\x98\x80", "\xF0\x9F\x91\xA8\xE2\x80\x8D\xF0\x9F\x91\xA9", "\xE2\x9D\xA4\xEF\xB8\x8F", "e\xCC\x81", "\xF4\x8F\xBF\xBF",
		// Not UTF-8: halves of a pair, cut characters, too long forms, bytes that are never there.
		"\xED\xA0\xBD", "\xED\xB8\x80", "\xF0\x9F\x98", "\xE2\x82", "\xC3", "\x80", "\xC0\x80", "\xF4\x90\x80\x80", "\xFF",
	};
	const auto hex = [](const QByteArray &b) { return b.isEmpty() ? QByteArray() : b.toHex(); };
	for (auto i = 0; i != 200; ++i) {
		const auto valid = below(2) != 0;
		auto bytes = QByteArray();
		for (auto n = below(12) + 1; n; --n) bytes += parts[below(valid ? 10 : int(parts.size()))];
		const auto text = QString::fromUtf8(bytes);
		const auto size = int(text.size());
		const auto place = [&](int unit, bool up) {
			if (unit > 0 && unit < size && text[unit].isLowSurrogate()) unit += up ? 1 : -1;
			return int(text.left(unit).toUtf8().size());
		};
		printf("%s %s", hex(bytes).constData(), hex(text.toUtf8()).constData());
		for (auto n = 0; n != 12; ++n) {
			const auto offset = below(size + 1), length = below(size - offset + 1);
			// An empty stretch stays empty.
			printf(" %d,%d,%d,%d", offset, length, place(offset, false), place(offset + length, length > 0));
		}
		printf("\n");
	}
}
