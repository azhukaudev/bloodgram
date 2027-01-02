#include <pthread.h>
#import <AppKit/AppKit.h>
#import <UserNotifications/UserNotifications.h>
#import <WebKit/WebKit.h>
#import <objc/runtime.h>
#include <stdatomic.h>
#include "../../pkg/mac/door/door.h"

extern WKWebView *rg_web_view(uint64_t web);
extern int32_t rg_mac_open(void);
extern void rg_mac_body(uint8_t *out, size_t len);
extern int32_t rg_mac_copy(const uint8_t *name, size_t name_len, const uint8_t *data, size_t len);
extern uint64_t rg_mac_paste(const uint8_t *name, size_t name_len);
extern uint32_t rg_mac_kinds(const uint8_t *name, size_t name_len);
extern uint64_t rg_mac_wrong_words(const uint8_t *data, size_t len);
extern uint64_t rg_mac_suggestions(const uint8_t *data, size_t len);
extern uint64_t rg_mac_likely(const uint8_t *tag, size_t len);
extern uint64_t rg_mac_programs(const uint8_t *path, size_t len);
extern uint64_t rg_mac_resource(const uint8_t *name, size_t len);
extern uint64_t rg_mac_composed(const uint8_t *name, size_t len, uint8_t *out, size_t room);
extern uint64_t rg_mac_web_locked(const uint8_t *data, size_t len);
extern int32_t rg_mac_menus(const uint8_t *data, size_t len);
extern int32_t rg_mac_note(const uint8_t *data, size_t len);
extern void rg_mac_web_data(uint64_t web, uint64_t question, const uint8_t *mime, size_t mime_len, const uint8_t *bytes, size_t len, int64_t from, int64_t total);
extern void rg_mac_web_forget(const uint8_t *store, size_t len);

static NSString *string(const uint8_t *data, size_t len) { return [[NSString alloc] initWithBytes:data length:len encoding:NSUTF8StringEncoding]; }

// What rg_mac_body gives, in memory that ends where it ends. The number of its parts, or -1 if the lengths inside do not fit.
static int64_t parts(uint64_t len) {
    uint8_t *out = malloc(len);
    rg_mac_body(out, len);
    size_t used = 0;
    NSArray<NSData *> *all = rg_unpack(out, len);
    for (NSData *d in all) used += 4 + d.length;
    free(out);
    return used == len ? (int64_t)all.count : -1;
}

// ---- a Notification Centre that shows nothing and answers on other threads, in any order ----

@interface RgFakeCenter : NSObject
@property (weak) id delegate;
@end
@implementation RgFakeCenter {
    NSMutableSet<NSString *> *_shown;
    NSSet *_categories;
}
- (instancetype)init {
    self = [super init];
    _shown = [NSMutableSet new];
    _categories = [NSSet new];
    return self;
}
- (void)soon:(dispatch_block_t)what {
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, arc4random_uniform(300) * NSEC_PER_USEC), dispatch_get_global_queue(QOS_CLASS_DEFAULT, 0), what);
}
- (void)addNotificationRequest:(UNNotificationRequest *)r withCompletionHandler:(void (^)(NSError *))done {
    for (UNNotificationAttachment *a in r.content.attachments) [NSFileManager.defaultManager removeItemAtURL:a.URL error:nil];
    bool bad = [r.content.title isEqualToString:@"refuse"];
    if (!bad) @synchronized (self) { [_shown addObject:r.identifier]; }
    [self soon:^{ done(bad ? [NSError errorWithDomain:@"strange" code:7 userInfo:nil] : nil); }];
}
- (void)removeDeliveredNotificationsWithIdentifiers:(NSArray<NSString *> *)ids {
    @synchronized (self) { for (NSString *id in ids) [_shown removeObject:id]; }
}
- (void)getNotificationCategoriesWithCompletionHandler:(void (^)(NSSet *))done {
    [self soon:^{
        NSSet *now;
        @synchronized (self) { now = self->_categories; }
        done(now);
    }];
}
- (void)setNotificationCategories:(NSSet *)all { @synchronized (self) { _categories = all.copy; } }
- (void)getDeliveredNotificationsWithCompletionHandler:(void (^)(NSArray *))done { [self soon:^{ done(@[]); }]; }
- (bool)shows:(NSString *)id { @synchronized (self) { return [_shown containsObject:id]; } }
@end

static RgFakeCenter *g_center;
static id fake_center(id self, SEL _cmd) { return g_center; }
// Only for the program itself: macOS asks its own bundles too.
static NSString *(*g_real_id)(id, SEL), *(*g_real_path)(id, SEL);
static NSString *fake_id(id self, SEL _cmd) { return self == NSBundle.mainBundle ? @"io.github.bloodgram.lab" : g_real_id(self, _cmd); }
static NSString *fake_path(id self, SEL _cmd) { return self == NSBundle.mainBundle ? @"/strange.app" : g_real_path(self, _cmd); }

int32_t rg_strange_open(void) { @autoreleasepool {
    if (!g_center) {
        g_center = [RgFakeCenter new];
        method_setImplementation(class_getClassMethod(UNUserNotificationCenter.class, @selector(currentNotificationCenter)), (IMP)fake_center);
        g_real_id = (typeof(g_real_id))method_setImplementation(class_getInstanceMethod(NSBundle.class, @selector(bundleIdentifier)), (IMP)fake_id);
        g_real_path = (typeof(g_real_path))method_setImplementation(class_getInstanceMethod(NSBundle.class, @selector(bundlePath)), (IMP)fake_path);
    }
    return rg_mac_open();
}}
int32_t rg_strange_shown(const uint8_t *id, size_t len) { @autoreleasepool { return [g_center shows:string(id, len)]; }}

@interface RgFakeRequest : NSObject
@property NSString *identifier;
@end
@implementation RgFakeRequest
@end
@interface RgFakeNote : NSObject
@property RgFakeRequest *request;
@end
@implementation RgFakeNote
@end
@interface RgFakeResponse : NSObject
@property RgFakeNote *notification;
@property NSString *actionIdentifier;
@end
@implementation RgFakeResponse
@end
@interface RgFakeReply : RgFakeResponse
@property NSString *userText;
@end
@implementation RgFakeReply
@end

// A person answers on a thread of macOS. An empty `action` opens it. 1: macOS was told that we are ready
int32_t rg_strange_answer(const uint8_t *name, size_t name_len, const uint8_t *action, size_t action_len, int32_t typed) { @autoreleasepool {
    RgFakeResponse *r = typed ? [RgFakeReply new] : [RgFakeResponse new];
    r.notification = [RgFakeNote new];
    r.notification.request = [RgFakeRequest new];
    r.notification.request.identifier = string(name, name_len);
    NSString *what = string(action, action_len);
    r.actionIdentifier = typed ? @"reply" : what.length ? what : UNNotificationDefaultActionIdentifier;
    if (typed) ((RgFakeReply *)r).userText = what;
    static _Atomic int32_t ready;
    ready = 0;
    dispatch_semaphore_t end = dispatch_semaphore_create(0);
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_DEFAULT, 0), ^{
        [(id<UNUserNotificationCenterDelegate>)g_center.delegate userNotificationCenter:(id)g_center didReceiveNotificationResponse:(id)r withCompletionHandler:^{ ready = 1; }];
        dispatch_semaphore_signal(end);
    });
    dispatch_semaphore_wait(end, DISPATCH_TIME_FOREVER);
    return ready;
}}

// ---- what other programs copy and drag ----

static NSPasteboard *board_of(const uint8_t *name, size_t len) { return [NSPasteboard pasteboardWithName:string(name, len)]; }

// Bytes as another program puts them there. `more` keeps what lies there already. 0: macOS did not take them
int32_t rg_strange_put(const uint8_t *board, size_t board_len, const uint8_t *type, size_t type_len, const uint8_t *data, size_t len, int32_t more) { @autoreleasepool {
    static NSMutableDictionary<NSString *, NSData *> *all;
    if (!more || !all) all = [NSMutableDictionary new];
    all[string(type, type_len)] = [NSData dataWithBytes:data length:len];
    NSPasteboard *b = board_of(board, board_len);
    [b clearContents];
    NSPasteboardItem *item = [NSPasteboardItem new];
    for (NSString *t in all) if (![item setData:all[t] forType:t]) return 0;
    return [b writeObjects:@[ item ]];
}}
void rg_strange_end(const uint8_t *board, size_t len) { @autoreleasepool { [board_of(board, len) releaseGlobally]; }}

// How many parts a paste has: a kind and its bytes each.
int64_t rg_strange_paste(const uint8_t *board, size_t len) { @autoreleasepool {
    rg_mac_kinds(board, len);
    return parts(rg_mac_paste(board, len));
}}
int32_t rg_strange_copy(const uint8_t *board, size_t board_len, const uint8_t *data, size_t len) { return rg_mac_copy(board, board_len, data, len); }

// `bytes` as a picture of another format. Nothing if macOS cannot.
static NSData *g_picture;
uint64_t rg_strange_tiff(const uint8_t *data, size_t len) { @autoreleasepool {
    g_picture = [NSBitmapImageRep imageRepWithData:[NSData dataWithBytes:data length:len]].TIFFRepresentation;
    return g_picture.length;
}}
void rg_strange_tiff_take(uint8_t *out, size_t len) { memcpy(out, g_picture.bytes, MIN(len, g_picture.length)); }

@interface RgStrangeDrag : NSObject {
@public
    NSPasteboard *board;
}
@end
@implementation RgStrangeDrag
- (NSPasteboard *)draggingPasteboard { return board; }
- (NSPoint)draggingLocation { return NSMakePoint(-1e300, INFINITY); }
@end

// In, over, dropped and out again. The view has no window, as in the moment when one closes.
int32_t rg_strange_drop(const uint8_t *board, size_t len) { @autoreleasepool {
    NSView *v = [[NSClassFromString(@"RgDrop") alloc] initWithFrame:NSZeroRect];
    if (!v) return 0;
    RgStrangeDrag *d = [RgStrangeDrag new];
    d->board = board_of(board, len);
    id<NSDraggingInfo> info = (id)d;
    [v draggingEntered:info];
    [v draggingUpdated:info];
    bool taken = [v performDragOperation:info];
    [v draggingExited:info];
    return taken;
}}

// ---- what opens us ----

// what: 0 a text, 1 a number, 2 nothing, 3 a list of a text, a number and nothing, 4 a file, 5 a file whose address is no address
static NSAppleEventDescriptor *thing(int32_t what, NSData *data) {
    NSAppleEventDescriptor *text = [NSAppleEventDescriptor descriptorWithDescriptorType:typeUTF8Text data:data];
    switch (what) {
        case 0: return text;
        case 1: return [NSAppleEventDescriptor descriptorWithInt32:7];
        case 3: {
            NSAppleEventDescriptor *list = [NSAppleEventDescriptor listDescriptor];
            [list insertDescriptor:text atIndex:0];
            [list insertDescriptor:thing(1, data) atIndex:0];
            [list insertDescriptor:NSAppleEventDescriptor.nullDescriptor atIndex:0];
            [list insertDescriptor:thing(5, data) atIndex:0];
            return list;
        }
        case 4: return [NSAppleEventDescriptor descriptorWithFileURL:[NSURL fileURLWithPath:string(data.bytes, data.length) ?: @"/"]];
        case 5: return [NSAppleEventDescriptor descriptorWithDescriptorType:typeFileURL data:data];
        default: return nil;
    }
}
int32_t rg_strange_opened(int32_t is_file, int32_t what, const uint8_t *data, size_t len) { @autoreleasepool {
    NSAppleEventDescriptor *e = [NSAppleEventDescriptor appleEventWithEventClass:is_file ? kCoreEventClass : kInternetEventClass
        eventID:is_file ? kAEOpenDocuments : kAEGetURL targetDescriptor:[NSAppleEventDescriptor descriptorWithProcessIdentifier:getpid()]
        returnID:kAutoGenerateReturnID transactionID:kAnyTransactionID];
    NSAppleEventDescriptor *object = thing(what, [NSData dataWithBytes:data length:len]);
    if (object) [e setParamDescriptor:object forKeyword:keyDirectObject];
    AppleEvent reply = { typeNull, NULL };
    return [NSAppleEventManager.sharedAppleEventManager dispatchRawAppleEvent:e.aeDesc withRawReply:&reply handlerRefCon:(SRefCon)1];
}}

// ---- many threads at once ----

// Each of `threads` tells `each` things, and nobody waits for them.
void rg_strange_flood(int32_t threads, int32_t each) { @autoreleasepool {
    for (int32_t t = 0; t < threads; t++) {
        [NSThread detachNewThreadWithBlock:^{
            for (int32_t i = 0; i < each; i++) @autoreleasepool {
                rg_push((RgHead){ .kind = RG_NOTE, .a = 2 }, @[ @(t).stringValue, @(i).stringValue ]);
            }
        }];
    }
}}

// ---- pages ----

@interface RgStrangeTask : NSObject <WKURLSchemeTask> {
@public
    NSURLRequest *asked;
    int64_t code, got;
    bool over;
}
@end
@implementation RgStrangeTask
- (NSURLRequest *)request { return asked; }
- (void)didReceiveResponse:(NSURLResponse *)r { code = ((NSHTTPURLResponse *)r).statusCode; }
- (void)didReceiveData:(NSData *)d { got += d.length; }
- (void)didFinish { over = true; }
- (void)didFailWithError:(NSError *)e { code = -1, over = true; }
@end
static RgStrangeTask *g_task;

// The page asks for an address of its own, with this "Range". `mac.next` has the question.
int32_t rg_strange_ask(uint64_t web, const uint8_t *range, size_t len) { @autoreleasepool {
    WKWebView *v = rg_web_view(web);
    if (!v) return 0;
    NSMutableURLRequest *r = [NSMutableURLRequest requestWithURL:[NSURL URLWithString:@"strange://a/b"]];
    if (len) [r setValue:string(range, len) forHTTPHeaderField:@"Range"];
    g_task = [RgStrangeTask new];
    g_task->asked = r;
    [(id<WKURLSchemeHandler>)v.navigationDelegate webView:v startURLSchemeTask:g_task];
    return 1;
}}
void rg_strange_stop(uint64_t web) { @autoreleasepool {
    WKWebView *v = rg_web_view(web);
    [(id<WKURLSchemeHandler>)v.navigationDelegate webView:v stopURLSchemeTask:g_task];
}}
void rg_strange_give(uint64_t web, uint64_t question, const uint8_t *bytes, size_t len, int64_t from, int64_t total) {
    rg_mac_web_data(web, question, NULL, 0, bytes, len, from, total);
}
// what: 0 the code of the answer, -1 it failed; 1 how many bytes came; 2 whether it is over
int64_t rg_strange_task(int32_t what) { return what == 0 ? g_task->code : what == 1 ? g_task->got : g_task->over; }

// The page shows three boxes. Returns what the code of the page got so far: 1 the text was closed, 2 a yes, 4 a line
static _Atomic int32_t g_boxes;
void rg_strange_boxes(uint64_t web) { @autoreleasepool {
    WKWebView *v = rg_web_view(web);
    id<WKUIDelegate> d = v.UIDelegate;
    g_boxes = 0;
    WKFrameInfo *none = nil;
    _Pragma("clang diagnostic push") _Pragma("clang diagnostic ignored \"-Wnonnull\"")
    [d webView:v runJavaScriptAlertPanelWithMessage:@"" initiatedByFrame:none completionHandler:^{ g_boxes |= 1; }];
    [d webView:v runJavaScriptConfirmPanelWithMessage:@"" initiatedByFrame:none completionHandler:^(BOOL yes) { g_boxes |= yes ? 2 : 16; }];
    [d webView:v runJavaScriptTextInputPanelWithPrompt:@"" defaultText:nil initiatedByFrame:none completionHandler:^(NSString *s) { g_boxes |= s ? 4 : 32; }];
    _Pragma("clang diagnostic pop")
}}
int32_t rg_strange_boxes_got(void) { return g_boxes; }

// ---- bytes as they are, in memory that ends where they end ----

static void make_bar(void) {
    if (NSApp.mainMenu) return;
    NSMenu *bar = [NSMenu new];
    for (int i = 0; i < 3; i++) {
        NSMenuItem *top = [NSMenuItem new];
        top.submenu = [NSMenu new];
        [top.submenu addItemWithTitle:@"a" action:i == 1 ? @selector(undo:) : @selector(hide:) keyEquivalent:@""];
        [bar addItem:top];
        if (i == 2) NSApp.windowsMenu = top.submenu;
    }
    NSApp.mainMenu = bar;
}

// Gives the bytes to one of the doors. -1: what came back does not fit together
int64_t rg_strange_raw(int32_t door, const uint8_t *data, size_t len) { @autoreleasepool {
    uint8_t *in = malloc(len);
    if (len) memcpy(in, data, len);
    int64_t out = 0;
    switch (door) {
        case 0: out = parts(rg_mac_wrong_words(in, len)); break;
        case 1: out = parts(rg_mac_suggestions(in, len)); break;
        case 2: out = parts(rg_mac_likely(in, len)); break;
        case 3: out = parts(rg_mac_programs(in, len)); break;
        case 4: out = parts(rg_mac_resource(in, len)); break;
        case 5: {
            uint8_t *room = malloc(3 * len);
            out = rg_mac_composed(in, len, room, 3 * len) <= 3 * len ? 0 : -1;
            free(room);
            break;
        }
        case 6: make_bar(); out = rg_mac_menus(in, len); break;
        case 7: rg_mac_note(in, len); break;
        case 8: out = rg_mac_web_locked(in, len) ? -1 : 0; break; // No such bytes are an address.
        case 9: rg_mac_web_forget(in, len); break;
    }
    free(in);
    return out;
}}

// ---- whether a sanitizer watches ----

static int32_t g_shared, g_here;
static void *count_up(void *arg) {
    // Both have begun, and nothing but this says so: a lock or a queue would put the threads in an order, and then there is no race.
    __atomic_fetch_add(&g_here, 1, __ATOMIC_RELAXED);
    while (__atomic_load_n(&g_here, __ATOMIC_RELAXED) < 2) {}
    for (int k = 0; k < 10000; k++) g_shared++;
    return NULL;
}

// 0 none, 1 reads behind the end, 2 reads what was freed, 3 a sum that does not fit, 4 two threads and one value
int32_t rg_strange_fault(int32_t what, int32_t big) {
    if (!what) return 0;
    if (what == 1 || what == 2) {
        volatile uint8_t *p = calloc(4, 1);
        if (what == 2) free((void *)p);
        int32_t got = p[what == 1 ? big - INT32_MAX + 4 : 0];
        if (what == 1) free((void *)p);
        return got * 0;
    }
    if (what == 3) return (big + 1) * 0;
    pthread_t two[2];
    for (int i = 0; i < 2; i++) if (pthread_create(&two[i], NULL, count_up, NULL)) abort();
    for (int i = 0; i < 2; i++) pthread_join(two[i], NULL);
    return g_shared * 0;
}
