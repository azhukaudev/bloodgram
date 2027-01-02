#include "door.h"
#import <UserNotifications/UserNotifications.h>

// macOS calls back on threads of its own.
@interface RgFlying : NSObject {
@public
    NSString *id;
    bool back; // taken back meanwhile
    bool old;  // macOS got a later one with this id
}
@end
@implementation RgFlying
@end
static NSMutableArray<RgFlying *> *g_flying;              // handed over and not yet shown, in the order of the calls. Two can have the same id
static NSMutableSet<UNNotificationCategory *> *g_buttons; // what this run has registered

// Without a bundle this class of macOS ends the program.
static UNUserNotificationCenter *center(void) {
    NSBundle *b = NSBundle.mainBundle;
    return b.bundleIdentifier && [b.bundlePath hasSuffix:@".app"] ? UNUserNotificationCenter.currentNotificationCenter : nil;
}

@interface RgNotes : NSObject <UNUserNotificationCenterDelegate>
@end
@implementation RgNotes
// Asked when our program is the one in front.
- (void)userNotificationCenter:(UNUserNotificationCenter *)c willPresentNotification:(UNNotification *)n
         withCompletionHandler:(void (^)(UNNotificationPresentationOptions))done {
    done(UNNotificationPresentationOptionBanner | UNNotificationPresentationOptionList | UNNotificationPresentationOptionSound);
}
- (void)userNotificationCenter:(UNUserNotificationCenter *)c didReceiveNotificationResponse:(UNNotificationResponse *)r
         withCompletionHandler:(void (^)(void))done { @autoreleasepool {
    NSString *id = r.notification.request.identifier, *action = r.actionIdentifier;
    if ([r respondsToSelector:@selector(userText)]) {
        rg_push((RgHead){ .kind = RG_NOTE, .a = 3 }, @[ id, ((UNTextInputNotificationResponse *)r).userText ?: @"" ]);
    } else if ([action isEqualToString:UNNotificationDefaultActionIdentifier]) {
        rg_push((RgHead){ .kind = RG_NOTE, .a = 1 }, @[ id ]);
    } else if (![action isEqualToString:UNNotificationDismissActionIdentifier]) {
        rg_push((RgHead){ .kind = RG_NOTE, .a = 2 }, @[ id, action ]);
    }
    done();
}}
@end

// Before the program has launched, or the click that started it is lost.
void rg_watch_notes(void) {
    static RgNotes *one;
    if (!one) one = [RgNotes new];
    g_flying = [NSMutableArray new];
    g_buttons = [NSMutableSet new];
    center().delegate = one;
}

static void tell_state(void) {
    [center() getNotificationSettingsWithCompletionHandler:^(UNNotificationSettings *s) {
        rg_push((RgHead){ .kind = RG_NOTES, .a = s.authorizationStatus }, nil);
    }];
}

// how: 0 only tells what macOS allows, 1 asks the user once, 2 asks for quiet ones, which macOS allows without a question.
// The answer is an RG_NOTES. -1 there is no bundle.
int32_t rg_mac_notes_ask(int32_t how) { @autoreleasepool {
    if (!center()) return -1;
    if (how == 0) {
        tell_state();
        return 0;
    }
    UNAuthorizationOptions what = how == 1 ? UNAuthorizationOptionAlert | UNAuthorizationOptionSound : UNAuthorizationOptionAlert | UNAuthorizationOptionProvisional;
    [center() requestAuthorizationWithOptions:what completionHandler:^(BOOL ok, NSError *e) { tell_state(); }];
    return 0;
}}

// The page of System Settings for the notifications of this program.
void rg_mac_notes_settings(void) { @autoreleasepool {
    NSString *own = NSBundle.mainBundle.bundleIdentifier;
    if (own) [NSWorkspace.sharedWorkspace openURL:[NSURL URLWithString:[@"x-apple.systempreferences:com.apple.Notifications-Settings.extension?id=" stringByAppendingString:own]]];
}}

// Buttons belong to a category, and one is named by what it has. nil: no buttons
static UNNotificationCategory *category_of(NSArray<NSData *> *all, NSUInteger from) {
    NSMutableArray *actions = [NSMutableArray new];
    NSMutableString *name = [NSMutableString new];
    NSString *reply = rg_text(all, from);
    if (reply.length) {
        [actions addObject:[UNTextInputNotificationAction actionWithIdentifier:@"reply" title:reply options:0 textInputButtonTitle:reply textInputPlaceholder:@""]];
        [name appendString:reply];
    }
    for (NSUInteger i = from + 1; i + 1 < all.count; i += 2) {
        [actions addObject:[UNNotificationAction actionWithIdentifier:rg_text(all, i) title:rg_text(all, i + 1) options:0]];
        [name appendFormat:@"\n%@\n%@", rg_text(all, i), rg_text(all, i + 1)];
    }
    return actions.count ? [UNNotificationCategory categoryWithIdentifier:name actions:actions intentIdentifiers:@[] options:0] : nil;
}

// macOS takes the file away. A notification without its picture is better than none.
static NSArray *attached(NSData *picture) {
    if (!picture.length) return @[];
    NSURL *file = [NSURL fileURLWithPath:[NSTemporaryDirectory() stringByAppendingPathComponent:[NSUUID.UUID.UUIDString stringByAppendingString:@".png"]]];
    if (![picture writeToURL:file atomically:YES]) return @[];
    UNNotificationAttachment *a = [UNNotificationAttachment attachmentWithIdentifier:@"picture" URL:file options:nil error:nil];
    if (!a) [NSFileManager.defaultManager removeItemAtURL:file error:nil];
    return a ? @[ a ] : @[];
}

// One after the other: writing a picture waits for the disk, and the thread of the windows must not.
static dispatch_queue_t line(void) {
    static dispatch_queue_t one;
    static dispatch_once_t once;
    dispatch_once(&once, ^{ one = dispatch_queue_create("notes", DISPATCH_QUEUE_SERIAL); });
    return one;
}

// One that waited for its picture or its buttons must not replace a later one with its id.
static void hand_over(UNNotificationRequest *r, RgFlying *f) {
    @synchronized (g_flying) {
        if (f->back || f->old) {
            [g_flying removeObjectIdenticalTo:f];
            return;
        }
        for (RgFlying *o in g_flying) {
            if (o == f) break;
            if ([o->id isEqualToString:f->id]) o->old = true;
        }
        [center() addNotificationRequest:r withCompletionHandler:^(NSError *e) { @autoreleasepool {
            bool back;
            @synchronized (g_flying) {
                // These answers come in any order: a later one with this id may be there already, and must stay.
                back = f->back && !f->old;
                [g_flying removeObjectIdenticalTo:f];
            }
            if (back) [center() removeDeliveredNotificationsWithIdentifiers:@[ r.identifier ]];
            else if (e) rg_push((RgHead){ .kind = RG_NOTE_FAILED, .b = e.code }, @[ r.identifier, e.localizedDescription ?: @"" ]);
        }}];
    }
}

// Strings: id, group, title, subtitle, body, picture, sound, label of the reply field, then id and label of each button.
// -1 there is no bundle
int32_t rg_mac_note(const uint8_t *data, size_t len) { @autoreleasepool {
    if (!center()) return -1;
    NSArray<NSData *> *all = rg_unpack(data, len);
    UNMutableNotificationContent *c = [UNMutableNotificationContent new];
    c.threadIdentifier = rg_text(all, 1);
    c.title = rg_text(all, 2);
    c.subtitle = rg_text(all, 3);
    c.body = rg_text(all, 4);
    NSString *sound = rg_text(all, 6);
    if (sound.length) c.sound = [sound isEqualToString:@"/"] ? UNNotificationSound.defaultSound : [UNNotificationSound soundNamed:sound];
    UNNotificationCategory *buttons = category_of(all, 7);
    c.categoryIdentifier = buttons.identifier ?: @"";
    RgFlying *f = [RgFlying new];
    f->id = rg_text(all, 0);
    @synchronized (g_flying) { [g_flying addObject:f]; }
    dispatch_async(line(), ^{ @autoreleasepool {
        bool back;
        @synchronized (g_flying) { back = f->back; }
        if (!back) c.attachments = attached(rg_data(all, 5));
        UNNotificationRequest *r = [UNNotificationRequest requestWithIdentifier:f->id content:c trigger:nil];
        bool known;
        @synchronized (g_buttons) { known = !buttons || [g_buttons containsObject:buttons]; }
        if (known) {
            hand_over(r, f);
            return;
        }
        // Those of earlier runs stay, so that what they left in Notification Centre keeps its buttons.
        [center() getNotificationCategoriesWithCompletionHandler:^(NSSet<UNNotificationCategory *> *before) { @autoreleasepool {
            @synchronized (g_buttons) {
                [g_buttons addObject:buttons];
                [center() setNotificationCategories:[before setByAddingObjectsFromSet:g_buttons]];
            }
            hand_over(r, f);
        }}];
    }});
    return 0;
}}

// `under`: what is given are beginnings of ids, else whole ids.
int32_t rg_mac_notes_remove(const uint8_t *data, size_t len, int32_t under) { @autoreleasepool {
    if (!center()) return -1;
    NSMutableArray<NSString *> *given = [NSMutableArray new];
    for (NSData *d in rg_unpack(data, len)) [given addObject:rg_string(d.bytes, d.length)];
    bool (^meant)(NSString *) = ^bool(NSString *id) {
        if (!under) return [given containsObject:id];
        for (NSString *g in given) if (!g.length || [id hasPrefix:g]) return true;
        return false;
    };
    @synchronized (g_flying) {
        for (RgFlying *f in g_flying) if (meant(f->id)) f->back = true;
    }
    if (!under) {
        [center() removeDeliveredNotificationsWithIdentifiers:given];
        return 0;
    }
    [center() getDeliveredNotificationsWithCompletionHandler:^(NSArray<UNNotification *> *all) { @autoreleasepool {
        NSMutableArray *ids = [NSMutableArray new];
        for (UNNotification *n in all) if (meant(n.request.identifier)) [ids addObject:n.request.identifier];
        if (ids.count) [center() removeDeliveredNotificationsWithIdentifiers:ids];
    }}];
    return 0;
}}
