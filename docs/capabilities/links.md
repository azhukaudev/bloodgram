# links

tg: and t.me links, opening addresses, QR codes.

- Milestone M2, 146 abilities, about 16,000 lines in the original
- Needs [chat](chat.md), [chatlist](chatlist.md)
- Most of it in the original: `window/window_session_controller.cpp`, `core/deep_links/deep_links_settings.cpp`, `core/local_url_handlers.cpp`, `iv/iv_controller.cpp`, `boxes/connection_box.cpp`

`links.go` in [`app/links/links.blood`](../../app/links/links.blood) decides what an address does. The last arm of its `match` lists the kinds that wait for the section they lead to, and until then they say that the link cannot be opened. Whoever builds such a section gives its kind an arm of its own.

Left out until M5: articles (`iv`) and the sites that a bot signs in to (`url_auth_domains`). Both open in the browser, without a login. An address on telegra.ph always asks first, as the original does when it cannot show an article.

## Opening links

- [x] Open links of t.me, telegram.me, telegram.dog and name.t.me inside the program (M2, `core/local_url_handlers.cpp:2122`)
- [ ] Become the program of macOS for tg://, tonsite:// and ton: links (M2, `core/application.cpp:2317`)
- [ ] Open a link in the program that already runs; keep it until the passcode is entered (M2, `core/sandbox.cpp:542`)
- [x] Write an email by clicking an address (M2, `core/file_utilities.cpp:218`)
- [ ] Open links of Spotify, Steam and Happ in their programs (M2, `core/file_utilities.cpp:172`)
- [x] See that a link of an unsupported kind cannot be opened (M2, `core/click_handler_types.cpp:539`)
- [x] Open Telegram's own sites in the browser already signed in (M2, `core/file_utilities.cpp:204`)
- [ ] Read what the server says about an unknown tg:// link, and update the program when it needs a newer one (M2, `core/local_url_handlers.cpp:1997`)
- [ ] Try a setting in a small popup by a click on its tg:// link, without leaving the chat (M4, `history/view/history_view_link_preview.cpp:78`)

Still open: an address from macOS arrives as `app.Input.Link`, waits for somebody to be signed in, and opens in the main window. The bundle does not claim the names yet, and there is no passcode that it could wait for. An address from outside opens no web page, mail or other program: any web page can send us one. The original opens Spotify, Steam and Happ by name only from the web view of a bot, so that line comes with the apps of bots (M5). What the server says about an unknown link is shown; the button that updates the program comes with M6.

## Question before a link

- [x] Confirm before opening a link whose text hides another address, also in articles and Markdown files (M2, `core/click_handler_types.cpp:599`)
- [x] Open a hidden link without the question by holding Cmd (M2, `core/click_handler_types.cpp:551`)
- [x] See the domain in bold in the question before opening a hidden link (M2, `core/click_handler_types.cpp:611`)
- [x] See unusual characters of a hidden link marked, with a warning (M2, `core/click_handler_types.cpp:610`)
- [x] Copy the link, or selected text of it, from the question before opening it (M2, `core/click_handler_types.cpp:630`)

## Links to chats and messages

- [x] Open a chat by username: tg://resolve?domain=…, t.me/name, t.me/s/name (M2, `core/local_url_handlers.cpp:1925`)
- [x] Open a chat by phone number (t.me/+number), or see that the number is not on Telegram (M2, `core/local_url_handlers.cpp:696`)
- [x] Look at a chat and join it by its invite link: tg://join, t.me/+… or t.me/joinchat/… (M2, `core/local_url_handlers.cpp:1873`)
- [x] Open the person of a contact link (tg://contact), or see that the link is not valid (M2, `core/local_url_handlers.cpp:1929`)
- [x] Open one post of a public channel or group: t.me/name/number (M2, `core/local_url_handlers.cpp:746`)
- [x] Open a message of a private channel or group: tg://privatepost, t.me/c/… (M2, `core/local_url_handlers.cpp:1933`)
- [ ] Open a comment under a post by the link parameter comment, in public and private channels (M2, `core/local_url_handlers.cpp:756`)
- [ ] Open a topic or a message in it by a link, in groups and in chats with bots (M2, `core/local_url_handlers.cpp:758`)
- [ ] Open a thread of replies by the link parameter thread, in public and private groups (M2, `core/local_url_handlers.cpp:760`)
- [ ] Jump to one answer of a poll by the link parameter option (M5, `core/local_url_handlers.cpp:763`)
- [x] Open the direct messages of a channel by the link parameter direct (M2, `core/local_url_handlers.cpp:765`)
- [x] Open the profile of a chat by the link parameter profile (M4, `core/local_url_handlers.cpp:715`)
- [ ] Open a chat with its profile column beside it by the link parameter sidebar (M4, `core/local_url_handlers.cpp:571`)
- [ ] Open a shared media tab by a link: media, photos, videos, gifs, files, music, links, voice or polls (M3, `core/local_url_handlers.cpp:713`)
- [ ] Start a video at the time given in a link (M3, `core/local_url_handlers.cpp:582`)
- [x] Open a chat in a new window by the link parameter tdesktop_target=blank (M2, `core/local_url_handlers.cpp:832`)
- [x] Open a chat with a person or bot with a text already typed by the link parameter text (M2, `core/local_url_handlers.cpp:790`)
- [x] Share a page and text into a chosen chat as a draft (t.me/share/url), or see that writing is not allowed there (M2, `core/local_url_handlers.cpp:1897`)

Still open: a comment, a topic and a thread are found on the server and their message is shown, but in the whole group. They wait for a chat that shows one thread. What is shared arrives as `app.Spot.text`, and the field does not select it yet (`Spot.select`). A chat with topics cannot be chosen for sharing until topics can be shown.

An invitation that costs Stars shows its price and cannot be taken: paying comes with M5, as does the web app of a bot that checks people before they join. The card shows the letters of the chat instead of its picture, which is not the picture of a chat that we know. A chat that everybody may look at for some time opens, but nothing happens when that time is over (M4, [invites](invites.md)).

## Links that add or change things

- [x] Add a shared folder by link: tg://addlist, t.me/addlist/… (M2, `core/local_url_handlers.cpp:1877`)
- [ ] Open a sticker or emoji pack by link: tg://addstickers, tg://addemoji (M3, `core/local_url_handlers.cpp:1881`)
- [ ] Preview and apply a cloud theme by link: tg://addtheme (M4, `core/local_url_handlers.cpp:1885`)
- [ ] Preview and set a wallpaper by link (tg://bg?slug=…, t.me/bg/…), or see that the link is broken (M4, `core/local_url_handlers.cpp:1921`)
- [ ] Set a plain colour or a gradient as wallpaper by link: tg://bg?color= or ?gradient= (M4, `core/local_url_handlers.cpp:486`)
- [ ] Change the interface language by link, or open the list of languages: tg://setlanguage (M4, `core/local_url_handlers.cpp:1893`)
- [ ] Add an AI writing style by link: tg://addstyle (M5, `core/local_url_handlers.cpp:1889`)
- [ ] Finish signing in by link: tg://login?code=… (M1, `core/local_url_handlers.cpp:1953`)
- [ ] Confirm a phone number by link: tg://confirmphone (M4, `core/local_url_handlers.cpp:1901`)

## Proxies by link

- [x] Open an MTProto, SOCKS5 or web proxy by link, also when signed out, or see that the link is broken (M4, `core/local_url_handlers.cpp:1909`)
- [x] See server, port and secret of a proxy from a link, and a warning that its owner learns your IP address (M4, `boxes/connection_box.cpp:2300`)
- [x] Check the state of a proxy from a link before connecting (M4, `boxes/connection_box.cpp:2404`)
- [x] Connect to a proxy from a link (M4, `boxes/connection_box.cpp:2488`)
- [x] Share a proxy from a link or show its QR code (M4, `boxes/connection_box.cpp:2320`)

## Links to bots

- [ ] Start a bot with a parameter by the link parameter start, and unblock it if it is blocked (M5, `core/local_url_handlers.cpp:718`)
- [ ] Start a bot through an affiliate link by the parameter ref, or by a prefix of start (M5, `core/local_url_handlers.cpp:719`)
- [ ] Add a bot to a group by the link parameter startgroup, with the rights named in admin (M5, `core/local_url_handlers.cpp:732`)
- [ ] Add a bot to a channel as administrator by the link parameter startchannel, with the rights in admin (M5, `core/local_url_handlers.cpp:735`)
- [ ] Open the main app of a bot by the link parameter startapp (M5, `core/local_url_handlers.cpp:774`)
- [ ] Open a named app of a bot by link: t.me/bot/app (M5, `core/local_url_handlers.cpp:806`)
- [ ] Open the app of a bot in full screen or in the small size by the link parameter mode (M5, `core/local_url_handlers.cpp:808`)
- [ ] Open the app of an attachment bot in a chat by the link parameter attach (M5, `core/local_url_handlers.cpp:809`)
- [ ] Install a bot of the attachment menu by the link parameter startattach, or see that there is no such bot (M5, `core/local_url_handlers.cpp:810`)
- [ ] Choose the chat for the app of an attachment bot, of the kinds named in the link parameter choose (M5, `core/local_url_handlers.cpp:820`)
- [ ] Share the game of a bot to a chat by the link parameter game (M5, `core/local_url_handlers.cpp:762`)
- [ ] Create a bot managed by another bot by link: tg://newbot, t.me/newbot/… (M5, `core/deep_links/deep_links_new.cpp:202`)
- [ ] Add a bot by its invite link (tg://botinvite, t.me/botinvite/…), or see that there is no such username (M5, `core/deep_links/deep_links_new.cpp:207`)
- [ ] Sign in to a website by link: tg://oauth, or a link to the bot oauth with a token (M5, `core/local_url_handlers.cpp:1993`)
- [ ] Give Telegram Passport data to a bot by link: tg://passport, tg://resolve?domain=telegrampassport (M5, `core/local_url_handlers.cpp:1917`)

## Links to stories and calls

- [ ] Open a story by link (t.me/name/s/…), after a question about being seen, or see that it is gone (M5, `core/local_url_handlers.cpp:750`)
- [ ] Open a live story by link (t.me/name/s/live), after a question about being seen (M5, `window/window_session_controller.cpp:838`)
- [ ] Open an album of stories by link: t.me/name/a/… (M5, `core/local_url_handlers.cpp:751`)
- [ ] Join a live stream of a channel by the link parameter livestream (M5, `core/local_url_handlers.cpp:822`)
- [ ] Join a video chat by the link parameter videochat (M5, `core/local_url_handlers.cpp:824`)
- [ ] Join a voice chat with an invite by the link parameter voicechat (M5, `core/local_url_handlers.cpp:826`)
- [ ] Join a conference call by link: tg://call, t.me/call/… (M5, `core/local_url_handlers.cpp:1977`)

## Links to payments and gifts

- [ ] Pay an invoice by link: tg://invoice, t.me/$… or t.me/invoice/… (M5, `core/local_url_handlers.cpp:1941`)
- [ ] Open the Premium offer by link: tg://premium_offer, t.me/getpremium (M5, `core/local_url_handlers.cpp:1945`)
- [ ] Gift Premium to several people by link: tg://premium_multigift (M5, `core/local_url_handlers.cpp:1949`)
- [ ] Open a Premium gift code by link: t.me/giftcode/… (M5, `core/local_url_handlers.cpp:666`)
- [ ] Boost a channel or group by link: tg://boost, t.me/boost/name, t.me/name?boost (M5, `core/local_url_handlers.cpp:1957`)
- [ ] Buy missing Stars by link: tg://stars_topup?balance=…&purpose=… (M5, `core/local_url_handlers.cpp:1965`)
- [ ] Look at a unique gift by link: tg://nft, t.me/nft/… (M5, `core/local_url_handlers.cpp:1969`)
- [ ] Open a gift auction by link: tg://stargift_auction, t.me/auction/… (M5, `core/local_url_handlers.cpp:1973`)
- [ ] Open a collection of gifts by link: t.me/name/c/… (M5, `core/local_url_handlers.cpp:753`)
- [ ] Open a business chat link with its text already typed: tg://message, t.me/m/… (M5, `core/local_url_handlers.cpp:1961`)
- [ ] Write to someone for free by a link that removes the fee (parameter free), or see that it is not valid (M5, `window/window_no_paid_token.cpp:32`)
- [ ] Send Grams to a username or address with an amount by link: tg://sendgrams, t.me/sendgrams (M5, `core/local_url_handlers.cpp:1989`)
- [ ] Open a ton: transfer link in the send box, or see that its address is wrong or it has expired (M5, `core/application.cpp:1309`)
- [ ] Connect the wallet to an app or a TON site by a TON Connect link: tc://, tg://sendgrams?startapp=… (M5, `core/local_url_handlers.cpp:2082`)

## TON sites

- [ ] Open a TON site (tonsite:// or name.ton) in its own window, or see that its address is wrong (M5, `iv/iv_controller.cpp:145`)
- [ ] Select and copy the address in the header of a TON site (M5, `iv/iv_controller.cpp:177`)
- [ ] Go back and forward in a TON site (M5, `iv/iv_controller.cpp:190`)
- [ ] Zoom a TON site in, out and back with Cmd and plus, minus or zero (M5, `iv/iv_controller.cpp:243`)
- [ ] Move from one TON site to another in the same window (M5, `iv/iv_instance.cpp:1207`)
- [ ] Open links that lead out of a TON site in the browser (M5, `iv/iv_controller.cpp:338`)
- [ ] Reopen the window of a TON site at the place and size it had (M5, `iv/iv_controller.cpp:261`)
- [ ] Close the window of a TON site with Escape or Cmd+W, minimize it with Cmd+M, quit with Cmd+Q (M5, `iv/iv_controller.cpp:365`)
- [ ] See why a TON site is not shown: the web view is missing or has crashed (M5, `iv/iv_controller.cpp:326`)

## Links to pages of the program

- [x] Focus the chat search by link: tg://chats/search (M2, `core/deep_links/deep_links_chats.cpp:39`)
- [ ] Open contacts, search them or change their sorting by link: tg://contacts, /search, /sort (M4, `core/deep_links/deep_links_contacts.cpp:36`)
- [ ] Add a contact by link: tg://new/contact, tg://contacts/new (M4, `core/deep_links/deep_links_new.cpp:198`)
- [ ] Create a group by link: tg://new/group (M4, `core/deep_links/deep_links_new.cpp:188`)
- [ ] Create a channel by link: tg://new/channel (M4, `core/deep_links/deep_links_new.cpp:193`)
- [ ] Post a story by link: tg://post, tg://post/photo, tg://post/video (M5, `core/deep_links/deep_links_new.cpp:181`)
- [x] Open Saved Messages by link: tg://settings/saved-messages (M2, `core/deep_links/deep_links_settings.cpp:1720`)
- [ ] Open the list of calls or start a new call by link: tg://settings/calls (M5, `core/deep_links/deep_links_settings.cpp:1725`)
- [ ] See the version of the program by link, in the chat or in a box: tg://version (M4, `core/deep_links/deep_links_settings.cpp:385`)

## Links to settings

- [ ] Mark one control of a settings page by a tg://settings link or its parameter highlight (M4, `core/deep_links/deep_links_router.cpp:177`)
- [ ] Open the nearest known page for an unknown settings link, or see that it is not supported on desktop (M4, `core/deep_links/deep_links_router.cpp:153`)
- [ ] Open settings or the search in them by link: tg://settings, /search (M4, `core/deep_links/deep_links_settings.cpp:389`)
- [ ] Open the own profile by link: tg://settings/my-profile (M4, `core/deep_links/deep_links_settings.cpp:399`)
- [ ] Open own posts, gifts or archived stories, or create a story album by link: tg://settings/my-profile/… (M5, `core/deep_links/deep_links_settings.cpp:409`)
- [ ] Edit own name, bio, birthday, username or personal channel by link: tg://settings/edit (M4, `core/deep_links/deep_links_settings.cpp:394`)
- [ ] Set a profile photo from a file or an emoji by link: tg://settings/profile-photo (M4, `core/deep_links/deep_links_settings.cpp:528`)
- [ ] Choose an emoji status by link: tg://settings/emoji-status, tg://chats/emoji-status (M4, `core/deep_links/deep_links_settings.cpp:456`)
- [ ] Choose or reset colours, icons and gift look of own name and profile by link: tg://settings/profile-color (M4, `core/deep_links/deep_links_settings.cpp:461`)
- [ ] Read by link that the number is changed on a phone: tg://settings/edit/change-number (M4, `core/deep_links/deep_links_settings.cpp:1835`)
- [ ] Add an account by link: tg://settings/edit/add-account (M4, `core/deep_links/deep_links_settings.cpp:1863`)
- [ ] Log out after a question by link: tg://settings/edit/log-out (M4, `core/deep_links/deep_links_settings.cpp:1870`)
- [ ] Show or share the own QR code by link: tg://settings/qr-code (M4, `core/deep_links/deep_links_settings.cpp:1788`)
- [ ] Open devices, end other sessions or set when they end by link: tg://settings/devices (M4, `core/deep_links/deep_links_settings.cpp:541`)
- [ ] Open folders, create one, see recommended ones, tags and place of tabs by link: tg://settings/folders (M4, `core/deep_links/deep_links_settings.cpp:546`)
- [ ] Open notifications, accounts, badge counter and event switches by link: tg://settings/notifications (M4, `core/deep_links/deep_links_settings.cpp:551`)
- [ ] Open notifications of private chats, groups or channels: switch, sound, exceptions, by link (M4, `core/deep_links/deep_links_settings.cpp:1943`)
- [ ] Open privacy, account deletion, archiving of unknown senders, frequent contacts or payment info by link (M4, `core/deep_links/deep_links_settings.cpp:589`)
- [ ] Open blocked users or choose one to block by link: tg://settings/privacy/blocked (M4, `core/deep_links/deep_links_settings.cpp:594`)
- [ ] Open signed-in websites or disconnect all by link: tg://settings/privacy/active-websites (M4, `core/deep_links/deep_links_settings.cpp:607`)
- [ ] Open the passcode, turn it off, change it, set auto-lock or Touch ID by link: tg://settings/privacy/passcode (M4, `core/deep_links/deep_links_settings.cpp:635`)
- [ ] Open auto-delete or set an own time by link: tg://settings/privacy/auto-delete (M4, `core/deep_links/deep_links_settings.cpp:670`)
- [ ] Open two-step verification, change or turn off password, change email by link: tg://settings/privacy/2sv (M4, `core/deep_links/deep_links_settings.cpp:682`)
- [ ] Change the login email after a question by link: tg://settings/login_email (M4, `core/deep_links/deep_links_settings.cpp:2162`)
- [ ] Open passkeys or create one by link: tg://settings/privacy/passkey (M4, `core/deep_links/deep_links_settings.cpp:707`)
- [ ] Open who sees phone, last seen, photos, bio, birthday or music, and the exceptions of each, by link (M4, `core/deep_links/deep_links_settings.cpp:726`)
- [ ] Open rules for forwards, calls, peer-to-peer, voice, messages, invites and gifts, with exceptions, by link (M4, `core/deep_links/deep_links_settings.cpp:1035`)
- [ ] Open extras of privacy rules by link: read time, public photo, gift icon and types, birthday, message price (M4, `core/deep_links/deep_links_settings.cpp:799`)
- [ ] Open storage, clear the cache, set its size or show 18+ content by link: tg://settings/data (M4, `core/deep_links/deep_links_settings.cpp:1284`)
- [x] Open the proxies, add one or share the list by link: tg://settings/data/proxy (M4, `core/deep_links/deep_links_settings.cpp:1311`)
- [ ] Open chat settings, night mode, following the system or the scale by link: tg://settings/appearance (M4, `core/deep_links/deep_links_settings.cpp:1342`)
- [ ] Open themes, edit the current one or create one by link: tg://settings/themes (M4, `core/deep_links/deep_links_settings.cpp:1375`)
- [ ] Open wallpapers, choose one or take a file by link: tg://settings/appearance/wallpapers (M4, `core/deep_links/deep_links_settings.cpp:1399`)
- [ ] Open power saving, its stickers, emoji, effects or animations by link: tg://settings/power-saving (M4, `core/deep_links/deep_links_settings.cpp:1347`)
- [ ] Open stickers and emoji packs, edit, trending, archived and suggestions by link (M4, `core/deep_links/deep_links_settings.cpp:1493`)
- [ ] Open the emoji set, suggestions, large emoji or the quick reaction by link (M4, `core/deep_links/deep_links_settings.cpp:1536`)
- [ ] Choose the language, also when signed out, or open settings of translation by link: tg://settings/language (M4, `core/deep_links/deep_links_settings.cpp:1594`)
- [ ] Open advanced settings by link: tg://settings/advanced (M4, `core/deep_links/deep_links_settings.cpp:2167`)
- [ ] Open keyboard shortcuts by link: tg://settings/appearance/shortcuts (M4, `core/deep_links/deep_links_settings.cpp:2172`)
- [ ] Open experimental settings or one of them by link: tg://settings/experimental/KEY (M4, `core/deep_links/deep_links_settings.cpp:576`)
- [ ] Open the FAQ, the page about features or a question to support by link (M4, `core/deep_links/deep_links_settings.cpp:1741`)
- [ ] Open Premium by link: tg://settings/premium (M5, `core/deep_links/deep_links_settings.cpp:1626`)
- [ ] Open Telegram Business or its switch for ads by link: tg://settings/business (M5, `core/deep_links/deep_links_settings.cpp:1685`)
- [ ] Open Stars, buy or gift them, see statistics or affiliate programs by link: tg://settings/stars, tg://stars (M5, `core/deep_links/deep_links_settings.cpp:1631`)
- [ ] Open the TON balance by link: tg://settings/ton, tg://ton, tg://grams (M5, `core/deep_links/deep_links_settings.cpp:1680`)
- [ ] Choose whom to send a gift, or send one to oneself, by link: tg://settings/send-gift (M5, `core/deep_links/deep_links_settings.cpp:1698`)
