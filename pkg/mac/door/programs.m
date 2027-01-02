#include "door.h"

// nil without a path. macOS ends a program that asks about that.
static NSURL *file_at(const uint8_t *path, size_t len) { return [NSURL fileURLWithPath:rg_string(path, len) isDirectory:NO]; }

// Path, name, id and version of a program, or nil if there is none.
static NSArray<NSString *> *facts(NSURL *program) {
    NSBundle *b = program ? [NSBundle bundleWithURL:program] : nil;
    NSString *path = b ? rg_path(program) : nil;
    if (!path) return nil;
    NSString *name = [NSFileManager.defaultManager displayNameAtPath:path];
    // The person can let Finder show all endings.
    if ([name.pathExtension caseInsensitiveCompare:@"app"] == NSOrderedSame) name = name.stringByDeletingPathExtension;
    id version = [b objectForInfoDictionaryKey:@"CFBundleShortVersionString"];
    return @[ path, name, b.bundleIdentifier ?: @"", [version isKindOfClass:NSString.class] ? version : @"" ];
}

// For rg_mac_body: the facts of each program that can open the file. The usual one comes first, as four empty strings if there is none.
uint64_t rg_mac_programs(const uint8_t *path, size_t len) { @autoreleasepool {
    NSURL *u = file_at(path, len);
    if (!u) return rg_give(@[ @"", @"", @"", @"" ]);
    NSArray *usual = facts([NSWorkspace.sharedWorkspace URLForApplicationToOpenURL:u]);
    NSMutableArray *all = [NSMutableArray arrayWithArray:usual ?: @[ @"", @"", @"", @"" ]];
    for (NSURL *p in [NSWorkspace.sharedWorkspace URLsForApplicationsToOpenURL:u]) [all addObjectsFromArray:facts(p) ?: @[]];
    return rg_give(all);
}}

// 1: the program is there, and it has been told.
int32_t rg_mac_open_with(const uint8_t *path, size_t len, const uint8_t *program, size_t program_len) { @autoreleasepool {
    NSURL *p = [NSURL fileURLWithPath:rg_string(program, program_len) isDirectory:YES];
    NSURL *u = file_at(path, len);
    if (!u || !facts(p)) return 0;
    [NSWorkspace.sharedWorkspace openURLs:@[ u ] withApplicationAtURL:p configuration:NSWorkspaceOpenConfiguration.configuration completionHandler:nil];
    return 1;
}}

// From now on the program opens all files with the ending of this one.
void rg_mac_make_usual(const uint8_t *path, size_t len, const uint8_t *program, size_t program_len) { @autoreleasepool {
    NSString *ending = rg_string(path, len).pathExtension;
    if (!ending.length) return;
    NSURL *p = [NSURL fileURLWithPath:rg_string(program, program_len) isDirectory:YES];
    if (!p) return;
    for (UTType *t in [UTType typesWithTag:ending tagClass:UTTagClassFilenameExtension conformingToType:nil])
        [NSWorkspace.sharedWorkspace setDefaultApplicationAtURL:p toOpenContentType:t completionHandler:nil];
}}

// What stands below the list of programs: which of them can be chosen, "always", and whether the chosen one knows such files.
@interface RgChooser : NSObject <NSOpenSavePanelDelegate> {
@public
    __weak NSOpenPanel *panel;
    NSSet<NSString *> *known;
    NSPopUpButton *which;
    NSButton *always;
    NSImageView *caution;
    NSTextField *hint;
    NSString *can, *unsure;
}
@end
@implementation RgChooser
- (BOOL)knows:(NSURL *)u { return [known containsObject:u.URLByResolvingSymlinksInPath.path]; }
- (BOOL)panel:(id)sender shouldEnableURL:(NSURL *)u {
    NSNumber *is_folder, *is_package;
    [u getResourceValue:&is_folder forKey:NSURLIsDirectoryKey error:nil];
    [u getResourceValue:&is_package forKey:NSURLIsPackageKey error:nil];
    if (!is_folder.boolValue) return NO;
    return !is_package.boolValue || which.indexOfSelectedItem == 1 || [self knows:u];
}
- (void)panelSelectionDidChange:(id)sender {
    NSURL *u = panel.URLs.firstObject;
    NSNumber *is_package;
    [u getResourceValue:&is_package forKey:NSURLIsPackageKey error:nil];
    BOOL knows = u && [self knows:u];
    hint.stringValue = !is_package.boolValue ? @"" : knows ? can : unsure;
    caution.hidden = !is_package.boolValue || knows;
}
- (void)turned:(id)sender { [panel validateVisibleColumns]; }
@end

static NSStackView *stack(NSUserInterfaceLayoutOrientation way, NSArray<NSView *> *views) {
    NSStackView *s = [NSStackView stackViewWithViews:views];
    s.orientation = way;
    s.spacing = 8;
    return s;
}

// The person chooses a program for the file. RG_PROGRAM follows, or nothing if they changed their mind. 0 as in rg_hang.
// `words`: what to do, "show", the known programs, all programs, "always" or "" to leave it out, it can, nobody knows.
int32_t rg_mac_choose_program(uint64_t host, const uint8_t *path, size_t len, const uint8_t *words, size_t words_len) { @autoreleasepool {
    NSArray<NSData *> *w = rg_unpack(words, words_len);
    NSString *file = rg_string(path, len);
    NSURL *u = file_at(path, len);
    if (!u) return 0;
    NSMutableSet *known = [NSMutableSet new];
    for (NSURL *p in [NSWorkspace.sharedWorkspace URLsForApplicationsToOpenURL:u]) [known addObject:p.URLByResolvingSymlinksInPath.path];

    RgChooser *c = [RgChooser new];
    c->known = known;
    c->can = rg_text(w, 5);
    c->unsure = rg_text(w, 6);
    c->which = [NSPopUpButton new];
    [c->which addItemWithTitle:rg_text(w, 2)];
    [c->which addItemWithTitle:rg_text(w, 3)];
    c->which.target = c;
    c->which.action = @selector(turned:);
    c->always = [NSButton checkboxWithTitle:rg_text(w, 4) target:nil action:nil];
    c->always.hidden = !c->always.title.length;
    c->caution = [NSImageView imageViewWithImage:[NSImage imageNamed:NSImageNameCaution]];
    c->caution.hidden = YES;
    [c->caution.widthAnchor constraintEqualToConstant:16].active = YES;
    [c->caution.heightAnchor constraintEqualToConstant:16].active = YES;
    c->hint = [NSTextField labelWithString:@""];
    c->hint.font = [NSFont systemFontOfSize:NSFont.smallSystemFontSize];
    c->hint.lineBreakMode = NSLineBreakByTruncatingMiddle;
    [c->hint.widthAnchor constraintLessThanOrEqualToConstant:480 - 2 * 20 - 2 * 24].active = YES;

    NSStackView *below = stack(NSUserInterfaceLayoutOrientationVertical, @[
        stack(NSUserInterfaceLayoutOrientationHorizontal, @[ [NSTextField labelWithString:rg_text(w, 1)], c->which ]), c->always,
        stack(NSUserInterfaceLayoutOrientationHorizontal, @[ c->caution, c->hint ]) ]);
    below.edgeInsets = NSEdgeInsetsMake(12, 20, 12, 20);
    // The words come and go, and the panel keeps its size.
    [below.arrangedSubviews.lastObject.heightAnchor constraintEqualToConstant:16].active = YES;
    [below.widthAnchor constraintEqualToConstant:480].active = YES;
    [below layoutSubtreeIfNeeded];
    below.frame = (NSRect){ NSZeroPoint, below.fittingSize };

    NSOpenPanel *panel = [NSOpenPanel openPanel];
    c->panel = panel;
    panel.delegate = c;
    panel.message = rg_text(w, 0);
    panel.allowsMultipleSelection = NO;
    panel.directoryURL = [NSFileManager.defaultManager URLsForDirectory:NSApplicationDirectory inDomains:NSLocalDomainMask].firstObject;
    panel.accessoryView = below;
    panel.accessoryViewDisclosed = YES;
    return rg_hang(host, panel, ^(NSArray<NSURL *> *urls) {
        NSString *program = urls.count ? rg_path(urls[0]) : nil;
        if (program) rg_push((RgHead){ .kind = RG_PROGRAM, .a = c->always.state == NSControlStateValueOn }, @[ file, program ]);
    });
}}
