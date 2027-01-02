# mac

Menu bar, menu bar icon, Dock, Touch Bar, shortcuts, services of macOS.

- Milestone M4, 93 abilities, about 15,000 lines in the original
- Needs [shell](shell.md), [player](player.md), [viewer](viewer.md)
- Most of it in the original: `platform/mac/touchbar/items/mac_pinned_chats_item.mm`, `settings/sections/settings_shortcuts.cpp`, `platform/mac/touchbar_host_mac.mm`, `media/system_media_controls_manager.cpp`, `platform/mac/touchbar_picker_host_mac.mm`

## Menu bar

- [x] Open the about box from the menu bar (M4, `platform/mac/global_menu_mac.mm:442`)
- [x] Open settings with Cmd+comma or from the menu bar (M4, `platform/mac/global_menu_mac.mm:454`)
- [ ] Use the services of macOS on the selected text (M4, `platform/mac/global_menu_mac.mm:463`)
- [x] Hide the program with Cmd+H (M4, `platform/mac/global_menu_mac.mm:477`)
- [x] Hide other programs with Cmd+Option+H (M4, `platform/mac/global_menu_mac.mm:480`)
- [x] Show all programs from the menu bar (M4, `platform/mac/global_menu_mac.mm:485`)
- [x] Undo typing with Cmd+Z or from the menu bar (M4, `platform/mac/global_menu_mac.mm:525`)
- [ ] Undo the action of a note, such as a deletion, with Cmd+Z or from the Edit menu (M4, `ui/controls/undo_shortcut.cpp:213`)
- [x] Redo typing with Cmd+Shift+Z or from the menu bar (M4, `platform/mac/global_menu_mac.mm:526`)
- [x] Cut, copy and paste from the menu bar (M1, `platform/mac/global_menu_mac.mm:528`)
- [ ] Delete the selection, text or messages, from the menu bar (M4, `platform/mac/global_menu_mac.mm:531`)
- [x] Select all from the menu bar (M4, `platform/mac/global_menu_mac.mm:541`)
- [ ] Open the emoji and symbols panel of macOS with Ctrl+Cmd+Space (M4, `platform/mac/global_menu_mac.mm:544`)
- [x] Show the main window from the menu bar (M4, `platform/mac/global_menu_mac.mm:580`)
- [x] See all open windows in the Window menu of the menu bar (M4, `platform/mac/global_menu_mac.mm:596`)
- [ ] Use the edit commands of the menu in file dialogs and other fields of the system (M4, `platform/mac/menu_action_mac.mm:43`)
- [ ] See the menus of the Mac and of text fields in the chosen language (M4, `lang/lang_translator.cpp:17`)
- [ ] Put selected text into the search clipboard of macOS with Cmd+E, in chats, recent actions and labels (M4, `history/view/history_view_list_widget.cpp:4477`)
- [ ] Open contacts from the menu bar (M4, `platform/mac/global_menu_mac.mm:572`)
- [ ] Add a contact from the menu bar (M4, `platform/mac/global_menu_mac.mm:575`)

## Icon in the menu bar

- [ ] Show an icon in the menu bar or remove it (M4, `settings/sections/settings_advanced.cpp:519`)
- [ ] See the unread count on the menu bar icon, grey when all is muted (M4, `platform/mac/tray_mac.mm:216`)
- [ ] Bring the window to the front by a click on the menu bar icon (M4, `platform/mac/tray_mac.mm:393`)
- [ ] Open the menu of the menu bar icon with a right click, or a click while the window is in front (M4, `platform/mac/tray_mac.mm:388`)
- [ ] Open the program or hide it from the menu of the menu bar icon (M4, `tray.cpp:93`)
- [ ] Turn notifications on or off from the menu of the menu bar icon, unless locked (M4, `tray.cpp:106`)
- [ ] Quit from the menu of the menu bar icon (M4, `tray.cpp:114`)

## Dock

- [x] See the unread count on the Dock icon (M4, `platform/mac/main_window_mac.mm:354`)
- [ ] Show the window again with a click on the icon in the Dock (M4, `platform/mac/specific_mac_p.mm:136`)
- [ ] Come to the window of a call when returning to the program with no other window (M5, `platform/mac/specific_mac_p.mm:151`)
- [ ] Open an account in its own window from the menu of the Dock icon (M4, `menu/menu_dock.cpp:40`)
- [ ] Turn notifications on or off from the menu of the Dock icon (M4, `menu/menu_dock.cpp:52`)
- [ ] Play the previous track from the menu of the Dock icon (M4, `menu/menu_dock.cpp:66`)
- [ ] Pause or resume playing from the menu of the Dock icon (M4, `menu/menu_dock.cpp:70`)
- [ ] Play the next track from the menu of the Dock icon (M4, `menu/menu_dock.cpp:75`)
- [ ] Use a round program icon (M4, `settings/sections/settings_advanced.cpp:644`)
- [ ] Set or clear an own icon of the program by typing customicon in settings (M4, `settings/settings_codes.cpp:268`)

## Program and system

- [ ] Ask before quitting: press Cmd+Q again or hold it (M4, `settings/sections/settings_advanced.cpp:605`)
- [ ] Take over tg: links by typing registertg in settings (M4, `settings/settings_codes.cpp:164`)
- [ ] Leave tg: links to another program (experimental) (M4, `settings/settings_experimental.cpp:534`)
- [ ] Allow the microphone and the camera when macOS asks (M4, `platform/mac/specific_mac.mm:421`)
- [ ] Open the settings of macOS for the microphone or camera when access was refused (M4, `platform/mac/specific_mac.mm:437`)
- [ ] Open the sound settings of macOS (M4, `platform/mac/specific_mac.mm:448`)
- [x] Open a file with another program from a menu of programs (M4, `platform/mac/file_utilities_mac.mm:192`)
- [x] Open a file with a program chosen from all programs, with only suited ones shown (M4, `platform/mac/file_utilities_mac.mm:435`)
- [x] Make the chosen program the one for all files of this kind (M4, `platform/mac/file_utilities_mac.mm:531`)
- [x] Open a file with its usual program, or choose one when there is none (M4, `platform/mac/file_utilities_mac.mm:573`)
- [ ] See a location in Maps (M4, `platform/mac/specific_mac.mm:565`)

## Shortcuts

- [ ] See all shortcuts and gestures in one layer (M4, `boxes/keys_legend.cpp:776`)
- [ ] Open the list of shortcuts with the key ? outside of text fields (M4, `boxes/keys_legend.cpp:743`)
- [ ] Start switching between recent chats with Control+Tab, or backwards with Shift (M4, `core/shortcuts.cpp:1027`)
- [ ] Move in the chat switcher with the arrow keys (M4, `core/shortcuts.cpp:33`)
- [ ] Open the chosen chat of the switcher by letting Control go (M4, `core/shortcuts.cpp:1074`)

## Own shortcuts

- [ ] See all commands with their keys in the settings (M4, `settings/sections/settings_shortcuts.cpp:94`)
- [ ] Search commands by name or by key (M4, `settings/sections/settings_shortcuts.cpp:623`)
- [ ] Record a new key by clicking a command (M4, `settings/sections/settings_shortcuts.cpp:330`)
- [ ] Add another key to a command (M4, `settings/sections/settings_shortcuts.cpp:422`)
- [ ] Remove a key with Backspace while recording (M4, `settings/sections/settings_shortcuts.cpp:527`)
- [ ] Stop recording a key with Escape (M4, `settings/sections/settings_shortcuts.cpp:534`)
- [ ] See that a new key is taken from another command (M4, `settings/sections/settings_shortcuts.cpp:499`)
- [ ] Delete a key of a command (M4, `settings/sections/settings_shortcuts.cpp:439`)
- [ ] Bring back the standard key of one command (M4, `settings/sections/settings_shortcuts.cpp:435`)
- [ ] Bring back all standard keys after a question (M4, `settings/sections/settings_shortcuts.cpp:582`)
- [ ] Change the keys by editing the file shortcuts-custom.json (M4, `core/shortcuts.cpp:489`)
- [ ] See the errors of the file with own keys (M4, `core/shortcuts.cpp:913`)

## Now Playing and media keys

- [x] Pause and play with the media keys of the keyboard (M4, `media/system_media_controls_manager.cpp:450`)
- [x] Stop playing from the controls of the system (M4, `media/system_media_controls_manager.cpp:455`)
- [x] Skip some seconds from the controls of the system (M4, `media/system_media_controls_manager.cpp:490`)
- [x] Seek from Now Playing of the system (M4, `media/system_media_controls_manager.cpp:537`)
- [ ] Change the speed from Now Playing (M4, `media/system_media_controls_manager.cpp:94`)
- [x] See title and performer of the track in Now Playing (M4, `media/system_media_controls_manager.cpp:143`)
- [ ] See the cover of a song in Now Playing (M4, `media/system_media_controls_manager.cpp:176`)
- [ ] See the photo of the sender of a voice message in Now Playing (M4, `media/system_media_controls_manager.cpp:197`)
- [x] Control the open video with media keys and Now Playing (M4, `media/view/media_view_overlay_widget.cpp:6528`)
- [ ] Have nothing about media shown by the system while locked (M4, `media/system_media_controls_manager.cpp:235`)

## Touch Bar

- [ ] Use the Touch Bar on Macs that have one, unless it is off in experimental settings (M4, `platform/mac/main_window_mac.mm:435`)
- [ ] See pinned chats in the Touch Bar, and format or emoji buttons beside them (M4, `platform/mac/touchbar/mac_touchbar_manager.mm:118`)
- [ ] Open a pinned chat or the archive from the Touch Bar (M4, `platform/mac/touchbar/items/mac_pinned_chats_item.mm:824`)
- [ ] Change the order of pinned chats by dragging them in the Touch Bar (M4, `platform/mac/touchbar/items/mac_pinned_chats_item.mm:186`)
- [ ] See who is online and how many messages are unread in the Touch Bar (M4, `platform/mac/touchbar_host_mac.mm:324`)
- [ ] Make text bold, italic, a quote, a link and so on from the Touch Bar (M4, `platform/mac/touchbar/items/mac_formatter_item.mm:101`)
- [ ] Put an emoji in the text from the Touch Bar (M4, `platform/mac/touchbar/items/mac_scrubber_item.mm:366`)
- [ ] Send a sticker from the Touch Bar (M4, `platform/mac/touchbar/items/mac_scrubber_item.mm:363`)
- [ ] Look at a sticker large while holding it in the Touch Bar (M4, `platform/mac/touchbar/items/mac_scrubber_item.mm:289`)
- [ ] See recent and favourite stickers and own packs in the Touch Bar (M4, `platform/mac/touchbar_picker_host_mac.mm:182`)
- [ ] Play, pause, go to the next or previous track from the Touch Bar (M4, `platform/mac/touchbar/mac_touchbar_audio.mm:112`)
- [ ] Move in the track with a slider in the Touch Bar (M4, `platform/mac/touchbar/mac_touchbar_audio.mm:97`)
- [ ] Close the player from the Touch Bar (M4, `platform/mac/touchbar/mac_touchbar_audio.mm:157`)
- [ ] Choose which buttons of the player are in the Touch Bar (M4, `platform/mac/touchbar/mac_touchbar_audio.mm:68`)
- [ ] Rotate a photo from the Touch Bar (M4, `platform/mac/touchbar/mac_touchbar_media_view.mm:92`)
- [ ] Play, pause and move in a video from the Touch Bar (M4, `platform/mac/touchbar/mac_touchbar_media_view.mm:72`)
- [ ] Switch full screen of the viewer from the Touch Bar (M4, `platform/mac/touchbar/mac_touchbar_media_view.mm:107`)
- [ ] Put the video in a small window from the Touch Bar (M4, `platform/mac/touchbar/mac_touchbar_media_view.mm:125`)
