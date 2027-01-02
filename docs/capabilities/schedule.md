# schedule

Scheduled, silent and self-deleting messages.

- Milestone M2, 43 abilities, about 10,000 lines in the original
- Needs [compose](compose.md), [chat](chat.md)
- Most of it in the original: `history/view/history_view_scheduled_section.cpp`, `iv/editor/iv_editor_session.cpp`, `ui/boxes/choose_date_time.cpp`, `history/history_widget.cpp`, `data/components/scheduled_messages.cpp`

## Without sound

- [x] Send without sound from the menu of the send button, or with sound when silent is the default (M2, `menu/menu_send.cpp:733`)
- [ ] Open the ways to send by a right click on the send button: silently, scheduled, with an effect (M2, `history/history_widget.cpp:487`)
- [ ] Give a key to sending without sound (M2, `core/shortcuts.cpp:140`)
- [x] Make sending without sound the default, with the bell beside the choice of the send key (M2, `settings/sections/settings_silent_send.cpp:27`)
- [x] Post in a channel without sound with the bell in the field (M2, `ui/controls/silent_toggle.cpp:31`)
- [ ] Send a sticker, GIF or result of an inline bot silently or later from its menu (M2, `chat_helpers/gifs_list_widget.cpp:439`)

## Schedule a message

- [x] Schedule a message from the menu of the send button (M2, `menu/menu_send.cpp:868`)
- [ ] Give a key to scheduling a message (M2, `core/shortcuts.cpp:141`)
- [x] Set a reminder for yourself in Saved Messages, from the same menu (M2, `menu/menu_send.cpp:867`)
- [x] Send a message when the person comes online, if they show it (M2, `menu/menu_send.cpp:874`)
- [x] Pick the day in a calendar or with the wheel, and type the time (M2, `history/view/history_view_schedule_box.cpp:253`)
- [ ] See pictures of already scheduled messages in the calendar (M2, `history/view/history_view_schedule_box.cpp:262`)
- [x] Schedule without sound by the bell in the box (M2, `history/view/history_view_schedule_box.cpp:231`)
- [x] Schedule without sound by Cmd+click on the button (M2, `history/view/history_view_schedule_box.cpp:247`)
- [ ] Choose sound or an effect by a right click on the button of the box (M2, `history/view/history_view_schedule_box.cpp:322`)
- [x] Repeat it daily, weekly, every 2 weeks, 1, 3 or 6 months, or yearly, with Premium (M2, `history/view/history_view_schedule_box.cpp:290`)
- [x] Be taken to the scheduled messages after scheduling one (M2, `history/history_widget.cpp:1268`)
- [x] See where a reminder was saved and open Saved Messages from the notice (M2, `core/click_handler_types.cpp:381`)
- [ ] See no choice of a time in a chat that takes stars for each message, as soon as the price is known here (M2, `history/history_widget.cpp:6589`)
- [x] Be told that a chat has too many scheduled messages (M2, `apiwrap.cpp:722`)
- [ ] Be told that a message only one person or bot sees cannot be scheduled (M2, `history/view/controls/history_view_compose_controls.cpp:2343`)

## Scheduled messages

- [x] Open the scheduled messages with the button in the field (M2, `history/history_widget.cpp:4376`)
- [ ] Give a key to opening the scheduled messages (M2, `core/shortcuts.cpp:146`)
- [x] See the title Reminders or Scheduled messages in the top bar (M2, `history/view/history_view_top_bar_widget.cpp:637`)
- [x] See that no messages are scheduled (M2, `history/view/history_view_scheduled_section.cpp:282`)
- [ ] Write in this list: the clock button asks for the time, files go the same way (M2, `ui/controls/send_button.cpp:114`)
- [x] See how often a scheduled message repeats (M2, `history/view/history_view_bottom_info.cpp:51`)
- [x] Send the selected scheduled messages now, from the menu or the top bar, after a question (M2, `history/view/history_view_context_menu.cpp:659`)
- [x] Send one scheduled message or its album now (M2, `history/view/history_view_context_menu.cpp:693`)
- [x] Change the time of a scheduled message (M2, `history/view/history_view_context_menu.cpp:750`)
- [x] Change the time of several selected ones, which keep their order (M2, `history/view/history_view_context_menu.cpp:751`)
- [x] Change one to be sent when the person comes online (M2, `history/view/history_view_context_menu.cpp:786`)
- [x] Delete a scheduled message by removing all its text in an edit (M2, `history/view/history_view_scheduled_section.cpp:911`)
- [ ] Edit a scheduled checklist (M5, `history/view/history_view_scheduled_section.cpp:271`)
- [ ] See that a scheduled video is published only after its conversion, with a hint on it (M3, `history/view/history_view_scheduled_section.cpp:1250`)
- [ ] See that a scheduled video was published, with a button to open it (M3, `history/view/history_view_scheduled_section.cpp:1896`)
- [x] See that a closed topic or a frozen account takes no scheduled messages (M2, `history/view/history_view_scheduled_section.cpp:322`)

## Messages that delete themselves

- [x] Open the timer from the menu of a chat and see its current time (M2, `window/window_peer_menu.cpp:1719`)
- [x] Open the timer from its button in the field, which shows the time set (M2, `history/history_widget.cpp:10526`)
- [x] Choose after what time messages of a chat delete themselves, from a day to a year (M2, `menu/menu_ttl.cpp:51`)
- [x] Turn automatic deletion off in a chat (M2, `menu/menu_ttl.cpp:64`)
- [ ] Go to the setting for all new chats from the box of the timer (M2, `menu/menu_ttl_validator.cpp:97`)
- [x] See in the chat that the time was changed, and how long new messages now live (M2, `history/history_item.cpp:6886`)
