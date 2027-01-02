#include "door.h"

#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <unistd.h>

@interface RgEvent : NSObject {
@public
    RgHead head;
    NSData *body;
}
@end
@implementation RgEvent
@end

static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static NSMutableArray<RgEvent *> *g_inbox;
static NSData *g_body; // of what the last call gave
static int g_pipe[2] = { -1, -1 };

static NSData *packed(NSArray *strings) {
    NSMutableData *body = [NSMutableData new];
    for (id s in strings) {
        NSData *d = [s isKindOfClass:NSString.class] ? [s dataUsingEncoding:NSUTF8StringEncoding allowLossyConversion:YES] : s;
        uint32_t n = (uint32_t)d.length;
        [body appendBytes:&n length:4];
        [body appendData:d];
    }
    return body;
}

uint64_t rg_give(NSArray *strings) {
    g_body = packed(strings);
    return g_body.length;
}

void rg_push(RgHead head, NSArray *strings) {
    RgEvent *e = [RgEvent new];
    NSData *body = packed(strings);
    head.len = body.length;
    e->head = head;
    e->body = body;
    pthread_mutex_lock(&g_lock);
    if (!g_inbox) g_inbox = [NSMutableArray new];
    [g_inbox addObject:e];
    bool first = g_inbox.count == 1;
    pthread_mutex_unlock(&g_lock);
    if (first && g_pipe[1] >= 0) (void)!write(g_pipe[1], "!", 1);
}

int32_t rg_mac_next(RgHead *out) { @autoreleasepool {
    for (;;) {
        pthread_mutex_lock(&g_lock);
        RgEvent *e = g_inbox.firstObject;
        if (e) [g_inbox removeObjectAtIndex:0];
        pthread_mutex_unlock(&g_lock);
        if (e) {
            *out = e->head;
            g_body = e->body;
            return 1;
        }
        char sink[64];
        while (g_pipe[0] >= 0 && read(g_pipe[0], sink, sizeof sink) > 0) {}
        // One may have come between the look and the read, and then its byte is gone.
        pthread_mutex_lock(&g_lock);
        bool more = g_inbox.count > 0;
        pthread_mutex_unlock(&g_lock);
        if (!more) return 0;
    }
}}

void rg_mac_body(uint8_t *out, size_t len) { @autoreleasepool {
    if (len == g_body.length) memcpy(out, g_body.bytes, len);
    g_body = nil;
}}

NSArray<NSData *> *rg_unpack(const uint8_t *data, size_t len) {
    NSMutableArray *all = [NSMutableArray new];
    for (size_t i = 0; i + 4 <= len;) {
        uint32_t n;
        memcpy(&n, data + i, 4);
        i += 4;
        if (n > len - i) break;
        [all addObject:[NSData dataWithBytes:data + i length:n]];
        i += n;
    }
    return all;
}

NSString *rg_string(const uint8_t *data, size_t len) {
    return [[NSString alloc] initWithBytes:data length:len encoding:NSUTF8StringEncoding] ?: @"";
}

NSString *rg_text(NSArray<NSData *> *all, NSUInteger i) {
    return i < all.count ? rg_string(all[i].bytes, all[i].length) : @"";
}

NSData *rg_data(NSArray<NSData *> *all, NSUInteger i) { return i < all.count ? all[i] : nil; }

// The end of the pipe to read from, or -errno.
int32_t rg_mac_open(void) { @autoreleasepool {
    if (g_pipe[0] >= 0) return g_pipe[0];
    if (pipe(g_pipe) != 0) return -errno;
    for (int i = 0; i < 2; i++) {
        fcntl(g_pipe[i], F_SETFL, O_NONBLOCK);
        fcntl(g_pipe[i], F_SETFD, FD_CLOEXEC);
    }
    rg_open_app();
    rg_watch_system();
    rg_watch_fingers();
    rg_watch_notes();
    return g_pipe[0];
}}
