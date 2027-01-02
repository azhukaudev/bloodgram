# compose

Field for writing: formats, drafts, reply, edit, suggestions while typing.

- Milestone M2, 91 abilities, about 21,000 lines in the original
- Needs [chat](chat.md), [message](message.md)
- Most of it in the original: `history/view/controls/history_view_compose_controls.cpp`, `history/history_widget.cpp`, `history/view/controls/history_view_draft_options.cpp`, `chat_helpers/emoji_suggestions_widget.cpp`, `history/view/history_view_chat_section.cpp`

## Write and send

- [x] Start typing anywhere in the chat and have the text go into the field (M2, `history/history_inner_widget.cpp:4534`)
- [x] Send the message with the button beside the field (M2, `history/history_widget.cpp:472`)
- [ ] Choose whether Enter or Cmd+Enter sends the message (M2, `settings/sections/settings_chat.cpp:1555`)
- [ ] Give a key of your own to sending the message (M2, `core/shortcuts.cpp:139`)
- [x] Send a text over the limit as several messages (M2, `apiwrap.cpp:5169`)
- [ ] See near the limit how many characters are left, and by how many the text is over it (M2, `chat_helpers/field_characters_count_manager.cpp:26`)
- [x] Paste as plain text with Cmd+Shift+V (M2, `chat_helpers/message_field.cpp:1805`)
- [ ] Turn pasted Markdown into formatted text when that is offered (M2, `history/view/controls/history_view_compose_controls.cpp:2450`)
- [x] Have emoticons turned into emoji and two hyphens into a dash while typing (M2, `chat_helpers/message_field.cpp:601`)
- [ ] Send a dice, dart, ball or slot machine as a single emoji, with a random result (M2, `api/api_sending.cpp:842`)
- [x] Let others see that you type, record or upload, except people long offline (M2, `api/api_send_progress.cpp:111`)
- [ ] Drag one or several chats from the list into the field to insert their @usernames (M2, `dialogs/dialogs_selection.cpp:194`)
- [ ] Drag a message by its time into the field to put its text there (M2, `history/view/history_view_drag.cpp:38`)
- [ ] Drop text, also from another program, on a chat in the list to add it to its draft (M2, `dialogs/dialogs_widget.cpp:4053`)

## Formats

- [x] Make text bold with Cmd+B or from the menu bar (M2, `platform/mac/global_menu_mac.mm:533`)
- [x] Make text italic with Cmd+I or from the menu bar (M2, `platform/mac/global_menu_mac.mm:534`)
- [x] Underline text with Cmd+U or from the menu bar (M2, `platform/mac/global_menu_mac.mm:535`)
- [x] Strike text out with Cmd+Shift+X or from the menu bar (M2, `platform/mac/global_menu_mac.mm:536`)
- [x] Make text a quote with Cmd+Shift+period or from the menu bar (M2, `platform/mac/global_menu_mac.mm:537`)
- [x] Make text monospace with Cmd+Shift+M or from the menu bar (M2, `platform/mac/global_menu_mac.mm:538`)
- [x] Clear formatting with Cmd+Shift+N or from the menu bar (M2, `platform/mac/global_menu_mac.mm:539`)
- [x] Format by typed marks such as ** and __, or from the menu of the field, spoiler (||) included (M2, `chat_helpers/message_field.cpp:605`)
- [x] Make a link out of the selected text, and change its text and address later (M2, `chat_helpers/message_field.cpp:274`)
- [x] Choose the language of a code block (M2, `chat_helpers/message_field.cpp:334`)
- [x] Put a date in the text that each reader sees in their own time (M2, `chat_helpers/message_field.cpp:500`)

## Link preview

- [x] See a preview of a link above the field while typing (M2, `apiwrap.cpp:2936`)
- [x] Open the options of the link preview by clicking the bar above the field, or their tab (M2, `history/view/controls/history_view_compose_controls.cpp:559`)
- [x] See that the preview of a typed link is loading, or that the link has none (M2, `history/view/controls/history_view_webpage_processor.cpp:401`)
- [x] Choose which of several links gets the preview (M2, `history/view/controls/history_view_draft_options.cpp:744`)
- [x] Move the link preview above or below the text (M2, `history/view/controls/history_view_draft_options.cpp:1181`)
- [x] Enlarge or shrink the picture of the link preview (M2, `history/view/controls/history_view_draft_options.cpp:1204`)
- [x] Remove the link preview from its options (M2, `history/view/controls/history_view_draft_options.cpp:1226`)
- [ ] Turn the link preview on or off with a shortcut (M2, `history/view/controls/history_view_compose_controls.cpp:5066`)
- [x] Send without a preview where link previews are not allowed (M2, `history/view/controls/history_view_webpage_processor.cpp:453`)

## Suggestions while typing

- [x] See emoji suggested for a typed word; choose with arrows, Enter or Tab, close with Escape (M2, `chat_helpers/emoji_suggestions_widget.cpp:481`)
- [ ] See stickers suggested for a typed emoji (M2, `history/view/controls/history_view_compose_controls.cpp:3599`)
- [x] See members suggested after typing @ (M2, `chat_helpers/field_autocomplete.cpp:407`)
- [x] See hashtags used before suggested after typing # (M2, `chat_helpers/field_autocomplete.cpp:411`)
- [x] Remove a hashtag from the suggestions with its cross (M2, `chat_helpers/field_autocomplete.cpp:1649`)
- [x] Move through any list of suggestions with the arrows and take one with Enter (M2, `chat_helpers/field_autocomplete.cpp:1070`)
- [ ] Get emoji suggestions while typing in fields of boxes (M2, `ui/controls/emoji_button_factory.cpp:76`)
- [ ] Have the typed emoji cleared after sending a sticker suggested for it (M2, `history/view/controls/history_view_compose_controls.cpp:2511`)

## Reply

- [ ] See above the field which message, quote, task or poll option you reply to (M2, `history/view/history_view_reply.cpp:1300`)
- [x] Choose the previous or next message to reply to with Cmd+Up and Cmd+Down (M2, `history/history_widget.cpp:9997`)
- [x] Jump to the replied message by Cmd+click or right click on the bar above the field (M2, `history/view/controls/history_view_compose_controls.cpp:569`)
- [ ] Open the options of a reply by clicking the bar above the field (M2, `history/history_widget.cpp:9919`)
- [ ] Switch between the tabs reply, forward and link preview in the options of a draft (M2, `history/view/controls/history_view_draft_options.cpp:1052`)
- [ ] Quote part of a message by selecting it there: double click a word, triple click a paragraph (M2, `history/view/controls/history_view_draft_options.cpp:1171`)
- [ ] Reply in another chat or in Saved Messages, also when this chat is closed to you (M2, `history/view/controls/history_view_draft_options.cpp:1139`)
- [ ] Reply in private to the author of a group message (M2, `history/view/controls/history_view_draft_options.cpp:1592`)
- [ ] Show the replied message in the chat from the options of a reply (M2, `history/view/controls/history_view_draft_options.cpp:1150`)
- [ ] Remove the reply from its options (M2, `history/view/controls/history_view_draft_options.cpp:1162`)
- [ ] Save the options of a draft with the button or Enter (M2, `history/view/controls/history_view_draft_options.cpp:1490`)
- [x] Cancel a reply, edit, forward or link preview with the cross on its bar (M2, `history/history_widget.cpp:471`)
- [ ] Leave step by step with Escape: inline bot, suggestions, edit, reply, forward (M2, `history/view/controls/history_view_compose_controls.cpp:6681`)
- [ ] Reply at once with Cmd+Up and Cmd+Down without first moving the cursor (experimental) (M2, `history/view/controls/history_view_compose_controls.cpp:181`)

## Edit

- [x] Edit the last own message with Up in an empty field (M2, `history/history_widget.cpp:9985`)
- [ ] Change the caption of the last message with Up while its file still uploads (M3, `history/view/history_view_list_widget.cpp:6793`)
- [x] Jump to the message being edited by clicking the bar above the field (M2, `history/view/controls/history_view_compose_controls.cpp:564`)
- [x] Save an edited message with the button or the key for sending, or see why it failed (M2, `history/history_widget.cpp:5932`)
- [x] See by how many characters an edited text is too long (M2, `history/history_widget.cpp:5969`)
- [x] See how much time is left to edit a message (M2, `history/view/controls/history_view_compose_controls.cpp:881`)
- [x] Be asked before losing the changes of an edit (M2, `history/history_widget.cpp:11784`)

## Drafts and messages put aside

- [x] Keep an unsent text with its reply and link preview as a draft of the chat (M2, `data/data_drafts.cpp:46`)
- [x] Keep drafts on all devices, and have them saved before the app quits (M2, `apiwrap.cpp:2346`)
- [x] See drafts from other devices appear in the field (M2, `api/api_updates.cpp:3134`)
- [ ] Put the message aside, take it back or swap it, with a corner button or Cmd+S (M2, `history/view/controls/history_view_compose_stash.cpp:89`)
- [ ] Keep several messages aside; an older one returns when the newer one is used (M2, `history/view/controls/history_view_compose_stash.cpp:77`)
- [ ] See a hint about putting aside after clearing the text and bringing it back (M2, `history/view/controls/history_view_compose_stash_hint.cpp:115`)
- [ ] Delete a message put aside from the menu of the corner button (M2, `history/view/controls/history_view_compose_stash.cpp:41`)
- [ ] Send a message put aside, from that menu (M2, `history/view/controls/history_view_compose_stash.cpp:64`)
- [ ] Send a message put aside without sound, from that menu (M2, `history/view/controls/history_view_compose_stash.cpp:45`)
- [ ] Schedule a message put aside, or set it as a reminder in Saved Messages, from that menu (M2, `history/view/controls/history_view_compose_stash.cpp:59`)

## Write as

- [x] Write as yourself or a channel, chosen beside the field with subscriber counts (M2, `ui/chat/choose_send_as.cpp:222`)
- [x] Write as an anonymous admin when that right is on (M2, `ui/chat/choose_send_as.cpp:134`)
- [x] Have the chosen sender kept for each chat (M2, `main/session/send_as_peers.cpp:94`)
- [ ] Read that writing as this channel needs Premium, with a link to it (M2, `ui/chat/choose_send_as.cpp:243`)
- [x] See in the field if a post goes out to all, silently or anonymously (M2, `history/history_widget.cpp:8365`)

## Not allowed to write

- [x] See why writing is not allowed in place of the field, such as in a channel without that right (M2, `history/history_widget.cpp:9151`)
- [x] See that nobody can write to the chats Replies and Verification Codes (M2, `data/data_chat_participant_status.cpp:240`)
- [x] Write in a public group without joining it, unless joining is required (M2, `data/data_chat_participant_status.cpp:275`)
- [x] See which kinds are off for all in a group: text, each kind of media, stickers, polls, bots (M2, `data/data_chat_participant_status.cpp:413`)
- [x] See that text is not allowed here, and what is by a click (M2, `chat_helpers/message_field.cpp:1428`)
- [x] See on the send button the seconds left in slow mode, which does not hold for admins (M2, `data/data_peer.cpp:1956`)
- [x] See that slow mode takes one message at a time, and no text that needs several (M2, `history/history_item_helpers.cpp:233`)
- [x] See in place of the field why writing, or which kind of message, is not allowed, also for a deleted account (M2, `history/view/controls/history_view_compose_controls.cpp:4069`)
- [x] Be told how long to wait in slow mode (M2, `history/history_widget.cpp:10149`)
- [x] Find the draft saved to the cloud when leaving a chat (M2, `window/window_session_controller.cpp:2654`)
- [x] See until when you may not send text or one kind of media, polls, or use inline bots and games (M2, `data/data_chat_participant_status.cpp:362`)
- [x] Be told that sending is limited after too many messages to strangers, with a link for more (M2, `apiwrap.cpp:672`)
- [x] Be told of a ban from writing in public groups, with a link for more (M2, `apiwrap.cpp:677`)
