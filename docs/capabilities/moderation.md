# moderation

Reports, spam, moderation.

- Milestone M4, 49 abilities, about 11,000 lines in the original
- Needs [members](members.md), [message-menu](message-menu.md)
- Most of it in the original: `boxes/moderate_messages_box.cpp`, `mtproto/mtp_instance.cpp`, `info/profile/info_profile_inner_widget.cpp`, `history/view/history_view_list_widget.cpp`, `data/data_session.cpp`

## What can be reported

- [ ] Report a message or its whole album from its menu (M4, `history/history_inner_widget.cpp:3915`)
- [ ] Report the selected messages from the bar that counts them (M4, `history/view/controls/history_view_bottom_controls.cpp:284`)
- [ ] Choose the messages to report after the reason, which stays shown above; at least one is needed (M4, `history/history_widget.cpp:11870`)
- [ ] Stop choosing messages to report (M4, `history/view/history_view_top_bar_widget.cpp:170`)
- [ ] Report a message that only you can see (M4, `history/view/history_view_context_menu.cpp:3156`)
- [ ] Report a person, bot, group or channel from the page (M4, `info/profile/info_profile_actions.cpp:3155`)
- [ ] Report a group or channel from the menu of its chat (M4, `window/window_peer_menu.cpp:1160`)
- [ ] Report a group or channel you have not joined (M4, `info/profile/info_profile_top_bar.cpp:1484`)
- [ ] Report a profile photo or video of a person, group or channel, from the page or the viewer (M4, `info/profile/info_profile_top_bar.cpp:1768`)
- [ ] Report a story (M4, `media/view/media_view_overlay_widget.cpp:2699`)
- [ ] Report a reaction of a group member (M4, `info/profile/info_profile_actions.cpp:1352`)
- [ ] Ban the user while reporting a reaction (M4, `info/profile/info_profile_actions.cpp:1348`)

## Make a report

- [ ] Choose the reason of a report step by step from choices of the server (M4, `boxes/report_messages_box.cpp:119`)
- [ ] Give a fixed reason: spam, fake, violence, child abuse, pornography, copyright, drugs, personal data, other (M4, `ui/boxes/report_box_graphics.cpp:91`)
- [ ] Add a comment of up to 512 characters to a report (M4, `boxes/report_messages_box.cpp:138`)
- [ ] Go back a step while a report is made (M4, `boxes/report_messages_box.cpp:199`)
- [ ] Send a report and see that it was sent (M4, `boxes/report_messages_box.cpp:191`)

## Delete as an admin

- [ ] Delete a message with choices to report, ban and delete all from the sender, for admins (M4, `history/history_inner_widget.cpp:6422`)
- [ ] Delete the selected messages with choices to report, ban and delete all, for admins (M4, `history/view/history_view_list_widget.cpp:7623`)
- [ ] Delete an open photo of a member with the same choices, from the viewer (M4, `media/view/media_view_overlay_widget.cpp:3881`)
- [ ] Report the sender as spam while deleting messages (M4, `boxes/moderate_messages_box.cpp:781`)
- [ ] Delete all messages of a person while deleting one of them (M4, `boxes/moderate_messages_box.cpp:860`)
- [ ] Delete all messages of several chosen people in a group (M4, `boxes/moderate_messages_box.cpp:1007`)
- [ ] Open the list of authors in the delete box and mark whom each action counts for (M4, `ui/widgets/expandable_peer_list.cpp:91`)
- [ ] See how many messages each author has in the delete box (M4, `ui/widgets/expandable_peer_list.cpp:144`)
- [ ] Confirm a deletion with Enter after a second question (M4, `boxes/moderate_messages_box.cpp:1588`)
- [ ] Open the menu with admin actions by a right click on the picture of a sender (M4, `history/view/history_view_chat_section.cpp:6535`)
- [ ] Delete all messages of a sender, report and ban from the menu of the picture (M4, `window/window_peer_menu.cpp:4504`)

## Ban and restrict

- [ ] Ban a person while deleting their messages (M4, `boxes/moderate_messages_box.cpp:1318`)
- [ ] Restrict a person partly instead of a ban, and choose what they may still do (M4, `boxes/moderate_messages_box.cpp:1386`)
- [ ] Restrict or ban the sender from the menu of the picture beside a message (M4, `history/history_inner_widget.cpp:3024`)
- [ ] Ban a person from other common groups that one manages (M4, `boxes/moderate_messages_box.cpp:257`)
- [ ] Pick all groups of a folder when banning a person from common groups (M4, `boxes/choose_filter_box.cpp:687`)
- [ ] Let the program remember the choice of common groups for bans (M4, `boxes/moderate_messages_box.cpp:354`)
- [ ] Ban users from several groups at once (experimental) (M4, `settings/settings_experimental.cpp:467`)
- [ ] Undo a ban for some seconds after it (M4, `window/window_moderation_undo.cpp:125`)
- [ ] Undo a change of a member's restrictions for some seconds after it (M4, `window/window_moderation_undo.cpp:126`)
- [ ] See that rights were changed by someone else and cannot be undone (M4, `window/window_moderation_undo.cpp:112`)

## Reactions of members

- [ ] Delete one reaction of a person, from the list of reactions or the page (M4, `boxes/moderate_messages_box.cpp:1169`)
- [ ] Delete all reactions of a person in a group (M4, `boxes/moderate_messages_box.cpp:1040`)
- [ ] Delete the message together with a reaction to it (M4, `boxes/moderate_messages_box.cpp:1263`)
- [ ] Ban and report a user for a reaction from the page (M4, `info/profile/info_profile_actions.cpp:2554`)

## Anti-spam and moderate mode

- [ ] Turn on the anti-spam filter of a group, which needs a number of members first (M4, `menu/menu_antispam_validator.cpp:116`)
- [ ] Switch the hidden moderate mode by typing "moderate" in settings (M4, `settings/settings_codes.cpp:98`)

## Limited and frozen accounts

- [ ] Read why an account limited for spam cannot add or write to strangers (M4, `boxes/add_contact_box.cpp:157`)
- [ ] See a bar that the account is frozen and open the details (M4, `dialogs/dialogs_widget.cpp:1219`)
- [ ] See that the account is frozen, why and until when, when an action is refused (M4, `main/session/session_show.cpp:81`)
- [x] Write only to the appeal chat while the account is frozen; see the notice in place of the field elsewhere (M4, `data/data_chat_participant_status.cpp:300`)
- [ ] See a warning that a person uses an unofficial client (M4, `info/profile/info_profile_inner_widget.cpp:94`)
