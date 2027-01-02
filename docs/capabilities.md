# What a person can do

Everything Telegram Desktop 7.6 (commit `9c7a5c6e29`) offers on macOS, as 5,691 lines in 70 sections. Bloodgram is complete when each line is ticked or says why it is left out; version 0.0.1 needs only what [release.md](release.md) names. `tools/coverage` counts the other half: requests, updates and kinds of values.

Each section has a page of its own, so that two owners never edit the same file. A line names the ability, its milestone from [plan.md](plan.md) and the place in the original, below `Telegram/SourceFiles`:

```
- [ ] Mark all chats of an account as read, except muted if not counted; asks above 1000 messages (M4, `menu/menu_mark_as_read.cpp:197`)
```

Tick a line when a person can do it in Bloodgram. To leave one out, keep it and add `Left out:` with the reason. This counts what is done:

```sh
grep -rh '^- \[x\]' docs/capabilities | wc -l
```

## Sections

In the order to build them. A section is a folder and a namespace in `app`, with one owner. "Needs" names the sections whose code or screens it uses; each comes earlier in the table. "Lines" is the original's code in thousands, shared out by where the abilities of each file went: good for comparing sections, not for planning days. Owners are the threads in the plan. The others are open.

| | Section | Holds | Needs | Abilities | Lines | Milestone | Owner |
|---|---|---|---|---|---|---|---|
| 1 | [shell](capabilities/shell.md) | Start, windows, columns, quit |  | 42 | 17 | M1 | state |
| 2 | [data](capabilities/data.md) | Updates, the store of chats and messages, local files, cache and its limits | shell | 25 | 11 | M1 | state |
| 3 | [transfer](capabilities/transfer.md) | Uploading and downloading files, automatic download | data | 36 | 20 | M1 | media |
| 4 | [intro](capabilities/intro.md) | Sign in | shell, data | 54 | 12 | M1 | sign in |
| 5 | [message](capabilities/message.md) | How one message looks and acts: text, links, replies, previews, service messages | data | 95 | 31 | M2 | chat |
| 6 | [chat](capabilities/chat.md) | The list of messages: load, scroll, jump, select, top bar, pinned bar | message, data | 92 | 30 | M2 | chat |
| 7 | [compose](capabilities/compose.md) | Field for writing: formats, drafts, reply, edit, suggestions while typing | chat, message | 91 | 21 | M2 | chat |
| 8 | [chatlist](capabilities/chatlist.md) | List of chats, archive, pins, unread, menu of a chat | data, shell | 137 | 26 | M2 | chat list |
| 9 | [folders](capabilities/folders.md) | Chat folders and their links | chatlist | 104 | 18 | M2 | chat list |
| 10 | [search](capabilities/search.md) | Search for chats, messages, posts; search inside a chat | chatlist, chat | 98 | 18 | M2 |  |
| 11 | [message-menu](capabilities/message-menu.md) | Menu and actions of a message: copy, delete, pin, report, who read | chat, compose | 105 | 21 | M2 |  |
| 12 | [reactions](capabilities/reactions.md) | Reactions and message effects | message | 52 | 20 | M2 |  |
| 13 | [topics](capabilities/topics.md) | Topics, saved messages by chat, direct messages of a channel | chat, chatlist | 102 | 26 | M2 |  |
| 14 | [forward](capabilities/forward.md) | Forward and share | chatlist, topics | 57 | 14 | M2 |  |
| 15 | [schedule](capabilities/schedule.md) | Scheduled, silent and self-deleting messages | compose, chat | 42 | 10 | M2 |  |
| 16 | [links](capabilities/links.md) | tg: and t.me links, opening addresses, QR codes | chat, chatlist | 146 | 16 | M2 | links |
| 17 | [media](capabilities/media.md) | Photos, videos, files, places, contacts inside messages | message, transfer | 44 | 14 | M3 | media |
| 18 | [viewer](capabilities/viewer.md) | Viewer of photos and videos, picture in picture | media, transfer | 89 | 34 | M3 | media |
| 19 | [player](capabilities/player.md) | Music and voice player | media, transfer | 47 | 14 | M3 |  |
| 20 | [emoji](capabilities/emoji.md) | Panel with emoji, stickers and GIFs | compose, media | 64 | 18 | M3 |  |
| 21 | [stickers](capabilities/stickers.md) | Sticker packs, custom emoji packs, making them | emoji, media | 134 | 30 | M3 |  |
| 22 | [send-files](capabilities/send-files.md) | Sending files, albums, captions, drop and paste | compose, transfer | 108 | 31 | M3 |  |
| 23 | [editor](capabilities/editor.md) | Photo and video editor | send-files, stickers | 78 | 20 | M3 |  |
| 24 | [voice](capabilities/voice.md) | Recording voice and video messages, dictation, voice to text | compose, player | 77 | 23 | M3 |  |
| 25 | [shared-media](capabilities/shared-media.md) | Shared media of a chat, downloads | media, viewer, message-menu | 70 | 19 | M3 |  |
| 26 | [settings](capabilities/settings.md) | Main settings, own profile, search in settings, several accounts | shell | 97 | 27 | M4 |  |
| 27 | [notifications](capabilities/notifications.md) | Notifications, sounds, exceptions | chatlist, settings | 80 | 15 | M4 |  |
| 28 | [privacy](capabilities/privacy.md) | Who sees what, blocked people, self-destruction | settings | 71 | 11 | M4 |  |
| 29 | [security](capabilities/security.md) | Passcode and lock, sessions, two-step verification, passkeys, connected sites | settings, intro | 85 | 22 | M4 |  |
| 30 | [look](capabilities/look.md) | Themes, wallpapers, colours, fonts, scale | settings, chat | 120 | 32 | M4 |  |
| 31 | [language](capabilities/language.md) | Language, translation, spelling | settings, message-menu | 51 | 13 | M4 |  |
| 32 | [advanced](capabilities/advanced.md) | Data and storage, proxy, power saving, experimental | settings, transfer | 82 | 15 | M4 |  |
| 33 | [profile](capabilities/profile.md) | Page of a person, group or channel | chat, shared-media | 112 | 40 | M4 |  |
| 34 | [contacts](capabilities/contacts.md) | Contacts, new chat, add, edit, block | profile, chatlist | 65 | 16 | M4 |  |
| 35 | [manage](capabilities/manage.md) | Make and edit groups and channels: type, link, look, linked chats | profile | 86 | 16 | M4 |  |
| 36 | [members](capabilities/members.md) | Members, admins, their rights and restrictions | manage, security | 92 | 17 | M4 |  |
| 37 | [invites](capabilities/invites.md) | Invite links, join requests | manage, links | 64 | 11 | M4 |  |
| 38 | [admin-log](capabilities/admin-log.md) | Recent actions | members, chat, message-menu | 80 | 8 | M4 |  |
| 39 | [moderation](capabilities/moderation.md) | Reports, spam, moderation | members, message-menu | 49 | 11 | M4 |  |
| 40 | [communities](capabilities/communities.md) | Communities | manage, members, chatlist | 57 | 9 | M4 |  |
| 41 | [mac](capabilities/mac.md) | Menu bar, menu bar icon, Dock, Touch Bar, shortcuts, services of macOS | shell, player, viewer | 93 | 15 | M4 | mac |
| 42 | [accessibility](capabilities/accessibility.md) | VoiceOver and use by keyboard alone | chatlist, chat | 30 | 11 | M4 |  |
| 43 | [premium](capabilities/premium.md) | Premium, boosts, giveaways, limits | settings, links, emoji | 122 | 29 | M5 |  |
| 44 | [payments](capabilities/payments.md) | Invoices, cards, receipts | message, security | 42 | 11 | M5 |  |
| 45 | [stars](capabilities/stars.md) | Stars, paid messages, paid media, subscriptions, earnings | payments, reactions | 120 | 30 | M5 |  |
| 46 | [bots](capabilities/bots.md) | Commands, keyboards, inline bots, games | compose, message, links | 161 | 38 | M5 |  |
| 47 | [web-apps](capabilities/web-apps.md) | Web apps, attachment menu, bot sign-in | bots, payments, mac | 95 | 12 | M5 |  |
| 48 | [polls](capabilities/polls.md) | Polls, quizzes, checklists | send-files, message-menu | 114 | 25 | M5 |  |
| 49 | [calls](capabilities/calls.md) | Calls between two people | profile, notifications | 79 | 16 | M5 |  |
| 50 | [group-calls](capabilities/group-calls.md) | Voice chats, conference calls | calls, members, invites | 142 | 39 | M5 |  |
| 51 | [stories](capabilities/stories.md) | Watching stories | viewer, compose, reactions | 86 | 20 | M5 |  |
| 52 | [stories-make](capabilities/stories-make.md) | Posting and managing stories | editor, emoji, stories, voice | 98 | 30 | M5 |  |
| 53 | [statistics](capabilities/statistics.md) | Statistics of channels, groups, posts | profile, stories | 39 | 12 | M5 |  |
| 54 | [broadcast](capabilities/broadcast.md) | Live streams | group-calls, stories, stars | 54 | 11 | M5 |  |
| 55 | [instant-view](capabilities/instant-view.md) | Instant View, rich pages | message, viewer, player, links | 114 | 45 | M5 |  |
| 56 | [articles](capabilities/articles.md) | Editor of rich messages and articles | instant-view, compose, send-files | 163 | 44 | M5 |  |
| 57 | [ai](capabilities/ai.md) | AI writing, agents, summaries | compose, articles, premium | 81 | 17 | M5 |  |
| 58 | [business](capabilities/business.md) | Telegram Business | settings, compose, premium | 90 | 14 | M5 |  |
| 59 | [news](capabilities/news.md) | News feed | chatlist, chat, language | 66 | 16 | M5 |  |
| 60 | [gifts](capabilities/gifts.md) | Giving, receiving and upgrading gifts, collections, wearing them | stars, profile | 101 | 23 | M5 |  |
| 61 | [wallet-keys](capabilities/wallet-keys.md) | Making, backing up, restoring and unlocking the keys of the wallet | security | 55 | 12 | M5 |  |
| 62 | [wallet](capabilities/wallet.md) | TON wallet: balance, card, send, receive, staking, collectibles | wallet-keys, gifts, links | 134 | 45 | M5 |  |
| 63 | [ton-connect](capabilities/ton-connect.md) | Connecting the wallet to apps, requests to sign and pay | wallet, links | 38 | 14 | M5 |  |
| 64 | [gift-market](capabilities/gift-market.md) | Resale, auctions, crafting, blockchain sales and offers of gifts | gifts, wallet | 127 | 30 | M5 |  |
| 65 | [widgets](capabilities/widgets.md) | Widgets drawn by bots (tgw) | bots, ton-connect, mac | 40 | 34 | M5 |  |
| 66 | [export](capabilities/export.md) | Export of data | settings, chat | 51 | 26 | M5 |  |
| 67 | [passport](capabilities/passport.md) | Telegram Passport | security, links, send-files | 47 | 12 | M5 |  |
| 68 | [cli](capabilities/cli.md) | Command line and control by scripts | advanced, folders, look, notifications | 73 | 8 | M5 |  |
| 69 | [support](capabilities/support.md) | Support mode | chatlist, compose, search | 25 | 4 | M5 |  |
| 70 | [bundle](capabilities/bundle.md) | Installing, updating, first start, changelog | shell, mac | 36 | 10 | M6 |  |

## What the cut has to know

**Some milestones reach into others.** A line carries another milestone than its section when it is needed earlier or can wait. Logging out is in `settings` and belongs to M1. Muting a chat is in `notifications` and belongs to M2, with the list of chats.

**Shared parts come first.** These serve several sections and should be built once:

| Part | Used by |
|---|---|
| The page renderer of Instant View | `instant-view`, `articles`, rich messages in `message` |
| The canvas of the photo editor | `editor`, `stories-make`, `stickers` |
| The table of rights | `members`, `communities`, `admin-log` |
| The list of people with search and selection | `contacts`, `members`, `forward`, `privacy` and most boxes |
| The table of links | `links`; every section adds its own rows |
| Undo with a countdown before the request goes out | `chatlist`, `message-menu`, `stickers`, `stars` |

**Large sections can be split at a heading** when their owner starts: `articles` (blocks, tables, keys), `bots` (using a bot, running a bot), `group-calls` (voice chats, conference calls), `wallet` (money, staking, card and collectibles), `stickers` (panel, making packs), `gift-market` (resale, auctions, crafting), `premium` (Premium, boosts and giveaways), `stars` (balance, earnings, affiliate programs).

**Things that are easy to miss:**

- The wallet can lose money. Logging out warns about keys without a backup, and that warning has to be there when the wallet is.
- Passkeys do not use the sheet of macOS: the original has that code switched off. It uses a QR code with Bluetooth, or a security key.
- The server can force two screens after sign-in: new terms of service, and an email for sign-in codes.
- A local program can control Telegram Desktop through a socket, after two questions. The commands are in `cli`.
- Widgets of bots are web pages with scripts in a process of their own.
- Quitting waits: for drafts to be saved, for paid reactions that can still be undone, and it asks while files are on their way.

**Not offered on macOS, and therefore not listed:** starting at login, settings for the Dock icon and a one-colour menu bar icon, downloaded spelling dictionaries, silence during Focus.

## How the list was made

Sixteen readers went through the 1,930 source files that are not tests or for other systems, looking for menus, buttons, phrases, keys and handlers. They wrote 9,719 lines, and each file is either cited or was put aside with a reason, some of the plumbing by its name alone. Fourteen passes then merged doubles; no line was dropped without naming the line that covers it or the reason. Long files were read around those places, not from top to bottom, so an ability without a phrase, menu or handler of its own can be missing. Add it when you find it.
