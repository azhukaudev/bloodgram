# player

Music and voice player.

- Milestone M3, 47 abilities, about 14,000 lines in the original
- Needs [media](media.md), [transfer](transfer.md)
- Most of it in the original: `media/audio/media_audio.cpp`, `media/player/media_player_instance.cpp`, `media/player/media_player_float.cpp`, `media/player/media_player_widget.cpp`, `media/player/media_player_dropdown.cpp`

## Player bar

- [x] Pause, play or cancel loading in the player bar (M3, `media/player/media_player_widget.cpp:122`)
- [x] Seek in the player bar (M3, `media/player/media_player_widget.cpp:108`)
- [x] Play the last track (M3, `media/player/media_player_widget.cpp:802`)
- [x] Play the next track (M3, `media/player/media_player_widget.cpp:808`)
- [x] See an audio file as performer and title, or its file name (M3, `ui/text/format_song_name.cpp:41`)
- [x] See who sent a voice message and when in the player bar (M3, `ui/text/format_song_document_name.cpp:63`)
- [x] Go to the message of a playing song or voice message by its name in the bar (M3, `media/player/media_player_widget.cpp:532`)
- [ ] Open the list of tracks of the chat by pointing at the name of a song, and play from it (M3, `media/player/media_player_widget.cpp:557`)
- [x] Mute music with a click on the volume button (M3, `media/player/media_player_widget.cpp:127`)
- [x] Change the volume with a slider under the button or with the wheel (M3, `media/player/media_player_widget.cpp:199`)
- [ ] Switch repeat between off, one track and all (M3, `media/player/media_player_widget.cpp:145`)
- [ ] Play the list in reverse order (M3, `media/player/media_player_dropdown.cpp:700`)
- [ ] Shuffle the list (M3, `media/player/media_player_dropdown.cpp:705`)
- [x] Close the player (M3, `media/player/media_player_widget.cpp:310`)

## Speed

- [x] Change the speed of voice messages and of audio of 20 minutes or more, without changing the pitch (M3, `media/player/media_player_widget.cpp:75`)
- [x] Pick a speed from the menu: 0.5, 1, 1.2, 1.5, 1.7 or 2 (M3, `media/player/media_player_dropdown.cpp:221`)
- [x] Set any speed with a slider (M3, `media/player/media_player_dropdown.cpp:135`)
- [x] Switch between normal and last speed with a click (M3, `media/player/media_player_dropdown.cpp:775`)
- [x] Play at double speed while the speed button is held (M3, `media/player/media_player_dropdown.cpp:843`)
- [x] Change the held speed by dragging (M3, `media/player/media_player_dropdown.cpp:902`)

## Media keys and shortcuts

- [x] Play by the media key or a shortcut (M3, `core/shortcuts.cpp:574`)
- [x] Pause by the media key or a shortcut (M3, `core/shortcuts.cpp:575`)
- [x] Play or pause by the media key or a shortcut (M3, `core/shortcuts.cpp:576`)
- [x] Stop playing by the media key or a shortcut (M3, `core/shortcuts.cpp:577`)
- [x] Go to the previous track by the media key or a shortcut (M3, `core/shortcuts.cpp:578`)
- [x] Go to the next track by the media key or a shortcut (M3, `core/shortcuts.cpp:579`)

## Playing in the chat

- [x] Play a video or music while it still loads (M3, `data/data_document.cpp:1905`)
- [x] Seek in a voice message by clicking or dragging its waveform (M3, `history/view/media/history_view_document.cpp:1644`)
- [x] See which voice messages were not listened to yet (M3, `history/view/media/history_view_document.cpp:1291`)
- [x] Play a voice message that vanishes after listening (M3, `history/view/media/history_view_document.cpp:585`)
- [x] See the list scroll to the next voice message when it starts to play (M3, `history/history_widget.cpp:1002`)
- [ ] See the waveform of a voice message whose sender sent none: it is counted from the file. Until then it is a dotted line (M3, `storage/localstorage.cpp:917`)
- [x] Save a song for good with the corner button while it streams (M3, `history/view/media/history_view_document.cpp:1544`)
- [ ] Jump to a time in a video or track by clicking the time in its caption (M3, `core/local_url_handlers.cpp:2007`)
- [x] Have music stand still while a voice or round video plays, and go on after it (M3, `media/audio/media_audio.cpp:815`)
- [ ] Have media turned down while a notification sounds (M3, `media/audio/media_audio.cpp:544`)
- [x] Keep the computer awake while something plays (M3, `media/player/media_player_instance.cpp:735`)
- [x] Have listening to music reported to the server (M3, `media/player/media_player_listen_tracker.cpp:72`)

## Round video messages

- [ ] See a video message grow while it plays (M3, `history/view/media/history_view_video_message_layout.cpp:152`)
- [x] Pause or go on with a playing video message with a click (M3, `history/view/media/history_view_gif.cpp:1833`)
- [x] Seek in a video message by dragging the ring around it (M3, `history/view/media/history_view_gif.cpp:1817`)
- [ ] Watch a round video in a floating circle when its message is off screen (M3, `media/player/media_player_float.cpp:230`)
- [ ] Pause a round video by clicking the floating circle (M3, `media/player/media_player_float.cpp:255`)
- [ ] Stop a round video by dragging the circle out (M3, `media/player/media_player_float.cpp:258`)
- [ ] Go to the message of a round video with a double click on the circle (M3, `media/player/media_player_float.cpp:273`)

## Music on a profile

- [ ] Add a song to the own profile from the menu of a message (M3, `history/view/media/history_view_save_document_action.cpp:80`)
- [ ] Remove a song from the own profile, after a question (M3, `boxes/delete_messages_box.cpp:181`)
