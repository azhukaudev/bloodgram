# members

Members, admins, their rights and restrictions.

- Milestone M4, 92 abilities, about 17,000 lines in the original
- Needs [manage](manage.md), [security](security.md)
- Most of it in the original: `boxes/peers/edit_participants_box.cpp`, `boxes/peers/edit_peer_permissions_box.cpp`, `boxes/peers/add_participants_box.cpp`, `ui/widgets/multi_select.cpp`, `boxes/peers/edit_participant_box.cpp`

## Lists of people

- [x] Open the members or subscribers with their number, from the settings or the profile (M4, `boxes/peers/edit_peer_info_box.cpp:1807`)
- [x] Open the administrators with their number, from the settings or the profile (M4, `boxes/peers/edit_peer_info_box.cpp:1788`)
- [x] Open the removed users with their number, from the settings or the permissions (M4, `boxes/peers/edit_peer_info_box.cpp:1829`)
- [ ] Open the members with exceptions, with their number, from the permissions of a group (M4, `boxes/peers/edit_peer_permissions_box.cpp:1170`)
- [ ] Search a list of members, subscribers, administrators or removed people (M4, `boxes/peers/edit_participants_box.cpp:2940`)
- [ ] See members sorted into owner, administrators, bots and members, with their marks and tags (M4, `boxes/peers/edit_participants_box.cpp:2744`)
- [ ] See which bots can read all messages of a group (M4, `boxes/peers/edit_participants_box.cpp:2490`)
- [x] See under each administrator who promoted them (M4, `boxes/peers/edit_participants_box.cpp:2611`)
- [ ] See under each removed or restricted person who did it (M4, `boxes/peers/edit_participants_box.cpp:2627`)
- [ ] Hide the list of members of a big group from people who are not admins (M4, `boxes/peers/edit_members_visible.cpp:55`)
- [ ] Switch the anti-spam filter of a big group on or off in the list of administrators (M4, `boxes/peers/edit_participants_box.cpp:1519`)
- [ ] Open the short profile of a person from the menu of the row (M4, `boxes/peers/edit_participants_box.cpp:2075`)
- [ ] See in the menu of a row who promoted, restricted or banned the person and when, and open that admin (M4, `boxes/peers/edit_participants_box.cpp:2067`)
- [ ] Remove a member, admin, exception or ban with the link at the right of the row (M4, `boxes/peers/edit_participants_box.cpp:2006`)

## Adding people

- [x] Add members to a group from its list, profile or menu, if members may do so or with the right to (M4, `boxes/peers/edit_participants_box.cpp:1272`)
- [x] Add subscribers to a channel from its list, profile or menu, by hand only up to about 200 (M4, `boxes/peers/edit_participants_box.cpp:1273`)
- [x] Search contacts and all users, tick people to add to a group or channel, and confirm (M4, `boxes/peers/add_participants_box.cpp:813`)
- [x] Take a chosen person back in a picking box with the cross, or with arrows and Backspace (M4, `ui/widgets/multi_select.cpp:973`)
- [x] Let people you add to a basic group see its last 100 messages (M4, `boxes/peers/add_participants_box.cpp:981`)
- [ ] Open the invite link, or set the type of the group, from the box that adds members (M4, `boxes/peers/add_participants_box.cpp:921`)

## Permissions of all members

- [ ] Open the permissions of a group with the count of allowed ones; a broadcast group has none (M4, `boxes/peers/edit_peer_info_box.cpp:1734`)
- [ ] Let or forbid members to send text messages (M4, `boxes/peers/edit_peer_permissions_box.cpp:81`)
- [ ] Let or forbid members to send photos (M4, `boxes/peers/edit_peer_permissions_box.cpp:84`)
- [ ] Let or forbid members to send videos (M4, `boxes/peers/edit_peer_permissions_box.cpp:85`)
- [ ] Let or forbid members to send video messages (M4, `boxes/peers/edit_peer_permissions_box.cpp:86`)
- [ ] Let or forbid members to send music (M4, `boxes/peers/edit_peer_permissions_box.cpp:87`)
- [ ] Let or forbid members to send voice messages (M4, `boxes/peers/edit_peer_permissions_box.cpp:88`)
- [ ] Let or forbid members to send files (M4, `boxes/peers/edit_peer_permissions_box.cpp:89`)
- [ ] Let or forbid members to send stickers, GIFs, games and inline results, with one switch (M4, `boxes/peers/edit_peer_permissions_box.cpp:93`)
- [ ] Let or forbid members to send previews of links (M4, `boxes/peers/edit_peer_permissions_box.cpp:94`)
- [ ] Let or forbid members to send polls (M4, `boxes/peers/edit_peer_permissions_box.cpp:95`)
- [ ] Let or forbid members to put reactions (M4, `boxes/peers/edit_peer_permissions_box.cpp:96`)
- [ ] Let or forbid members to add members (M4, `boxes/peers/edit_peer_permissions_box.cpp:99`)
- [ ] Let or forbid members to create topics (M4, `boxes/peers/edit_peer_permissions_box.cpp:100`)
- [ ] Let or forbid members to pin messages; not in a public group or a discussion group (M4, `boxes/peers/edit_peer_permissions_box.cpp:101`)
- [ ] Let or forbid members to edit their own tags (M4, `boxes/peers/edit_peer_permissions_box.cpp:104`)
- [ ] Let or forbid members to change the info of a group; not in a public or discussion group (M4, `boxes/peers/edit_peer_permissions_box.cpp:105`)
- [ ] Open and switch a whole section of permissions with a counter: media, messages, stories (M4, `boxes/peers/edit_peer_permissions_box.cpp:826`)
- [ ] Be told why a permission cannot be changed (M4, `boxes/peers/edit_peer_permissions_box.cpp:782`)
- [ ] Make members wait between messages with slow mode, from 5 seconds to 1 hour (M4, `boxes/peers/edit_peer_permissions_box.cpp:927`)
- [ ] Free people who boosted a group from its restrictions, after 1 to 5 boosts (M4, `boxes/peers/edit_peer_permissions_box.cpp:1053`)
- [ ] Save the permissions of all members of a group (M4, `boxes/peers/edit_peer_permissions_box.cpp:1347`)
- [ ] Turn a group near the member limit into a broadcast group, as its owner, from settings or an offer (M4, `boxes/peers/edit_peer_permissions_box.cpp:1141`)
- [ ] Read what changes in a broadcast group and confirm that members can never write again (M4, `boxes/peers/edit_peer_permissions_box.cpp:1431`)

## Restricting and removing

- [ ] Add an exception from the permissions for a member of a group (M4, `boxes/peers/edit_participants_box.cpp:1277`)
- [ ] Restrict a member from the menu of the row or by a click on it, but no admin you did not appoint (M4, `boxes/peers/edit_participants_box.cpp:2166`)
- [ ] Choose what a single member can do, with the same permissions; those off for all stay off (M4, `boxes/peers/edit_participant_box.cpp:947`)
- [ ] Restrict a member for a day, a week, until a chosen date and time, or forever (M4, `boxes/peers/edit_participant_box.cpp:1249`)
- [ ] See who restricted a member and when, and open that admin (M4, `boxes/peers/edit_participant_box.cpp:1006`)
- [ ] Promote a member to admin from the box with their restrictions (M4, `boxes/peers/edit_participant_box.cpp:1029`)
- [ ] Remove a member from the box with their restrictions (M4, `boxes/peers/edit_participant_box.cpp:1097`)
- [ ] Confirm restricting an administrator, who then loses the rights (M4, `boxes/peers/add_participants_box.cpp:1604`)
- [x] Remove a member from the menu of the row, after a question, with the right to ban (M4, `boxes/peers/edit_participants_box.cpp:2176`)
- [ ] Search for a person and ban them from the list of removed users (M4, `boxes/peers/edit_participants_box.cpp:1279`)
- [x] Add a removed person back to the group (M4, `boxes/peers/edit_participants_box.cpp:2134`)
- [x] Lift the ban of a removed person without adding them (M4, `boxes/peers/edit_participants_box.cpp:2139`)

## Making administrators

- [x] Add an administrator, with the right to; in a small group only as the owner (M4, `boxes/peers/edit_participants_box.cpp:1275`)
- [x] Promote a member to admin from the menu of the row (M4, `boxes/peers/edit_participants_box.cpp:2151`)
- [x] Confirm making a restricted, removed or absent person an admin; be told when it is not allowed (M4, `boxes/peers/add_participants_box.cpp:1481`)
- [x] Be asked to make a bot an admin when it cannot join a channel as a member (M4, `boxes/add_contact_box.cpp:229`)
- [x] Open the rights of an administrator from the menu of the row or by a click on it (M4, `boxes/peers/edit_participants_box.cpp:2150`)
- [x] Choose the rights of an administrator one by one, if you appointed them or own the chat (M4, `boxes/peers/edit_participant_box.cpp:587`)
- [x] See who made a person an administrator and when (M4, `boxes/peers/edit_participant_box.cpp:499`)
- [x] Dismiss an administrator, after a question (M4, `boxes/peers/edit_participant_box.cpp:709`)
- [ ] Confirm that a bot approves new members, or keep the bot that does it now (M4, `boxes/peers/edit_participant_box.cpp:95`)

## Rights of an administrator

- [x] Let an admin change the info of a group or channel (M4, `boxes/peers/edit_peer_permissions_box.cpp:140`)
- [x] Let an admin manage welcome messages; for a bot, send them (M4, `boxes/peers/edit_peer_permissions_box.cpp:145`)
- [x] Let an admin post messages in a channel (M4, `boxes/peers/edit_peer_permissions_box.cpp:196`)
- [x] Let an admin edit posts of others in a channel (M4, `boxes/peers/edit_peer_permissions_box.cpp:197`)
- [x] Let an admin delete messages of others in a group or channel (M4, `boxes/peers/edit_peer_permissions_box.cpp:147`)
- [x] Let an admin ban people of a group or channel (M4, `boxes/peers/edit_peer_permissions_box.cpp:148`)
- [x] Let an admin add people and invite them by link (M4, `boxes/peers/edit_peer_permissions_box.cpp:150`)
- [x] Let an admin manage topics (M4, `boxes/peers/edit_peer_permissions_box.cpp:152`)
- [x] Let an admin pin messages in a group (M4, `boxes/peers/edit_peer_permissions_box.cpp:153`)
- [x] Let an admin post stories of a group or channel (M4, `boxes/peers/edit_peer_permissions_box.cpp:156`)
- [x] Let an admin edit stories of others in a group or channel (M4, `boxes/peers/edit_peer_permissions_box.cpp:157`)
- [x] Let an admin delete stories of others in a group or channel (M4, `boxes/peers/edit_peer_permissions_box.cpp:158`)
- [x] Let an admin manage the video chats of a group or the live streams of a channel (M4, `boxes/peers/edit_peer_permissions_box.cpp:161`)
- [x] Let an admin manage the direct messages of a channel (M4, `boxes/peers/edit_peer_permissions_box.cpp:211`)
- [x] Let an admin edit the tags of members (M4, `boxes/peers/edit_peer_permissions_box.cpp:162`)
- [x] Let an admin remain anonymous in a group (M4, `boxes/peers/edit_peer_permissions_box.cpp:163`)
- [ ] Let an admin add new admins, and see what that means (M4, `boxes/peers/edit_peer_permissions_box.cpp:164`)
- [ ] Let a bot process the requests to join through its own interface (M4, `boxes/peers/edit_peer_permissions_box.cpp:169`)

## Tags

- [ ] Add or edit your own tag in a group from the list of members or the explanation of tags (M4, `boxes/peers/edit_participants_box.cpp:2102`)
- [ ] Add or edit the tag of another member from the list of members or the menu of a message, with the right (M4, `boxes/peers/edit_participants_box.cpp:2105`)
- [ ] Give a person a tag while editing their admin rights or their restrictions (M4, `boxes/peers/edit_participant_box.cpp:680`)
- [ ] Type a tag of up to 16 characters with a preview in a message, or clear it (M4, `boxes/peers/edit_participants_box.cpp:3036`)
- [x] Click on a tag in the chat to learn what it means and who may change tags (M4, `history/view/history_view_name_line.cpp:203`)

## Handing over ownership

- [ ] Hand over a group or channel to an admin who has all rights, after a question (M4, `boxes/peers/edit_participant_box.cpp:861`)
- [ ] See what is needed first, such as two-step verification and its age, and set a password from there (M4, `boxes/peers/channel_ownership_transfer.cpp:35`)
- [ ] Enter the two-step password to hand over ownership (M4, `boxes/peers/channel_ownership_transfer.cpp:94`)
- [ ] See the new owner, or why it failed: too many public chats, admin limit, no access (M4, `boxes/peers/channel_ownership_transfer.cpp:109`)
