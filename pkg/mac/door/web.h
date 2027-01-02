// Pages of the web: web.m has those that a person sees, locked.m the hidden one of a proxy.
#pragma once
#include "door.h"
#import <WebKit/WebKit.h>

// `flags` of an RG_WEB. `id` is the page and `sub` the question, 0 if there is none.
enum { RG_SAID = 1, RG_GO, RG_STARTED, RG_LOADED, RG_FAILED, RG_STATE, RG_DATA, RG_STOP, RG_DIALOG, RG_CAPTURE, RG_FILES, RG_TOUCHED };

@interface RgPage : NSObject <WKScriptMessageHandler, WKNavigationDelegate, WKUIDelegate> {
@public
    uint64_t number;
    WKWebView *view;
}
- (void)tell:(uint32_t)what sub:(uint64_t)sub a:(int64_t)a b:(int64_t)b strings:(NSArray *)strings;
- (void)failed:(NSError *)e;
- (void)end; // The view closes.
@end

extern NSString *const kRgInvoke; // window.external.invoke(text)
uint64_t rg_next_number(void);
uint64_t rg_open_page(RgPage *p, WKWebViewConfiguration *c); // Gives it its view and its number.
RgPage *rg_page(uint64_t number);
void rg_add_script(WKWebViewConfiguration *c, NSString *source, bool all_frames);
