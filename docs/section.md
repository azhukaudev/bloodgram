# How to build a section

A section is one part of the program, such as the search or the list of chats: a folder and a namespace in `app`, with one owner. [architecture.md](architecture.md) says why it is built this way, [capabilities.md](capabilities.md) which sections there are and what each has to do.

Read [the first version of the search](first-search.md) before you write. It is a whole section in 87 lines, with a field, a timer, a request and a list. Copy it.

## The parts

```blood
namespace search

pub struct State { .. }        // what only this section needs: a scroll position, ids. Never a name or a message
pub enum Msg { .. }            // what a person did, and what time did
pub enum Then { .. }           // only if it asks for something: what to do with an answer

pub fn on(mut s: State, mut d: data.Store, move msg: Msg, mut out: app.Out)
pub fn got(mut s: State, mut d: data.Store, then: Then, a: net.Answer, mut out: app.Out)
pub fn draw(s: State, a: app.State, at: app.At, mut v: ui.View<app.Msg>)
```

`draw` gets its own state, and the whole program to read: `a.data(at)`, `a.pack`, `a.look`. It changes nothing.

`at` says where the section stands: which account, and which window. Give it back in every message: `.Search(at, .Chosen(peer))`.

Three more parts are for the few that need them. [`app/chat`](../app/chat/chat.blood) has them all.

| Part | Take it when |
|---|---|
| `heard(mut s, d, news)` | you keep something for each message or chat, such as its height. A section that only shows data needs nothing: `draw` reads the store |
| `settle(mut s, d, host, size)` | you must know how large your text is before you draw it: `parts.text.lay(host, ..)`. Runs after every `on` and `take`, so do only what can be seen |
| `seen(mut s, mut d, active, things, mut out)` | something happens because a person can see it: reading, loading more |

## Add it to the program

1. Make `app/NAME/NAME.blood` with `namespace NAME`.
2. In `app/app.blood`: one line in `State` and one in `Msg`. In `app/take.blood`: one arm in `State.sort`, and if it belongs to one account, reset it in `.Account`. If it has `got`: one line in `Then` in `app/out.blood` and one arm in `take`.
3. If it has `heard`, `settle` or `seen`: one line in `State.follow` or `State.settle` in `app/settle.blood`, or in `.Seen` of `take`.
4. Call `draw` from the section that has room for it. `app/shell` has the columns.

These lines are the only ones you change outside of your folder. When two pull requests meet there, keep both.

## A row at the top of a window

macOS draws its three buttons over the upper left corner of what we draw, and no test without a window shows them. A row that begins there takes `shell.lead(a, at, PAD)` as its space on the left: behind the buttons, or `PAD` when something else stands before it. `app/shell/lights_tests.blood` looks at every such row; add yours.

## Add a page to the settings

A page of the settings is a section like any other: a folder, and its lines in `app/app.blood` and `app/take.blood`. Only step 4 is different. Nobody calls its `draw`, it gets one line in `pages()` of [`app/settings/settings.blood`](../app/settings/settings.blood):

```blood
Page { key: "privacy", name: lng.settings_section_privacy, symbol: "lock", begin: .Some({ move at => .Privacy(at, .Opened) }), draw: .Some(privacy.draw) }
```

| Field | |
|---|---|
| `key` | Its name in the program. `.Settings(at, .Chosen("sessions"))` opens the page from anywhere |
| `draw` | `fn(a: app.State, at: app.At, mut v, mut seen: app.Seen)`, the page below its title. It takes its own state from `a`. Leave it out if the section opens a panel of its own over the window, as the proxies do |
| `begin` | The message that the section gets when the person chooses the page. Ask the server there |
| `value` | `fn(a, at) -> str`, what is set now. It stands at the end of the row |
| `within` | The key of the page that leads to this one, as "privacy" leads to "sessions". It then has no row in the list: the page above draws the row with `settings.leads("sessions", a, at, mut v)`, and back goes there |

The place in `pages()` is the place in the list; keep the order of `BuildSectionButtons`. The way back, Esc, the arrows, the title, the button that closes and a small window are the frame's. [`app/look`](../app/look/look.blood) is a small page to copy.

The settings are a box over the chats, 418 points wide inside, and all of a window below 460 points, which can be as narrow as 332. The box is as high as its page:

- A page that scrolls is `v.scroll(key, ui.Box { h: .Hug, max_h: settings.room(a), .. })`. A `v.list` counts its height itself, up to `settings.room(a)`.
- What waits, is empty or has failed is `settings.least(a)` high, so that the box does not jump.
- The box has the colour `surface`. A row under the pointer takes `border`.
- `settings.valued(key, name, value, msg, a, mut v)` draws a row that says what is set now and sends a message of yours. Without a value it waits for the server.
- `settings.page_id("privacy")` is where the page stands, for `out.focus` and for tests.

A section with pages of its own that are no settings takes the same box: `settings.frame` in [`app/settings/frame.blood`](../app/settings/frame.blood), and its line in `State.has_frame`.

## Ask the server

```blood
let ticket = out.ask(tl.rpc.contacts.Search { q: tl.Str.of(q), limit: LIMIT }) { f => .Search(.Found(f, q.clone())) }
```

The answer comes to `got`, and `a.read(f)` gives the type that this request has, or fails with the error of the server.

- **Who asks, waits.** The request is cancelled when its place closes. Keep the ticket if you want to call `out.cancel(ticket)` sooner, or to see that you have asked already.
- **What more than one section wants belongs to `data`,** and so does everything that changes something on the server: marking as read, pinning, deleting. Such a request goes on when the window is gone. Add what you need in a file of your own, `app/data/NAME.blood`, with one variant in `data.Then`, and tell the owner of `data`. A change to what is there already is for that owner.
- Send what the original sends: the same flags, limits, delays, and order. Name the place in a comment, as `/// kSearchRequestDelay`.
- `out.ask(q, { f => .. }, ticket)` makes the server wait for another request of yours.
- Lost connections are the business of `mtp`, flood waits and moves to another data centre that of `net`. A section has no code for them. Only where a person waits and has to hear about it, as with a password: `out.try_ask` gives you `FLOOD_WAIT_X` at once, as `handleFloodErrors` does.
- People and chats in an answer go into the store at once: `d.add_people(x.users, x.chats)`.

## A chat, or a part of it

`data.Room` is a chat as a whole, `Room.whole(peer)`, or a part of it: one topic, or in the chat with oneself what was saved from one person or chat, `.With(who)`. The messages lie once, in the chat, and a room has only their ids. So a section that shows a message always reads `d.message(peer, id)`, and a change reaches each room that has it.

- `Store.forums` has the topics of each group, sorted in `order`, the first row last, as in the list of chats. `d.topic(peer, id)` is one of them. The first page comes by itself when the group is in the list.
- `m.topic()` is the topic of a message, only right in a group with topics. "General" is `data.GENERAL`, and the server names it nowhere.
- A supergroup shows the messages of the basic group that it was before above its own: `app/data/old_group.blood`. Such a row has the number `data.OLD + id`, below 0. Inside `chat` that number goes with the supergroup. Whoever else is told of the message gets `d.source(peer, id)`: the old group and the number there. `.Show` with the old group opens the supergroup at the right row.
- `.Show` with `Spot { part: .Topic(root) }` opens a topic. The chat and the field have `s.room()`; `d.part_for(room, peer, id)` keeps a person in the topic who goes to a message of it.
- The comments of a post, and the answers to a message of a group without topics, are such a room, too: `app/data/threads.blood`. `Store.open_comments` asks the server about it, and from then on `d.is_thread(room)` is true and `.Show` with `Spot { part: .Topic(root) }` opens it. It has no `d.topic`, so no name, menu, draft on the server, mentions or pinned messages. `d.ids_in` puts the message that it is about on top, and `d.unread_here` and `d.unread_at` work as in a topic.
- A click on a group in a list of yours: `.Topics(at, .Opened(peer))` if `d.shows_topics(peer)`, else `.Show`. The first opens the list of the topics in place of the chats (`app/topics`), and beside it what the person had there last. `d.view_flat(peer, false, mut out)` tells the server that the person goes by topic; a click on a topic says it.
- Numbers: `d.badges(peer, now)` is for the row of a group and counts its topics, `d.topic_badges(peer, root, now)` for one topic, `d.waiting(peer, now)` for a folder or the archive, and `d.waiting_messages(peer)` for the Dock.
- What a person begins or sends belongs to a room: `d.forwarding`, `d.send_text`, `d.send_files`, `d.forward`, `d.refusal_in`. In a chat give them `s.room()`. What stands in a field, `d.draft` and `d.edited`, goes by a `data.Field`: `room.field()`, or `room.plans()` for the one below the planned messages. The field itself knows it: `s.key()`. `s.peer` is for a message by its number and for what the whole group has.
- A new request of an open chat that can name a topic (`top_msg_id`) has to, and gets a line in `strays` of [`app/chat/topic_tests.blood`](../app/chat/topic_tests.blood). What cannot do that yet is not shown in a topic: `s.part == .Whole`.
- Saved messages by chat: `d.part_count(peer)`, `d.part_at(peer, i)` and `d.more_parts(peer, mut out)` are the rows of the list, for topics and for `d.me` alike. `m.saved_from(d.me)` is where a message came from, `d.saved_title(pack, who)` its name there. A request that has `saved_peer_id` gets `d.saved_in(room)`. Nobody writes to such a part, so it has no field and no draft.

## Keep a value

A setting, recent searches, a draft: what has to be there after a restart is declared in your own file, and read and written through `out`. You see no files, keys or threads.

```blood
@derive(std.Json, Copy) pub struct Look { pub is_light: bool = false }
pub const LOOK: disk.Kept<Look> = disk.Kept { name: "look", of: .Program, first: Look {} }

let look = out.kept(LOOK)                  // always a Look; `first` when nobody has set it. In `draw`: a.out.kept(LOOK)
out.keep(LOOK, Look { is_light: true })    // written one second later, and when the program ends
```

- `.Account` belongs to the account of `out.at` and goes when it signs out. `.Program` is one for all and can be read before the passcode is typed, so it holds no secrets.
- Do not copy the value into your state: two windows would disagree. A small one is read in less than a microsecond.
- Give every field a default. A field that is new, gone or has another type now falls back to its default, and the rest stays. Never use a `name` again for something else.
- Everything stays in memory, and a change writes the whole value. Media, and lists without an end, do not belong here.
- `draw` has no account of its own in `a.out`: read a value of an account with `a.out.values.get(MINE, at.account)`.
- A test needs no files. A restart is a new `Drive` with `d.s.out.values` of the old one.

## Other things you will need

| | |
|---|---|
| Show a chat, here or in a new window | `out.effects.push(.Show { at: out.at, peer })`, `.Open { account, peer }`. Both take `spot: app.Spot { message, part, text }`: where it opens, and what its field begins with |
| Say what the chat that is open now is for the new one | `.Show { .., way: .Step }`: the button and Esc in the new chat go back to it (`app/way_back.blood`). `.Jump` for a click that leads to one message somewhere else. Without `way` nothing leads back: that is for a choice in a list. Take what the call in the original says (`SectionShow::Way`). A window that already shows that chat needs none |
| Wait | `out.later("search", 900, .Search(out.at, .Stopped))`. The same name replaces the timer; `out.never("search")` drops it. It ends with its place |
| Give a field the keyboard | `out.focus(.Main, id)`, where `id` is `app.root().child(..)` with the keys of `draw` down to the field. It may be a field that the next picture brings |
| Add an account, sign out | `State.add_account()` in `app`, `out.effects.push(.SignOut { account })` |
| Read the clipboard, open a page | `out.effects.push(.Paste { at: out.at })` comes back as `Input.Pasted`; `.Browse { url }` |
| Open an address, wherever it stands | in `draw` `.Links(at, .Clicked(links.Click { url, is_hidden, from, has_cmd }))`, elsewhere `out.open(links.Click { .. })`. It asks, refuses or opens; you get nothing back. `is_hidden` when the text says something else, or for a button |
| Let the person choose chats or people | `out.choose(choose.Ask { title, goal: .. })`: a search, one or several, rows of your own, a most. Add your use to `Goal` in [`app/choose/goals.blood`](../app/choose/goals.blood): who is hidden, who is refused and why, and what happens with the answer |
| Tell another section something | `out.effects.push(.Say(msg))`, in the same turn |
| Copy a text | `out.effects.push(.Copy { at: out.at, text })` |
| Say what is over in a moment | `out.note(lng.link_copied.now(a.pack))`. `out.note_with(app.Note { .. })` has a button, a countdown and its own time |
| A setting of the server, `help.getAppConfig` | `d.config.int("quote_length_max", 1024)`, with the default that stands beside the getter in `main/main_app_config.cpp` |
| A proof that the person knows the password of the account | `out.prove(about, password) { f => .. }`, with what `account.getPassword` said. The answer is for one request. `out.new_password` for a new one. In a test `d.compute()` does the work |
| The time | `out.date` is the server's, in seconds; `out.now` only goes forward, in nanoseconds. Never ask the system |
| A random number for the server | `out.random()` |
| A message of the store | `d.message(peer, id)`, `d.between(peer, from, till)`. They are lent: use them and let go |
| More messages of a chat | `d.load_older(peer, mut out)`, `d.load_newer(..)`. Call them as often as you like: they ask once, and not when nothing is missing. `chat.last()` is the range that is known; `chat.has_end()` is false when newer messages are missing behind it |
| Tell the server what was read, or delete | `d.read(peer, till, mut out)`, and for a button the message `.Data(at, .Delete { peer, ids, for_all })`. They keep the delays and the order of the original |
| The note of a fact checker under a post | `factcheck` of `m.more`. Without a text it has still to come. The store asks for those that the loop sees on the screen |
| What is said about a message | `d.comments(peer, id)`: how many, who wrote last, if some are new, and the group they are in. Without a group they are answers in the same chat. `Store.open_comments(peer, id, mut out)` shows them, or says why not |
| The official adverts of a channel | `d.adverts(peer)` and `d.advert(peer, id)`, after `Store.ask_adverts`. They are over after five minutes, and `News.Adverts` says when they come or go. Each has a `Message` of its own for its words and its picture, but it is in no list of messages: `data.is_advert(id)` |
| Somebody wrote just now, for a sound or a note | `News.New` in `heard`. `News.Newer` says only that messages came behind the known ones, and that can be a page |
| A phrase | `lng.connecting.now(a.pack)`. No text of ours in the code |
| Colours | `a.look.colors()` for `ui`, `a.look.tint(.Link)` for a colour with a meaning, `a.look.kit()` for `ui.kit`, `a.look.ink()` for `parts.text.paint`. Which one when: [look.md](look.md) |
| Know what is on the screen | in `draw`: `seen.within(v)` in the list, `seen.mark(v, thing)` in each box. What is in the list and does not fit into it is not seen; what stands beside the list does not mind it. `Thing` is in `app/seen.blood`; add a kind if yours is missing. `draw` takes `mut seen: app.Seen` last then |
| Send a photo, a file or an album to a chat | `data.send_files(mut d, peer, groups, reply, mut out)` with a `files.Order` and a text for each. A thread makes the photo or finds out what the file is, then the message stands in the chat, then it is uploaded and sent. In a test, `d.make()` does the work of the thread |
| Ask the person for files | `out.effects.push(.OpenFiles { at })`; the answer comes as `Input.Chosen`. In a test, `d.choose(["/a.jpg"])` answers with files that lie in `d.files` |
| Send only the bytes of a file, for a request of yours | `transfer.send(mut out, file) { f => .. }` with a `transfer.Parcel`. The answer is what the next request needs: a `Vec<tl.InputFile>` with the file and, if it has one, its thumbnail. An error if it did not work. `out.cancel(ticket)` stops it. In a test, `d.files` is the disk |
| The photo or video of a message | when you place it: `transfer.shape_in(m)` and `transfer.laid(w, h, most)`; `transfer.pixels(m)` is none if it cannot be shown yet. In `draw`: `transfer.photo(a, at, peer, m, key, size, corners, mut v, mut seen)`, which fills any box. A photo loads by the rules of automatic download and shows how far it is; of a video only the still loads. A click loads a photo, stops it, or opens the viewer: `transfer.press(peer, m, mut out)` |
| Play the video of a message | `transfer.video_in(m)` says if it can play. `transfer.play_video(mut a, peer, id, options, mut out)` gives a player its number, and `a.transfer.stop_video(player, mut out)` ends it. Tell it things with `Effect.Media { id, call }`; what it says comes to `app.act` as `Input.Media`. In `draw`, `seen.film(player)` is its picture. See [`app/viewer/film.blood`](../app/viewer/film.blood) |
| The photos and videos of a chat, one after the other | `d.look_shared(peer, id, mut out)` on every turn: it asks the server for what is missing around `id`. Then `d.shared_near(peer, id, by)` and `d.shared_number(peer, id)` |
| The page of a person, a group or a channel | `out.effects.push(.Profile { at, room: data.Room.whole(peer) })` |
| A name in a note of the service, or whom a message is from | `profile.visit(d, pack, from, peer, mut out)`: a channel or a supergroup opens, or the person reads why not. All others have a page. `from` is the chat that is open |
| Whether the list of chats is there | not if `a.hides_list(at)`: below 712 points, or 640 without folders at the side, there is one column, and a chat stands in front of the list. `a.shell.side_size(a.shown(), a.out).w` is how wide the list is, and `a.shell.columns(..)` counts the columns |
| The bar of what plays | It lies over everything right of the list, and in one column over the list too. The box of a chat or a page leaves the room with `pad: shell.under(a, at)`, and `chat_size` and `page_size` are without it. A place that you count from the top of a chat needs `shell.bar(a, at)` more; one in the list of chats begins at `shell.list_head(a)`, not at `shell.head(out)` |
| Whether a page stands in the place of a chat | `a.is_covered(at)`. Nobody sees that chat then: it gets no keys, no paste and nothing that is dropped. What is placed at the right edge of a chat starts from `a.chat_end(at)`, not from the width of the window |
| The face of a person or a chat | in `draw`: `transfer.face(a, at, peer, key, side, mut v, mut seen)`. It loads what can be seen, and shows the letters of the name until then |

## Test it

A test drives the whole program without a window, a network or a clock:

```blood
test "a name is looked up once the person stops typing" { provide { ui.WindowHost, parts.text.Shaper.Live, std.sys.SystemEnv } {
    let at = app.At {}                                 // the first account, the main window
    let d = app.Drive.with_chats(3)                    // signed in, with three chats
    defer d.close()
    d.say(.Search(at, .Typed { text: "ann" }))       // or d.click(.Main, 150, 20)
    d.wait(899)
    assert d.asked<tl.rpc.contacts.Search>().is_none()
    d.wait(1)
    assert d.answer { q: tl.rpc.contacts.Search =>     // finds the request by its type
        assert q.limit == 5
        tl.contacts.Found { my_results: [], results: [app.fake.peer(50)], chats: [], users: [app.fake.user(50, "Ann")] }
    }
    d.save(.Main, "search")
} }
```

- `Drive` ([drive_tests.blood](../app/drive_tests.blood)): `say`, `take`, `wait`, `asked`, `answer`, `refuse`, `waits`, `turn`, `click`, `press` and `hover` (a box by its id), `point`, `light`, `wheel`, `key`, `typed`, `save`. The state is `d.s`.
- What a server says is in [fake_tests.blood](../app/fake_tests.blood). Add what you need.
- `provide { parts.text.Shaper.Fixed }` is enough when a test neither draws nor clicks, and it is faster.
- Test what the server gets: the fields of the request, that it goes out once, and that it stops when its place closes. `refuse` tests the error.

```sh
blood test app -k 'stops typing'                       # one test, about 7 seconds after a change
REDGRAM_PICTURES=/tmp/pictures blood test app          # writes the pictures of d.save
REDGRAM_LOOKS=1 REDGRAM_FAULTS=1 blood test app/NAME --show-output   # says what is wrong in them, three looks each
```

`assert d.clean(.Main) == ""` at the end of a test lets `ui` look over the window, in three looks: words that are pale or cut, boxes on top of each other, buttons that are too small, a list that the wheel does not move. Give each new page one. What is right although a rule complains has a line with its reason in `EXCEPT` in [faults_tests.blood](../app/faults_tests.blood).

`data` is also compared with the original: seven made-up servers lose, delay and refuse things, and we have to ask the same at the same time (`the same requests as the original`). If you change the order of its requests, record others with `app/original/seeds.sh 11 12 13 14 15`. It needs the lab and about a minute for four of them.

Look at the picture before you open the pull request, and put it into the text. [look.md](look.md) says what to look for.

## Traps

- A closure for `draw` or `out.ask` cannot take a value away from outside. Clone it, or make it inside.
- `v.on_input_masked` belongs to the box that was closed last: it stands *behind* the list or the box, not in it.
- `draw` of a window is a stack. What lies over a whole window goes there, in `app.draw`: only the first box of the window has its size.
- `ui` fades by the real clock, not by that of `Drive`. What comes or goes with `fade_enter` or `fade_exit` stands still at its first moment in a picture, unless the test lets half a second of real time go by before `d.save`, with turns in it, as `faded` in [pictures_tests.blood](../app/transfer/pictures_tests.blood) does.
- Give rows a key that stays: `v.row_ix(peer.raw, ..)`, not the number of the row.
- After a click `ui` needs up to three turns. `d.click` and `d.wheel` do them; after `d.say` call `d.turn()` yourself if the screen matters.
