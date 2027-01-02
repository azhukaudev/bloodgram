# Plan

**First 0.0.1.** [release.md](release.md) has the short list of what it still needs. It goes before everything else on this page.

The lead thread keeps this file current. Status: `todo`, `active`, `done`.

A work item belongs to one thread, and that thread is the only one that edits its folders. It ends with a pull request that the lead checks and merges.

## Step 1: answers and foundations

The four prototypes (`state`, `chat`, `media`, `mac`) have answered; [architecture.md](architecture.md) has the result. Their owners now build the real parts.

| Owner | Folders | Next | Status |
|---|---|---|---|
| State | `app` (the loop), `app/{shell,net,data}`, `docs/section.md` | goes on as Message menu in step 2 | done |
| Disk | `app/disk`, accounts and keys in `app/net` | goes on as Search in step 2 | done |
| Chat | `pkg/parts/{text,writing}`, `app/{message,chat,compose}` | answers, "Forwarded from", albums, the bar of pinned messages and Escape are done; now the head of a chat, then the list of all pinned messages, then answering with selected words | active |
| Media | `native.{image,media,audio}`, `pkg/parts/{pictures,video}`, `app/{transfer,media,viewer}` | the player in the viewer and the videos in the chat are done; now a cache for them, then videos that play in the chat without sound | active |
| Network | `pkg/mtp`, `native.web`, `app/proxies` | the rotation, the links and the QR codes of proxies, several at once and a link dropped on the window are done; "Prefer IPv6" is M4, the proxy in the window after a crash M6 | done |
| Generators | `tools/codegen`, `pkg/{tl,lng,emoji,parse}` | goes on as Links in step 2 | done |
| Mac | `pkg/mac`, `app/host.blood` | goes on as Reactions in step 2; the rest of `mac` is M4 | done |
| Capabilities | `docs/capabilities`, `tools/coverage` | | done |

## Step 2: a signed-in client

[capabilities.md](capabilities.md) cuts the program into 70 sections, in the order to build them.

| Milestone | A person can | Sections |
|---|---|---|
| M1 Sign in | start, pick a language, sign in with a number, code, password or QR code, against a scripted server | 1 to 4 |
| M2 Read and write | see the chat list and folders, read and search chats, write, edit, reply, forward, react, delete | 5 to 16 |
| M3 Media | see and send photos, video, voice, files, stickers, GIFs; the viewer; the player | 17 to 25 |
| M4 Around the chat | change settings, manage profiles, groups, channels, privacy, sessions, notifications, themes, several accounts | 26 to 42 |
| M5 The rest | bots and web apps, payments, calls, stories, instant view, polls, statistics, export, passport, wallet | 43 to 69 |
| M6 Release | install a signed bundle and use it for a week | 70 |

The skeleton of `app` is on `main`, so sections can start. One owner builds one section after the other.

| Owner | Sections | Status |
|---|---|---|
| Sign in | `intro` is done but for passkeys; then `settings`: its frame, the look with the scale, the language, signing out and the signed-in devices with the name of this one are done; the question about a new sign-in, the page for privacy and choosing who sees what, the exceptions of those rules and blocked people too; `profile`: the page of a person, a group or a channel is done; so are blocking, joining and leaving from there, and names, pictures and mentions lead to it, and the lists of members and of groups in common are done, and one's own profile from the main menu; so are the widths of the third column and of the list of chats; now the main menu as a drawer from the left with the accounts in it, then changing name, bio, usernames and photo | active |
| Chat list | `chatlist`, the mute lines of `notifications` and the archive are done but for a window of its own; `folders`: the store, the tabs above the list, putting a chat into a folder, making, changing and deleting folders, the menu of a tab, their order, the page in the settings and albums in the preview of a row are done; so are adding a shared folder by its link and the bar about new chats in it, and links of one's own; so are the archive in the main menu, the folders at the side and dragging a chat onto a folder; and what is held over a folder or a chat opens it, and files and messages drop on a chat or topic of the list, and the name of a chat on a folder, and a folder is offered after joining; so are the folders and the profile in the menu of recent chats, and the folders stand at the left from the start; now the menu of folders in the box that picks chats, then new groups, channels and contacts | active |
| Links | `links` and `app/choose`, the one list to choose chats and people from, are done; `forward`: choosing, a comment, hiding names, changing one's mind, sending without a sound, the folders in the list, dragging onto a chat, the button beside a post and copying its link are done; `send-files`: making a file ready, uploading and sending it, the button, the box for it, dropping, pasting and stopping an upload are done; how far it is and the question before quitting are done, too; files go out later as well, and long texts as a file, the box shows what they answer, a photo can be hidden or destroy itself, a removal can be undone, the photos have an order, a file can be replaced and renamed and has its own words, and the caption can stand above; so are videos as videos, GIFs and songs with their title, and a sound file as a voice message, and folders and files as one ZIP, and the menu of the button; now the files of an edited message | active |
| Search | `search`: the menu of a found message, the search inside a chat, the list of what was found there and searching in pinned messages, hashtags, the calendar of a chat with its months and years and searching in a topic are done; the pictures behind the days, who wrote it, groups and messages that open by topic, the calendar among pinned messages all members of a group to choose from and a click on a hashtag, too; so are the places to search in, with their menu, and hashtags in the texts of a profile; so are public posts with a hashtag, and the search and the calendar in the old group behind a supergroup, and the tags of Saved Messages; now the tags on a message itself | active |
| State | `message-menu`, what the server announces, the full info of a chat and of a person, delivery reports and how requests name people are done, and channels that hide their old messages; so are who is online, changes of members and rights, the time spent on posts, the pause during a SIM check, and messages that delete themselves; and who wrote for a channel; `topics`: the store, a chat that shows a room, opening one, the link of a message and their list are done; so are their notifications, one column in a narrow window the menu of a topic with its name, pins and deleting, and making one; so are the names of topics between messages; so is the order of pinned topics; so are the messages of the old group behind a supergroup, and Saved Messages by chat with the menu of each, and the notes of fact checkers in the store; now comments | active |
| Reactions | `reactions`: under messages, the strip above the menu of a message, the double click and the buttons at the corner of a message, who has reacted, their pictures on a reaction and taking reactions away as an admin are done, and custom emoji that move on a reaction and in a text; so are messages of only a few emoji, several favourites, the quick one by a right click and the single emoji that moves; opening a file with another program, too; so are stickers in messages; of `emoji` the panel with all emoji and the recent ones is done; now its search, skin tones and keys, then custom emoji, stickers and GIFs in it, then the icon in the menu bar. Next use of the second stack that draws during a pull (`mac.go_on`): an open menu of the menu bar and the panel for files, where the program stands still today | active |

Three more owners work across the sections. Chat has the list of pinned messages, quoting, the button to the original, the marks on found words and the button of a bot in the pinned bar; and hashtags and people after "@" are suggested above the field, and the bars about a message have small pictures; emoji for a typed word and the small picture in an answer; the page of a link above the field, too, and the styles of a text with its links and dates; so are the options of a link's page, words above a photo and the page of a link in a message; so are who and when beside a message; now phone numbers, cards and dates in a text, then comments. Media keeps what was watched, videos play in the chat, and a message has a small picture for the lines about it; so is the store for downloads, and GIFs play; a file has its bubble, and a click opens it; videos with a chosen picture play under the pointer; so is the page for file confirmations, and the line and the menu of the viewer; now its caption. Network has the proxies in the settings and on the window, and the store for messages that go out later and a calendar; so are the box for the time and the list of what waits; and silence as the rule with the bell of a channel, and the timer of a chat with its mark in the list; and why a person cannot write somewhere, and writing as a channel, and the buttons in place of the field, and the others see that one types; so are the buttons to unread mentions and reactions; so are voice messages in the chat, the bar of what plays, round videos and songs in the chat, and the media keys. The window draws while its edge is pulled (`mac.go_on`).

The program has an `api_id` of its own, and [bundle.md](bundle.md) says how to make one that a person can sign in with.

## Known holes

| What | Where it goes |
|---|---|
| Much has never met the real servers: [release.md](release.md) has the list | by hand, step by step |
| The buttons of the window keep their room in full screen, where they are not shown: `ui` does not tell | `shell` |
| Search does not ask for sponsored chats, because it cannot show them yet | Search, its last part |
| Libraries for calls (tg_owt, tgcalls, tde2e) are not built | before `calls` |
| `native.crypto` lacks RSA OAEP | before `passport` |
| The native archives contain the home folder of the machine that built them | `bundle` |
| macOS asks for the camera and the microphone only if the bundle says why (`NSCameraUsageDescription`, `NSMicrophoneUsageDescription`) | `bundle` |

## Rules for the machine

- Full app builds, original builds and native library builds go through `tools/heavy`, which lets one run at a time.
- At most nine threads work at the same time. While you write, run only your own test files, and before a pull request `tools/check` with the folders that you touched. The lead runs it without names, on the join of several.
- `blood cache prune` takes packages from all other checkouts. Only the lead makes room, with `tools/tidy`.
