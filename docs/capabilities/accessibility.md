# accessibility

VoiceOver and use by keyboard alone.

- Milestone M4, 30 abilities, about 11,000 lines in the original
- Needs [chatlist](chatlist.md), [chat](chat.md)
- Most of it in the original: `iv/markdown/iv_markdown_article_layout_structure.cpp`, `history/history_inner_widget_accessibility.cpp`, `history/view/history_view_list_widget.cpp`, `dialogs/dialogs_inner_widget_accessibility.cpp`, `settings/settings_key_navigation.cpp`

## Hear the list of chats

- [x] Hear each chat row read by VoiceOver, with the kind and name of the chat (M4, `dialogs/dialogs_inner_widget.cpp:7395`)
- [x] Hear typing, draft and the last message of a chat (M4, `dialogs/dialogs_inner_widget_accessibility.cpp:82`)
- [x] Hear if a chat is muted, pinned, unread or has mentions (M4, `dialogs/dialogs_inner_widget_accessibility.cpp:223`)
- [ ] Hear the reactions of a found message (M4, `dialogs/dialogs_inner_widget_accessibility.cpp:138`)

## Hear messages

- [x] Hear sender, text, media, status, reactions and views of a message as one line (M4, `history/history_inner_widget_accessibility.cpp:44`)
- [x] Hear if a file is downloaded (M4, `history/history_inner_widget_accessibility.cpp:121`)
- [x] Hear that a voice message was not played yet (M4, `history/history_inner_widget_accessibility.cpp:133`)
- [x] Hear the state of a poll and its options (M5, `history/history_inner_widget_accessibility.cpp:191`)
- [x] Hear where the unread messages begin (M4, `history/history_inner_widget_accessibility.cpp:352`)
- [x] Walk through the parts of a message one by one (M4, `history/history_inner_widget_accessibility.cpp:358`)

## Walk through messages with VoiceOver

- [x] Move from message to message with the arrow keys, marking them read (M4, `history/history_inner_widget.cpp:4372`)
- [x] Move a page of messages with Page Up and Page Down (M4, `history/history_inner_widget.cpp:4386`)
- [x] Jump to the first or last loaded message with Home and End (M4, `history/history_inner_widget.cpp:4414`)
- [x] Select the focused message with a key (Cmd+Space in the original, taken by Spotlight), go on with Space (M4, `history/view/history_view_list_widget.cpp:4440`)
- [x] Select a range of messages with Shift and the arrows (M4, `history/view/history_view_list_widget.cpp:4401`)
- [x] Play or pause the media of the focused message with Space while nothing is selected (M4, `history/view/history_view_list_widget.cpp:7141`)

## Keyboard alone

- [ ] Move from the menu of a message to the strip of reactions with Up and Down (M4, `history/view/reactions/history_view_reactions_selector_keyboard.cpp:134`)
- [ ] Move along the strip of reactions with Left and Right, and to its ends with Home and End (M4, `history/view/reactions/history_view_reactions_selector_keyboard.cpp:149`)
- [ ] Choose a reaction with Enter or Space (M4, `history/view/reactions/history_view_reactions_selector_keyboard.cpp:159`)
- [ ] Go to the search of reactions with Tab (M4, `history/view/reactions/history_view_reactions_selector_keyboard.cpp:108`)
- [ ] Move in the full panel of reactions with arrows and Page Up or Page Down (M3, `history/view/reactions/history_view_reactions_selector_keyboard.cpp:112`)
- [ ] Reach the undo button of a note with Tab (M4, `ui/controls/undo_button.cpp:40`)
- [ ] Move any slider with arrows, Page Up, Page Down, Home and End (M4, `ui/widgets/continuous_sliders.cpp:144`)
- [ ] Move through folders with arrows, Home and End while a screen reader is on (M4, `window/window_filters_menu.cpp:717`)
- [ ] Move through settings and found settings with arrows, Page Up and Page Down (M4, `settings/settings_key_navigation.cpp:120`)
- [x] Press a setting with Return or Space (M4, `settings/settings_key_navigation.cpp:151`)
- [ ] Change a slider with left and right arrows (M4, `settings/settings_key_navigation.cpp:187`)
- [ ] See a bar that the program works for a screen reader, and turn that mode off from it (M4, `ui/controls/window_screen_reader_bar.cpp:137`)

## Screen reader

- [ ] Turn the support for screen readers off in settings (M4, `settings/sections/settings_advanced.cpp:1349`)
- [ ] Hear from VoiceOver whether a collapsible block is expanded (M4, `iv/markdown/iv_markdown_article_layout_structure.cpp:511`)
