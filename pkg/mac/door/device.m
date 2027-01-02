#include "door.h"
#import <IOKit/IOKitLib.h>
#include <sys/sysctl.h>

// Two strings for rg_mac_body: the product with its size and year, and the chip. "" for what macOS does not say.
uint64_t rg_mac_device_words(void) { @autoreleasepool {
    NSString *product = @"";
    io_registry_entry_t entry = IORegistryEntryFromPath(kIOMainPortDefault, "IODeviceTree:/product");
    if (entry) {
        id value = CFBridgingRelease(IORegistryEntryCreateCFProperty(entry, CFSTR("product-name"), kCFAllocatorDefault, 0));
        if ([value isKindOfClass:NSData.class]) { // It ends with a zero.
            NSData *d = value;
            product = rg_string(d.bytes, strnlen(d.bytes, d.length)) ?: @"";
        }
        IOObjectRelease(entry);
    }
    char chip[128] = "";
    size_t size = sizeof chip;
    if (sysctlbyname("machdep.cpu.brand_string", chip, &size, NULL, 0)) chip[0] = 0;
    return rg_give(@[ product, @(chip) ?: @"" ]);
}}

void rg_mac_system_version(int32_t *out, size_t len) { @autoreleasepool {
    NSOperatingSystemVersion v = NSProcessInfo.processInfo.operatingSystemVersion;
    out[0] = (int32_t)v.majorVersion, out[1] = (int32_t)v.minorVersion, out[2] = (int32_t)v.patchVersion;
}}

// Any thread. `out` has room for three times as much: more than that a name does not grow.
uint64_t rg_mac_composed(const uint8_t *name, size_t len, uint8_t *out, size_t room) { @autoreleasepool {
    NSData *d = [rg_string(name, len).precomposedStringWithCanonicalMapping dataUsingEncoding:NSUTF8StringEncoding];
    if (!d || d.length > room) return 0;
    memcpy(out, d.bytes, d.length);
    return d.length;
}}

// One string for rg_mac_body: the path of a file in Resources of the bundle, or "".
uint64_t rg_mac_resource(const uint8_t *name, size_t len) { @autoreleasepool {
    NSBundle *b = NSBundle.mainBundle;
    // A program without a bundle gets its own folder here, and what lies there is not its own.
    NSString *path = b.bundleIdentifier ? [b.resourcePath stringByAppendingPathComponent:rg_string(name, len)] : nil;
    return rg_give(@[ path && [NSFileManager.defaultManager fileExistsAtPath:path] ? path : @"" ]);
}}
