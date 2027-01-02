// What macOS hands out for a while, it gives back when a pool ends. Neither a worker of Blood nor its main loop has
// one, so a door function that calls ImageIO or VideoToolbox makes its own: `const auto pool = AutoreleasePool();`
#pragma once

extern "C" void *objc_autoreleasePoolPush(void);
extern "C" void objc_autoreleasePoolPop(void *pool);

namespace rg {

class AutoreleasePool {
public:
	AutoreleasePool() : _raw(objc_autoreleasePoolPush()) {}
	~AutoreleasePool() { objc_autoreleasePoolPop(_raw); }
	AutoreleasePool(const AutoreleasePool &) = delete;
	AutoreleasePool &operator=(const AutoreleasePool &) = delete;

private:
	void *_raw = nullptr;
};

} // namespace rg
