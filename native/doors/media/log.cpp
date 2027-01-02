// What FFmpeg has to say. Launcher::initFFmpegMessageLogging().
#include "media.hpp"

#include <cstdarg>
#include <cstring>
#include <deque>
#include <unistd.h>

namespace {

constexpr auto kMost = size_t(1000);

std::mutex Mutex;
std::deque<std::string> Said;
bool Keep = false;

void Say(void *object, int level, const char *format, va_list values) {
	if (isatty(STDERR_FILENO)) {
		va_list copy;
		va_copy(copy, values);
		av_log_default_callback(object, level, format, copy);
		va_end(copy);
	}
	const auto lock = std::lock_guard(Mutex);
	if (!Keep || (level & 0xff) > av_log_get_level()) { // The high byte is a color.
		return;
	}
	thread_local auto prefix = 1;
	thread_local auto line = std::string();
	char part[1024] = { 0 };
	const auto length = av_log_format_line2(object, level, format, values, part, sizeof(part), &prefix);
	line += part;
	if (line.ends_with('\n') || length >= int(sizeof(part))) {
		if (Said.size() == kMost) {
			Said.pop_front();
		}
		Said.push_back(std::exchange(line, std::string()));
	}
}

} // namespace

// Warnings and errors go to a terminal, and with `keep` also into a list of the last 1000. Not into a file: a broken film in a loop
// says the same each time, for days.
extern "C" void rg_media_log(int32_t keep) noexcept {
	const auto lock = std::lock_guard(Mutex);
	Keep = keep;
	if (!keep) {
		Said.clear();
	}
	av_log_set_level(AV_LOG_WARNING);
	av_log_set_callback([](void *object, int level, const char *format, va_list values) {
		rg::guarded(0, [&] {
			Say(object, level, format, values);
			return 0;
		});
	});
}

// The oldest message, or -1. It leaves the list once it fits.
extern "C" int64_t rg_media_log_next(uint8_t *out, size_t out_len) noexcept {
	const auto lock = std::lock_guard(Mutex);
	if (Said.empty()) {
		return -1;
	}
	const auto size = Said.front().size();
	if (size <= out_len) {
		memcpy(out, Said.front().data(), size);
		Said.pop_front();
	}
	return int64_t(size);
}
