// Where macOS asks the person: a finger or the password in place of our passcode, the camera, the microphone.
#include "door.h"
#import <AVFoundation/AVFoundation.h>
#import <LocalAuthentication/LocalAuthentication.h>

// 1 the person can prove who they are, by the password of the Mac if nothing else, 2 with a finger, 4 with a watch
uint32_t rg_mac_unlock_ways(void) { @autoreleasepool {
    LAContext *c = [LAContext new];
    return ([c canEvaluatePolicy:LAPolicyDeviceOwnerAuthentication error:nil] ? 1 : 0)
        | ([c canEvaluatePolicy:LAPolicyDeviceOwnerAuthenticationWithBiometrics error:nil] ? 2 : 0)
        | ([c canEvaluatePolicy:LAPolicyDeviceOwnerAuthenticationWithCompanion error:nil] ? 4 : 0);
}}

// The answer is an RG_UNLOCK with a: 1 yes, 2 no, 3 too many tries. -1 no reason, and macOS would end the program
int32_t rg_mac_unlock(const uint8_t *why, size_t len) { @autoreleasepool {
    NSString *reason = rg_string(why, len);
    if (!reason.length) return -1;
    LAContext *c = [LAContext new];
    [c evaluatePolicy:LAPolicyDeviceOwnerAuthentication localizedReason:reason reply:^(BOOL yes, NSError *e) {
        (void)c; // The question goes away with it.
        rg_push((RgHead){ .kind = RG_UNLOCK, .a = yes ? 1 : e.code == LAErrorBiometryLockout ? 3 : 2 }, nil);
    }];
    return 1;
}}

static AVMediaType media(int32_t microphone) { return microphone ? AVMediaTypeAudio : AVMediaTypeVideo; }

// 0 not asked yet, 1 no, 2 yes
int32_t rg_mac_device(int32_t microphone) { @autoreleasepool {
    AVAuthorizationStatus s = [AVCaptureDevice authorizationStatusForMediaType:media(microphone)];
    return s == AVAuthorizationStatusNotDetermined ? 0 : s == AVAuthorizationStatusAuthorized ? 2 : 1;
}}

// The answer is an RG_DEVICE. -1 the bundle does not say why, and macOS would end the program
int32_t rg_mac_device_ask(int32_t microphone) { @autoreleasepool {
    NSString *key = microphone ? @"NSMicrophoneUsageDescription" : @"NSCameraUsageDescription";
    if (![[NSBundle.mainBundle objectForInfoDictionaryKey:key] length]) return -1;
    [AVCaptureDevice requestAccessForMediaType:media(microphone) completionHandler:^(BOOL yes) {
        rg_push((RgHead){ .kind = RG_DEVICE, .a = yes, .b = microphone }, nil);
    }];
    return 1;
}}

void rg_mac_device_settings(int32_t microphone) { @autoreleasepool {
    NSString *page = microphone ? @"Privacy_Microphone" : @"Privacy_Camera";
    [NSWorkspace.sharedWorkspace openURL:[NSURL URLWithString:[@"x-apple.systempreferences:com.apple.preference.security?" stringByAppendingString:page]]];
}}
