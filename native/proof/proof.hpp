// Shared by the reference programs. They call the pinned libraries directly, never the doors.
#pragma once

#include <CommonCrypto/CommonDigest.h>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

struct Sha {
	Sha() { CC_SHA256_Init(&context); }
	void add(const void *data, size_t size) {
		for (auto at = static_cast<const char*>(data); size;) {
			const auto part = size > (1u << 30) ? (1u << 30) : size;
			CC_SHA256_Update(&context, at, CC_LONG(part));
			at += part;
			size -= part;
		}
	}
	std::string hex() {
		unsigned char out[32];
		char text[65];
		CC_SHA256_Final(out, &context);
		for (auto i = 0; i != 32; ++i) snprintf(text + i * 2, 3, "%02x", out[i]);
		return text;
	}
	CC_SHA256_CTX context;
};

inline std::string ReadFile(const std::string &path) {
	const auto file = fopen(path.c_str(), "rb");
	if (!file) {
		fprintf(stderr, "no file %s\n", path.c_str());
		exit(2);
	}
	auto result = std::string();
	char part[65536];
	for (size_t got; (got = fread(part, 1, sizeof(part), file));) result.append(part, got);
	fclose(file);
	return result;
}

// Records: "@ <id>\n<length>\n<bytes>\n".
struct Record {
	std::string id;
	std::string data;
};

inline std::vector<Record> Records(const std::string &all) {
	auto result = std::vector<Record>();
	for (auto at = size_t(0); at + 2 < all.size();) {
		const auto name = all.find('\n', at);
		const auto size = all.find('\n', name + 1);
		const auto len = size_t(atoll(all.c_str() + name + 1));
		result.push_back({ all.substr(at + 2, name - at - 2), all.substr(size + 1, len) });
		at = size + 1 + len + 1;
	}
	return result;
}

inline std::vector<std::string> Lines(const std::string &all) {
	auto result = std::vector<std::string>();
	for (auto at = size_t(0); at < all.size();) {
		const auto end = all.find('\n', at);
		result.push_back(all.substr(at, end - at));
		if (end == std::string::npos) break;
		at = end + 1;
	}
	return result;
}
