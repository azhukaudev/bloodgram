# invites

Invite links, join requests.

- Milestone M4, 64 abilities, about 11,000 lines in the original
- Needs [manage](manage.md), [links](links.md)
- Most of it in the original: `boxes/peers/edit_peer_invite_link.cpp`, `boxes/peers/edit_peer_invite_links.cpp`, `api/api_invite_links.cpp`, `boxes/peers/edit_peer_requests_box.cpp`, `api/api_chat_invite.cpp`

## Joining by a link

- [ ] See a chat from an invite link before joining: picture, about, number of people, known members (M4, `api/api_chat_invite.cpp:445`)
- [x] Join a group or channel from an invite link (M4, `api/api_chat_invite.cpp:642`)
- [x] Ask to join from an invite link that needs approval, and be told that the request was sent (M4, `api/api_chat_invite.cpp:639`)
- [x] Be told that an invite link has expired or that the group is full (M4, `api/api_chat_invite.cpp:192`)
- [ ] Ask to join from the preview of an invite link in a message (M4, `history/view/media/history_view_web_page.cpp:187`)
- [ ] Ask to join a public group or channel where admins approve new members (M4, `history/view/controls/history_view_bottom_controls.cpp:473`)
- [ ] Look into a chat by its link for a limited time, then be asked to join (M4, `window/window_session_controller.cpp:2727`)
- [ ] Pass the check of a bot in a web app before joining, and learn if the request was approved (M5, `inline_bots/bot_attach_web_view.cpp:1062`)

## Invite links of a chat

- [ ] Open the invite links of a group or channel with their number, with the right to invite (M4, `boxes/peers/edit_peer_info_box.cpp:1772`)
- [ ] See the primary link in the invite links, in the type of a chat and while a chat is made (M4, `boxes/peers/edit_peer_invite_links.cpp:928`)
- [x] Copy the primary link from its menu, its button or by a click on it (M4, `boxes/peers/edit_peer_invite_link.cpp:1242`)
- [x] Share the primary link to chats (M4, `boxes/peers/edit_peer_invite_link.cpp:1246`)
- [ ] Show the QR code of the primary link (M4, `boxes/peers/edit_peer_invite_link.cpp:1250`)
- [x] Revoke the primary link and get a new one, after a question (M4, `boxes/peers/edit_peer_invite_link.cpp:1255`)
- [ ] See how many people joined by the primary link, with pictures, and open its page (M4, `boxes/peers/edit_peer_invite_link.cpp:1357`)
- [ ] See for each link in the list how many joined, how many wait and if it needs approval (M4, `boxes/peers/edit_peer_invite_links.cpp:167`)
- [ ] See in the list how many days a link has left or that it has expired (M4, `boxes/peers/edit_peer_invite_links.cpp:202`)
- [ ] Copy an invite link from its menu, its button or by a click on it (M4, `boxes/peers/edit_peer_invite_links.cpp:583`)
- [ ] Share an invite link to several chats or topics at once, with a comment (M4, `boxes/peers/edit_peer_invite_links.cpp:586`)
- [ ] Show the QR code of an invite link (M4, `boxes/peers/edit_peer_invite_links.cpp:590`)
- [ ] Edit an invite link from its menu (M4, `boxes/peers/edit_peer_invite_links.cpp:597`)
- [ ] Revoke an invite link from its menu, after a question (M4, `boxes/peers/edit_peer_invite_links.cpp:600`)
- [ ] Open the menu of an invite link by its dots or the right button (M4, `ui/controls/invite_link_label.cpp:83`)
- [ ] See which other admins made links, with their number, as the owner (M4, `boxes/peers/edit_peer_invite_links.cpp:986`)
- [ ] See the invite links made by another admin (M4, `boxes/peers/edit_peer_invite_links.cpp:830`)
- [ ] See the revoked links (M4, `boxes/peers/edit_peer_invite_links.cpp:998`)
- [ ] Delete a revoked link from its menu or its page, after a question (M4, `boxes/peers/edit_peer_invite_links.cpp:578`)
- [ ] Delete all revoked links at once, after a question (M4, `boxes/peers/edit_peer_invite_links.cpp:1022`)

## Page of a link

- [ ] Open the page of an invite link from the list (M4, `boxes/peers/edit_peer_invite_links.cpp:543`)
- [ ] See who created an invite link and when (M4, `boxes/peers/edit_peer_invite_link.cpp:681`)
- [ ] See when an invite link expires, that it has expired or that its uses are used up (M4, `boxes/peers/edit_peer_invite_link.cpp:430`)
- [ ] Make an invite link that has run out work again by changing its limits (M4, `ui/controls/invite_link_buttons.cpp:70`)
- [ ] See who joined by an invite link and when (M4, `boxes/peers/edit_peer_invite_link.cpp:736`)
- [ ] See who joined through a link of a folder (M4, `boxes/peers/edit_peer_invite_link.cpp:826`)
- [ ] See how many uses of an invite link are left (M4, `boxes/peers/edit_peer_invite_link.cpp:748`)
- [ ] See the people waiting to join by an invite link and when they asked (M4, `boxes/peers/edit_peer_invite_link.cpp:507`)
- [ ] Let a person join from the page of the link (M4, `boxes/peers/edit_peer_invite_link.cpp:970`)
- [ ] Dismiss a request to join from the page of the link (M4, `boxes/peers/edit_peer_invite_link.cpp:975`)

## Making or editing a link

- [ ] Create one more invite link with limits (M4, `boxes/peers/edit_peer_invite_links.cpp:235`)
- [ ] Change the settings of an invite link and save (M4, `ui/boxes/edit_invite_link.cpp:100`)
- [ ] Name an invite link (M4, `ui/boxes/edit_invite_link.cpp:201`)
- [ ] Let an invite link end after an hour, a day, a week or never (M4, `ui/boxes/edit_invite_link.cpp:249`)
- [ ] Choose an own date when an invite link ends (M4, `ui/boxes/edit_invite_link.cpp:359`)
- [ ] Limit how many people can use an invite link (M4, `ui/boxes/edit_invite_link.cpp:262`)
- [ ] Enter an own number of people for an invite link (M4, `ui/boxes/edit_invite_link.cpp:384`)
- [ ] Require that admins approve people who come by an invite link (M4, `ui/boxes/edit_invite_link.cpp:433`)
- [ ] See that a bot handles the requests to join (M4, `ui/boxes/edit_invite_link.cpp:63`)
- [ ] Ask a monthly fee in Stars for an invite link of a channel; it cannot be changed later (M5, `ui/boxes/edit_invite_link_session.cpp:51`)
- [ ] Apply a change of the approval of new members to the existing invite links too (M4, `boxes/peers/edit_peer_type_box.cpp:83`)

## People who ask to join

- [ ] See above a chat how many people ask to join, with pictures, or the name of the only one (M4, `ui/chat/requests_bar.cpp:71`)
- [ ] Open the requests to join from the bar above the chat (M4, `ui/chat/requests_bar.cpp:241`)
- [ ] See requests to join a group with topics above its topics (M4, `dialogs/dialogs_widget.cpp:2563`)
- [ ] Open the requests to join with their number from the settings or the profile of a chat (M4, `boxes/peers/edit_peer_info_box.cpp:2040`)
- [ ] Search the people who ask to join (M4, `boxes/peers/edit_peer_requests_box.cpp:688`)
- [ ] Open the page of a person who asks to join (M4, `boxes/peers/edit_peer_requests_box.cpp:416`)
- [ ] Let a person join from the list of requests (M4, `boxes/peers/edit_peer_requests_box.cpp:250`)
- [ ] Dismiss a request to join from the list of requests (M4, `boxes/peers/edit_peer_requests_box.cpp:252`)
- [ ] See above a chat that the person writes because of a request to join, to which chat and when (M4, `history/view/history_view_contact_status.cpp:1201`)

## When adding people fails

- [ ] Be told that a big channel takes new people only by link (M4, `boxes/max_invite_box.cpp:45`)
- [ ] Copy or create the invite link from the box about that limit (M4, `boxes/max_invite_box.cpp:95`)
- [ ] See who could not be added because of privacy settings or without Premium (M4, `boxes/peers/add_participants_box.cpp:462`)
- [x] Choose who of them gets an invite link instead (M4, `boxes/peers/add_participants_box.cpp:610`)
- [x] Send the invite link to them in private and see that it was sent, or skip it (M4, `boxes/peers/add_participants_box.cpp:1155`)
- [ ] See how many Stars it costs to send links to people who charge for messages (M5, `boxes/peers/add_participants_box.cpp:1161`)
