// The languages of the person: those of System Settings, and that of the keyboard.
#include "door.h"
#import <Carbon/Carbon.h>
#include <pthread.h>

// In every macOS, but not in its headers.
extern int32_t uloc_addLikelySubtags(const char *tag, char *out, int32_t most, int32_t *error);

// what: 0 the languages in their order and then that of the region, 1 the first one of the keyboard that is chosen
uint64_t rg_mac_languages(int32_t what) { @autoreleasepool {
    NSMutableArray<NSString *> *all = [NSMutableArray new];
    if (what == 0) {
        [all addObjectsFromArray:NSLocale.preferredLanguages];
        NSLocale *here = NSLocale.currentLocale;
        NSString *tag = here.languageCode;
        if (here.scriptCode) tag = [tag stringByAppendingFormat:@"-%@", here.scriptCode];
        if (here.countryCode) tag = [tag stringByAppendingFormat:@"-%@", here.countryCode];
        if (tag) [all addObject:tag];
    } else if (pthread_main_np()) { // macOS ends a program that asks on another thread
        TISInputSourceRef source = TISCopyCurrentKeyboardInputSource();
        if (source) {
            NSString *first = [(__bridge NSArray *)TISGetInputSourceProperty(source, kTISPropertyInputSourceLanguages) firstObject];
            if (first) [all addObject:first];
            CFRelease(source);
        }
    }
    return rg_give(all);
}}

// "en" gives "en-Latn-US". Nothing if it is no language.
uint64_t rg_mac_likely(const uint8_t *tag, size_t len) { @autoreleasepool {
    char full[160];
    int32_t error = 0;
    int32_t n = uloc_addLikelySubtags(rg_string(tag, len).UTF8String, full, sizeof full, &error);
    if (error > 0 || n <= 0 || n >= (int32_t)sizeof full) return rg_give(@[]);
    return rg_give(@[ [@(full) stringByReplacingOccurrencesOfString:@"_" withString:@"-"] ?: @"" ]);
}}
