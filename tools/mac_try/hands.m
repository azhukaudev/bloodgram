// What a person would do. Nothing here moves the real pointer, takes the keyboard or comes to the front.
#import <AVFoundation/AVFoundation.h>
#import <AppKit/AppKit.h>
#import <IOKit/pwr_mgt/IOPMLib.h>
#import <LocalAuthentication/LocalAuthentication.h>
#import <MediaPlayer/MediaPlayer.h>
#import <Network/Network.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#import <UserNotifications/UserNotifications.h>
#import <WebKit/WebKit.h>
#import <QuartzCore/QuartzCore.h>
#include <dlfcn.h>
#include "../../pkg/mac/door/flow.h"
#import <objc/runtime.h>

extern void *blood_mac_nswindow(uint64_t host); // of `ui`
extern NSStatusItem *rg_tray_item(void);        // of `mac`
extern WKWebView *rg_web_view(uint64_t web);
extern int rg_network_words;
extern void rg_network(void);

static int g_sight; // `occlusionState` is the one of macOS
static NSUInteger g_held; // the buttons that the program believes are down

static NSWindow *window(uint64_t host) { return (__bridge NSWindow *)blood_mac_nswindow(host); }
static NSString *string(const uint8_t *data, size_t len) { return [[NSString alloc] initWithBytes:data length:len encoding:NSUTF8StringEncoding]; }
static NSPoint in_window(uint64_t host, double x, double y) { return NSMakePoint(x, window(host).contentView.bounds.size.height - y); }
static void swap(Class c, SEL a, SEL b) {
    Method x = class_getInstanceMethod(c, a), y = class_getInstanceMethod(c, b);
    if (!x || !y) abort(); // Going on would do the real thing.
    method_exchangeImplementations(x, y);
}

static int g_activated, g_fronted, g_bounced;
@implementation NSApplication (RgHands)
- (void)rg_activate:(BOOL)x { g_activated++; }
- (NSInteger)rg_attention:(NSRequestUserAttentionType)t { return ++g_bounced; }
- (void)rg_calm:(NSInteger)what { if (what == g_bounced) g_bounced = -g_bounced; }
- (void)rg_send:(NSEvent *)e {
    // No window here is the key window, and AppKit gives keys to that one only.
    if ((e.type == NSEventTypeKeyDown || e.type == NSEventTypeKeyUp) && !NSApp.keyWindow) [e.window sendEvent:e];
    else [self rg_send:e];
}
@end
@implementation NSWindow (RgHands)
- (void)rg_front:(id)x {
    g_fronted++;
    [self setFrameOrigin:NSMakePoint(20, 20)];
    [self orderBack:nil];
}
- (BOOL)rg_no { return NO; }
- (BOOL)rg_yes { return YES; }
// Our windows lie behind all others, and WebKit lets a covered page wait.
- (NSWindowOcclusionState)rg_seen { return g_sight ? [self rg_seen] : NSWindowOcclusionStateVisible; }
@end
@implementation NSEvent (RgHands)
+ (NSUInteger)rg_held { return g_held; }
@end
@implementation NSObject (RgHands)
- (NSDragOperation)rg_nowhere:(id)s to:(NSInteger)c { return NSDragOperationNone; }
@end

// WebKit lets macOS ask the person for the camera before it asks us. That question must not come to the screen: here macOS
// has said yes already, and our own answer is always no.
@implementation AVCaptureDevice (RgHands)
+ (AVAuthorizationStatus)rg_allowed:(AVMediaType)t { return AVAuthorizationStatusAuthorized; }
+ (void)rg_ask:(AVMediaType)t then:(void (^)(BOOL))done { done(YES); }
@end
// The question for a finger or a password must not come to the screen either. Here the person says yes, then tries too often,
// then says no.
static NSString *g_reason;
@implementation LAContext (RgHands)
- (void)rg_evaluate:(LAPolicy)p localizedReason:(NSString *)why reply:(void (^)(BOOL, NSError *))done {
    static int n;
    g_reason = why;
    int now = n++;
    dispatch_async(dispatch_get_global_queue(0, 0), ^{
        done(now == 0, now == 0 ? nil : [NSError errorWithDomain:LAErrorDomain code:now == 1 ? LAErrorBiometryLockout : LAErrorUserCancel userInfo:nil]);
    });
}
@end
// Addresses for other programs open nothing here.
static NSString *g_opened, *g_program, *g_usual;
@implementation NSWorkspace (RgHands)
- (void)rg_open:(NSArray<NSURL *> *)urls with:(NSURL *)program how:(NSWorkspaceOpenConfiguration *)c then:(void (^)(NSRunningApplication *, NSError *))done {
    g_opened = [NSString stringWithFormat:@"%@ in %@", urls.firstObject.absoluteString, program ? @"a program" : @"nothing"];
    g_program = program.path;
}
// The programs that the user has for their files stay.
- (void)rg_usual:(NSURL *)program for:(UTType *)t then:(void (^)(NSError *))done { g_usual = [NSString stringWithFormat:@"%@ for %@", program.path, t.identifier]; }
@end

// The panel where a program is chosen. `g_asked`: how often it asked which rows are grey.
static int g_asked;
static NSURL *g_url;
@implementation NSObject (RgPanel)
- (BOOL)rg_panel:(id)sender may:(NSURL *)u { g_asked++; return [self rg_panel:sender may:u]; }
@end
@implementation NSOpenPanel (RgHands)
- (NSArray<NSURL *> *)rg_urls { return g_url ? @[ g_url ] : @[]; }
@end
static NSSavePanel *sheet(uint64_t host) { NSWindow *s = window(host).attachedSheet; return [s isKindOfClass:NSSavePanel.class] ? (NSSavePanel *)s : nil; }
static id part(NSView *v, Class c) {
    if ([v isKindOfClass:c]) return v;
    for (NSView *x in v.subviews) { id in = part(x, c); if (in) return in; }
    return nil;
}
// what: 0 which rows it lets a person choose, 1 all programs from now on, 2 this one is chosen, 3 "always", 4 Open or Save, 5 Cancel,
// 6 what a panel for saving begins with.
// Returns 0 if there is no panel.
int32_t rg_hand_panel(uint64_t host, int32_t what, const uint8_t *path, size_t len) { @autoreleasepool {
    NSSavePanel *p = sheet(host);
    if (!p) return 0;
    NSString *s = string(path, len);
    if (what == 0) {
        int before = g_asked;
        NSMutableString *all = [NSMutableString new];
        for (NSString *x in [s componentsSeparatedByString:@"|"]) [all appendString:[p.delegate panel:p shouldEnableURL:[NSURL fileURLWithPath:x]] ? @"1" : @"0"];
        g_asked = before;
        g_opened = all;
    }
    if (what == 1) {
        NSPopUpButton *b = part(p.accessoryView, NSPopUpButton.class);
        [b selectItemAtIndex:1];
        [b sendAction:b.action to:b.target];
    }
    if (what == 2) {
        g_url = [NSURL fileURLWithPath:s];
        [p.delegate panelSelectionDidChange:p];
    }
    if (what == 3) for (NSView *v in ((NSStackView *)p.accessoryView).arrangedSubviews) if ([v isKindOfClass:NSButton.class]) [(NSButton *)v performClick:nil];
    if (what == 4) [window(host) endSheet:p returnCode:NSModalResponseOK];
    if (what == 5) [p cancel:nil];
    if (what == 6) g_opened = [NSString stringWithFormat:@"%@ in %@", p.nameFieldStringValue, p.directoryURL.path];
    return 1;
}}
static NSString *below(NSView *v) {
    NSMutableArray *all = [NSMutableArray new];
    if (v.hidden) return @"";
    if ([v isKindOfClass:NSPopUpButton.class]) return ((NSPopUpButton *)v).title;
    if ([v isKindOfClass:NSButton.class]) return [NSString stringWithFormat:@"%@%@", ((NSButton *)v).title, ((NSButton *)v).state ? @"*" : @""];
    if ([v isKindOfClass:NSTextField.class]) return ((NSTextField *)v).stringValue;
    if ([v isKindOfClass:NSImageView.class]) return @"!";
    for (NSView *x in v.subviews) { NSString *s = below(x); if (s.length) [all addObject:s]; }
    return [all componentsJoinedByString:@"|"];
}
static void swap_of_class(Class c, SEL a, SEL b) { method_exchangeImplementations(class_getClassMethod(c, a), class_getClassMethod(c, b)); }

void rg_hand_quiet(void) { @autoreleasepool {
    swap_of_class(AVCaptureDevice.class, @selector(authorizationStatusForMediaType:), @selector(rg_allowed:));
    swap_of_class(AVCaptureDevice.class, @selector(requestAccessForMediaType:completionHandler:), @selector(rg_ask:then:));
    swap(NSWorkspace.class, @selector(openURLs:withApplicationAtURL:configuration:completionHandler:), @selector(rg_open:with:how:then:));
    swap(NSWorkspace.class, @selector(setDefaultApplicationAtURL:toOpenContentType:completionHandler:), @selector(rg_usual:for:then:));
    swap(NSClassFromString(@"RgChooser"), @selector(panel:shouldEnableURL:), @selector(rg_panel:may:));
    swap(NSOpenPanel.class, @selector(URLs), @selector(rg_urls));
    swap(LAContext.class, @selector(evaluatePolicy:localizedReason:reply:), @selector(rg_evaluate:localizedReason:reply:));
    swap(NSWindow.class, @selector(occlusionState), @selector(rg_seen));
    // Whatever hangs, the program is gone within a minute.
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 50 * NSEC_PER_SEC), dispatch_get_global_queue(0, 0), ^{
        fprintf(stderr, "FAIL still there after 50 s\n");
        _exit(4);
    });
    // If it comes to the front all the same, the user gets the keyboard back at once.
    [NSNotificationCenter.defaultCenter addObserverForName:NSApplicationDidBecomeActiveNotification object:nil queue:nil usingBlock:^(NSNotification *n) {
        fprintf(stderr, "FAIL the program came to the front and ends\n");
        _exit(3);
    }];
    swap(NSApplication.class, @selector(activateIgnoringOtherApps:), @selector(rg_activate:));
    swap(NSApplication.class, @selector(requestUserAttention:), @selector(rg_attention:));
    swap(NSApplication.class, @selector(cancelUserAttentionRequest:), @selector(rg_calm:));
    swap(NSApplication.class, @selector(sendEvent:), @selector(rg_send:));
    swap_of_class(NSEvent.class, @selector(pressedMouseButtons), @selector(rg_held));
    // Nothing that is dragged out may land in a program of the user.
    swap(NSClassFromString(@"RgSource"), @selector(draggingSession:sourceOperationMaskForDraggingContext:), @selector(rg_nowhere:to:));
    swap(NSWindow.class, @selector(canBecomeKeyWindow), @selector(rg_no));
    swap(NSWindow.class, @selector(makeKeyAndOrderFront:), @selector(rg_front:));
}}

void rg_hand_key(uint64_t host, const uint8_t *key, size_t len, int32_t code, uint64_t mods) { @autoreleasepool {
    NSString *s = string(key, len);
    for (int up = 0; up < 2; up++) {
        [NSApp postEvent:[NSEvent keyEventWithType:up ? NSEventTypeKeyUp : NSEventTypeKeyDown location:NSZeroPoint modifierFlags:mods
                                         timestamp:NSProcessInfo.processInfo.systemUptime windowNumber:window(host).windowNumber context:nil
                                        characters:s charactersIgnoringModifiers:s isARepeat:NO keyCode:(unsigned short)code] atStart:NO];
    }
}}

// One half of a click, after `ms`, also in the middle of a drag.
void rg_hand_press(uint64_t host, double x, double y, int32_t up, int32_t ms) { @autoreleasepool {
    if (!up) g_held = 1;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, ms * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{
        if (up) g_held = 0;
        [NSApp postEvent:[NSEvent mouseEventWithType:up ? NSEventTypeLeftMouseUp : NSEventTypeLeftMouseDown location:in_window(host, x, y) modifierFlags:0
                                           timestamp:NSProcessInfo.processInfo.systemUptime windowNumber:window(host).windowNumber context:nil
                                         eventNumber:0 clickCount:1 pressure:1] atStart:NO];
    });
}}

// ---- a pull at the edge of a window ----

static NSWindow *g_pulled;
static int g_steps, g_drawn, g_late;
static NSString *g_pull;
@implementation CAMetalLayer (RgHands)
- (id<CAMetalDrawable>)rg_next {
    if (g_pulled.inLiveResize && ((NSView *)self.delegate).window == g_pulled) g_drawn++;
    return [self rg_next];
}
@end
// Takes the lower right corner 200 points out and back, in a second. kind 1: moves a little, holds still, and lets go outside of a pull.
void rg_hand_pull(uint64_t host, int32_t kind) { @autoreleasepool {
    static bool watches;
    if (!watches) {
        watches = true;
        swap(CAMetalLayer.class, @selector(nextDrawable), @selector(rg_next));
        // Behind the one of `mac`: the program has had its turn, and this size is on the screen when macOS goes on.
        [NSNotificationCenter.defaultCenter addObserverForName:NSWindowDidResizeNotification object:nil queue:nil usingBlock:^(NSNotification *n) {
            static int before;
            if (n.object != g_pulled || !g_pulled.inLiveResize) return;
            if (!g_steps) before = 0;
            g_steps++;
            if (g_drawn == before) g_late++;
            before = g_drawn;
        }];
    }
    NSWindow *w = g_pulled = window(host);
    g_steps = g_drawn = g_late = 0;
    NSPoint start = NSMakePoint(NSMaxX(w.frame) - 2, NSMinY(w.frame) + 2);
    void (^hand)(NSEventType, double) = ^(NSEventType t, double d) {
        [NSApp postEvent:[NSEvent mouseEventWithType:t location:[w convertPointFromScreen:NSMakePoint(start.x + d, start.y - d / 2)] modifierFlags:0
                                           timestamp:NSProcessInfo.processInfo.systemUptime windowNumber:w.windowNumber context:nil
                                         eventNumber:0 clickCount:1 pressure:1] atStart:NO];
    };
    hand(NSEventTypeLeftMouseDown, 0);
    __block int i = 0;
    [NSRunLoop.mainRunLoop addTimer:[NSTimer timerWithTimeInterval:1.0 / 60 repeats:YES block:^(NSTimer *t) {
        i++;
        double d = kind ? fmin(i, 5) * 2 : (i <= 30 ? i : 60 - i) * 200.0 / 30;
        if (i < 60) { if (!kind || i <= 5) hand(NSEventTypeLeftMouseDragged, d); return; }
        if (i == 60) { hand(NSEventTypeLeftMouseUp, d); return; }
        if (i < 75) return;
        [t invalidate];
        g_pull = [NSString stringWithFormat:@"pull: moved %d, drew each %d, went on %d, over %d, asleep %d", g_steps > (kind ? 2 : 30), g_steps && !g_late,
                                            g_drawn > 25 || !kind, !w.inLiveResize, rg_two.sleeps];
        fprintf(stderr, "     %d sizes, %d pictures\n", g_steps, g_drawn);
    }] forMode:NSRunLoopCommonModes];
}}

// The switch between the stacks alone: exceptions, floating point numbers and pools on both sides. 0 if all is right.
static RgTwo g_test;
static int g_deep, g_caught;
static double deeper(int k, double x) {
    volatile char room[2048];
    room[0] = (char)k;
    if (k) return deeper(k - 1, x * 1.0000001) + room[0] * 0;
    g_deep++;
    rg_two_sleep(&g_test);
    return x;
}
static void nap(void *out) { @autoreleasepool {
    double x = 3.5;
    for (int i = 0; i < 3; i++) {
        NSString *s = [NSString stringWithFormat:@"%f", x];
        x = deeper(100, x);
        @try { [NSException raise:s format:@"%d", i]; } @catch (NSException *e) { g_caught += [e.name isEqualToString:s]; }
    }
    *(double *)out = x;
}}
int32_t rg_hand_two(void) {
    if (!rg_two_open(&g_test)) return 1;
    for (int round = 1; round <= 200; round++) {
        double x = 0, mine = round * 0.5;
        int naps = 0;
        for (bool is_over = rg_two_run(&g_test, nap, &x); !is_over; is_over = rg_two_wake(&g_test)) {
            naps++;
            if (g_test.on_second || !g_test.sleeps) return 2;
            @autoreleasepool { mine += [NSString stringWithFormat:@"%d", naps].length; }
        }
        if (naps != 3 || g_deep != 3 * round || g_caught != 3 * round || mine != round * 0.5 + 3 || fabs(x - 3.5 * pow(1.0000001, 300)) > 1e-9) return 3;
    }
    return 0;
}

// Made-up events of the trackpad know neither window nor place.
static NSWindow *g_under;
static NSPoint g_place;
@implementation NSEvent (RgFingers)
- (bool)rg_made_up { return g_under && self.type == NSEventTypeMagnify; }
- (NSWindow *)rg_window { return self.rg_made_up ? g_under : [self rg_window]; }
- (NSPoint)rg_place { return self.rg_made_up ? g_place : [self rg_place]; }
@end
void rg_hand_pinch(uint64_t host, int32_t phase, double amount, double x, double y) { @autoreleasepool {
    CGEventRef e = CGEventCreate(NULL);
    // The numbers of a pinch are in no header: a gesture, of the kind 8, its amount and its phase.
    CGEventSetType(e, (CGEventType)29);
    CGEventSetIntegerValueField(e, (CGEventField)110, 8);
    CGEventSetDoubleValueField(e, (CGEventField)113, amount);
    CGEventSetIntegerValueField(e, (CGEventField)132, phase == 3 ? 4 : phase);
    NSEvent *n = [NSEvent eventWithCGEvent:e];
    CFRelease(e);
    if (!g_under) {
        swap(NSEvent.class, @selector(window), @selector(rg_window));
        swap(NSEvent.class, @selector(locationInWindow), @selector(rg_place));
    }
    g_under = window(host);
    g_place = in_window(host, x, y);
    [NSApp postEvent:n atStart:NO];
}}

// A drag as AppKit would hand it over, with a pasteboard of its own.
@interface RgInfo : NSObject {
@public
    NSPasteboard *board;
    NSPoint at;
}
@end
@implementation RgInfo
- (NSPasteboard *)draggingPasteboard { return board; }
- (NSPoint)draggingLocation { return at; }
- (NSDragOperation)draggingSourceOperationMask { return NSDragOperationCopy; }
@end
@interface NSView (RgPrivate)
- (NSView *)_hitTest:(NSPoint *)p dragTypes:(NSSet *)t; // how AppKit looks for the view under a drag
@end

// phase: 1 comes in, with `kind` 0 a text, 1 a file, 2 only the word for messages, 3 only a JPEG, 4 a link with a title; 2 moves, 3 leaves, 4 dropped. Returns what the pointer shows or whether it was
// taken, and -1 if AppKit finds no view for it.
int32_t rg_hand_drag(uint64_t host, int32_t phase, const uint8_t *what, size_t len, int32_t kind, double x, double y) { @autoreleasepool {
    static RgInfo *info;
    if (phase == 1) {
        if (info) [info->board releaseGlobally];
        info = [RgInfo new];
        info->board = [NSPasteboard pasteboardWithUniqueName];
        NSString *s = string(what, len);
        NSPasteboardItem *item = [NSPasteboardItem new];
        if (kind == 2) [item setString:s forType:@"com.trolltech.anymime.application--x-td-forward"];
        if (kind == 4) {
            [item setString:s forType:NSPasteboardTypeURL];
            [item setString:@"Example" forType:NSPasteboardTypeString];
        }
        if (kind == 3) {
            NSBitmapImageRep *dot = [[NSBitmapImageRep alloc] initWithBitmapDataPlanes:NULL pixelsWide:1 pixelsHigh:1 bitsPerSample:8 samplesPerPixel:3
                hasAlpha:NO isPlanar:NO colorSpaceName:NSDeviceRGBColorSpace bytesPerRow:0 bitsPerPixel:0];
            [item setData:[dot representationUsingType:NSBitmapImageFileTypeJPEG properties:@{}] forType:@"public.jpeg"];
        }
        [info->board writeObjects:@[ kind == 0 ? (id)s : kind == 1 ? (id)[NSURL fileURLWithPath:s] : item ]];
    }
    NSPoint p = info->at = in_window(host, x, y);
    NSView *over = [window(host).contentView.superview _hitTest:&p dragTypes:[NSSet setWithArray:info->board.types]];
    if (!over) return -1;
    id<NSDraggingInfo> i = (id)info;
    switch (phase) {
        case 1: return (int32_t)[over draggingEntered:i];
        case 2: return (int32_t)[over draggingUpdated:i];
        case 3: [over draggingExited:i]; return 0;
        default: return [over performDragOperation:i];
    }
}}

// Whether the file is on the pasteboard of the drag that ran last.
int32_t rg_hand_drag_board(const uint8_t *path, size_t len) { @autoreleasepool {
    NSArray<NSURL *> *all = [[NSPasteboard pasteboardWithName:NSPasteboardNameDrag] readObjectsForClasses:@[ NSURL.class ] options:nil];
    return all.count == 1 && [all[0].path isEqualToString:string(path, len)];
}}

static NSMenuItem *find(NSMenu *m, NSString *title) {
    for (NSMenuItem *it in m.itemArray) {
        if (!it.submenu && [it.title isEqualToString:title]) return it;
        NSMenuItem *in = it.submenu ? find(it.submenu, title) : nil;
        if (in) return in;
    }
    return nil;
}

// Picks a row of the menu bar by its title. -1 not there, 0 grey, 1 done
int32_t rg_hand_pick(const uint8_t *title, size_t len) { @autoreleasepool {
    NSMenuItem *it = find(NSApp.mainMenu, string(title, len));
    if (!it) return -1;
    [it.menu update];
    if (!it.isEnabled) return 0;
    [it.menu performActionForItemAtIndex:[it.menu indexOfItem:it]];
    return 1;
}}

static NSString *dump(NSMenu *m) {
    NSMutableArray *a = [NSMutableArray new];
    for (NSMenuItem *it in m.itemArray) {
        [a addObject:it.isSeparatorItem ? @"-" : it.submenu ? [NSString stringWithFormat:@"%@[%@]", it.submenu.title, dump(it.submenu)]
            : [NSString stringWithFormat:@"%@%@%@", it.title, it.state ? @"*" : @"", it.image ? @"#" : @""]];
    }
    return [a componentsJoinedByString:@"|"];
}

// The answer of a person to a notification.
@interface RgAnswer : NSObject {
@public
    NSString *action, *words;
    UNNotificationRequest *request;
}
@end
@implementation RgAnswer
- (NSString *)actionIdentifier { return action; }
- (id)notification { return self; }
- (UNNotificationRequest *)request { return request; }
- (BOOL)respondsToSelector:(SEL)s { return s == @selector(userText) ? words != nil : [super respondsToSelector:s]; }
- (NSString *)userText { return words; }
@end
// what: 1 a click, 2 the button `more`, 3 the answer `more`
void rg_hand_note(const uint8_t *id_, size_t id_len, int32_t what, const uint8_t *more, size_t more_len) { @autoreleasepool {
    RgAnswer *r = [RgAnswer new];
    NSString *m = string(more, more_len);
    r->action = what == 1 ? UNNotificationDefaultActionIdentifier : what == 3 ? @"reply" : m;
    r->words = what == 3 ? m : nil;
    r->request = [UNNotificationRequest requestWithIdentifier:string(id_, id_len) content:[UNMutableNotificationContent new] trigger:nil];
    UNUserNotificationCenter *c = UNUserNotificationCenter.currentNotificationCenter;
    dispatch_async(dispatch_get_global_queue(0, 0), ^{ // macOS does not call on the main thread either
        [c.delegate userNotificationCenter:c didReceiveNotificationResponse:(id)r withCompletionHandler:^{}];
    });
}}

// What of ours lies in Notification Centre: ask first, and read with rg_hand_read a little later.
static NSString *g_notes;
void rg_hand_notes(void) { @autoreleasepool {
    UNUserNotificationCenter *c = UNUserNotificationCenter.currentNotificationCenter;
    [c getNotificationCategoriesWithCompletionHandler:^(NSSet<UNNotificationCategory *> *known) {
        [c getDeliveredNotificationsWithCompletionHandler:^(NSArray<UNNotification *> *all) {
            NSMutableArray *out = [NSMutableArray new];
            for (UNNotification *n in all) {
                NSUInteger buttons = 0;
                for (UNNotificationCategory *k in known) if ([k.identifier isEqualToString:n.request.content.categoryIdentifier]) buttons = k.actions.count;
                [out addObject:[NSString stringWithFormat:@"%@ %@: %@, %lu pictures, %lu buttons, sound %d", n.request.identifier, n.request.content.title,
                    n.request.content.body, n.request.content.attachments.count, buttons, n.request.content.sound != nil]];
            }
            [out sortUsingSelector:@selector(compare:)];
            NSString *s = [NSString stringWithFormat:@"%lu there. %@", all.count, [out componentsJoinedByString:@"; "]];
            dispatch_async(dispatch_get_main_queue(), ^{ g_notes = s; });
        }];
    }];
}}

static NSArray<MPRemoteCommand *> *keys(void) {
    MPRemoteCommandCenter *c = MPRemoteCommandCenter.sharedCommandCenter;
    return @[ c.playCommand, c.pauseCommand, c.togglePlayPauseCommand, c.stopCommand, c.nextTrackCommand, c.previousTrackCommand,
              c.skipForwardCommand, c.skipBackwardCommand, c.changePlaybackPositionCommand ];
}
static NSString *playing(void) {
    NSDictionary *i = MPNowPlayingInfoCenter.defaultCenter.nowPlayingInfo;
    NSMutableString *on = [NSMutableString new];
    for (MPRemoteCommand *c in keys()) [on appendString:c.enabled ? @"1" : @"0"];
    NSImage *p = [i[MPMediaItemPropertyArtwork] imageWithSize:CGSizeMake(36, 36)];
    return i ? [NSString stringWithFormat:@"%@ by %@, %@ of %@, rate %@, picture %.0f, keys %@", i[MPMediaItemPropertyTitle], i[MPMediaItemPropertyArtist],
        i[MPNowPlayingInfoPropertyElapsedPlaybackTime], i[MPMediaItemPropertyPlaybackDuration], i[MPNowPlayingInfoPropertyPlaybackRate], p.size.width, on]
        : [@"nothing, keys " stringByAppendingString:on];
}
// What keeps the Mac awake in the name of this program, as macOS knows it.
static NSString *awake(void) {
    CFDictionaryRef all = NULL;
    IOPMCopyAssertionsByProcess(&all);
    NSMutableArray *out = [NSMutableArray new];
    for (NSDictionary *a in ((__bridge NSDictionary *)all)[@(getpid())]) {
        if ([a[@"AssertName"] hasPrefix:@"try"]) [out addObject:[NSString stringWithFormat:@"%@ %@", a[@"AssertType"], a[@"AssertName"]]];
    }
    if (all) CFRelease(all);
    return out.count ? [out componentsJoinedByString:@", "] : @"nothing";
}

static NSString *g_below;
void rg_hand_below(uint64_t host) { @autoreleasepool { NSSavePanel *p = sheet(host); g_below = p ? [NSString stringWithFormat:@"%@ / %@", p.message, below(p.accessoryView)] : nil; }}

// what: 0 the menu bar, 1 the icon: number, size, is it on the screen, rows, 2 the notifications, 3 what plays,
// 4 what keeps the Mac awake, 5 why it asked for a finger. Returns the length; -1 there is no icon.
int64_t rg_hand_read(int32_t what, uint8_t *out, size_t room) { @autoreleasepool {
    NSStatusItem *t = rg_tray_item();
    if (what == 1 && !t) return -1;
    NSString *pull = g_pull;
    if (what == 13) g_pull = nil;
    if (what == 13 && !pull) return -1;
    NSString *s = what == 0 ? dump(NSApp.mainMenu) : what == 13 ? pull : what == 2 ? g_notes ?: @"not read" : what == 3 ? playing() : what == 4 ? awake() : what == 5 ? g_reason : what == 6 ? g_opened ?: @"nothing"
        : what == 7 ? [NSString stringWithFormat:@"activated %d, fronted %d", g_activated, g_fronted]
        : what == 10 ? [NSString stringWithFormat:@"%@, usual %@", g_program, g_usual]
        : what == 11 ? [NSString stringWithFormat:@"asked %d", g_asked]
        : what == 12 ? g_below ?: @"no panel"
        : what == 9 ? [NSString stringWithFormat:@"bounces %d", g_bounced]
        : what == 8 ? [NSString stringWithFormat:@"%d", rg_network_words]
        : [NSString stringWithFormat:@"%@ %.0fx%.0f %s %@", t.button.title, t.button.image.size.width, t.button.image.size.height,
           t.visible && t.button.window ? "shown" : "hidden", dump(t.menu)];
    NSData *d = [s dataUsingEncoding:NSUTF8StringEncoding];
    memcpy(out, d.bytes, MIN(room, d.length));
    return (int64_t)MIN(room, d.length);
}}

int32_t rg_hand_tray_pick(int32_t row) { @autoreleasepool {
    NSMenu *m = rg_tray_item().menu;
    if (!m) return -1;
    [m performActionForItemAtIndex:row];
    return 1;
}}
// A left click, as the item sees it.
void rg_hand_tray_click(void) { @autoreleasepool {
    NSStatusBarButton *b = rg_tray_item().button;
    [NSApp sendAction:b.action to:b.target from:b];
}}

// From now on `occlusionState` says what macOS says.
void rg_hand_sight(void) { g_sight = 1; }
void rg_hand_sight_news(void) { @autoreleasepool {
    [NSNotificationCenter.defaultCenter postNotificationName:NSWindowDidChangeOcclusionStateNotification object:nil];
}}

// A link or a file, as macOS hands it over.
void rg_hand_open(const uint8_t *what, size_t len, int32_t file) { @autoreleasepool {
    NSAppleEventDescriptor *e = [NSAppleEventDescriptor appleEventWithEventClass:file ? kCoreEventClass : kInternetEventClass
        eventID:file ? kAEOpenDocuments : kAEGetURL targetDescriptor:[NSAppleEventDescriptor descriptorWithProcessIdentifier:getpid()]
        returnID:kAutoGenerateReturnID transactionID:kAnyTransactionID];
    NSString *s = string(what, len);
    [e setParamDescriptor:file ? [NSAppleEventDescriptor descriptorWithFileURL:[NSURL fileURLWithPath:s]] : [NSAppleEventDescriptor descriptorWithString:s]
               forKeyword:keyDirectObject];
    [e sendEventWithOptions:NSAppleEventSendNoReply timeout:1 error:nil];
}}
// The Mac ends the program: with the event of the Dock and of the end of a session, or as AppKit does it itself.
void rg_hand_end(int32_t by_event) { @autoreleasepool {
    if (!by_event) { dispatch_async(dispatch_get_main_queue(), ^{ [NSApp terminate:nil]; }); return; }
    NSAppleEventDescriptor *e = [NSAppleEventDescriptor appleEventWithEventClass:kCoreEventClass eventID:kAEQuitApplication
        targetDescriptor:[NSAppleEventDescriptor descriptorWithProcessIdentifier:getpid()] returnID:kAutoGenerateReturnID transactionID:kAnyTransactionID];
    [e setAttributeDescriptor:[NSAppleEventDescriptor descriptorWithEnumCode:kAEReallyLogOut] forKeyword:kAEQuitReason];
    [e sendEventWithOptions:NSAppleEventSendNoReply timeout:1 error:nil];
}}
void rg_hand_sleep(int32_t sleep) { @autoreleasepool {
    [NSWorkspace.sharedWorkspace.notificationCenter postNotificationName:sleep ? NSWorkspaceWillSleepNotification : NSWorkspaceDidWakeNotification object:nil];
}}
// What `nw_path_monitor` calls. The network of the Mac stays as it is.
void rg_hand_network(void) { rg_network(); }
void rg_hand_look(int32_t dark) { @autoreleasepool {
    NSApp.appearance = [NSAppearance appearanceNamed:dark ? NSAppearanceNameDarkAqua : NSAppearanceNameAqua];
}}

// ---- pages ----

void rg_hand_resize(uint64_t host, double w, double h) { @autoreleasepool { [window(host) setContentSize:NSMakeSize(w, h)]; } }

// The page believes that its window has the keyboard. macOS is not told.
void rg_hand_pretend_key(uint64_t host) { @autoreleasepool {
    swap(NSWindow.class, @selector(isKeyWindow), @selector(rg_yes));
    [NSNotificationCenter.defaultCenter postNotificationName:NSWindowDidBecomeKeyNotification object:window(host)];
}}

// Where the page lies, from the top left of the window: 0 left, 1 top, 2 width, 3 height, 4 is it hidden, 5 has it the keyboard
double rg_hand_web(uint64_t web, int32_t what) { @autoreleasepool {
    WKWebView *v = rg_web_view(web);
    NSRect r = v.frame;
    NSResponder *first = v.window.firstResponder;
    switch (what) {
        case 0: return r.origin.x;
        case 1: return v.superview.bounds.size.height - NSMaxY(r);
        case 2: return r.size.width;
        case 3: return r.size.height;
        case 4: return v.isHidden;
        default: return [first isKindOfClass:NSView.class] && [(NSView *)first isDescendantOf:v];
    }
}}

// 0xRRGGBB at a point of the window as macOS shows it, page and all. -1 there is no picture
int32_t rg_hand_colour(uint64_t host, double x, double y) { @autoreleasepool {
    // Gone from the headers, still in the system. ScreenCaptureKit would ask the person for a permission.
    CGImageRef (*shot)(CGRect, uint32_t, CGWindowID, uint32_t) = dlsym(RTLD_DEFAULT, "CGWindowListCreateImage");
    NSWindow *w = window(host);
    CGImageRef i = shot ? shot(CGRectNull, kCGWindowListOptionIncludingWindow, (CGWindowID)w.windowNumber, kCGWindowImageBoundsIgnoreFraming) : NULL;
    if (!i) return -1;
    NSBitmapImageRep *r = [[NSBitmapImageRep alloc] initWithCGImage:i];
    CGImageRelease(i);
    double by = r.pixelsWide / w.frame.size.width, title = w.frame.size.height - w.contentView.frame.size.height;
    NSColor *c = [[r colorAtX:(NSInteger)(x * by) y:(NSInteger)((y + title) * by)] colorUsingColorSpace:NSColorSpace.sRGBColorSpace];
    return c ? (int32_t)lround(c.redComponent * 255) << 16 | (int32_t)lround(c.greenComponent * 255) << 8 | (int32_t)lround(c.blueComponent * 255) : -1;
}}

// The locked page speaks to server.py, which plays every server of the world. No name is looked up.
void rg_hand_through(uint64_t web, int32_t port) { @autoreleasepool {
    nw_endpoint_t e = nw_endpoint_create_host("127.0.0.1", [NSString stringWithFormat:@"%d", port].UTF8String);
    nw_proxy_config_t p = nw_proxy_config_create_http_connect(e, NULL);
    nw_proxy_config_set_failover_allowed(p, false);
    rg_web_view(web).configuration.websiteDataStore.proxyConfigurations = @[ p ];
}}
// Its certificate is made up. on: the page takes it all the same
@implementation NSObject (RgTrust)
- (void)rg_page:(WKWebView *)v challenge:(NSURLAuthenticationChallenge *)c then:(void (^)(NSURLSessionAuthChallengeDisposition, NSURLCredential *))done {
    done(NSURLSessionAuthChallengeUseCredential, [NSURLCredential credentialForTrust:c.protectionSpace.serverTrust]);
}
@end
void rg_hand_trust(int32_t on) { @autoreleasepool {
    static bool now;
    if (now != (on != 0)) swap(NSClassFromString(@"RgLocked"), @selector(webView:didReceiveAuthenticationChallenge:completionHandler:), @selector(rg_page:challenge:then:));
    now = on != 0;
}}
@interface WKWebView (RgPrivate)
- (pid_t)_webProcessIdentifier;
@end
// The process of this one page, as if it had crashed.
void rg_hand_kill(uint64_t web) { @autoreleasepool {
    pid_t p = [rg_web_view(web) _webProcessIdentifier];
    if (p > 1) kill(p, SIGKILL);
}}
// Folders of rules that a locked page left behind.
int32_t rg_hand_leftovers(void) { @autoreleasepool {
    int32_t n = 0;
    for (NSString *f in [NSFileManager.defaultManager contentsOfDirectoryAtPath:NSTemporaryDirectory() error:nil]) n += [f hasPrefix:@"redgram-rules-"];
    return n;
}}

// ---- media keys, sleep ----

@interface MPRemoteCommandEvent (RgPrivate)
- (instancetype)initWithCommand:(MPRemoteCommand *)c mediaRemoteType:(unsigned)t options:(NSDictionary *)o;
@end
@interface MPRemoteCommand (RgPrivate)
- (void)invokeCommandWithEvent:(MPRemoteCommandEvent *)e completion:(void (^)(id))done;
@end
static double g_to;
@implementation MPChangePlaybackPositionCommandEvent (RgHands)
- (NSTimeInterval)rg_to { return g_to; }
@end

// A media key, as macOS hands it to this program alone. `to`: the second, for the last one
void rg_hand_media(int32_t key, double to) { @autoreleasepool {
    MPRemoteCommand *c = keys()[(NSUInteger)key];
    if (key == 8) {
        if (!g_to) swap(MPChangePlaybackPositionCommandEvent.class, @selector(positionTime), @selector(rg_to));
        g_to = to;
    }
    Class e = key == 8 ? MPChangePlaybackPositionCommandEvent.class : MPRemoteCommandEvent.class;
    [c invokeCommandWithEvent:[[e alloc] initWithCommand:c mediaRemoteType:0 options:@{}] completion:^(id x) {}];
}}
