#include "door.h"
#import <IOKit/pwr_mgt/IOPMLib.h>
#import <Network/Network.h>

extern void *blood_mac_nswindow(uint64_t host); // of `ui`

@interface RgWatch : NSObject
@end

static RgWatch *g_watch;
static int32_t g_dark;

int32_t rg_mac_dark(void) { @autoreleasepool {
    NSString *best = [NSApplication.sharedApplication.effectiveAppearance
        bestMatchFromAppearancesWithNames:@[ NSAppearanceNameAqua, NSAppearanceNameDarkAqua ]];
    return [best isEqualToString:NSAppearanceNameDarkAqua];
}}

@implementation RgWatch
- (void)openLink:(NSAppleEventDescriptor *)e reply:(NSAppleEventDescriptor *)r {
    NSString *link = [e paramDescriptorForKeyword:keyDirectObject].stringValue;
    if (link) rg_push((RgHead){ .kind = RG_OPEN, .a = 1 }, @[ link ]);
}
- (void)openFiles:(NSAppleEventDescriptor *)e reply:(NSAppleEventDescriptor *)r {
    NSAppleEventDescriptor *list = [[e paramDescriptorForKeyword:keyDirectObject] coerceToDescriptorType:typeAEList];
    NSMutableArray *paths = [NSMutableArray new];
    for (NSInteger i = 1; i <= list.numberOfItems; i++) {
        NSString *path = rg_path([list descriptorAtIndex:i].fileURLValue);
        if (path) [paths addObject:path];
    }
    if (paths.count) rg_push((RgHead){ .kind = RG_OPEN, .a = 2 }, paths);
}
// `ui` hears of it and tells nobody. In place of AppKit this shows a window that lies in the Dock, if there is no other.
- (void)reopen:(NSAppleEventDescriptor *)e reply:(NSAppleEventDescriptor *)r {
    NSWindow *low = nil;
    BOOL any = NO;
    for (NSWindow *w in NSApplication.sharedApplication.orderedWindows) {
        if (w.miniaturized) low = low ?: w;
        else if (w.visible && w.canBecomeMainWindow) any = YES;
    }
    if (!any) [low deminiaturize:nil];
    rg_push((RgHead){ .kind = RG_AGAIN, .a = 1 }, nil);
}
- (void)power:(NSNotification *)n {
    NSDictionary *codes = @{
        NSWorkspaceWillSleepNotification: @1, NSWorkspaceDidWakeNotification: @2,
        NSWorkspaceScreensDidSleepNotification: @3, NSWorkspaceScreensDidWakeNotification: @4,
        @"com.apple.screenIsLocked": @5, @"com.apple.screenIsUnlocked": @6,
    };
    rg_push((RgHead){ .kind = RG_POWER, .a = [codes[n.name] intValue] }, nil);
}
- (void)again:(NSNotification *)n { rg_push((RgHead){ .kind = RG_AGAIN }, nil); }
- (void)sight:(NSNotification *)n { rg_push((RgHead){ .kind = RG_SIGHT }, nil); }
- (void)keyboard:(NSNotification *)n { rg_push((RgHead){ .kind = RG_KEYBOARD }, nil); }
- (void)observeValueForKeyPath:(NSString *)path ofObject:(id)o change:(NSDictionary *)c context:(void *)x {
    int32_t dark = rg_mac_dark(); // macOS also tells when nothing changed
    if (dark != g_dark) rg_push((RgHead){ .kind = RG_LOOK, .a = dark }, nil);
    g_dark = dark;
}
@end

static void watch_opens(void) {
    NSAppleEventManager *m = NSAppleEventManager.sharedAppleEventManager;
    [m setEventHandler:g_watch andSelector:@selector(openLink:reply:) forEventClass:kInternetEventClass andEventID:kAEGetURL];
    [m setEventHandler:g_watch andSelector:@selector(openFiles:reply:) forEventClass:kCoreEventClass andEventID:kAEOpenDocuments];
    [m setEventHandler:g_watch andSelector:@selector(reopen:reply:) forEventClass:kCoreEventClass andEventID:kAEReopenApplication];
}

// The first word is what the network is now, not a change.
int rg_network_words;
void rg_network(void) {
    if (rg_network_words++) rg_push((RgHead){ .kind = RG_NETWORK }, nil);
}
// It listens until the program ends, and asks nobody.
static void watch_network(void) {
    static nw_path_monitor_t monitor;
    monitor = nw_path_monitor_create();
    if (!monitor) return;
    nw_path_monitor_set_update_handler(monitor, ^(nw_path_t p) { rg_network(); });
    nw_path_monitor_set_queue(monitor, dispatch_get_main_queue());
    nw_path_monitor_start(monitor);
}

void rg_watch_system(void) {
    g_watch = [RgWatch new];
    watch_opens();
    watch_network();
    // AppKit puts its own handlers in place while it launches, just before it hands over what started the program.
    [NSNotificationCenter.defaultCenter addObserverForName:NSApplicationWillFinishLaunchingNotification object:nil queue:nil
                                               usingBlock:^(NSNotification *n) { watch_opens(); }];
    NSNotificationCenter *w = NSWorkspace.sharedWorkspace.notificationCenter;
    for (NSString *name in @[ NSWorkspaceWillSleepNotification, NSWorkspaceDidWakeNotification,
                              NSWorkspaceScreensDidSleepNotification, NSWorkspaceScreensDidWakeNotification ]) {
        [w addObserver:g_watch selector:@selector(power:) name:name object:nil];
    }
    for (NSString *name in @[ @"com.apple.screenIsLocked", @"com.apple.screenIsUnlocked" ]) {
        [NSDistributedNotificationCenter.defaultCenter addObserver:g_watch selector:@selector(power:) name:name object:nil];
    }
    [NSNotificationCenter.defaultCenter addObserver:g_watch selector:@selector(sight:) name:NSWindowDidChangeOcclusionStateNotification object:nil];
    [NSNotificationCenter.defaultCenter addObserver:g_watch selector:@selector(keyboard:) name:NSTextInputContextKeyboardSelectionDidChangeNotification object:nil];
    g_dark = rg_mac_dark();
    [NSApp addObserver:g_watch forKeyPath:@"effectiveAppearance" options:0 context:nil];
}

// "Reduce motion" of System Settings.
int32_t rg_mac_calm(void) { @autoreleasepool { return NSWorkspace.sharedWorkspace.accessibilityDisplayShouldReduceMotion; } }

// Seconds since the last key or mouse event anywhere in the session.
double rg_mac_idle(void) {
    return CGEventSourceSecondsSinceLastEventType(kCGEventSourceStateCombinedSessionState, kCGAnyInputEventType);
}

// 0 if there is no such window. `activate` takes the keyboard from the program that has it.
int32_t rg_mac_front(uint64_t host, int32_t activate) { @autoreleasepool {
    NSWindow *w = (__bridge NSWindow *)blood_mac_nswindow(host);
    if (!w) return 0;
    if (activate) [NSApplication.sharedApplication activateIgnoringOtherApps:YES]; // as `objc_activateProgram`
    if (w.miniaturized) [w deminiaturize:nil];
    [w makeKeyAndOrderFront:nil];
    return 1;
}}

int32_t rg_mac_full(uint64_t host) { @autoreleasepool {
    NSWindow *w = (__bridge NSWindow *)blood_mac_nswindow(host);
    return w && (w.styleMask & NSWindowStyleMaskFullScreen) != 0;
}}

// A second start of the program finds the first one by a name that both make from the folder.
void rg_mac_hear_calls(const uint8_t *name, size_t len) { @autoreleasepool {
    [NSDistributedNotificationCenter.defaultCenter addObserver:g_watch selector:@selector(again:) name:rg_string(name, len) object:nil
                                            suspensionBehavior:NSNotificationSuspensionBehaviorDeliverImmediately];
}}
void rg_mac_call_running(const uint8_t *name, size_t len) { @autoreleasepool {
    // Since macOS 14 only the program in front can give that place away.
    NSString *own = NSBundle.mainBundle.bundleIdentifier;
    if (own) for (NSRunningApplication *x in [NSRunningApplication runningApplicationsWithBundleIdentifier:own]) {
        if (x.processIdentifier == getpid()) continue;
        if (@available(macOS 14.0, *)) [NSApplication.sharedApplication yieldActivationToApplication:x];
        [x activateWithOptions:NSApplicationActivateAllWindows];
    }
    [NSDistributedNotificationCenter.defaultCenter postNotificationName:rg_string(name, len) object:nil userInfo:nil deliverImmediately:YES];
}}

static NSSavePanel *g_panel; // NSOpenPanel is one too

int32_t rg_hang(uint64_t host, NSSavePanel *panel, void (^done)(NSArray<NSURL *> *urls)) {
    NSWindow *w = (__bridge NSWindow *)blood_mac_nswindow(host);
    if (!w || g_panel) return 0;
    g_panel = panel;
    panel.preventsApplicationTerminationWhenModal = NO;
    // The program closes the windows of an account that is gone, and nobody could answer a panel without its window.
    id closing = [NSNotificationCenter.defaultCenter addObserverForName:NSWindowWillCloseNotification object:w queue:nil
                                                             usingBlock:^(NSNotification *n) { [g_panel cancel:nil]; }];
    [panel beginSheetModalForWindow:w completionHandler:^(NSModalResponse answer) {
        [NSNotificationCenter.defaultCenter removeObserver:closing];
        NSArray *urls = @[];
        if (answer == NSModalResponseOK) {
            if ([g_panel isKindOfClass:NSOpenPanel.class]) urls = ((NSOpenPanel *)g_panel).URLs;
            else if (g_panel.URL) urls = @[ g_panel.URL ];
        }
        g_panel = nil;
        done(urls);
    }];
    return 1;
}

// RG_CHOSEN follows, with no paths if the person changed their mind. 0 as in rg_hang.
static int32_t rg_hang_paths(uint64_t host, NSOpenPanel *panel) {
    return rg_hang(host, panel, ^(NSArray<NSURL *> *urls) {
        NSMutableArray *paths = [NSMutableArray new];
        for (NSURL *u in urls) {
            NSString *path = rg_path(u);
            if (path) [paths addObject:path];
        }
        rg_push((RgHead){ .kind = RG_CHOSEN }, paths);
    });
}

int32_t rg_mac_open_files(uint64_t host, int32_t only_seen) { @autoreleasepool {
    NSOpenPanel *panel = [NSOpenPanel openPanel];
    panel.canChooseFiles = YES;
    panel.canChooseDirectories = NO;
    panel.allowsMultipleSelection = YES;
    if (only_seen) panel.allowedContentTypes = @[UTTypeImage, UTTypeMovie, [UTType typeWithFilenameExtension:@"webm"] ?: UTTypeMovie];
    return rg_hang_paths(host, panel);
}}

// Without the folder `at` the panel begins where it was the last time.
int32_t rg_mac_open_folder(uint64_t host, const uint8_t *at, size_t len) { @autoreleasepool {
    NSOpenPanel *panel = [NSOpenPanel openPanel];
    panel.canChooseFiles = NO;
    panel.canChooseDirectories = YES;
    panel.canCreateDirectories = YES;
    NSString *path = rg_string(at, len);
    BOOL isFolder = NO;
    if ([NSFileManager.defaultManager fileExistsAtPath:path isDirectory:&isFolder] && isFolder) panel.directoryURL = [NSURL fileURLWithPath:path isDirectory:YES];
    return rg_hang_paths(host, panel);
}}

// RG_SAVE_PLACE follows, with no path if the person changed their mind. 0 as in rg_hang.
int32_t rg_mac_save_file(uint64_t host, const uint8_t *folder, size_t folder_len, const uint8_t *name, size_t name_len) { @autoreleasepool {
    NSSavePanel *panel = [NSSavePanel savePanel];
    panel.nameFieldStringValue = rg_string(name, name_len);
    if (folder_len) panel.directoryURL = [NSURL fileURLWithPath:rg_string(folder, folder_len) isDirectory:YES];
    panel.canCreateDirectories = YES;
    panel.showsTagField = NO; // Nobody would put them on the file.
    return rg_hang(host, panel, ^(NSArray<NSURL *> *urls) {
        NSString *path = rg_path(urls.firstObject);
        rg_push((RgHead){ .kind = RG_SAVE_PLACE }, path ? @[ path ] : @[]);
    });
}}

// Whether any of the window is on a screen: 0 also in the Dock, behind others, on another space, with the screen off. -1 if there is none.
int32_t rg_mac_in_sight(uint64_t host) { @autoreleasepool {
    NSWindow *w = (__bridge NSWindow *)blood_mac_nswindow(host);
    return w ? (w.occlusionState & NSWindowOcclusionStateVisible) != 0 : -1;
}}

// The icon in the Dock jumps for `ms`, or until the person comes. Does nothing while the program is the one in front.
void rg_mac_bounce(int32_t ms) { @autoreleasepool {
    NSInteger what = [NSApplication.sharedApplication requestUserAttention:NSCriticalRequest];
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, ms * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{ [NSApp cancelUserAttentionRequest:what]; });
}}

void rg_mac_badge(const uint8_t *label, size_t len) { @autoreleasepool {
    NSApplication.sharedApplication.dockTile.badgeLabel = len ? rg_string(label, len) : nil;
}}

// what: 0 the Mac may sleep, 1 it does not sleep by itself, 2 its screen stays on too
void rg_mac_stay_awake(int32_t what, const uint8_t *why, size_t len) { @autoreleasepool {
    static dispatch_queue_t queue; // It waits for another program, and that must not hold up the window.
    static IOPMAssertionID held = kIOPMNullAssertionID;
    if (!queue) queue = dispatch_queue_create("bloodgram.awake", DISPATCH_QUEUE_SERIAL);
    NSString *reason = rg_string(why, len);
    dispatch_async(queue, ^{
        IOPMAssertionID before = held;
        held = kIOPMNullAssertionID;
        if (what) IOPMAssertionCreateWithName(what == 2 ? kIOPMAssertionTypePreventUserIdleDisplaySleep : kIOPMAssertionTypePreventUserIdleSystemSleep,
                                              kIOPMAssertionLevelOn, (__bridge CFStringRef)reason, &held);
        if (before != kIOPMNullAssertionID) IOPMAssertionRelease(before);
    });
}}
