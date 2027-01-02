# widgets

Widgets drawn by bots (tgw).

- Milestone M5, 40 abilities, about 34,000 lines in the original
- Needs [bots](bots.md), [ton-connect](ton-connect.md), [mac](mac.md)
- Most of it in the original: `tgw/tgw_runtime.cpp`, `tgw/tgw_renderer.cpp`, `info/profile/info_profile_bot_widget_page.cpp`, `tgw/tgw_scroll_lists.cpp`, `tgw/tgw_intl.cpp`

## Widget in a message

- [ ] Click inside a widget of a bot in a message (M5, `history/view/media/history_view_html_widget.cpp:568`)
- [ ] Move the pointer over a widget, see it react and the cursor change over links and text (M5, `history/view/media/history_view_html_widget.cpp:521`)
- [ ] Press and drag inside a widget, also by touch, such as a slider or a board (M5, `tgw/tgw_touch.cpp:93`)
- [ ] Scroll the chat or swipe to reply when a widget does not use the gesture (M5, `tgw/tgw_touch.cpp:438`)
- [ ] See a widget in the colours of the chat theme, in light and dark (M5, `tgw/tgw_theme.cpp:218`)
- [ ] See emoji in a widget in the look of Telegram (M5, `tgw/tgw_emoji.cpp:223`)
- [ ] See dates and numbers in a widget in the language of the app (M5, `tgw/tgw_intl.cpp:1145`)
- [ ] Keep the reading place in the chat when a widget grows or shrinks (M5, `tgw/tgw_scroll_lists.cpp:294`)
- [ ] Have widgets run only while they are on screen (M5, `tgw/tgw_runtime.cpp:1532`)
- [ ] See "Widget stopped" over its last picture when a widget stops or fails (M5, `tgw/tgw_runtime.cpp:324`)
- [ ] Update the app from a widget that it cannot show (M5, `history/view/media/history_view_unsupported_widget.cpp:25`)
- [ ] Select a message with a widget by clicking it in selection mode (M5, `history/view/media/history_view_html_widget.cpp:527`)
- [ ] See "Widget" for a message without text in the pinned bar and in service messages (M5, `tgw/tgw_media.cpp:223`)
- [ ] Copy the selected text of a widget from the message menu (M5, `tgw/tgw_selection_lists.cpp:26`)
- [ ] Forward a message with a widget, with its source always shown (M5, `tgw/tgw_media.cpp:156`)

## Links and requests of a widget

- [ ] Follow a link in a widget, after a question with the address shown when it leads outside (M5, `tgw/tgw_bridge.cpp:101`)
- [ ] Open a t.me link from a widget inside the app (M5, `tgw/tgw_bridge.cpp:261`)
- [ ] Be kept from passport and sign-in links that a widget tries to open (M5, `tgw/tgw_bridge.cpp:250`)
- [ ] Press something in a widget that asks its bot, and see the answer in place (M5, `tgw/tgw_bridge.cpp:287`)
- [ ] Let a widget ask its bot in the background, only when the bot was given that right (M5, `tgw/tgw_runtime.cpp:2528`)
- [ ] Let a widget see your id, name, username and Premium state, only when it may ask its bot (M5, `tgw/tgw_runtime.cpp:502`)
- [ ] Confirm a TON transaction that a widget asks for in the wallet window (M5, `tgw/tgw_wallet.cpp:228`)
- [ ] Sign data that a widget asks for in the wallet window (M5, `tgw/tgw_wallet.cpp:238`)
- [ ] See a widget react when its wallet request was confirmed or declined (M5, `tgw/tgw_wallet.cpp:298`)

## Text and menu of a widget

- [ ] Select text inside a widget by dragging (M5, `tgw/tgw_selection.cpp:93`)
- [ ] Copy the selected text of a widget with the copy shortcut (M5, `tgw/tgw_selection_lists.cpp:120`)
- [ ] See why text of a widget cannot be copied in a protected chat (M5, `tgw/tgw_selection.cpp:225`)
- [ ] Copy text that a widget offers, with a toast that shows what was copied (M5, `tgw/tgw_bridge.cpp:273`)
- [ ] Right-click a widget for its own menu, or for the menu of the message (M5, `tgw/tgw_touch.cpp:184`)
- [ ] Hold a widget by touch to open the menu of the message (M5, `tgw/tgw_touch.cpp:452`)
- [ ] Get the log of a widget from the menu of its message (M5, `history/history_inner_widget.cpp:3807`)

## State of a widget

- [ ] See a widget change in place when its bot edits the state (M5, `tgw/tgw_runtime.cpp:928`)
- [ ] See the shared state of a widget, such as a common score, update live for all people in the chat (M5, `tgw/tgw_runtime.cpp:2612`)
- [ ] Find a widget as it was left after a restart, its own data is kept on disk (M5, `tgw/tgw_storage.cpp:468`)
- [ ] Have the kept data of widgets removed at log out or when local data is cleared (M5, `tgw/tgw_storage.cpp:737`)
- [ ] Have the kept data of widgets removed when their message is deleted or the chat is cleared (M5, `tgw/tgw_storage.cpp:767`)

## Page of a bot

- [ ] See and use a page drawn by the bot in place of its profile (M5, `info/profile/info_profile_bot_widget_page.cpp:276`)
- [ ] Start or restart a bot from its own page (M5, `info/profile/info_profile_bot_widget_page.cpp:600`)
- [ ] Open the app of a bot from its own page (M5, `info/profile/info_profile_bot_widget_page.cpp:603`)
- [ ] Open the ordinary profile of a bot that has its own page (M5, `info/profile/info_profile_bot_widget_page.cpp:667`)
