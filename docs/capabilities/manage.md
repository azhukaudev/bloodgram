# manage

Make and edit groups and channels: type, link, look, linked chats.

- Milestone M4, 86 abilities, about 16,000 lines in the original
- Needs [profile](profile.md)
- Most of it in the original: `boxes/peers/edit_peer_info_box.cpp`, `history/view/history_view_welcome_messages_section.cpp`, `boxes/add_contact_box.cpp`, `boxes/peers/edit_peer_color_box.cpp`, `boxes/peers/edit_peer_type_box.cpp`

## New group or channel

- [x] Create a group from the main menu or the menu bar (M4, `window/window_main_menu.cpp:721`). Not yet from the menu bar
- [x] Create a channel from the main menu or the menu bar (M4, `window/window_main_menu.cpp:730`). Not yet from the menu bar
- [x] Name a new group or channel (M4, `boxes/add_contact_box.cpp:574`)
- [x] Choose a photo for a new group or channel (M4, `boxes/add_contact_box.cpp:562`)
- [x] Describe a new channel while it is created (M4, `boxes/add_contact_box.cpp:591`)
- [x] Set auto-delete for a new group before it is created (M4, `boxes/add_contact_box.cpp:641`)
- [x] Choose the members of a new group after its name, or go on without any (M4, `boxes/add_contact_box.cpp:623`)
- [x] Create the group with the chosen people and see who could not be added because of their privacy (M4, `boxes/add_contact_box.cpp:835`)
- [x] Choose public or private for a new channel or group, or skip it for a group (M4, `boxes/add_contact_box.cpp:1008`)
- [x] Add people right after making a chat, or skip it (M4, `boxes/peers/add_participants_box.cpp:1062`)

## Info

- [x] Open the settings of a group or channel you manage from its menu, its profile or a hint in the chat (M4, `boxes/peers/edit_peer_info_box.cpp:651`). The chat itself gives no hint yet
- [ ] Open the settings of your own bot from its profile (M4, `boxes/peers/edit_peer_info_box.cpp:649`)
- [x] Set the photo or video of a group, channel or bot in its settings or profile, cancel the upload (M4, `boxes/peers/edit_peer_info_box.cpp:741`). Not yet a video, and not yet of a bot
- [x] Rename a group or channel, with emoji, given the right to change its info (M4, `boxes/peers/edit_peer_info_box.cpp:763`)
- [x] Write or change the description of a group or channel (M4, `boxes/peers/edit_peer_info_box.cpp:878`)

## Type and public link

- [ ] Open the type of a group or channel and see if it is public, private or forbids saving content (M4, `boxes/peers/edit_peer_info_box.cpp:1139`)
- [x] Make a group or channel public, as its owner (M4, `boxes/peers/edit_peer_type_box.cpp:591`)
- [x] Make a group or channel private, after a warning that others can then take its public link (M4, `boxes/peers/edit_peer_type_box.cpp:602`)
- [x] Set the public link, only as the owner, and see while typing if it is free, taken, too short or wrong (M4, `boxes/peers/edit_peer_type_box.cpp:651`)
- [x] Give up the public link of another own chat when you have too many (M4, `boxes/peers/edit_peer_type_box.cpp:831`)
- [ ] Show or hide a single link of a channel or group on its page (M4, `boxes/peers/edit_peer_usernames_list.cpp:336`)
- [ ] Drag the links of a channel or group into another order (M4, `boxes/peers/edit_peer_usernames_list.cpp:374`)
- [ ] Let only members write in the discussion group of a channel (M4, `boxes/peers/edit_peer_type_box.cpp:436`)
- [ ] Make new members or subscribers wait for approval (M4, `boxes/peers/edit_peer_type_box.cpp:463`)
- [ ] Forbid copying, saving and forwarding the content of a group or channel (M4, `boxes/peers/edit_peer_type_box.cpp:500`)
- [ ] Turn a basic group into a supergroup when a feature needs it (M4, `apiwrap.cpp:1528`)

## Discussion and direct messages

- [ ] See the discussion group of a channel and pick another, with the right to change its info (M4, `boxes/peers/edit_peer_info_box.cpp:1215`)
- [ ] Pick a group for the discussion of a channel; one with topics is refused (M4, `boxes/peers/edit_discussion_link_box.cpp:128`)
- [ ] Confirm the link, warned who will see the messages and that the history opens to new members (M4, `boxes/peers/edit_discussion_link_box.cpp:143`)
- [ ] Create a new group for the discussion of a channel (M4, `boxes/peers/edit_discussion_link_box.cpp:271`)
- [ ] Unlink a channel and its discussion group, from either side (M4, `boxes/peers/edit_discussion_link_box.cpp:290`)
- [ ] See in a group which channel it is linked to (M4, `boxes/peers/edit_peer_info_box.cpp:1217`)
- [ ] Restore the link between a group and its channel (M4, `boxes/peers/edit_peer_info_box.cpp:1218`)
- [ ] Let people write direct messages to a channel, or turn that off (M4, `boxes/peers/edit_peer_info_box.cpp:1270`)
- [ ] Set the price in Stars of a direct message to a channel, or make it free (M4, `boxes/edit_privacy_box.cpp:1222`)
- [ ] Copy the link to the direct messages of a channel (M4, `boxes/edit_privacy_box.cpp:1367`)
- [ ] Share the link to the direct messages of a channel (M4, `boxes/edit_privacy_box.cpp:1373`)
- [ ] Show the QR code of the link to the direct messages of a channel (M4, `boxes/edit_privacy_box.cpp:1380`)

## Other settings

- [ ] Choose if new members see the earlier messages of a group, asked before losing an unsaved choice (M4, `boxes/peers/edit_peer_info_box.cpp:441`)
- [ ] Turn topics on or off in a group, as its owner, if it has enough members (M4, `boxes/peers/edit_peer_info_box.cpp:1309`)
- [ ] Show the topics of a group as tabs or as a list (M4, `boxes/peers/toggle_topics_box.cpp:61`)
- [ ] Translate all posts of a channel automatically for readers, from a boost level (M4, `boxes/peers/edit_peer_info_box.cpp:1384`)
- [ ] Sign the posts of a channel with the name of the admin (M4, `boxes/peers/edit_peer_info_box.cpp:1444`)
- [ ] Show the profile and photo of the admin on signed posts of a channel (M4, `boxes/peers/edit_peer_info_box.cpp:1455`)
- [ ] Open the reactions of a group or channel and see how many are allowed (M4, `boxes/peers/edit_peer_info_box.cpp:1698`)
- [ ] Turn reactions on or off in a channel (M4, `boxes/peers/edit_peer_reactions.cpp:691`)
- [ ] Allow all, only some or no reactions in a group (M4, `boxes/peers/edit_peer_reactions.cpp:720`)
- [ ] Choose the allowed reactions; own emoji in a channel need boosts, up to a limit (M4, `boxes/peers/edit_peer_reactions.cpp:531`)
- [ ] Go to the sticker bot to make own emoji for reactions (M4, `boxes/peers/edit_peer_reactions.cpp:604`)
- [ ] Limit the number of different reactions on a post of a channel (M4, `boxes/peers/edit_peer_reactions.cpp:841`)
- [ ] Set the sticker pack of a group (M4, `apiwrap.cpp:3383`)
- [ ] Set the emoji pack of a group (M4, `apiwrap.cpp:3396`)

## Look

- [ ] Open the appearance of a group or channel, with a preview (M4, `boxes/peers/edit_peer_color_box.cpp:2396`)
- [ ] Choose the colour of the name of a channel in its posts (M4, `boxes/peers/edit_peer_color_box.cpp:1920`)
- [ ] Choose the emoji shown with the colour of the name on replies to a channel, from a boost level (M4, `data/data_premium_limits.cpp:258`)
- [ ] Choose the emoji logo on the profile of a group or channel, from a boost level (M4, `boxes/peers/edit_peer_color_box.cpp:735`)
- [ ] Choose the profile colour of a group or channel (M4, `boxes/peers/edit_peer_color_box.cpp:1861`)
- [ ] Reset the profile colour of a channel or group (M4, `boxes/peers/edit_peer_color_box.cpp:1841`)
- [ ] Set an emoji status for a group or channel (M4, `boxes/peers/edit_peer_color_box.cpp:879`)
- [ ] Set a wallpaper that everyone sees in a group or channel; an own picture needs a higher level (M4, `boxes/peers/edit_peer_color_box.cpp:1961`)
- [ ] See which boost level a colour, logo, status or wallpaper needs, and be asked for boosts (M4, `boxes/peers/edit_peer_color_box.cpp:1682`)
- [ ] Choose the sticker pack of a group from own packs or its panel, given the right to change its info (M4, `boxes/peers/edit_peer_info_box.cpp:932`)
- [ ] Choose the emoji pack of a group from own packs or its panel, from a boost level (M4, `boxes/peers/edit_peer_color_box.cpp:992`)
- [ ] Set the pack of a group by typing its link (M4, `boxes/stickers_box.cpp:2363`)
- [ ] Take away the sticker or emoji pack of a group, in its settings or its panel (M4, `boxes/stickers_box.cpp:2440`)
- [ ] See which level a channel or group needs for each name colour (M4, `api/api_peer_colors.cpp:100`)

## Welcome messages

- [ ] Open the messages that new members get, with a preview of the first in the settings (M4, `boxes/peers/edit_peer_info_box.cpp:1726`)
- [ ] Read what welcome messages are for when there are none, and see how they look when there are (M4, `history/view/history_view_welcome_messages_section.cpp:368`)
- [ ] Write a text that new members get; be told when the number of messages is used up (M4, `data/components/welcome_messages.cpp:272`)
- [ ] Send media and files as a welcome message (M4, `data/components/welcome_messages.cpp:304`)
- [ ] Edit a welcome message and see by how many characters it is too long (M4, `data/components/welcome_messages.cpp:428`)
- [ ] Delete a welcome message, also by removing all its text in an edit (M4, `data/components/welcome_messages.cpp:523`)
- [ ] Delete all welcome messages (M4, `data/components/welcome_messages.cpp:536`)
- [ ] Write a welcome message as an article (M5, `history/view/controls/history_view_compose_controls.cpp:5244`)
- [ ] Delete all welcome messages of a group after a question (M4, `window/window_peer_menu.cpp:2095`)
- [ ] See when there are too many welcome messages for a new one (M4, `iv/editor/iv_editor_session.cpp:983`)

## Leaving and deleting

- [ ] See who becomes the owner before leaving an own group or channel (M4, `boxes/select_future_owner_box.cpp:304`)
- [ ] Choose another owner from the admins or members when leaving, with a search (M4, `boxes/select_future_owner_box.cpp:323`)
- [ ] Hand ownership to the chosen person, with the two-step password, and leave (M4, `boxes/select_future_owner_box.cpp:481`)
- [ ] Leave an own group or channel without choosing another owner (M4, `boxes/select_future_owner_box.cpp:331`)
- [x] Delete a group or channel with all its messages, as its owner, after a question (M4, `boxes/peers/edit_peer_info_box.cpp:1878`)
- [x] Undo leaving or deleting a group or channel for a few seconds (M4, `boxes/peers/edit_peer_info_box.cpp:3125`)

## Own groups and channels

- [ ] See all groups that you created, from a right click in the main menu (M4, `window/window_main_menu_helpers.cpp:212`)
- [ ] See all channels that you created, from a right click in the main menu (M4, `window/window_main_menu_helpers.cpp:230`)
- [ ] Show own groups that you left and cannot open (M4, `window/window_main_menu_helpers.cpp:250`)
- [ ] Open one of your own groups or channels from that list (M4, `window/window_main_menu_helpers.cpp:193`)
