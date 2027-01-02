#include "result.hpp"

using namespace rg;

extern "C" int64_t rg_result_size(uint64_t id) noexcept {
	const auto result = handles<Result>().get(id);
	return result ? int64_t(result->data.size()) : -1;
}

// Copies the bytes and frees them here.
extern "C" int32_t rg_result_take(uint64_t id, uint8_t *out, size_t size) noexcept {
	const auto result = handles<Result>().take(id);
	if (!result || result->data.size() != size) {
		return -1;
	}
	if (size) {
		memcpy(out, result->data.data(), size);
	}
	return 0;
}
