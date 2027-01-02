# polls

Polls, quizzes, checklists.

- Milestone M5, 114 abilities, about 25,000 lines in the original
- Needs [send-files](send-files.md), [message-menu](message-menu.md)
- Most of it in the original: `history/view/media/history_view_poll.cpp`, `boxes/create_poll_box.cpp`, `boxes/edit_todo_list_box.cpp`, `poll/poll_media_upload.cpp`, `info/polls/info_polls_list_widget.cpp`

## Making a poll

- [ ] Create a poll from the attachment menu, or the menu of a chat, topic or scheduled messages (M5, `inline_bots/bot_attach_web_view.cpp:3203`)
- [ ] Create a poll in groups, channels, bots and Saved Messages, not in a channel's direct messages (M5, `data/data_peer.cpp:703`)
- [ ] Write the question of a poll, up to 255 characters, with emoji (M5, `boxes/create_poll_box.cpp:1362`)
- [ ] Add a description to a poll (M5, `boxes/create_poll_box.cpp:1445`)
- [ ] Add answers of up to 100 characters each, and see how many more fit; the server sets the number (M5, `boxes/create_poll_box.cpp:611`)
- [ ] Paste a list of lines to fill several answers of a poll at once (M5, `boxes/create_poll_box.cpp:1079`)
- [ ] Drag answers of a new poll to another place (M5, `boxes/create_poll_box.cpp:1199`)
- [ ] Move between answers with Tab, and from an empty one to the previous with Backspace (M5, `boxes/create_poll_box.cpp:1098`)
- [ ] Attach a photo or video to an answer, the description or the explanation of a quiz (M5, `boxes/create_poll_box.cpp:2657`)
- [ ] Attach a file to the description of a poll or the explanation of a quiz (M5, `boxes/create_poll_box.cpp:2662`)
- [ ] Attach a location to a part of a poll (M5, `boxes/create_poll_box.cpp:2677`)
- [ ] Attach a sticker to an answer of a poll (M5, `boxes/create_poll_box.cpp:2684`)
- [ ] Attach a link to a part of a poll (M5, `boxes/create_poll_box.cpp:2689`)
- [ ] Drop a photo, video or file onto a part of a new poll (M5, `boxes/create_poll_box.cpp:2266`)
- [ ] Paste a photo, video or file into a field of a poll (M5, `poll/poll_media_upload.cpp:1042`)
- [ ] Replace the photo, file, sticker or place attached to a new poll (M5, `history/view/media/menu/history_view_poll_menu.cpp:396`)
- [ ] Crop and draw on a photo attached to a new poll (M5, `boxes/create_poll_box.cpp:2644`)
- [ ] Remove attached media from a new poll, which also stops its upload (M5, `boxes/create_poll_box.cpp:2694`)
- [ ] See the upload of media of a poll, before whose end the poll cannot be sent (M5, `poll/poll_media_upload.cpp:374`)
- [ ] See that media of a poll failed to upload (M5, `poll/poll_media_upload.cpp:500`)
- [ ] Create and send a poll (M5, `boxes/create_poll_box.cpp:3394`)
- [ ] Send a poll silently or at a chosen time from the menu of the button (M5, `boxes/create_poll_box.cpp:3403`)

## Settings of a new poll

- [ ] Show who voted for what in a poll (M5, `boxes/create_poll_box.cpp:2787`)
- [ ] Allow several answers in a poll (M5, `boxes/create_poll_box.cpp:2799`)
- [ ] Allow voters to add answers to a poll (M5, `boxes/create_poll_box.cpp:2811`)
- [ ] Allow voters to change their vote in a poll (M5, `boxes/create_poll_box.cpp:2823`)
- [ ] Show the answers of a poll in another order to each voter (M5, `boxes/create_poll_box.cpp:2834`)
- [ ] Make a poll a quiz with a right answer (M5, `boxes/create_poll_box.cpp:2844`)
- [ ] Mark several right answers in a quiz (M5, `boxes/create_poll_box.cpp:2849`)
- [ ] Write an explanation of up to 200 characters that is shown after a wrong answer in a quiz (M5, `boxes/create_poll_box.cpp:1504`)
- [ ] Restrict a poll to subscribers who joined more than a day ago (channels) (M5, `boxes/create_poll_box.cpp:2866`)
- [ ] Restrict a poll to people from chosen countries, up to a number set by the server (channels) (M5, `boxes/create_poll_box.cpp:2878`)
- [ ] Let a poll close after 1, 3, 8, 24 or 72 hours, or at an own date and time within a year (M5, `boxes/create_poll_box.cpp:2951`)
- [ ] Hide the results of a poll until it closes (M5, `boxes/create_poll_box.cpp:3059`)

## Voting

- [x] Vote in a poll with one answer by clicking it (M5, `history/view/media/history_view_poll.cpp:3234`)
- [x] Mark several answers in a poll that allows this and send them with a button (M5, `history/view/media/history_view_poll.cpp:3218`)
- [x] Answer a quiz and see which answers are right (M5, `data/data_poll.cpp:375`)
- [ ] See fireworks for a right answer in a quiz (M5, `ui/effects/fireworks_animation.cpp:37`)
- [x] See answers in a different order than others when they are shuffled (M5, `data/data_poll.cpp:379`)
- [x] See why one cannot vote: only subscribers, joined too recently, only some countries (M5, `history/view/media/history_view_poll.cpp:3220`)
- [x] Take back a vote from the menu of a poll or its option, when the poll allows that (M5, `history/view/history_view_context_menu.cpp:2523`)
- [ ] Vote or take the vote back where media of an answer is open: in the viewer or a sticker preview (M5, `media/view/media_view_overlay_widget.cpp:2123`)
- [ ] Add an own answer right in the message of a poll that allows this (M5, `history/view/media/history_view_poll.cpp:1258`)
- [ ] Put emoji and custom emoji into a new poll option (M5, `history/view/history_view_add_poll_option.cpp:244`)
- [ ] Attach a photo, video, file, sticker or link with preview to an own answer (M5, `history/view/history_view_add_poll_option.cpp:283`)
- [ ] Drop a file on the field for a new poll option (M5, `history/view/history_view_add_poll_option.cpp:300`)
- [ ] See, replace or take off the attachment of a new poll option (M5, `history/view/history_view_add_poll_option.cpp:260`)
- [ ] See why an own answer was not added: too many, a double, or a closed poll (M5, `history/view/history_view_add_poll_option.cpp:478`)
- [ ] Leave the field for an own answer with Escape or a click outside of it (M5, `history/view/history_view_add_poll_option.cpp:189`)

## Results

- [x] See whether a poll is closed, a quiz, public or anonymous (M5, `history/view/media/history_view_poll.cpp:2562`)
- [x] See the time left until a poll closes or its results are shown (M5, `history/view/media/history_view_poll.cpp:4595`)
- [x] See how many people voted or answered (M5, `history/view/media/history_view_poll.cpp:1206`)
- [x] See the last voters of a public poll (M5, `history/view/media/history_view_poll.cpp:2580`)
- [x] See how many votes an answer has on hover, or by clicking it after voting (M5, `history/view/media/history_view_poll.cpp:2045`)
- [x] See results only after the poll closes when they are hidden, and be told so after voting (M5, `history/view/media/history_view_poll.cpp:3344`)
- [x] See the results of the own anonymous poll without voting, and go back to voting (M5, `history/view/media/history_view_poll.cpp:2175`)
- [x] Show and close the explanation of a quiz with the lamp (M5, `history/view/media/history_view_poll.cpp:3598`)
- [ ] See the photo, video, file or place attached to the question or the explanation (M5, `history/view/media/history_view_poll.cpp:2582`)
- [ ] Open the photo of an answer in a poll (M5, `history/view/media/history_view_poll.cpp:561`)
- [ ] Open the video or file of an answer in a poll (M5, `history/view/media/history_view_poll.cpp:574`)
- [ ] See the place of an answer in a poll on a map (M5, `history/view/media/history_view_poll.cpp:586`)
- [ ] Open the link of an answer after a question, where its address can be selected and copied (M5, `history/view/media/history_view_poll.cpp:605`)
- [ ] See the sticker of an answer in a poll large (M5, `history/view/media/history_view_poll.cpp:636`)
- [ ] See votes and voters of an answer whose media is open in the viewer or a sticker preview (M5, `media/view/media_view_overlay_widget.cpp:2182`)
- [ ] Open the list of who chose which answer in a poll or quiz that is not anonymous (M5, `history/view/media/history_view_poll.cpp:3328`)
- [ ] See how many people chose each answer (M5, `info/polls/info_polls_results_inner_widget.cpp:561`)
- [ ] See when each person voted (M5, `info/polls/info_polls_results_inner_widget.cpp:142`)
- [ ] Load more voters of an answer and collapse them again (M5, `info/polls/info_polls_results_inner_widget.cpp:667`)
- [ ] Open the page of a person who voted (M5, `info/polls/info_polls_results_inner_widget.cpp:514`)
- [ ] Open a link that points to one answer of a poll (M5, `data/data_poll.cpp:583`)
- [ ] See that an option was added to a poll or removed (M5, `history/history_item.cpp:9229`)

## Menu of a poll and its answers

- [ ] Switch between the menu of the message and the menu of the clicked answer or task (M5, `history/view/history_view_context_menu.cpp:2355`)
- [ ] Reply to one option of a poll (M5, `history/view/history_view_context_menu.cpp:2226`)
- [ ] Copy the text of a poll option (M5, `history/view/history_view_context_menu.cpp:2238`)
- [ ] Copy the link of a poll option (M5, `history/view/history_view_context_menu.cpp:2252`)
- [ ] Delete an added answer: as author of the poll always, one's own for five minutes or as the server sets (M5, `history/view/history_view_context_menu.cpp:2275`)
- [ ] See who added a poll option and when, and open the page of that person (M5, `history/view/history_view_context_menu.cpp:2304`)
- [ ] Stop a poll after a question (M5, `history/view/history_view_context_menu.cpp:2528`)
- [ ] Open the statistics of a poll with a chart of votes over time, when one has the right (M5, `history/view/history_view_context_menu.cpp:2509`)
- [ ] See in the menu that the results of a poll are hidden until it ends (M5, `history/history_inner_widget.cpp:3996`)
- [ ] See in the menu who may vote: subscribers of a channel or people of some countries (M5, `history/history_inner_widget.cpp:3998`)
- [ ] Copy a poll with its answers as text (M5, `data/data_media_types.cpp:2560`)
- [ ] Be told that a poll with public votes cannot be forwarded to a channel (M5, `history/history_item.cpp:3759`)

## Polls of a chat and new votes

- [ ] Create a poll from the list of polls of a chat (M5, `info/polls/info_polls_list_widget.cpp:311`)
- [ ] Search the polls of a chat by text, and see that nothing was found (M5, `info/polls/info_polls_list_widget.cpp:1026`)
- [ ] Open the results of a poll from the list of polls (M5, `info/polls/info_polls_list_widget.cpp:801`)
- [ ] Forward the selected polls from the list of polls (M5, `info/polls/info_polls_list_widget.cpp:457`)
- [ ] Delete the selected polls from the list of polls (M5, `info/polls/info_polls_list_widget.cpp:460`)
- [ ] Drag a poll from the list to a chat to forward it, in a narrow window (M5, `info/polls/info_polls_list_widget.cpp:875`)
- [ ] Jump to the newest poll with the button in the corner (M5, `info/polls/info_polls_list_widget.cpp:907`)
- [ ] See in the chat list that a chat has unread votes in own polls (M5, `dialogs/ui/dialogs_layout.cpp:270`)
- [ ] Mark all new poll votes of a chat or topic as read from the menu of the corner button (M5, `history/view/history_view_corner_buttons.cpp:282`)

## Making a checklist

- [ ] Create a checklist from the attachment menu, or the menu of a chat, topic or scheduled messages (M5, `inline_bots/bot_attach_web_view.cpp:3221`)
- [ ] Create a checklist only with Premium, in private chats and groups, not in channels (M5, `data/data_peer.cpp:716`)
- [ ] Write the title of a checklist, as long as the server allows (M5, `boxes/edit_todo_list_box.cpp:942`)
- [ ] Add tasks to a checklist, and see how many more fit; the server sets number and length (M5, `boxes/edit_todo_list_box.cpp:294`)
- [ ] Paste a list of lines to fill several tasks of a checklist at once (M5, `boxes/edit_todo_list_box.cpp:754`)
- [ ] Allow others to add tasks to a checklist (M5, `boxes/edit_todo_list_box.cpp:1075`)
- [ ] Allow others to mark tasks of a checklist as done (M5, `boxes/edit_todo_list_box.cpp:1082`)
- [ ] Create and send a checklist (M5, `boxes/edit_todo_list_box.cpp:1185`)
- [ ] Send a checklist silently or at a chosen time from the menu of the button (M5, `boxes/edit_todo_list_box.cpp:1196`)
- [ ] Edit one's own checklist after it was sent (M5, `history/history_widget.cpp:11329`)

## Using a checklist

- [ ] Mark a task of a checklist as done or not done (M5, `history/view/media/history_view_todo_list.cpp:387`)
- [ ] See why tasks cannot be marked: a forwarded checklist, only its author may, or no Premium (M5, `history/view/media/history_view_todo_list.cpp:341`)
- [ ] See an offer of Premium when creating a checklist, or adding or marking tasks without it (M5, `window/window_peer_menu.cpp:2509`)
- [ ] Add tasks to a sent checklist from the menu of the message, also to somebody else's that allows it (M5, `history/history_inner_widget.cpp:3465`)
- [ ] See whether others may mark the tasks of a checklist (M5, `history/view/media/history_view_todo_list.cpp:259`)
- [ ] See how many tasks of a checklist are done (M5, `history/view/media/history_view_todo_list.cpp:419`)
- [ ] See who did a task of a checklist (M5, `history/view/media/history_view_todo_list.cpp:643`)
- [ ] See fireworks when all tasks of a checklist are done (M5, `history/view/media/history_view_todo_list.cpp:398`)
- [ ] See that tasks of a checklist were done or undone (M5, `history/history_item.cpp:9165`)
- [ ] See that tasks were added to a checklist (M5, `history/history_item.cpp:9202`)
- [ ] Copy a checklist with its tasks as text (M5, `data/data_media_types.cpp:2652`)
- [ ] Be told that a checklist cannot be forwarded to a channel (M5, `history/history_item.cpp:3763`)
