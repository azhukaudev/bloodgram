// What a program needs to run parts of the original alone: a log, and random bytes from a script.
#pragma once

#include "logs.h"

#include <openssl/rand.h>
#include <cstdio>
#include <deque>
#include <random>
#include <string>
#include <vector>

namespace Logs {

bool DebugEnabled() { return false; }
bool started() { return true; }
bool WritingEntry() { return false; }
void writeMain(const QString &v) { fprintf(stderr, "%s\n", v.toUtf8().constData()); }
void writeDebug(const QString &v) {}
void writeMtp(int32 dc, const QString &v) {}

} // namespace Logs

using Bytes = std::vector<uchar>;

template <typename Data>
[[nodiscard]] std::string Hex(const Data &data) {
	auto result = std::string();
	char text[3];
	for (const auto &byte : data) {
		snprintf(text, sizeof(text), "%02x", int(uchar(byte)));
		result += text;
	}
	return result.empty() ? "-" : result;
}

// The input generator of tests/test_mtproto_aes.cpp.
[[nodiscard]] inline Bytes Generate(int size, uint32 seed) {
	auto generator = std::mt19937(seed);
	auto result = Bytes(size);
	for (auto &byte : result) {
		byte = uchar(generator() & 0xFF);
	}
	return result;
}

// The same splitmix64 stream as the scripted app in the lab: one word per started 8 bytes.
struct Script {
	uint64 state = 0;
	std::deque<Bytes> first; // Answers for the next draws, before the stream takes over.
	int draws = 0;
	int bytes = 0;
};
inline Script Random;

inline int DrawRandom(uchar *data, int size) {
	++Random.draws;
	Random.bytes += size;
	if (!Random.first.empty()) {
		Expects(int(Random.first.front().size()) == size);
		memcpy(data, Random.first.front().data(), size);
		Random.first.pop_front();
		return 1;
	}
	for (auto done = 0; done < size; done += 8) {
		auto value = (Random.state += 0x9E3779B97F4A7C15ULL);
		value = (value ^ (value >> 30)) * 0xBF58476D1CE4E5B9ULL;
		value = (value ^ (value >> 27)) * 0x94D049BB133111EBULL;
		value ^= value >> 31;
		memcpy(data + done, &value, std::min(size - done, 8));
	}
	return 1;
}

inline void ScriptRandom() {
	static auto method = RAND_METHOD{
		[](const void*, int) { return 1; },
		DrawRandom,
		nullptr,
		[](const void*, int, double) { return 1; },
		DrawRandom,
		[] { return 1; },
	};
	RAND_set_rand_method(&method);
}
