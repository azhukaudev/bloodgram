// Calls the text input functions of ui's view, as macOS calls them for an input method. A window without a screen has no
// view of its own, so it gets one here.
#import <AppKit/AppKit.h>

@interface NSView (RgShell)
@property (nonatomic, assign) uint64_t shellHandle;
@end

static NSView<NSTextInputClient> *g_view;
static const NSRange NOWHERE = { NSNotFound, 0 };

static NSString *string(const uint8_t *data, size_t len) { return [[NSString alloc] initWithBytes:data length:len encoding:NSUTF8StringEncoding]; }

int32_t rg_type_open(uint64_t host) { @autoreleasepool {
    g_view = [[NSClassFromString(@"UiMetalView") alloc] initWithFrame:NSMakeRect(0, 0, 400, 200)];
    g_view.shellHandle = host;
    return g_view != nil && [g_view respondsToSelector:@selector(insertText:replacementRange:)];
}}
void rg_type_close(void) { g_view = nil; }

// `caret` counts UTF-16 units.
void rg_type_half(const uint8_t *text, size_t len, uint64_t caret) { @autoreleasepool {
    [g_view setMarkedText:string(text, len) selectedRange:NSMakeRange(caret, 0) replacementRange:NOWHERE];
}}
void rg_type_text(const uint8_t *text, size_t len) { @autoreleasepool {
    [g_view insertText:string(text, len) replacementRange:NOWHERE];
}}
void rg_type_stop(void) { @autoreleasepool { [g_view unmarkText]; }}

int32_t rg_type_marked(void) { return g_view.hasMarkedText; }
// Where the window with the candidates goes: x, y, and the start of the selection.
double rg_type_place(int32_t what) { @autoreleasepool {
    NSRect r = [g_view firstRectForCharacterRange:NSMakeRange(0, 0) actualRange:NULL];
    return what == 0 ? r.origin.x : what == 1 ? r.origin.y : (double)g_view.selectedRange.location;
}}
