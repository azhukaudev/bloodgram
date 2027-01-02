// What the door made, a file or pixels, until Blood has copied it.
#pragma once

#include "../common/handles.hpp"

#include <cstddef>
#include <cstring>
#include <vector>

namespace rg {

using Bytes = std::vector<uint8_t>;

struct Result {
	Bytes data;
};

inline uint64_t AddResult(Bytes data) {
	return handles<Result>().add(std::make_shared<Result>(Result{ std::move(data) }));
}

// Pixels for the encoders, with the numbers of QImage::Format. Rows are tight.
enum Format : int32_t {
	RGB32 = 4,
	RGB888 = 13,
	GRAY8 = 24,
};

inline int PixelBytes(int format) {
	return (format == GRAY8) ? 1 : (format == RGB888) ? 3 : 4;
}

} // namespace rg
