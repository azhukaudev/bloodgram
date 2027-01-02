# topics

Topics, saved messages by chat, direct messages of a channel.

- Milestone M2, 102 abilities, about 26,000 lines in the original
- Needs [chat](chat.md), [chatlist](chatlist.md)
- Most of it in the original: `data/data_saved_sublist.cpp`, `history/view/history_view_subsection_tabs.cpp`, `data/data_forum_topic.cpp`, `ui/controls/subsection_tabs_slider.cpp`, `data/data_replies_list.cpp`

## Make and manage topics

- [x] Create a topic from the menu or an empty group, where allowed, with a name and Enter (M2, `window/window_peer_menu.cpp:1786`)
- [x] Change the colour of the letter icon of a new topic by clicking it (M2, `boxes/peers/edit_forum_topic_box.cpp:479`)
- [ ] Choose an emoji as the icon of a topic, seeing which need Premium (M3, `boxes/peers/edit_forum_topic_box.cpp:504`)
- [x] Edit a topic from its menu or page, as its author or with the right to manage topics (M2, `window/window_peer_menu.cpp:1325`)
- [x] Close a topic as its author or with the right to manage topics (M2, `window/window_peer_menu.cpp:553`)
- [ ] Reopen a closed topic from its menu or the bar above it (M2, `window/window_peer_menu.cpp:551`)
- [x] Pin up to 5 topics, with the right to, in an order that all devices share (M2, `window/window_peer_menu.cpp:483`)
- [x] Delete a topic with all its messages, with the right to delete, after a question and with undo (M2, `window/window_peer_menu.cpp:1279`)
- [x] Delete your own topic while it holds at most 10 messages, all yours (M2, `data/data_replies_list.cpp:994`)
- [x] Copy the link of a topic, with a note when it works only for members (M2, `window/window_peer_menu.cpp:1297`)
- [x] Mark a topic as read (M2, `data/data_forum_topic.cpp:384`)
- [ ] Mark all mentions of all topics as read (M2, `data/data_forum.cpp:702`)
- [ ] Rename a thread in the chat with a bot (M5, `boxes/peers/edit_forum_topic_box.cpp:416`)
- [ ] Send a first message that creates its topic in the chat with a bot (M5, `data/data_histories.cpp:1144`)
- [x] Get a question before an unsent new topic is dropped (M2, `history/view/history_view_chat_section.cpp:4312`)

## Walk through topics

- [x] Return to the topic that was open last (M2, `data/data_forum.cpp:374`)
- [x] See the topics with unread messages in the row of a group with topics (M2, `dialogs/ui/dialogs_topics_view.cpp:195`)
- [x] Jump straight to the latest topic by a click on it in the row of a group with topics (M2, `dialogs/dialogs_widget.cpp:942`)
- [x] Return from the topics to the chats by a button and Esc (M2, `dialogs/dialogs_widget.cpp:1010`)
- [x] See a lock on closed topics (M2, `dialogs/ui/dialogs_layout.cpp:855`)
- [x] See that a topic is closed and takes messages only from those who can reopen it (M2, `history/view/history_view_chat_section.cpp:1647`)
- [x] See the name and the group of a topic in the top bar (M2, `history/view/history_view_top_bar_widget.cpp:603`)
- [x] See a hint in a new empty topic (M2, `history/view/history_view_service_message.cpp:1055`)
- [ ] See the badge of the person who made a topic (M2, `history/view/history_view_chat_section.cpp:6492`)
- [ ] See in the empty field to which topic the message goes (M2, `history/history_widget.cpp:8360`)
- [ ] See the scheduled messages of one topic (M2, `data/components/scheduled_messages.cpp:205`)
- [ ] Pull up at the end of a topic to go to the next unread topic (M2, `history/history_view_pull_to_next_channel.cpp:737`)
- [ ] Search inside the topics of a group from its menu or by the shortcut (M2, `window/window_peer_menu.cpp:1882`)
- [ ] Open a topic in a separate window from its preview in the list (M2, `dialogs/dialogs_widget.cpp:933`)
- [ ] Open a group with topics in its own window (M2, `window/window_peer_menu.cpp:845`)
- [ ] Show the list of topics of a group from its profile (M2, `info/profile/info_profile_actions.cpp:2801`)
- [ ] Open the group of a topic from the profile of the topic (M2, `info/profile/info_profile_top_bar.cpp:474`)
- [ ] See which emoji pack the icon of a topic is from and open the pack (M3, `info/profile/info_profile_top_bar.cpp:1864`)
- [x] See service messages about a topic: made, closed, opened, hidden, shown, new name or icon (M2, `history/view/history_view_element.cpp:2074`)
- [ ] Hide the chat list while a group with topics is open (experimental option) (M4, `settings/settings_experimental.cpp:462`)

## All topics as one chat, tabs

- [x] View a group with topics as one list of messages (M2, `window/window_peer_menu.cpp:1836`)
- [ ] Preview all messages of a group with topics by Option and a click on the row "View as messages" (M2, `window/window_peer_menu.cpp:1809`)
- [x] Open all messages in a new window by Cmd and a click on the row "View as messages" (M2, `window/window_peer_menu.cpp:1812`)
- [x] View the group as topics again in a narrow window (M2, `window/window_peer_menu.cpp:1867`)
- [ ] See between messages the topic or person they belong to, and open it by a click (M2, `history/view/history_view_element.cpp:886`)
- [x] Open the topic of a message from its menu or the button in the message (M2, `history/view/history_view_context_menu.cpp:920`)
- [ ] Switch between topics or direct chats by tabs above or beside the chat (M2, `history/view/history_view_subsection_tabs.cpp:310`)
- [x] See messages of all topics together in the first tab (M2, `history/view/history_view_subsection_tabs.cpp:536`)
- [ ] Move the topic tabs between top, bottom and left by a button (M2, `history/view/history_view_subsection_tabs.cpp:732`)
- [ ] Show the topic tabs as text, text with icons, or icons only (M2, `history/view/history_view_subsection_tabs.cpp:674`)
- [x] Open a topic in its own window by Cmd and a click on it (M2, `history/view/history_view_subsection_tabs.cpp:301`)
- [ ] Open the menu of a topic by a right click on its tab (M2, `history/view/history_view_subsection_tabs.cpp:339`)
- [x] Change the order of pinned topic tabs by dragging, with the right to do so (M2, `history/view/history_view_subsection_tabs.cpp:328`)

## Comments and threads

- [x] See where the discussion of a post starts, or that it has no comments yet (M2, `data/data_replies_list.cpp:352`)
- [x] Jump to the start of a thread by clicking the bar above it (M2, `history/view/controls/history_view_top_controls.cpp:427`)
- [x] See that the message a thread began with was deleted (M2, `history/view/controls/history_view_top_controls.cpp:67`)
- [x] Search inside one thread of comments (M2, `history/view/history_view_chat_section.cpp:6883`)

## Saved messages by chat

- [x] Open Saved Messages from the main menu or by shortcut (M2, `window/window_main_menu.cpp:750`)
- [x] See saved messages sorted into chats by where they came from, or that there are none (M2, `info/saved/info_saved_sublists_widget.cpp:148`)
- [x] Open the saved messages of one chat from the list by chat (M2, `info/saved/info_saved_sublists_widget.cpp:70`)
- [x] Open the original chat from messages saved from it, or see that the author hid the account (M2, `history/view/controls/history_view_bottom_controls.cpp:396`)
- [x] Pin a chat inside Saved Messages up to a limit, higher with Premium, in an order all devices share (M2, `data/data_saved_messages.cpp:261`)
- [x] Open one chat of saved messages in its own window (M2, `window/window_peer_menu.cpp:796`)
- [x] Delete one chat of saved messages with all its messages, with undo for a few seconds (M2, `window/window_peer_menu.cpp:4310`)
- [ ] Open a chat of saved messages from your profile (M4, `info/profile/tabs/adapters/info_profile_tab_chats.cpp:50`)
- [ ] See what you saved from a chat on the page of that chat (M4, `info/saved/info_saved_sublist_inline.cpp:205`)
- [ ] Forward selected saved messages from the page of a chat (M4, `info/saved/info_saved_sublist_inline.cpp:261`)
- [ ] Delete selected saved messages from the page of a chat (M4, `info/saved/info_saved_sublist_inline.cpp:264`)

## Direct messages of a channel

- [ ] Open the direct messages of a channel with the button at its bottom, or be told to join first (M2, `history/history_widget.cpp:3183`)
- [ ] See that a channel turned its direct messages off (M2, `data/data_chat_participant_status.cpp:342`)
- [ ] See the service message that direct messages of a channel were turned on (M2, `history/history_item.cpp:7804`)
- [ ] Go to the direct messages of a channel you manage from its menu, with that admin right (M2, `window/window_peer_menu.cpp:1106`)
- [ ] See the number of chats in the direct messages of a channel (M2, `history/view/history_view_top_bar_widget.cpp:2019`)
- [ ] Choose whom to answer in the direct messages of an own channel (M2, `history/history_widget.cpp:9109`)
- [ ] Mark a chat inside Saved Messages or direct messages as read (M2, `data/data_saved_sublist.cpp:602`)
- [ ] Mark a direct-messages chat of a channel as unread (M2, `data/data_histories.cpp:571`)
- [ ] Delete the chat with one person in the direct messages of a channel (M2, `boxes/moderate_messages_box.cpp:1783`)
- [ ] Ban a sender in the direct messages of your channel, after a question (M2, `window/window_peer_menu.cpp:1055`)
- [ ] Unban a sender in the direct messages of your channel (M2, `window/window_peer_menu.cpp:1052`)
- [ ] Open the channel of a direct messages chat from its profile (M2, `info/profile/info_profile_top_bar.cpp:1214`)
- [ ] See in a menu how much a user pays for each message or that it is free (M5, `window/window_peer_menu.cpp:2228`)
- [ ] Stop charging a user for messages to your channel, after a question (M5, `window/window_peer_menu.cpp:4685`)
- [ ] Give back the Stars that a user paid when the fee is removed (M5, `window/window_peer_menu.cpp:4697`)
- [ ] Charge a user again for messages to your channel (M5, `window/window_peer_menu.cpp:2209`)

## Suggested posts

- [ ] Suggest a post to a channel with the button in the field, with price and time (M5, `history/history_widget.cpp:4451`)
- [ ] Type the price of a suggested post, in Stars or Grams (M5, `history/view/controls/history_view_suggest_options.cpp:540`)
- [ ] Be told the lowest price of an offer (M5, `history/view/controls/history_view_suggest_options.cpp:661`)
- [ ] Offer a post for free (M5, `history/view/controls/history_view_suggest_options.cpp:751`)
- [ ] Choose the time to publish a suggested post, or leave it to any time (M5, `history/view/controls/history_view_suggest_options.cpp:86`)
- [ ] Ask as an admin for Stars for publishing a post (M5, `history/view/controls/history_view_suggest_options.cpp:375`)
- [ ] See what the channel gets after the commission, and that Stars are lost if the post is removed early (M5, `history/view/controls/history_view_suggest_options.cpp:485`)
- [ ] See the price and time of the offer in the bar above the field, and change them by a click on it (M5, `history/view/controls/history_view_suggest_options.cpp:959`)
- [ ] Cancel a suggested post with Esc (M5, `history/view/history_view_chat_section.cpp:5310`)
- [ ] Change the price or time of a suggested post while editing it (M5, `history/view/controls/history_view_suggest_options.cpp:747`)
- [ ] Add a price or time offer to a message in the direct messages of a channel from its menu (M5, `history/view/history_view_context_menu.cpp:628`)
- [ ] See above a suggested post who suggested it, its price and time (M5, `history/view/media/history_view_suggest_decision.cpp:330`)
- [ ] See what a changed offer changes: text, price or time (M5, `history/view/media/history_view_suggest_decision.cpp:313`)
- [ ] Approve a suggested post, with its price and time (M5, `history/history_item_components.cpp:1489`)
- [ ] Publish a suggested post now (M5, `history/view/controls/history_view_suggest_options.cpp:102`)
- [ ] Decline a suggested post, with a reason (M5, `history/history_item_components.cpp:1484`)
- [ ] Suggest changes to the text of a suggested post (M5, `history/history_item_components.cpp:1495`)
- [ ] Suggest another price or time for a post (M5, `api/api_suggest_post.cpp:673`)
- [ ] See that a suggested post was accepted and when it is published (M5, `history/view/media/history_view_suggest_decision.cpp:188`)
- [ ] See that a channel declined a suggested post, and the reason (M5, `history/view/media/history_view_suggest_decision.cpp:162`)
- [ ] See that a suggested post failed for lack of money (M5, `history/view/media/history_view_suggest_decision.cpp:140`)
- [ ] See what a suggested post cost, when the channel gets it, and that early removal returns it (M5, `history/view/media/history_view_suggest_decision.cpp:219`)
- [ ] Change the price of a suggested post with the button in place of Send (M2, `ui/controls/send_button.cpp:116`)
