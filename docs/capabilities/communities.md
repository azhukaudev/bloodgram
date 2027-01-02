# communities

Communities.

- Milestone M4, 57 abilities, about 9,000 lines in the original
- Needs [manage](manage.md), [members](members.md), [chatlist](chatlist.md)
- Most of it in the original: `info/community_requests/info_community_requests_widget.cpp`, `boxes/peers/community_box.cpp`, `api/api_communities.cpp`, `data/data_community.cpp`, `boxes/peers/add_to_community_box.cpp`

## In the list of chats

- [ ] Show the chats of a community as one row with their names, or as separate chats (M4, `boxes/peers/community_box.cpp:230`)
- [ ] Ungroup a collapsed community from its menu, after a question, or by the quick swipe action (M4, `window/window_peer_menu.cpp:863`)
- [ ] See on the picture of a chat that it belongs to a community and open the community by the badge (M4, `dialogs/dialogs_row.cpp:479`)
- [ ] See the chats of an open community: joined, open to view, and hidden ones that take requests (M4, `dialogs/dialogs_inner_widget.cpp:1651`)
- [ ] See above the chats of a community how many chats wait to join it (M4, `dialogs/dialogs_widget.cpp:1284`)
- [ ] Add a chat with the button below the chats of a community (M4, `dialogs/dialogs_widget.cpp:1334`)
- [ ] Mark all chats of a community as read at once (M4, `window/window_peer_menu.cpp:771`)
- [ ] Open a community in its own window (M4, `window/window_peer_menu.cpp:813`)
- [ ] Open the page of a community from the menu above its chats (M4, `window/window_peer_menu.cpp:1894`)
- [ ] Search in all chats of a community from its page, its menu or by the search shortcut (M4, `info/profile/info_profile_top_bar.cpp:595`)
- [ ] Manage a community from the menu above its chats or from its page (M4, `window/window_peer_menu.cpp:1901`)

## Page of a community

- [ ] Open the page of a community from a chat or its profile, with the number of its chats (M4, `info/community/info_community_widget.cpp:72`)
- [ ] See the chats of a community that you are in, and open one (M4, `boxes/peers/community_box.cpp:374`)
- [ ] See the chats you can view without joining, and read them (M4, `boxes/peers/community_box.cpp:377`)
- [ ] See its hidden chats, as their member or a community admin; others are told they need an invitation (M4, `boxes/peers/community_box.cpp:380`)
- [ ] Confirm joining a group or channel of a community (M4, `boxes/peers/community_box.cpp:191`)
- [ ] See on the profile of a chat that it is hidden to all but its members (M4, `info/profile/info_profile_actions.cpp:2770`)
- [ ] Add a community to a folder (M4, `info/profile/info_profile_actions.cpp:2708`)

## Making and adding

- [ ] Create a community from the settings of your group, channel or bot (M4, `boxes/peers/add_to_community_box.cpp:467`)
- [ ] Name a new community; an empty name is refused (M4, `boxes/peers/add_to_community_box.cpp:241`)
- [ ] Add your group, channel or bot to a community from its settings (M4, `boxes/peers/edit_peer_info_box.cpp:1945`)
- [ ] Choose one of your existing communities for the chat, and confirm (M4, `boxes/peers/add_to_community_box.cpp:489`)
- [ ] Add a chat from the page or settings of a community, if members may do so or with the right to (M4, `boxes/peers/community_box.cpp:462`)
- [ ] Pick one of your public groups, channels or bots to add (M4, `boxes/peers/community_box.cpp:619`)
- [ ] Choose if all in the community see the chat or only its members, warned that it cannot be changed (M4, `boxes/peers/add_to_community_box.cpp:295`)
- [ ] Learn that the chat was added, or that its admins were asked to add it (M4, `boxes/peers/add_to_community_box.cpp:386`)
- [ ] Be told that a community has reached its limit of chats and bots (M4, `boxes/peers/add_to_community_box.cpp:403`)
- [ ] Create a new group inside a community (M4, `boxes/peers/community_box.cpp:767`)
- [ ] Create a new channel inside a community (M4, `boxes/peers/community_box.cpp:805`)
- [ ] Remove a group, channel or bot from its community in the settings of the chat, after a question (M4, `boxes/peers/edit_peer_info_box.cpp:1904`)
- [ ] Remove a chat from the menu of its row in the community, after a question (M4, `boxes/peers/community_box.cpp:158`)
- [ ] Read in a chat who added it to a community or that it left, and open the community (M4, `history/view/media/history_view_community_added.cpp:193`)

## Settings of a community

- [ ] Rename a community and change its photo (M4, `boxes/peers/manage_community_box.cpp:159`)
- [ ] Let all members add chats to a community, or only its admins (M4, `boxes/peers/manage_community_box.cpp:218`)
- [ ] Open the administrators of a community (M4, `boxes/peers/manage_community_box.cpp:232`)
- [ ] Open the people removed from a community (M4, `boxes/peers/manage_community_box.cpp:266`)
- [ ] Open, add and remove the chats of a community in its settings (M4, `boxes/peers/manage_community_box.cpp:281`)
- [ ] Delete a community after a question; its chats stay (M4, `boxes/peers/manage_community_box.cpp:294`)
- [ ] Undo deleting a community for a few seconds (M4, `dialogs/dialogs_undo.cpp:38`)

## Requests to add chats

- [ ] Open the waiting requests, with their number, from the page or the settings of a community (M4, `boxes/peers/community_box.cpp:260`)
- [ ] See who suggested a chat, and open that person (M4, `info/community_requests/info_community_requests_widget.cpp:295`)
- [ ] Open a suggested chat, or learn that it is invite-only or visible only to its members (M4, `info/community_requests/info_community_requests_widget.cpp:828`)
- [ ] Write to the owner of a hidden chat that was suggested (M4, `info/community_requests/info_community_requests_widget.cpp:178`)
- [ ] Add a suggested chat to a community (M4, `info/community_requests/info_community_requests_widget.cpp:768`)
- [ ] Decline a suggested chat (M4, `info/community_requests/info_community_requests_widget.cpp:769`)
- [ ] Undo adding or declining a suggested chat for a few seconds (M4, `info/community_requests/info_community_requests_widget.cpp:909`)
- [ ] Add all suggested chats, after a question (M4, `info/community_requests/info_community_requests_widget.cpp:1262`)
- [ ] Decline all suggested chats, after a question (M4, `info/community_requests/info_community_requests_widget.cpp:1258`)
- [ ] Go from the requests to the settings of a community (M4, `info/community_requests/info_community_requests_widget.cpp:1179`)

## Admins and bans

- [ ] Confirm making a person an admin of a community (M4, `boxes/peers/edit_participants_box.cpp:458`)
- [ ] Let an admin edit the name of a community (M4, `boxes/peers/edit_peer_permissions_box.cpp:129`)
- [ ] Let an admin edit the list of chats of a community (M4, `boxes/peers/edit_peer_permissions_box.cpp:132`)
- [ ] Let an admin ban members of a community (M4, `boxes/peers/edit_peer_permissions_box.cpp:134`)
- [ ] Learn that you were made an admin of a community (M4, `boxes/peers/community_box.cpp:714`)
- [ ] Accept being an admin of a community (M4, `boxes/peers/community_box.cpp:722`)
- [ ] Decline being an admin of a community and lose access to its tools (M4, `boxes/peers/community_box.cpp:744`)
- [ ] Ban a person from all chats of a community, warned that their own chats leave it too (M4, `boxes/peers/community_box.cpp:636`)
