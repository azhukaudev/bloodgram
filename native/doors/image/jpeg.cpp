// JPEG as Qt's qjpeghandler.cpp writes it, and the two functions of image_prepare.cpp that call libjpeg.
// After setjmp() nothing with a destructor may live in the same function: longjmp() skips destructors. What libjpeg works on comes from
// the caller, because after the jump the compiler still believes that a variable of this function is as it was before.
#include "result.hpp"

#include <algorithm>
#include <cmath>
#include <csetjmp>
#include <cstdio>

#include <jpeglib.h>

namespace rg {
namespace {

struct Errors : jpeg_error_mgr {
	jmp_buf jump;
};

void Exit(j_common_ptr info) {
	longjmp(static_cast<Errors*>(info->err)->jump, 1);
}

void Silent(j_common_ptr) {
}

jpeg_error_mgr *Setup(Errors &errors) {
	jpeg_std_error(&errors);
	errors.error_exit = Exit;
	errors.output_message = Silent;
	return &errors;
}

// After an error. When its buffer gets full, libjpeg frees it and takes a larger one. Only at the end it says where that is, and until
// then `out` is the freed one.
void GiveUp(jpeg_compress_struct &info, unsigned char **out) {
	if (info.dest && *out) {
		info.dest->term_destination(&info);
	}
	jpeg_destroy_compress(&info);
}

struct EncodeJob {
	const uint8_t *pixels;
	int32_t width, height, format, quality, progressive, dots_x, dots_y;
	const uint8_t *icc;
	size_t icc_size;
	const uint8_t *comments;
	const uint32_t *comment_sizes;
	size_t comment_count;
	uint8_t *line;
};

constexpr auto kMaxMarker = size_t(65533);

void WriteProfile(jpeg_compress_struct &info, const EncodeJob &job) {
	constexpr auto kPart = kMaxMarker - 14;
	const auto count = (job.icc_size + kPart - 1) / kPart;
	for (auto i = size_t(); i != count; ++i) {
		const auto from = i * kPart, size = std::min(job.icc_size - from, kPart);
		jpeg_write_m_header(&info, JPEG_APP0 + 2, unsigned(size + 14));
		for (const auto c : "ICC_PROFILE") jpeg_write_m_byte(&info, c);
		jpeg_write_m_byte(&info, int(i + 1));
		jpeg_write_m_byte(&info, int(count));
		for (auto at = from; at != from + size; ++at) jpeg_write_m_byte(&info, job.icc[at]);
	}
}

// do_write_jpeg_image(), with the calls in the same order.
bool Encode(const EncodeJob &job, jpeg_compress_struct &info, unsigned char **out, unsigned long *size) {
	Errors errors;
	info.err = Setup(errors);
	if (setjmp(errors.jump)) {
		GiveUp(info, out);
		return false;
	}
	jpeg_create_compress(&info);
	jpeg_mem_dest(&info, out, size);
	info.image_width = job.width;
	info.image_height = job.height;
	info.input_components = (job.format == GRAY8) ? 1 : 3;
	info.in_color_space = (job.format == GRAY8) ? JCS_GRAYSCALE : JCS_RGB;
	jpeg_set_defaults(&info);
	// The original's patch 0009: no chroma subsampling.
	info.comp_info[0].v_samp_factor = 1;
	info.comp_info[0].h_samp_factor = 1;
	const auto off = [](double value) { return std::abs(value - std::round(value)); };
	const auto x_inch = job.dots_x * 2.54 / 100., y_inch = job.dots_y * 2.54 / 100.;
	if (off(x_inch) + off(y_inch) < (off(job.dots_x / 100.) + off(job.dots_y / 100.)) * 2.54) {
		info.density_unit = 1;
		info.X_density = UINT16(std::round(x_inch));
		info.Y_density = UINT16(std::round(y_inch));
	} else {
		info.density_unit = 2;
		info.X_density = UINT16((job.dots_x + 50) / 100);
		info.Y_density = UINT16((job.dots_y + 50) / 100);
	}
	if (job.progressive) {
		jpeg_simple_progression(&info);
	}
	const auto quality = (job.quality >= 0) ? std::min(job.quality, 100) : 75;
	jpeg_set_quality(&info, quality, TRUE);
	if (quality > 90) {
		info.comp_info[0].v_samp_factor = 1;
		info.comp_info[0].h_samp_factor = 1;
	}
	jpeg_start_compress(&info, TRUE);
	auto comment = job.comments;
	for (auto i = size_t(); i != job.comment_count; ++i) {
		jpeg_write_marker(&info, JPEG_COM, comment, unsigned(std::min(size_t(job.comment_sizes[i]), kMaxMarker)));
		comment += job.comment_sizes[i];
	}
	if (job.format != GRAY8 && job.icc_size) {
		WriteProfile(info, job);
	}
	const auto stride = size_t(job.width) * PixelBytes(job.format);
	while (info.next_scanline < info.image_height) {
		const auto from = job.pixels + stride * info.next_scanline;
		if (job.format == GRAY8 || job.format == RGB888) {
			memcpy(job.line, from, stride);
		} else {
			for (auto x = 0; x != job.width; ++x) {
				job.line[x * 3] = from[x * 4 + 2];
				job.line[x * 3 + 1] = from[x * 4 + 1];
				job.line[x * 3 + 2] = from[x * 4];
			}
		}
		auto line = JSAMPROW(job.line);
		jpeg_write_scanlines(&info, &line, 1);
	}
	jpeg_finish_compress(&info);
	jpeg_destroy_compress(&info);
	return true;
}

// Images::IsProgressiveJpeg.
bool IsProgressive(const uint8_t *data, size_t size, jpeg_decompress_struct &info) {
	Errors errors;
	info.err = Setup(errors);
	if (setjmp(errors.jump)) {
		jpeg_destroy_decompress(&info);
		return false;
	}
	jpeg_create_decompress(&info);
	jpeg_mem_src(&info, data, size);
	const auto result = (jpeg_read_header(&info, TRUE) == 1) && (info.progressive_mode > 0);
	jpeg_destroy_decompress(&info);
	return result;
}

// Images::MakeProgressiveJpeg.
bool MakeProgressive(const uint8_t *data, size_t data_size, jpeg_decompress_struct &from, jpeg_compress_struct &to, unsigned char **out, unsigned long *size) {
	Errors errors;
	from.err = to.err = Setup(errors);
	if (setjmp(errors.jump)) {
		GiveUp(to, out);
		jpeg_destroy_decompress(&from);
		return false;
	}
	jpeg_create_decompress(&from);
	jpeg_create_compress(&to);
	jpeg_mem_src(&from, data, data_size);
	jpeg_save_markers(&from, JPEG_COM, 0xFFFF);
	for (auto i = 0; i != 16; ++i) {
		jpeg_save_markers(&from, JPEG_APP0 + i, 0xFFFF);
	}
	jpeg_read_header(&from, TRUE);
	const auto coefficients = jpeg_read_coefficients(&from);
	jpeg_copy_critical_parameters(&from, &to);
	jpeg_simple_progression(&to);
	jpeg_mem_dest(&to, out, size);
	jpeg_write_coefficients(&to, coefficients);
	for (auto marker = from.marker_list; marker; marker = marker->next) {
		if (marker->data_length >= 5
			&& ((to.write_JFIF_header && marker->marker == JPEG_APP0 && !memcmp(marker->data, "JFIF", 5))
				|| (to.write_Adobe_marker && marker->marker == JPEG_APP0 + 14 && !memcmp(marker->data, "Adobe", 5)))) {
			continue;
		}
		jpeg_write_marker(&to, marker->marker, marker->data, marker->data_length);
	}
	jpeg_finish_compress(&to);
	jpeg_finish_decompress(&from);
	jpeg_destroy_compress(&to);
	jpeg_destroy_decompress(&from);
	return true;
}

uint64_t Take(bool ok, unsigned char *out, unsigned long size) {
	const auto guard = std::unique_ptr<unsigned char, decltype(&free)>(out, free);
	return ok ? AddResult(Bytes(out, out + size)) : 0;
}

} // namespace

} // namespace rg

using namespace rg;

// Pixels: RGB32 (alpha is ignored), RGB888 or GRAY8. `comments` holds the texts one after
// the other. 0 is failure, otherwise a result.
extern "C" uint64_t rg_jpeg_encode(
		const void *pixels, size_t count, int32_t unit,
		int32_t width, int32_t height, int32_t format,
		int32_t quality, int32_t progressive, int32_t dots_x, int32_t dots_y,
		const uint8_t *icc, size_t icc_size,
		const uint8_t *comments, size_t comments_size,
		const uint32_t *comment_sizes, size_t comment_count) noexcept {
	return guarded(uint64_t(), [&]() -> uint64_t {
		auto all = size_t();
		for (auto i = size_t(); i != comment_count; ++i) all += comment_sizes[i];
		const auto known = (format == RGB32 || format == RGB888 || format == GRAY8);
		if (!known || width <= 0 || height <= 0 || all != comments_size || unit <= 0
			|| count * unit != size_t(width) * height * PixelBytes(format)) {
			return 0;
		}
		auto line = Bytes(size_t(width) * 4);
		auto out = static_cast<unsigned char*>(nullptr);
		auto size = 0ul;
		auto info = jpeg_compress_struct();
		const auto ok = Encode({
			static_cast<const uint8_t*>(pixels), width, height, format, quality, progressive, dots_x, dots_y,
			icc, icc_size, comments, comment_sizes, comment_count, line.data(),
		}, info, &out, &size);
		return Take(ok, out, size);
	});
}

extern "C" int32_t rg_jpeg_is_progressive(const uint8_t *data, size_t size) noexcept {
	auto info = jpeg_decompress_struct();
	return IsProgressive(data, size, info);
}

extern "C" uint64_t rg_jpeg_make_progressive(const uint8_t *data, size_t size) noexcept {
	return guarded(uint64_t(), [&] {
		auto out = static_cast<unsigned char*>(nullptr);
		auto written = 0ul;
		auto from = jpeg_decompress_struct();
		auto to = jpeg_compress_struct();
		const auto ok = MakeProgressive(data, size, from, to, &out, &written);
		return Take(ok, out, written);
	});
}
