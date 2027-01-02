// Objects that Blood names by number. A number is never used twice, so a freed or made-up handle finds
// nothing instead of reading dead memory, and an object in use on another thread lives until that call ends.
#pragma once

#include <cstdint>
#include <memory>
#include <mutex>
#include <unordered_map>

namespace rg {

template <typename T>
class Handles {
public:
	uint64_t add(std::shared_ptr<T> value) {
		const auto lock = std::lock_guard(_mutex);
		_values.emplace(++_last, std::move(value));
		return _last;
	}
	std::shared_ptr<T> get(uint64_t id) {
		const auto lock = std::lock_guard(_mutex);
		const auto i = _values.find(id);
		return (i != _values.end()) ? i->second : nullptr;
	}
	// The last owner runs the destructor outside the lock.
	std::shared_ptr<T> take(uint64_t id) {
		const auto lock = std::lock_guard(_mutex);
		const auto node = _values.extract(id);
		return node ? std::move(node.mapped()) : nullptr;
	}

private:
	std::mutex _mutex;
	std::unordered_map<uint64_t, std::shared_ptr<T>> _values;
	uint64_t _last = 0;
};

// Never destroyed: library threads may still run while the process exits.
template <typename T>
Handles<T> &handles() {
	static auto &result = *new Handles<T>();
	return result;
}

// Runs a door body. Nothing thrown ever reaches Blood.
template <typename Result, typename Body>
Result guarded(Result failed, Body &&body) noexcept {
	try {
		return body();
	} catch (...) {
		return failed;
	}
}

} // namespace rg
