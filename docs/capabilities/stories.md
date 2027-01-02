# stories

Watching stories.

- Milestone M5, 86 abilities, about 20,000 lines in the original
- Needs [viewer](viewer.md), [compose](compose.md), [reactions](reactions.md)
- Most of it in the original: `dialogs/ui/dialogs_stories_list.cpp`, `media/stories/media_stories_controller.cpp`, `media/stories/media_stories_reactions.cpp`, `data/data_stories.cpp`, `data/data_story.cpp`

## Strip and rings

- [ ] See a ring around people with unseen stories: chats, contacts, members, profiles (M5, `dialogs/dialogs_row.cpp:519`)
- [ ] Open the stories of a person by a click on the ringed picture in the list of chats (M5, `dialogs/dialogs_inner_widget.cpp:6586`)
- [ ] Open the stories of a member from the list of members (M5, `boxes/peers/edit_participants_box.cpp:1940`)
- [ ] Open the stories of a person or chat from the picture on its page (M5, `info/info_top_bar.cpp:584`)
- [ ] Open hidden stories by a click on the picture of the archive, which counts the unread ones (M5, `dialogs/dialogs_widget.cpp:1070`)
- [ ] Open the stories of a person from the strip above the chats (M5, `dialogs/dialogs_widget.cpp:1725`)
- [ ] Open out or fold the strip of stories; folded it shows how many people have stories (M5, `dialogs/ui/dialogs_stories_list.cpp:1243`)
- [ ] Scroll the strip of stories with the wheel or by dragging, more people load at the end (M5, `dialogs/ui/dialogs_stories_list.cpp:1228`)
- [ ] See a hint over the strip that there are new stories (M5, `dialogs/ui/dialogs_stories_list.cpp:1434`)
- [ ] Open the menu of a person in the strip with a right click (M5, `dialogs/dialogs_widget.cpp:1739`)
- [ ] Open the chat of a person from the menu in the strip (M5, `dialogs/ui/dialogs_stories_content.cpp:362`)
- [ ] Open the profile of a person from the menu in the strip (M5, `dialogs/ui/dialogs_stories_content.cpp:370`)
- [ ] Hide the stories of a person from the strip into the archive, with undo (M5, `dialogs/ui/dialogs_stories_content.cpp:408`)
- [ ] Bring hidden stories of a person back to the strip, with undo (M5, `dialogs/ui/dialogs_stories_content.cpp:413`)

## Move through stories

- [ ] Go to the next or last story of a person with a click on the side or the arrow keys (M5, `media/stories/media_stories_controller.cpp:1418`)
- [ ] Go to the stories of the next or last person, whose stories show at the sides (M5, `media/stories/media_stories_controller.cpp:1493`)
- [ ] See bars for how many stories a person has and how far this one is (M5, `media/stories/media_stories_slider.cpp:34`)
- [ ] Pause a story while it is pressed (M5, `media/stories/media_stories_controller.cpp:1528`)
- [ ] Pause or play a story with a button or Space (M5, `media/stories/media_stories_header.cpp:579`)
- [ ] Have a story paused while its window is inactive, a menu or box is open or a reply is written (M5, `media/stories/media_stories_controller.cpp:352`)
- [ ] Mute a story with a button, or see that its video has no sound (M5, `media/stories/media_stories_header.cpp:885`)
- [ ] Change the volume of a story with a slider (M5, `media/stories/media_stories_header.cpp:876`)
- [ ] Watch a story full screen with a double click (M5, `media/view/media_view_overlay_widget.cpp:8620`)
- [ ] Keep the display awake while a story plays (M5, `media/stories/media_stories_controller.cpp:2018`)
- [ ] Tell the server that a story was seen, once enough of it was watched (M5, `media/stories/media_stories_controller.cpp:1402`)
- [ ] See that a story needs a newer version, and update from there (M5, `media/stories/media_stories_controller.cpp:255`)

## A story and what is on it

- [ ] See when a story was posted and that it was edited (M5, `media/stories/media_stories_header.cpp:208`)
- [ ] Open a short page of the author of a story (M5, `media/stories/media_stories_header.cpp:347`)
- [ ] Open the author of a reposted story, or who posted it in a group (M5, `media/stories/media_stories_header.cpp:417`)
- [ ] Open the original of a reposted story, or see that it has expired (M5, `media/stories/media_stories_repost_view.cpp:183`)
- [ ] See the number of the story and the total (M5, `media/stories/media_stories_header.cpp:428`)
- [ ] See by a badge that a story is for contacts, close friends or chosen people (M5, `data/data_story.cpp:467`)
- [ ] Read the full caption of a story with Show more, close it with a click or Esc (M5, `media/stories/media_stories_controller.cpp:690`)
- [ ] Open the map of a place shown on a story (M5, `data/data_story.cpp:713`)
- [ ] Send the reaction placed on a story by tapping it, and see its count (M5, `data/data_story.cpp:717`)
- [ ] Open the channel post shown on a story (M5, `data/data_story.cpp:721`)
- [ ] Open a link placed on a story (M5, `data/data_story.cpp:725`)
- [ ] See the weather placed on a story, a click switches Celsius and Fahrenheit (M5, `media/stories/media_stories_controller.cpp:1374`)
- [ ] See the music of a story and open its menu (M5, `data/data_story.cpp:389`)

## Reactions and replies

- [ ] Like a story, or take the like back, also under a channel story (M5, `media/stories/media_stories_controller.cpp:663`)
- [ ] React to a story with a chosen reaction from the like button (M5, `media/stories/media_stories_controller.cpp:672`)
- [ ] React to a story from its context menu (M5, `media/stories/media_stories_controller.cpp:1931`)
- [ ] Send a reaction as a private message to the author, from the row over the reply field (M5, `media/stories/media_stories_reply.cpp:230`)
- [ ] Answer a story with text in a private message (M5, `media/stories/media_stories_reply.cpp:251`)
- [ ] Comment on a story of a group; slow mode tells how long to wait (M5, `media/stories/media_stories_reply.cpp:106`)
- [ ] Start a reply to a story just by typing (M5, `media/view/media_view_overlay_widget.cpp:7967`)
- [ ] Answer a story with a voice or round video message (M5, `media/stories/media_stories_reply.cpp:347`)
- [ ] Answer a story with a sticker or GIF (M5, `media/stories/media_stories_reply.cpp:386`)
- [ ] Attach photos or files to a reply to a story (M5, `media/stories/media_stories_reply.cpp:602`)
- [ ] Drop or paste files into a reply to a story (M5, `media/stories/media_stories_reply.cpp:824`)
- [ ] Answer a story with a result of an inline bot (M5, `media/stories/media_stories_reply.cpp:465`)
- [ ] Send a reply to a story without sound (M5, `media/stories/media_stories_reply.cpp:617`)
- [ ] Send a reply to a story with an effect (M5, `media/stories/media_stories_reply.cpp:631`)
- [ ] See the price of a reply in Stars and confirm paying it (M5, `media/stories/media_stories_reply.cpp:331`)
- [ ] See that a reply to a story was sent, and open the chat from there (M5, `media/stories/media_stories_reply.cpp:513`)
- [ ] See that a story cannot be answered, or only by Premium users (M5, `media/stories/media_stories_reply.cpp:171`)

## Views

- [ ] See how many people saw an own story, how many reacted, and small pictures of the last ones (M5, `media/stories/media_stories_recent_views.cpp:436`)
- [ ] List who saw an own story, with photo, time and reaction; more load by scrolling (M5, `media/stories/media_stories_recent_views.cpp:269`)
- [ ] See in the list of viewers who forwarded an own story and where (M5, `media/stories/media_stories_recent_views.cpp:527`)
- [ ] See who reposted an own story, and if the repost was edited or has a comment (M5, `media/stories/media_stories_recent_views.cpp:529`)
- [ ] Open a short page of a viewer from the list (M5, `media/stories/media_stories_recent_views.cpp:546`)
- [ ] See the views and likes of a channel story under it (M5, `media/stories/media_stories_recent_views.cpp:232`)
- [ ] List who reacted to and shared a channel story (M5, `media/stories/media_stories_recent_views.cpp:434`)

## Share, save, report

- [ ] Share a public, not protected story to chats, with a button or from the menu (M5, `media/stories/media_stories_controller.cpp:1850`)
- [ ] Add a comment when sharing a story (M5, `media/stories/media_stories_share.cpp:140`)
- [ ] Share a story without sound or at a chosen time (M5, `media/stories/media_stories_share.cpp:157`)
- [ ] Share a live story as a link (M5, `media/stories/media_stories_share.cpp:127`)
- [ ] Copy the link of a public story, from the share box or its menu (M5, `media/stories/media_stories_share.cpp:60`)
- [ ] Save someone's story to a file with Premium; without it see an offer, protected ones refuse (M5, `data/data_story.cpp:505`)
- [ ] Report a story with a reason, from the story or the page of its author (M5, `media/stories/media_stories_controller.cpp:1884`)
- [ ] Copy the link of a story (M5, `apiwrap.cpp:1021`)

## Stealth mode

- [ ] Turn on stealth mode: hides own views of the last 5 and the next 25 minutes, needs Premium (M5, `media/stories/media_stories_stealth.cpp:221`)
- [ ] Open stealth mode from the menu of a story (M5, `media/stories/media_stories_controller.cpp:1927`)
- [ ] Open unseen stories of a person in stealth mode, from the strip or menus of the person (M5, `media/stories/media_stories_stealth.cpp:391`)
- [ ] Open a story in stealth mode from the page of its author (M5, `info/media/info_media_list_widget.cpp:1768`)
- [ ] See in the reply field how long stealth mode still lasts (M5, `media/stories/media_stories_reply.cpp:102`)
- [ ] See when stealth mode can be used again after a pause (M5, `media/stories/media_stories_stealth.cpp:230`)

## Stories in messages

- [ ] See a story sent as a message and open it, or see that it expired or is not supported (M5, `history/history_item_components.cpp:319`)
- [ ] See in a chat that someone mentioned you in a story, with its picture, and open it (M5, `history/history_item.cpp:9050`)
- [ ] See which story a message answers and open it (M5, `history/view/history_view_reply.cpp:676`)
- [ ] View a story from its link preview (M5, `history/view/media/history_view_web_page.cpp:176`)
- [ ] View an album of stories from its link preview (M5, `history/view/media/history_view_web_page.cpp:210`)
- [ ] See as which account a story link opens and that its author will know, before viewing (M5, `media/stories/media_stories_link.cpp:48`)

## Music of a story

- [ ] Copy the title of the music of a story from its menu (M5, `media/stories/media_stories_music.cpp:116`)
- [ ] Add the music of a story to Saved Messages (M5, `media/stories/media_stories_music.cpp:149`)
- [ ] Add the music of a story to your own profile (M5, `media/stories/media_stories_music.cpp:163`)
