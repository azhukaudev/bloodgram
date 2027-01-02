# privacy

Who sees what, blocked people, self-destruction.

- Milestone M4, 71 abilities, about 11,000 lines in the original
- Needs [settings](settings.md)
- Most of it in the original: `settings/settings_privacy_controllers.cpp`, `boxes/edit_privacy_box.cpp`, `settings/sections/settings_privacy_security.cpp`, `settings/sections/settings_global_ttl.cpp`, `history/view/media/history_view_media_common.cpp`

## Who sees what

- [x] Choose who sees the phone number (M4, `settings/sections/settings_privacy_security.cpp:816`)
- [x] Choose who finds the account by phone number, when nobody sees the number (M4, `api/api_user_privacy.cpp:114`)
- [ ] Copy the link to a chat by the own phone number (M4, `settings/settings_privacy_controllers.cpp:521`)
- [x] Choose who sees last seen (M4, `settings/sections/settings_privacy_security.cpp:826`)
- [ ] Hide the own time of reading, when last seen is hidden from some (M4, `settings/settings_privacy_controllers.cpp:692`)
- [x] Be warned that hiding last seen also hides that of others (M4, `settings/settings_privacy_controllers.cpp:751`)
- [x] Lose exact last seen times of others after hiding the own, unless you have Premium (M4, `apiwrap.cpp:2361`)
- [ ] Get to see last seen of others again: show the own or subscribe to Premium (M4, `ui/boxes/show_or_premium_box.cpp:88`)
- [ ] Get to see when others read a message: show the own read time or subscribe to Premium (M4, `ui/boxes/show_or_premium_box.cpp:105`)
- [x] Choose who sees profile photos (M4, `settings/sections/settings_privacy_security.cpp:836`)
- [ ] Set a public photo for people who cannot see the real one, or remove it (M4, `settings/settings_privacy_controllers.cpp:1256`)
- [x] Choose who sees the bio (M4, `settings/sections/settings_privacy_security.cpp:928`)
- [ ] Choose who sees the birthday, also from a link in the box for the birthday (M4, `settings/sections/settings_privacy_security.cpp:908`)
- [x] Choose whose gifts show on the profile at once (M4, `settings/sections/settings_privacy_security.cpp:918`)
- [ ] Choose which kinds of gifts to accept (M4, `api/api_global_privacy.cpp:167`)
- [x] Choose who sees music on the profile (M4, `settings/sections/settings_privacy_security.cpp:938`)
- [ ] Choose whose forwards link to the account, with a preview (M4, `settings/sections/settings_privacy_security.cpp:846`)
- [ ] Hide the own phone number behind a spoiler in the own profile (M4, `info/profile/info_profile_phone_menu.cpp:152`)

## Who may do what

- [x] Choose who may call (M4, `settings/sections/settings_privacy_security.cpp:856`)
- [ ] Choose with whom calls connect directly, which shows the IP address (M4, `api/api_user_privacy.cpp:116`)
- [x] Choose who may add you to groups and channels (M4, `settings/sections/settings_privacy_security.cpp:948`)
- [x] Choose who may send voice and video messages (Premium) (M4, `settings/sections/settings_privacy_security.cpp:866`)
- [ ] Choose who may send messages: everybody, or only contacts and Premium users (M4, `settings/sections/settings_privacy_security.cpp:890`)
- [ ] Charge Stars for messages from strangers, at an own price (M4, `api/api_global_privacy.cpp:146`)
- [ ] Choose people and groups who may write without the fee (M4, `api/api_user_privacy.cpp:123`)

## Choices and exceptions

- [x] Pick everybody, contacts, close friends or nobody, as far as the setting allows each (M4, `api/api_user_privacy.cpp:171`)
- [x] Choose people and whole groups who are always allowed by a privacy setting (M4, `boxes/edit_privacy_box.cpp:912`)
- [x] Choose people and whole groups who are never allowed by a privacy setting (M4, `boxes/edit_privacy_box.cpp:913`)
- [x] Allow all Premium users as an exception of a privacy setting (M4, `boxes/edit_privacy_box.cpp:248`)
- [x] Allow or forbid mini apps as an exception of a privacy setting (M4, `boxes/edit_privacy_box.cpp:249`)

## Blocked people

- [x] Open blocked users, with their count (M4, `settings/sections/settings_privacy_security.cpp:733`)
- [x] See the list of blocked people, also that it is empty, and open their chats (M4, `api/api_blocked_peers.cpp:211`)
- [x] Choose a user to block from the list of blocked users (M4, `settings/sections/settings_blocked_peers.cpp:132`)
- [x] Unblock a user in the list (M4, `settings/settings_privacy_controllers.cpp:387`)

## Automatic deletion

- [ ] Open automatic deletion of messages from the privacy page (M4, `settings/sections/settings_privacy_security.cpp:593`)
- [ ] Set after what time messages of all new chats are deleted, after a question (M4, `settings/sections/settings_global_ttl.cpp:273`)
- [ ] Set a custom time for automatic deletion (M4, `settings/sections/settings_global_ttl.cpp:373`)
- [ ] Turn automatic deletion off for new chats (M4, `settings/sections/settings_global_ttl.cpp:268`)
- [ ] Apply automatic deletion to chosen chats, except those where you may not set it (M4, `settings/sections/settings_global_ttl.cpp:411`)
- [ ] Choose after how long without use the own account is deleted (M4, `settings/sections/settings_privacy_security.cpp:1098`)

## Strangers and data

- [ ] Archive and mute new chats from unknown people (M4, `settings/sections/settings_privacy_security.cpp:989`)
- [ ] Be asked to archive and mute new chats from strangers, with a way to settings (M4, `window/window_session_controller.cpp:2113`)
- [ ] See the country of the phone, month of registration and shared groups of an unknown person (M4, `history/view/history_view_about_view.cpp:421`)
- [x] Turn the suggestion of frequent contacts on or off (M4, `settings/sections/settings_privacy_security.cpp:1049`)
- [ ] Clear saved shipping info, after a question (M5, `settings/sections/settings_privacy_security.cpp:164`)
- [ ] Clear saved payment info, after a question (M5, `settings/sections/settings_privacy_security.cpp:171`)
- [ ] Go offline for others soon after you leave the program (M4, `mtproto/mtproto_config.h:22`)
- [x] Edit which kinds of files open without a warning (M4, `settings/sections/settings_privacy_security.cpp:373`)
- [x] Turn the warning before files that can show the IP address on or off (M4, `settings/sections/settings_privacy_security.cpp:383`)
- [x] Be warned before a file opens that can run on the computer or show the IP address, such as SVG (M4, `data/data_document_resolver.cpp:150`)
- [x] Choose not to be asked again before such files open (M4, `data/data_document_resolver.cpp:159`)

## Content for adults

- [ ] Show or hide sensitive content in settings, where the account allows it (M4, `api/api_sensitive_content.cpp:96`)
- [ ] Confirm before seeing sensitive media, and choose to always show them (M4, `history/view/media/history_view_media_common.cpp:639`)
- [ ] See a chat with sensitive content closed until you allow such content (M4, `data/data_peer.cpp:646`)
- [ ] Prove the age with a camera check in a web app, and learn when it fails (M5, `history/view/media/history_view_media_common.cpp:468`)
- [ ] Be told to do the age check on a phone when the computer cannot (M4, `history/view/media/history_view_media_common.cpp:534`)

## Sharing in a private chat

- [ ] Turn off forwarding, saving and copying in a chat with a person (Premium) (M4, `window/window_peer_menu.cpp:1657`)
- [ ] Read what turning off sharing does before it is done, the first times (M4, `window/window_peer_menu.cpp:1701`)
- [ ] Turn sharing on again in a chat with a person (M4, `window/window_peer_menu.cpp:1682`)
- [ ] Send the other person a request to allow sharing when they turned it off too (M4, `window/window_peer_menu.cpp:1667`)
- [ ] See a request to allow sharing: forwarding, saving and copying (M4, `history/view/media/history_view_no_forwards_request.cpp:110`)
- [ ] Agree to the request to allow sharing in the chat (M4, `history/history_item_components.cpp:1467`)
- [ ] Turn down the request to allow sharing in the chat (M4, `history/history_item_components.cpp:1462`)
- [ ] Read in the chat that sharing was turned off or on, or a request about it (M4, `history/history_item.cpp:8017`)
- [ ] Have windows hidden from screenshots and screen sharing when a chat demands it (M4, `platform/mac/specific_mac.mm:540`)

## Gifts

- [ ] Show the gift icon in the message field for both people (Premium) (M4, `settings/settings_privacy_controllers.cpp:1710`)
- [ ] Accept or refuse gifts of limited edition (Premium) (M4, `settings/settings_privacy_controllers.cpp:1763`)
- [ ] Accept or refuse unlimited gifts (Premium) (M4, `settings/settings_privacy_controllers.cpp:1764`)
- [ ] Accept or refuse collectible gifts (Premium) (M4, `settings/settings_privacy_controllers.cpp:1765`)
- [ ] Accept or refuse gifts from channels (Premium) (M4, `settings/settings_privacy_controllers.cpp:1766`)
- [ ] Accept or refuse gifts of Premium (Premium) (M4, `settings/settings_privacy_controllers.cpp:1767`)
