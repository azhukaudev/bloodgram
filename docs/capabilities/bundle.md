# bundle

Installing, updating, first start, changelog.

- Milestone M6, 36 abilities, about 10,000 lines in the original
- Needs [shell](shell.md), [mac](mac.md)
- Most of it in the original: `core/update_checker.cpp`, `core/crash_report_window.cpp`, `mtproto/dedicated_file_loader.cpp`, `settings/sections/settings_advanced.cpp`, `core/sandbox.cpp`

## Version and about

- [ ] See the version of the program in the About box, opened from the main menu (M6, `boxes/about_box.cpp:76`)
- [ ] See the version of the program in settings (M6, `settings/sections/settings_advanced.cpp:1161`)
- [ ] Open the changelog by clicking the version in the About box or main menu (M6, `boxes/about_box.cpp:114`)
- [ ] Read the licence and open the source code from the About box (M6, `boxes/about_box.cpp:47`)
- [ ] Open the Telegram FAQ from the About box (M6, `boxes/about_box.cpp:62`)
- [ ] Open the site of the desktop program from the main menu (M6, `window/window_main_menu.cpp:388`)
- [ ] See details of the version in a popup by a click on its link, in a box when it does not fit (M6, `history/view/history_view_link_preview.cpp:91`)
- [ ] Copy the version of the program from its popup (M6, `history/view/history_view_version_preview.cpp:120`)
- [ ] Send the version of the program into the chat from its popup, if writing is allowed (M6, `history/view/history_view_version_preview.cpp:125`)
- [ ] Open the page about the Telegram API from the About box (M6, `boxes/about_box.cpp:42`)

## Updates

- [ ] Turn automatic updates on or off (M6, `settings/sections/settings_advanced.cpp:1175`)
- [ ] Install beta versions (M6, `settings/sections/settings_advanced.cpp:1219`)
- [ ] Check for updates in settings (M6, `settings/sections/settings_advanced.cpp:1227`)
- [ ] Check for updates from the menu bar and see the result in a message (M6, `platform/mac/global_menu_mac.mm:451`)
- [ ] See that the program looks for updates, is the latest version, or that looking failed (M6, `settings/sections/settings_advanced.cpp:1115`)
- [ ] See how much of an update is downloaded, below the chats and in settings (M6, `dialogs/dialogs_widget.cpp:2722`)
- [ ] Restart to install an update from the button below the chats or in settings (M6, `dialogs/dialogs_widget.cpp:2735`)
- [ ] Read what is new in a message from Telegram after an update (M6, `core/changelogs.cpp:75`)
- [ ] Get a new version of the program from a Telegram channel instead of the site (M6, `mtproto/dedicated_file_loader.cpp:470`)
- [ ] See that the program cannot update itself as its folder is not writable (M6, `platform/mac/update_install_mac.mm:86`)
- [ ] Open the download page when the program cannot update itself (M6, `core/update_checker.cpp:2457`)
- [ ] See that the program must be installed again when started from a temporary place (M6, `platform/mac/specific_mac.mm:259`)

## After a crash

- [ ] See at the next start that the program crashed or was not closed properly (M6, `core/sandbox.cpp:489`)
- [ ] See why the program could not start (M6, `core/crash_report_window.cpp:249`)
- [ ] View a crash report before sending it (M6, `core/crash_report_window.cpp:483`)
- [ ] Select all text of a crash report (M6, `core/crash_report_window.cpp:150`)
- [ ] Copy the text of a crash report (M6, `core/crash_report_window.cpp:139`)
- [ ] Save a crash report to a file (M6, `core/crash_report_window.cpp:488`)
- [ ] Include the username in a crash report (M6, `core/crash_report_window.cpp:478`)
- [ ] Send a crash report and see its ID (M6, `core/crash_report_window.cpp:495`)
- [ ] Set a proxy in the crash window for sending the report (M6, `core/crash_report_window.cpp:392`)
- [ ] Go on to the program from the crash window, without sending the report (M6, `core/crash_report_window.cpp:500`)
- [ ] Get the latest version from the crash window (M6, `core/crash_report_window.cpp:490`)
- [ ] Try a failed update again from the crash window (M6, `core/crash_report_window.cpp:405`)
- [ ] Skip a failed update from the crash window (M6, `core/crash_report_window.cpp:410`)
- [ ] Choose whether to use the graphics card again after it made the program crash (M6, `core/application.cpp:557`)
