// The hidden page that carries the connection of a proxy of the type "Web". It comes from whoever runs the proxy, so it gets
// one address and nothing else: no other server, no storage, no window, no question to the person. After the "restricted"
// parts of lib_webview/webview/platform/mac/webview_mac.mm of the original. Nothing here asks Blood: the answer is no.
#include "web.h"

@interface RgLocked : RgPage {
@public
    NSURL *address;
}
@end
@implementation RgLocked
- (void)webView:(WKWebView *)v decidePolicyForNavigationAction:(WKNavigationAction *)n decisionHandler:(void (^)(WKNavigationActionPolicy))done {
    bool fine = n.targetFrame.isMainFrame && !n.shouldPerformDownload && [n.request.URL.absoluteString isEqualToString:address.absoluteString];
    done(fine ? WKNavigationActionPolicyAllow : WKNavigationActionPolicyCancel);
}
- (void)webView:(WKWebView *)v decidePolicyForNavigationResponse:(WKNavigationResponse *)r decisionHandler:(void (^)(WKNavigationResponsePolicy))done {
    NSString *mime = r.response.MIMEType;
    bool fine = r.forMainFrame && r.canShowMIMEType && mime && [mime caseInsensitiveCompare:@"text/html"] == NSOrderedSame;
    done(fine ? WKNavigationResponsePolicyAllow : WKNavigationResponsePolicyCancel);
}
// Without this method WebKit would load the page again by itself.
- (void)webViewWebContentProcessDidTerminate:(WKWebView *)v { [self failed:nil]; }
- (WKWebView *)webView:(WKWebView *)v createWebViewWithConfiguration:(WKWebViewConfiguration *)c forNavigationAction:(WKNavigationAction *)n windowFeatures:(WKWindowFeatures *)f { return nil; }
- (void)webView:(WKWebView *)v runOpenPanelWithParameters:(WKOpenPanelParameters *)p initiatedByFrame:(WKFrameInfo *)f completionHandler:(void (^)(NSArray<NSURL *> *))done { done(nil); }
- (void)webView:(WKWebView *)v runJavaScriptAlertPanelWithMessage:(NSString *)m initiatedByFrame:(WKFrameInfo *)f completionHandler:(void (^)(void))done { done(); }
- (void)webView:(WKWebView *)v runJavaScriptConfirmPanelWithMessage:(NSString *)m initiatedByFrame:(WKFrameInfo *)f completionHandler:(void (^)(BOOL))done { done(NO); }
- (void)webView:(WKWebView *)v runJavaScriptTextInputPanelWithPrompt:(NSString *)m defaultText:(NSString *)d initiatedByFrame:(WKFrameInfo *)f completionHandler:(void (^)(NSString *))done { done(nil); }
- (void)webView:(WKWebView *)v requestMediaCapturePermissionForOrigin:(WKSecurityOrigin *)o initiatedByFrame:(WKFrameInfo *)f type:(WKMediaCaptureType)t decisionHandler:(void (^)(WKPermissionDecision))done { done(WKPermissionDecisionDeny); }
- (void)webView:(WKWebView *)v requestDeviceOrientationAndMotionPermissionForOrigin:(WKSecurityOrigin *)o initiatedByFrame:(WKFrameInfo *)f decisionHandler:(void (^)(WKPermissionDecision))done { done(WKPermissionDecisionDeny); }
// No password and no certificate of the person. That of the server is checked as always.
- (void)webView:(WKWebView *)v didReceiveAuthenticationChallenge:(NSURLAuthenticationChallenge *)c completionHandler:(void (^)(NSURLSessionAuthChallengeDisposition, NSURLCredential *))done {
    bool server = [c.protectionSpace.authenticationMethod isEqualToString:NSURLAuthenticationMethodServerTrust];
    done(server ? NSURLSessionAuthChallengePerformDefaultHandling : NSURLSessionAuthChallengeCancelAuthenticationChallenge, nil);
}
@end

// Everything is blocked but `host`, by https and wss.
static NSString *rules_for(NSString *host) {
    NSMutableArray *rules = [NSMutableArray new];
    void (^add)(NSString *, NSString *) = ^(NSString *what, NSString *filter) {
        [rules addObject:@{ @"trigger": @{ @"url-filter": filter }, @"action": @{ @"type": what } }];
    };
    add(@"block", @"^https?://");
    add(@"block", @"^wss?://");
    for (NSString *scheme in @[ @"https://", @"wss://" ]) {
        NSString *origin = [NSRegularExpression escapedPatternForString:[scheme stringByAppendingString:host]];
        add(@"ignore-previous-rules", [NSString stringWithFormat:@"^%@/", origin]);
        add(@"ignore-previous-rules", [NSString stringWithFormat:@"^%@:443/", origin]);
    }
    return [[NSString alloc] initWithData:[NSJSONSerialization dataWithJSONObject:rules options:0 error:nil] encoding:NSUTF8StringEncoding];
}

// Strings: address, its host, the script that locks every frame, the script of the caller for the page. 0 the address is none
uint64_t rg_mac_web_locked(const uint8_t *data, size_t len) { @autoreleasepool {
    NSArray<NSData *> *all = rg_unpack(data, len);
    NSURL *url = [NSURL URLWithString:rg_text(all, 0) encodingInvalidCharacters:NO];
    NSString *host = rg_text(all, 1);
    if (![url.scheme isEqualToString:@"https"] || ![url.host isEqualToString:host]) return 0;
    NSURL *folder = [NSURL fileURLWithPath:[NSTemporaryDirectory() stringByAppendingPathComponent:[@"redgram-rules-" stringByAppendingString:NSUUID.UUID.UUIDString]] isDirectory:YES];
    if (![NSFileManager.defaultManager createDirectoryAtURL:folder withIntermediateDirectories:YES attributes:nil error:nil]) return 0;

    WKWebViewConfiguration *c = [WKWebViewConfiguration new];
    c.websiteDataStore = WKWebsiteDataStore.nonPersistentDataStore;
    c.mediaTypesRequiringUserActionForPlayback = WKAudiovisualMediaTypeAll;
    c.allowsAirPlayForMediaPlayback = NO;
    c.defaultWebpagePreferences.lockdownModeEnabled = YES;
    c.preferences.fraudulentWebsiteWarningEnabled = NO;
    c.preferences.inactiveSchedulingPolicy = WKInactiveSchedulingPolicyNone; // It has no window and works all the same.
    // Names that no header has. The script takes the first two away as well.
    for (NSString *key in @[ @"peerConnectionEnabled", @"mediaDevicesEnabled", @"allowsPictureInPictureMediaPlayback" ]) {
        @try { [c.preferences setValue:@NO forKey:key]; } @catch (NSException *e) {}
    }
    rg_add_script(c, kRgInvoke, false);
    rg_add_script(c, rg_text(all, 2), true);
    rg_add_script(c, rg_text(all, 3), false);
    RgLocked *p = [RgLocked new];
    p->address = url;
    uint64_t number = rg_open_page(p, c);
    p->view.inspectable = NO;
    // It goes nowhere before the rules are there. It may be closed by then.
    [[WKContentRuleListStore storeWithURL:folder] compileContentRuleListForIdentifier:@"locked" encodedContentRuleList:rules_for(host)
                                                                    completionHandler:^(WKContentRuleList *rules, NSError *e) { @autoreleasepool {
        [NSFileManager.defaultManager removeItemAtURL:folder error:nil];
        RgPage *still = rg_page(number);
        if (!still) return;
        if (!rules) {
            [still failed:e];
            return;
        }
        [still->view.configuration.userContentController addContentRuleList:rules];
        [still->view loadRequest:[NSURLRequest requestWithURL:url]];
    }}];
    return number;
}}
