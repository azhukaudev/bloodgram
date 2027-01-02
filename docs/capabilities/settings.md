# settings

Main settings, own profile, search in settings, several accounts.

- Milestone M4, 97 abilities, about 27,000 lines in the original
- Needs [shell](shell.md)
- Most of it in the original: `wallet/wallet_session.cpp`, `settings/sections/settings_main.cpp`, `settings/sections/settings_information.cpp`, `main/main_account.cpp`, `settings/settings_search.cpp`

## Page of settings

- [x] Open settings from the main menu (M4, `window/window_main_menu.cpp:821`)
- [ ] Open the main menu from the list of chats, by its button or a swipe to the right (M4, `dialogs/dialogs_widget.cpp:1606`)
- [x] Change the own photo from settings (M4, `settings/sections/settings_main.cpp:202`)
- [ ] Copy the own name from settings (M4, `settings/sections/settings_main.cpp:177`)
- [ ] Copy the own phone number from settings (M4, `settings/sections/settings_main.cpp:188`)
- [ ] Hide or show the own phone number in settings (M4, `settings/sections/settings_main.cpp:194`)
- [ ] Show the own QR code from settings (M4, `settings/sections/settings_main.cpp:231`)
- [ ] Copy the link of the own username from settings, or set a username when there is none (M4, `settings/sections/settings_main.cpp:295`)
- [x] Open the own account from settings (M4, `settings/sections/settings_main.cpp:372`)
- [x] Open notifications from settings (M4, `settings/sections/settings_main.cpp:383`)
- [x] Open privacy and security from settings (M4, `settings/sections/settings_main.cpp:390`)
- [x] Open chat settings from settings (M4, `settings/sections/settings_main.cpp:397`)
- [ ] Open keyboard shortcuts from chat settings (M4, `settings/sections/settings_chat.cpp:1256`)
- [x] Open archive settings from chat settings (M4, `settings/sections/settings_chat.cpp:1268`)
- [ ] Open stickers and emoji from chat settings (M4, `settings/sections/settings_chat.cpp:1434`)
- [x] Open folders from settings when the account has them (M4, `settings/sections/settings_main.cpp:429`)
- [ ] Open advanced settings from settings (M4, `settings/sections/settings_main.cpp:438`)
- [ ] Open speakers and camera from settings (M4, `settings/sections/settings_main.cpp:445`)
- [ ] Open power saving from settings (M4, `settings/sections/settings_main.cpp:453`)
- [x] Open the language list from settings, with the current language beside it (M4, `settings/sections/settings_main.cpp:461`)
- [ ] Open Premium from settings (M5, `settings/sections/settings_main.cpp:511`)
- [ ] Open Stars from settings, with the balance (M5, `settings/sections/settings_main.cpp:522`)
- [ ] Open TON from settings, with the balance, when there is one (M5, `settings/sections/settings_main.cpp:540`)
- [ ] Open Telegram Business from settings (M5, `settings/sections/settings_main.cpp:557`)
- [ ] Open the gift market from settings (M5, `settings/sections/settings_main.cpp:569`)
- [ ] Choose somebody to send a gift to from settings (M5, `settings/sections/settings_main.cpp:586`)
- [ ] Open the FAQ from settings (M4, `settings/sections/settings_main.cpp:613`)
- [ ] Open the page about features from settings (M4, `settings/sections/settings_main.cpp:647`)
- [ ] Ask support a question from settings, after a note that offers the FAQ first (M4, `settings/sections/settings_main.cpp:1244`)
- [ ] See a mark on settings that are new, for two months after release (M4, `ui/new_badges.cpp:89`)

## Search and shortcuts in settings

- [ ] Search all settings, also the FAQ, from the top bar of settings (M4, `settings/settings_search.cpp:491`)
- [ ] See recent finds in the search of settings and remove one (M4, `settings/settings_search.cpp:657`)
- [ ] Copy the link of a setting found by search (M4, `settings/settings_search.cpp:454`)
- [ ] Change a setting in a small popup over the chat, close it or open the full page (M4, `history/view/history_view_settings_preview.cpp:98`)
- [ ] See all keys and gestures from the page of shortcuts (M4, `info/info_wrap_widget.cpp:562`)
- [ ] Open the settings of folders by typing "folders" in settings (M4, `settings/settings_codes.cpp:159`)

## Suggestions

- [ ] Be asked to add a birthday to the profile, and dismiss it (M4, `dialogs/suggestions/suggestion_birthday_setup.cpp:41`)
- [ ] Be asked to add a profile photo, and dismiss it (M4, `dialogs/suggestions/suggestion_userpic_setup.cpp:50`)
- [ ] Be asked if the phone number is still right: confirm it, or read how to change it (M4, `settings/sections/settings_main.cpp:894`)

## Own profile

- [x] Open editing of your own info from your profile or the menu of settings (M4, `info/profile/info_profile_top_bar_my_profile.cpp:70`)
- [x] Change the own first and last name (M4, `boxes/add_contact_box.cpp:1599`)
- [x] Write the own bio (M4, `apiwrap.cpp:6319`)
- [x] Set a profile photo from a file or the camera (M4, `api/api_peer_photo.cpp:295`). Not yet from the camera
- [ ] Set a video or an animated emoji as profile photo (M4, `api/api_peer_photo.cpp:370`)
- [x] Make an old profile photo the current one (M4, `api/api_peer_photo.cpp:626`)
- [x] Delete a profile photo (M4, `api/api_peer_photo.cpp:553`)
- [ ] Set or change the own birthday, from the profile or its privacy page (M4, `ui/boxes/edit_birthday_box.cpp:32`)
- [ ] Leave the year out of a birthday (M4, `ui/boxes/edit_birthday_box.cpp:205`)
- [ ] Remove the own birthday (M4, `ui/boxes/edit_birthday_box.cpp:215`)
- [x] Open the own photo (M4, `settings/sections/settings_information.cpp:296`)
- [ ] Take the own photo with the camera, with a mirrored preview and round crop (M4, `ui/controls/userpic_button.cpp:465`)
- [ ] Set the own photo from a picture in the clipboard (M4, `ui/controls/userpic_button.cpp:476`)
- [ ] Pick an emoji for a profile picture by topic groups (M4, `data/data_emoji_statuses.cpp:221`)
- [x] Crop a photo or video chosen as profile picture (M4, `editor/photo_editor_layer_widget.cpp:176`). Not yet a video
- [ ] Trim a video and choose the first frame for a profile video; too long or too short is refused (M4, `editor/video/video_editor_layer.cpp:48`)
- [ ] Copy the own birthday (M4, `settings/sections/settings_information.cpp:471`)
- [ ] Set the own birthday by clicking a hint in a message or service text (M4, `core/local_url_handlers.cpp:1003`)
- [ ] Add, change or remove the personal channel of the profile (M4, `settings/sections/settings_information.cpp:549`)
- [ ] Set a public channel you own as your personal channel from its menu (M4, `window/window_peer_menu.cpp:2274`)
- [ ] See that the number is changed in Telegram on a phone (M4, `settings/sections/settings_information.cpp:612`)
- [ ] Copy the own mention (M4, `settings/sections/settings_information.cpp:665`)
- [x] See how many characters of the bio are left (M4, `settings/sections/settings_information.cpp:743`)

## Usernames

- [x] Set, change or remove the own username (M4, `boxes/username_box.cpp:383`)
- [x] See at once whether a username is free, taken or wrong (M4, `boxes/username_box.cpp:180`)
- [x] Follow a link to buy a taken username that is for sale (M4, `boxes/username_box.cpp:430`)
- [ ] Show or hide one of several usernames, of oneself, a channel or a bot (M4, `boxes/peers/edit_peer_usernames_list.cpp:329`)
- [ ] Drag several usernames into another order (M4, `boxes/peers/edit_peer_usernames_list.cpp:371`)
- [ ] Copy a link from the list of usernames with its menu (M4, `boxes/peers/edit_peer_usernames_list.cpp:122`)
- [ ] Go to the field of the main username by clicking on it in the list (M4, `boxes/peers/edit_peer_usernames_list.cpp:310`)
- [ ] Be told that no more usernames can be active (M4, `boxes/peers/edit_peer_usernames_list.cpp:457`)
- [x] Edit only the username that was not bought (M4, `data/data_user_names.cpp:46`)

## Several accounts

- [x] Add an account from the list of accounts or the menu of settings (M4, `settings/sections/settings_information.cpp:1043`)
- [ ] Have 3 accounts, one more for each with Premium up to 6; at the limit, pick one to get Premium (M4, `settings/sections/settings_information.cpp:1066`)
- [x] Show or hide the list of accounts in the main menu; it opens after a second one is added (M4, `window/window_main_menu.cpp:591`)
- [x] Switch to another account from the list (M4, `settings/sections/settings_information.cpp:910`)
- [ ] Switch to accounts 1 to 6 with keys (M4, `window/window_session_controller.cpp:2262`)
- [ ] Switch account from the menu of the menu bar icon, or open it in its own window with Cmd (M4, `tray_accounts_menu.cpp:77`)
- [ ] Open an account in its own window, from its menu, with Cmd and a click, or when adding it (M4, `main/main_domain.cpp:396`)
- [ ] Change the order of accounts by dragging (M4, `settings/sections/settings_information.cpp:1115`)
- [x] See the unread count of each other account in the list (M4, `settings/sections/settings_information.cpp:1579`)
- [x] See the unread count of the other accounts on the menu button and in the main menu (M4, `dialogs/dialogs_widget.cpp:1620`)
- [x] See the unread count of all accounts together on the icon of the program (M4, `main/main_domain.cpp:319`)

## Menu of an account

- [x] Switch to an account from its menu (M4, `settings/sections/settings_information.cpp:951`)
- [ ] Turn notifications of an account on or off from its menu (M4, `settings/sections/settings_information.cpp:933`)
- [ ] Get notifications only from one account, from its menu (M4, `settings/sections/settings_information.cpp:936`)
- [x] Copy the phone number of an account from its menu (M4, `settings/sections/settings_information.cpp:944`)
- [x] Log out of another account from its menu (M4, `settings/sections/settings_information.cpp:966`)
- [ ] Mark all chats of an account as read, except muted if not counted; asks above 1000 messages (M4, `menu/menu_mark_as_read.cpp:197`)

## Logging out

- [ ] Open the choices for logging out from the menu of settings or the menu bar (M4, `settings/sections/settings_main.cpp:727`)
- [ ] Add an account instead of logging out (M4, `window/window_logout_box.cpp:103`)
- [ ] Set a local passcode instead of logging out (M4, `window/window_logout_box.cpp:124`)
- [x] Log out of an account after a question; its data is removed from the Mac (M1, `window/window_logout_box.cpp:146`)
- [ ] Be warned at log out of lost wallet keys: no backup, old wallets, unfinished key change, unknown (M5, `window/window_controller.cpp:620`)
- [x] Move to another account when the open one is logged out (M4, `main/main_domain.cpp:470`)
- [x] Be signed out when the session was ended on another device or by the server, and learn why (M1, `main/main_account.cpp:555`)
- [ ] Ask the support of Telegram instead of logging out (M4, `window/window_logout_box.cpp:135`)
- [ ] Clear the cache instead of logging out (M4, `window/window_logout_box.cpp:130`)
