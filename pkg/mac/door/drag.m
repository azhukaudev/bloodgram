#include "door.h"

extern void *blood_mac_nswindow(uint64_t host);
extern float blood_ui_ui_scale(uint64_t host); // the zoom of `ui`, not that of the screen

@protocol RgMetal
- (uint64_t)shellHandle; // of UiMetalView, the view that `ui` draws into
@end

static NSView *metal_in(NSWindow *w) {
    for (NSView *v in w.contentView.subviews) if ([v.className isEqualToString:@"UiMetalView"]) return v;
    return nil;
}
NSView *rg_metal(uint64_t host) { return metal_in((__bridge NSWindow *)blood_mac_nswindow(host)); }

// Where a point of the window lies for `ui`.
static NSPoint in_ui(NSWindow *w, uint64_t host, NSPoint p) {
    NSPoint at = [w.contentView convertPoint:p fromView:nil];
    double scale = blood_ui_ui_scale(host);
    return NSMakePoint(at.x / scale, (w.contentView.bounds.size.height - at.y) / scale);
}

// ---- dropped on a window ----

// Lies above the picture of `ui` and lets the mouse through.
@interface RgDrop : NSView {
@public
    uint64_t host;
    NSDragOperation answer;
}
@end
@implementation RgDrop
- (NSView *)hitTest:(NSPoint)p { return nil; }
// a: 1 comes in, 2 moves, 3 leaves, 4 dropped
- (void)tell:(id<NSDraggingInfo>)info phase:(int64_t)phase strings:(NSArray *)strings {
    NSPoint at = in_ui(self.window, host, info.draggingLocation);
    rg_push((RgHead){ .kind = RG_DRAG, .flags = phase == 1 ? rg_kinds(info.draggingPasteboard) : 0, .id = host, .a = phase,
                      .x = at.x, .y = at.y }, strings);
}
- (NSDragOperation)draggingEntered:(id<NSDraggingInfo>)info {
    answer = NSDragOperationCopy;
    [self tell:info phase:1 strings:rg_words(info.draggingPasteboard)];
    return answer;
}
- (NSDragOperation)draggingUpdated:(id<NSDraggingInfo>)info {
    [self tell:info phase:2 strings:nil];
    return answer;
}
- (void)draggingExited:(id<NSDraggingInfo>)info { rg_push((RgHead){ .kind = RG_DRAG, .id = host, .a = 3 }, nil); }
- (BOOL)performDragOperation:(id<NSDraggingInfo>)info {
    if (answer == NSDragOperationNone) return NO;
    [self tell:info phase:4 strings:rg_contents(info.draggingPasteboard)];
    return YES;
}
@end

static RgDrop *drop_of(uint64_t host) {
    for (NSView *v in rg_metal(host).superview.subviews) if ([v isKindOfClass:RgDrop.class]) return (RgDrop *)v;
    return nil;
}

// 1 it takes drops now, -1 there is no such window
int32_t rg_mac_drop_on(uint64_t host) { @autoreleasepool {
    NSView *metal = rg_metal(host);
    if (!metal) return -1;
    if (drop_of(host)) return 1;
    RgDrop *v = [[RgDrop alloc] initWithFrame:metal.frame];
    v->host = host;
    v.autoresizingMask = NSViewWidthSizable | NSViewHeightSizable;
    [v registerForDraggedTypes:rg_types()];
    [metal.superview addSubview:v positioned:NSWindowAbove relativeTo:metal];
    return 1;
}}

// What the pointer shows from the next move on.
void rg_mac_drop_answer(uint64_t host, int32_t take) { @autoreleasepool {
    RgDrop *v = drop_of(host);
    if (v) v->answer = take ? NSDragOperationCopy : NSDragOperationNone;
}}

// ---- dragged out of a window ----

@interface RgSource : NSObject <NSDraggingSource> {
@public
    uint64_t host;
}
@end
@implementation RgSource
- (NSDragOperation)draggingSession:(NSDraggingSession *)s sourceOperationMaskForDraggingContext:(NSDraggingContext)c {
    return NSDragOperationCopy;
}
- (void)draggingSession:(NSDraggingSession *)s endedAtPoint:(NSPoint)p operation:(NSDragOperation)op {
    rg_push((RgHead){ .kind = RG_DRAG_DONE, .id = host, .a = op != NSDragOperationNone }, nil);
    // The drag ate the release that `ui` waits for. It gets one far outside, so that nothing counts as clicked.
    NSWindow *w = rg_metal(host).window;
    if (w) [NSApp postEvent:[NSEvent mouseEventWithType:NSEventTypeLeftMouseUp location:NSMakePoint(-10000, -10000) modifierFlags:0
        timestamp:NSProcessInfo.processInfo.systemUptime windowNumber:w.windowNumber context:nil eventNumber:0 clickCount:1 pressure:0] atStart:NO];
}
@end

// `picture` follows the pointer, at two pixels a point. Without one, files show their icon. 1 it goes, -1 it does not.
int32_t rg_mac_drag(uint64_t host, const uint8_t *data, size_t len, const uint8_t *picture, size_t picture_len) { @autoreleasepool {
    static RgSource *source;
    NSView *metal = rg_metal(host);
    // Without a held button the drag would never end: it waits for the release, and `ui` stands still meanwhile.
    if (!metal || !(NSEvent.pressedMouseButtons & 1)) return -1;
    NSArray<NSPasteboardItem *> *items = rg_items(rg_unpack(data, len));
    if (!items) return -1;
    NSImage *image = picture_len ? [[NSImage alloc] initWithData:[NSData dataWithBytes:picture length:picture_len]] : nil;
    if (image.representations.count) image.size = NSMakeSize(image.representations[0].pixelsWide / 2.0, image.representations[0].pixelsHigh / 2.0);
    NSPoint at = metal.window.mouseLocationOutsideOfEventStream, in_view = [metal convertPoint:at fromView:nil];
    NSMutableArray *dragged = [NSMutableArray new];
    for (NSPasteboardItem *it in items) {
        NSString *file = [it stringForType:NSPasteboardTypeFileURL];
        NSImage *shown = image;
        if (!shown) {
            shown = file ? [NSWorkspace.sharedWorkspace iconForFile:[NSURL URLWithString:file].path]
                         : [NSImage imageWithSystemSymbolName:@"text.quote" accessibilityDescription:nil];
            shown.size = NSMakeSize(32, 32);
        }
        NSDraggingItem *one = [[NSDraggingItem alloc] initWithPasteboardWriter:it];
        [one setDraggingFrame:NSMakeRect(in_view.x - shown.size.width / 2, in_view.y - shown.size.height / 2, shown.size.width, shown.size.height) contents:shown];
        [dragged addObject:one];
    }
    // `ui` takes the presses itself, so there is no event of AppKit to go on with.
    NSEvent *e = [NSEvent mouseEventWithType:NSEventTypeLeftMouseDragged location:at modifierFlags:0
                                   timestamp:NSProcessInfo.processInfo.systemUptime windowNumber:metal.window.windowNumber
                                     context:nil eventNumber:0 clickCount:1 pressure:1];
    source = [RgSource new];
    source->host = host;
    return [metal beginDraggingSessionWithItems:dragged event:e source:source] ? 1 : -1;
}}

// ---- the trackpad ----

static int64_t phase_of(NSEventPhase p) {
    return p & NSEventPhaseBegan ? 1 : p & NSEventPhaseEnded ? 3 : p & NSEventPhaseCancelled ? 4 : p & NSEventPhaseChanged ? 2 : 0;
}

void rg_watch_fingers(void) {
    [NSEvent addLocalMonitorForEventsMatchingMask:NSEventMaskMagnify handler:^NSEvent *(NSEvent *e) {
        NSView *metal = metal_in(e.window);
        int64_t phase = phase_of(e.phase);
        if (!phase || ![metal respondsToSelector:@selector(shellHandle)]) return e;
        uint64_t host = [(id<RgMetal>)metal shellHandle];
        NSPoint at = in_ui(e.window, host, e.locationInWindow);
        rg_push((RgHead){ .kind = RG_PINCH, .id = host, .a = phase, .b = llround(e.magnification * 1e6), .x = at.x, .y = at.y }, nil);
        return e;
    }];
}
