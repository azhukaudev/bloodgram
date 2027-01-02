# message-menu

Menu and actions of a message: copy, delete, pin, report, who read.

- Milestone M2, 105 abilities, about 21,000 lines in the original
- Needs [chat](chat.md), [compose](compose.md)
- Most of it in the original: `history/history_inner_widget.cpp`, `history/view/history_view_context_menu.cpp`, `boxes/edit_caption_box.cpp`, `history/view/history_view_list_widget.cpp`, `ui/controls/who_reacted_context_action.cpp`

## Open the menu and reply

- [x] Open the menu of a message by a right click (M2, `history/view/history_view_list_widget.cpp:4681`)
- [x] Open and close the menu of the highlighted message by Control+Space or a key (M2, `history/view/history_view_list_widget.cpp:4644`)
- [x] Reply to a message from its menu (M2, `history/view/history_view_context_menu.cpp:852`)
- [x] Reply with a quote of the selected text (M2, `history/view/history_view_context_menu.cpp:853`)
- [ ] Reply to a message in another chat by holding Cmd on the row Reply (M2, `history/view/history_view_context_menu.cpp:863`)
- [x] Reply to a message by a double click, when the settings ask for it (M2, `history/view/history_view_list_widget.cpp:4537`)
- [x] Choose in settings whether a double click on a message replies or reacts (M2, `settings/sections/settings_chat.cpp:1597`)
- [x] Reply by the button at the corner of a message under the pointer (M2, `history/view/history_view_reply_button.cpp:320`)
- [x] Switch in settings the reply button at the corner of messages (M2, `settings/sections/settings_chat.cpp:1711`)
- [ ] Reply by a two-finger swipe to the left, with a trackpad tap, quoting the text that is selected (M2, `history/view/history_view_chat_section.cpp:2055`)
- [ ] Reply to one task of a checklist (M5, `history/view/history_view_context_menu.cpp:850`)
- [ ] Reply to a voice message with the current time of its playback in the text (M3, `history/view/history_view_context_menu.cpp:1899`)
- [x] Open the replies to a message of a group, seeing their number (M2, `history/view/history_view_context_menu.cpp:921`)

## Copy

- [x] Copy the selected text by Cmd+C or from the menu (M2, `history/view/history_view_list_widget.cpp:4466`)
- [ ] Copy the text of a message or album with formats, file name, contact and number, or place with map link (M2, `history/view/history_view_context_menu.cpp:1990`)
- [x] Copy the selected messages by Cmd+C or the menu, with names, dates and what they answer (M2, `history/view/history_view_context_menu.cpp:1923`)
- [ ] Copy the text recognised in a photo, or its selected part, with Cmd+C (M3, `history/history_inner_widget.cpp:4502`)
- [ ] Copy the selected messages together with the text in their pictures by Shift+Cmd+C (M3, `history/view/history_view_copy_selection.cpp:365`)
- [ ] Copy a rich message with formatting and pictures for other programs (M5, `iv/iv_rich_message_html_export.cpp:1548`)
- [x] Copy the address, mention, hashtag or other text of the clicked link (M2, `history/view/history_view_context_menu.cpp:1436`)
- [x] Copy the link of a message in a group (M2, `history/view/history_view_context_menu.cpp:1671`)
- [x] Copy the link of a post in a channel (M2, `history/view/history_view_context_menu.cpp:1672`)
- [x] Copy the private link of a message in a public chat by holding Cmd (M2, `history/view/history_view_context_menu.cpp:2132`)
- [x] See a note that a copied link works only for members of a private chat (M2, `history/view/history_view_context_menu.cpp:2177`)
- [x] See in the menu, or on a try to copy, why copying and forwarding is off, and who switched it off (M2, `history/view/history_view_context_menu.cpp:3124`)
- [x] Copy the link to a message or post, with its topic, comment or place in an album (M2, `history/history_inner_widget.cpp:3527`)

## Photos, files, contacts

- [x] Copy the photo of a message to the clipboard (M3, `history/view/history_view_context_menu.cpp:366`)
- [x] Save the photo of a message to a chosen file, unless saving is restricted (M3, `history/view/history_view_context_menu.cpp:359`)
- [x] Save a video, voice message, audio, sticker or file of a message under a chosen name (M3, `history/view/history_view_context_menu.cpp:510`)
- [x] Show a downloaded file in Finder (M3, `history/view/history_view_context_menu.cpp:480`)
- [ ] Copy the name of a file, or performer and title of a song (M3, `history/view/history_view_context_menu.cpp:2862`)
- [x] Cancel a running download from the menu of the message (M3, `history/view/history_view_context_menu.cpp:426`)
- [ ] Download the files of all selected messages (M3, `history/view/history_view_context_menu.cpp:1221`)
- [ ] Save a song to Saved Messages from the menu of a message (M3, `history/view/media/history_view_save_document_action.cpp:86`)
- [ ] Save a song to a folder from the menu of a message (M3, `history/view/media/history_view_save_document_action.cpp:91`)
- [ ] Save an audio file or voice message as a notification sound, within size and count limits (M4, `history/view/history_view_context_menu.cpp:2597`)
- [ ] Save one or several rich messages as an HTML file, only if saving is allowed (M5, `history/view/history_view_context_menu.cpp:1235`)
- [ ] Share a contact of a message with its full card (M3, `history/view/history_view_context_menu.cpp:2556`)
- [ ] Copy the phone number of a contact in a message (M3, `history/view/history_view_context_menu.cpp:2562`)
- [ ] Save all selected files at once, by one choice of a folder when asked where to save (M2, `menu/menu_item_download_files.cpp:81`)
- [ ] Save all selected photos at once with their dates (M2, `menu/menu_item_download_files.cpp:80`)
- [ ] Show the saved photos in Finder from the message after saving (M2, `menu/menu_item_download_files.cpp:115`)

## Stickers and GIFs

- [ ] Open a GIF that does not play by itself (M3, `history/view/history_view_context_menu.cpp:441`)
- [x] Save a GIF to the own GIF collection (M3, `history/view/history_view_context_menu.cpp:448`)
- [x] Add the pack of a received sticker (M3, `history/view/history_view_context_menu.cpp:457`)
- [x] See the pack of a sticker that is already installed (M3, `history/view/history_view_context_menu.cpp:456`)
- [ ] Add a sticker without a pack to a sticker pack of your own (M3, `history/view/history_view_context_menu.cpp:463`)
- [x] Add a sticker to favourites or take it out (M3, `history/view/history_view_context_menu.cpp:473`)
- [ ] See which sticker packs are attached to a photo or video (M3, `history/view/history_view_context_menu.cpp:379`)

## Edit

- [x] Edit an own message within 48 hours; no time limit in Saved Messages and with the admin right (M2, `history/view/history_view_context_menu.cpp:962`)
- [x] Edit others' posts in a channel with the right to (M2, `data/data_channel.cpp:721`)
- [ ] Start editing with the part of the text that was selected in the message (M2, `history/history_inner_widget.cpp:3118`)
- [ ] Edit the message with the caption of an album when text in the album is selected (M2, `history/view/history_view_context_menu.cpp:953`)
- [x] Be asked to delete the message when all its text is removed in an edit (M2, `history/history_widget.cpp:5958`)
- [ ] Edit the caption of sent media, seeing when it is too long (M3, `boxes/edit_caption_box.cpp:260`)
- [ ] Edit the caption while the file still uploads (M3, `history/view/history_view_context_menu.cpp:1181`)
- [ ] Replace the photo, video or file of a sent message, also with Cmd+O (M3, `boxes/edit_caption_box.cpp:776`)
- [ ] Be told that a file cannot replace the sent media, or one inside an album of another kind (M3, `boxes/edit_caption_box.cpp:156`)
- [ ] Drop a file onto the edit box to replace the sent media (M3, `boxes/edit_caption_box.cpp:984`)
- [ ] Paste a picture from the clipboard to replace the sent media (M3, `boxes/edit_caption_box.cpp:980`)
- [ ] Edit the photo of a sent message in the photo editor, also with Cmd+E (M3, `boxes/edit_caption_box.cpp:799`)
- [ ] Edit the video of a sent message, or the one that replaces it, seeing progress while it loads (M3, `boxes/message_video_edit.cpp:113`)
- [ ] Rename the file that replaces a sent one (M3, `boxes/edit_caption_box.cpp:787`)
- [ ] Send the replacing photo in high quality (M3, `boxes/edit_caption_box.cpp:812`)
- [ ] Turn a replacing photo into a file (M3, `boxes/edit_caption_box.cpp:740`)
- [ ] Hide or show the media of a sent message with a spoiler (M3, `boxes/edit_caption_box.cpp:824`)
- [ ] Choose a cover for a video that replaces sent media, or remove it (M3, `boxes/edit_caption_box.cpp:845`)
- [ ] Open a box to reorder a sent album and save the new order (M3, `boxes/album_order_box.cpp:204`)
- [ ] Drag the photos and videos, files or songs of a sent album to a new place (M3, `boxes/album_order_box.cpp:243`)
- [x] Edit the caption of sent media, but not of a video message or sticker (M2, `data/data_media_types.cpp:1450`)
- [ ] Replace the file of a sent message, but not of a voice, video or self-destroying one, or sticker (M2, `data/data_media_types.cpp:1454`)
- [ ] Crop or draw on the photo of the message being edited, by a click on its small picture (M2, `history/history_widget.cpp:9851`)

## Pin

- [x] Pin a message: any side in a private chat, with the right in groups and channels (M2, `history/view/history_view_context_menu.cpp:1053`)
- [x] Pin a message for the other person too in a private chat (M2, `boxes/pin_messages_box.cpp:86`)
- [x] Pin a message in a group without notifying the members (M2, `boxes/pin_messages_box.cpp:100`)
- [x] See a warning when an older message than the last pinned one is pinned (M2, `boxes/pin_messages_box.cpp:181`)
- [x] Pin all selected messages at once (M2, `history/view/history_view_context_menu.cpp:1023`)
- [x] Unpin a message after a question, with undo for a few seconds (M2, `history/view/history_view_context_menu.cpp:1053`)
- [x] Unpin all selected messages (M2, `history/view/history_view_context_menu.cpp:1031`)

## Delete

- [x] Delete a message or whole album from its menu, seeing there when it deletes itself (M2, `history/view/history_view_context_menu.cpp:1195`)
- [x] Delete one photo out of an album (M2, `history/view/history_view_context_menu.cpp:1174`)
- [x] Delete the selected messages from the menu (M2, `history/view/history_view_context_menu.cpp:1101`)
- [x] Delete the selected messages by the button in the top bar (M2, `history/view/history_view_top_bar_widget.cpp:152`)
- [x] Delete the selected messages with Delete or Backspace (M2, `history/view/history_view_list_widget.cpp:4483`)
- [x] Confirm the deletion of one or several messages, also with Enter (M2, `boxes/delete_messages_box.cpp:183`)
- [x] Choose to delete for you only, or for the other person or everyone too, within the server's time limit (M2, `boxes/delete_messages_box.cpp:351`)
- [x] See that only your own messages go for everyone when the others of the choice cannot (M2, `boxes/delete_messages_box.cpp:402`)
- [x] Let the program remember whether messages are deleted for everyone (M2, `boxes/delete_messages_box.cpp:203`)
- [x] Delete others' messages in a group or channel with the right to, or as an admin of a small group (M2, `data/data_channel.cpp:725`)
- [ ] Delete a sent dice for both only 24 hours after sending (M3, `data/data_media_types.cpp:2716`)
- [ ] Undo deleting messages, or those of chosen days, for a few seconds (M2, `history/history_undo.cpp:148`)
- [ ] Cancel a message that is still being sent or uploaded (M2, `history/view/history_view_context_menu.cpp:1190`)
- [ ] Delete one or several messages that only you can see, after a question (M5, `history/view/history_view_context_menu.cpp:3173`)
- [ ] Take back a private change that a bot made to a message for you (M5, `history/view/history_view_context_menu.cpp:3163`)

## Who read it and when

- [x] See when a person read your message in a private chat, for seven days (M2, `history/view/history_view_context_menu.cpp:2726`)
- [x] Learn that read times are hidden by their privacy or yours, with a button to show yours (M2, `api/api_who_reacted.cpp:310`)
- [x] See who read, heard or watched a message, when, or nobody yet, in groups up to 50, for 7 days (M2, `api/api_who_reacted.cpp:321`)
- [x] See when a message was edited (M2, `history/view/history_view_context_menu.cpp:2644`)
- [x] See when an edited message was first sent, if edit times are shown in the chat (M2, `history/view/history_view_context_menu.cpp:2633`)
- [x] See when a forwarded message was originally sent (M2, `history/view/history_view_context_menu.cpp:2619`)
- [x] See which admin wrote a post of a channel, for its admins (M2, `history/view/history_view_context_menu.cpp:1640`)

## Fact checks

- [ ] Add or edit a fact check of a channel post within the length limit, for approved checkers (M2, `data/components/factchecks.cpp:141`)
- [ ] Remove a fact check by clearing its text (M2, `data/components/factchecks.cpp:211`)
- [ ] Use only links to t.me in a fact check (M2, `chat_helpers/message_field.cpp:657`)

## Menu of an advert

- [x] Open the menu of a sponsored message (M2, `history/history_inner_widget.cpp:3648`)
