# viewer

Viewer of photos and videos, picture in picture.

- Milestone M3, 89 abilities, about 34,000 lines in the original
- Needs [media](media.md), [transfer](transfer.md)
- Most of it in the original: `media/view/media_view_overlay_widget.cpp`, `media/view/media_view_pip.cpp`, `media/streaming/media_streaming_reader.cpp`, `media/streaming/media_streaming_player.cpp`, `media/view/media_view_group_thumbs.cpp`

## Open, close, window

- [ ] Open an image that was sent as a file in the viewer (M3, `data/data_document_resolver.cpp:174`)
- [ ] Go through all photos and videos of a page or article in the viewer (M3, `iv/iv_cached_media.cpp:1689`)
- [x] Load a photo again with a click when it failed (M3, `data/data_file_click_handler.cpp:241`)
- [ ] Open or cancel a file shown in the viewer, with a click or Enter (M3, `media/view/media_view_overlay_widget.cpp:9080`)
- [x] Close the viewer with Esc or a click outside the picture (M3, `media/view/media_view_overlay_widget.cpp:9139`)
- [ ] Close, minimise and maximise the viewer with the buttons of a Mac window (M3, `platform/mac/overlay_widget_mac.mm:85`)
- [ ] Switch the viewer between window and full screen (M3, `media/view/media_view_overlay_widget.cpp:3350`)
- [ ] Move the viewer as a normal window to another desktop, and find it where it was left (M3, `platform/mac/overlay_widget_mac.mm:155`)
- [x] See how long a disappearing photo or video stays (M3, `media/view/media_view_overlay_widget.cpp:1375`)
- [x] Watch a photo or video that can be seen only once (M3, `media/view/media_view_overlay_widget.cpp:1427`)
- [ ] Have protected media hidden from screenshots, with no saving or copying (M3, `media/view/media_view_overlay_protection.cpp:23`)
- [ ] Open photos and videos in another program (experimental) (M3, `window/window_session_controller.cpp:3832`)

## Move through media

- [x] Go to the next or last picture with the arrow keys (M3, `media/view/media_view_overlay_widget.cpp:7929`)
- [x] Go to the next or last picture with a click on the sides (M3, `media/view/media_view_overlay_widget.cpp:8551`)
- [ ] Go to the next or last picture by swiping or with the wheel (M3, `media/view/media_view_overlay_widget.cpp:8055`)
- [ ] Pick a photo of an album in the strip of thumbnails (M3, `media/view/media_view_group_thumbs.cpp:507`)
- [x] See the number of the picture and the total (M3, `media/view/media_view_overlay_widget.cpp:9570`)
- [ ] Open the list of all photos or files of the chat, by the counter or the menu (M3, `media/view/media_view_overlay_widget.cpp:9072`)
- [x] Open the page of the sender by the name (M3, `media/view/media_view_overlay_widget.cpp:9060`)
- [x] Go to the message, by the date or from the menu (M3, `media/view/media_view_overlay_widget.cpp:9070`)
- [x] Look through a person's older profile photos (M3, `data/data_user_photos.cpp:183`)
- [x] See that a profile photo is the public one, or was set by you for this person (M3, `data/data_user_photos.cpp:241`)

## Zoom and turn

- [x] Zoom with Cmd and plus or minus (M3, `media/view/media_view_overlay_widget.cpp:7962`)
- [x] Zoom at the pointer with Cmd and the wheel (M3, `media/view/media_view_overlay_widget.cpp:8001`)
- [ ] Zoom a picture by pinching (M3, `media/view/media_view_overlay_widget.cpp:8090`)
- [x] Reset the zoom with the middle button or Cmd+0 (M3, `media/view/media_view_overlay_widget.cpp:8598`)
- [x] Move a zoomed picture by dragging (M3, `media/view/media_view_overlay_widget.cpp:9120`)
- [ ] Rotate the open picture or video, and find it still turned next time (M3, `media/view/media_view_overlay_widget.cpp:9078`)
- [ ] Mirror the open picture with H (M3, `media/view/media_view_overlay_widget.cpp:7930`)
- [ ] Turn the open picture upside down with V (M3, `media/view/media_view_overlay_widget.cpp:7940`)

## Save, copy, share

- [x] Open the menu of the viewer with a button or a right click (M3, `media/view/media_view_overlay_widget.cpp:9082`)
- [ ] Save an open photo or video with one button, to a chosen place when asking is on (M3, `media/view/media_view_overlay_widget.cpp:9074`)
- [x] Save an open photo or video to a chosen place from the menu or with Cmd+S (M3, `media/view/media_view_overlay_widget.cpp:2572`)
- [x] See where a file was saved and show it in Finder with a click on the note (M3, `media/view/media_view_overlay_widget.cpp:3728`)
- [x] Show the open file in Finder (M3, `media/view/media_view_overlay_widget.cpp:2364`)
- [x] Copy the open picture from the menu or with Cmd+C (M3, `media/view/media_view_overlay_widget.cpp:2422`)
- [ ] Copy the shown frame of a video (M3, `media/view/media_view_overlay_widget.cpp:2421`)
- [x] Forward an open photo or video (M3, `media/view/media_view_overlay_widget.cpp:2471`)
- [ ] Share a video starting at the current time with chosen chats (M3, `media/view/media_view_overlay_widget.cpp:2476`)
- [ ] Copy a link to the current time of a video (M3, `media/stories/media_stories_share.cpp:271`)
- [x] Delete an open photo or video (M3, `media/view/media_view_overlay_widget.cpp:2566`)
- [ ] Draw on an open picture and send it as a reply (M3, `media/view/media_view_overlay_widget.cpp:9084`)

## Captions and text in pictures

- [ ] See the caption in the viewer, translated when the chat is (M3, `media/view/media_view_overlay_widget.cpp:4524`)
- [x] Reveal a hidden part of a caption (M3, `media/view/media_view_overlay_widget.cpp:4569`)
- [x] Open a folded quote of a caption (M3, `media/view/media_view_overlay_widget.cpp:4574`)
- [ ] Recognise the text in a picture with the text recognition of macOS (M3, `media/view/media_view_overlay_widget.cpp:9086`)
- [ ] Select recognised text by dragging and copy it (M3, `media/view/media_view_overlay_widget.cpp:8584`)
- [ ] Copy one recognised line with a click (M3, `media/view/media_view_overlay_widget.cpp:9050`)
- [ ] Translate the text inside a picture, all or selected, or see that it failed (M3, `media/view/media_view_overlay_widget.cpp:2395`)
- [ ] Show the original text of a translated picture (M3, `media/view/media_view_overlay_widget.cpp:2402`)

## Video

- [x] Watch a video while it still loads, start it again after a failure (M3, `media/streaming/media_streaming_reader.cpp:552`)
- [ ] Open the next video of a chat or story at once, since its start is loaded ahead (M3, `data/data_media_preload.cpp:81`)
- [x] Pause or play a video with the button, a click, Space or K (M3, `media/view/media_view_playback_controls.cpp:109`)
- [ ] Seek in a video by its slider, seeing time and chapter there (M3, `media/view/media_view_playback_controls.cpp:129`)
- [x] See the time played and the time left (M3, `media/view/media_view_playback_controls.cpp:49`)
- [x] Change the volume of a video (M3, `media/view/media_view_playback_controls.cpp:95`)
- [x] Mute a video (M3, `media/view/media_view_playback_controls.cpp:103`)
- [x] Change the speed of a video; the last one is kept (M3, `media/view/media_view_playback_controls.cpp:62`)
- [x] Play at double speed while the mouse or Space is held; dragging sideways changes the speed (M3, `media/view/media_view_overlay_widget.cpp:8579`)
- [ ] Choose the quality of a video: automatic, original or one that the server has (M3, `media/view/media_view_playback_controls.cpp:67`)
- [x] Jump 10 seconds back or forward with J and L (M3, `media/view/media_view_overlay_widget.cpp:7836`)
- [x] Jump 5 seconds back or forward with the arrows in full screen (M3, `media/view/media_view_overlay_widget.cpp:7897`)
- [x] Step one frame with . and , while paused (M3, `media/view/media_view_overlay_widget.cpp:7851`)
- [x] Jump to a tenth of a video with 1 to 9, to the start with 0, in full screen (M3, `media/view/media_view_overlay_widget.cpp:7891`)
- [ ] See the chapters of a video on its slider (M3, `media/view/media_view_overlay_widget.cpp:4631`)
- [ ] Jump between chapters with Alt and arrows and see the name (M3, `media/view/media_view_overlay_widget.cpp:7856`)
- [x] Jump to a moment of a video by its time in the caption (M3, `media/view/media_view_overlay_widget.cpp:4558`)
- [ ] Reply to a video or track with the current time in the text (M3, `menu/menu_timecode_action.cpp:117`)
- [x] Switch a video to full screen with a button or a double click (M3, `media/view/media_view_playback_controls.cpp:116`)
- [ ] Switch a video to full screen with Cmd+F, Alt+Enter, Cmd+Enter or an own key (M3, `media/view/media_view_overlay_widget.cpp:7823`)
- [x] Leave full screen with Esc (M3, `media/view/media_view_overlay_widget.cpp:7886`)
- [ ] Have a video paused when a call starts (M3, `media/view/media_view_overlay_widget.cpp:6468`)
- [x] Have music paused while a video plays (M3, `media/view/media_view_overlay_widget.cpp:6491`)
- [x] Keep the display awake while a video plays (M3, `media/view/media_view_overlay_widget.cpp:5616`)

## Small window

- [ ] Watch a video in a small window over other windows, by a button of the player (M3, `media/view/media_view_playback_controls.cpp:90`)
- [ ] Close the small video window (M3, `media/view/media_view_pip.cpp:1148`)
- [ ] Return from the small window to the viewer with a button or a double click (M3, `media/view/media_view_pip.cpp:1149`)
- [ ] Pause or play in the small window with a click (M3, `media/view/media_view_pip.cpp:1151`)
- [ ] Seek in the small window (M3, `media/view/media_view_pip.cpp:1139`)
- [ ] Change the volume in the small window or mute it (M3, `media/view/media_view_pip.cpp:1234`)
- [ ] Move the small window by dragging, to another screen too (M3, `media/view/media_view_pip.cpp:748`)
- [ ] Resize the small window by its edges, keeping proportions (M3, `media/view/media_view_pip.cpp:794`)
- [ ] Have the small window snap to the edges of the screen and open again where it was left (M3, `media/view/media_view_pip.cpp:802`)

## Adverts

- [ ] See an advert over a video while it plays (M3, `data/components/sponsored_messages.cpp:362`)
- [ ] Open the link of an ad over a video (M3, `media/view/media_view_playback_sponsored.cpp:484`)
- [ ] Open the menu of an ad over a video (M3, `media/view/media_view_playback_sponsored.cpp:539`)
- [ ] Close an ad over a video after its wait; before that see an offer of Premium (M3, `media/view/media_view_playback_sponsored.cpp:121`)
- [ ] Open the link of a sponsored message from the viewer (M3, `media/view/media_view_overlay_widget.cpp:9106`)
- [ ] Open the menu of a sponsored message in the viewer (M3, `media/view/media_view_overlay_widget.cpp:2295`)
