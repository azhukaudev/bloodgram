// What plays, for the keys of the keyboard, headphones and Control Centre. After
// lib_base/base/platform/mac/base_system_media_controls_mac.mm of the original.
#include "door.h"
#import <MediaPlayer/MediaPlayer.h>

// a: 1 play, 2 pause, 3 the other of both, 4 stop, 5 next, 6 previous, 7 ahead by 15 s, 8 back by 15 s, 9 go to second x
static NSArray<MPRemoteCommand *> *commands(void) {
    MPRemoteCommandCenter *c = MPRemoteCommandCenter.sharedCommandCenter;
    return @[ c.playCommand, c.pauseCommand, c.togglePlayPauseCommand, c.stopCommand, c.nextTrackCommand, c.previousTrackCommand,
              c.skipForwardCommand, c.skipBackwardCommand, c.changePlaybackPositionCommand ];
}

static void watch_keys(void) {
    static bool once;
    if (once) return;
    once = true;
    MPRemoteCommandCenter *c = MPRemoteCommandCenter.sharedCommandCenter;
    c.skipForwardCommand.preferredIntervals = c.skipBackwardCommand.preferredIntervals = @[ @15 ];
    [commands() enumerateObjectsUsingBlock:^(MPRemoteCommand *one, NSUInteger i, BOOL *stop) {
        [one addTargetWithHandler:^MPRemoteCommandHandlerStatus(MPRemoteCommandEvent *e) {
            double at = [e isKindOfClass:MPChangePlaybackPositionCommandEvent.class] ? ((MPChangePlaybackPositionCommandEvent *)e).positionTime : 0;
            rg_push((RgHead){ .kind = RG_MEDIA, .a = (int64_t)i + 1, .x = at }, nil);
            return MPRemoteCommandHandlerStatusSuccess;
        }];
    }];
}

static MPMediaItemArtwork *artwork(NSData *png) {
    static NSData *last; // Most calls change only the time.
    static MPMediaItemArtwork *made;
    if (![png isEqualToData:last]) {
        NSImage *image = png.length ? [[NSImage alloc] initWithData:png] : nil;
        made = image ? [[MPMediaItemArtwork alloc] initWithBoundsSize:image.size requestHandler:^NSImage *(CGSize size) { return image; }] : nil;
        last = png;
    }
    return made;
}

// Strings: title, artist, picture. flags: 1 it pauses, 2 there is a next one, 4 a previous one
void rg_mac_playing(const uint8_t *data, size_t len, double at, double length, double rate, uint32_t flags) { @autoreleasepool {
    watch_keys();
    NSArray<NSData *> *all = rg_unpack(data, len);
    MPRemoteCommandCenter *c = MPRemoteCommandCenter.sharedCommandCenter;
    for (MPRemoteCommand *one in commands()) one.enabled = YES;
    c.nextTrackCommand.enabled = (flags & 2) != 0;
    c.previousTrackCommand.enabled = (flags & 4) != 0;
    c.changePlaybackPositionCommand.enabled = length > 0;
    NSMutableDictionary *info = [@{
        MPMediaItemPropertyTitle: rg_text(all, 0), MPMediaItemPropertyArtist: rg_text(all, 1), MPMediaItemPropertyPlaybackDuration: @(length),
        MPNowPlayingInfoPropertyElapsedPlaybackTime: @(at), MPNowPlayingInfoPropertyPlaybackRate: @(flags & 1 ? 0.0 : rate),
        MPNowPlayingInfoPropertyDefaultPlaybackRate: @1.0, MPNowPlayingInfoPropertyMediaType: @(MPNowPlayingInfoMediaTypeAudio),
    } mutableCopy];
    info[MPMediaItemPropertyArtwork] = artwork(rg_data(all, 2));
    MPNowPlayingInfoCenter *now = MPNowPlayingInfoCenter.defaultCenter;
    now.nowPlayingInfo = info;
    now.playbackState = flags & 1 ? MPNowPlayingPlaybackStatePaused : MPNowPlayingPlaybackStatePlaying;
}}

// Another program gets the keys back.
void rg_mac_playing_end(void) { @autoreleasepool {
    for (MPRemoteCommand *one in commands()) one.enabled = NO;
    MPNowPlayingInfoCenter *now = MPNowPlayingInfoCenter.defaultCenter;
    now.playbackState = MPNowPlayingPlaybackStateStopped;
    now.nowPlayingInfo = nil;
}}
