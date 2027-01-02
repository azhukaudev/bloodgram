# support

Support mode.

- Milestone M5, 25 abilities, about 4,000 lines in the original
- Needs [chatlist](chatlist.md), [compose](compose.md), [search](search.md)
- Most of it in the original: `support/support_templates.cpp`, `support/support_helper.cpp`, `support/support_autocomplete.cpp`, `history/view/history_view_chat_section.cpp`, `history/history_widget.cpp`

## Support mode

- [ ] Use the support mode with an account whose number starts with 424 (M5, `support/support_helper.cpp:318`)
- [ ] Restart to get the support mode back when it was lost (M5, `support/support_helper.cpp:308`)
- [ ] Add a contact from the main menu in support mode (M5, `window/window_main_menu.cpp:798`)

## Ready answers

- [ ] Search ready answers by question, keys or text (M5, `support/support_autocomplete.cpp:397`)
- [ ] Choose a ready answer with arrows, Enter or a click, and have it put into the field (M5, `support/support_autocomplete.cpp:401`)
- [ ] Put in a ready answer by typing its key, then Tab (M5, `support/support_autocomplete.cpp:341`)
- [ ] Send a contact from a ready answer, with a comment, after a look at it (M5, `support/support_autocomplete.cpp:531`)
- [ ] Turn autocompletion of ready answers on or off (M5, `settings/sections/settings_chat.cpp:1337`)
- [ ] Load the ready answers again from the main menu or by F5, and see errors in their files (M5, `window/window_main_menu.cpp:814`)
- [ ] Have the files of ready answers updated from their address (M5, `support/support_templates.cpp:520`)

## Sending

- [ ] Choose what happens after an answer is sent: stay, go to the next or to the previous chat (M5, `settings/sections/settings_chat.cpp:1328`)
- [ ] Go to the next or previous chat right after sending, by the setting or the keys held (M5, `support/support_common.cpp:24`)
- [ ] Send all support messages without sound (M5, `settings/sections/settings_chat.cpp:1352`)

## Chats

- [ ] See who of the team is in a chat, and that a chat is taken (M5, `support/support_helper.cpp:661`)
- [ ] Mark a chat as taken by yourself while it is open (M5, `support/support_helper.cpp:399`)
- [ ] Read the note of the team about a person in the chat or on their page, with author and date (M5, `support/support_helper.cpp:491`)
- [ ] Write the note of the team about a person from the menu of the chat (M5, `support/support_helper.cpp:113`)
- [ ] Keep the order of chats fixed (M5, `window/window_main_menu.cpp:807`)
- [ ] Load support chats for a chosen time: a day, week, month, year or all (M5, `settings/sections/settings_chat.cpp:1367`)
- [ ] Have the next chats loaded ahead (M5, `support/support_preload.cpp:24`)
- [ ] Choose if search shows one message or all from a chat (M5, `dialogs/dialogs_inner_widget.cpp:4392`)
- [ ] Scroll the list to the current chat by a key (M5, `core/shortcuts.cpp:595`)
- [ ] Go back and forward through the chats that were open by keys (M5, `core/shortcuts.cpp:596`)
- [ ] Mute or unmute the chat by a key (M5, `core/shortcuts.cpp:594`)
- [ ] Load more chats by a button when loading stops at the time span set in support mode (M5, `dialogs/dialogs_widget.cpp:3192`)
