# web-apps

Web apps, attachment menu, bot sign-in.

- Milestone M5, 95 abilities, about 12,000 lines in the original
- Needs [bots](bots.md), [payments](payments.md), [mac](mac.md)
- Most of it in the original: `ui/chat/attach/attach_bot_webview.cpp`, `inline_bots/bot_attach_web_view.cpp`, `boxes/url_auth_box.cpp`, `boxes/url_auth_box_content.cpp`, `inline_bots/inline_bot_downloads.cpp`

## Opening an app

- [ ] Open a web app from the attachment menu (M5, `inline_bots/bot_attach_web_view.cpp:3280`)
- [ ] Open a web app from the main menu (M5, `window/window_main_menu_helpers.cpp:337`)
- [ ] Open the web app of a bot from its menu button beside the field (M5, `history/view/controls/history_view_compose_controls.cpp:6086`)
- [ ] Open the main app of a bot from its page (M5, `info/profile/info_profile_actions.cpp:2281`)
- [ ] Open the app of a bot with the button on its row in the list of chats or in search (M5, `dialogs/dialogs_inner_widget.cpp:2042`)
- [ ] Open a web app from its link preview (M5, `history/view/media/history_view_web_page.cpp:202`)
- [ ] Choose a chat for a web app opened by an attachment link (M5, `inline_bots/bot_attach_web_view.cpp:1447`)
- [ ] Accept the terms before the first use of a mini app (M5, `inline_bots/bot_attach_web_view.cpp:380`)
- [ ] Confirm launching the app of an unverified bot, and not be asked again (M5, `inline_bots/bot_attach_web_view.cpp:1160`)
- [ ] Open the chat with the bot from the question before launching its app (M5, `inline_bots/bot_attach_web_view.cpp:495`)
- [ ] Allow the bot to write to you, by a check box, when launching its app (M5, `inline_bots/bot_attach_web_view.cpp:1213`)
- [ ] See that the app of a link was not found (M5, `inline_bots/bot_attach_web_view.cpp:1108`)
- [ ] Come to the window of a web app that is already open (M5, `inline_bots/bot_attach_web_view.cpp:2959`)
- [ ] See the apps you use in the tab Apps of the search (M5, `dialogs/ui/dialogs_suggestions.cpp:1477`)
- [ ] Remove a bot from the apps you use (M5, `dialogs/ui/dialogs_suggestions.cpp:1553`)
- [ ] See the apps that earn the most in the tab Apps (M5, `dialogs/ui/dialogs_suggestions.cpp:1619`)
- [ ] Read how the list of popular apps is made and how to add one (M5, `dialogs/ui/dialogs_suggestions.cpp:1657`)

## Apps in the menus

- [ ] Add a bot to the attachment menu (M5, `inline_bots/bot_attach_web_view.cpp:3023`)
- [ ] Add a bot to the main menu, after accepting the terms (M5, `inline_bots/bot_attach_web_view.cpp:3022`)
- [ ] Allow a bot to write to you when adding it to a menu (M5, `inline_bots/bot_attach_web_view.cpp:3066`)
- [ ] See that a bot cannot be added to the attachment menu (M5, `inline_bots/bot_attach_web_view.cpp:1386`)
- [ ] Remove a bot from the attachment menu by right click (M5, `inline_bots/bot_attach_web_view.cpp:810`)
- [ ] Remove a web app from the main menu by its row, after a question (M5, `window/window_main_menu_helpers.cpp:351`)
- [ ] Remove an app from the attachment menu or the main menu through the app's own menu (M5, `ui/chat/attach/attach_bot_webview.cpp:752`)

## Window of an app

- [ ] See that a web app is loading (M5, `ui/chat/attach/attach_bot_webview.cpp:1650`)
- [ ] See the username of the bot under its app (M5, `ui/chat/attach/attach_bot_webview.cpp:2168`)
- [ ] Press the main button that an app shows under its page (M5, `ui/chat/attach/attach_bot_webview.cpp:2430`)
- [ ] Press the second button of an app, placed left, right, above or below the main one (M5, `ui/chat/attach/attach_bot_webview.cpp:2432`)
- [ ] See a button of an app disabled, busy with a spinner or with a custom emoji (M5, `ui/chat/attach/attach_bot_webview.cpp:1899`)
- [ ] Press the back button in the title when the app has shown it (M5, `ui/chat/attach/attach_bot_webview.cpp:2434`)
- [ ] See an app follow the theme, also when the theme changes while it is open (M5, `ui/chat/attach/attach_bot_webview.cpp:2438`)
- [ ] See the app's own colour of the title bar (M5, `ui/chat/attach/attach_bot_webview.cpp:2514`)
- [ ] See the app's own background colour behind its page (M5, `ui/chat/attach/attach_bot_webview.cpp:2516`)
- [ ] See the app's own colour of the bottom bar (M5, `ui/chat/attach/attach_bot_webview.cpp:2518`)
- [ ] Have an app go into full screen when it asks or opens that way (M5, `ui/chat/attach/attach_bot_webview.cpp:2446`)
- [ ] Leave the full screen of an app (M5, `ui/chat/attach/attach_bot_webview.cpp:2456`)
- [ ] Close an app with its close button, after a question if it has unsaved changes (M5, `ui/chat/attach/attach_bot_webview.cpp:1300`)
- [ ] Let an app close its own window (M5, `ui/chat/attach/attach_bot_webview.cpp:2424`)
- [ ] See a message when the page of an app has crashed (M5, `ui/chat/attach/attach_bot_webview.cpp:2343`)
- [ ] See why an app cannot start, and what to install (M5, `ui/chat/attach/attach_bot_webview.cpp:1354`)

## Menu of an app

- [ ] Open the settings of an app, when it has asked for that row (M5, `ui/chat/attach/attach_bot_webview.cpp:691`)
- [ ] Open the chat of the bot from the menu of its app (M5, `ui/chat/attach/attach_bot_webview.cpp:699`)
- [ ] Reload the page of an app (M5, `ui/chat/attach/attach_bot_webview.cpp:706`)
- [ ] Read the terms of mini apps, from the menu of an app, the page of its bot or the first question (M5, `ui/chat/attach/attach_bot_webview.cpp:720`)
- [ ] Read the privacy policy of an app, or have its bot send it by a command (M5, `ui/chat/attach/attach_bot_webview.cpp:726`)
- [ ] Report a bot from the menu of its app (M5, `ui/chat/attach/attach_bot_webview.cpp:733`)

## What an app may ask for

- [ ] Answer a popup with buttons that an app shows (M5, `ui/chat/attach/attach_bot_webview.cpp:2498`)
- [ ] Open a Telegram link from an app, after a question if it would do something (M5, `ui/chat/attach/attach_bot_webview.cpp:2492`)
- [ ] Open a web link from an app in the browser or as Instant View (M5, `ui/chat/attach/attach_bot_webview.cpp:2494`)
- [ ] Confirm a link that an app opens without a click in the last 3 seconds, with the address shown (M5, `ui/chat/attach/attach_bot_webview.cpp:3001`)
- [ ] Confirm a link of an app that would start another program (M5, `ui/chat/attach/attach_bot_webview.cpp:2575`)
- [ ] Pay an invoice that an app opens, with the app told how it ended (M5, `ui/chat/attach/attach_bot_webview.cpp:2496`)
- [ ] Come back to the app after paying, its window hides while the payment form is open (M5, `ui/chat/attach/attach_bot_webview.cpp:3923`)
- [ ] Let an app opened by a keyboard button send data to its bot and close (M5, `ui/chat/attach/attach_bot_webview.cpp:2426`)
- [ ] See in the chat that data was sent from an app to a bot (M5, `history/history_item.cpp:7032`)
- [ ] Let an app start an inline query in this chat or in a chosen kind of chat (M5, `ui/chat/attach/attach_bot_webview.cpp:2428`)
- [ ] Choose a person, group or channel for an app that asks for one (M5, `ui/chat/attach/attach_bot_webview.cpp:2522`)
- [ ] Send a message that an app has prepared, to a chat that allows its content (M5, `ui/chat/attach/attach_bot_webview.cpp:2520`)
- [ ] See the message prepared by an app before sharing it (M5, `inline_bots/inline_bot_confirm_prepared.cpp:195`)
- [ ] Choose or change the chat for the prepared message (M5, `inline_bots/inline_bot_confirm_prepared.cpp:216`)
- [ ] Post a photo or video from an app as a story, with a caption and a link (M5, `ui/chat/attach/attach_bot_webview.cpp:2502`)
- [ ] Allow or refuse that the bot of an app writes to you (M5, `ui/chat/attach/attach_bot_webview.cpp:2504`)
- [ ] Share or refuse your phone number with the bot of an app, unblocking the bot if needed (M5, `ui/chat/attach/attach_bot_webview.cpp:2506`)
- [ ] Confirm the emoji status that an app offers, for a time too (Premium) (M5, `ui/chat/attach/attach_bot_webview.cpp:2524`)
- [ ] Allow a bot to change your emoji status from its app, and undo it (Premium) (M5, `ui/chat/attach/attach_bot_webview.cpp:2526`)
- [ ] Let an app added to a menu read the clipboard, only within 10 seconds after a click in it (M5, `ui/chat/attach/attach_bot_webview.cpp:3338`)
- [ ] Allow or refuse an app the microphone (M5, `ui/chat/attach/attach_bot_webview.cpp:3243`)
- [ ] Allow or refuse an app the camera (M5, `ui/chat/attach/attach_bot_webview.cpp:3245`)
- [ ] Allow or refuse an app the camera and microphone together (M5, `ui/chat/attach/attach_bot_webview.cpp:3247`)
- [ ] Allow or refuse an app your location (M5, `ui/chat/attach/attach_bot_webview.cpp:3249`)
- [ ] Pass the age check that an app does for age-limited content (M5, `ui/chat/attach/attach_bot_webview.cpp:2542`)
- [ ] Let an app call its bot's own server methods, cloud storage among them (M5, `ui/chat/attach/attach_bot_webview.cpp:2508`)
- [ ] Let an app keep its own data on this device, for each bot apart and with a size limit (M5, `ui/chat/attach/attach_bot_webview.cpp:2528`)
- [ ] Keep the web data of apps between sessions, for each account apart (M5, `inline_bots/bot_attach_web_view.cpp:1501`)
- [ ] See that scanning a QR code is not available on the desktop when an app asks for it (M5, `ui/chat/attach/attach_bot_webview.cpp:3100`)
- [ ] Have an app told that it cannot be added to the home screen (M5, `ui/chat/attach/attach_bot_webview.cpp:2465`)
- [ ] Have an app told that there are no motion sensors (M5, `ui/chat/attach/attach_bot_webview.cpp:2469`)
- [ ] Have an app told that the location manager is not available (M5, `ui/chat/attach/attach_bot_webview.cpp:2481`)
- [ ] Have an app told that biometric unlock is not available (M5, `ui/chat/attach/attach_bot_webview.cpp:2489`)
- [ ] Have an app told that secure storage is not supported (M5, `ui/chat/attach/attach_bot_webview.cpp:2950`)

## Downloads of an app

- [ ] Confirm a file that an app offers and choose where to save it (M5, `inline_bots/inline_bot_downloads.cpp:447`)
- [ ] See the downloads of an app in a submenu of its menu, with live progress and size (M5, `ui/chat/attach/attach_bot_webview.cpp:679`)
- [ ] Show a downloaded file in Finder from the menu of the app (M5, `ui/chat/attach/attach_bot_webview.cpp:649`)
- [ ] Cancel a download of an app (M5, `ui/chat/attach/attach_bot_webview.cpp:656`)
- [ ] Retry a failed download of an app (M5, `ui/chat/attach/attach_bot_webview.cpp:663`)

## Signing in to sites

- [ ] Sign in to a site from a button of a bot (M5, `api/api_bot.cpp:374`)
- [ ] Open a link with or without signing in to its site (M5, `boxes/url_auth_box_content.cpp:411`)
- [ ] Choose the account to sign in to a site with (M5, `boxes/url_auth_box.cpp:188`)
- [ ] See device, browser, IP address and place of the sign-in before agreeing (M5, `boxes/url_auth_box_content.cpp:530`)
- [ ] See that an app asking for a sign-in is not verified (M5, `boxes/url_auth_box.cpp:490`)
- [ ] Confirm a sign-in by picking the emoji shown on the other device (M5, `boxes/url_auth_box_content.cpp:57`)
- [ ] Let the bot of a site write to you, by a check box, when signing in or opening its link (M5, `boxes/url_auth_box_content.cpp:566`)
- [ ] Agree or refuse to share the phone number with a site (M5, `boxes/url_auth_box.cpp:739`)
- [ ] Decline a sign-in by its button or by closing the box (M5, `boxes/url_auth_box_content.cpp:625`)
- [ ] See that a sign-in worked, failed or is out of date (M5, `boxes/url_auth_box.cpp:560`)
