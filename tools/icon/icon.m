// Makes the icon of the program from tools/icon/logo.svg, and the picture for GitHub. To change it:
//     clang -fobjc-arc -framework AppKit tools/icon/icon.m -o /tmp/icon && /tmp/icon tools/icon/logo.svg /tmp/Bloodgram.iconset tools/icon/logo.png
//     iconutil -c icns /tmp/Bloodgram.iconset -o tools/icon/Bloodgram.icns
#import <AppKit/AppKit.h>
static void save(int s, NSString *path, void (^draw)(void)) {
    NSBitmapImageRep *r = [[NSBitmapImageRep alloc] initWithBitmapDataPlanes:NULL pixelsWide:s pixelsHigh:s bitsPerSample:8 samplesPerPixel:4 hasAlpha:YES isPlanar:NO colorSpaceName:NSCalibratedRGBColorSpace bytesPerRow:0 bitsPerPixel:0];
    NSGraphicsContext.currentContext = [NSGraphicsContext graphicsContextWithBitmapImageRep:r];
    draw();
    if (![[r representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:path atomically:YES]) exit(1);
}
int main(int n, char **a) { @autoreleasepool {
    if (n != 4) return 2;
    NSString *text = [NSString stringWithContentsOfFile:@(a[1]) encoding:NSUTF8StringEncoding error:nil], *out = @(a[2]);
    // Three dots are only dirt in a menu.
    NSRange from = [text rangeOfString:@"<g id=\"typing\""];
    if (!from.length) return 1;
    NSRange till = [text rangeOfString:@"</g>" options:0 range:NSMakeRange(from.location, text.length - from.location)];
    NSString *plain = [text stringByReplacingCharactersInRange:NSMakeRange(from.location, NSMaxRange(till) - from.location) withString:@""];
    NSImage *whole = [[NSImage alloc] initWithData:[text dataUsingEncoding:NSUTF8StringEncoding]], *small = [[NSImage alloc] initWithData:[plain dataUsingEncoding:NSUTF8StringEncoding]];
    if (!whole || !small) return 1;
    [NSFileManager.defaultManager createDirectoryAtPath:out withIntermediateDirectories:YES attributes:nil error:nil];
    for (NSNumber *p in @[ @16, @32, @128, @256, @512 ]) for (int k = 1; k <= 2; k++) {
        int s = p.intValue * k;
        save(s, [out stringByAppendingPathComponent:[NSString stringWithFormat:@"icon_%dx%d%@.png", p.intValue, p.intValue, k == 2 ? @"@2x" : @""]], ^{
            // Apple's grid: 824 of 1024.
            CGFloat u = s / 1024.0;
            [(s < 32 ? small : whole) drawInRect:NSMakeRect(100 * u, 100 * u, 824 * u, 824 * u)];
        });
    }
    // For GitHub the tile goes up to the edges. It takes no picture over 1 MB.
    save(512, @(a[3]), ^{ [whole drawInRect:NSMakeRect(0, 0, 512, 512)]; });
}}
