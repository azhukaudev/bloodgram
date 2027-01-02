# export

Export of data.

- Milestone M5, 51 abilities, about 26,000 lines in the original
- Needs [settings](settings.md), [chat](chat.md)
- Most of it in the original: `export/output/export_output_html.cpp`, `export/view/export_view_settings.cpp`, `export/view/export_view_panel_controller.cpp`, `export/view/export_view_progress.cpp`, `data/data_session.cpp`

## Starting an export

- [ ] Start an export of all data from the advanced settings (M5, `settings/sections/settings_advanced.cpp:1311`)
- [ ] Export the history of one chat from its menu, unless the chat protects its content (M5, `window/window_peer_menu.cpp:1127`)
- [ ] Export the history of one topic from its menu (M5, `window/window_peer_menu.cpp:1121`)
- [ ] Come back to a running export instead of starting a second (M5, `export/export_manager.cpp:39`)
- [ ] Have the choices of the last export filled in (M5, `export/view/export_view_panel_controller.cpp:424`)
- [ ] Start an export (M5, `export/view/export_view_settings.cpp:839`)
- [ ] Close export settings without exporting (M5, `export/view/export_view_settings.cpp:856`)

## What to export

- [ ] Export account information with username, phone and profile photos (M5, `export/view/export_view_settings.cpp:179`)
- [ ] Export the contact list (M5, `export/view/export_view_settings.cpp:184`)
- [ ] Export the story archive (M5, `export/view/export_view_settings.cpp:189`)
- [ ] Export music on the profile (M5, `export/view/export_view_settings.cpp:194`)
- [ ] Export personal chats (M5, `export/view/export_view_settings.cpp:200`)
- [ ] Export chats with bots (M5, `export/view/export_view_settings.cpp:204`)
- [ ] Export private groups (M5, `export/view/export_view_settings.cpp:208`)
- [ ] Export private channels (M5, `export/view/export_view_settings.cpp:212`)
- [ ] Export public groups (M5, `export/view/export_view_settings.cpp:216`)
- [ ] Export public channels (M5, `export/view/export_view_settings.cpp:220`)
- [ ] Export only my messages from groups and channels (M5, `export/view/export_view_settings.cpp:681`)
- [ ] Export the list of active sessions (M5, `export/view/export_view_settings.cpp:263`)
- [ ] Export other data (M5, `export/view/export_view_settings.cpp:268`)
- [ ] Include photos in an export (M5, `export/view/export_view_settings.cpp:709`)
- [ ] Include videos in an export (M5, `export/view/export_view_settings.cpp:713`)
- [ ] Include voice messages in an export (M5, `export/view/export_view_settings.cpp:717`)
- [ ] Include video messages in an export (M5, `export/view/export_view_settings.cpp:721`)
- [ ] Include stickers in an export (M5, `export/view/export_view_settings.cpp:725`)
- [ ] Include GIFs in an export (M5, `export/view/export_view_settings.cpp:729`)
- [ ] Include files in an export (M5, `export/view/export_view_settings.cpp:733`)
- [ ] Set the size limit of exported files, up to 4000 MB (M5, `export/view/export_view_settings.cpp:771`)

## Format, folder and dates

- [ ] Export as HTML, all data or one chat (M5, `export/view/export_view_settings.cpp:299`)
- [ ] Export as JSON, all data or one chat (M5, `export/view/export_view_settings.cpp:300`)
- [ ] Export as HTML and JSON together, all data or one chat (M5, `export/view/export_view_settings.cpp:301`)
- [ ] Choose the folder for an export (M5, `export/view/export_view_settings.cpp:330`)
- [ ] Set the day and time of the first exported message of a chat (M5, `export/view/export_view_settings.cpp:508`)
- [ ] Set the day and time of the last exported message of a chat (M5, `export/view/export_view_settings.cpp:517`)
- [ ] Reset a date limit of an export (M5, `export/view/export_view_settings.cpp:512`)

## While it runs

- [ ] See what is exported right now with progress (M5, `export/view/export_view_content.cpp:74`)
- [ ] See how many files and how much data were exported (M5, `export/view/export_view_content.cpp:183`)
- [ ] Skip a file that takes long to export (M5, `export/view/export_view_progress.cpp:308`)
- [ ] Close the export window while the export goes on (M5, `export/view/export_view_panel_controller.cpp:179`)
- [ ] See the progress in a bar of the main window, and open the running export from it (M5, `export/view/export_view_top_bar.cpp:39`)
- [ ] Stop a running export after a question (M5, `export/view/export_view_progress.cpp:328`)
- [ ] Be asked before quitting or logging out while an export runs, which stops it (M5, `core/application.cpp:1175`)
- [ ] See that a file of the export could not be written (M5, `export/view/export_view_panel_controller.cpp:259`)
- [ ] See that another export cancelled this one (M5, `export/view/export_view_panel_controller.cpp:226`)

## Waiting for permission

- [ ] See when a data export will be allowed for security reasons (M5, `export/view/export_view_panel_controller.cpp:240`)
- [ ] Get told when a delayed export is allowed, also after a restart, and start it from there (M5, `data/data_session.cpp:1912`)
- [ ] Put off a data export that became ready (M5, `export/view/export_view_panel_controller.cpp:63`)

## Exported data

- [ ] Open the folder with the exported data when done (M5, `export/view/export_view_progress.cpp:411`)
- [ ] Go back from a chat to the list in exported pages (M5, `export/output/export_output_html.cpp:3836`)
- [ ] Jump to the replied message in exported pages (M5, `export/output/export_output_html.cpp:6748`)
- [ ] Open spoilers in exported pages (M5, `export/output/export_output_html.cpp:360`)
