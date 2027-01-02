// The C functions behind pkg/native/rust: tlottie, tmarkdown and tmath from libtdesktop_rust.a.
#include "../common/handles.hpp"

#include <tlottie.h>
#include <tmarkdown.h>
#include <tmath.h>

#include <cstring>
#include <map>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

using rg::guarded;
using rg::handles;

// ---- tlottie

namespace {

struct Lottie {
	~Lottie() { tlottie_drop(raw); }
	TLottieInstance *raw = nullptr;
	std::mutex mutex; // An instance renders one frame at a time.
};

} // namespace

struct RgLottieInfo {
	uint32_t width;
	uint32_t height;
	uint32_t frames;
	float rate;
};

// `colors` holds pairs: source, target. 0 if the JSON does not parse.
extern "C" uint64_t rg_lottie_new(const uint8_t *json, size_t json_len, uint32_t skin,
		const uint32_t *colors, size_t colors_len, RgLottieInfo *info) noexcept {
	return guarded(uint64_t(), [&]() -> uint64_t {
		auto pairs = std::vector<TLottieColorReplacement>();
		for (auto i = size_t(0); i + 1 < colors_len; i += 2) {
			pairs.push_back({ .source_color = colors[i], .target_color = colors[i + 1] });
		}
		const auto result = std::make_shared<Lottie>();
		result->raw = tlottie_new_with_options(json, json_len, skin, nullptr, 0,
			pairs.empty() ? nullptr : pairs.data(), pairs.size(), TLOTTIE_CHANNEL_BGRA);
		if (!result->raw) {
			return 0;
		}
		*info = {
			.width = tlottie_width(result->raw),
			.height = tlottie_height(result->raw),
			.frames = tlottie_frame_count(result->raw),
			.rate = tlottie_frame_rate(result->raw),
		};
		return handles<Lottie>().add(result);
	});
}

extern "C" int32_t rg_lottie_render(uint64_t id, float frame, uint32_t width, uint32_t height,
		uint32_t *out, size_t out_len) noexcept {
	return guarded(int32_t(TLOTTIE_ERROR_RENDER), [&]() -> int32_t {
		const auto lottie = handles<Lottie>().get(id);
		if (!lottie) {
			return TLOTTIE_ERROR_INVALID_ARGUMENT;
		}
		const auto lock = std::lock_guard(lottie->mutex);
		return tlottie_render(lottie->raw, frame, width, height, out, out_len, 1);
	});
}

extern "C" void rg_lottie_free(uint64_t id) noexcept {
	handles<Lottie>().take(id);
}

// ---- tmarkdown

namespace {

struct Markdown {
	~Markdown() { tmarkdown_free(raw); }
	TMarkdownDocument *raw = nullptr;
};

} // namespace

// Always a handle, 0 only without memory. `status` is TMarkdownStatus.
extern "C" uint64_t rg_markdown_parse(const uint8_t *data, size_t len, uint32_t options, uint32_t extensions,
		uint64_t memory_limit, int32_t *status, uint64_t *nodes, uint64_t *strings) noexcept {
	return guarded(uint64_t(), [&]() -> uint64_t {
		const auto result = std::make_shared<Markdown>();
		result->raw = tmarkdown_parse(data, len, options, extensions, memory_limit);
		auto count = size_t(), bytes = size_t();
		tmarkdown_nodes(result->raw, &count);
		tmarkdown_strings(result->raw, &bytes);
		*status = tmarkdown_status(result->raw);
		*nodes = count;
		*strings = bytes;
		return handles<Markdown>().add(result);
	});
}

// Copies the tree and frees the handle.
extern "C" int32_t rg_markdown_take(uint64_t id, TMarkdownNode *nodes, size_t nodes_len,
		uint8_t *strings, size_t strings_len) noexcept {
	return guarded(int32_t(-1), [&]() -> int32_t {
		const auto document = handles<Markdown>().take(id);
		if (!document) {
			return -1;
		}
		auto count = size_t(), bytes = size_t();
		const auto from = tmarkdown_nodes(document->raw, &count);
		const auto text = tmarkdown_strings(document->raw, &bytes);
		if (count != nodes_len || bytes != strings_len) {
			return -1;
		}
		if (count) {
			memcpy(nodes, from, count * sizeof(TMarkdownNode));
		}
		if (bytes) {
			memcpy(strings, text, bytes);
		}
		return 0;
	});
}

// ---- tmath

namespace {

using Run = std::tuple<std::string, int32_t, int32_t, std::u16string>; // family, style, pixel size, text

struct Math {
	~Math() { tmath_free(raw); }
	TMathFormula *raw = nullptr;
	std::map<Run, TMathRect> known;
	std::vector<Run> missing;
	std::vector<TMathOp> ops;
};

TMathRect Measure(void *context, const uint8_t *family, size_t family_len, int32_t style, int32_t pixel_size,
		const uint16_t *text, size_t text_len) noexcept {
	const auto math = static_cast<Math*>(context);
	return guarded(TMathRect(), [&] {
		auto run = Run(
			std::string(reinterpret_cast<const char*>(family), family_len),
			style,
			pixel_size,
			std::u16string(reinterpret_cast<const char16_t*>(text), text_len));
		const auto i = math->known.find(run);
		if (i != math->known.end()) {
			return i->second;
		}
		math->known.emplace(run, TMathRect()); // Asked once per pass.
		math->missing.push_back(std::move(run));
		return TMathRect();
	});
}

} // namespace

struct RgMathInfo {
	int32_t status; // TMathStatus
	int32_t width;
	int32_t height;
	int32_t depth;
	float baseline;
	int32_t insets[4];
	uint32_t missing; // text runs without a size: nothing else here counts if there are any
	uint32_t ops;
	uint32_t text; // UTF-16 units of all ops
	uint32_t names; // bytes of all families, or of the error
};

struct RgMathRun {
	int32_t style;
	int32_t pixel_size;
	uint32_t family;
	uint32_t text;
};

struct RgMathOp {
	int32_t kind;
	uint32_t color;
	int32_t ints[2];
	float values[6];
	uint32_t text_at;
	uint32_t text_len;
	uint32_t family_at;
	uint32_t family_len;
	int32_t style;
	int32_t pixel_size;
};

extern "C" uint64_t rg_math_new() noexcept {
	return guarded(uint64_t(), [] { return handles<Math>().add(std::make_shared<Math>()); });
}

extern "C" int32_t rg_math_know(uint64_t id, const uint8_t *family, size_t family_len, int32_t style,
		int32_t pixel_size, const uint16_t *text, size_t text_len, float x, float y, float w, float h) noexcept {
	return guarded(int32_t(-1), [&]() -> int32_t {
		const auto math = handles<Math>().get(id);
		if (!math) {
			return -1;
		}
		math->known[Run(
			std::string(reinterpret_cast<const char*>(family), family_len),
			style,
			pixel_size,
			std::u16string(reinterpret_cast<const char16_t*>(text), text_len))] = { x, y, w, h };
		return 0;
	});
}

extern "C" int32_t rg_math_layout(uint64_t id, const uint16_t *tex, size_t tex_len, int32_t width, float text_size,
		float line_space, uint32_t foreground, RgMathInfo *info) noexcept {
	return guarded(int32_t(-1), [&]() -> int32_t {
		const auto math = handles<Math>().get(id);
		if (!math || math->raw) {
			return -1;
		}
		math->raw = tmath_layout(tex, tex_len, width, text_size, line_space, foreground, Measure, math.get());
		*info = {};
		info->status = tmath_status(math->raw);
		info->missing = uint32_t(math->missing.size());
		if (info->missing) {
			return 0;
		}
		if (info->status != TMATH_OK) {
			auto len = size_t();
			tmath_error(math->raw, &len);
			info->names = uint32_t(len);
			return 0;
		}
		info->width = tmath_width(math->raw);
		info->height = tmath_height(math->raw);
		info->depth = tmath_depth(math->raw);
		info->baseline = tmath_baseline(math->raw);
		tmath_insets(math->raw, info->insets);
		math->ops.resize(tmath_op_count(math->raw));
		for (auto i = size_t(0); i != math->ops.size(); ++i) {
			auto &op = math->ops[i];
			if (!tmath_op(math->raw, i, &op)) {
				return -1;
			}
			info->text += uint32_t(op.text_len);
			info->names += uint32_t(op.family_len);
		}
		info->ops = uint32_t(math->ops.size());
		return 0;
	});
}

// Sizes of the missing run at `index`, then its content.
extern "C" int32_t rg_math_run(uint64_t id, uint64_t index, RgMathRun *run) noexcept {
	const auto math = handles<Math>().get(id);
	if (!math || index >= math->missing.size()) {
		return -1;
	}
	const auto &[family, style, pixel_size, text] = math->missing[index];
	*run = { style, pixel_size, uint32_t(family.size()), uint32_t(text.size()) };
	return 0;
}

extern "C" int32_t rg_math_run_text(uint64_t id, uint64_t index, uint8_t *family, size_t family_len,
		uint16_t *text, size_t text_len) noexcept {
	const auto math = handles<Math>().get(id);
	if (!math || index >= math->missing.size()) {
		return -1;
	}
	const auto &run = math->missing[index];
	const auto &from = std::get<0>(run);
	const auto &units = std::get<3>(run);
	if (from.size() != family_len || units.size() != text_len) {
		return -1;
	}
	memcpy(family, from.data(), family_len);
	memcpy(text, units.data(), text_len * sizeof(uint16_t));
	return 0;
}

// Copies the display list, or the error into `names`.
extern "C" int32_t rg_math_ops(uint64_t id, RgMathOp *ops, size_t ops_len, uint16_t *text, size_t text_len,
		uint8_t *names, size_t names_len) noexcept {
	const auto math = handles<Math>().get(id);
	if (!math || !math->raw || math->ops.size() != ops_len) {
		return -1;
	}
	if (tmath_status(math->raw) != TMATH_OK) {
		auto len = size_t();
		const auto error = tmath_error(math->raw, &len);
		if (len != names_len) {
			return -1;
		}
		memcpy(names, error, len);
		return 0;
	}
	auto text_at = size_t(), name_at = size_t();
	for (auto i = size_t(0); i != ops_len; ++i) {
		const auto &op = math->ops[i];
		if (op.text_len > text_len - text_at || op.family_len > names_len - name_at) {
			return -1;
		}
		auto &to = ops[i];
		to = {
			.kind = op.kind,
			.color = op.color,
			.text_at = uint32_t(text_at),
			.text_len = uint32_t(op.text_len),
			.family_at = uint32_t(name_at),
			.family_len = uint32_t(op.family_len),
			.style = op.style,
			.pixel_size = op.pixel_size,
		};
		memcpy(to.ints, op.ints, sizeof(to.ints));
		memcpy(to.values, op.values, sizeof(to.values));
		if (op.text_len) {
			memcpy(text + text_at, op.text, op.text_len * sizeof(uint16_t));
		}
		if (op.family_len) {
			memcpy(names + name_at, op.family, op.family_len);
		}
		text_at += op.text_len;
		name_at += op.family_len;
	}
	return 0;
}

extern "C" void rg_math_free(uint64_t id) noexcept {
	handles<Math>().take(id);
}

// The length of the file name of a TeX font, or -1.
extern "C" int32_t rg_math_font_file(int32_t font, uint8_t *out, size_t out_len) noexcept {
	auto len = size_t();
	const auto file = tmath_font_file(font, &len);
	if (!file || len > out_len) {
		return -1;
	}
	memcpy(out, file, len);
	return int32_t(len);
}
