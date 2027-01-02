// Pages of bots and payments, maps and what an article embeds. After lib_webview/webview/platform/mac/webview_mac.mm of
// the original. What a page asks for goes to Blood with a number, and Blood answers with it. A question that is still open
// when the page closes gets a no.
#include "web.h"

extern float blood_ui_ui_scale(uint64_t host);

static NSMutableDictionary<NSNumber *, RgPage *> *g_pages;
static uint64_t g_last;

uint64_t rg_next_number(void) { return ++g_last; }
RgPage *rg_page(uint64_t number) { return g_pages[@(number)]; }

static NSString *or_empty(NSString *s) { return s ?: @""; }

@implementation RgPage
- (void)tell:(uint32_t)what sub:(uint64_t)sub a:(int64_t)a b:(int64_t)b strings:(NSArray *)strings {
    rg_push((RgHead){ .kind = RG_WEB, .flags = what, .id = number, .sub = sub, .a = a, .b = b }, strings);
}
// Only the page itself may speak, not a frame inside it.
- (void)userContentController:(WKUserContentController *)c didReceiveScriptMessage:(WKScriptMessage *)m {
    if (!m.frameInfo.isMainFrame || ![m.body isKindOfClass:NSString.class]) return;
    [self tell:RG_SAID sub:0 a:0 b:0 strings:@[ m.body, or_empty(m.frameInfo.request.URL.absoluteString) ]];
}
- (void)failed:(NSError *)e { [self tell:RG_FAILED sub:0 a:0 b:0 strings:@[ or_empty(e.localizedDescription) ]]; }
- (void)webView:(WKWebView *)v didFinishNavigation:(WKNavigation *)n { [self tell:RG_LOADED sub:0 a:0 b:0 strings:nil]; }
- (void)webView:(WKWebView *)v didFailNavigation:(WKNavigation *)n withError:(NSError *)e { [self failed:e]; }
- (void)webView:(WKWebView *)v didFailProvisionalNavigation:(WKNavigation *)n withError:(NSError *)e { [self failed:e]; }
- (void)end {}
@end

// navigator.clipboard.read() would put a "Paste" button of macOS under the pointer, and a page can lure a click there.
// Cmd+V in a field works all the same.
@protocol RgFeature
@property (readonly, copy) NSString *key;
@end
@interface WKPreferences (Rg)
+ (NSArray<id<RgFeature>> *)_features;
- (void)_setEnabled:(BOOL)on forFeature:(id<RgFeature>)f;
@end
static void no_clipboard(WKPreferences *p) {
    if (![WKPreferences respondsToSelector:@selector(_features)] || ![p respondsToSelector:@selector(_setEnabled:forFeature:)]) return;
    for (id<RgFeature> f in [WKPreferences _features]) {
        if ([f.key isEqualToString:@"DOMPasteAccessRequestsEnabled"]) [p _setEnabled:NO forFeature:f];
    }
}

void rg_add_script(WKWebViewConfiguration *c, NSString *source, bool all_frames) {
    [c.userContentController addUserScript:[[WKUserScript alloc] initWithSource:source
        injectionTime:WKUserScriptInjectionTimeAtDocumentStart forMainFrameOnly:!all_frames]];
}

uint64_t rg_open_page(RgPage *p, WKWebViewConfiguration *c) {
    no_clipboard(c.preferences);
    [c.userContentController addScriptMessageHandler:p name:@"external"];
    p->number = rg_next_number();
    p->view = [[WKWebView alloc] initWithFrame:NSZeroRect configuration:c];
    p->view.navigationDelegate = p;
    p->view.UIDelegate = p;
    if (!g_pages) g_pages = [NSMutableDictionary new];
    g_pages[@(p->number)] = p;
    return p->number;
}

NSString *const kRgInvoke = @"window.external = { invoke: function(s) { window.webkit.messageHandlers.external.postMessage(s); } };";

static NSString *origin_of(WKSecurityOrigin *o) {
    return [NSString stringWithFormat:o.port ? @"%@://%@:%ld" : @"%@://%@", o.protocol, o.host, (long)o.port];
}

@interface RgWeb : RgPage <WKURLSchemeHandler> {
@public
    NSMutableDictionary<NSNumber *, id> *open; // blocks, and WKURLSchemeTasks
    NSMutableSet<NSString *> *allowed;         // "camera", the page and the frame: pages ask again and again
}
@end
@implementation RgWeb
- (uint64_t)keep:(id)question {
    uint64_t n = rg_next_number();
    open[@(n)] = question;
    return n;
}
- (void)end {
    NSDictionary *left = open;
    open = nil;
    for (id q in left.allValues) {
        if (![q conformsToProtocol:@protocol(WKURLSchemeTask)]) ((void (^)(bool, NSArray *))q)(false, nil);
    }
    [view removeObserver:self forKeyPath:@"URL"];
    [view removeObserver:self forKeyPath:@"title"];
}
// a: 1 it wants a window of its own and gets none, but Blood may open the address elsewhere
- (void)webView:(WKWebView *)v decidePolicyForNavigationAction:(WKNavigationAction *)n decisionHandler:(void (^)(WKNavigationActionPolicy))done {
    if (n.shouldPerformDownload) {
        done(WKNavigationActionPolicyCancel);
    } else if (!n.targetFrame) {
        [self tell:RG_GO sub:0 a:1 b:0 strings:@[ or_empty(n.request.URL.absoluteString) ]];
        done(WKNavigationActionPolicyCancel);
    } else if (!n.targetFrame.isMainFrame) {
        done(WKNavigationActionPolicyAllow);
    } else {
        uint64_t q = [self keep:^(bool yes, NSArray *more) { done(yes ? WKNavigationActionPolicyAllow : WKNavigationActionPolicyCancel); }];
        [self tell:RG_GO sub:q a:0 b:0 strings:@[ or_empty(n.request.URL.absoluteString) ]];
    }
}
- (WKWebView *)webView:(WKWebView *)v createWebViewWithConfiguration:(WKWebViewConfiguration *)c forNavigationAction:(WKNavigationAction *)n windowFeatures:(WKWindowFeatures *)f {
    [self tell:RG_GO sub:0 a:1 b:0 strings:@[ or_empty(n.request.URL.absoluteString) ]];
    return nil;
}
- (void)webView:(WKWebView *)v didStartProvisionalNavigation:(WKNavigation *)n { [self tell:RG_STARTED sub:0 a:0 b:0 strings:nil]; }
// One that another replaces has not failed.
- (void)failed:(NSError *)e { if (e.code != NSURLErrorCancelled || ![e.domain isEqualToString:NSURLErrorDomain]) [super failed:e]; }
- (void)observeValueForKeyPath:(NSString *)p ofObject:(id)o change:(NSDictionary *)c context:(void *)x {
    [self tell:RG_STATE sub:0 a:view.canGoBack b:view.canGoForward strings:@[ or_empty(view.URL.absoluteString), or_empty(view.title) ]];
}
// a: 1 only a text, 2 yes or no, 3 a line to write
- (void)webView:(WKWebView *)v runJavaScriptAlertPanelWithMessage:(NSString *)m initiatedByFrame:(WKFrameInfo *)f completionHandler:(void (^)(void))done {
    [self tell:RG_DIALOG sub:[self keep:^(bool yes, NSArray *more) { done(); }] a:1 b:0 strings:@[ m, @"" ]];
}
- (void)webView:(WKWebView *)v runJavaScriptConfirmPanelWithMessage:(NSString *)m initiatedByFrame:(WKFrameInfo *)f completionHandler:(void (^)(BOOL))done {
    [self tell:RG_DIALOG sub:[self keep:^(bool yes, NSArray *more) { done(yes); }] a:2 b:0 strings:@[ m, @"" ]];
}
- (void)webView:(WKWebView *)v runJavaScriptTextInputPanelWithPrompt:(NSString *)m defaultText:(NSString *)d initiatedByFrame:(WKFrameInfo *)f completionHandler:(void (^)(NSString *))done {
    [self tell:RG_DIALOG sub:[self keep:^(bool yes, NSArray *more) { done(yes ? or_empty(more.firstObject) : nil); }] a:3 b:0 strings:@[ m, or_empty(d) ]];
}
// a: several at once. b: folders too
- (void)webView:(WKWebView *)v runOpenPanelWithParameters:(WKOpenPanelParameters *)p initiatedByFrame:(WKFrameInfo *)f completionHandler:(void (^)(NSArray<NSURL *> *))done {
    [self tell:RG_FILES sub:[self keep:^(bool yes, NSArray *more) {
        NSMutableArray *urls = [NSMutableArray new];
        for (NSString *path in more) if (path.length) [urls addObject:[NSURL fileURLWithPath:path]];
        done(yes && urls.count ? urls : nil);
    }] a:p.allowsMultipleSelection b:p.allowsDirectories strings:nil];
}
// a: 1 camera, 2 microphone, 3 both
- (void)webView:(WKWebView *)v requestMediaCapturePermissionForOrigin:(WKSecurityOrigin *)o initiatedByFrame:(WKFrameInfo *)f type:(WKMediaCaptureType)t decisionHandler:(void (^)(WKPermissionDecision))done {
    int64_t what = t == WKMediaCaptureTypeCamera ? 1 : t == WKMediaCaptureTypeMicrophone ? 2 : 3;
    // A yes holds until the page closes, for this page and the frame that asks.
    NSString *who = origin_of(o), *both = [NSString stringWithFormat:@"%@ %@", who, origin_of(f.securityOrigin)];
    NSMutableSet *asked = [NSMutableSet new], *all = allowed;
    if (what & 1) [asked addObject:[@"camera " stringByAppendingString:both]];
    if (what & 2) [asked addObject:[@"microphone " stringByAppendingString:both]];
    if ([asked isSubsetOfSet:all]) {
        done(WKPermissionDecisionGrant);
        return;
    }
    [self tell:RG_CAPTURE sub:[self keep:^(bool yes, NSArray *more) {
        if (yes) [all unionSet:asked];
        done(yes ? WKPermissionDecisionGrant : WKPermissionDecisionDeny);
    }] a:what b:0 strings:@[ who ]];
}

// "bytes=100-199" or "bytes=100-". Anything else gets the whole file, which HTTP allows.
static bool range_of(NSString *s, int64_t *from, int64_t *count) {
    long long first, last;
    int at = 0;
    char more;
    const char *c = s.UTF8String;
    if (!c || sscanf(c, "bytes=%lld-%n", &first, &at) != 1 || !at || first < 0) return false;
    if (c[at] && (sscanf(c + at, "%lld%c", &last, &more) != 1 || last < first)) return false;
    *from = first;
    *count = c[at] && last - first < INT64_MAX ? last - first + 1 : -1;
    return true;
}
// a: the first byte wanted. b: how many, -1 to the end, 0 no part was asked for
- (void)webView:(WKWebView *)v startURLSchemeTask:(id<WKURLSchemeTask>)task {
    int64_t from = 0, count = 0;
    range_of([task.request valueForHTTPHeaderField:@"Range"], &from, &count);
    [self tell:RG_DATA sub:[self keep:task] a:from b:count strings:@[ or_empty(task.request.URL.absoluteString) ]];
}
- (void)webView:(WKWebView *)v stopURLSchemeTask:(id<WKURLSchemeTask>)task {
    for (NSNumber *n in [open allKeysForObject:task]) {
        [open removeObjectForKey:n];
        [self tell:RG_STOP sub:n.unsignedLongLongValue a:0 b:0 strings:nil];
    }
}
@end

static RgWeb *web_of(uint64_t number) {
    RgPage *p = rg_page(number);
    return [p isKindOfClass:RgWeb.class] ? (RgWeb *)p : nil;
}

// A page reads the clipboard only after a person did something in it, and Blood decides that.
static void watch_touches(void) {
    static id once;
    if (once) return;
    once = [NSEvent addLocalMonitorForEventsMatchingMask:NSEventMaskLeftMouseDown | NSEventMaskRightMouseDown | NSEventMaskOtherMouseDown | NSEventMaskKeyDown
                                                 handler:^NSEvent *(NSEvent *e) {
        NSView *frame = e.window.contentView.superview;
        id under = e.type == NSEventTypeKeyDown ? e.window.firstResponder : [frame hitTest:[frame convertPoint:e.locationInWindow fromView:nil]];
        if (![under isKindOfClass:NSView.class]) return e;
        for (RgPage *p in g_pages.allValues) {
            if ([under isDescendantOf:p->view]) [p tell:RG_TOUCHED sub:0 a:0 b:0 strings:nil];
        }
        return e;
    }];
}

WKWebView *rg_web_view(uint64_t web) { // for tools/mac_try
    RgPage *p = rg_page(web);
    return p ? p->view : nil;
}

static NSUUID *uuid_of(const uint8_t *data, size_t len) { return len == 16 ? [[NSUUID alloc] initWithUUIDBytes:data] : nil; }

// `store`: 16 bytes that name what is kept for an account, or none: then nothing is kept. flags: 1 a person may inspect it,
// 2 macOS does not compare its addresses with a list of frauds
uint64_t rg_mac_web_open(const uint8_t *store, size_t store_len, const uint8_t *scheme, size_t scheme_len, const uint8_t *script, size_t script_len,
                         uint32_t flags) { @autoreleasepool {
    WKWebViewConfiguration *c = [WKWebViewConfiguration new];
    NSUUID *uuid = uuid_of(store, store_len);
    c.websiteDataStore = uuid ? [WKWebsiteDataStore dataStoreForIdentifier:uuid] : WKWebsiteDataStore.nonPersistentDataStore;
    if (flags & 2) c.preferences.fraudulentWebsiteWarningEnabled = NO;
    RgWeb *w = [RgWeb new];
    w->open = [NSMutableDictionary new];
    w->allowed = [NSMutableSet new];
    NSString *own = rg_string(scheme, scheme_len);
    if (own.length) {
        if ([WKWebView handlesURLScheme:own]) return 0; // WebKit would end the program.
        [c setURLSchemeHandler:w forURLScheme:own];
    }
    rg_add_script(c, kRgInvoke, false);
    if (script_len) rg_add_script(c, rg_string(script, script_len), false);
    rg_open_page(w, c);
    w->view.inspectable = flags & 1;
    // Nothing white before the page has drawn: what `ui` drew below shows through.
    [w->view setValue:@NO forKey:@"drawsBackground"];
    w->view.underPageBackgroundColor = NSColor.clearColor;
    [w->view addObserver:w forKeyPath:@"URL" options:0 context:nil];
    [w->view addObserver:w forKeyPath:@"title" options:0 context:nil];
    watch_touches();
    return w->number;
}}

int32_t rg_mac_web_close(uint64_t web) { @autoreleasepool {
    RgPage *p = rg_page(web);
    if (!p) return -1;
    [g_pages removeObjectForKey:@(web)];
    p->view.navigationDelegate = nil;
    p->view.UIDelegate = nil;
    [p->view stopLoading];
    [p end];
    [p->view.configuration.userContentController removeAllScriptMessageHandlers];
    [p->view removeFromSuperview];
    p->view = nil; // its configuration holds `p`
    return 1;
}}

// -1 there is no such page, or the address is none
int32_t rg_mac_web_go(uint64_t web, const uint8_t *url, size_t len) { @autoreleasepool {
    RgWeb *w = web_of(web);
    NSURL *u = [NSURL URLWithString:rg_string(url, len)];
    if (!w || !u.scheme.length) return -1;
    [w->view loadRequest:[NSURLRequest requestWithURL:u]];
    return 1;
}}

int32_t rg_mac_web_run(uint64_t web, const uint8_t *script, size_t len) { @autoreleasepool {
    RgPage *p = rg_page(web);
    if (!p) return -1;
    [p->view evaluateJavaScript:rg_string(script, len) completionHandler:nil];
    return 1;
}}

// Answers everything but RG_DATA. `more`: the line that was written, or the paths of the files.
void rg_mac_web_answer(uint64_t web, uint64_t question, int32_t yes, const uint8_t *more, size_t len) { @autoreleasepool {
    RgWeb *w = web_of(web);
    void (^q)(bool, NSArray *) = w ? w->open[@(question)] : nil;
    if (!q || [q conformsToProtocol:@protocol(WKURLSchemeTask)]) return;
    [w->open removeObjectForKey:@(question)];
    NSArray<NSData *> *all = rg_unpack(more, len);
    NSMutableArray *strings = [NSMutableArray new];
    for (NSUInteger i = 0; i < all.count; i++) [strings addObject:rg_text(all, i)];
    q(yes != 0, strings);
}}

// Answers RG_DATA with bytes `from`.. of `total`. -1, or bytes that do not lie in it: there is no such thing
void rg_mac_web_data(uint64_t web, uint64_t question, const uint8_t *mime, size_t mime_len, const uint8_t *bytes, size_t len, int64_t from, int64_t total) { @autoreleasepool {
    RgWeb *w = web_of(web);
    id<WKURLSchemeTask> task = w ? w->open[@(question)] : nil;
    if (![task conformsToProtocol:@protocol(WKURLSchemeTask)]) return;
    [w->open removeObjectForKey:@(question)];
    if (total < 0 || from < 0 || from > total || len > (uint64_t)(total - from)) {
        [task didFailWithError:[NSError errorWithDomain:NSURLErrorDomain code:NSURLErrorFileDoesNotExist userInfo:nil]];
        return;
    }
    bool part = from > 0 || (int64_t)len != total;
    NSMutableDictionary *h = [@{ @"Content-Type": rg_string(mime, mime_len), @"Accept-Ranges": @"bytes", @"Cache-Control": @"no-store",
                                 @"Content-Length": @(len).stringValue } mutableCopy];
    if (part) h[@"Content-Range"] = [NSString stringWithFormat:@"bytes %lld-%lld/%lld", from, from + (int64_t)len - 1, total];
    [task didReceiveResponse:[[NSHTTPURLResponse alloc] initWithURL:task.request.URL statusCode:part ? 206 : 200 HTTPVersion:@"HTTP/1.1" headerFields:h]];
    [task didReceiveData:[NSData dataWithBytes:bytes length:len]];
    [task didFinish];
}}

// In points of `ui`, from the top left. The view follows the edges of the window by itself while one drags them.
int32_t rg_mac_web_place(uint64_t web, uint64_t host, double x, double y, double w, double h, double radius, int32_t visible) { @autoreleasepool {
    RgWeb *one = web_of(web);
    NSView *metal = rg_metal(host);
    if (!one || !metal) return -1;
    one->view.hidden = !visible;
    if (!visible) return 1;
    if (one->view.superview != metal.superview) {
        one->view.autoresizingMask = NSViewWidthSizable | NSViewHeightSizable;
        [metal.superview addSubview:one->view positioned:NSWindowAbove relativeTo:metal];
    }
    double s = blood_ui_ui_scale(host);
    NSRect r = NSMakeRect(x * s, metal.superview.bounds.size.height - (y + h) * s, w * s, h * s);
    if (!NSEqualRects(one->view.frame, r)) one->view.frame = r;
    one->view.wantsLayer = YES;
    one->view.layer.cornerRadius = radius * s;
    one->view.layer.masksToBounds = radius > 0;
    return 1;
}}

int32_t rg_mac_web_focus(uint64_t web) { @autoreleasepool {
    RgWeb *w = web_of(web);
    return w && w->view.window && [w->view.window makeFirstResponder:w->view] ? 1 : -1;
}}

// WebKit lets go of the store of a closed page a little later, so this tries for 5 s.
static void forget(NSUUID *u, NSData *name, int left) {
    [WKWebsiteDataStore removeDataStoreForIdentifier:u completionHandler:^(NSError *e) {
        if (e && left) {
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 200 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{ forget(u, name, left - 1); });
            return;
        }
        rg_push((RgHead){ .kind = RG_WEB_FORGOTTEN, .a = e == nil }, @[ name ]);
    }];
}
void rg_mac_web_forget(const uint8_t *store, size_t len) { @autoreleasepool {
    NSUUID *u = uuid_of(store, len);
    if (!u) return;
    // The original found that WebKit crashes when the store was not opened in this run.
    @autoreleasepool { [WKWebViewConfiguration new].websiteDataStore = [WKWebsiteDataStore dataStoreForIdentifier:u]; }
    forget(u, [NSData dataWithBytes:store length:len], 25);
}}
