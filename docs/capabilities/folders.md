# folders

Chat folders and their links.

- Milestone M2, 104 abilities, about 18,000 lines in the original
- Needs [chatlist](chatlist.md)
- Most of it in the original: `data/data_chat_filters.cpp`, `settings/sections/settings_folders.cpp`, `boxes/filters/edit_filter_links.cpp`, `boxes/filters/edit_filter_box.cpp`, `api/api_chat_filters.cpp`

## Switching folders

- [x] Switch folders by tabs above the chats (M2, `dialogs/dialogs_widget.cpp:2097`)
- [x] Switch folders in a column at the side of the window (M2, `window/window_filters_menu.cpp:735`)
- [x] See how many chats of each folder are unread, 99+ above 999, muted ones by the setting (M2, `ui/widgets/chat_filters_tabs_strip.cpp:254`)
- [x] Scroll the list to the top by a click on the active folder (M2, `dialogs/dialogs_widget.cpp:2104`)
- [x] Scroll folder tabs with an ordinary mouse wheel (M2, `ui/widgets/chat_filters_tabs_strip.cpp:336`)
- [x] Open a folder by its number with Ctrl+1 to Ctrl+8, the last key for the last folder (M2, `core/shortcuts.cpp:613`)
- [x] Show all chats with a key (M2, `core/shortcuts.cpp:104`)
- [x] Go to the next folder with Ctrl+Shift+Down (M2, `core/shortcuts.cpp:616`)
- [x] Go to the previous folder with Ctrl+Shift+Up (M2, `core/shortcuts.cpp:617`)
- [ ] Set a swipe on the list to change the folder instead of acting on a chat (M2, `settings/sections/settings_chat.cpp:2084`)
- [x] Hold dragged files or messages over a folder to switch to it (M2, `window/window_filters_menu.cpp:759`)
- [ ] See folders above the limit with a lock, and the limit with the offer of Premium on a click (M5, `window/window_filters_menu.cpp:730`)
- [x] Choose a folder from a list by a right click on tabs in boxes that pick chats (M2, `ui/widgets/chat_filters_tabs_strip.cpp:141`)
- [x] Go through folder tabs of a box that picks chats with Ctrl+Tab and Ctrl+Shift+Tab (M2, `ui/widgets/chat_filters_tabs_strip.cpp:614`)
- [x] Open the main menu from the column of folders (M2, `window/window_filters_menu.cpp:205`)
- [x] See a mark on the menu button of the column when another account has unread messages (M4, `window/window_filters_menu.cpp:254`)
- [x] Show the folders above the list as text, icons or both (M2, `ui/widgets/chat_filters_tabs_mode.h:15`)

## Menu and order of folders

- [x] Edit a folder from its menu (M2, `window/window_filters_menu.cpp:804`)
- [x] Mark all chats of a folder, or all chats, as read from its menu; asks above 1000 messages (M2, `window/window_filters_menu.cpp:811`)
- [x] Delete a folder from its menu (M2, `window/window_filters_menu.cpp:818`)
- [x] Open the settings of folders from the menu of "All chats" (M2, `window/window_filters_menu.cpp:827`)
- [x] Open the settings of folders from the edit button in the column (M2, `window/window_filters_menu.cpp:737`)
- [x] Drag folders into another order, on all devices; "All chats" moves only with Premium (M2, `window/window_filters_menu.cpp:869`)
- [x] Have the tabs scroll by themselves when a tab is dragged to the edge (M2, `ui/widgets/chat_filters_tabs_slider_reorder.cpp:347`)
- [x] Confirm deleting a folder, with a warning when it has links (M2, `api/api_chat_filters_remove_manager.cpp:88`)
- [x] Undo removing a folder (M2, `dialogs/dialogs_folder_undo.cpp:60`)

## Chats in a folder

- [x] Add a chat to folders or take it out through a submenu of the menu of a chat (M2, `window/window_peer_menu.cpp:736`)
- [x] Change several folders of a chat in one menu by holding Shift or Cmd (M2, `boxes/choose_filter_box.cpp:553`)
- [x] Create a new folder from the menu of a chat (M2, `boxes/choose_filter_box.cpp:333`)
- [x] See which chat was added to or removed from which folder (M2, `boxes/choose_filter_box.cpp:242`)
- [ ] Add several selected chats to a folder or take them out (M2, `dialogs/dialogs_selection.cpp:520`)
- [ ] Add a recent or suggested chat to a folder from the search (M2, `dialogs/ui/dialogs_suggestions.cpp:269`)
- [x] Drag a chat onto a folder to add it there (M2, `boxes/choose_filter_box.cpp:833`)
- [ ] Drag several selected chats onto a folder (M2, `boxes/choose_filter_box.cpp:783`)
- [x] Drag a chat from an open folder onto "All chats" to take it out (M2, `boxes/choose_filter_box.cpp:821`)
- [x] Drop an @name or t.me link of a known chat onto a folder to add that chat (M2, `boxes/choose_filter_box.cpp:738`)
- [x] Add a channel or group to a folder right after joining it (M2, `history/view/history_view_self_forwards_tagger.cpp:346`)
- [x] Take a group, channel or bot out of all folders when leaving it (M2, `boxes/moderate_messages_box.cpp:1705`)
- [x] Pin chats inside one folder only, in an order saved for that folder (M2, `window/window_peer_menu.cpp:4613`)
- [x] Be told the limit when pinning too many chats in a folder (M2, `window/window_peer_menu.cpp:443`)
- [ ] See coloured tags with names of folders in rows of the list, with Premium (M5, `dialogs/ui/dialogs_layout.cpp:1042`)
- [x] Edit an empty folder from the note in its list (M2, `dialogs/dialogs_inner_widget.cpp:5701`)

## Making and editing a folder

- [x] Create a folder (M2, `boxes/filters/edit_filter_box.cpp:615`)
- [x] Open a folder for editing by a click in settings (M2, `boxes/filters/edit_filter_box.cpp:616`)
- [x] Name a folder, up to 12 characters (M2, `boxes/filters/edit_filter_box.cpp:633`)
- [ ] Put an emoji into the name of a folder (M2, `boxes/filters/edit_filter_box.cpp:715`)
- [ ] Put a custom emoji into the name of a folder (Premium) (M5, `boxes/filters/edit_filter_box.cpp:729`)
- [x] Turn off the animation of custom emoji in the name of a folder (M2, `boxes/filters/edit_filter_box.cpp:663`)
- [x] Get a name for a new folder from the types of chats chosen (M2, `boxes/filters/edit_filter_box.cpp:512`)
- [x] Choose an icon for a folder from a grid (M2, `boxes/filters/edit_filter_box.cpp:460`)
- [x] Get a fitting icon for a folder from its emoji or from what it holds when none is chosen (M2, `ui/filter_icons.cpp:335`)
- [ ] See the first emoji of a folder's name as its icon when it is one-coloured and animated (M2, `ui/filter_title_icon.cpp:24`)
- [x] Choose the chats and types of chats that a folder includes (M2, `boxes/filters/edit_filter_box.cpp:801`)
- [x] Choose the chats and types of chats that a folder leaves out (M2, `boxes/filters/edit_filter_box.cpp:828`)
- [x] Include by type: contacts, non-contacts, groups, channels, bots (M2, `boxes/filters/edit_filter_chats_list.cpp:301`)
- [x] Leave out by type: muted, read, archived (M2, `boxes/filters/edit_filter_chats_list.cpp:307`)
- [x] Tick chats to include in or leave out of a folder (M2, `boxes/filters/edit_filter_chats_list.cpp:447`)
- [x] Search the chats while filling a folder (M2, `boxes/filters/edit_filter_chats_list.cpp:531`)
- [x] Take a type or a chat out of the folder with the small cross in its list (M2, `boxes/filters/edit_filter_chats_preview.cpp:69`)
- [ ] Choose a colour for the tag of a folder, or none, and see how it looks (Premium) (M5, `boxes/filters/edit_filter_box.cpp:970`)
- [ ] See the Premium offer when picking a tag colour without Premium (M5, `boxes/filters/edit_filter_box.cpp:995`)
- [x] Be told that a folder needs at least one chat and must differ from all chats (M2, `boxes/filters/edit_filter_box.cpp:1044`)
- [x] Save a folder with a button or with Enter in the name field (M2, `boxes/filters/edit_filter_box.cpp:1183`)
- [x] See the limit of chats in a folder, with the higher limit of Premium (M2, `boxes/filters/edit_filter_box.cpp:148`)

## Links to a folder

Still open: the limits say how many Premium allows, but there is no button to buy it yet.

- [x] Create the first invite link of a folder (M2, `boxes/filters/edit_filter_box.cpp:1080`)
- [x] Create one more invite link of a folder (M2, `boxes/filters/edit_filter_box.cpp:1086`)
- [x] Open an invite link of a folder from the list of its links (M2, `boxes/filters/edit_filter_links.cpp:866`)
- [x] See how many chats each invite link of a folder contains (M2, `boxes/filters/edit_filter_links.cpp:235`)
- [x] Choose and save which chats an invite link gives access to (M2, `boxes/filters/edit_filter_links.cpp:711`)
- [x] Select or deselect all chats of a link at once (M2, `boxes/filters/edit_filter_links.cpp:723`)
- [x] Copy an invite link of a folder: by its menu, a button or a click on it (M2, `boxes/filters/edit_filter_links.cpp:615`)
- [x] Share an invite link of a folder to chats: by its menu or a button (M2, `boxes/filters/edit_filter_links.cpp:619`)
- [x] Show the QR code of an invite link of a folder (M2, `boxes/filters/edit_filter_links.cpp:623`)
- [x] Name an invite link of a folder from its menu (M2, `boxes/filters/edit_filter_links.cpp:627`)
- [x] Delete an invite link of a folder from its menu, after a question (M2, `boxes/filters/edit_filter_links.cpp:631`)
- [x] Be told that a folder with chat types or excluded chats cannot be shared (M2, `boxes/filters/edit_filter_links.cpp:1004`)
- [x] Be told why a bot, a private chat or a group without invite rights cannot be in a link (M2, `boxes/filters/edit_filter_links.cpp:81`)
- [x] See the limit of links per folder, with the higher limit of Premium (M2, `boxes/filters/edit_filter_box.cpp:1129`)
- [ ] See the limit of shared folders when sharing or adding one, with the offer of Premium (M2, `boxes/filters/edit_filter_box.cpp:1127`)
- [ ] See the limit of joined channels when sharing or adding a folder, with the offer of Premium (M2, `api/api_chat_filters.cpp:676`)

## Adding a shared folder

Still open: a community in a shared folder counts as a chat that nobody can open (`api/api_chat_filters.cpp:391`). There is no kind for communities yet.

- [x] Open the link of a folder and add the folder (M2, `api/api_chat_filters.cpp:217`)
- [x] See how a shared folder will look among one's folders before adding it (M2, `ui/controls/filter_link_header.cpp:92`)
- [x] Choose which chats of a shared folder to join (M2, `api/api_chat_filters.cpp:458`)
- [x] Select or deselect all chats of a shared folder (M2, `api/api_chat_filters.cpp:551`)
- [x] Be told that unwanted chats of a shared folder can be left out (M2, `api/api_chat_filters.cpp:594`)
- [x] Open a chat of a shared folder in a new window from its menu (M2, `api/api_chat_filters.cpp:484`)
- [x] Be told that a link of a folder is wrong or expired (M2, `api/api_chat_filters.cpp:683`)
- [x] Be told how many chats were added with a folder (M2, `api/api_chat_filters.cpp:701`)
- [x] See above the list that a shared folder has new chats to join (M2, `ui/chat/more_chats_bar.cpp:49`)
- [x] Open the new chats from that bar or the folder's link and choose which to join (M2, `dialogs/dialogs_widget.cpp:1445`)
- [x] Hide the bar about new chats of a shared folder (M2, `dialogs/dialogs_widget.cpp:1453`)
- [x] Remove a shared folder and choose which of its chats to leave, or keep all (M2, `ui/controls/filter_link_header.cpp:545`)

## Settings of folders

- [x] See the folders and which of them have links in the settings of folders (M4, `settings/sections/settings_folders.cpp:175`)
- [x] Bring back a deleted folder before leaving the settings (M4, `settings/sections/settings_folders.cpp:405`)
- [ ] See the limit of folders and get more with Premium (M4, `settings/sections/settings_folders.cpp:460`)
- [x] Add a folder that Telegram recommends (M4, `settings/sections/settings_folders.cpp:918`)
- [ ] Show the tags of folders in the list of chats, with Premium (M5, `settings/sections/settings_folders.cpp:1033`)
- [ ] Choose folders as a column on the left or as tabs at the top (M4, `settings/sections/settings_folders.cpp:1158`)
- [ ] Show folders in the standard way, as text, as text with icons, or as icons (M4, `settings/sections/settings_folders.cpp:1196`)
- [ ] Set a favourite link shown in the column of folders (experimental) (M4, `settings/settings_experimental.cpp:372`)
- [ ] Open a chat, sticker pack or settings page from the favourite link in the column (M4, `window/window_filters_favorite.cpp:240`)
- [ ] See the picture and name of what the favourite link leads to (M4, `window/window_filters_favorite.cpp:318`)
- [ ] Edit the favourite link from its menu (M4, `window/window_filters_favorite.cpp:504`)
- [ ] Remove the favourite link from its menu (M4, `window/window_filters_favorite.cpp:508`)
