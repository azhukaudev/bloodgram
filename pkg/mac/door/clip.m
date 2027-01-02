#include "door.h"

// What is copied, dropped or dragged crosses the door as pairs of a kind and its bytes: "text", "link", "html", "picture",
// "file" (one for each), and three of Telegram Desktop's own, "field-text", "field-tags" and "forward".
//
// Telegram Desktop gives its types to Qt as MIME types, and this is what Qt makes of them.
#define QT(TYPE) @"com.trolltech.anymime." TYPE
static NSString *const kUseJpeg = QT(@"application--x-td-use-jpeg"), *const kJpeg = QT(@"image--jpeg");

static NSDictionary<NSString *, NSString *> *plain_types(void) {
    static NSDictionary *d;
    return d ?: (d = @{
        @"text": NSPasteboardTypeString, @"link": NSPasteboardTypeURL, @"html": NSPasteboardTypeHTML, @"forward": QT(@"application--x-td-forward"),
        @"rtf": NSPasteboardTypeRTF, // only a test writes it
        @"field-text": QT(@"application--x-td-field-text"), @"field-tags": QT(@"application--x-td-field-tags"),
    });
}

NSArray<NSPasteboardItem *> *rg_items(NSArray<NSData *> *all) {
    NSPasteboardItem *first = [NSPasteboardItem new];
    NSMutableArray *items = [NSMutableArray arrayWithObject:first];
    bool filed = false, any = false;
    for (NSUInteger i = 0; i + 1 < all.count; i += 2) {
        NSString *kind = rg_text(all, i), *type = plain_types()[kind];
        NSData *bytes = all[i + 1];
        any = true;
        if (type) {
            [first setData:bytes forType:type];
        } else if ([kind isEqualToString:@"file"]) {
            NSString *address = [NSURL fileURLWithPath:rg_text(all, i + 1)].absoluteString;
            if (!address) return nil; // No path, and macOS would end the program for it.
            NSPasteboardItem *item = filed ? [NSPasteboardItem new] : first;
            if (filed) [items addObject:item];
            filed = true;
            [item setString:address forType:NSPasteboardTypeFileURL];
        } else if ([kind isEqualToString:@"picture"]) {
            NSBitmapImageRep *rep = [NSBitmapImageRep imageRepWithData:bytes];
            if (!rep) return nil;
            if (bytes.length > 2 && !memcmp(bytes.bytes, "\xff\xd8\xff", 3)) {
                // Telegram Desktop sends these bytes on as they are.
                [first setData:bytes forType:kJpeg];
                [first setData:[@"1" dataUsingEncoding:NSUTF8StringEncoding] forType:kUseJpeg];
                [first setData:bytes forType:UTTypeJPEG.identifier];
            } else {
                // A picture of a stranger can begin well and have nothing that can be drawn.
                NSData *png = [rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}];
                if (!png) return nil;
                [first setData:png forType:NSPasteboardTypePNG];
            }
        }
    }
    return any ? items : nil;
}

NSString *rg_path(NSURL *url) { return url.filePathURL.path.precomposedStringWithCanonicalMapping; }

NSArray<NSString *> *rg_files(NSPasteboard *board) {
    NSMutableArray *out = [NSMutableArray new];
    for (NSURL *u in [board readObjectsForClasses:@[ NSURL.class ] options:@{ NSPasteboardURLReadingFileURLsOnlyKey: @YES }]) {
        NSString *path = rg_path(u);
        if (path) [out addObject:path];
    }
    return out;
}

static NSData *picture_of(NSPasteboard *board) {
    NSData *d = [board dataForType:kUseJpeg] ? [board dataForType:kJpeg] : nil;
    if (!d) d = [board dataForType:NSPasteboardTypePNG] ?: [board dataForType:UTTypeJPEG.identifier];
    if (d) return d;
    NSData *tiff = [board dataForType:NSPasteboardTypeTIFF];
    return tiff ? [[NSBitmapImageRep imageRepWithData:tiff] representationUsingType:NSBitmapImageFileTypePNG properties:@{}] : nil;
}

static NSString *html_of(NSPasteboard *board) {
    NSData *d = [board dataForType:NSPasteboardTypeHTML];
    if (d) {
        const uint8_t *b = d.bytes;
        bool wide = d.length > 1 && ((b[0] == 0xff && b[1] == 0xfe) || (b[0] == 0xfe && b[1] == 0xff));
        return [[NSString alloc] initWithData:d encoding:wide ? NSUTF16StringEncoding : NSUTF8StringEncoding]
            ?: [[NSString alloc] initWithData:d encoding:NSWindowsCP1252StringEncoding];
    }
    // TextEdit and Pages give RTF only. The original's Qt turns it into HTML in the same way.
    NSData *rtf = [board dataForType:NSPasteboardTypeRTF];
    NSAttributedString *s = rtf ? [[NSAttributedString alloc] initWithRTF:rtf documentAttributes:nil] : nil;
    NSData *html = [s dataFromRange:NSMakeRange(0, s.length) documentAttributes:@{ NSDocumentTypeDocumentAttribute: NSHTMLTextDocumentType } error:nil];
    NSString *out = html ? [[NSString alloc] initWithData:html encoding:NSUTF8StringEncoding] : nil;
    return [out stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet];
}

NSArray *rg_words(NSPasteboard *board) {
    NSMutableArray *out = [NSMutableArray new];
    NSArray *files = rg_files(board);
    for (NSString *path in files) [out addObjectsFromArray:@[ @"file", path ]];
    NSString *text = [board stringForType:NSPasteboardTypeString];
    // Beside a file it is the address of the file.
    NSString *link = files.count ? nil : [board stringForType:NSPasteboardTypeURL];
    if (!text) text = link;
    if (text) [out addObjectsFromArray:@[ @"text", [text stringByReplacingOccurrencesOfString:@"\r\n" withString:@"\n"] ]];
    if (link && ![link isEqualToString:text]) [out addObjectsFromArray:@[ @"link", link ]];
    return out;
}

NSArray *rg_contents(NSPasteboard *board) {
    NSMutableArray *out = [NSMutableArray arrayWithArray:rg_words(board)];
    NSString *html = html_of(board);
    if (html) [out addObjectsFromArray:@[ @"html", html ]];
    for (NSString *kind in @[ @"field-text", @"field-tags", @"forward" ]) {
        NSData *d = [board dataForType:plain_types()[kind]];
        if (d) [out addObjectsFromArray:@[ kind, d ]];
    }
    // Beside a file lies its icon.
    NSData *picture = rg_files(board).count ? nil : picture_of(board);
    if (picture) [out addObjectsFromArray:@[ @"picture", picture ]];
    return out;
}

// Every type we take, and what it is: 1 text, 2 a picture, 4 files, 8 messages of Telegram Desktop or Bloodgram. A window
// registers these same types for drops.
static NSDictionary<NSString *, NSNumber *> *kinds(void) {
    static NSDictionary *d;
    return d ?: (d = @{
        NSPasteboardTypeString: @1, NSPasteboardTypeURL: @1,
        NSPasteboardTypePNG: @2, NSPasteboardTypeTIFF: @2, UTTypeJPEG.identifier: @2, kUseJpeg: @2,
        NSPasteboardTypeFileURL: @4, plain_types()[@"forward"]: @8,
    });
}
NSArray<NSString *> *rg_types(void) { return kinds().allKeys; }

// Reads no contents, so macOS never asks.
uint32_t rg_kinds(NSPasteboard *board) {
    __block uint32_t all = 0;
    [kinds() enumerateKeysAndObjectsUsingBlock:^(NSString *type, NSNumber *kind, BOOL *stop) {
        if ([board availableTypeFromArray:@[ type ]]) all |= kind.unsignedIntValue;
    }];
    if (!(all & 4)) return all;
    // Beside a file lies its icon, and its address counts as a link.
    bool text = [board availableTypeFromArray:@[ NSPasteboardTypeString ]] != nil;
    return (all & ~3u) | text;
}

// ---- the clipboard ----

// Tests have a board of their own and never touch what the user copied. "" is the clipboard.
static NSPasteboard *board_of(const uint8_t *name, size_t len) {
    return len ? [NSPasteboard pasteboardWithName:rg_string(name, len)] : NSPasteboard.generalPasteboard;
}

// 1 done, -1 there is nothing in it, or a picture that is none, or macOS refused
int32_t rg_mac_copy(const uint8_t *name, size_t name_len, const uint8_t *data, size_t len) { @autoreleasepool {
    NSArray *items = rg_items(rg_unpack(data, len));
    if (!items) return -1;
    NSPasteboard *board = board_of(name, name_len);
    [board clearContents];
    return [board writeObjects:items] ? 1 : -1;
}}

// The length of the contents, which rg_mac_body gives.
uint64_t rg_mac_paste(const uint8_t *name, size_t name_len) { @autoreleasepool {
    return rg_give(rg_contents(board_of(name, name_len)));
}}

uint32_t rg_mac_kinds(const uint8_t *name, size_t name_len) { @autoreleasepool {
    return rg_kinds(board_of(name, name_len));
}}

// For tests: the board with this name is gone.
void rg_mac_board_end(const uint8_t *name, size_t len) { @autoreleasepool {
    if (len) [board_of(name, len) releaseGlobally];
}}
