# message

How one message looks and acts: text, links, replies, previews, service messages.

- Milestone M2, 95 abilities, about 31,000 lines in the original
- Needs [data](data.md)
- Most of it in the original: `iv/markdown/iv_markdown_article_layout_blocks.cpp`, `history/view/history_view_message.cpp`, `history/history_item.cpp`, `ui/chat/chat_style.cpp`, `history/view/history_view_element.cpp`

## Select text

- [x] Select text in a message by dragging (M2, `history/view/history_view_list_widget.cpp:5586`)
- [x] Select a word by a double click (M2, `history/view/history_view_list_widget.cpp:4588`)
- [x] Select a paragraph by a triple click (M2, `history/view/history_view_list_widget.cpp:4563`)
- [x] Select whole words by holding Option while dragging (M2, `history/view/history_view_selection_modifier.cpp:20`)
- [x] Select text that begins on a link by holding Option while dragging (M2, `boxes/keys_legend.cpp:382`)
- [x] Widen or narrow the selected text with Shift and the arrows, Home or End (M2, `history/view/history_view_list_widget.cpp:4485`)
- [x] Widen or narrow the selected text by a word with Option, Shift and an arrow (M2, `history/view/history_view_keyboard_text_selection.cpp:59`)
- [ ] See a short note that text was copied, with a spinner while a long copy is prepared (M2, `ui/controls/text_copied_toast.cpp:110`)

## Links in the text

- [x] Open a chat by clicking a mention (M2, `core/click_handler_types.cpp:759`)
- [x] Open a user by a mention without a username, seeing the full name when pointing at it (M2, `core/click_handler_types.cpp:787`)
- [x] Open the owner of a phone number from its menu, or see there that it is not on Telegram (M2, `core/phone_click_handler.cpp:198`)
- [x] Copy a phone number from a message (M2, `core/phone_click_handler.cpp:317`)
- [x] See the name of the bank of a card number and open its page to pay to the card (M2, `core/bank_card_click_handler.cpp:249`)
- [x] Copy a bank card number from a message (M2, `core/bank_card_click_handler.cpp:216`)
- [x] See the full date when pointing at a date in a message (M2, `core/click_handler_types.cpp:1008`)
- [x] Copy a date from a message (M2, `core/click_handler_types.cpp:934`)
- [x] Add a date from a message to the calendar (M2, `core/click_handler_types.cpp:954`)
- [x] Set a reminder for a date in a message, where forwarding is allowed (M2, `core/click_handler_types.cpp:963`)
- [x] Copy monospace text by clicking it (M2, `core/click_handler_types.cpp:895`)
- [x] Copy a code block by clicking its header (M2, `core/ui_integration.cpp:543`)
- [x] See code blocks with highlighted syntax (M2, `ui/chat/chat_style.cpp:145`)
- [x] Open Twitter and Instagram hashtags and mentions from a link preview on those sites (M2, `core/ui_integration.cpp:398`)
- [ ] Have commands in messages work as links only in chats with bots (M5, `ui/item_text_options.cpp:19`)
- [x] See shown spoilers hidden again after leaving the chat (M2, `data/data_session.cpp:2827`)

## Sender

- [x] See each person's name in a colour of its own when they have chosen none (M2, `ui/chat/chat_style.cpp:1515`)
- [x] See the name of the sender by pointing at the picture (M2, `history/history_inner_widget.cpp:6603`)
- [x] Open a menu on the sender's picture beside a message (M2, `history/history_inner_widget.cpp:3021`)
- [x] Open the page of a sender from the menu of the picture (M2, `window/window_peer_menu.cpp:4392`)
- [x] Open the chat of a sender from the menu of the picture (M2, `window/window_peer_menu.cpp:4401`)
- [x] Mention a sender in the field from the menu of the picture (M2, `window/window_peer_menu.cpp:4408`)
- [x] Search messages from a sender from the menu of the picture (M2, `window/window_peer_menu.cpp:4420`)
- [x] See the badge of the owner, an admin, a channel or a custom title next to a name (M2, `history/view/history_view_message.cpp:1134`)
- [x] Learn what the tag of an owner, admin or member next to a name means by clicking it (M2, `boxes/peers/tag_info_box.cpp:446`)
- [x] See the signature of the author of a channel post, in full by pointing when it is shortened (M2, `history/view/history_view_bottom_info.cpp:482`)

## Time and marks

- [x] See the time of a message, and the date of a forwarded one in Saved Messages (M2, `history/view/history_view_bottom_info.cpp:97`)
- [x] See the clock, one tick or two ticks for sending, sent and read (M2, `history/view/history_view_bottom_info.cpp:351`)
- [x] See the mark of an edited message (M2, `history/view/history_view_bottom_info.cpp:640`)
- [x] See the time of the edit in place of the time of sending, where Telegram asks for it (M2, `history/view/history_view_bottom_info.cpp:77`)
- [x] See the full date in a tooltip on the time, with dates of edit, forward and import (M2, `history/view/history_view_element.cpp:745`)
- [x] See the number of views and replies of a post, and exact views and forwards by pointing at it (M2, `history/view/history_view_bottom_info.cpp:417`)
- [x] See the pin mark on a pinned message (M2, `history/view/history_view_bottom_info.cpp:406`)
- [x] See that a message was sent without sound (M2, `history/view/history_view_bottom_info.cpp:383`)
- [x] See that the time of a scheduled post is approximate (M2, `history/view/history_view_bottom_info.cpp:642`)
- [x] See that a message was imported from another app and that its sender has no page (M2, `history/view/history_view_bottom_info.cpp:666`)
- [ ] See that a message is visible to one person only, to whom, or only to you, by a mark or plate (M5, `history/view/media/history_view_ephemeral_plate.cpp:42`)
- [ ] Open the person who alone sees the message (M5, `history/view/media/history_view_ephemeral_plate.cpp:52`)
- [ ] See by the word "updated" that a bot changed a message only for you (M5, `history/view/history_view_bottom_info.cpp:638`)

## Replies, forwards and comments

- [x] Jump to the replied message by a click on its preview (M2, `history/view/history_view_reply.cpp:674`)
- [x] Jump to the answered message from the plate beside a video message (M3, `history/view/media/history_view_gif.cpp:1707`)
- [x] Open the chat of a reply to a message from another chat, or see why it cannot be opened (M2, `history/view/history_view_reply.cpp:654`)
- [x] See that the message a reply answers was deleted, or is still loading (M2, `history/view/history_view_reply.cpp:195`)
- [x] See from whom or which channel a message was forwarded, and open it by a click (M2, `history/history_item_components.cpp:361`)
- [x] See the original source of a forwarded message by pointing at it (M2, `history/history_inner_widget.cpp:6586`)
- [x] Be told that the author hid the account when clicking a forwarded name (M2, `history/history_inner_widget.cpp:5309`)
- [x] Open the sender of a forwarded video message from the plate beside it (M3, `history/view/media/history_view_gif.cpp:1673`)
- [ ] Read why a public service announcement is shown (M2, `history/view/history_view_message.cpp:4710`)
- [x] Go to the original of a forwarded message or post by the button beside it ("View in chat") (M2, `history/view/history_view_message.cpp:6421`)
- [x] See how many comments a post has, who wrote last, and that new ones exist (M2, `history/view/history_view_message.cpp:2557`)
- [ ] Open the comments of a post by the button below it, or be told to join a private channel first (M2, `history/view/history_view_message.cpp:4412`)
- [x] See that the source of a forward is a private chat you cannot open (M2, `window/window_session_controller.cpp:3204`)
- [ ] Get a forwarded voice or video message as not played (M2, `data/data_media_types.cpp:1461`)
- [x] Have a double click on a message do what the settings say: reply, react or nothing (M2, `history/view/history_view_quick_action.cpp:16`)

## Service messages and unsupported ones

- [x] See who joined, was added or came by a link (M2, `history/history_item.cpp:6379`)
- [x] See who left or was removed (M2, `history/history_item.cpp:6508`)
- [x] See who created the group or channel (M2, `history/history_item.cpp:6453`)
- [x] See that the picture of a group was changed or removed (M2, `history/history_item.cpp:6531`)
- [x] See that the name of a group was changed (M2, `history/history_item.cpp:6548`)
- [x] See that someone made a screenshot in the chat (M2, `history/history_item.cpp:6626`)
- [x] See that two people came near each other (M2, `history/history_item.cpp:6758`)
- [x] See that a message was pinned, and jump to it (M2, `history/history_item.cpp:8759`)
- [ ] See a notice for a message this version cannot show, with a button to update (M2, `history/view/media/history_view_unsupported_notice.cpp:35`)
- [x] See in a message that the group will get or got a new owner (M2, `history/history_item.cpp:7982`)
- [x] See in a message that a request to join was approved (M2, `history/history_item.cpp:6994`)
- [x] See in a message that someone joined through a community (M2, `history/history_item.cpp:7013`)
- [x] See that a contact joined Telegram (M2, `history/history_item.cpp:6725`)
- [ ] Update the program from a message, or a part of a rich one, that it does not know (M2, `history/view/media/history_view_unsupported_notice.cpp:24`)

## One time, expired and dice

- [x] Play a one-time voice or video message, here in the chat itself, or see that your own was not played yet (M3, `chat_helpers/ttl_media_layer_widget.cpp:507`)
- [ ] Close and delete the one-time message by a button, or with Escape (M3, `chat_helpers/ttl_media_layer_widget.cpp:221`)
- [ ] See that a self-deleting photo, video, voice or video message has expired (M3, `history/history_item.cpp:5844`)
- [ ] Send your own dice from someone's dice by clicking it (M3, `data/data_media_types.cpp:2830`)

## Fact checks

- [x] See a fact check under a channel's post, for which country it is, and what a fact check is (M2, `data/components/factchecks.cpp:131`)
- [x] Open or fold a long fact check (M2, `history/view/media/history_view_web_page.cpp:160`)

## Ads

- [x] See ads between the posts of a channel and after the last one (M5, `history/view/history_view_chat_section.cpp:5669`)
- [ ] See the address of an ad in a tooltip (M5, `history/view/history_view_sponsored_click_handler.cpp:27`)
- [ ] Hide an ad by the button beside it or its menu, with Premium, or see the offer of Premium (M5, `history/view/history_view_message.cpp:6345`)
- [x] Report an ad with a chosen reason (M5, `menu/menu_sponsored.cpp:524`)
- [x] See who paid for an ad and copy that text (M5, `menu/menu_sponsored.cpp:506`)
- [x] Read what ads are, how they protect privacy and who earns from them (M5, `menu/menu_sponsored.cpp:546`)
- [ ] Open what the ad bar at the top of a bot's chat advertises (M5, `ui/chat/sponsored_message_bar.cpp:179`)
- [ ] See whether that bar is marked as sponsored or recommended (M5, `ui/chat/sponsored_message_bar.cpp:200`)
- [ ] Open the menu of the ad bar: about these ads, report, hide; or hide it with its button (M5, `ui/chat/sponsored_message_bar.cpp:175`)

## Link previews

- [x] Open the message, group, channel or person of a link preview with its button (M2, `history/view/media/history_view_web_page.cpp:178`)
- [x] Open the photo or video of a link preview (M2, `history/view/media/history_view_web_page.cpp:543`)
- [ ] Go through the photos and videos of an album in a link preview (M2, `history/view/media/history_view_web_page.cpp:453`)
- [x] See the picture of a link preview small or large, as its sender chose (M2, `data/data_web_page.cpp:506`)
