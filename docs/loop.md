# What the loop does, and which test goes there

`Drive` ([`drive_tests.blood`](../app/drive_tests.blood)) runs the state and the windows without threads, files, a network or a clock. Most tests use it. It once left out `Animator.take`, which lost the path of a picture from the disk, and 2,559 tests passed. Since then both go through `Out.errands`, which sorts what the state wants of the threads.

`Life` ([`life_tests.blood`](../app/life_tests.blood)) goes through `round`, which is what `run` does again and again, with real threads, real files, and a server on this machine.

Four rules:

- **Each effect has one who takes it**, and `Effect.taken_by` names them all. A new effect does not compile before it says so there.
- **The loop does not sleep while an effect is left that somebody could take** (`State.is_owed`). `Idle`, `Focus` and `Front` may wait: for the last answer on a connection, or for a window that is not open yet.
- **A message ends when nothing is left that the state takes itself** (`State.come_to_rest`): only `follow` takes that, and no turn. `Drive.say` and `Drive.take` fail when something is.
- **At the end of each test with `Life` nothing is left.** `Life.quit` waits for that and then fails with the names of who should have taken it.

In the tables:

- **whole**: a test with `Life` or with `run` goes there.
- **part**: a test calls the same function, without the rest of the loop.
- **taken**: a whole test reaches it, and then nothing happens, because a test has no Mac around it (`Host {}`).
- **none**: tests only see that the state asks for it, or not even that.

## The program

| What | Tests |
|---|---|
| `main`: the command line, the key, the words for a folder that cannot be opened | part, `app_tests` |
| `main`: the rest. `Host.open`, `mac.hear_calls`, the log of FFmpeg, `ended.begin` and `ended.finish`, the second program that comes to the front | none. `tools/check` only starts the program with `--version` |
| `run`: opens the threads, `begin`, `round` until the end, `finish` | whole, `app_tests`: "the program runs until the person quits" |
| `begin`, `finish` | whole, each test with `Life` |
| `round`: `step`, and then the Mac | whole, each test with `Life` |
| `tell_status` | whole, `host_tests`: "the server has heard that the person is offline…" |
| `Host.hear`, `look`, `keep_place`, `show_menus`, `show_playing` | none: they come back at once without a Mac. What they make of its news is part, `host_tests`, `menus_tests`, `playing_tests` |
| `Host.perform` | taken, each test with `Life` |
| The log: `book.write` | part, `journal_tests`. It stands in `run`, so that a test can read what it would write |

## One `step`, in its order

| What | Tests | `Drive` |
|---|---|---|
| `mac.go_on` | whole. That a pull at the edge goes on needs a real window | no |
| `sample_clock`, `date` | whole | sets its own time |
| `Wire.settle`: what the disk says | whole: restarts, a full disk, a program that is killed | no |
| `cached`: opens and closes the cache of each account | whole: "what was loaded once is there after a restart, and goes…" | no |
| `State.browse` | whole for `.Browse` and `.Reveal`, part for the others | tests call it |
| `State.copy_out` | whole, `life_day_tests`, with a pasteboard of its own | no |
| `State.compute` | part, `password_tests`, `pictures_tests` | `Drive.compute` |
| `check_connections` | whole, `host_tests`: "after sleep…" | no |
| `Wire.perform` | whole | no: tests answer `.Ask` by hand |
| `Out.errands` | whole, and by itself in `loop_tests` | the same function |
| `transfer.Cache` | whole | a map |
| `transfer.Fetcher` | whole: sent, saved | files from memory |
| `files.Maker` | whole: the box of the files | files from memory |
| `Disk.plain` | whole: an event for the calendar | no |
| `direct`, `show_films`, `players.sweep` | whole: a voice message, videos | no |
| `voice.Recorder` | whole, with a tone instead of the microphone | no |
| `Animator.take`, `Animator.turn` | whole: a sticker | the same functions, when a test has an animator: `Drive.move_pictures` |
| `wanted`, and `transfer.Readers` | whole: photos in the chat, the viewer, the box | the same function, reads at once |
| `Wire.work_pages` | none: only with a Mac | no |
| `Wire.save`, `Disk.write` | whole: restarts | no |
| `State.is_owed` | whole, `loop_tests` | no: it never sleeps |
| `turn` | whole | the same function |
| `State.part` | whole, `host_tests`: "the server has heard that the person is offline…" | no |
| `Wire.hear`, and what the threads give back | whole | tests call `take` |
| `hang` | whole | the same function |

## The effects

Who takes an effect inside the state is the same code for `Drive` and for the program: `Show`, `Back`, `Open`, `View`, `Profile`, `Shut`, `Close`, `Say`, `Note`, `Unnote`, `Leave` in `State.carry_out`, and `Press`, `PressFile`, `ShowFile`, `ShowPrograms`, `SendFile` in `transfer`. The rest leaves the state:

| Effect | Taken by | Tests |
|---|---|---|
| `Ask`, `Cancel`, `Connect`, `Home`, `Phone`, `SignedIn`, `SignOut`, `DropStaleKeys`, `Addresses`, `Speak`, `Rename`, `Renumbered` | `Wire.perform` | whole, `life_tests` |
| `Proxies` | `Wire.perform` | whole, `proxy_life_tests`, `web_life_tests` |
| `Ping`, `CheckConnections` | `Wire.perform`, `check_connections` | whole, `host_tests` |
| `Idle`, `Settings` | `Wire.perform` | whole, `loop_tests` |
| `Cache`, `Fetch`, `Files` | threads | whole, `life_tests`, `life_day_tests` |
| `OpenNew` | the disk | whole, `life_tests` |
| `Media` | the players | whole, `life_tests`, `long_tests` |
| `Voice` | the recorder | whole, `life_day_tests` |
| `Decode` | the animator or the readers | whole, `life_day_tests`, `long_tests` |
| `MoveAgain` | the animator | part, `alone_tests` |
| `Focus` | `ask_windows` | whole |
| `Announce` | `ask_windows` | part, `chosen_tests`: the words. What a screen reader says is checked by hand |
| `Copy`, `Take`, `Paste` | `copy_out` | whole, `life_day_tests` |
| `Unlock`, `Secret` | `compute` | part, `pictures_tests`, `password_tests` |
| `Browse` | `browse` | whole, `web_life_tests` |
| `Reveal` | `browse` | whole, `life_day_tests` |
| `OpenFile`, `FindPrograms`, `OpenWith`, `OpenOther` | `browse` | part, `opening_tests`, `app_tests` |
| `Front`, `Badge`, `Bounce`, `Notice`, `AskNotices` | `Host.perform` | taken |
| `OpenFiles`, `AskMicrophone` | `Host.perform`, `Host.hear` | none. `life_day_tests` takes them out and gives the answer itself |
| `AskFolder`, `AskPlace`, `ChooseProgram`, `Full`, `TakeBack`, `LookNotices`, `NoticeSettings`, `OpenMicrophoneSettings` | `Host.perform` | none. That the state asks: the tests of each section |

## What stays open

- **`copy_out` needs `mac.Clipboard`.** A test gives it `mac.Clipboard.Own(name)`, a real pasteboard of its own, and never `Clipboard.Live`, which is that of the person. A text field of `ui` itself, such as the one for the search, does not ask `mac`: a test must not press Cmd+C, Cmd+X or Cmd+V in it.
- Everything with a real Mac around it is checked by hand: panels, notifications, the Dock, menus, Now Playing, files dragged in from Finder, the microphone.
