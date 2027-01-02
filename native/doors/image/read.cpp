// Pictures from outside, read by macOS ImageIO. A file may be hostile, so nothing is decoded before Open() took it.
#include "result.hpp"
#include "../common/pool.hpp"

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <type_traits>

#include <CoreGraphics/CoreGraphics.h>
#include <ImageIO/ImageIO.h>

namespace rg {
namespace {

struct Release {
	void operator()(CFTypeRef ref) const { CFRelease(ref); }
};
template <typename Type>
using Ref = std::unique_ptr<std::remove_pointer_t<Type>, Release>;

// native.image.Kind.code
enum Kind : int32_t { JPEG = 1, WEBP, PNG, GIF, BMP, AVIF, HEIF, JXL };

// The limits of the original: Images::kReadBytesLimit and Images::kReadMaxArea in image_prepare.h, and what Qt lets
// one picture take in memory (QImageReader::allocationLimit, where a pixel counts as 4 bytes at least).
constexpr auto kMaxBytes = size_t(64) << 20;
constexpr auto kMaxArea = int64_t(12'032) * 9'024;
constexpr auto kMaxMemory = int64_t(256) << 20;

struct Head {
	int32_t width; // Upright, as is the height.
	int32_t height;
	int32_t frames;
};

struct File {
	Ref<CGImageSourceRef> source;
	Head head = {};
	size_t index = 0; // A HEIF may hold several, and its main one need not be the first.
	int turn = 1; // The EXIF orientation.
};

bool IsType(CFStringRef type, int kind) {
	const auto is = [&](std::initializer_list<CFStringRef> names) {
		return std::any_of(names.begin(), names.end(), [&](CFStringRef name) { return CFEqual(type, name); });
	};
	switch (kind) {
	case JPEG: return is({ CFSTR("public.jpeg") });
	case WEBP: return is({ CFSTR("org.webmproject.webp") });
	case PNG: return is({ CFSTR("public.png") });
	case GIF: return is({ CFSTR("com.compuserve.gif") });
	case BMP: return is({ CFSTR("com.microsoft.bmp") });
	case AVIF: return is({ CFSTR("public.avif"), CFSTR("public.avis") });
	case HEIF: return is({ CFSTR("public.heic"), CFSTR("public.heif"), CFSTR("public.heics"), CFSTR("public.heifs") });
	case JXL: return is({ CFSTR("public.jpeg-xl") });
	}
	return false;
}

double Number(CFDictionaryRef from, CFStringRef key) {
	const auto value = static_cast<CFNumberRef>(CFDictionaryGetValue(from, key));
	auto result = 0.;
	return (value && CFGetTypeID(value) == CFNumberGetTypeID() && CFNumberGetValue(value, kCFNumberDoubleType, &result))
		? result
		: 0.;
}

// macOS gives a black picture for an AV1 file of the professional profile (4:2:2 or 12 bits). Its "av1C" box says so.
bool IsProfessional(const uint8_t *data, size_t size) {
	const uint8_t mark[] = { 'a', 'v', '1', 'C', 0x81 };
	const auto end = data + std::min(size, size_t(65536));
	const auto at = std::search(data, end, std::begin(mark), std::end(mark));
	return end - at > 5 && (at[5] >> 5) == 2;
}

bool Fits(double width, double height, double depth) {
	const auto pixel = (depth > 16) ? 16 : (depth > 8) ? 8 : 4;
	return width >= 1 && height >= 1 && width * height <= kMaxArea && width * height * pixel <= kMaxMemory;
}

Ref<CFDictionaryRef> Options(std::initializer_list<std::pair<CFStringRef, CFTypeRef>> list) {
	const auto result = CFDictionaryCreateMutable(nullptr, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
	for (const auto &[key, value] : list) CFDictionarySetValue(result, key, value);
	return Ref<CFDictionaryRef>(result);
}

// Reads what the file says about itself, and refuses it by that.
bool Open(int kind, const uint8_t *data, size_t size, File &file) {
	if (!size || size > kMaxBytes) {
		return false;
	}
	const auto bytes = Ref<CFDataRef>(CFDataCreate(nullptr, data, CFIndex(size)));
	const auto options = Options({ { kCGImageSourceShouldCache, kCFBooleanFalse } });
	file.source.reset(CGImageSourceCreateWithData(bytes.get(), options.get()));
	const auto source = file.source.get();
	const auto type = source ? CGImageSourceGetType(source) : nullptr;
	if (!type || !IsType(type, kind) || (kind == AVIF && IsProfessional(data, size))) {
		return false;
	}
	file.index = CGImageSourceGetPrimaryImageIndex(source);
	const auto properties = Ref<CFDictionaryRef>(CGImageSourceCopyPropertiesAtIndex(source, file.index, options.get()));
	if (!properties) {
		return false;
	}
	const auto width = Number(properties.get(), kCGImagePropertyPixelWidth);
	const auto height = Number(properties.get(), kCGImagePropertyPixelHeight);
	if (!Fits(width, height, Number(properties.get(), kCGImagePropertyDepth))) {
		return false;
	}
	const auto turn = int(Number(properties.get(), kCGImagePropertyOrientation));
	file.turn = (turn >= 1 && turn <= 8) ? turn : 1;
	const auto aside = (file.turn >= 5);
	file.head = {
		.width = int32_t(aside ? height : width),
		.height = int32_t(aside ? width : height),
		.frames = int32_t(CGImageSourceGetCount(source)),
	};
	return true;
}

Ref<CGImageRef> Decode(const File &file, int most_side) {
	const auto source = file.source.get();
	const auto &head = file.head;
	if (!most_side || most_side >= std::max(head.width, head.height)) {
		return Ref<CGImageRef>(CGImageSourceCreateImageAtIndex(source, file.index, Options({ { kCGImageSourceShouldCache, kCFBooleanFalse } }).get()));
	}
	const auto side = Ref<CFNumberRef>(CFNumberCreate(nullptr, kCFNumberIntType, &most_side));
	return Ref<CGImageRef>(CGImageSourceCreateThumbnailAtIndex(source, file.index, Options({
		{ kCGImageSourceCreateThumbnailFromImageAlways, kCFBooleanTrue },
		{ kCGImageSourceCreateThumbnailWithTransform, kCFBooleanTrue },
		{ kCGImageSourceThumbnailMaxPixelSize, side.get() },
	}).get()));
}

// From the picture as it is stored to the upright one, in coordinates that go up.
CGAffineTransform Upright(int turn, double w, double h) {
	switch (turn) {
	case 2: return { -1, 0, 0, 1, w, 0 };
	case 3: return { -1, 0, 0, -1, w, h };
	case 4: return { 1, 0, 0, -1, 0, h };
	case 5: return { 0, -1, -1, 0, h, w };
	case 6: return { 0, -1, 1, 0, 0, w };
	case 7: return { 0, 1, 1, 0, 0, 0 };
	case 8: return { 0, 1, -1, 0, h, 0 };
	}
	return CGAffineTransformIdentity;
}

} // namespace
} // namespace rg

using namespace rg;

extern "C" int32_t rg_image_head(int32_t kind, const uint8_t *data, size_t size, Head *head) noexcept {
	const auto pool = AutoreleasePool();
	auto file = File();
	if (!Open(kind, data, size, file)) {
		return -1;
	}
	*head = file.head;
	return 0;
}

// Pixels are R, G, B, A in sRGB, upright, and the colours are not multiplied with the alpha. `most_side` 0 keeps the
// size. 0 is failure, otherwise a result.
extern "C" uint64_t rg_image_read(
		int32_t kind, const uint8_t *data, size_t size, int32_t most_side,
		int32_t *width, int32_t *height, int32_t *opaque) noexcept {
	const auto pool = AutoreleasePool();
	return guarded(uint64_t(), [&]() -> uint64_t {
		auto file = File();
		if (most_side < 0 || !Open(kind, data, size, file)) {
			return 0;
		}
		const auto image = Decode(file, most_side);
		const auto from_w = image ? CGImageGetWidth(image.get()) : 0, from_h = image ? CGImageGetHeight(image.get()) : 0;
		// The pixels may not be what the head promised.
		if (!Fits(double(from_w), double(from_h), 8)) {
			return 0;
		}
		// ImageIO turned a smaller picture already.
		const auto small = (most_side && most_side < std::max(file.head.width, file.head.height));
		const auto turn = small ? 1 : file.turn;
		const auto w = (turn >= 5) ? from_h : from_w, h = (turn >= 5) ? from_w : from_h;
		const auto info = CGImageGetAlphaInfo(image.get());
		const auto solid = (info == kCGImageAlphaNone || info == kCGImageAlphaNoneSkipFirst || info == kCGImageAlphaNoneSkipLast);
		auto pixels = Bytes(w * h * 4);
		const auto srgb = Ref<CGColorSpaceRef>(CGColorSpaceCreateWithName(kCGColorSpaceSRGB));
		const auto layout = uint32_t(solid ? kCGImageAlphaNoneSkipLast : kCGImageAlphaPremultipliedLast) | kCGBitmapByteOrder32Big;
		const auto context = Ref<CGContextRef>(CGBitmapContextCreate(pixels.data(), w, h, 8, w * 4, srgb.get(), layout));
		if (!context) {
			return 0;
		}
		CGContextSetBlendMode(context.get(), kCGBlendModeCopy);
		CGContextSetInterpolationQuality(context.get(), kCGInterpolationNone);
		CGContextConcatCTM(context.get(), Upright(turn, double(from_w), double(from_h)));
		CGContextDrawImage(context.get(), CGRectMake(0, 0, double(from_w), double(from_h)), image.get());
		for (auto p = pixels.data(), end = p + pixels.size(); p != end; p += 4) {
			const auto alpha = uint32_t(p[3]);
			if (solid) {
				p[3] = 0xFF;
			} else if (alpha && alpha != 0xFF) {
				for (auto i = 0; i != 3; ++i) p[i] = uint8_t(std::min((p[i] * 255u + alpha / 2) / alpha, 255u));
			}
		}
		*width = int32_t(w);
		*height = int32_t(h);
		*opaque = solid;
		return AddResult(std::move(pixels));
	});
}
