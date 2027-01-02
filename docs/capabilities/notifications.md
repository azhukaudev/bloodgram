# notifications

Notifications, sounds, exceptions.

- Milestone M4, 80 abilities, about 15,000 lines in the original
- Needs [chatlist](chatlist.md), [settings](settings.md)
- Most of it in the original: `window/notifications_manager.cpp`, `window/notifications_manager_default.cpp`, `settings/sections/settings_notifications.cpp`, `data/notify/data_notify_settings.cpp`, `settings/sections/settings_notifications_type.cpp`

## Notification of the system

- [ ] See a notification for a new message with name, photo and text, or the kind of media (M4, `window/notifications_manager.cpp:1195`)
- [x] Allow notifications when macOS asks (M4, `platform/mac/notifications_manager_mac_un.mm:232`)
- [x] See several forwarded messages or an album as one notification (M4, `window/notifications_manager.cpp:1169`)
- [ ] See a reaction to your message in a notification, at most one an hour for a message (M4, `window/notifications_manager.cpp:1407`)
- [ ] See a vote in your poll in a notification, at most one an hour for a poll (M4, `window/notifications_manager.cpp:1489`)
- [x] See a scheduled message that was sent, or a reminder, in a notification (M4, `window/notifications_manager.cpp:1887`)
- [ ] Read in a notification of a pinned message whether it was a photo, video, file or other kind (M4, `data/data_media_types.cpp:1401`)
- [x] See the code for signing in hidden under a spoiler in the notification (M4, `window/notifications_manager.cpp:1378`)
- [x] See the name of the account in a notification when there are several (M4, `window/notifications_manager.cpp:1554`)
- [ ] See no names or text in notifications while the program or the screen of the Mac is locked (M4, `window/notifications_manager.cpp:1356`)
- [x] Open the chat of a notification at the message with a click (M4, `window/notifications_manager.cpp:1616`)
- [ ] Open the chat of a notification in a new window with Cmd and a click (M4, `window/notifications_manager.cpp:1614`)
- [ ] Reply from a notification, where you may write (M4, `platform/mac/notifications_manager_mac.mm:146`)
- [x] Mark a chat as read from its notification (M4, `platform/mac/notifications_manager_mac.mm:386`)
- [ ] Press buttons of a service message right in the notification (M4, `window/notifications_manager.cpp:1815`)
- [x] Use the buttons in notifications left from the last run (M4, `platform/mac/notifications_manager_mac_un.mm:250`)
- [ ] Hear the sound of a chat or an own sound with a notification (M4, `window/notifications_manager.cpp:1223`)
- [x] Have notifications go away when the chat is read, also on another device (M4, `window/notifications_manager.cpp:757`)
- [x] Get notifications later on this device while another one is in use (M4, `mtproto/mtproto_config.h:25`)

## Settings of notifications

- [x] Get notifications from all accounts or only from the active one (M4, `settings/sections/settings_notification_accounts.cpp:59`)
- [ ] Tick the accounts that send notifications (M4, `settings/sections/settings_notification_accounts.cpp:103`)
- [x] Turn all notifications on or off (M4, `settings/sections/settings_notifications.cpp:964`)
- [x] Show the sender's name in notifications, or not (M4, `settings/sections/settings_notifications.cpp:874`)
- [x] Show the text in notifications, or not (M4, `settings/sections/settings_notifications.cpp:877`)
- [x] Let the Dock icon jump at a notification (M4, `settings/sections/settings_notifications.cpp:980`)
- [x] Allow sounds of notifications (M4, `settings/sections/settings_notifications.cpp:997`)
- [ ] Set the volume of notifications (M4, `settings/sections/settings_notifications.cpp:1009`)
- [x] Get a notice when a contact joins Telegram, or not (M4, `settings/sections/settings_notifications.cpp:1262`)
- [x] Get a notice about pinned messages, or not (M4, `settings/sections/settings_notifications.cpp:1279`)
- [x] Count muted chats on the icon (M4, `settings/sections/settings_notifications.cpp:1344`)
- [x] Count muted chats in folder counters (M4, `settings/sections/settings_notifications.cpp:1353`)
- [x] Count messages instead of chats (M4, `settings/sections/settings_notifications.cpp:1361`)

## Kinds of chats and exceptions

- [x] Open notifications of private chats, groups or channels (M4, `settings/sections/settings_notifications.cpp:255`)
- [x] Turn notifications of one kind of chat on or off, also with the switch in the list (M4, `settings/sections/settings_notifications_type.cpp:433`)
- [x] Turn the sound for one kind of chat on or off (M4, `settings/sections/settings_notifications_type.cpp:476`)
- [ ] Choose the tone for one kind of chat (M4, `settings/sections/settings_notifications_type.cpp:521`)
- [ ] Set the volume for one kind of chat (M4, `settings/sections/settings_notifications_type.cpp:404`)
- [x] View the exceptions when a kind of chat is switched (M4, `settings/sections/settings_notifications.cpp:296`)
- [x] See the chats that differ from the general settings, and which of them are muted (M4, `data/notify/data_notify_settings.cpp:663`)
- [x] Add a chat as an exception of notifications (M4, `settings/sections/settings_notifications_type.cpp:584`)
- [x] Open the chat of an exception (M4, `settings/sections/settings_notifications_type.cpp:321`)
- [x] Remove one exception, so that the chat follows the general settings again (M4, `settings/sections/settings_notifications_type.cpp:351`)
- [x] Delete all exceptions of one kind of chat after a question (M4, `settings/sections/settings_notifications_type.cpp:631`)
- [x] Keep exceptions and defaults of notifications on all devices of the account (M4, `apiwrap.cpp:2317`)

## Reactions and votes

- [ ] Open notifications about reactions and poll votes (M4, `settings/sections/settings_notifications.cpp:336`)
- [ ] Get notified about reactions to own messages, or not (M4, `settings/sections/settings_notifications_reactions.cpp:151`)
- [ ] Get notified about votes in own polls, or not (M4, `settings/sections/settings_notifications_reactions.cpp:166`)
- [ ] Choose whose reactions and whose votes to notify of: everyone or contacts only (M4, `settings/sections/settings_notifications_reactions.cpp:76`)
- [ ] Show who reacted in notifications, or not (M4, `settings/sections/settings_notifications_reactions.cpp:201`)

## Muting a chat

- [x] Mute a chat or topic forever, or unmute it, from its menu (M2, `menu/menu_mute.cpp:118`)
- [x] Mute a chat for any number of days, hours and minutes, after which it sounds again (M2, `menu/menu_mute.cpp:209`)
- [x] Mute a chat for a time picked from a list (M2, `menu/menu_mute.cpp:367`)
- [x] Mute a chat again for a time that was used lately (M2, `menu/menu_mute.cpp:352`)
- [x] Turn the sound of a chat off but keep its notifications, or turn it back on (M2, `menu/menu_mute.cpp:340`)
- [ ] Mute or unmute selected chats (M2, `dialogs/dialogs_selection.cpp:613`)
- [ ] Mute or unmute a chat by the quick action in the list (M2, `dialogs/dialogs_quick_action.cpp:163`)
- [x] Mute or unmute a chat from its profile (M4, `info/profile/info_profile_top_bar.cpp:1258`)
- [ ] Choose how long to mute a chat by right click on the mute button of its profile (M4, `info/profile/info_profile_top_bar.cpp:1261`)
- [x] Mute or unmute a channel with the button in place of the field (M2, `history/history_widget.cpp:503`)
- [ ] Turn sound for own channel posts on or off in the field (M2, `history/history_widget.cpp:4309`)

## Sounds

- [ ] Choose the sound of a chat or topic from its mute menu (M4, `menu/menu_mute.cpp:324`)
- [ ] Choose the default sound or no sound, and hear a sound by choosing it (M4, `boxes/ringtones_box.cpp:237`)
- [ ] Set the volume of notifications of one chat (M4, `boxes/ringtones_box.cpp:364`)
- [ ] Upload an own notification sound; see when it is too long or too big (M4, `boxes/ringtones_box.cpp:298`)
- [ ] Delete an uploaded notification sound (M4, `boxes/ringtones_box.cpp:199`)
- [ ] Save a voice message or MP3 from a chat as a notification sound (M4, `history/history_inner_widget.cpp:3223`)
- [ ] Replace the message and call sounds by own files by typing their names in settings (M4, `settings/settings_codes.cpp:194`)
- [ ] Reset replaced sounds by typing sounds_reset in settings (M4, `settings/settings_codes.cpp:212`)

## Experimental and own popups

- [ ] Hide the reply button of notifications (experimental) (M4, `settings/settings_experimental.cpp:508`)
- [ ] Use the newer notifications of macOS (experimental); needs a restart (M4, `settings/settings_experimental.cpp:511`)
- [ ] Allow own popups in place of the notifications of the system (experimental) (M4, `settings/settings_experimental.cpp:509`)
- [ ] Choose between notifications of the system and own popups, once the option allows it (M4, `settings/sections/settings_notifications.cpp:1414`)
- [ ] Choose the display for own popups when there are several (M4, `settings/sections/settings_notifications.cpp:1491`)
- [ ] Choose the corner of the screen for own popups (M4, `settings/sections/settings_notifications.cpp:1562`)
- [ ] Choose how many own popups are shown at once (M4, `settings/sections/settings_notifications.cpp:1569`)
- [ ] Close an own popup with its button or a right click (M4, `window/notifications_manager_default.cpp:720`)
- [ ] Write a reply in an own popup, with emoji suggestions (M4, `window/notifications_manager_default.cpp:1202`)
- [ ] Hide all own popups at once (M4, `window/notifications_manager_default.cpp:1373`)
- [ ] Keep own popups on the screen while the mouse is over them (M4, `window/notifications_manager_default.cpp:1275`)
- [ ] See own popups hide by themselves only after the person is back at the Mac (M4, `window/notifications_manager_default.cpp:798`)
