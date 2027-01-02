# forward

Forward and share.

- Milestone M2, 57 abilities, about 14,000 lines in the original
- Needs [chatlist](chatlist.md), [topics](topics.md)
- Most of it in the original: `boxes/share_box.cpp`, `boxes/peer_list_controllers.cpp`, `data/data_session.cpp`, `history/view/history_view_message.cpp`, `history/view/history_view_list_widget.cpp`

## Start

- [x] Forward one message, or its whole album, from its menu (M2, `history/view/history_view_context_menu.cpp:596`)
- [x] Forward one photo out of an album (M3, `history/view/history_view_context_menu.cpp:602`)
- [x] Forward the selected messages from the menu (M2, `history/history_inner_widget.cpp:3853`)
- [x] Forward the selected messages by the button in the top bar, with their count (M2, `history/view/history_view_top_bar_widget.cpp:148`)
- [x] Forward a found message from its menu (M2, `dialogs/dialogs_inner_widget.cpp:4447`)
- [x] Forward up to 100 messages at once (M2, `mtproto/mtproto_config.h:19`)
- [x] Share a channel post or its video message by the button beside it (M2, `history/view/history_view_message.cpp:6428`)
- [x] Send a post to Saved Messages by Cmd+click on the share button (M2, `history/view/history_view_message.cpp:6426`)
- [x] Open a strip of frequent chats by a right click on the share button (M2, `history/history_inner_widget.cpp:2915`)
- [x] Send the post by a click in the strip or with arrows and Enter; see names, close with Escape (M2, `history/view/history_view_top_peers_selector.cpp:208`)
- [x] See that calls and media that destroys itself cannot be forwarded (M2, `data/data_media_types.cpp:1479`)

## Drag

- [x] Drag selected messages onto a chat in the list to forward them (M2, `history/history_inner_widget.cpp:2436`)
- [x] Drag one message by its time onto a chat to forward it (M2, `history/history_inner_widget.cpp:2457`)
- [ ] Hold dragged messages or files over a chat to open it (M2, `dialogs/dialogs_widget.cpp:3923`)
- [x] See the call to choose a chat while dragging messages (M2, `mainwidget.cpp:856`)
- [x] Cancel the drag with Escape or a click (M2, `window/window_history_hider.cpp:62`)
- [ ] Drop a post of a public channel from the window of another account to forward it (M2, `window/window_session_controller_forward.cpp:74`)

## Choose the chats

- [x] Forward to one chat by clicking it, and add text there (M2, `window/window_peer_menu.cpp:3560`)
- [x] Forward to Saved Messages at once without leaving the chat (M2, `window/window_peer_menu.cpp:3536`)
- [x] Mark several chats by click or from the menu of a row and send to all of them at once (M2, `window/window_peer_menu.cpp:3297`)
- [x] Find Saved Messages first, marked as the place to forward to (M2, `boxes/peer_list_controllers.cpp:1038`)
- [x] Find archived chats and contacts without a chat in the list (M2, `boxes/share_box.cpp:1033`)
- [x] Show only the chats of a folder (M2, `window/window_peer_menu.cpp:3483`)
- [x] Search chats by name, and people and groups by username (M2, `boxes/share_box.cpp:263`)
- [x] Take a marked chat out by removing its chip (M2, `boxes/share_box.cpp:422`)
- [ ] Move through the chats and topics with arrows and page keys, mark one with Enter (M2, `boxes/share_box.cpp:643`)
- [x] Send to the marked chats with Cmd+Enter from the search field (M2, `boxes/share_box.cpp:433`)
- [ ] Choose a topic of a group with topics (M2, `boxes/peer_list_controllers.cpp:927`)
- [ ] Search the topics of a chosen group (M2, `boxes/share_topic_grid.cpp:150`)
- [ ] Go back from the topics to the chats with Escape (M2, `boxes/share_topic_grid.cpp:277`)
- [ ] Choose a person inside the direct messages of a channel (M4, `boxes/peer_list_controllers.cpp:951`)
- [ ] See your own channel first when forwarding from its direct messages (M4, `window/window_peer_menu.cpp:3345`)
- [ ] Choose a chat inside a community, also a topic of it (M4, `boxes/peer_list_controllers.cpp:990`)
- [ ] Choose a new thread with a bot, or all its messages (M5, `boxes/peer_list_controllers.cpp:1198`)
- [x] See why a message cannot go to a chat, such as no voice messages, contacts and Premium only (M2, `boxes/share_box.cpp:2159`)
- [ ] Choose one chat where a link, bot or button asks for it, with only the kinds it takes (M2, `window/window_peer_menu.cpp:2951`)
- [ ] Open a community while sharing, mark several of its chats and see how many are marked (M4, `boxes/share_box.cpp:1776`)

## How it is forwarded

- [x] See above the field from whom and how many messages are forwarded, and if names are hidden (M2, `history/view/controls/history_view_forward_panel.cpp:163`)
- [x] Switch between names, no names and no captions by a right click on that bar (M2, `history/view/controls/history_view_compose_controls.cpp:582`)
- [ ] See in the options how the forwarded messages will look (M2, `history/view/controls/history_view_draft_options.cpp:1441`)
- [x] Hide or show the names of the senders (M2, `history/view/controls/history_view_draft_options.cpp:1291`)
- [x] Hide or show the captions; without captions the names are hidden too (M2, `history/view/controls/history_view_draft_options.cpp:1312`)
- [ ] Be told that hiding the sender of an article needs Premium (M5, `history/view/controls/history_view_draft_options.cpp:1268`)
- [x] Change the recipient of a forward (M2, `history/view/controls/history_view_draft_options.cpp:1328`)
- [x] Do not forward the chosen messages, from the options (M2, `history/view/controls/history_view_draft_options.cpp:1342`)
- [ ] Write a comment for the chosen chats, with formatting and emoji (M2, `window/window_peer_menu.cpp:3578`)
- [ ] Send the typed text as a reply to the forwarded messages, from the menu of the send button (M2, `history/view/controls/history_view_compose_controls.cpp:4576`)
- [ ] Forward silently, at a chosen time or when the person is online, from the send menu (M2, `window/window_peer_menu.cpp:3735`)
- [ ] See and confirm the price in Stars for chats that charge (M5, `window/window_peer_menu.cpp:3647`)

## Share and after

- [ ] Copy the link of a post, or the link being shared, from the box while no chat is marked (M2, `boxes/share_box.cpp:777`)
- [ ] Share a link to chosen chats with a comment (M2, `boxes/share_box.cpp:2583`)
- [ ] Share an image to chosen chats (M2, `boxes/share_box.cpp:2630`)
- [ ] Keep the current time of a video when sharing it (M3, `boxes/share_box.cpp:2332`)
- [x] See to whom the messages were forwarded (M2, `chat_helpers/share_message_phrase_factory.cpp:38`)
- [x] Open Saved Messages from the note after saving a message (M2, `chat_helpers/share_message_phrase_factory.cpp:76`)
- [x] Be told that the source of a message forbids forwards (M2, `apiwrap.cpp:714`)
- [ ] Open Saved Messages from the note shown after tagging a message forwarded there (M2, `history/view/history_view_self_forwards_tagger.cpp:286`)
