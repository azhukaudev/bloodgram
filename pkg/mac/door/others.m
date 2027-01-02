#include "door.h"

// 1: a program takes it, and it has been told. `mac` has looked at the name before the colon.
int32_t rg_mac_open_other(const uint8_t *url, size_t len) { @autoreleasepool {
    NSString *text = rg_string(url, len);
    NSURL *u = [NSURL URLWithString:text encodingInvalidCharacters:YES];
    NSString *name = [text componentsSeparatedByString:@":"].firstObject;
    // macOS must read the same name as `mac` did.
    if (!u.scheme || u.fileURL || [u.scheme caseInsensitiveCompare:name] != NSOrderedSame) return 0;
    // Without a program macOS would offer the person to look for one.
    NSURL *program = [NSWorkspace.sharedWorkspace URLForApplicationToOpenURL:u];
    if (!program) return 0;
    [NSWorkspace.sharedWorkspace openURLs:@[ u ] withApplicationAtURL:program configuration:NSWorkspaceOpenConfiguration.configuration completionHandler:nil];
    return 1;
}}

// 1: a program takes the file, and it has been told.
int32_t rg_mac_open_file(const uint8_t *path, size_t len) { @autoreleasepool {
    NSURL *u = [NSURL fileURLWithPath:rg_string(path, len) isDirectory:NO];
    if (!u) return 0;
    NSURL *program = [NSWorkspace.sharedWorkspace URLForApplicationToOpenURL:u];
    if (!program) return 0;
    [NSWorkspace.sharedWorkspace openURLs:@[ u ] withApplicationAtURL:program configuration:NSWorkspaceOpenConfiguration.configuration completionHandler:nil];
    return 1;
}}
