// The program goes on while a person pulls at the edge of a window.
//
// AppKit stays inside of `sendEvent:` from the first movement until the button is up, so `ui` does not come back from its poll and
// nobody draws. Therefore AppKit gets the events of a pull on a second stack of the main thread. Each time the window has a new
// size, AppKit is put to sleep in the middle of its work, and the program has a turn: `ui` finds the size in its inbox like any
// other event, and what it draws goes to the screen together with the new frame.
#include <pthread.h>
#include <sys/mman.h>
#include "door.h"
#include "flow.h"

// ---- two stacks

// Puts aside what a function has to keep (x19 to x30, d8 to d15 and sp), and takes the same of the other side.
void rg_two_switch(void **mine, void *other);
void rg_two_begin(void);
__asm__(".text\n.p2align 2\n.globl _rg_two_switch\n_rg_two_switch:\n"
        "sub sp, sp, #160\n"
        "stp x19, x20, [sp]\nstp x21, x22, [sp, #16]\nstp x23, x24, [sp, #32]\nstp x25, x26, [sp, #48]\nstp x27, x28, [sp, #64]\n"
        "stp x29, x30, [sp, #80]\nstp d8, d9, [sp, #96]\nstp d10, d11, [sp, #112]\nstp d12, d13, [sp, #128]\nstp d14, d15, [sp, #144]\n"
        "mov x9, sp\nstr x9, [x0]\nmov sp, x1\n"
        "ldp x19, x20, [sp]\nldp x21, x22, [sp, #16]\nldp x23, x24, [sp, #32]\nldp x25, x26, [sp, #48]\nldp x27, x28, [sp, #64]\n"
        "ldp x29, x30, [sp, #80]\nldp d8, d9, [sp, #96]\nldp d10, d11, [sp, #112]\nldp d12, d13, [sp, #128]\nldp d14, d15, [sp, #144]\n"
        "add sp, sp, #160\nret\n"
        // The first thing on the second stack. x19 has the RgTwo, and no frame lies above.
        ".globl _rg_two_begin\n_rg_two_begin:\nmov x0, x19\nmov x29, #0\nmov x30, #0\nbl _rg_two_loop\nbrk #1\n");

__attribute__((used, noreturn)) void rg_two_loop(RgTwo *t);
void rg_two_loop(RgTwo *t) {
    for (;;) {
        t->work(t->arg);
        t->sleeps = t->on_second = false;
        rg_two_switch(&t->second, t->first);
    }
}

bool rg_two_open(RgTwo *t) {
    // A part of the own stack: whoever asks the thread for the bounds of its stack gets an answer that fits both.
    uintptr_t page = (uintptr_t)getpagesize(), here = (uintptr_t)__builtin_frame_address(0);
    uintptr_t low = (uintptr_t)pthread_get_stackaddr_np(pthread_self()) - pthread_get_stacksize_np(pthread_self());
    uintptr_t wall = (low + (here - low) / 2) & ~(page - 1);
    if (here - wall < 1 << 20) return false;
    // Without a wall the first stack could run into the second one, and nobody would see it.
    if (mprotect((void *)wall, page, PROT_NONE)) return false;
    void **s = (void **)(wall - 160);
    memset(s, 0, 160);
    s[0] = t;
    s[11] = (void *)rg_two_begin;
    *t = (RgTwo){ .second = s };
    return true;
}
static bool go(RgTwo *t) {
    t->on_second = true;
    rg_two_switch(&t->first, t->second);
    return !t->sleeps;
}
bool rg_two_run(RgTwo *t, void (*work)(void *), void *arg) {
    if (t->sleeps || t->on_second) abort();
    t->work = work;
    t->arg = arg;
    return go(t);
}
bool rg_two_wake(RgTwo *t) {
    if (!t->sleeps || t->on_second) abort();
    return go(t);
}
void rg_two_sleep(RgTwo *t) {
    if (!t->on_second) abort();
    t->sleeps = true;
    t->on_second = false;
    rg_two_switch(&t->second, t->first);
}

// ---- a pull

RgTwo rg_two;
int64_t rg_two_naps;
static bool g_open;       // there is a second stack
static bool g_flows;      // and the program calls rg_mac_go_on
static bool g_pulls;
static NSEvent *g_kept;   // for the second stack
static NSTimer *g_beat;
static CFAbsoluteTime g_slept;
static int g_turns;       // since then

static void rest(void) {
    // On the first stack the program itself changed a size.
    if (!g_pulls || !rg_two.on_second) return;
    g_slept = CFAbsoluteTimeGetCurrent();
    g_turns = 0;
    rg_two_naps++;
    rg_two_sleep(&rg_two);
}

// A press on the frame of a window, and all that follows until the button is up. AppKit holds the press back until the first
// movement, because gesture recognizers want to see it before the window does: the pull begins inside of that one.
static bool is_for_frame(NSEvent *e) {
    static bool holds;
    if (e.type == NSEventTypeLeftMouseDown) {
        NSWindow *w = e.window;
        NSView *frame = w.contentView.superview;
        NSPoint p = frame.superview ? [frame.superview convertPoint:e.locationInWindow fromView:nil] : e.locationInWindow;
        holds = frame && (w.styleMask & NSWindowStyleMaskResizable) && !w.attachedSheet && [frame hitTest:p] == frame;
        return holds;
    }
    if (e.type != NSEventTypeLeftMouseDragged && e.type != NSEventTypeLeftMouseUp) return false;
    bool was = holds;
    if (e.type == NSEventTypeLeftMouseUp) holds = false;
    return was;
}

@interface RgApp : NSApplication
@end
@implementation RgApp
- (NSEvent *)nextEventMatchingMask:(NSEventMask)mask untilDate:(NSDate *)until inMode:(NSRunLoopMode)mode dequeue:(BOOL)dequeue {
    // The poll of `ui` asks in the usual mode. Panels and menus have others.
    bool is_poll = g_flows && !rg_two.on_second && dequeue && [mode isEqualToString:NSDefaultRunLoopMode];
    // What comes now belongs to the pull.
    if (is_poll && (rg_two.sleeps || g_kept)) return nil;
    NSEvent *e = [super nextEventMatchingMask:mask untilDate:until inMode:mode dequeue:dequeue];
    if (is_poll && e && is_for_frame(e)) {
        g_kept = e;
        return nil;
    }
    // A turn may take longer than the hand needs for the next movement. Only the last one counts, or the window comes behind.
    if (dequeue && g_pulls && rg_two.on_second && e.type == NSEventTypeLeftMouseDragged) {
        NSEventMask both = NSEventMaskLeftMouseDragged | NSEventMaskLeftMouseUp;
        while ([super nextEventMatchingMask:both untilDate:NSDate.distantPast inMode:mode dequeue:NO].type == NSEventTypeLeftMouseDragged)
            e = [super nextEventMatchingMask:both untilDate:NSDate.distantPast inMode:mode dequeue:YES];
    }
    return e;
}
@end

void rg_open_app(void) {
    if (!NSThread.isMainThread || ![[RgApp sharedApplication] isKindOfClass:RgApp.class] || !rg_two_open(&rg_two)) return;
    g_open = true;
    NSNotificationCenter *c = NSNotificationCenter.defaultCenter;
    [c addObserverForName:NSWindowWillStartLiveResizeNotification object:nil queue:nil usingBlock:^(NSNotification *n) {
        if (!rg_two.on_second || g_pulls) return;
        g_pulls = true;
        // While the hand holds still, AppKit calls nobody, and the program has to go on all the same.
        g_beat = [NSTimer timerWithTimeInterval:1.0 / 60 repeats:YES block:^(NSTimer *t) { if (CFAbsoluteTimeGetCurrent() - g_slept > 1.0 / 40) rest(); }];
        [NSRunLoop.mainRunLoop addTimer:g_beat forMode:NSEventTrackingRunLoopMode];
    }];
    [c addObserverForName:NSWindowDidResizeNotification object:nil queue:nil usingBlock:^(NSNotification *n) { rest(); }];
}

static void hand_over(void *arg) { @autoreleasepool {
    NSEvent *e = g_kept;
    g_kept = nil;
    [NSApp sendEvent:e];
}}

// No pool here, and none in whoever calls it: one that is opened on this stack would be closed while pools of the other lie on it.
void rg_mac_go_on(int32_t has_work) {
    if (!g_open) return;
    g_flows = true;
    bool is_over = false;
    // First the program draws what it has. But it may always have something, and AppKit has to go on some time.
    if (rg_two.sleeps) { if (!has_work || ++g_turns >= 4) is_over = rg_two_wake(&rg_two); }
    else if (g_kept) is_over = rg_two_run(&rg_two, hand_over, NULL);
    if (!is_over || !g_pulls) return;
    // Here, and not when AppKit says that the pull has ended: it does not say it of a window that was closed meanwhile.
    g_pulls = false;
    [g_beat invalidate];
    g_beat = nil;
}
