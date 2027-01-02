// The door between Blood and AppKit. Blood calls the rg_mac_* functions on the main thread. What happens in macOS waits
// in one inbox until Blood takes it, and a byte in a pipe wakes the loop of `ui.app`.
//
// `ui` runs that loop itself and puts no autorelease pool around the code it calls. So every function here has its own;
// without it, what AppKit hands out lives until the program ends.
#pragma once
#import <AppKit/AppKit.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#include <stdint.h>

// `mac.Head`. The strings of the event follow as [u32 length, bytes] each.
typedef struct {
    uint32_t kind, flags;
    uint64_t id, sub;
    int64_t a, b;
    double x, y;
    uint64_t len;
} RgHead;

enum { RG_MENU = 1, RG_TRAY = 2, RG_OPEN = 3, RG_POWER = 4, RG_LOOK = 5, RG_DRAG = 6, RG_DRAG_DONE = 7, RG_PINCH = 8,
       RG_NOTE = 9, RG_NOTES = 10, RG_NOTE_FAILED = 11, RG_WEB = 12, RG_WEB_FORGOTTEN = 13,
       RG_MEDIA = 14, RG_UNLOCK = 15, RG_DEVICE = 16, RG_NETWORK = 17, RG_SIGHT = 18, RG_KEYBOARD = 19, RG_CHOSEN = 20, RG_PROGRAM = 21, RG_AGAIN = 22,
       RG_SAVE_PLACE = 23 };

void rg_push(RgHead head, NSArray *strings);          // Any thread. NSString or NSData each.
uint64_t rg_give(NSArray *strings);                   // For rg_mac_body. Returns the length.
NSArray<NSData *> *rg_unpack(const uint8_t *data, size_t len);
NSString *rg_string(const uint8_t *data, size_t len);
NSString *rg_text(NSArray<NSData *> *all, NSUInteger i); // "" past the end
NSData *rg_data(NSArray<NSData *> *all, NSUInteger i);   // nil past the end
void rg_open_app(void); // Before anybody asks for `NSApp`.
void rg_watch_system(void);
// Hangs the panel on the window and comes back at once. `done` gets what was chosen, or nothing if the person changed their mind.
// 0 if there is no such window, or if a panel is open already.
int32_t rg_hang(uint64_t host, NSSavePanel *panel, void (^done)(NSArray<NSURL *> *urls));
void rg_watch_fingers(void);
void rg_watch_notes(void);
NSView *rg_metal(uint64_t host); // the view that `ui` draws into, or nil

NSArray<NSPasteboardItem *> *rg_items(NSArray<NSData *> *pairs); // nil: nothing to write, or a picture that is none
NSArray *rg_words(NSPasteboard *board);                          // only the files, the text and the link
NSArray *rg_contents(NSPasteboard *board);                       // the same pairs
// Of a file address: also of one that has a number in place of the path. macOS writes an umlaut as two characters there,
// and people and the server get one, as from the original.
NSString *rg_path(NSURL *url);
NSArray<NSString *> *rg_files(NSPasteboard *board);
NSArray<NSString *> *rg_types(void); // all that rg_kinds knows
uint32_t rg_kinds(NSPasteboard *board);
