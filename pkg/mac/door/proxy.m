#include "door.h"
#import <CFNetwork/CFNetwork.h>

// Everything here may be called on any thread, so it does not use rg_give. Rows of strings go to `out`, [u32 length, bytes] each.
// Returns their length; if that is more than `room`, nothing was written.
static int64_t give(NSArray<NSString *> *strings, uint8_t *out, size_t room) {
    NSMutableData *all = [NSMutableData new];
    for (NSString *s in strings) {
        NSData *d = [s dataUsingEncoding:NSUTF8StringEncoding allowLossyConversion:YES];
        uint32_t len = (uint32_t)d.length;
        [all appendBytes:&len length:4];
        [all appendData:d];
    }
    if (all.length <= room) memcpy(out, all.bytes, all.length);
    return (int64_t)all.length;
}
#define K(key) ((__bridge NSString *)key)
static id of_class(id value, Class c) { return [value isKindOfClass:c] ? value : nil; }

// Three strings a row: "http", "https" or "socks" with host and port, "script" with its address, "simple", "except" with an entry.
int64_t rg_mac_proxy_settings(uint8_t *out, size_t room) { @autoreleasepool {
    NSDictionary *all = CFBridgingRelease(CFNetworkCopySystemProxySettings());
    NSMutableArray *rows = [NSMutableArray new];
    for (NSArray *k in @[ @[ @"http", K(kCFNetworkProxiesHTTPEnable), K(kCFNetworkProxiesHTTPProxy), K(kCFNetworkProxiesHTTPPort) ],
                          @[ @"https", K(kCFNetworkProxiesHTTPSEnable), K(kCFNetworkProxiesHTTPSProxy), K(kCFNetworkProxiesHTTPSPort) ],
                          @[ @"socks", K(kCFNetworkProxiesSOCKSEnable), K(kCFNetworkProxiesSOCKSProxy), K(kCFNetworkProxiesSOCKSPort) ] ]) {
        NSString *host = of_class(all[k[2]], NSString.class);
        NSNumber *port = of_class(all[k[3]], NSNumber.class);
        if ([of_class(all[k[1]], NSNumber.class) intValue] && host && port) [rows addObjectsFromArray:@[ k[0], host, @((uint16_t)port.intValue).stringValue ]];
    }
    if ([of_class(all[K(kCFNetworkProxiesProxyAutoConfigEnable)], NSNumber.class) intValue])
        [rows addObjectsFromArray:@[ @"script", of_class(all[K(kCFNetworkProxiesProxyAutoConfigURLString)], NSString.class) ?: @"", @"" ]];
    if ([of_class(all[K(kCFNetworkProxiesExcludeSimpleHostnames)], NSNumber.class) intValue]) [rows addObjectsFromArray:@[ @"simple", @"", @"" ]];
    for (id entry in of_class(all[K(kCFNetworkProxiesExceptionsList)], NSArray.class))
        if (of_class(entry, NSString.class)) [rows addObjectsFromArray:@[ @"except", entry, @"" ]];
    return give(rows, out, room);
}}

@interface RgProxyAnswer : NSObject {
@public
    BOOL done;
    NSArray *list;
}
@end
@implementation RgProxyAnswer
@end

static void answered(void *client, CFArrayRef list, CFErrorRef error) {
    RgProxyAnswer *a = (__bridge RgProxyAnswer *)client;
    a->list = (__bridge NSArray *)list;
    a->done = YES;
}

static void run_script(NSURL *script, NSURL *target, RgProxyAnswer *a) {
    CFStreamClientContext c = { 0, (__bridge void *)a, NULL, NULL, NULL };
    CFRunLoopSourceRef source = CFNetworkExecuteProxyAutoConfigurationURL((__bridge CFURLRef)script, (__bridge CFURLRef)target, answered, &c);
    if (!source) return;
    CFStringRef mode = CFSTR("RgProxyScript");
    CFRunLoopAddSource(CFRunLoopGetCurrent(), source, mode);
    while (!a->done && CFRunLoopRunInMode(mode, 1000, true) != kCFRunLoopRunFinished) {}
    CFRunLoopSourceInvalidate(source);
    CFRelease(source);
}

// macOS runs the script in a program of its own and goes on even if nobody waits any more. A script that never ends must not run
// once more for each connection, so each script has one line, and who waits too long leaves it.
static dispatch_queue_t line_of(NSString *script) {
    static NSMutableDictionary<NSString *, dispatch_queue_t> *lines;
    @synchronized(RgProxyAnswer.class) {
        if (!lines) lines = [NSMutableDictionary new];
        if (!lines[script]) lines[script] = dispatch_queue_create("bloodgram.proxy", dispatch_queue_attr_make_with_qos_class(DISPATCH_QUEUE_SERIAL, QOS_CLASS_UTILITY, 0));
        return lines[script];
    }
}

// Waits for the script, at most `ms`. Five strings: "none", "http" or "socks", host, port, name, password. None: the script failed or named nothing.
// -1: too late, -2: the main thread may not wait.
int64_t rg_mac_proxy_script(const uint8_t *script, size_t script_len, const uint8_t *target, size_t target_len, int64_t ms, uint8_t *out, size_t room) { @autoreleasepool {
    if (NSThread.isMainThread) return -2;
    NSString *address = rg_string(script, script_len);
    NSURL *from = [NSURL URLWithString:address encodingInvalidCharacters:YES], *to = [NSURL URLWithString:rg_string(target, target_len) encodingInvalidCharacters:YES];
    if (!from || !to) return 0;
    RgProxyAnswer *a = [RgProxyAnswer new];
    dispatch_semaphore_t end = dispatch_semaphore_create(0);
    dispatch_block_t job = dispatch_block_create(0, ^{
        run_script(from, to, a);
        dispatch_semaphore_signal(end);
    });
    dispatch_async(line_of(address), job);
    if (dispatch_semaphore_wait(end, dispatch_time(DISPATCH_TIME_NOW, ms * (int64_t)NSEC_PER_MSEC))) {
        dispatch_block_cancel(job); // If it has not begun, it never will.
        return -1;
    }
    for (NSDictionary *p in a->list) {
        NSString *type = p[K(kCFProxyTypeKey)], *kind = nil;
        if ([type isEqualToString:K(kCFProxyTypeNone)]) kind = @"none";
        if ([type isEqualToString:K(kCFProxyTypeSOCKS)]) kind = @"socks";
        if ([type isEqualToString:K(kCFProxyTypeHTTP)] || [type isEqualToString:K(kCFProxyTypeHTTPS)]) kind = @"http";
        if (!kind) continue; // One for files only
        int64_t len = give(@[ kind, p[K(kCFProxyHostNameKey)] ?: @"", @([p[K(kCFProxyPortNumberKey)] unsignedShortValue]).stringValue,
                              p[K(kCFProxyUsernameKey)] ?: @"", p[K(kCFProxyPasswordKey)] ?: @"" ], out, room);
        return len <= (int64_t)room ? len : 0;
    }
    return 0;
}}
