# chat

The list of messages: load, scroll, jump, select, top bar, pinned bar.

- Milestone M2, 92 abilities, about 30,000 lines in the original
- Needs [message](message.md), [data](data.md)
- Most of it in the original: `history/view/history_view_list_widget.cpp`, `ui/boxes/calendar_box.cpp`, `history/history.cpp`, `history/history_widget.cpp`, `ui/effects/message_sending_text_flight.cpp`

## Load and scroll

- [x] Have older and newer messages load around the current place (M2, `apiwrap.cpp:3920`)
- [x] See a line where the unread messages begin (M2, `history/history.cpp:2838`)
- [x] Mark a chat as read while its messages come into view (M2, `data/data_histories.cpp:186`)
- [x] See the date of the messages at the top while scrolling (M2, `history/view/history_view_list_widget.cpp:1905`)
- [ ] Scroll by the middle button: click it, or hold it and move the mouse (M2, `history/view/history_view_list_widget.cpp:4928`)
- [ ] Scroll the messages with Page Up and Page Down, or arrows when the field is empty, while the field has focus (M2, `history/history_widget.cpp:9957`)
- [x] Scroll to the end of the chat with Enter in the empty field (M2, `history/view/controls/history_view_compose_controls.cpp:3496`)
- [ ] Have voice messages scroll into view while they play one after another (M3, `history/view/history_view_chat_section.cpp:5110`)
- [ ] See text of a bot appear while it is written (M2, `api/api_updates.cpp:1327`)
- [x] See own messages turn read at once (M2, `api/api_updates.cpp:2091`)
- [ ] See views of channel posts grow while reading (M2, `api/api_views.cpp:85`)
- [ ] See messages vanish when their timer ends (M2, `data/data_session.cpp:3310`)
- [ ] See deleted messages turn to dust and the chat close the gap (M2, `ui/effects/thanos_effect_controller.cpp:301`)
- [ ] See a sent message fly from the field into the chat (M2, `ui/effects/message_sending_text_flight.cpp:658`)
- [x] Go back to the chat and the place one came from, with the button or Escape, several steps (M2, `mainwidget.cpp:2560`)
- [ ] Go back by swiping right with two fingers (M2, `ui/controls/swipe_handler.cpp:635`)
- [x] Close things one by one with Escape: selection, search, reply or edit, and at last the chat (M2, `history/history_widget.cpp:11766`)

## Jump

- [x] Jump to the newest message with the round button that shows the count of unread ones (M2, `history/view/history_view_corner_buttons.cpp:307`)
- [x] Return with the round button to the message from which you jumped to a reply (M2, `history/view/history_view_corner_buttons.cpp:311`)
- [x] Skip the way back and go to the end by Cmd and a click on the round button (M2, `history/view/history_view_corner_buttons.cpp:308`)
- [x] Jump to the next unread mention, with their count on the button (M2, `history/view/history_view_corner_buttons.cpp:315`)
- [x] Jump to the next unread reaction to your message, with their count on the button (M2, `history/view/history_view_corner_buttons.cpp:342`)
- [ ] Jump to the next unread vote in your poll, and mark all votes as read from the menu of the button (M5, `history/history_unread_things.cpp:54`)
- [x] Mark all mentions of a chat as read from the menu of the button (M2, `history/view/history_view_corner_buttons.cpp:276`)
- [x] Mark all reactions of a chat as read from the menu of the button (M2, `history/view/history_view_corner_buttons.cpp:279`)
- [ ] See the message, quote or option you jumped to highlighted (M2, `history/history_view_highlight_manager.cpp:38`)
- [x] See a note that the message of a link or reply no longer exists (M2, `history/view/history_view_corner_buttons.cpp:742`)
- [ ] Pull up at the end of a channel to go to the next unread one, with a trackpad tap; a note if none is left (M2, `history/history_view_pull_to_next_channel.cpp:738`)
- [ ] Switch in settings whether pulling at the end of a channel goes to the next unread one (M2, `settings/sections/settings_chat.cpp:1749`)

## Calendar

- [x] Click the floating date to open the calendar (M2, `history/history_inner_widget.cpp:5698`)
- [x] Jump to a date from the calendar of a chat (M2, `window/window_session_controller.cpp:3426`)
- [x] See a photo or video from the chat on each day of the calendar (M2, `window/window_session_controller.cpp:3382`)
- [x] Go through the months of a calendar by scrolling or with the arrow buttons (M2, `ui/boxes/calendar_box.cpp:1307`)
- [x] Jump to the first or last day of a calendar by holding an arrow button (M2, `ui/boxes/calendar_box.cpp:1392`)
- [x] Choose month and year by clicking the title of a calendar (M2, `ui/boxes/calendar_box.cpp:1289`)
- [x] Go through a calendar with arrow and page keys, and to its first or last month with Home and End (M2, `ui/boxes/calendar_box.cpp:1594`)
- [ ] Choose days in the calendar and delete a private chat's messages of them, for both too; Esc ends the choice (M2, `window/window_session_controller.cpp:3348`)

## Pinned messages

- [x] See the pinned message above the chat, with its number and marks at the left when there are several (M2, `history/view/history_view_pinned_bar.cpp:229`)
- [x] See the picture of a pinned or replied message in its bar, blurred under a spoiler (M2, `ui/chat/message_bar.cpp:435`)
- [x] Jump to the pinned message by a click on its bar; each click goes to an earlier one (M2, `history/history_widget.cpp:10605`)
- [x] Go to the next, newer pinned message by a right click on the bar (M2, `history/view/controls/history_view_top_controls.cpp:941`)
- [x] Open the list of all pinned messages with the button of the bar when there are several (M2, `history/view/controls/history_view_top_controls.cpp:1084`)
- [x] Press the button of a bot's message right in the pinned bar (M2, `ui/chat/pinned_bar.cpp:105`)
- [x] Open the list of pinned messages from the bar's right-click menu when it shows a bot's button (M2, `history/history_widget.cpp:10594`)
- [x] Unpin the only pinned message with the cross of the bar, after a question (M2, `history/view/controls/history_view_top_controls.cpp:1098`)
- [x] Hide the pinned bar for yourself when you may not unpin, with undo for a few seconds (M2, `history/view/controls/history_view_top_controls.cpp:1101`)
- [x] See the hidden pinned bar again when a new message is pinned (M2, `history/view/controls/history_view_top_controls.cpp:799`)
- [x] See all pinned messages of a chat in a list with their count (M2, `history/view/history_view_pinned_section.cpp:606`)
- [x] Go to a message in its chat from the pinned list or a preview, by its menu or the button beside it (M2, `history/view/history_view_context_menu.cpp:1074`)
- [x] Unpin all messages from the pinned list, with the right to, after a question, with undo for a few seconds (M2, `history/view/history_view_pinned_section.cpp:322`)
- [x] Hide the pinned bar for yourself from the pinned list, without the right to unpin (M2, `history/view/history_view_pinned_section.cpp:315`)

## Select and drag

- [x] Start selecting messages from the menu of a message; an album is selected whole (M2, `history/view/history_view_context_menu.cpp:1328`)
- [x] Select one photo or file out of an album (M2, `history/view/history_view_context_menu.cpp:1333`)
- [x] Start selecting by a click on the time of a message (M2, `history/view/history_view_list_widget.cpp:5757`)
- [x] Add or remove a message by clicking it while others are selected (M2, `history/view/history_view_list_widget.cpp:5745`)
- [x] Select up to 100 messages by dragging across them, with the list scrolling at the edges (M2, `history/view/history_view_list_widget.cpp:5772`)
- [ ] Select all messages from the last selected one up to this one from the menu (M2, `history/view/history_view_context_menu.cpp:1338`)
- [ ] Clear the selection from the menu (M2, `history/view/history_view_context_menu.cpp:1305`)
- [x] Clear the selection by the button in the top bar (M2, `history/view/history_view_top_bar_widget.cpp:154`)
- [ ] Drag a photo out of the chat into another app (M3, `history/view/history_view_drag.cpp:55`)
- [ ] Drag a downloaded file out of the chat into another app (M3, `history/view/history_view_list_widget.cpp:6258`)
- [ ] Drag a link or selected text out of the chat (M2, `history/view/history_view_list_widget.cpp:6195`)

## Top bar and menu

- [x] Open the menu of the chat from the top bar (M2, `history/view/history_view_top_bar_widget.cpp:422`)
- [x] Open the menu of the chat by Cmd+\ (M2, `core/shortcuts.cpp:627`)
- [ ] Find the buttons of the top bar that do not fit in its menu (M2, `ui/controls/action_bar.cpp:181`)
- [x] See in the top bar the number of members of a group, or that you are no longer in it (M2, `history/view/history_view_top_bar_widget.cpp:1993`)
- [ ] See the members of a group in a list that drops from the top bar (M2, `history/view/history_view_group_members_widget.cpp:33`)
- [x] Go to the discussion group of a channel from its menu (M2, `window/window_peer_menu.cpp:1085`)
- [ ] See the time after which a chat's new messages vanish (M2, `data/data_peer.cpp:2226`)
- [x] See who is typing in a chat, topic or comments, also several people at once (M2, `history/view/history_view_send_action.cpp:253`)
- [x] See who records or sends a voice, video, round video, photo or file, chooses a sticker or plays a game (M2, `history/view/history_view_send_action.cpp:266`)
- [ ] Let others see that you type, choose a sticker, record or send a file (M2, `history/history_widget.cpp:2466`)
- [ ] Undo the last action from its note by the button or Cmd+Z, unless the field has changes to undo (M2, `window/window_undo_toast.cpp:247`)
- [ ] See the title of the chat with sign-in codes in the top bar (M2, `history/view/history_view_top_bar_widget.cpp:650`)
- [x] Open the menu of the chat with a shortcut (M2, `history/history_widget.cpp:2913`)

## Joining, empty and closed chats

- [x] Join a channel or group with the button in place of the field (M2, `history/history_widget.cpp:496`)
- [ ] Join a group from the bar under its comments or replies (M2, `history/view/controls/history_view_bottom_controls.cpp:302`)
- [ ] See a greeting or info in an empty chat (M2, `history/view/history_view_chat_section.cpp:6485`)
- [ ] Send the greeting sticker shown in an empty chat with one click (M3, `history/view/history_view_about_view.cpp:303`)
- [ ] Open a similar channel offered after joining a channel (M4, `history/view/media/history_view_similar_channels.cpp:104`)
- [ ] View all similar channels; without Premium see only some and the offer (M4, `history/view/media/history_view_similar_channels.cpp:91`)
- [ ] Hide or show the similar channels under the join message (M4, `history/view/media/history_view_similar_channels.cpp:476`)
- [ ] See that a chat is shown because the proxy sponsors it, or as a public service announcement (M2, `history/history_widget.cpp:4916`)
- [ ] See why a chat is not available on this platform instead of its messages (M2, `data/data_peer.cpp:640`)
- [ ] Have a chat close, or not open, with the reason when it is private, unavailable or you lost access (M2, `history/view/history_view_chat_section.cpp:929`)
- [ ] Block screenshots of windows that show protected content (M2, `core/core_screenshot_protection.cpp:60`)
- [ ] Have new messages marked as read and scrolled while the window is not in focus (experimental option) (M4, `mainwindow.cpp:71`)
- [x] Be told why joining failed: in too many groups and channels, no access, or the group is full (M2, `apiwrap.cpp:2105`)
- [ ] See what a group offers in an empty new group (M2, `history/view/history_view_service_message.cpp:1046`)

## Adverts

- [ ] See an advert on top of a chat with a bot, and close it (M2, `history/history_widget.cpp:10786`)
- [x] See that a message is an ad or a recommendation, and for whom (M2, `history/history_item.cpp:1005`)
- [x] Read what an ad on Telegram is (M2, `history/history_item_helpers.cpp:1179`)
