# Architecture

Bloodgram is a Telegram client in Blood with the abilities of Telegram Desktop 7.6 (commit `9c7a5c6e29`, "the original"). Its interface is made with Blood's library `ui`. Version 0.0.1 targets macOS 15 on Apple silicon.

This file says what the parts are and why. "Lab" means a folder beside the checkout with the prototypes and a build of the original. Nothing here needs it.

## What has to be the same

| | |
|---|---|
| Same as the original | what a person can do; requests, updates, keys, encryption, files sent and received; limits and rules (who may do what, when a button is there) |
| Ours | layout, pictures, animations, fonts, shortcuts where macOS has its own habit, the format of our own files on disk |

The first plan was an exact port, with Qt's painting, text and widgets rewritten in Blood. The plan changed because `ui` already has windows, lists, text fields, menus, dialogs and a GPU renderer, and Qt's looks were most of the work: `lib_ui` alone has 89,000 lines.

## Packages

| Package | Holds |
|---|---|
| `ui`, `ui.app`, `ui.kit`, `ui.desktop`, `ui.tokens` | from Blood: windows, layout, controls, file dialogs, notifications, Keychain, themes |
| `pkg/tl` | the API types and requests, generated |
| `pkg/lng` | phrases and plural rules, generated; the language in use; numbers, days and "last seen" as the user's macOS and the original write them |
| `pkg/emoji` | the list of emoji, the words that find them and what turns into one, generated. The system draws them |
| `pkg/mtp` | keys, sessions and connections |
| `pkg/native/*` | one package per group of C, C++ or Rust libraries |
| `pkg/parse` | what a text means: links, mentions, hashtags, `tg:` addresses |
| `pkg/mac` | what `ui` lacks on macOS: menu bar icon, menus, files dropped on a window, answers in notifications, web view |
| `pkg/parts` | our own controls on top of `ui`: text of messages, the field for writing them, avatars, media tiles |
| `app` | the program, one folder and namespace per section |
| `tools/*` | generators and checks |

Links, hashtags and mentions are found by `pkg/parse`, written by hand: the original's five patterns take a time that grows with the square of the text. Other regular expressions come from Blood's package `regex`; those that look at the character before a match need `regex.compile_pcre`.

## State

One plain value owns everything, and two functions change it:

```blood
pub struct State { accounts: Vec<Account>, chats: chats.State, open: Vec<Placed<chat.State>>, out: Out, .. }

on(mut state, msg)                       // what a person did
take(mut state, input)                   // what came from outside: answers, updates, what is on the screen
draw(window, state, mut view, mut seen)  // reads, never changes
```

- **Data has one owner.** Users, chats and messages live in `data.Store` of their account. A section keeps ids and what only it needs, such as a scroll position. It never copies a name or a message. The store lends a message to `draw`.
- **`on` and `take` do nothing but change state.** What has to happen outside goes into `out` as a value: a request, a file to read, a picture to decode. The main loop does it. So every section is tested without a network, a window or a clock.
- **A request carries what to do with its answer**, as a value of the section's own enum `Then`, and the answer has the type of the request: reading it as another one does not compile.
- **Who asks, waits.** A request for shared data belongs to the account and outlives its window. Every other request is cancelled when its place closes. Sections have no timeouts: `mtp` sends again after a lost connection, and flood waits and moves between data centres belong to `app/net`.
- **Updates go through one function,** `data.apply`, with the original's rules for gaps (`pts`, `qts`, `seq`). The store then tells what happened as `News` (older, newer, changed, gone, renamed, read), and a section that keeps something for a message hears it.
- **`settle` is the last step inside `on` and `take`.** It works out sizes of text for what can be seen, which needs `mut` and the fonts of the window. `ui` can draw between two messages, so it cannot wait for the end of the turn. Most sections have no text of their own and leave it out.
- **`draw` marks which box is which thing, and after the turn the loop asks `ui` where the boxes are.** From this one list follow marking as read, loading older messages, loading and dropping pictures, and moving stickers. `draw` cannot know it: `ui` moves and repeats boxes without calling it.
- **Pictures stay outside `State`,** one shelf for each window, because `ui` never drops a picture and takes 1,024.
- **Other threads never touch state.** They put results into an inbox and write one byte to a pipe that the main loop watches (`Shell.fd`). `ui` copies messages, so big values never travel as `Msg`.
- **While a person pulls at the edge of a window, the loop goes on.** AppKit stays in its own loop then, so it gets the events of the pull on a second stack, the lower half of that of the main thread. It sleeps there at each new size, and 40 times a second when nobody moves, until the program has had a turn. `mac.go_on`, the first call of a turn, is the only place where the two change over. So nobody may hold a lock or an autorelease pool of ours over it ([`flow.m`](../pkg/mac/door/flow.m)).
- **Hide the last window, do not close it.** With no window `ui` wakes every 4 ms.
- **With two windows `ui` wakes about 50 times a second,** also when nothing happens: `compute_wait_ms` in its `runner.blood` waits 16 ms at most. Measured with 3,000 chats: 1.2 % of a core, and 0.15 % with one window. We leave it so.

A section is a namespace with `State`, `Msg`, `on` and `draw`, and only if it needs them `Then` with `got`, `heard`, `settle` and `seen`. `app` has one variant and one call for each. `data` knows no windows and needs no section.

Measured with 5,000 chats, 1,000,000 messages and 100,000 users, without a real screen: 313 MB, a turn with a redraw in 0.8 ms (median), from the network thread to a new picture in 1.9 ms (median). With 60 made-up sections `blood check` takes 3.2 s cold and 0.07 s after a change in one function. Lab: `blood-ui/state/RESULT.md`.

### The shape that lost

The other candidate kept the exact port's runtime below `ui`: objects by id in one `World`, streams and stored callbacks, as in the original's classes. A port could then follow the C++ line by line. It lost for three reasons. `draw` borrows the state without being allowed to change it, and `World` needs `mut` for every read. There would be two ways for news to travel, streams and messages. And following the C++ line by line pays only when the result has to be the same line by line.

## Threads

- The main thread runs the loop of `ui.app` and owns the state.
- Network sessions run on a few of their own threads. Each sleeps in one kqueue wait. Tested live against Telegram's test data centre: 4 of 4 answers over three sessions (`tools/mtp_live`).
- Slow work (decoding, files, hashing) runs on Blood's task pool.
- A thread makes the files ready that the person sends ([`maker.blood`](../app/files/maker.blood)): it scales a photo, and finds out what a file is.
- FFmpeg, OpenAL and WebRTC keep their own threads.

## Files on this computer

`app/disk` owns `~/Library/Application Support/Bloodgram`. Its layout is at the top of [`files.blood`](../app/disk/files.blood), the format of a file at the top of [`seal.blood`](../app/disk/seal.blood).

- One random key closes all files, and a key made from the passcode closes that one, as in the original. AES-256-CTR and HMAC-SHA256 instead of its AES-IGE and SHA-1.
- There is no list of accounts. A folder with a readable `keys` is one, so signing in and signing out are one atomic step each.
- A file is written beside the old one, synced and renamed. Tests cut the power before and after each of these steps.
- A file that cannot be read is renamed to `NAME.bad-1`. When the disk itself fails, nothing is changed.
- **Signing in:** the disk has the account first, and only then does the state hear `Input.SignedIn`. The other order would leave a session on the server whose key nobody has.
- **Signing out:** the file first says that all keys of the account have to die, then the server is asked (`auth.logOut`), and then the state hears `Input.SignedOut`. Without a connection nobody waits for the server. A `Reaper` (`app/net/reaper.blood`) makes the server forget the keys, now or at the next start. The folder goes with the last key.
- `--folder PATH` takes another folder. `--server HOST:PORT --server-key FILE` takes another server for all data centres, and only together with `--folder`: a strange server says that it does not know the keys, and the accounts of the person would be gone. Tests and tools use nothing else. `app/life_tests.blood` runs the whole program against such a server.
- One thread writes. The main thread reads everything once, before the first window.
- Files that the server can give again lie in `N/cache` and have a thread of their own ([`cache.blood`](../app/transfer/cache.blood)). Parts of videos lie in `N/cache/video`, with limits of their own. `Disk.cache` names the folder and gives a key for it. The loop closes the cache of an account before the disk removes the folder.
- A file that another program is to open (`Effect.OpenNew`: an event for the calendar) lies in `N/open`, where it is not encrypted. Its name ends with `.ics` and has only small letters, digits, `_` and `-` before that. The next start removes the folder.
- A second program with the same folder ends at once.

## Network and cryptography

- `mtp` ports the original's sessions, key creation and message format. Its random tests compare every byte with the original.
- All key material goes through `native.crypto`, a small C door over OpenSSL 3.5.10, the version the original pins. WebRTC and tde2e need OpenSSL as well, and a second crypto library in the same program can clash with it.
- Blood's own crypto and TLS are not audited and are not used for key material.
- Original behaviour that the server can see and that looks like a bug is listed in [quirks](quirks/README.md).

## Generated code

`tools/gen` is written in Blood, with its source in `tools/codegen`. It reads the original's `.tl` files and `lang.strings`. The output is checked in, because Blood packages have no build step. `tools/check` runs it again and fails on a difference.

- TL: one enum per type, with large optional fields in heap cells. 7,524 of 7,524 random records survive a round trip byte for byte.
- Phrases: a phrase with tags is a struct, so a missing tag is a compile error.

## Native libraries

These stay native, at the original's pinned commits or newer ones where those repair how files are read: FFmpeg and its codecs, OpenAL Soft, OpenSSL, mozjpeg and libwebp, the Rust archive (tlottie for animated stickers, tmarkdown, tmath, wallet engine, speech), tg_owt, tgcalls, tde2e.

```
native/pins.toml              source, commit, patches and flags of each library
native/build.sh <area>        builds one area into pkg/native/<area>/vendor/lib (not in git)
native/doors/<area>/          the C functions Blood calls
pkg/native/<area>/            the only place with an `extern service` for that area
```

The door of `pkg/mac` lies in `pkg/mac/door`: it needs no library of ours, so Blood compiles it with the package (`c_sources`).

A door function is `extern "C" noexcept` and catches everything. C++ and Objective-C engines are linked into one object first (`ld -r`), and the build fails on a duplicate symbol.

## What we add to `ui`

Each was tried in a prototype in the lab folder `blood-ui`; its `RESULT.md` has the numbers.

| Part | Because | How |
|---|---|---|
| Text of messages (`parts.text`) | `ui` lays out a paragraph in one style, and its rich layout breaks lines only at spaces | our own layout, painted with `ui`. 10,000 messages: 1.4 ms a frame, 3.8 ms at worst |
| Writing field (`parts.writing`) | the editor of `ui` has one style | our own, on the input method and clipboard of `ui`. VoiceOver reads it as a group, not as a text field: a known gap |
| Italic | macOS gives the italic of its system font to no program by name | Helvetica Neue |
| Pictures (`parts.pictures`) | `ui` takes pixels only | macOS ImageIO reads every file from outside, after its kind and size were checked; mozjpeg and libwebp write what we send |
| Video | a window has 64 places for moving pictures, in BGRA | `native.media` turns frames into BGRA on the graphics card. `app/media` plays: three threads for a video, one gives FFmpeg the bytes, one reads, one shows and follows the clock of the sound. The loop owns the players (`media.Players`); sections know them by number, and `app/transfer` asks for the parts of the file that a player wishes |
| Moving stickers and emoji (`parts.pictures`) | `ui` plays no Lottie and no WebM | threads make the frames ahead, and each sticker gives `ui` a new picture. `ui` holds 1,024 pictures in a window: at most 500 stickers and 500 photos |
| Menus, menu bar icon, drops, answers in notifications, web views, pinch, drawing during a pull (`pkg/mac`) | `ui` has none of them | one door in Objective-C: events wait in an inbox, and a byte in a pipe wakes the loop |

`app/host.blood` is the only file of `app` that listens to `pkg/mac`. What happened to the Mac becomes an `Input`; how long nobody has touched it is `Out.idle`, and nothing counts as read after 30 seconds of that.

`pkg/mac` alone owns notifications: `ui.desktop.notify` sets a delegate of its own, so do not call it. Code called from the loop runs in no autorelease pool, so every door function in Objective-C has its own.

Not proven so far: a real screen at 120 frames a second, a trackpad and a real input method, a notarised build, macOS 15.

## How we know nothing is missing

`tools/coverage` reads the original and lists the requests it sends, the updates and message kinds it handles, and which of them Bloodgram lacks.

## Known differences

- macOS 15 or later. The original runs on 10.13. Blood's own minimum is 15.0.
- Data of an installed Telegram Desktop is not read. One signs in again.
- No crash reporter and no self-update in 0.0.1.
- Not Telegram's official app: its own bundle id, and no claim on `tg:` links in test builds.
