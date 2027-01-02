# send-files

Sending files, albums, captions, drop and paste.

- Milestone M3, 108 abilities, about 31,000 lines in the original
- Needs [compose](compose.md), [transfer](transfer.md)
- Most of it in the original: `boxes/send_files_box.cpp`, `boxes/music_attach_box.cpp`, `storage/localimageloader.cpp`, `history/history_widget.cpp`, `media/clip/media_clip_reader.cpp`

## Attach

- [x] Choose files with the attach button (M3, `history/history_widget.cpp:582`)
- [x] Open the attach menu by pointing at the attach button (M3, `history/history_widget.cpp:580`)
- [x] Attach a photo or video from that menu, where the chat allows it (M3, `inline_bots/bot_attach_web_view.cpp:3187`)
- [x] Attach a file from that menu, where the chat allows it (M3, `inline_bots/bot_attach_web_view.cpp:3197`)
- [x] Choose files with Cmd+O (M3, `history/history_widget.cpp:10014`)
- [x] Attach pictures in every format the system can read (M3, `ui/chat/attach/attach_extensions.cpp:15`)
- [x] Paste files and pictures into the field, or into the send box to add them (M3, `history/history_widget.cpp:690`)
- [x] Get the text pasted when the clipboard holds both a text and its picture (M3, `ui/chat/attach/attach_prepare.cpp:380`)
- [x] Be offered to send a very long pasted text as a file, from 8 times the message limit (M3, `history/history_widget.cpp:679`)
- [x] Turn a long text in the field into a file with a button (M3, `history/history_widget.cpp:1576`)

## Drop

- [x] See while dragging how each area sends: files, photos and videos, files of a folder, one archive (M3, `history/history_drag_area.cpp:271`)
- [x] Drop files on the chat to send them as files, without compression (M3, `history/history_widget.cpp:754`)
- [x] Drop photos and videos on the chat to send them as photos and videos (M3, `history/history_widget.cpp:758`)
- [x] Drop several files on the chat to send them as one zip (M3, `history/history_widget.cpp:762`)
- [x] Drop a folder to send it as one zip (M3, `history/history_drag_area.cpp:253`)
- [x] Drop a folder to send its files one by one, with those of its first subfolders (M3, `storage/storage_folder_archive.cpp:448`)
- [x] Drop files on a chat in the list to open it with these files (M3, `dialogs/dialogs_widget.cpp:4055`)
- [x] Drop files on a group with topics and choose the topic for them (M3, `window/window_peer_menu.cpp:3918`)
- [ ] Send files dropped on the Dock icon or opened with the program, to a chat you choose (M3, `core/application.cpp:807`)

## Files in the send box

- [x] See name, size and cover of a file or song, and the length and size of a video (M3, `ui/chat/attach/attach_single_file_preview.cpp:61`)
- [ ] See a GIF or animated sticker play in the send box (M3, `ui/chat/attach/attach_single_media_preview.cpp:147`)
- [ ] See a badge with the quality of a video on its preview (M3, `ui/chat/attach/attach_prepare.cpp:650`)
- [x] Add more files with a button or Cmd+O in the box (M3, `boxes/send_files_box.cpp:1379`)
- [x] Drop more onto the box, as files or as photos (M3, `boxes/send_files_box.cpp:1047`)
- [x] Replace one file, photo or video in the box, also inside an album (M3, `boxes/send_files_box.cpp:1931`)
- [x] Remove a file or photo from the box (M3, `boxes/send_files_box.cpp:2189`)
- [x] Undo the removal, with a note that tells what was removed (M3, `boxes/send_files_box.cpp:1107`)
- [x] Drag photos to change their order in the album (M3, `boxes/send_files_box.cpp:2213`)
- [x] Select files with Cmd+click or from the menu (M3, `boxes/send_files_box.cpp:2158`)
- [x] Rename a file, also by a click on its name (M3, `boxes/send_files_box.cpp:136`)
- [ ] Edit a photo before sending, by a click on it or its button (M3, `boxes/send_files_box.cpp:1965`)
- [ ] Edit a video before sending, with a hint about it the first five times (M3, `boxes/send_files_box.cpp:1969`)
- [ ] Choose a cover for a video, from a file or the clipboard (M3, `boxes/send_files_box.cpp:2138`)
- [ ] Remove the chosen cover of a video (M3, `boxes/send_files_box.cpp:2140`)
- [x] Send an Opus .ogg as a voice message, from its menu (M3, `boxes/send_files_box.cpp:1955`)
- [x] Pack all files into one zip (M3, `boxes/send_files_box.cpp:1595`)
- [x] Pack the selected files into one zip (M3, `boxes/send_files_box.cpp:2150`)
- [x] Unpack an archive again to send its files (M3, `boxes/send_files_box.cpp:1601`)

## How they are sent

- [ ] Send a photo with the dots per inch, comments and color profile of its JPEG, as the original copies them. `native.image.read` drops them, so this needs a small scan of the file (M3, `storage/localimageloader.cpp:186`)
- [x] Send photos and videos in albums or one by one (M3, `boxes/send_files_box.cpp:2268`)
- [x] Send more than 10 files at once, split into albums of at most 10 (M3, `ui/chat/attach/attach_prepare.cpp:31`)
- [x] Have photos with videos, songs and other files grouped into albums of their own kind (M3, `ui/chat/attach/attach_prepare.cpp:137`)
- [x] Have an album arrive whole, once all its files are uploaded (M3, `apiwrap.cpp:6115`)
- [x] Send photos and videos as files, without compression (M3, `boxes/send_files_box.cpp:2274`)
- [x] Send photos in high quality, offered for a side above 1280 pixels (M3, `menu/menu_send.cpp:899`)
- [x] Have the choice of album, photo or file, and quality remembered for the next time (M3, `boxes/send_files_box.cpp:2319`)
- [x] Hide photos and videos under a spoiler, seen on the preview; files cannot be hidden (M3, `boxes/send_files_box.cpp:2022`)
- [x] Send a photo or video that can be viewed once, in private chats (M3, `boxes/send_files_box.cpp:2061`)
- [x] Send a photo or video that destroys itself after some seconds, shown on its preview (M3, `boxes/send_files_box.cpp:2062`)
- [x] Choose another number of seconds until it destroys itself (M3, `boxes/send_files_box.cpp:2081`)
- [ ] Set or change the price in Stars of a photo, video or one album, in a channel (M3, `menu/menu_send.cpp:911`)
- [x] Have pictures of extreme proportions sent as files (M3, `storage/storage_media_prepare.cpp:48`)
- [x] Send music with its title, performer and cover (M3, `storage/localimageloader.cpp:1050`)
- [x] Send a fitting WebP picture as a sticker, without a caption (M3, `storage/localimageloader.cpp:1206`)
- [x] Send a short video without sound as a GIF (M3, `storage/localimageloader.cpp:971`)
- [ ] Send a theme file with a preview (M3, `storage/localimageloader.cpp:1191`)
- [x] Send the chosen files with the button or the key for sending (M3, `boxes/send_files_box.cpp:1342`)
- [ ] Send the files silently, at a chosen time or with an effect (M3, `boxes/send_files_box.cpp:1357`)
- [ ] Put up to 100 files with their caption aside to send them later (M3, `boxes/send_files_box.cpp:1006`)
- [ ] Have the files in the box put aside, not lost, when the program locks (M3, `boxes/send_files_box.cpp:994`)
- [x] See in the box which message or quote the files reply to (M3, `boxes/send_files_box_reply_header.cpp:156`)
- [x] Cancel the reply in the box (M3, `boxes/send_files_box_reply_header.cpp:55`)

## Caption

- [x] Write one caption for all files (M3, `boxes/send_files_box.cpp:759`)
- [x] Write an own caption for each file (M3, `boxes/send_files_box.cpp:208`)
- [ ] Get emoji, names and hashtags suggested while typing a caption (M3, `boxes/send_files_box.cpp:2482`)
- [x] See by how many characters a caption is over the limit (M3, `boxes/send_files_box.cpp:2546`)
- [x] Move the caption above or below the photo, video or album (M3, `menu/menu_send.cpp:806`)

## Music and GIFs

- [ ] Open the music picker from the attach menu (M3, `inline_bots/bot_attach_web_view.cpp:3260`)
- [ ] Choose music files from the disk (M3, `boxes/music_attach_box.cpp:1585`)
- [ ] Choose songs from the music on your profile (M3, `boxes/music_attach_box.cpp:1650`)
- [ ] Choose songs from your chats (M3, `boxes/music_attach_box.cpp:1669`)
- [ ] Choose songs from a search in all of Telegram (M3, `boxes/music_attach_box.cpp:1680`)
- [ ] Search songs by title or artist (M3, `boxes/music_attach_box.cpp:1535`)
- [ ] Show all songs of a section (M3, `boxes/music_attach_box.cpp:1614`)
- [ ] Select several songs by click or from the menu of a song, up to a limit (M3, `boxes/music_attach_box.cpp:737`)
- [ ] Play a song before sending it (M3, `boxes/music_attach_box.cpp:739`)
- [ ] Cancel the download of a song from its menu (M3, `boxes/music_attach_box.cpp:1116`)
- [ ] Show a song in Finder from its menu (M3, `boxes/music_attach_box.cpp:1126`)
- [ ] Save a song as a file from its menu (M3, `boxes/music_attach_box.cpp:1136`)
- [ ] Add a caption to the songs (M3, `boxes/music_attach_box.cpp:1551`)
- [ ] Send the chosen songs, also silently or at a chosen time (M3, `boxes/music_attach_box.cpp:1894`)
- [ ] Send a GIF from the panel with a caption, which has a length limit (M3, `boxes/send_gif_with_caption_box.cpp:658`)
- [ ] Edit a GIF from the panel before sending (M3, `boxes/send_gif_with_caption_box.cpp:421`)
- [ ] Hide a GIF from the panel under a spoiler (M3, `boxes/send_gif_with_caption_box.cpp:427`)
- [ ] Send the GIF with its caption silently or at a chosen time (M3, `boxes/send_gif_with_caption_box.cpp:629`)

## Places

- [ ] Send a location from the attach menu, chosen by moving the map (M3, `inline_bots/bot_attach_web_view.cpp:3254`)
- [ ] Have the map open at the place where you are, once macOS allows it (M3, `ui/controls/location_picker.cpp:686`)
- [ ] See the address of the chosen point (M3, `ui/controls/location_picker.cpp:636`)
- [ ] Close the map with Escape or Cmd+W and hide it with Cmd+M (M3, `ui/controls/location_picker.cpp:706`)
- [ ] Return to an open map instead of getting a second one (M3, `data/components/location_pickers.cpp:24`)
- [ ] See what is missing when the map cannot be shown (M3, `ui/controls/location_picker.cpp:591`)

## Files of a sent message

- [x] Replace the file while editing: attach button, Cmd+O, a click on its picture, drop or paste (M3, `history/history_widget.cpp:4262`)
- [x] Add a file to a text message while editing it (M3, `history/view/controls/history_view_compose_controls.cpp:6527`)
- [x] Be told that an edited message can hold only one file (M3, `history/view/controls/history_view_compose_controls.cpp:2382`)
- [ ] Replace the file with a GIF from the panel (M3, `history/view/controls/history_view_compose_media_edit_manager.cpp:201`)
- [ ] See the file now in the message while editing: name, size, cover; a video or GIF plays (M3, `ui/chat/attach/attach_item_single_file_preview.cpp:104`)
- [ ] Open the menu of the edited file by hovering its button or a right click on the bar (M3, `history/view/controls/history_view_compose_media_edit_manager.cpp:143`)
- [ ] Move the caption above or below the media (M3, `history/history_widget.cpp:5859`)
- [ ] Hide the media under a spoiler, or show it (M3, `history/history_widget.cpp:5861`)
- [ ] Change the cover of a video (M3, `history/history_widget.cpp:5863`)
- [ ] Remove the cover of a video (M3, `history/history_widget.cpp:5864`)
- [ ] Be told that the cover of a video was not uploaded (M3, `history/view/controls/history_view_video_cover_uploader.cpp:294`)
- [ ] Change the order of an album that is already sent (M3, `api/api_album_order.cpp:228`)

## What cannot be sent

- [x] See that a file is empty, missing, unreadable or a folder (M3, `storage/storage_media_prepare.cpp:398`)
- [x] See that packing a folder failed (M3, `storage/localimageloader.cpp:1352`)
- [x] See that a file is over the size limit, which is larger with Premium (M3, `storage/storage_media_prepare.cpp:408`)
- [x] See that a chosen file is not a photo or video (M3, `storage/storage_media_prepare.cpp:469`)
- [x] See that slow mode takes only one album or file at a time (M3, `boxes/send_files_box.cpp:1098`)
- [x] See that media that destroys itself cannot be scheduled (M3, `boxes/send_files_box.cpp:2967`)
