// The reference for pkg/native/proof/rust.blood: the same output, from libtdesktop_rust.a without the door.
//   rust lottie|markdown|math <list> <shard> <shards>
#include "proof.hpp"

#include <tlottie.h>
#include <tmarkdown.h>
#include <tmath.h>
#include <zlib.h>

#include <cstring>

static std::string Gunzip(const std::string &from) {
	auto result = std::string();
	auto stream = z_stream();
	inflateInit2(&stream, 31);
	stream.next_in = (Bytef*)from.data();
	stream.avail_in = uInt(from.size());
	char part[65536];
	for (auto code = Z_OK; code == Z_OK;) {
		stream.next_out = (Bytef*)part;
		stream.avail_out = sizeof(part);
		code = inflate(&stream, Z_NO_FLUSH);
		result.append(part, sizeof(part) - stream.avail_out);
	}
	inflateEnd(&stream);
	return result;
}

static void Frames(const std::string &path, const std::string &json, uint32_t skin, const std::vector<TLottieColorReplacement> &colors,
		uint32_t width, uint32_t height, uint32_t step) {
	const auto lottie = tlottie_new_with_options((const uint8_t*)json.data(), json.size(), skin, nullptr, 0,
		colors.empty() ? nullptr : colors.data(), colors.size(), TLOTTIE_CHANNEL_BGRA);
	if (!lottie) {
		printf("%s %u refused\n", path.c_str(), skin);
		return;
	}
	const auto frames = tlottie_frame_count(lottie);
	auto pixels = std::vector<uint32_t>(size_t(width) * height);
	auto sha = Sha();
	auto count = 0u;
	for (auto i = 0u; i < frames; i += step, ++count) {
		if (tlottie_render(lottie, float(i), width, height, pixels.data(), pixels.size(), 1) != TLOTTIE_OK) {
			printf("%s %u frame %u failed\n", path.c_str(), skin, i);
		}
		sha.add(pixels.data(), pixels.size() * 4);
	}
	const auto rate = tlottie_frame_rate(lottie);
	auto bits = uint32_t();
	memcpy(&bits, &rate, 4);
	printf("%s skin %u, %ux%u, %ux%u, rate %u, %u of %u frames %s\n", path.c_str(), skin, tlottie_width(lottie),
		tlottie_height(lottie), width, height, bits, count, frames, sha.hex().c_str());
	tlottie_drop(lottie);
}

static void Lottie(const std::string &path) {
	const auto file = ReadFile(path);
	const auto json = (file[0] == 0x1f) ? Gunzip(file) : file;
	Frames(path, json, 0, {}, 256, 256, 1);
	Frames(path, json, 0, {}, 512, 512, 20);
	for (auto skin = 1u; skin != 6; ++skin) {
		Frames(path, json, skin, { { 0xFFFFFF, 0x3390EC }, { 0x000000, 0xE53935 } }, 100, 60, 30);
	}
}

static void Markdown(const std::string &path, size_t shard, size_t shards) {
	const auto options = TMARKDOWN_OPT_SOURCEPOS | TMARKDOWN_OPT_FOOTNOTES | TMARKDOWN_OPT_STRIKETHROUGH_DOUBLE_TILDE;
	auto index = size_t();
	for (const auto &[id, data] : Records(ReadFile(path))) {
		if (index++ % shards != shard) continue;
		for (const auto limit : { size_t(120 * 1024 * 1024), size_t(4096) }) {
			const auto tree = tmarkdown_parse((const uint8_t*)data.data(), data.size(), options, TMARKDOWN_EXT_ALL, limit);
			if (const auto status = tmarkdown_status(tree)) {
				printf("%s status %d\n", id.c_str(), status);
			} else {
				auto count = size_t(), bytes = size_t();
				const auto nodes = tmarkdown_nodes(tree, &count);
				const auto strings = tmarkdown_strings(tree, &bytes);
				auto sha = Sha();
				sha.add(nodes, count * sizeof(TMarkdownNode));
				sha.add(strings, bytes);
				printf("%s %zu nodes, %zu bytes %s\n", id.c_str(), count, bytes, sha.hex().c_str());
			}
			tmarkdown_free(tree);
		}
	}
}

// Made up, but it depends on everything the original's font would.
static TMathRect Measure(void *, const uint8_t *, size_t family_len, int32_t style, int32_t pixel_size,
		const uint16_t *text, size_t text_len) {
	auto sum = 0u;
	for (auto i = size_t(0); i != text_len; ++i) sum += text[i] % 7;
	const auto size = float(pixel_size);
	return { 0.25f, size * -0.75f, size * (float(sum) * 0.125f + 0.5f) + float(style) + float(family_len), size * 1.25f };
}

struct FlatOp {
	int32_t kind;
	uint32_t color;
	int32_t ints[2];
	float values[6];
	uint32_t text_at, text_len, family_at, family_len;
	int32_t style, pixel_size;
};

static void Math(const std::string &path, size_t shard, size_t shards) {
	auto index = size_t();
	for (const auto &[id, data] : Records(ReadFile(path))) {
		if (index++ % shards != shard) continue;
		for (const auto width : { 720 * 64, 90 * 64 }) {
			const auto size = 18.f * 64;
			const auto formula = tmath_layout((const uint16_t*)data.data(), data.size() / 2, width, size, size * 0.25f, 0xFFFFFFFF, Measure, nullptr);
			if (tmath_status(formula) != TMATH_OK) {
				printf("%s refused: %s\n", id.c_str(), (const char*)tmath_error(formula, nullptr));
				tmath_free(formula);
				continue;
			}
			auto ops = std::vector<FlatOp>();
			auto text = std::vector<uint16_t>();
			auto families = std::string();
			for (auto i = size_t(0); i != tmath_op_count(formula); ++i) {
				auto op = TMathOp();
				tmath_op(formula, i, &op);
				auto flat = FlatOp{ op.kind, op.color, {}, {}, uint32_t(text.size()), uint32_t(op.text_len),
					uint32_t(families.size()), uint32_t(op.family_len), op.style, op.pixel_size };
				memcpy(flat.ints, op.ints, sizeof(flat.ints));
				memcpy(flat.values, op.values, sizeof(flat.values));
				ops.push_back(flat);
				text.insert(text.end(), op.text, op.text + op.text_len);
				families.append((const char*)op.family, op.family_len);
			}
			int32_t insets[4];
			tmath_insets(formula, insets);
			const auto baseline = tmath_baseline(formula);
			auto bits = uint32_t();
			memcpy(&bits, &baseline, 4);
			auto sha = Sha();
			sha.add(ops.data(), ops.size() * sizeof(FlatOp));
			sha.add(text.data(), text.size() * 2);
			sha.add(families.data(), families.size());
			printf("%s %d %d %d %u, %d %d %d %d, %zu ops, %zu units %s\n", id.c_str(), tmath_width(formula), tmath_height(formula),
				tmath_depth(formula), bits, insets[0], insets[1], insets[2], insets[3], ops.size(), text.size(), sha.hex().c_str());
			tmath_free(formula);
		}
	}
}

int main(int, char **argv) {
	const auto what = std::string(argv[1]);
	const auto shard = size_t(atoi(argv[3])), shards = size_t(atoi(argv[4]));
	auto index = size_t();
	if (what == "math" && shard == 0) {
		for (auto i = 0; i != 64; ++i) {
			auto len = size_t();
			const auto file = tmath_font_file(i, &len);
			printf("font %d %.*s\n", i, int(len), file ? (const char*)file : "");
		}
	}
	for (const auto &path : Lines(ReadFile(argv[2]))) {
		if (what == "lottie") {
			if (index++ % shards == shard) Lottie(path);
		} else if (what == "markdown") {
			Markdown(path, shard, shards);
		} else {
			Math(path, shard, shards);
		}
	}
}
