#include "door.h"

// A row is 7 strings: kind, id, title, key, modifiers, flags, picture. Kinds: "row"; "line"; "sub", with rows until
// "end"; "sys", whose id is the selector of a command that `ui` made. Flags: "d" grey, "x" with a mark, "v" Services.
enum { FIELDS = 7 };

@interface RgTarget : NSObject <NSMenuItemValidation>
@end
@implementation RgTarget
- (void)pick:(NSMenuItem *)item {
    rg_push((RgHead){ .kind = RG_MENU, .id = [item.representedObject[0] unsignedLongLongValue] }, nil);
}
- (BOOL)validateMenuItem:(NSMenuItem *)item { return [item.representedObject[1] boolValue]; }
- (void)tray:(id)sender { rg_push((RgHead){ .kind = RG_TRAY }, nil); }
@end

static RgTarget *target(void) {
    static RgTarget *one;
    return one ?: (one = [RgTarget new]);
}

static NSMutableDictionary<NSString *, NSMenuItem *> *g_library; // the rows `ui` made, by selector

static NSEventModifierFlags mods_of(NSString *s) {
    NSEventModifierFlags m = 0;
    if ([s containsString:@"m"]) m |= NSEventModifierFlagCommand;
    if ([s containsString:@"s"]) m |= NSEventModifierFlagShift;
    if ([s containsString:@"a"]) m |= NSEventModifierFlagOption;
    if ([s containsString:@"c"]) m |= NSEventModifierFlagControl;
    return m;
}

// Adds rows until "end" and returns the index after it.
static NSUInteger fill(NSMenu *menu, NSArray<NSData *> *all, NSUInteger i) {
    for (; i + FIELDS <= all.count; i += FIELDS) {
        NSString *kind = rg_text(all, i), *title = rg_text(all, i + 2), *flags = rg_text(all, i + 5);
        if ([kind isEqualToString:@"end"]) return i + FIELDS;
        if ([kind isEqualToString:@"line"]) {
            [menu addItem:NSMenuItem.separatorItem];
            continue;
        }
        if ([kind isEqualToString:@"sys"]) {
            NSMenuItem *item = g_library[rg_text(all, i + 1)];
            if (!item) continue;
            [item.menu removeItem:item];
            item.title = title;
            [menu addItem:item];
            continue;
        }
        NSMenuItem *item = [[NSMenuItem alloc] initWithTitle:title action:nil keyEquivalent:rg_text(all, i + 3)];
        item.keyEquivalentModifierMask = mods_of(rg_text(all, i + 4));
        [menu addItem:item];
        if ([kind isEqualToString:@"sub"]) {
            NSMenu *sub = [[NSMenu alloc] initWithTitle:title];
            item.submenu = sub;
            i = fill(sub, all, i + FIELDS) - FIELDS;
            if ([flags containsString:@"v"]) NSApp.servicesMenu = sub;
            continue;
        }
        item.action = @selector(pick:);
        item.target = target();
        item.representedObject = @[ @(strtoull(rg_text(all, i + 1).UTF8String, NULL, 10)), @(![flags containsString:@"d"]) ];
        item.state = [flags containsString:@"x"] ? NSControlStateValueOn : NSControlStateValueOff;
        if (all[i + 6].length) {
            item.image = [[NSImage alloc] initWithData:all[i + 6]];
            item.image.size = NSMakeSize(16, 16);
            // From macOS 27 on, menus hide pictures unless told otherwise.
            SEL show = NSSelectorFromString(@"setPreferredImageVisibility:");
            if ([item respondsToSelector:show]) ((void (*)(id, SEL, NSInteger))[item methodForSelector:show])(item, show, 1);
        }
    }
    return i;
}

static NSMenu *menu_with(NSMenu *bar, SEL action) {
    for (NSMenuItem *top in bar.itemArray) {
        for (NSMenuItem *it in top.submenu.itemArray) if (it.action == action) return top.submenu;
    }
    return nil;
}

// The whole menu bar, as "sub" rows. Their flags say which menu of `ui` one stands for: "p" the program's, "e" Edit,
// "w" Window; and "h" Help. `ui` finds its Edit commands only in the menu object it made, so its objects stay in the bar
// and only their rows change. 1 changed, 0 the same as before, -1 there is no bar yet.
int32_t rg_mac_menus(const uint8_t *data, size_t len) { @autoreleasepool {
    static NSMenu *program, *edit, *window;
    static NSData *now;
    NSMenu *bar = NSApp.mainMenu;
    if (now && now.length == len && !memcmp(now.bytes, data, len)) return 0;
    if (!g_library) {
        NSMenu *p = bar.itemArray.firstObject.submenu, *e = menu_with(bar, @selector(undo:)), *w = NSApp.windowsMenu;
        if (!p || !e || !w) return -1;
        program = p;
        edit = e;
        window = w;
        g_library = [NSMutableDictionary new];
        for (NSMenuItem *top in bar.itemArray) {
            for (NSMenuItem *it in top.submenu.itemArray) if (it.action) g_library[NSStringFromSelector(it.action)] = it;
        }
        SEL about = @selector(orderFrontStandardAboutPanel:);
        g_library[NSStringFromSelector(about)] = [[NSMenuItem alloc] initWithTitle:@"" action:about keyEquivalent:@""];
    }
    now = [NSData dataWithBytes:data length:len];
    NSArray<NSData *> *all = rg_unpack(data, len);
    for (NSMenuItem *top in bar.itemArray) {
        for (NSMenuItem *it in top.submenu.itemArray.copy) {
            // AppKit adds the open windows to the Window menu, and those stay.
            bool ours = it.target == target() || it.separatorItem || [g_library.allValues containsObject:it] || it.submenu;
            if (top.submenu != window || ours) [top.submenu removeItem:it];
        }
    }
    NSMenuItem *edit_item = [bar itemAtIndex:[bar indexOfItemWithSubmenu:edit]];
    for (NSMenuItem *top in bar.itemArray.copy) if (top != edit_item) [bar removeItem:top];
    NSInteger at = 0;
    for (NSUInteger i = 0; i + FIELDS <= all.count;) {
        NSString *flags = rg_text(all, i + 5);
        NSMenu *sub = [flags containsString:@"e"] ? edit : [flags containsString:@"w"] ? window
            : [flags containsString:@"p"] ? program : [NSMenu new];
        sub.title = rg_text(all, i + 2);
        if (sub == edit) {
            at = [bar indexOfItem:edit_item] + 1;
        } else {
            NSMenuItem *top = [NSMenuItem new];
            top.submenu = sub;
            [bar insertItem:top atIndex:at++];
        }
        if ([flags containsString:@"h"]) NSApp.helpMenu = sub;
        i = fill(sub, all, i + FIELDS);
    }
    return 1;
}}

// ---- the icon in the menu bar ----

static NSStatusItem *g_tray;
static NSMenu *g_tray_menu;
static id g_tray_monitor;
static bool g_tray_click;
static NSArray *g_tray_now; // what it was made from

void rg_mac_tray_hide(void) { @autoreleasepool {
    if (g_tray) [NSStatusBar.systemStatusBar removeStatusItem:g_tray];
    if (g_tray_monitor) [NSEvent removeMonitor:g_tray_monitor];
    g_tray = nil;
    g_tray_monitor = nil;
    g_tray_now = nil;
}}

// `click`: a left click is an RG_TRAY and does not open the menu. -1: the icon is not a picture.
int32_t rg_mac_tray(const uint8_t *png, size_t png_len, const uint8_t *number, size_t number_len, int32_t click,
                    const uint8_t *rows, size_t rows_len) { @autoreleasepool {
    NSData *picture = [NSData dataWithBytes:png length:png_len];
    NSArray *now = @[ picture, rg_string(number, number_len), @(click), [NSData dataWithBytes:rows length:rows_len] ];
    if ([g_tray_now isEqualToArray:now]) return 0;
    NSImage *image = [[NSImage alloc] initWithData:picture];
    if (!image || image.size.height <= 0) return -1;
    if (!g_tray) {
        g_tray = [NSStatusBar.systemStatusBar statusItemWithLength:NSVariableStatusItemLength];
        g_tray.button.imagePosition = NSImageLeading;
        g_tray.button.font = [NSFont monospacedDigitSystemFontOfSize:NSFont.smallSystemFontSize weight:NSFontWeightMedium];
        g_tray.button.target = target();
        g_tray.button.action = @selector(tray:);
        // The item opens a menu only if it has one at the moment the button goes down.
        g_tray_monitor = [NSEvent addLocalMonitorForEventsMatchingMask:NSEventMaskLeftMouseDown | NSEventMaskRightMouseDown
                                                               handler:^NSEvent *(NSEvent *e) {
            if (e.window == g_tray.button.window) {
                bool left = e.type == NSEventTypeLeftMouseDown && !(e.modifierFlags & NSEventModifierFlagControl);
                g_tray.menu = left && g_tray_click ? nil : g_tray_menu;
            }
            return e;
        }];
    }
    image.size = NSMakeSize(18.0 * image.size.width / image.size.height, 18.0);
    image.template = YES;
    g_tray.button.image = image;
    g_tray.button.title = now[1];
    g_tray_click = click != 0;
    g_tray_menu = [NSMenu new];
    fill(g_tray_menu, rg_unpack(rows, rows_len), 0);
    g_tray.menu = click ? nil : g_tray_menu;
    g_tray_now = now;
    return 0;
}}

// For tools/mac_try, which clicks on it.
NSStatusItem *rg_tray_item(void);
NSStatusItem *rg_tray_item(void) { return g_tray; }
