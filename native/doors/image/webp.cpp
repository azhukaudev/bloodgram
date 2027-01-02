// WebP as Qt's qwebphandler.cpp writes it.
#include "result.hpp"

#include <algorithm>

#include <webp/encode.h>
#include <webp/mux.h>

namespace rg {
namespace {

struct Picture {
	~Picture() {
		WebPPictureFree(&picture);
		WebPMemoryWriterClear(&writer);
		WebPMuxDelete(mux);
		WebPDataClear(&assembled);
	}
	WebPPicture picture = {};
	WebPMemoryWriter writer = {};
	WebPMux *mux = nullptr;
	WebPData assembled = {};
};

// Qt goes on without the profile if one of these calls fails.
bool AddProfile(Picture &p, int width, int height, bool alpha, const uint8_t *icc, size_t icc_size) {
	p.mux = WebPMuxNew();
	const auto image = WebPData{ p.writer.mem, p.writer.size };
	WebPMuxSetImage(p.mux, &image, 0);
	const auto w = uint32_t(width - 1), h = uint32_t(height - 1);
	const uint8_t header[10] = {
		uint8_t(alpha ? 0x30 : 0x20), 0, 0, 0,
		uint8_t(w), uint8_t(w >> 8), uint8_t(w >> 16),
		uint8_t(h), uint8_t(h >> 8), uint8_t(h >> 16),
	};
	const auto vp8x = WebPData{ header, sizeof(header) };
	const auto iccp = WebPData{ icc, icc_size };
	return WebPMuxSetChunk(p.mux, "VP8X", &vp8x, 0) == WEBP_MUX_OK
		&& WebPMuxSetChunk(p.mux, "ICCP", &iccp, 0) == WEBP_MUX_OK
		&& WebPMuxAssemble(p.mux, &p.assembled) == WEBP_MUX_OK;
}

} // namespace

} // namespace rg

using namespace rg;

// Pixels are R, G, B and, if `alpha`, A. Quality 100 is lossless. 0 is failure, otherwise a result.
extern "C" uint64_t rg_webp_encode(
		const uint8_t *pixels, size_t size, int32_t width, int32_t height, int32_t alpha,
		int32_t quality, const uint8_t *icc, size_t icc_size) noexcept {
	return guarded(uint64_t(), [&]() -> uint64_t {
		const auto channels = alpha ? 4 : 3;
		if (width <= 0 || height <= 0 || std::max(width, height) > WEBP_MAX_DIMENSION || size != size_t(width) * height * channels) {
			return 0;
		}
		auto p = Picture();
		auto config = WebPConfig();
		if (!WebPPictureInit(&p.picture) || !WebPConfigInit(&config)) {
			return 0;
		}
		p.picture.width = width;
		p.picture.height = height;
		p.picture.use_argb = 1;
		if (!(alpha ? WebPPictureImportRGBA : WebPPictureImportRGB)(&p.picture, pixels, width * channels)) {
			return 0;
		}
		const auto want = (quality < 0) ? 75 : std::min(quality, 100);
		config.lossless = (want == 100);
		config.quality = config.lossless ? 70 : want;
		config.alpha_quality = int(config.quality);
		WebPMemoryWriterInit(&p.writer);
		p.picture.writer = WebPMemoryWrite;
		p.picture.custom_ptr = &p.writer;
		if (!WebPEncode(&config, &p.picture)) {
			return 0;
		}
		return (icc_size && AddProfile(p, width, height, alpha, icc, icc_size))
			? AddResult(Bytes(p.assembled.bytes, p.assembled.bytes + p.assembled.size))
			: AddResult(Bytes(p.writer.mem, p.writer.mem + p.writer.size));
	});
}
