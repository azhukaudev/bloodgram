# media

Photos, videos, files, places, contacts inside messages.

- Milestone M3, 44 abilities, about 14,000 lines in the original
- Needs [message](message.md), [transfer](transfer.md)
- Most of it in the original: `history/view/media/history_view_gif.cpp`, `history/view/media/history_view_photo.cpp`, `history/view/media/history_view_location.cpp`, `iv/markdown/iv_markdown_history_view_media.cpp`, `history/view/media/history_view_media.cpp`

## Photos and videos

- [x] Open a photo with a click (M3, `history/view/media/history_view_photo.cpp:246`)
- [x] Download a photo that did not load by itself (M3, `history/view/media/history_view_photo.cpp:250`)
- [x] Open a video with a click, streamed when it is not loaded yet (M3, `history/view/media/history_view_gif.cpp:2311`)
- [x] Download a video with a click when it cannot be streamed (M3, `history/view/media/history_view_gif.cpp:2313`)
- [ ] Download a video for good with the corner button while it streams (M3, `history/view/media/history_view_gif.cpp:1575`)
- [x] Cancel the download or upload of a photo or video with a click (M3, `history/view/media/history_view_gif.cpp:2312`)
- [x] Open each photo or video of an album, laid out by their proportions (M3, `history/view/media/history_view_media_grouped.cpp:515`)
- [x] See the length and size of a video, also in an album (M3, `history/view/media/history_view_video_status.cpp:139`)
- [ ] See that a video plays without sound in the chat, also in an album (M3, `history/view/media/history_view_gif.cpp:1562`)
- [x] Reveal a photo or video under a spoiler with a click, also in a rich message (M3, `history/view/media/history_view_media.cpp:567`). Not yet in a rich message
- [ ] See a mark on sensitive media that is hidden (M3, `history/view/media/history_view_media.cpp:425`)
- [ ] Drag a loaded photo from a message out to Finder (M3, `history/history_inner_widget.cpp:2488`)
- [ ] See a picture in the format QOI (M3, `lib_ui/ui/image/image_prepare.cpp:421`). Left out: macOS does not read it

## GIFs and video messages

- [x] Play or stop a GIF in the chat with a click when GIFs do not play by themselves (M3, `history/view/media/history_view_gif.cpp:242`)
- [ ] Open a GIF from its menu when GIFs do not play by themselves (M3, `history/history_inner_widget.cpp:3205`)
- [ ] See a video message as a circle, heart or other shape its sender chose (M3, `data/data_document.cpp:129`)
- [ ] See a video message that shows two cameras at once (M3, `data/data_document.cpp:178`)
- [x] See that a video message can be played once (M3, `history/view/media/history_view_gif.cpp:231`)

## Media that destroys itself

- [x] Open a photo or video that vanishes after viewing (M3, `history/view/media/history_view_media.cpp:551`)
- [x] See a ring and the seconds left while it is about to destroy itself (M3, `ui/controls/ttl_media.cpp:161`)
- [x] See a mark on media that can be viewed once (M3, `ui/controls/ttl_media.cpp:168`)

## Files

- [x] Download a file with a click, before it is loaded (M3, `history/view/media/history_view_document.cpp:1599`)
- [x] Cancel the download or upload of a file with a click (M3, `history/view/media/history_view_document.cpp:1596`)
- [x] Open a downloaded file with a click (M3, `history/view/media/history_view_file.cpp:167`)
- [ ] Open a downloaded file with a program you choose (M3, `history/view/media/history_view_document.cpp:1598`)
- [ ] Choose the program for a file without an extension (M3, `data/data_document_resolver.cpp:121`)
- [x] Be warned before opening files of dangerous kinds, with a choice not to be asked again (M3, `core/mime_type.cpp:313`)
- [ ] See the full name of a file by pointing at a cut name (M3, `history/view/media/history_view_document.cpp:577`)
- [ ] Drag a downloaded file from a message out to Finder (M3, `history/history_inner_widget.cpp:2481`)

## Places

- [ ] See a place, a live one or a venue as a small map (M3, `data/data_location.cpp:93`)
- [x] See the name and address of a venue (M3, `history/view/media/history_view_location.cpp:144`)
- [x] Open a place in Maps with a click, or in the browser without Maps (M3, `history/view/media/history_view_location.cpp:109`)
- [ ] Open a place in a rich message in Maps (M3, `history/view/media/history_view_location.cpp:109`)
- [ ] Copy the link of a place (M3, `history/history_location_manager.cpp:19`)
- [x] See that a place is shared live and how much time is left (M3, `history/view/media/history_view_location.cpp:115`)
- [x] See how long ago a live location was updated (M3, `history/view/media/history_view_location.cpp:209`)
- [x] See a live location turn into a plain place when its time is over (M3, `history/view/media/history_view_location.cpp:174`)

## Contacts in messages

- [x] Write to a shared contact from its card (M3, `history/view/media/history_view_contact.cpp:67`)
- [x] Add a shared contact from its card (M3, `history/view/media/history_view_contact.cpp:98`)
- [ ] Open the details of a shared contact by clicking its card, also without a Telegram account (M3, `history/view/media/history_view_contact.cpp:367`)
- [x] See all phone numbers of a contact in its card (M3, `history/view/media/history_view_contact.cpp:287`)
- [ ] See phones, email, address, link, note, birthday, company and more of a contact card (M3, `history/view/media/history_view_contact.cpp:160`)
- [ ] Copy a phone number, an email or a link from the details of a contact card (M3, `history/view/media/history_view_contact.cpp:184`)
- [ ] Copy the full name from the details of a contact card (M3, `history/view/media/history_view_contact.cpp:190`)
- [ ] Share a contact card further from its details (M3, `history/view/media/history_view_contact.cpp:246`)
- [ ] Use actions for a contact sent in a message, from its menu (M3, `history/history_inner_widget.cpp:3744`)
