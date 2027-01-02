// Decoded pictures as the window takes them: BGRA pixel buffers that the graphics card can read, at the size shown
// and the right way up.
#include "media.hpp"
#include "../common/pool.hpp"

#include <VideoToolbox/VideoToolbox.h>

#include <array>
#include <cstring>

namespace rg {
namespace {

constexpr auto kMaxSide = 16384;

template <typename Ref>
struct Owned {
	Owned() = default;
	Owned(const Owned &) = delete;
	Owned &operator=(const Owned &) = delete;
	~Owned() { reset(); }
	void reset() {
		if (ref) {
			CFRelease(ref);
			ref = nullptr;
		}
	}
	Ref ref = nullptr;
};

struct Surface {
	~Surface() { CVPixelBufferRelease(buffer); }
	CVPixelBufferRef buffer = nullptr;
};

// Buffers of one size, used again once nobody holds them.
class Pool {
public:
	std::shared_ptr<Surface> make(int32_t width, int32_t height) {
		if (!_pool.ref || _width != width || _height != height) {
			_pool.reset();
			if (!create(width, height)) {
				return nullptr;
			}
		}
		const auto result = std::make_shared<Surface>();
		const auto made = CVPixelBufferPoolCreatePixelBuffer(nullptr, _pool.ref, &result->buffer);
		return (made == kCVReturnSuccess) ? result : nullptr;
	}

private:
	bool create(int32_t width, int32_t height) {
		const auto format = int32_t(kCVPixelFormatType_32BGRA);
		auto numbers = std::array<Owned<CFNumberRef>, 3>();
		numbers[0].ref = CFNumberCreate(nullptr, kCFNumberSInt32Type, &format);
		numbers[1].ref = CFNumberCreate(nullptr, kCFNumberSInt32Type, &width);
		numbers[2].ref = CFNumberCreate(nullptr, kCFNumberSInt32Type, &height);
		auto surface = Owned<CFDictionaryRef>();
		surface.ref = CFDictionaryCreate(nullptr, nullptr, nullptr, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
		const void *keys[] = {
			kCVPixelBufferPixelFormatTypeKey,
			kCVPixelBufferWidthKey,
			kCVPixelBufferHeightKey,
			kCVPixelBufferIOSurfacePropertiesKey,
			kCVPixelBufferMetalCompatibilityKey,
		};
		const void *values[] = { numbers[0].ref, numbers[1].ref, numbers[2].ref, surface.ref, kCFBooleanTrue };
		auto wanted = Owned<CFDictionaryRef>();
		wanted.ref = CFDictionaryCreate(nullptr, keys, values, std::size(keys), &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
		_width = width;
		_height = height;
		return CVPixelBufferPoolCreate(nullptr, nullptr, wanted.ref, &_pool.ref) == kCVReturnSuccess;
	}

	Owned<CVPixelBufferPoolRef> _pool;
	int32_t _width = 0;
	int32_t _height = 0;
};

struct Presenter {
	~Presenter() {
		for (const auto session : { transfer.ref, hlg.ref }) {
			if (session) {
				VTPixelTransferSessionInvalidate(session);
			}
		}
		if (turn.ref) {
			VTPixelRotationSessionInvalidate(turn.ref);
		}
		sws_freeContext(scale);
	}
	Owned<VTPixelTransferSessionRef> transfer;
	Owned<VTPixelTransferSessionRef> hlg;
	Owned<VTPixelRotationSessionRef> turn;
	SwsContext *scale = nullptr;
	int32_t scaleKey[7] = {};
	Pool upright;
	Pool turned;
	std::mutex mutex;
};

// From VideoToolbox: scaled and turned into BGRA without the processor.
bool FromHardware(Presenter &presenter, const AVFrame *from, CVPixelBufferRef to) {
	const auto buffer = reinterpret_cast<CVPixelBufferRef>(from->data[3]);
	if (!buffer) {
		return false;
	}
	const auto hlg = (from->color_trc == AVCOL_TRC_ARIB_STD_B67);
	auto &session = (hlg ? presenter.hlg : presenter.transfer).ref;
	if (!session) {
		if (VTPixelTransferSessionCreate(nullptr, &session) != noErr) {
			return false;
		} else if (hlg) {
			// HLG is made to look right on a screen that takes its values as they are, once the primaries fit.
			// Without this the colours are pale. The curve has to be named too, or the primaries stay.
			VTSessionSetProperty(session, kVTPixelTransferPropertyKey_DestinationColorPrimaries, kCVImageBufferColorPrimaries_ITU_R_709_2);
			VTSessionSetProperty(session, kVTPixelTransferPropertyKey_DestinationTransferFunction, kCVImageBufferTransferFunction_ITU_R_2100_HLG);
		}
	}
	return VTPixelTransferSessionTransferImage(session, buffer, to) == noErr;
}

bool FromMemory(Presenter &presenter, const AVFrame *from, CVPixelBufferRef to) {
	const auto width = int32_t(CVPixelBufferGetWidth(to));
	const auto height = int32_t(CVPixelBufferGetHeight(to));
	const auto full = int32_t(from->color_range == AVCOL_RANGE_JPEG || from->format == AV_PIX_FMT_YUVJ420P);
	const int32_t key[] = { from->width, from->height, from->format, width, height, from->colorspace, full };
	if (!presenter.scale || memcmp(key, presenter.scaleKey, sizeof(key))) {
		sws_freeContext(presenter.scale);
		// BGR0 and not BGRA: a video hides what is behind it.
		presenter.scale = sws_getContext(from->width, from->height, AVPixelFormat(from->format),
			width, height, AV_PIX_FMT_BGR0, SWS_BICUBIC | SWS_ACCURATE_RND | SWS_FULL_CHR_H_INT, nullptr, nullptr, nullptr);
		if (!presenter.scale) {
			return false;
		}
		// Refused for a picture that is RGB already, and not needed there.
		sws_setColorspaceDetails(presenter.scale, sws_getCoefficients(from->colorspace), full,
			sws_getCoefficients(SWS_CS_DEFAULT), 1, 0, 1 << 16, 1 << 16);
		memcpy(presenter.scaleKey, key, sizeof(key));
	}
	if (CVPixelBufferLockBaseAddress(to, 0) != kCVReturnSuccess) {
		return false;
	}
	uint8_t *data[AV_NUM_DATA_POINTERS] = { static_cast<uint8_t*>(CVPixelBufferGetBaseAddress(to)) };
	int stride[AV_NUM_DATA_POINTERS] = { int(CVPixelBufferGetBytesPerRow(to)) };
	const auto rows = sws_scale(presenter.scale, from->data, from->linesize, 0, from->height, data, stride);
	CVPixelBufferUnlockBaseAddress(to, 0);
	return rows == height;
}

bool Turn(Presenter &presenter, CVPixelBufferRef from, CVPixelBufferRef to, int32_t rotation) {
	if (!presenter.turn.ref && VTPixelRotationSessionCreate(nullptr, &presenter.turn.ref) != noErr) {
		return false;
	}
	const auto value = (rotation == 90) ? kVTRotation_CW90 : (rotation == 180) ? kVTRotation_180 : kVTRotation_CCW90;
	return VTSessionSetProperty(presenter.turn.ref, kVTPixelRotationPropertyKey_Rotation, value) == noErr
		&& VTPixelRotationSessionRotateImage(presenter.turn.ref, from, to) == noErr;
}

} // namespace
} // namespace rg

using namespace rg;

extern "C" uint64_t rg_presenter_new() noexcept {
	return guarded(uint64_t(), [] { return handles<Presenter>().add(std::make_shared<Presenter>()); });
}

// `width` and `height` are those of the result, after the turn by `rotation` degrees clockwise.
extern "C" uint64_t rg_presenter_run(uint64_t id, uint64_t frame_id, int32_t width, int32_t height, int32_t rotation) noexcept {
	const auto pool = AutoreleasePool();
	return guarded(uint64_t(), [&]() -> uint64_t {
		const auto presenter = handles<Presenter>().get(id);
		const auto frame = handles<Frame>().get(frame_id);
		if (!presenter || !frame || width < 1 || height < 1 || width > kMaxSide || height > kMaxSide) {
			return 0;
		} else if (rotation != 0 && rotation != 90 && rotation != 180 && rotation != 270) {
			return 0;
		}
		const auto raw = frame->raw;
		if (raw->width <= 0 || raw->height <= 0) {
			return 0;
		}
		const auto lock = std::lock_guard(presenter->mutex);
		const auto lies = (rotation == 90 || rotation == 270);
		const auto upright = presenter->upright.make(lies ? height : width, lies ? width : height);
		if (!upright) {
			return 0;
		}
		const auto done = (raw->format == AV_PIX_FMT_VIDEOTOOLBOX)
			? FromHardware(*presenter, raw, upright->buffer)
			: (raw->data[0] && FromMemory(*presenter, raw, upright->buffer));
		if (!done) {
			return 0;
		} else if (!rotation) {
			return handles<Surface>().add(upright);
		}
		const auto turned = presenter->turned.make(width, height);
		return (turned && Turn(*presenter, upright->buffer, turned->buffer, rotation)) ? handles<Surface>().add(turned) : 0;
	});
}

extern "C" void rg_presenter_free(uint64_t id) noexcept {
	const auto pool = AutoreleasePool();
	handles<Presenter>().take(id);
}

// The CVPixelBufferRef. It lives as long as the surface.
extern "C" uint64_t rg_surface_pixel_buffer(uint64_t id) noexcept {
	const auto surface = handles<Surface>().get(id);
	return surface ? reinterpret_cast<uint64_t>(surface->buffer) : 0;
}

// Copies the picture as rows of 0xAARRGGBB without padding.
extern "C" int32_t rg_surface_copy(uint64_t id, uint32_t *out, size_t out_len) noexcept {
	const auto surface = handles<Surface>().get(id);
	if (!surface) {
		return -1;
	}
	const auto width = CVPixelBufferGetWidth(surface->buffer);
	const auto height = CVPixelBufferGetHeight(surface->buffer);
	if (out_len != width * height || CVPixelBufferLockBaseAddress(surface->buffer, kCVPixelBufferLock_ReadOnly) != kCVReturnSuccess) {
		return -1;
	}
	const auto from = static_cast<const uint8_t*>(CVPixelBufferGetBaseAddress(surface->buffer));
	const auto stride = CVPixelBufferGetBytesPerRow(surface->buffer);
	for (auto y = size_t(0); y != height; ++y) {
		memcpy(out + y * width, from + y * stride, width * 4);
	}
	CVPixelBufferUnlockBaseAddress(surface->buffer, kCVPixelBufferLock_ReadOnly);
	return 0;
}

extern "C" void rg_surface_free(uint64_t id) noexcept {
	handles<Surface>().take(id);
}
