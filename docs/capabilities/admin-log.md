# admin-log

Recent actions.

- Milestone M4, 80 abilities, about 8,000 lines in the original
- Needs [members](members.md), [chat](chat.md), [message-menu](message-menu.md)
- Most of it in the original: `history/admin_log/history_admin_log_inner.cpp`, `history/admin_log/history_admin_log_item.cpp`, `history/admin_log/history_admin_log_section.cpp`, `history/admin_log/history_admin_log_filter.cpp`, `history/view/history_view_chat_section.cpp`

## Opening

- [ ] Open the recent actions of a group or channel from its settings, as an admin (M4, `boxes/peers/edit_peer_info_box.cpp:1847`)
- [ ] Open the recent actions of a chat with a shortcut; it has no key until a person sets one (M4, `history/history_widget.cpp:2984`)
- [ ] Read what the recent actions are (M4, `history/admin_log/history_admin_log_section.cpp:364`)
- [ ] See that there are no actions in the last 48 hours, or none for the filter or search (M4, `history/admin_log/history_admin_log_inner.cpp:832`)
- [ ] See the full date of an action by pointing at its time (M4, `history/admin_log/history_admin_log_inner.cpp:856`)
- [ ] Jump to the newest action with a button (M4, `history/admin_log/history_admin_log_section.cpp:376`)
- [ ] Go back with the button, a swipe or Escape, which first clears a selection (M4, `history/admin_log/history_admin_log_section.cpp:118`)

## Search and filter

- [ ] Search in the recent actions by button or shortcut, and cancel it (M4, `history/admin_log/history_admin_log_section.cpp:119`)
- [ ] Open the filter with the button at the bottom (M4, `history/admin_log/history_admin_log_section.cpp:361`)
- [ ] Filter by people: new admins, tags, restrictions, people who came, people who left (M4, `history/admin_log/history_admin_log_filter.cpp:36`)
- [ ] Filter by settings: info, invite links, voice chats, renewed subscriptions, topics (groups only) (M4, `history/admin_log/history_admin_log_filter.cpp:48`)
- [ ] Filter by messages: deleted, edited, pinned (groups only) (M4, `history/admin_log/history_admin_log_filter.cpp:75`)
- [ ] Filter by all admins or by single admins (M4, `history/admin_log/history_admin_log_inner.cpp:773`)
- [ ] Apply the chosen filter (M4, `history/admin_log/history_admin_log_inner.cpp:797`)

## Actions on a message

- [ ] Open or close a group of deleted messages, and load more of it (M4, `history/admin_log/history_admin_log_inner.cpp:1587`)
- [ ] Jump to the message that a deleted message answered (M4, `history/admin_log/history_admin_log_inner.cpp:3168`)
- [ ] Copy the text of a message or the selected text, from the menu or with the copy shortcut (M4, `history/admin_log/history_admin_log_inner.cpp:2456`)
- [ ] Translate a message or the selected text (M4, `history/admin_log/history_admin_log_inner.cpp:2467`)
- [ ] Copy a link (M4, `history/admin_log/history_admin_log_inner.cpp:2488`)
- [ ] Save a photo (M4, `history/admin_log/history_admin_log_inner.cpp:2316`)
- [ ] Copy a photo (M4, `history/admin_log/history_admin_log_inner.cpp:2319`)
- [ ] See the packs of stickers put on a photo (M4, `history/admin_log/history_admin_log_inner.cpp:2330`)
- [ ] Open a GIF (M4, `history/admin_log/history_admin_log_inner.cpp:2352`)
- [ ] Save a file, or cancel its download (M4, `history/admin_log/history_admin_log_inner.cpp:2362`)
- [ ] Show a downloaded file in Finder (M4, `history/admin_log/history_admin_log_inner.cpp:2358`)
- [ ] Copy the name of a file (M4, `history/admin_log/history_admin_log_inner.cpp:2366`)
- [ ] Save a sticker as an image (M4, `history/admin_log/history_admin_log_inner.cpp:2445`)
- [ ] Report that the anti-spam filter deleted a message by mistake (M4, `menu/menu_antispam_validator.cpp:198`)

## Messages and people in the log

- [ ] Read that a message was pinned or unpinned (M4, `history/admin_log/history_admin_log_item.cpp:1116`)
- [ ] Read that a message was edited, with the text before (M4, `history/admin_log/history_admin_log_item.cpp:1166`)
- [ ] Read that a message was deleted, with its content (M4, `history/admin_log/history_admin_log_item.cpp:1238`)
- [ ] Read that a message was sent in the name of the channel (M4, `history/admin_log/history_admin_log_item.cpp:1799`)
- [ ] Read that a poll was stopped (M4, `history/admin_log/history_admin_log_item.cpp:1417`)
- [ ] Read that someone joined or left (M4, `history/admin_log/history_admin_log_item.cpp:1257`)
- [ ] Read that someone was invited (M4, `history/admin_log/history_admin_log_item.cpp:683`)
- [ ] Read that someone joined by an invite link or a folder link (M4, `history/admin_log/history_admin_log_item.cpp:1647`)
- [ ] Read who approved a request to join (M4, `history/admin_log/history_admin_log_item.cpp:1760`)
- [ ] Read that someone was banned or restricted, and how (M4, `history/admin_log/history_admin_log_item.cpp:413`)
- [ ] Read that the rights of an admin were changed, and which (M4, `history/admin_log/history_admin_log_item.cpp:315`)
- [ ] Read that the owner was changed (M4, `history/admin_log/history_admin_log_item.cpp:705`)
- [ ] Read that the tag of a member was changed (M4, `history/admin_log/history_admin_log_item.cpp:2337`)
- [ ] Read that someone renewed a subscription (M4, `history/admin_log/history_admin_log_item.cpp:2269`)

## Settings in the log

- [ ] Read that the name was changed (M4, `history/admin_log/history_admin_log_item.cpp:985`)
- [ ] Read that the description was changed, with the one before (M4, `history/admin_log/history_admin_log_item.cpp:1014`)
- [ ] Read that the public link was changed, with the one before (M4, `history/admin_log/history_admin_log_item.cpp:1039`)
- [ ] Read that public links were changed, ordered, turned on or off (M4, `history/admin_log/history_admin_log_item.cpp:1891`)
- [ ] Read that the photo was changed or removed (M4, `history/admin_log/history_admin_log_item.cpp:1068`)
- [ ] Read that the permissions of all members were changed, and which (M4, `history/admin_log/history_admin_log_item.cpp:763`)
- [ ] Read that members may or may not add others (M4, `history/admin_log/history_admin_log_item.cpp:1090`)
- [ ] Read that slow mode was changed (M4, `history/admin_log/history_admin_log_item.cpp:1504`)
- [ ] Read that signatures or the profiles of authors were turned on or off (M4, `history/admin_log/history_admin_log_item.cpp:1102`)
- [ ] Read that the history was hidden from new members or shown (M4, `history/admin_log/history_admin_log_item.cpp:1397`)
- [ ] Read that the linked group or channel was changed (M4, `history/admin_log/history_admin_log_item.cpp:1439`)
- [ ] Read that the place of the group was changed (M4, `history/admin_log/history_admin_log_item.cpp:1481`)
- [ ] Read that the time of automatic deletion was changed (M4, `history/admin_log/history_admin_log_item.cpp:1727`)
- [ ] Read that copying and forwarding were allowed or forbidden (M4, `history/admin_log/history_admin_log_item.cpp:1788`)
- [ ] Read that the allowed reactions were changed (M4, `history/admin_log/history_admin_log_item.cpp:1820`)
- [ ] Read that the anti-spam filter was turned on or off (M4, `history/admin_log/history_admin_log_item.cpp:2047`)
- [ ] Read that automatic translation was turned on or off (M4, `history/admin_log/history_admin_log_item.cpp:2282`)
- [ ] Read that the group got other stickers (M4, `history/admin_log/history_admin_log_item.cpp:1309`)
- [ ] Read that the group got another emoji pack (M4, `history/admin_log/history_admin_log_item.cpp:1353`)
- [ ] Read that the colour of the name or its emoji was changed (M4, `history/admin_log/history_admin_log_item.cpp:2130`)
- [ ] Read that the colour of the profile or its emoji was changed (M4, `history/admin_log/history_admin_log_item.cpp:2142`)
- [ ] Read that the wallpaper was changed (M4, `history/admin_log/history_admin_log_item.cpp:2156`)
- [ ] Read that the emoji status was changed (M4, `history/admin_log/history_admin_log_item.cpp:2196`)

## Links, calls and topics in the log

- [ ] Read that an invite link was edited, with the changes (M4, `history/admin_log/history_admin_log_item.cpp:516`)
- [ ] Read that an invite link was revoked or deleted (M4, `history/admin_log/history_admin_log_item.cpp:1674`)
- [ ] Read that a voice chat was started or ended (M4, `history/admin_log/history_admin_log_item.cpp:1524`)
- [ ] Read that someone was muted or unmuted in a voice chat (M4, `history/admin_log/history_admin_log_item.cpp:1573`)
- [ ] Read that new people in voice chats are muted or not (M4, `history/admin_log/history_admin_log_item.cpp:1607`)
- [ ] Read that the volume of someone in a voice chat was changed (M4, `history/admin_log/history_admin_log_item.cpp:1704`)
- [ ] Read that topics were turned on or off in the group (M4, `history/admin_log/history_admin_log_item.cpp:1946`)
- [ ] Read that a topic was made, changed or deleted (M4, `history/admin_log/history_admin_log_item.cpp:1957`)
- [ ] Read that a topic was closed or opened (M4, `history/admin_log/history_admin_log_item.cpp:1984`)
- [ ] Read that a topic was hidden or shown (M4, `history/admin_log/history_admin_log_item.cpp:1997`)
- [ ] Read that a topic was pinned or unpinned (M4, `history/admin_log/history_admin_log_item.cpp:2025`)

## Act on a member

- [ ] Restrict a member from the recent actions (M4, `history/admin_log/history_admin_log_inner.cpp:2765`)
- [ ] Ban a member from the recent actions (M4, `history/admin_log/history_admin_log_inner.cpp:2872`)
- [ ] Report and ban a member from the recent actions (M4, `history/admin_log/history_admin_log_inner.cpp:2880`)
- [ ] Unban a member from the recent actions (M4, `history/admin_log/history_admin_log_inner.cpp:2600`)
