# shared-media

Shared media of a chat, downloads.

- Milestone M3, 70 abilities, about 19,000 lines in the original
- Needs [media](media.md), [viewer](viewer.md), [message-menu](message-menu.md)
- Most of it in the original: `overview/overview_layout.cpp`, `info/media/info_media_list_widget.cpp`, `data/data_search_controller.cpp`, `data/data_shared_media.cpp`, `info/downloads/info_downloads_provider.cpp`

## Open shared media

- [x] See how many photos a chat has and open them (M3, `info/media/info_media_buttons.cpp:104`)
- [x] See how many videos a chat has and open them (M3, `info/media/info_media_buttons.cpp:107`)
- [ ] See how many GIFs a chat has and open them (M3, `info/media/info_media_buttons.cpp:106`)
- [x] See how many files a chat has and open them (M3, `info/media/info_media_buttons.cpp:108`)
- [x] See how many audio files a chat has and open them (M3, `info/media/info_media_buttons.cpp:109`)
- [x] See how many shared links a chat has and open them (M3, `info/media/info_media_buttons.cpp:110`)
- [x] See how many voice messages a chat has and open them (M3, `info/media/info_media_buttons.cpp:111`)
- [ ] See how many polls a chat has and open them (M3, `info/media/info_media_buttons.cpp:112`)
- [ ] Open one kind of shared media in a new window from the menu of its row or tab (M3, `info/media/info_media_buttons.cpp:91`)
- [ ] Open one kind of shared media in a new window with Cmd+click or the middle button (M3, `info/media/info_media_buttons.cpp:251`)
- [ ] Open the photos, files, music and other kinds in Saved Messages (M3, `info/saved/info_saved_sublists_widget.cpp:111`)
- [x] Open the shared media of Saved Messages by a click on the top bar (M3, `history/view/history_view_top_bar_widget.cpp:898`)
- [ ] See the media, files, music, voice messages and links of all chats in one place (M3, `info/global_media/info_global_media_widget.cpp:104`)
- [x] See that a chat has no media of the chosen kind (M3, `info/media/info_media_empty_widget.cpp:59`)

## Browse

- [x] Open a photo or video from shared media (M3, `overview/overview_layout.cpp:446`)
- [x] Open or play a file, song or voice message from the list (M3, `overview/overview_layout.cpp:1449`)
- [x] Open a link from the list of links (M3, `overview/overview_layout.cpp:2175`)
- [x] Download a file in shared media (M3, `overview/overview_layout.cpp:317`)
- [x] Cancel the download of a file from shared media (M3, `info/media/info_media_list_widget.cpp:1615`)
- [ ] Uncover a spoiler in shared media (M3, `overview/overview_layout.cpp:431`)
- [ ] Uncover a sensitive (18+) photo or video in shared media (M3, `overview/overview_layout.cpp:426`)
- [x] See who sent a voice message and from whom it was forwarded (M3, `overview/overview_layout.cpp:1385`)
- [x] See the date of the media while scrolling (M3, `info/media/info_media_list_widget.cpp:1158`)
- [ ] Jump to a date with a calendar of photos and videos (M3, `info/media/info_media_widget.cpp:181`)
- [ ] Show or hide voice messages in the list of voice and video messages (M3, `info/media/info_media_voice_filter.cpp:89`)
- [ ] Show or hide video messages in the list of voice and video messages (M3, `info/media/info_media_voice_filter.cpp:92`)
- [ ] Split the media tab into photos and videos, or join them (M3, `info/profile/tabs/info_profile_tabs_host.cpp:335`)
- [ ] Split the media tab of all profiles into photos and videos (experimental) (M3, `settings/settings_experimental.cpp:487`)

## Search in shared media

- [x] Search in shared music, files, links and others by words, but not in photos and videos (M3, `info/info_top_bar.cpp:291`)
- [x] Clear and close the search by its button or Escape (M3, `info/info_top_bar.cpp:303`)
- [x] See that a search in shared media found nothing (M3, `info/media/info_media_empty_widget.cpp:67`)

## Size of previews

- [ ] Change the size of the previews with a pinch (M3, `info/media/info_media_grid_zoom.cpp:191`)
- [ ] Change the size of the previews with Cmd+scroll (M3, `info/media/info_media_widget.cpp:144`)
- [ ] Make the previews larger from the menu (M3, `info/media/info_media_widget.cpp:172`)
- [ ] Make the previews smaller from the menu (M3, `info/media/info_media_widget.cpp:177`)
- [ ] Make the previews larger with Cmd+plus (M3, `info/media/info_media_widget.cpp:203`)
- [ ] Make the previews smaller with Cmd+minus (M3, `info/media/info_media_widget.cpp:206`)
- [ ] Find the grid in the same zoom after a restart (M3, `info/media/info_media_grid_zoom.cpp:147`)

## Menu of an item

- [x] Go to the message of a photo, video, file, voice message or link (M3, `info/media/info_media_list_widget.cpp:1577`)
- [x] Show a downloaded file in Finder (M3, `info/media/info_media_list_widget.cpp:1631`)
- [x] Save a file under a chosen name (M3, `info/media/info_media_list_widget.cpp:1637`)
- [x] Copy a link from the list of shared links (M3, `info/media/info_media_list_widget.cpp:1647`)
- [x] Copy the link of the post, in a channel or group (M3, `info/media/info_media_list_widget.cpp:1735`)
- [x] Forward one item (M3, `info/media/info_media_list_widget.cpp:1742`)
- [x] Delete one message from shared media (M3, `info/media/info_media_list_widget.cpp:1753`)
- [ ] Select one item (M3, `info/media/info_media_list_widget.cpp:1802`)
- [ ] Deselect one item (M3, `info/media/info_media_list_widget.cpp:1789`)
- [ ] Drag a downloaded file out to another app (M3, `info/media/info_media_list_widget.cpp:2668`)
- [ ] Drag a link from the list of shared links as text (M3, `info/media/info_media_list_widget.cpp:2680`)

## Selected items

- [ ] Add an item to the selection with a click while others are selected (M3, `info/media/info_media_list_widget.cpp:2766`)
- [ ] Select a range of media by dragging (M3, `info/media/info_media_list_widget.cpp:2770`)
- [ ] See how many photos, videos, files or links are selected (M3, `info/info_wrap_widget.cpp:100`)
- [ ] Forward the selected media, from the top bar or the menu (M3, `info/info_top_bar.cpp:692`)
- [ ] Delete the selected media, from the top bar or the menu (M3, `info/info_top_bar.cpp:768`)
- [ ] Clear the selection of media, from the top bar or the menu (M3, `info/info_top_bar.cpp:715`)

## Downloads

- [ ] Open the current downloads from the bar below the list of chats (M3, `dialogs/dialogs_widget.cpp:1502`)
- [ ] See downloads as a tab of the search (M3, `dialogs/ui/dialogs_suggestions.cpp:1817`)
- [x] See the files that were downloaded and are being downloaded, or that there are none (M3, `info/downloads/info_downloads_widget.cpp:139`)
- [ ] Search the downloads by file name (M3, `info/downloads/info_downloads_provider.cpp:401`)
- [x] Cancel a download from the menu of its row (M3, `dialogs/dialogs_inner_widget.cpp:4417`)
- [x] Show a downloaded file in Finder from the menu of its row (M3, `dialogs/dialogs_inner_widget.cpp:4423`)
- [ ] Save a downloaded file elsewhere from the menu of its row (M3, `dialogs/dialogs_inner_widget.cpp:4433`)
- [ ] Delete one download from the disk after a question; it stays in the cloud (M3, `info/media/info_media_list_widget.cpp:1749`)
- [ ] Delete the selected downloads from the disk (M3, `info/media/info_media_list_widget.cpp:1691`)
- [ ] Delete all downloaded files from the disk after a question; they stay in the cloud (M3, `info/downloads/info_downloads_widget.cpp:133`)
- [ ] See the export of an article or message over 10 MB in the downloads, with progress (M3, `iv/iv_rich_message_html_export.cpp:1799`)
- [ ] Cancel a running export of an article from its row in the downloads (M3, `info/media/info_media_list_widget.cpp:1605`)
- [ ] See running downloads in a bar under the list of chats, with their number and progress (M3, `ui/controls/download_bar.cpp:146`)
- [x] Find the list of downloads again after a restart (M3, `data/data_download_manager.cpp:1216`)

## Search

- [ ] Search in a chat only among messages of one kind, such as photos or links (M3, `data/data_search_controller.cpp:66`)
