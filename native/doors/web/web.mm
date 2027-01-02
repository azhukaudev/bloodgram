// HTTPS by macOS, for the few servers besides Telegram's own that `pkg/mtp` asks. Only GET, without cookies, cache or
// proxy.
#include "../common/handles.hpp"

#import <Foundation/Foundation.h>

#include <cstring>

namespace {

// Other errors are those of NSURLError, which are negative.
constexpr NSInteger kTooLarge = 1;

} // namespace

// The delegate of its own task. The queue of the session writes the fields, and a waiting thread reads them after
// `done`.
@interface BloodgramGet : NSObject <NSURLSessionDataDelegate> {
@public
	dispatch_semaphore_t done;
	dispatch_time_t deadline;
	size_t limit;
	NSURLSessionDataTask *task;
	NSMutableData *body;
	NSHTTPURLResponse *response;
	NSInteger error;
}
@end

@implementation BloodgramGet

- (void)refuse:(NSInteger)code task:(NSURLSessionTask *)which {
	if (!error) {
		error = code;
	}
	[which cancel];
}

// As NoLessSafeRedirectPolicy of Qt. The headers of the first request stay.
- (void)URLSession:(NSURLSession *)session
		task:(NSURLSessionTask *)which
		willPerformHTTPRedirection:(NSHTTPURLResponse *)from
		newRequest:(NSURLRequest *)request
		completionHandler:(void (^)(NSURLRequest *))go {
	(void)session;
	const auto secure = [](NSURL *url) { return [url.scheme.lowercaseString isEqualToString:@"https"]; };
	if (secure(from.URL) && !secure(request.URL)) {
		[self refuse:NSURLErrorAppTransportSecurityRequiresSecureConnection task:which];
		return go(nil);
	}
	go(request);
}

- (void)URLSession:(NSURLSession *)session dataTask:(NSURLSessionDataTask *)which didReceiveData:(NSData *)data {
	(void)session;
	if (error) {
		return;
	}
	// `body` is never longer than `limit`.
	if (data.length > limit - body.length) {
		return [self refuse:kTooLarge task:which];
	}
	[body appendData:data];
}

- (void)URLSession:(NSURLSession *)session task:(NSURLSessionTask *)which didCompleteWithError:(NSError *)failed {
	(void)session;
	if (!error && failed) {
		error = [failed.domain isEqualToString:NSURLErrorDomain] ? failed.code : NSURLErrorUnknown;
	}
	if ([which.response isKindOfClass:NSHTTPURLResponse.class]) {
		response = (NSHTTPURLResponse *)which.response;
	}
	dispatch_semaphore_signal(done);
}

@end

namespace {

struct Get {
	BloodgramGet *object = nil;
};

NSURLSession *Session() {
	static NSURLSession *result = [] {
		NSURLSessionConfiguration *how = NSURLSessionConfiguration.ephemeralSessionConfiguration;
		how.URLCache = nil;
		how.requestCachePolicy = NSURLRequestReloadIgnoringLocalCacheData;
		how.HTTPCookieStorage = nil;
		how.HTTPShouldSetCookies = NO;
		how.HTTPCookieAcceptPolicy = NSHTTPCookieAcceptPolicyNever;
		how.URLCredentialStorage = nil;
		// An empty list replaces the proxies of the system.
		how.connectionProxyDictionary = @{};
		return [NSURLSession sessionWithConfiguration:how];
	}();
	return result;
}

NSString *Text(const uint8_t *data, size_t size) {
	return [[NSString alloc] initWithBytes:data length:size encoding:NSUTF8StringEncoding];
}

} // namespace

// `headers` holds a name and a value in turn, each with a line feed after it. 0 if this is no web address.
extern "C" uint64_t rg_web_start(
		const uint8_t *address,
		size_t address_size,
		const uint8_t *headers,
		size_t headers_size,
		uint32_t timeout_ms,
		uint64_t limit) noexcept {
	return rg::guarded(uint64_t(0), [&]() -> uint64_t { @autoreleasepool {
		NSString *text = Text(address, address_size);
		NSURL *url = text ? [NSURL URLWithString:text encodingInvalidCharacters:NO] : nil;
		NSString *scheme = url.scheme.lowercaseString;
		if (!url.host.length || !([scheme isEqualToString:@"https"] || [scheme isEqualToString:@"http"])) {
			return 0;
		}
		NSString *list = Text(headers, headers_size);
		if (!list) {
			return 0;
		}
		NSMutableURLRequest *request = [NSMutableURLRequest requestWithURL:url];
		request.timeoutInterval = timeout_ms / 1000.;
		NSArray<NSString *> *lines = [list componentsSeparatedByString:@"\n"];
		for (NSUInteger i = 0; i + 1 < lines.count; i += 2) {
			[request setValue:lines[i + 1] forHTTPHeaderField:lines[i]];
		}
		BloodgramGet *get = [BloodgramGet new];
		get->done = dispatch_semaphore_create(0);
		get->deadline = dispatch_time(DISPATCH_TIME_NOW, int64_t(timeout_ms) * NSEC_PER_MSEC);
		get->limit = limit;
		get->body = [NSMutableData new];
		get->task = [Session() dataTaskWithRequest:request];
		get->task.delegate = get;
		const auto id = rg::handles<Get>().add(std::make_shared<Get>(Get{ get }));
		[get->task resume];
		return id;
	} });
}

// Blocks until everything is there, or an error, the timeout or `rg_web_cancel` ended it. Once for each request.
extern "C" int32_t rg_web_wait(uint64_t id, int32_t *status, uint64_t *size) noexcept {
	return rg::guarded(int32_t(NSURLErrorUnknown), [&]() -> int32_t { @autoreleasepool {
		const auto found = rg::handles<Get>().get(id);
		if (!found) {
			return NSURLErrorUnknown;
		}
		BloodgramGet *get = found->object;
		auto late = false;
		if (dispatch_semaphore_wait(get->done, get->deadline) != 0) {
			late = true;
			[get->task cancel];
			dispatch_semaphore_wait(get->done, DISPATCH_TIME_FOREVER);
		}
		// It may still have ended well just before the cancel.
		if (late && get->error == NSURLErrorCancelled) {
			get->error = NSURLErrorTimedOut;
		}
		*status = int32_t(get->response.statusCode);
		*size = get->body.length;
		return int32_t(get->error);
	} });
}

// After `rg_web_wait`. Returns the length, and copies only what fits. -1 without such a header.
extern "C" int64_t rg_web_header(uint64_t id, const uint8_t *name, size_t name_size, uint8_t *out, size_t size) noexcept {
	return rg::guarded(int64_t(-1), [&]() -> int64_t { @autoreleasepool {
		const auto found = rg::handles<Get>().get(id);
		NSString *key = Text(name, name_size);
		NSString *value = (found && key) ? [found->object->response valueForHTTPHeaderField:key] : nil;
		NSData *data = [value dataUsingEncoding:NSUTF8StringEncoding];
		if (!data) {
			return -1;
		}
		if (data.length && data.length <= size) {
			memcpy(out, data.bytes, data.length);
		}
		return int64_t(data.length);
	} });
}

// After `rg_web_wait`. Copies the body and frees everything.
extern "C" int32_t rg_web_take(uint64_t id, uint8_t *out, size_t size) noexcept {
	return rg::guarded(int32_t(-1), [&]() -> int32_t { @autoreleasepool {
		const auto found = rg::handles<Get>().take(id);
		if (!found || found->object->body.length != size) {
			return -1;
		}
		if (size) {
			memcpy(out, found->object->body.bytes, size);
		}
		return 0;
	} });
}

// From any thread. The waiting thread wakes with NSURLErrorCancelled.
extern "C" void rg_web_cancel(uint64_t id) noexcept {
	@autoreleasepool {
		if (const auto found = rg::handles<Get>().get(id)) {
			[found->object->task cancel];
		}
	}
}
