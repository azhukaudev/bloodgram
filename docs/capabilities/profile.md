# profile

Page of a person, group or channel.

- Milestone M4, 112 abilities, about 40,000 lines in the original
- Needs [chat](chat.md), [shared-media](shared-media.md)
- Most of it in the original: `ui/effects/peer_qr_surface.cpp`, `ui/boxes/peer_qr_box.cpp`, `info/profile/info_profile_top_bar.cpp`, `info/profile/info_profile_actions.cpp`, `boxes/peers/peer_short_info_box.cpp`

## Open a page

- [ ] Open the page of a person, group, channel, community or topic from the menu of its chat (M4, `window/window_peer_menu.cpp:663`)
- [x] Open the page of a person, group, topic or channel by a click on the top bar (M4, `history/view/history_view_top_bar_widget.cpp:887`)
- [x] Open the page of a sender by a click on the name or picture (M4, `history/view/history_view_element.cpp:2572`)
- [x] Open the page of the admin who wrote a channel post (M4, `history/view/history_view_context_menu.cpp:1631`)
- [x] Open my profile from the main menu (M4, `window/window_main_menu.cpp:707`)
- [x] Go back or close the page with Escape (M4, `info/info_wrap_widget.cpp:1172`)
- [x] Go back to the previous page with the back button (M4, `info/info_top_bar.cpp:156`)
- [ ] Go back from a page with a swipe (M4, `info/profile/info_profile_top_bar.cpp:2012`)
- [x] Close the page, shown at the side or over the window (M4, `info/info_wrap_widget.cpp:497`)
- [ ] Scroll a page with the arrow and page keys (M4, `info/info_content_widget.cpp:490`)

## Short page of a person

- [ ] Open the short page instead of the full one by Cmd-clicking the row "View profile" (M4, `window/window_peer_menu.cpp:665`)
- [ ] Go through the photos of a short page: next by a click, previous by a click on the left third (M4, `boxes/peers/peer_short_info_box.cpp:143`)
- [ ] Send a message to a person from their short page (M4, `boxes/peers/peer_short_info_box.cpp:714`)
- [ ] Open a group or channel from its short page (M4, `boxes/peers/peer_short_info_box.cpp:716`)
- [ ] Read the details on a short page: bio, birthday, personal channel, link, own note (M4, `boxes/peers/peer_short_info_box.cpp:811`)
- [ ] Copy the link, phone number, username, birthday or personal channel from a short page (M4, `boxes/peers/peer_short_info_box.cpp:817`)
- [ ] Open the menu of a short page with a right click (M4, `boxes/peers/peer_short_info_box.cpp:864`)
- [ ] Open a chat in a new window from its short page (M4, `boxes/peers/prepare_short_info_box.cpp:509`)

## Photo

- [x] Open the profile photo of a person or chat, and look through all of them (M4, `info/profile/info_profile_top_bar.cpp:1757`)
- [ ] Open the stories of a person by clicking the profile photo (M4, `info/profile/info_profile_top_bar.cpp:1883`)
- [x] View earlier photos of a group or channel that has none now (M4, `info/profile/info_profile_top_bar.cpp:1761`)
- [ ] See a video as profile photo playing (M4, `info/profile/info_profile_top_bar.cpp:3400`)
- [ ] See on a photo that you set it for this person, or that it is their public one (M4, `boxes/peers/prepare_short_info_box.cpp:368`)
- [ ] Set a photo from the clipboard for a contact or chat (M4, `info/profile/info_profile_top_bar.cpp:1790`)
- [ ] Make a profile photo of a contact or chat from an emoji or sticker (M4, `info/profile/info_profile_top_bar.cpp:1833`)
- [ ] See the progress of a photo upload as a ring on it, and cancel it by a click (M4, `info/profile/info_profile_top_bar.cpp:1849`)

## Name, marks and status

- [x] See marks for verified, scam, fake and Premium at a name, on the page and in the top bar (M4, `info/profile/info_profile_badge.cpp:89`)
- [ ] See the mark of a third-party verification, who gave it and why (M4, `data/data_peer.cpp:1741`)
- [ ] See that an account belongs to support or is Telegram's service notifications (M4, `data/data_peer_values.cpp:56`)
- [ ] Copy the full name of a person (M4, `info/profile/info_profile_top_bar.cpp:531`)
- [ ] Select a part of the name by dragging and copy it with Cmd+C (M4, `ui/widgets/marquee_label.cpp:724`)
- [ ] See a name too long for the page run by, stopped while text is selected (M4, `ui/widgets/marquee_label.cpp:152`)
- [x] See that a person is online now, or when last: just now, minutes, hours, today or yesterday at, date (M4, `data/data_peer_values.cpp:73`)
- [x] See that a person was here recently, within a week or a month when the time is hidden (M4, `data/data_peer_values.cpp:77`)
- [ ] See how many members a group has and how many are online (M4, `info/profile/info_profile_status_label.cpp:41`)
- [x] See whether a group or channel is public or private (M4, `info/profile/info_profile_status_label.cpp:63`)

## Buttons

- [x] Write a message to a person from the page (M4, `info/profile/info_profile_top_bar.cpp:1180`)
- [x] Join a group or channel from its page (M4, `info/profile/info_profile_top_bar.cpp:1200`)
- [x] Leave a group or channel from its page (M4, `info/profile/info_profile_top_bar.cpp:1499`)
- [x] Open the chat of a channel from its page (M4, `info/profile/info_profile_actions.cpp:2611`)
- [ ] Open the chat of a channel in a new window from its page (M4, `info/profile/info_profile_actions.cpp:2624`)
- [x] Open the discussion group of a channel from its page (M4, `info/profile/info_profile_top_bar.cpp:1366`)
- [x] Open the menu with more actions of a chat on its page (M4, `info/profile/info_profile_top_bar.cpp:1162`)
- [ ] Open the menu of the opened page with a shortcut (M4, `info/info_wrap_widget.cpp:669`)
- [ ] Forbid copying and forwarding in a private chat, for both sides (M4, `data/data_user.cpp:754`)

## Details

- [x] Read and copy the bio or description (M4, `info/profile/info_profile_actions.cpp:1512`)
- [ ] Copy a link found in the bio or description (M4, `info/profile/info_profile_actions.cpp:1521`)
- [x] Copy a phone number (M4, `info/profile/info_profile_actions.cpp:1706`)
- [x] See that a phone number is hidden (M4, `info/profile/info_profile_values.cpp:150`)
- [ ] Copy a username, by a click or from its menu (M4, `info/profile/info_profile_actions.cpp:1672`)
- [x] See the other usernames of a person, group or channel (M4, `info/profile/info_profile_actions.cpp:171`)
- [ ] Copy the link of a username (M4, `info/profile/info_profile_actions.cpp:1675`)
- [ ] Share the link of a username (M4, `info/profile/info_profile_actions.cpp:1678`)
- [ ] Copy the public link of a group, channel or topic, by a click or from its menu (M4, `info/profile/info_profile_actions.cpp:217`)
- [ ] Share a public link from its menu (M4, `info/profile/info_profile_actions.cpp:1647`)
- [ ] Drag a username or link out of a page as text (M4, `info/profile/info_profile_actions.cpp:1753`)
- [ ] Copy the ID of a chat by clicking it (M4, `info/profile/info_profile_actions.cpp:1493`)
- [ ] See a birthday, with or without the year, and send a gift by clicking it (M4, `info/profile/info_profile_actions.cpp:1021`)
- [ ] See the age of a person when the year of birth is given (M4, `info/profile/info_profile_values.cpp:832`)
- [ ] See that the birthday of a person is today, with an animation on the page (M4, `info/profile/info_profile_values.cpp:778`)
- [ ] See the address of a group that has a place (M4, `data/data_channel.cpp:314`)
- [ ] See and open the personal channel of a person with its last message (M4, `info/profile/info_profile_actions.cpp:2214`)
- [ ] Open the personal channel in a new window (M4, `info/profile/info_profile_actions.cpp:2199`)
- [ ] See that a phone number or username is a collectible, who owns it, when and for how much it was bought (M4, `ui/boxes/collectible_info_box.cpp:169`)
- [ ] Open the page of a collectible number or username on Fragment (M4, `ui/boxes/collectible_info_box.cpp:216`)
- [ ] Copy a collectible number or username (M4, `ui/boxes/collectible_info_box.cpp:225`)
- [ ] Show the ID of a person, group or channel below the bio (experimental) (M4, `info/profile/info_profile_actions.cpp:148`)
- [ ] Show when you joined a channel below its description (experimental) (M4, `info/profile/info_profile_actions.cpp:155`)
- [ ] Translate the bio or description, or its selected part (M4, `info/profile/info_profile_actions.cpp:1538`)

## QR codes of people and chats

- [ ] Open the QR code of a person (M4, `info/profile/info_profile_actions.cpp:1788`)
- [ ] Open the QR code of a group or channel (M4, `info/profile/info_profile_actions.cpp:1879`)
- [ ] Open your own QR code from the page with your information (M4, `info/info_wrap_widget.cpp:575`)
- [ ] See an own QR code by username, phone or a temporary contact link, renewed when it runs out (M4, `info/profile/info_profile_qr_link.cpp:139`)
- [ ] Drag the emoji or gifts that float behind the QR code (M4, `ui/effects/peer_qr_surface.cpp:1553`)
- [ ] Browse gifts to buy when you have none for the look of a QR code (M4, `ui/effects/peer_qr_gifts_panel.cpp:234`)
- [ ] Keep the chosen look of a QR code, saved on the server for others (M4, `ui/boxes/peer_qr_box.cpp:1398`)
- [ ] Show the QR code of a profile, chat or link (M4, `ui/boxes/peer_qr_box.cpp:1507`)
- [ ] Copy a QR code as an image (M4, `ui/boxes/peer_qr_box.cpp:1789`)
- [ ] Share a QR code as an image to a chat (M4, `ui/boxes/peer_qr_box.cpp:1811`)
- [ ] Make a temporary QR code that lets people write without the fee, and see when it expires (M4, `ui/boxes/peer_qr_box.cpp:908`)
- [ ] Cancel the free-message QR code and get a new one, or go back to the usual one with a fee (M4, `ui/boxes/peer_qr_box.cpp:795`)
- [ ] Use a collectible as the look of a QR code, and go on to get one from there (M4, `info/profile/info_profile_share_theme.cpp:269`)
- [ ] Save the colours for the links and QR code of yourself or your channel (M4, `api/api_share_themes.cpp:148`)
- [ ] Choose the colours of a QR code (M4, `ui/boxes/peer_qr_box.cpp:1400`)
- [ ] Put chosen emoji behind a QR code (M4, `ui/boxes/peer_qr_box.cpp:1415`)
- [ ] Make the QR code that lets people write without the fee permanent, or let it run out (M4, `ui/boxes/peer_qr_box.cpp:811`)

## Tabs

- [ ] Show media as tabs in profiles (experimental) (M4, `settings/settings_experimental.cpp:486`)
- [ ] Swipe between tabs of a page (M4, `info/profile/info_profile_widget.cpp:173`)
- [ ] Scroll the tabs of a page with the wheel (M4, `info/profile/tabs/info_profile_tabs_strip.cpp:405`)
- [ ] Click the open tab again to scroll it to the top (M4, `info/profile/tabs/info_profile_tabs_host.cpp:88`)
- [ ] Set which tab your profile or channel opens with (M4, `info/profile/tabs/info_profile_tabs_host.cpp:343`)
- [ ] Show the members instead of the media while tabs are pinned (M4, `info/profile/info_profile_top_bar.cpp:3266`)
- [x] See all members of a group, latest online first; if the list is hidden, only as an admin (M4, `info/members/info_members_widget.cpp:86`)
- [x] Open the member list by clicking the member count (M4, `info/profile/info_profile_top_bar.cpp:499`)
- [x] Open the page of a member by clicking the row (M4, `boxes/peers/edit_participants_box.cpp:1968`)
- [x] See the groups in common with a person and open one (M4, `info/common_groups/info_common_groups_inner_widget.cpp:93`)
- [ ] Show groups in common by clicking the hint in a new chat (M4, `core/local_url_handlers.cpp:1326`)
- [ ] See channels similar to a channel and open one (M4, `info/similar_peers/info_similar_peers_widget.cpp:98`)
- [ ] See bots similar to a bot and open one (M4, `info/similar_peers/info_similar_peers_widget.cpp:99`)

## Suggestions from others

- [ ] Accept a profile photo or video that somebody suggested (M4, `history/view/media/history_view_userpic_suggestion.cpp:58`)
- [ ] Crop and edit the suggested photo before setting it (M4, `history/view/media/history_view_userpic_suggestion.cpp:87`)
- [ ] Open the own profile from the note that the photo was changed (M4, `history/view/media/history_view_userpic_suggestion.cpp:131`)
- [ ] View the photo that you suggested to a person (M4, `history/view/media/history_view_userpic_suggestion.cpp:224`)
- [ ] See a birthday that somebody suggested to you and accept it (M4, `history/view/media/history_view_birthday_suggestion.cpp:87`)

## Music of a profile

- [ ] Open the profile music of a person (M4, `info/profile/info_profile_pills.cpp:66`)
- [ ] See and play the playlist on the profile of another person (M4, `info/saved/info_saved_music_widget.cpp:339`)
- [ ] See and edit the playlist on your own profile (M4, `info/saved/info_saved_music_widget.cpp:338`)
- [ ] Drag the songs of your profile playlist into another order (M4, `info/saved/info_saved_music_widget.cpp:117`)

## Photo from an emoji

- [ ] Make a profile photo from an emoji or sticker, from the menu of the photo, and save it (M4, `info/userpic/info_userpic_emoji_builder_menu_item.cpp:180`)
- [ ] Choose an emoji or sticker for a profile photo and see it at once (M4, `info/userpic/info_userpic_emoji_builder_widget.cpp:254`)
- [ ] Choose one of seven backgrounds for an emoji profile photo (M4, `info/userpic/info_userpic_emoji_builder_widget.cpp:477`)
- [ ] Mix an own gradient of up to four colours for the background: add, change, remove (M4, `info/userpic/info_userpic_emoji_builder_widget.cpp:465`)
