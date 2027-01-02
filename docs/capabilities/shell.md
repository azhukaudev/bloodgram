# shell

Start, windows, columns, quit.

- Milestone M1, 42 abilities, about 17,000 lines in the original
- Most of it in the original: `mtproto/session_private.cpp`, `window/window_saved_windows.cpp`, `window/main_window.cpp`, `mainwidget.cpp`, `core/application.cpp`

## Start and quit

- [x] Bring the running program forward instead of starting it a second time (M1, `core/sandbox.cpp:471`)
- [x] Quit with Cmd+Q or from the menu bar (M1, `platform/mac/global_menu_mac.mm:489`)
- [x] Close the last window and quit when nobody is signed in (M1, `mainwindow.cpp:806`)
- [x] Close the window and keep the program running in the background (M1, `window/main_window.cpp:521`)
- [x] Confirm a question with Enter (M1, `ui/boxes/confirm_box.cpp:90`)

## Place and size of windows

- [x] Find the window at the last place and size, also maximised, after a start (M1, `window/main_window.cpp:789`)
- [x] Have a window that was on a removed screen come back to a visible place (M1, `window/main_window.cpp:1409`)
- [x] Close any window with Cmd+W: main, chat, article, editor, wallet (M1, `core/shortcuts.cpp:566`)
- [x] Minimize any window with Cmd+M: main, chat, article, editor, wallet (M1, `core/shortcuts.cpp:569`)
- [x] Switch full screen with Ctrl+Cmd+F, the system key or the menu bar (M1, `platform/mac/global_menu_mac.mm:554`)
- [x] Leave full screen first when closing a window in full screen (M1, `platform/mac/main_window_mac.mm:416`)

## State of the connection

- [x] See in the list and in the top bar of a chat that the program connects, updates or uses a proxy (M1, `window/window_connecting_widget.cpp:462`)
- [x] See in how many seconds the connection is tried again (M1, `window/window_connecting_widget.cpp:468`)
- [x] Try to connect again at once (M1, `window/window_connecting_widget.cpp:657`)

## Columns

- [x] See one, two or three columns by the width of the window (M2, `window/window_adaptive.cpp:54`)
- [x] Change the width of the chat list by dragging its edge (M2, `mainwidget.cpp:3135`)
- [ ] Pull the chat list below half of its least width to see only the pictures of the chats (M2, `mainwidget.cpp:3517`)
- [x] Change the width of the third column by dragging its edge (M4, `mainwidget.cpp:3167`)
- [x] Keep the widths of the chat list and the third column after a restart (M2, `window/window_columns.cpp:29`)
- [ ] Open and close the side column with the page of the chat (M4, `history/view/history_view_top_bar_widget.cpp:165`)
- [x] Have the profile shown in a third column when the window is wide (M4, `mainwidget.cpp:3288`)

## Going back

- [ ] Go back to the chat or page before, with the arrow in the top bar (M2, `mainwidget.cpp:2560`)
- [ ] Go back with the back button of the mouse (M2, `mainwidget.cpp:3384`)
- [ ] Go back by a swipe with two fingers (M2, `history/view/history_view_chat_section.cpp:2028`)
- [x] Leave the chat with Esc (M2, `history/view/history_view_chat_section.cpp:5313`)
- [ ] Close the main menu with a swipe (M4, `window/window_main_menu.cpp:1113`)

## Several windows

- [ ] Open a chat or topic in its own window from its menu (M2, `window/window_peer_menu.cpp:839`)
- [ ] Open the archive, a forum, a community, media or saved chat in its own window (M2, `window/window_separate_id.cpp:33`)
- [ ] Have a link or notice open in the window that already shows that chat or account (M2, `window/window_controller.cpp:581`)
- [ ] Get another window placed beside the first one instead of on top of it (M2, `window/main_window.cpp:794`)
- [ ] Have the place and size of a chat's window remembered after closing it (M2, `window/window_saved_windows.cpp:782`)
- [ ] Open the last closed window again with Cmd+Shift+T (M2, `core/shortcuts.cpp:571`)
- [ ] Close all other windows with Cmd+Shift+W (M2, `core/shortcuts.cpp:572`)
- [ ] Open new windows with the size of the main window (experimental) (M4, `window/main_window.cpp:99`)

## Windows of the last session

- [ ] Choose after a start to reopen the last windows: always, once, never or decide later (M2, `dialogs/ui/restore_windows_offer.cpp:68`)
- [ ] Have all windows and the chats in them open again after a restart (M2, `window/window_saved_windows.cpp:938`)
- [ ] See a window that cannot open yet as an empty window with a note after a restart (M2, `window/window_restore_shell.cpp:90`)
- [ ] Switch in settings whether the open windows come back at the next start (M4, `settings/sections/settings_advanced.cpp:785`)

## Title of the window

- [ ] Show the name of the open chat and its unread count in the window title, or hide it (M4, `settings/sections/settings_advanced.cpp:353`)
- [ ] Show the photo of the open chat in the window title, or hide it (M4, `settings/sections/settings_advanced.cpp:364`)
- [ ] Show the account name in the window title when several are signed in (M4, `settings/sections/settings_advanced.cpp:375`)
- [ ] Show the total unread count in the window title (M4, `settings/sections/settings_advanced.cpp:394`)
- [ ] Switch chat name and chat photo in the title from the menu of the title bar (M4, `platform/mac/main_window_mac.mm:531`)
