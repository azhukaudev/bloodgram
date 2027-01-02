// Writes qr.txt: the codes that the original's lib_qr makes.
//   tools/original lib_qr pkg/parts/qr/fixtures/qr.cpp > pkg/parts/qr/fixtures/qr.txt
// "random SEED COUNT" at the end takes COUNT random texts instead.
// A line is LEVEL SET SEED LENGTH SIZE MIDDLE HASH: the text is LENGTH characters of the set, or the
// text number SEED for the set "t". The hash is FNV-1a over one byte for each square, column by column.
#include "qr/qr_generate.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <string>

namespace {

const auto kSets = std::vector<std::string>{
	"0123456789",
	"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ $%*+-./:",
	"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_=?/:",
};
const auto kTexts = std::vector<std::string>{
	"1", "12", "123", "A", "AB", "a", "HTTPS://T.ME/EXAMPLE", "https://t.me/example",
	"tg://login?token=AQIDBAUGBwgJCgsMDQ4PEBESExQVFhcYGRobHB0eHyA=",
	"\xd0\xbf\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82 \xf0\x9f\x94\x91",
};

void Print(int level, const char *set, uint32_t seed, const std::string &text) {
	const auto data = Qr::Encode(QString::fromStdString(text), Qr::Redundancy(level));
	auto hash = 0xcbf29ce484222325ULL;
	for (const auto dark : data.values) {
		hash = (hash ^ (dark ? 1 : 0)) * 0x100000001b3ULL;
	}
	printf("%d %s %u %d %d %d %llu\n", level, set, seed, int(text.size()), data.size, Qr::ReplaceSize(data, 1), hash);
}

void Print(int level, int set, uint32_t seed, int length) {
	auto text = std::string();
	for (auto state = seed; int(text.size()) < length;) {
		state = state * 1103515245u + 12345u;
		text += kSets[set][(state >> 16) % kSets[set].size()];
	}
	Print(level, std::to_string(set).c_str(), seed, text);
}

} // namespace

int main(int argc, char *argv[]) {
	if (argc > 3 && !strcmp(argv[1], "random")) {
		auto generator = std::mt19937(atoi(argv[2]));
		const auto below = [&](uint32_t n) { return int(generator() % n); };
		for (auto i = 0, count = atoi(argv[3]); i != count; ++i) {
			const auto level = below(4);
			const auto set = below(3);
			const auto length = 1 + below(below(4) ? 120 : 1200);
			Print(level, set, generator(), length);
		}
		return 0;
	}
	// The most characters that fit, for each level and set.
	const int most[4][3] = { { 7089, 4296, 2953 }, { 5596, 3391, 2331 }, { 3993, 2420, 1663 }, { 3057, 1852, 1273 } };
	for (auto level = 0; level != 4; ++level) {
		for (auto i = 0; i != int(kTexts.size()); ++i) {
			Print(level, "t", i, kTexts[i]);
		}
		for (auto set = 0; set != 3; ++set) {
			Print(level, set, 7, most[level][set]);
		}
		// About one text for each of the 40 sizes.
		const auto room = [](int version) { return (16 * version + 128) * version + 64; };
		for (auto version = 1; version != 40; ++version) {
			const auto length = most[level][2] * room(version) / room(40);
			Print(level, 2, length, length);
		}
	}
}
