# transfer

Uploading and downloading files, automatic download.

- Milestone M1, 36 abilities, about 20,000 lines in the original
- Needs [data](data.md)
- Most of it in the original: `media/media_video_encode.cpp`, `data/data_document.cpp`, `storage/file_upload.cpp`, `data/data_download_manager.cpp`, `main/main_session.cpp`

## Upload

- [ ] Upload large files through several connections (M1, `storage/file_upload.cpp:730`)
- [x] See the progress of an upload (M1, `storage/file_upload.cpp:249`)
- [ ] Have a video cut, cropped and converted, or a folder packed, before upload, and see its progress (M3, `storage/file_upload.cpp:538`)
- [ ] Cancel an upload from the message or its menu; conversion stops too (M1, `storage/file_upload.cpp:916`)
- [x] Be asked before an upload is cancelled, and have it paused meanwhile (M1, `window/window_session_controller.cpp:3625`)
- [ ] See that an upload failed (M1, `storage/file_upload.cpp:663`)
- [ ] See that a converted GIF is too large (M3, `storage/file_upload.cpp:570`)
- [x] Be asked before quitting or logging out while files are sent, and go to the message (M1, `main/main_session.cpp:595`)

## Download

- [x] See the progress of a download, how much of the whole size (M1, `storage/file_download.cpp:198`)
- [x] Cancel a download from the message or its menu (M1, `storage/file_download.cpp:389`)
- [x] Retry a download that failed (M1, `data/data_document.cpp:1528`)
- [ ] Open a file at once when it is in the cache (M1, `storage/file_download.cpp:360`)
- [ ] Save a video being watched without loading it again (M1, `storage/streamed_file_downloader.cpp:23`)
- [ ] See pictures of web services in messages, up to a size limit (M1, `storage/file_download_web.cpp:401`)
- [ ] See that files load slower without Premium, with a way to it (M5, `mainwidget.cpp:2549`)
- [x] Be asked before quitting or logging out while files are downloaded, and go to the message (M1, `data/data_download_manager.cpp:734`)

## Where files are saved

- [x] Save downloads to the Telegram folder in Downloads, the default (M4, `boxes/download_path_box.cpp:33`)
- [ ] Save downloads to a temporary folder that is cleared at log out (M4, `boxes/download_path_box.cpp:36`)
- [x] Save downloads to a folder you choose (M4, `boxes/download_path_box.cpp:37`)
- [x] Choose a place for each file when that setting is on (M4, `data/data_document.cpp:286`)
- [x] Save a file, video, song or voice message under a chosen name, also when already loaded (M1, `data/data_document.cpp:444`)
- [x] Keep an existing file and add a number to the name of the new one (M1, `data/data_document.cpp:360`)
- [ ] See that the download folder cannot be written, and choose another (M1, `data/data_document.cpp:1542`)

## Automatic download and play

- [ ] Set which media of private chats load by themselves (M4, `settings/sections/settings_advanced.cpp:285`)
- [ ] Set which media of groups load by themselves (M4, `settings/sections/settings_advanced.cpp:291`)
- [ ] Set which media of channels load by themselves (M4, `settings/sections/settings_advanced.cpp:297`)
- [ ] Turn automatic loading for a kind of chat on or off at once (M4, `settings/sections/settings_advanced.cpp:267`)
- [ ] Turn automatic download of photos on or off for a kind of chat (M4, `boxes/auto_download_box.cpp:233`)
- [ ] Turn automatic download of files on or off for a kind of chat (M4, `boxes/auto_download_box.cpp:234`)
- [ ] Set the largest file that is downloaded, and the largest that plays, by itself (M4, `boxes/auto_download_box.cpp:153`)
- [ ] Turn autoplay of round video messages on or off for a kind of chat (M4, `boxes/auto_download_box.cpp:249`)
- [ ] Turn autoplay of videos on or off for a kind of chat (M4, `boxes/auto_download_box.cpp:250`)
- [ ] Turn autoplay of GIFs on or off for a kind of chat (M4, `boxes/auto_download_box.cpp:251`)
- [ ] Choose chats where media is always downloaded by itself (M4, `boxes/auto_download_box.cpp:357`)
- [ ] Choose chats where media is never downloaded by itself (M4, `boxes/auto_download_box.cpp:361`)
- [ ] Load media by the rules for private chats, groups and channels; photos and files up to 8 MB at first (M1, `data/data_auto_download.cpp:94`)
