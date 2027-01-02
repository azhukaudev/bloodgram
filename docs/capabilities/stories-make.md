# stories-make

Posting and managing stories.

- Milestone M5, 98 abilities, about 30,000 lines in the original
- Needs [editor](editor.md), [emoji](emoji.md), [stories](stories.md), [voice](voice.md)
- Most of it in the original: `media/stories/media_stories_post.cpp`, `data/data_stories.cpp`, `api/api_stories.cpp`, `editor/editor_paint.cpp`, `info/media/info_media_list_widget.cpp`

## Start a story

- [ ] Add a story with the button above the chats (M5, `dialogs/dialogs_widget.cpp:1782`)
- [ ] Hide the button Add Story above the chats, and bring it back from the menu of own picture (M5, `dialogs/dialogs_widget.cpp:1792`)
- [ ] Add a story from the badge on own picture in the strip, or by a click on it when there is none (M5, `dialogs/dialogs_widget.cpp:1733`)
- [ ] Add a story from your own profile (M5, `info/profile/info_profile_top_bar_my_profile.cpp:51`)
- [ ] Post a story as a channel or group from its profile (M5, `info/profile/info_profile_top_bar.cpp:1297`)
- [ ] Hide the story button of a profile and bring it back (M5, `info/profile/info_profile_top_bar.cpp:1317`)
- [ ] Add a story from the page of posted stories (M5, `info/stories/info_stories_widget.cpp:303`)
- [ ] Post a story as yourself or a channel from the menu of the chat or of the strip (M5, `window/window_peer_menu.cpp:684`)
- [ ] Choose a photo or video for a new story from a file; a link tg://video offers only videos (M5, `media/stories/media_stories_post.cpp:1282`)
- [ ] Drop one photo, video or message on Add Story or the strip to make a story (M5, `dialogs/dialogs_widget.cpp:4033`)
- [ ] Drop a photo or video on the story button of a profile (M5, `info/profile/info_profile_top_bar.cpp:1018`)
- [ ] Repost a message of a channel to an own story from the share box (M5, `boxes/share_box.cpp:1671`)
- [ ] Repost a story of someone else as an own one, when it allows that (M5, `media/view/media_view_overlay_widget.cpp:2533`)
- [ ] Make a story with media given by a web app, or see that it could not start (M5, `media/stories/media_stories_post.cpp:1401`)
- [ ] See why a story cannot be posted: Premium needed, limit, a live story runs (M5, `api/api_stories.cpp:108`)
- [ ] See the limit of stories by day, week or month and raise it with Premium (M5, `boxes/premium_story_limits_box.cpp:43`)
- [ ] See how many boosts a channel or group needs for stories and open its boosts (M5, `boxes/story_privacy_box.cpp:192`)

## Drafts and leaving

- [ ] Be asked before leaving a changed story: save as draft, discard or go on (M5, `media/stories/media_stories_post.cpp:154`)
- [ ] Keep up to 50 drafts of stories for 7 days, see when saving failed (M5, `data/data_story_drafts.cpp:27`)
- [ ] List drafts of stories from the menu of own picture or of Saved Messages (M5, `dialogs/ui/dialogs_stories_content.cpp:341`)
- [ ] Choose between saved drafts and a new story when starting one (M5, `media/stories/media_stories_post.cpp:1366`)
- [ ] Open a draft and go on with it, or see that its media is lost (M5, `boxes/story_drafts_box.cpp:210`)
- [ ] Delete a draft of a story after a question (M5, `boxes/story_drafts_box.cpp:181`)
- [ ] Save the story being made to a picture or video file, with a button or Cmd+S (M5, `editor/photo_editor_controls.cpp:1239`)

## Canvas

- [ ] Move the photo of a story on the canvas by dragging (M5, `editor/photo_editor_content.cpp:705`)
- [ ] Zoom the photo of a story with Cmd and the wheel, or by pinching (M5, `editor/photo_editor_content.cpp:731`)
- [ ] Enhance the photo of a story with the wheel and see how strongly (M5, `editor/editor_keys_legend.cpp:120`)
- [ ] Add a photo or video on top of a story from the panel of stickers (M5, `editor/controllers/stickers_panel_controller.cpp:220`)
- [ ] Add a GIF to a story from the panel (M5, `editor/controllers/stickers_panel_controller.cpp:162`)
- [ ] Drop messages onto a story: as cards or links, or only their media; protected ones are refused (M5, `editor/editor_paint.cpp:868`)
- [ ] Switch a message on a story between day and night look (M5, `editor/scene/scene_item_message.cpp:464`)
- [ ] Add a reaction people can tap to a story (M5, `editor/controllers/stickers_panel_controller.cpp:244`)
- [ ] Choose another reaction for the bubble with a click on it (M5, `editor/scene/scene_item_reaction.cpp:257`)
- [ ] Flip the bubble of a reaction (M5, `editor/scene/scene_item_reaction.cpp:267`)
- [ ] Make the bubble of a reaction dark or light (M5, `editor/scene/scene_item_reaction.cpp:283`)

## Links, places, weather

- [ ] Add a link to a story from the panel or by pasting, needs Premium (M5, `editor/controllers/stickers_panel_controller.cpp:232`)
- [ ] Type the address of a link and give it its own text (M5, `editor/editor_link_box.cpp:733`)
- [ ] Show a link in a story with or without a preview (M5, `editor/editor_link_box.cpp:788`)
- [ ] Put the link preview above or below the text (M5, `editor/editor_link_box.cpp:773`)
- [ ] Make the picture of a link preview larger or smaller (M5, `editor/editor_link_box.cpp:781`)
- [ ] Switch the preview of a link between day and night look (M5, `editor/editor_link_box.cpp:373`)
- [ ] Edit a link on a story from its menu or with a double click (M5, `editor/scene/scene_item_link.cpp:172`)
- [ ] Choose the look of a link: framed, half transparent or opaque, by clicks or menu (M5, `editor/scene/scene_item_link.cpp:131`)
- [ ] Add a place chosen on a map to a story (M5, `editor/controllers/stickers_panel_controller.cpp:248`)
- [ ] Choose the look of a place: plain, framed, half transparent or opaque, by clicks or menu (M5, `editor/scene/scene_item_location.cpp:151`)
- [ ] Change a place on a story from its menu or with a double click (M5, `editor/scene/scene_item_location.cpp:203`)
- [ ] Add the weather of the added place or of the own location to a story (M5, `editor/controllers/stickers_panel_controller.cpp:252`)
- [ ] Change the colour of the weather with a click; it shows Celsius or Fahrenheit as last chosen (M5, `editor/scene/scene_item_weather.cpp:177`)

## Sound and video

- [ ] Add music from a file to a story (M5, `editor/controllers/stickers_panel_controller.cpp:224`)
- [ ] Choose which part of the music is used on its waveform (M5, `editor/audio_track_timeline.cpp:34`)
- [ ] Select the music of a story by its disc (M5, `editor/photo_editor_content.cpp:188`)
- [ ] Change the volume of the music from the menu of its disc or timeline (M5, `editor/editor_audio_disc_button.cpp:40`)
- [ ] Remove the music of a story from its menu, with a button or Delete (M5, `editor/editor_audio_menu.cpp:37`)
- [ ] Change the volume of a video on a story, also of a video message (M5, `editor/scene/scene_item_video.cpp:186`)
- [ ] Trim a video placed on a story (M5, `editor/video_item_timeline.cpp:61`)
- [ ] Trim video and music of a story to the shorter one (M5, `editor/photo_editor_controls.cpp:503`)
- [ ] Lock or unlock the background video of a story, so that it can be moved (M5, `editor/editor_paint.cpp:1354`)
- [ ] Record a round video onto a story, from the button by the caption (M5, `editor/editor_caption_bar.cpp:224`)
- [ ] Stop recording a round video and keep it, seeing how long it lasts (M5, `editor/editor_caption_bar.cpp:247`)
- [ ] Cancel recording a round video with a button or Esc (M5, `editor/editor_caption_bar.cpp:240`)

## Caption, viewers, posting

- [ ] Write a caption for a story, with emoji suggestions; Enter goes on to posting (M5, `editor/editor_caption_bar.cpp:189`)
- [ ] See how many characters are over the limit of a story caption (M5, `editor/editor_caption_bar.cpp:305`)
- [ ] See that links, formatting and custom emoji in a caption need Premium (M5, `boxes/send_story_box.cpp:731`)
- [ ] Choose how long a story is visible: 6, 12, 24 or 48 hours; all but 24 need Premium (M5, `editor/editor_caption_bar.cpp:422`)
- [ ] Open the settings of a new story and post it (M5, `boxes/send_story_box.cpp:818`)
- [ ] Choose to post a story as oneself, a channel or a group with the right to (M5, `boxes/send_story_box.cpp:340`)
- [ ] Let everyone see a story, except chosen people (M5, `boxes/send_story_box.cpp:434`)
- [ ] Let only contacts see a story, except chosen people (M5, `boxes/send_story_box.cpp:453`)
- [ ] Let only close friends see a story (M5, `boxes/send_story_box.cpp:472`)
- [ ] Edit the list of close friends (M5, `boxes/send_story_box.cpp:480`)
- [ ] Let only chosen people see a story (M5, `boxes/send_story_box.cpp:488`)
- [ ] Choose people who never see own stories (M5, `boxes/send_story_box.cpp:513`)
- [ ] Put a new story into albums, or into a new one (M5, `boxes/send_story_box.cpp:581`)
- [ ] Allow or forbid screenshots and forwards of a story (M5, `boxes/send_story_box.cpp:618`)
- [ ] Keep a story on the page of the profile, group or channel after it ends (M5, `boxes/send_story_box.cpp:628`)
- [ ] Stop a story that is being posted, by the cross in the strip or the menu, after a question (M5, `dialogs/dialogs_widget.cpp:1744`)
- [ ] Try again to post a failed story, or remove it (M5, `dialogs/ui/dialogs_stories_content.cpp:327`)
- [ ] Be asked before quitting while a story is posted (M5, `api/api_stories.cpp:641`)
- [ ] See that a story was posted or changed (M5, `media/stories/media_stories_post.cpp:2085`)

## Posted stories

- [ ] Open own posted stories (M5, `dialogs/ui/dialogs_stories_content.cpp:350`)
- [ ] Open the archive of own stories, from own picture or the page of posted stories (M5, `dialogs/ui/dialogs_stories_content.cpp:345`)
- [ ] Open the story archive of a channel you may edit (M5, `window/window_peer_menu.cpp:706`)
- [ ] Edit a story: caption, media and objects, still movable when made here; channels need the right (M5, `media/view/media_view_overlay_widget.cpp:2507`)
- [ ] Change who can see a posted story (M5, `media/view/media_view_overlay_widget.cpp:2521`)
- [ ] Post a story from the archive to the profile, or move it back, with a question and undo (M5, `info/media/info_media_list_widget.cpp:1713`)
- [ ] Post a story to the profile or archive it from its menu in the viewer (M5, `media/view/media_view_overlay_widget.cpp:2350`)
- [ ] Post several selected stories to the profile or archive them (M5, `info/media/info_media_list_widget.cpp:1660`)
- [ ] Pin up to three stories to the top of a page, see their mark in the grid, unpin them (M5, `info/media/info_media_list_widget.cpp:1728`)
- [ ] Pin or unpin several selected stories (M5, `info/media/info_media_list_widget.cpp:1673`)
- [ ] Delete own stories after a question, one or several; those of a channel need the right (M5, `media/stories/media_stories_controller.cpp:1877`)

## Albums

- [ ] Create an album of stories, or see that the limit of albums is reached (M5, `info/stories/info_stories_inner_widget.cpp:856`)
- [ ] Open an album of stories (M5, `info/stories/info_stories_inner_widget.cpp:863`)
- [ ] Add stories to an album or take them out, with undo (M5, `info/stories/info_stories_inner_widget.cpp:919`)
- [ ] Change the order of stories in an album (M5, `data/data_stories.cpp:2096`)
- [ ] Share the link of a story album (M5, `info/stories/info_stories_inner_widget.cpp:924`)
- [ ] Rename a story album (M5, `info/stories/info_stories_inner_widget.cpp:929`)
- [ ] Change the order of albums by dragging, and end that mode (M5, `info/stories/info_stories_inner_widget.cpp:933`)
- [ ] Delete a story album (M5, `info/stories/info_stories_inner_widget.cpp:938`)
