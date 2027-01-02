# broadcast

Live streams.

- Milestone M5, 54 abilities, about 11,000 lines in the original
- Needs [group-calls](group-calls.md), [stories](stories.md), [stars](stars.md)
- Most of it in the original: `calls/group/calls_group_messages.cpp`, `calls/group/calls_group_panel.cpp`, `ui/effects/round_checkbox.cpp`, `calls/group/calls_group_messages_ui.cpp`, `history/view/controls/history_view_compose_controls.cpp`

## Starting and joining

- [ ] Start a live stream from the menu, top bar or profile of a channel, after a question, as an admin (M5, `window/window_peer_menu.cpp:4356`)
- [ ] Choose as whom to start a live stream (M5, `calls/group/calls_choose_join_as.cpp:195`)
- [ ] Schedule a live stream of a channel up to 7 days ahead; subscribers are told (M5, `calls/group/calls_choose_join_as.cpp:156`)
- [ ] Cancel a scheduled live stream (M5, `calls/group/calls_group_menu.cpp:574`)
- [ ] Share the link of a scheduled live stream of a public channel with the button in its window (M5, `calls/group/calls_group_panel.cpp:698`)
- [ ] Join a live stream from the menu, top bar or profile of a channel (M5, `info/profile/info_profile_top_bar.cpp:1448`)
- [ ] Join a live stream from its link preview (M5, `history/view/media/history_view_web_page.cpp:196`)

## Streaming with another app

- [ ] Set up a stream with another app from the menu of a channel or group, for admins (M5, `window/window_peer_menu.cpp:4368`)
- [ ] Start the stream once the other app is set up (M5, `calls/group/calls_group_rtmp.cpp:84`)
- [ ] See and copy the server address for a streaming app (M5, `calls/group/calls_group_rtmp.cpp:304`)
- [ ] Show the stream key after a warning, and copy it (M5, `calls/group/calls_group_rtmp.cpp:359`)
- [ ] Revoke the stream key before a stream starts, after a question (M5, `calls/group/calls_group_rtmp.cpp:94`)
- [ ] Revoke the stream key while streaming, after a question (M5, `calls/group/calls_group_settings.cpp:748`)
- [ ] See the server address and stream key during a stream, in its settings (M5, `calls/group/calls_group_settings.cpp:764`)
- [ ] See as an admin that the streaming app sends no data (M5, `calls/group/calls_group_panel.cpp:2109`)

## Watching

- [ ] Watch a live stream made with another app (M5, `calls/group/calls_group_stream_join.cpp:93`)
- [ ] Listen to a large video chat or live stream as a broadcast (M5, `calls/group/calls_group_stream_join.cpp:182`)
- [ ] See as a viewer that a live stream sends no data (M5, `calls/group/calls_group_panel.cpp:2106`)
- [ ] See the number of viewers of a live stream (M5, `calls/group/calls_group_panel.cpp:2938`)
- [ ] Switch a live stream to full screen with the main button, and leave with Escape (M5, `calls/group/calls_group_panel.cpp:582`)
- [ ] See controls hide while a live stream is in full screen (M5, `calls/group/calls_group_panel.cpp:1614`)
- [ ] Change the volume of a live stream, or mute it, in its settings (M5, `calls/group/calls_group_settings.cpp:825`)
- [ ] Open the menu of a live stream (M5, `calls/group/calls_group_panel.cpp:796`)
- [ ] Share the link of a public channel's live stream from the list of participants (M5, `calls/group/calls_group_panel.cpp:1078`)
- [ ] Leave a live stream after a question (M5, `calls/group/calls_group_menu.cpp:400`)
- [ ] End a live stream for everyone from the menu, settings or while leaving, for admins (M5, `calls/group/calls_group_menu.cpp:577`)

## Live stories

- [ ] Watch a live story (M5, `media/view/media_view_video_stream.cpp:314`)
- [ ] Change the volume of a live story (M5, `media/view/media_view_video_stream.cpp:392`)
- [ ] Show or hide the comments of a live story (M5, `media/view/media_view_video_stream.cpp:271`)
- [ ] See a dot when hidden comments have new ones (M5, `history/view/controls/history_view_compose_controls.cpp:1932`)
- [ ] Write a comment to a live story (M5, `media/stories/media_stories_reply.cpp:96`)
- [ ] See that comments of a live story are turned off (M5, `media/stories/media_stories_reply.cpp:902`)
- [ ] Choose as whom to comment on a live story, for example as a channel (M5, `media/stories/media_stories_reply.cpp:117`)
- [ ] See which comments come from an admin (M5, `calls/group/calls_group_messages_ui.cpp:422`)
- [ ] Delete comments of a live story: your own, or any for admins (M5, `media/view/media_view_video_stream.cpp:388`)
- [ ] See a LIVE badge on the picture of someone who streams (M5, `ui/effects/round_checkbox.cpp:563`)
- [ ] See in the viewer that a story is live and how many people watch (M5, `media/stories/media_stories_header.cpp:560`)
- [ ] See that a live story from a link has ended (M5, `window/window_session_controller.cpp:4358`)
- [ ] See the mark of the host in the messages of a live story (M5, `calls/group/calls_group_messages_ui.cpp:413`)
- [ ] See paid messages pinned above the chat of a live story, and jump to the message (M5, `calls/group/calls_group_messages_ui.cpp:1549`)
- [ ] Highlight and pin a message in a live story with a chosen number of Stars (M5, `calls/group/calls_group_stars_box.cpp:47`)
- [ ] See how long, how many characters and emoji a live message gets for its Stars (M5, `calls/group/ui/calls_group_stars_coloring.cpp:87`)
- [ ] React to a live story with Stars, but not to the own one (M5, `payments/ui/payments_reaction_box.cpp:573`)
- [ ] See as host that viewers can send Stars (M5, `payments/ui/payments_reaction_box.cpp:586`)

## Stars in a live story

- [ ] Choose the number of Stars to attach to a comment (M5, `media/stories/media_stories_reply.cpp:620`)
- [ ] Change the Stars of a comment from the menu of Send (M5, `menu/menu_send.cpp:697`)
- [ ] Remove the added Stars from a comment, down to the lowest price (M5, `menu/menu_send.cpp:714`)
- [ ] Be asked for more Stars when a comment is too long for the amount (M5, `history/view/controls/history_view_compose_controls.cpp:2321`)
- [ ] Send one Star with a click on the button that shows the total (M5, `history/view/controls/history_view_compose_controls.cpp:1975`)
- [ ] Choose how many Stars to send, by a right click on the button (M5, `history/view/controls/history_view_compose_controls.cpp:1978`)
- [ ] See who gave the most Stars to a live story (M5, `media/stories/media_stories_reply.cpp:996`)
- [ ] Send a Star reaction in a live story (M5, `calls/group/calls_group_messages.cpp:523`)
- [ ] Cancel a just sent Star reaction in a live story (M5, `calls/group/calls_group_messages.cpp:536`)
- [ ] Open the profile of a top sender in a live story (M5, `calls/group/calls_group_stars_box.cpp:76`)
