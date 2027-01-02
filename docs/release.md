# Version 0.0.1

With 0.0.1 a person can leave the original closed for a week and still do their daily chatting. It is for anybody with macOS 15 or newer on Apple silicon, and comes from a Homebrew tap: `brew install --cask azhukaudev/tap/bloodgram`.

The program is called Bloodgram from 0.0.1 on; until then it was Redgram. The source and the ZIP of each version are in `azhukaudev/bloodgram`, where we also work, and the tap is `azhukaudev/homebrew-tap`. The source may move into the organisation `bloodgram` later: [release-day.md](release-day.md) says how. What was before the first commit is in an archive that stays private.

This page is the line. A work item that is not in the first table waits until 0.0.1 is out, even if its section in [capabilities](capabilities.md) belongs to an early milestone. Only the lead moves something over the line.

## What is still missing

The reading and writing of chats, folders, search, forwarding, reactions, scheduled messages, sending files, privacy and sessions are there. These are not:

| | A person can | Lines | Owner | Status |
|---|---|---|---|---|
| 1 | open the comments of a post, read them and write one | `message` "comments", `topics` "thread" | State | done |
| 2 | see what every message is: a poll, with voting; a place, which opens in Maps; a contact; that a message was pinned; a notice for a kind that this version cannot show | `message`, `media` "Places" and "Contacts" | Chat | done |
| 3 | hear songs, voice messages and round videos, with pause, seek, last and next, volume, speed and close, also with the media keys and in Control Centre | `player` | Network | done |
| 4 | record a voice message: hold or click, lock, pause, cancel, see the level, listen, send; be told when there is no microphone | `voice`, without video | Search | done |
| 5 | see a photo or video over the chat, with its caption, save and copy it, uncover a spoiler, see a photo that vanishes, change the speed of a video, jump in it | `viewer`, `media` | Media | done |
| 6 | choose emoji with a search and a skin tone: that is there; send stickers from the panel, see the recent, the favourite and the own ones, open a pack, add it and remove it; the same for GIFs, with a search | `emoji`, `stickers` | Mac | done |
| 7 | limit and clear the cache, save a photo or file under a chosen name, cancel a download or try it again, choose the folder for downloads, follow all downloads in a list | `transfer`, `advanced` | Chat | done |
| 8 | look through the photos, videos, files, links, music and voice messages of a chat on its page, search in files, links and music, and go to the message | `shared-media` | Search | done |
| 9 | see contacts, add, change and delete them, make a group or a channel, with a photo | `contacts`, `manage` | Chat list | done |
| 10 | change the name, photo, description and link of an own group or channel, add and remove members, make and dismiss an admin, see who was removed and let them in again | `manage`, `members`, `invites` | Chat; Chat list has the link | done |
| 11 | open a drawer with the menu, add accounts and switch between them, see the settings in a dialog over the chats, change the own name, bio, username and photo | `settings` | Sign in | done |
| 12 | choose what a notification shows and for which chats it comes | `notifications` | Mac | done |
| 13 | find the window where it was, close and minimise it, start the program only once; learn why the account was signed out | `shell`, `settings` | State | done |
| 14 | see the official adverts in a channel, open one, learn what they are, report or hide one | `chat`, `message-menu` "sponsored" | State | done |
| 15 | use a bot: start it, also from a link; press the buttons under its messages; its keyboard below the text field; its commands | `bots` | Mac | done |
| 16 | learn that somebody calls, and that the phone can take it; add, block or report a stranger who writes; read what a message costs in Stars before it goes | `calls`, `contacts`, `compose` | Links | done |
| 17 | open the photo of a person, a group, a channel or one's own, look through the older ones, save them; make an old one of one's own the current one, delete one | `profile`, `settings`, `viewer` | Sign in, with Media | done |

Row 14 is a duty: the [terms of the Telegram API](https://core.telegram.org/api/terms) (3.3) ask it of every program that shows channels, once it is given to others. The same terms (1.4) forbid touching what others rely on: messages that vanish, who is online, what was read.

## What waits

Calls, stories, bots' web apps and payments, gifts, stars and Premium, making polls, articles, translating, reporting a chat or a message, statistics, the tags beside the names of members and a search among them, restricting a member without removing them, bots that let people in, handing a group or a channel over to another owner, a photo of a person that only oneself sees, a public photo beside the own one, a video or an emoji as a photo, the photo editor, making sticker packs, choosing custom emoji (they are shown), round videos of one's own, themes and wallpapers, dragging a file out of a chat, a local passcode, two-step verification, passkeys, own keys, the menu bar icon, the Touch Bar, tones of notifications and their volume, notifications of reactions and votes, adverts in the search and over videos, and everything that the original calls experimental.

A person who needs one of these uses the phone. Where a message or a button leads to such a thing, Bloodgram says so in a few words and never stays silent.

With two or more windows the program wakes about 50 times a second while nothing happens, 20 ms of work in each second; with one window twice. `ui` 0.0.30 asks its windows in turn and waits at most 16 ms (`compute_wait_ms` in `ui.app`), and `app` cannot change that.

A video that plays in a chat costs 35 ms of work in each second, and the window is drawn for each of its pictures: 180 blocks of memory, where a frame of a sticker takes 15. Each picture wakes the loop with a message, and after every message `ui` draws all windows. `Window.watch_fd` wakes it without one, but then everything else that rings the same bell (files that are found or loaded, pictures that are read) has to say for itself that there is something to draw.

Small things in a chat:

- Half a word that is being composed (Japanese, Chinese, an accent) goes when a draft arrives from another device.
- Somebody changes a message, and it is deleted on the phone. Undo brings the words back only while the chat stays open.
- A message that is deleted before the server has it comes back when the server does, as in the original.
- When the server refuses to clear a chat, the chat looks empty until the next start, as in the original. Nothing is lost (`app/walk`, seed 50017).
- Work that grows with a chat was measured with 5,000 loaded messages, and nobody feels it: 0.1 ms for an older page, 0.02 ms for a key. Each key writes all drafts anew (`store_drafts`): 0.06 ms with 200 drafts of 500 letters, 0.22 ms with 200 of 4,000. A letter after "@" in a group with 10,000 known members takes 1 ms.

A time such as 1:05 is a link below a video, and not yet below a song or a voice message, in an answer to a video or a song, or beside a page of YouTube.

A video goes out with the place where it was made, if the phone wrote that into it, as in the original. The notes say so, and 0.0.2 takes it out: `security/review.md` in the lab, 13.

From the security review of `pkg/mtp`, all three as in the original:

- When somebody signs out, an unsigned error from the network can make the program forget a key that the server still knows. Nobody gets the key by it.
- Some questions go around a chosen proxy: the name of the proxy itself, the time for an MTProto proxy that looks like TLS, and, with the proxy of the system, the search for other addresses of Telegram. They can show that somebody uses Telegram, but no message.
- Copies of keys and passwords stay in the memory of the program until it is used again. Only who can read that memory sees them.

`tools/sanitize` does not see everything:

- The assembly in the libraries that we ship. It builds them in C, because the sanitizers see nothing in assembly.
- Recording a voice message, because that would open the microphone.
- FFmpeg with several threads for one film. It has a race in damaged films then, which by its code gives only wrong pixels (`native/proof/tsan.supp`). The program decodes each film with one thread, unlike the original. Who changes that reads `h264_direct.c` first: it also takes numbers from another picture.

OpenAL Soft reads the link to the next part of a sound without `acquire` (`Voice::mix` in `core/voice.cpp`), as in the original. By the rules of C++ that is a race with the thread that adds the part. On Apple silicon the order holds by the address, and nobody has heard or seen it go wrong. 0.0.2 gets the patch of one word.

In a language with long words, in the smallest window of 380 points. Measured with made-up words that are longer than real ones; nobody has looked with a real language:

- The times to choose from, for silence and for messages that vanish, break in the middle of a word.
- The buttons below those times lose their end.
- The field of a chat where each message costs something has room for few letters.
- Two switches of the notifications lose the end of their words.

The badges SPAM and SCAM are red on red, with a contrast of 3.8 and 4.2 where 4.5 is asked. They come from `ui.kit`, and 0.0.2 gets a badge of our own.

The sentences of our own, such as why an account was signed out or that the disk is full, are in English in every language. All others come from the language of Telegram.

## The program itself

Owner: Links; State has the last row.

| | Status |
|---|---|
| The version is in the drawer and in the settings, with the licence and the source code | done |
| macOS asks for the microphone with a reason (`NSMicrophoneUsageDescription`) | done |
| No path of the machine that built it is in the program or in the native archives | done |
| When the program ends by itself, the reason is in a file, without names or texts, and [bundle.md](bundle.md) says where | done |
| The licences of all libraries are in the bundle | done |
| `tools/bundle` packs the program into a ZIP with a checksum, with the pair of `api_id` and `api_hash` inside as in the original, readable for every user of the Mac | done |
| It is signed with a certificate of its own that stays the same from version to version | done |
| It has its logo, `tools/icon/logo.svg`, and the organisation shows the same; the README begins with a banner | done |
| It is called Bloodgram everywhere, with the id `io.github.bloodgram.app` | done |
| The program builds from a fresh clone alone, with no folder of ours | done |
| Beside the ZIP lies `Bloodgram-VERSION-libraries.tar`, written by `tools/source --libraries OUT vVERSION`: the sources of all libraries that are linked in. Both go up together, because the README and `LEGAL` point to it | written; it goes up with the ZIP |
| A cask for the tap: Apple silicon, macOS 15, what to do at the first start, what `zap` removes | done |
| Notes for a person: that it is unofficial and uses the Telegram API (terms, 2.2), what it can do, what waits, how to install, how to remove it: [versions/0.0.1.md](versions/0.0.1.md). Before the release somebody compares each of its lines with the program | done |
| Eight hours with a large scripted account: memory stays level, no work while nothing happens, no fault | done on the code before the last changes: 348 MB at the end, 413 MB at most, with the scripted server inside. One hour on the tag: 355 MB at most, longest turn 15 ms. Eight hours on the tag: active |
| A checker looks over every page, dark and light, in a small and a large window, with ordinary and with the worst data: no cut text, nothing on top of something else, nothing too small to click or too pale to read | done, in the tests of each page. What it still finds stands in "What waits" |
| A walk of random steps through the whole program finds no fault. It shrinks what fails to the shortest steps, and plays them again with a picture: `app/walk`. Before the release one long run on its commit: `WALK_SEEDS=20000:600 WALK_STEPS=90` | done: 2400 walks without a find |
| A turn in which nothing changed takes no memory, the program sleeps when nothing happens, and tests hold both | done |
| Our own C, C++ and Objective-C ran under the sanitizers, with broken input | done, by `tools/sanitize`, for `pkg/mac`, `native/doors` and the libraries behind it. "What waits" says what it does not see |
| Somebody who did not write a part has read it for what a stranger, a file, a link or another program can do to the person: Network all but `pkg/mtp`, Links `pkg/mtp` | done: 14 finds, 11 repaired, and the others stand in "What waits" |
| It runs on an M1 and on macOS 15. By reading: every instruction that an M1 lacks stands behind a question to the CPU, and no call is newer than macOS 15. Nobody has tried it there | open |
| The repository has the tag `v0.0.1`: the notes lead to it, and the page "About" to the repository | the tag waits for the "go" |

There are no crash reports to a server and no updates by itself: `brew upgrade` brings a new version.

### The signature

Apple checks only programs of paid developer accounts (Developer ID and notarising). A free account signs for one's own Macs. So macOS stops Bloodgram at its first start on another Mac, and the person allows it once in System Settings, Privacy & Security, "Open Anyway". The cask says so. It does not take the mark of a download away by itself, because that would switch off a check of somebody else's Mac without a word.

The certificate is self-signed and free. `codesign --sign -`, as until now, ties the identity to one build, so that each version would ask again for the start, the microphone and notifications. Homebrew carries the permission to start over an upgrade only when both versions have the same signer. The free certificate of Xcode would do that too, but it shows the Apple ID of its owner in every copy.

### The source

Whoever gets the program must be able to get its source (GPLv3), so `azhukaudev/bloodgram` is public before the first download is. `tools/check` fails when a tracked file has the pair from my.telegram.org in it.

## Shown with real servers

Scripted servers cannot answer these. Somebody tries them by hand with each new bundle, a few at a time. Done: signing in, staying signed in, texts, a photo, a short video, emoji, the preview of a link, seen ticks, a reaction, folders at the left, a folder sent as a ZIP, a voice message heard and one recorded, the drawer, Settings in their box, a picture over the chat, the way back from comments, the contacts, the bar of what plays, the answers to a message, notifications and the click on one, a sticker, saving a photo, the comments of a post, a round video, all photos and videos of a chat, Cmd+M, the Dock, full screen.

- Files, an album, a voice message recorded, a song with the media keys, a GIF.
- A poll, a group and a channel made and removed again, a bot with its buttons.
- A photo that vanishes, seen on the other side as it should be.
- A file dragged in from Finder.
- The Mac asleep for a night, no network and back, a changed network.
- A second account.
- A week without the original.

## The steps

1. Every row above is done, `tools/check` passes on `main`, and so does `tools/sanitize`: our Objective-C, our C and C++ and the libraries behind them, with strange input and broken files, under the sanitizers of Clang.
2. Somebody compares each library in `native/pins.toml` with the newest point release of its authors, and reads what came after it. The next section says how.
3. The lead builds the candidate with `tools/bundle`. The user uses it for a week.
4. A fault that loses or changes a message, signs out or ends the program stops the release. Others go into a list for 0.0.2.
5. The lead tags `v0.0.1`. The user says when the tag, the ZIP and the cask go out.
6. Right after it somebody installs it with `brew install` on another Mac. With the next version: `brew upgrade` while the program runs. It quits, and after it is opened again the accounts, the drafts and the place of the window are there. macOS does not ask again for "Open Anyway", the microphone or notifications. If it does, compare the signer of both versions with `codesign --display --requirements -`. If they are the same, the notes of each version and the cask say that macOS asks once per version.

## Comparing the libraries

The table of the last time is `security/libraries.md` in the lab. Begin with what is newer than it. FFmpeg, libvpx, dav1d, tlottie, mozjpeg, libwebp and openh264 come first, in this order: the first four read files of strangers, and GIFs and stickers play by themselves.

1. Clone each library into a folder of its own, and run nothing from there. Judge by the commit and not by `version`: `git describe --tags COMMIT` says what it is, and `git merge-base --is-ancestor REPAIR COMMIT` whether it has a repair.
2. FFmpeg, opus, libvpx and libwebp are built with the patches of `desktop-app/patches`. Look first whether these have newer ones. Then compare with the patched sources in `~/.cache/bloodgram/Libraries`: many repairs are in them that the commit does not have.
3. Read the list of advisories of each project, its release notes, and the commits after the newest release. Many repairs of FFmpeg stand only on `master` and have no number: `git log COMMIT..master --grep='Fixes:' -- libavformat libavcodec`, then only the files that we build. `ar t` on the archives in `Libraries/local/lib` names them.
4. For each open fault, say whether a stranger's file gets there, with file and line. Who opens files: `app/media/read.blood`, `app/files/inside.blood`, `app/files/voice.blood`, `app/files/make.blood`, `pkg/parts/pictures/reel.blood`. Every decoder of ours has one thread, and one read is 8 MB at most, so faults that need more are not reached. openh264, opus and libwebp only write, and pictures are read by macOS.
5. If a fault looks bad, make a file for it and open it through `native/doors`. `mtp/work/libs/door.cpp` in the lab does this, with a time limit.
6. The lead decides which commit or patch to take, and the change goes through `native/pins.toml`.

libvpx `9f57624ed` waits for the version after 1.17.0, and OpenSSL for 3.5.11.
