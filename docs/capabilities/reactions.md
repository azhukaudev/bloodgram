# reactions

Reactions and message effects.

- Milestone M2, 52 abilities, about 20,000 lines in the original
- Needs [message](message.md)
- Most of it in the original: `data/data_message_reactions.cpp`, `history/view/reactions/history_view_reactions_selector.cpp`, `history/view/history_view_list_widget.cpp`, `history/view/reactions/history_view_reactions_button.cpp`, `boxes/reactions_settings_box.cpp`

## React

- [x] Put a reaction from the strip above the menu of a message (M2, `history/view/history_view_list_widget.cpp:4848`)
- [ ] Choose a reaction by holding the right button and releasing it over the strip (M2, `history/view/reactions/history_view_reactions_selector.cpp:985`)
- [ ] Open all reactions and custom emoji from the strip or the corner button (M3, `history/view/reactions/history_view_reactions_selector.cpp:991`)
- [ ] Choose a reaction from the full panel with recent ones and packs (M3, `history/view/reactions/history_view_reactions_selector.cpp:1174`)
- [x] Put a reaction from the button at the corner of the message under the pointer, scrolled by the wheel (M2, `history/view/history_view_list_widget.cpp:811`)
- [x] Switch in settings the reaction button at the corner of messages (M2, `settings/sections/settings_chat.cpp:1730`)
- [x] Add or take back a reaction by a click on it under a message (M2, `history/view/history_view_element.cpp:3114`)
- [x] Put one reaction on a message, or up to three with Premium, and no more kinds than the chat allows (M2, `data/data_message_reactions.cpp:112`)
- [x] See only the reactions that a chat allows, your favourite one first (M2, `data/data_message_reactions.cpp:179`)
- [x] See that reactions are not allowed when trying to add one (M2, `window/section_widget.cpp:637`)
- [ ] See the offer of Premium for custom emoji and Premium reactions (M2, `window/section_widget.cpp:667`)

## Quick reaction

- [x] Put the favourite reaction by a double click, when the settings ask for it (M2, `history/view/history_view_list_widget.cpp:4540`)
- [x] Choose in settings the quick reaction that a double click sends (M2, `boxes/reactions_settings_box.cpp:638`)
- [ ] Use any custom emoji as the quick reaction, with Premium (M3, `boxes/reactions_settings_box.cpp:707`)
- [x] Choose several favourite reactions, and remove one by clicking it in the preview (M2, `boxes/reactions_settings_box.cpp:970`)
- [x] Set a reaction as the quick one by a right click on the reaction button (M2, `history/view/reactions/history_view_reactions_button.cpp:835`)

## See reactions

- [x] See how many people chose each reaction, the exact number by pointing at a shortened one (M2, `history/view/reactions/history_view_reactions.cpp:285`)
- [x] See the pictures of the people who reacted while there are few (M2, `history/view/reactions/history_view_reactions.cpp:295`)
- [x] See the reactions sorted by the number of people (M2, `history/view/reactions/history_view_reactions.cpp:201`)
- [x] Add or take back a reaction by a click on the small pictures, as on the rest of it; a right click there opens the people (M2, `history/view/history_view_element.cpp:3073`)
- [x] See reactions of others change at once (M2, `api/api_updates.cpp:2053`)
- [ ] See new reactions animate and count as read when they come into view (M2, `history/view/history_view_list_widget.cpp:4042`)
- [ ] See a reaction fly to its place and burst with an effect (M3, `ui/effects/reaction_fly_animation.cpp:66`)
- [x] See who gave one reaction by a right click on it (M2, `history/view/history_view_context_menu.cpp:2921`)
- [ ] See a large preview of a reaction by a right click on it, and close it with Esc or a click (M3, `history/view/history_view_context_menu.cpp:2959`)
- [x] Open the full list of who reacted, read, heard or watched, loading more on scroll (M2, `history/view/history_view_context_menu.cpp:2706`)
- [x] See only the people who chose one reaction (M2, `history/view/reactions/history_view_reactions_tabs.cpp:159`)
- [x] Switch in the list to the people who read, watched or listened (M2, `history/view/reactions/history_view_reactions_tabs.cpp:166`)
- [x] Open the page of a person from the list of readers and reactions (M2, `history/view/history_view_context_menu.cpp:2684`)
- [x] Remove one reaction of a member as an admin with the cross in the list (M2, `ui/controls/who_reacted_context_action.cpp:929`)
- [x] Delete all reactions of a member in a group as an admin (M2, `apiwrap.cpp:1704`)

## Reactions with Stars

- [ ] Send a reaction with Stars, with undo for a few seconds; what still waits is sent before quitting (M5, `data/data_message_reactions.cpp:1644`)
- [ ] Choose who a reaction with Stars comes from, or hide your name; the last choice holds on all devices (M5, `data/data_message_reactions.cpp:1813`)
- [ ] See who gave the most Stars to a message, also by a right click on the star reaction (M5, `data/data_message_reactions.cpp:2382`)

## Tags in Saved Messages

- [ ] Read that reactions in Saved Messages are tags (M2, `history/view/reactions/history_view_reactions_selector.cpp:1481`)
- [ ] See the offer of Premium for tags on saved messages (M2, `window/section_widget.cpp:652`)
- [ ] Add a tag right after forwarding a message to Saved Messages (M2, `history/view/history_view_self_forwards_tagger.cpp:128`)
- [x] See the name of a tag on a message in Saved Messages (M2, `history/view/reactions/history_view_reactions.cpp:264`)
- [x] Find saved messages with a tag by a click on it or from its menu, with Premium (M2, `history/view/history_view_element.cpp:3088`)
- [x] Show in the search only the saved messages with one tag (M2, `dialogs/dialogs_search_tags.cpp:140`)
- [x] Combine several tags with Shift and a click (M2, `dialogs/dialogs_search_tags.cpp:135`)
- [x] Open the menu of a tag in the search with the right button (M2, `dialogs/dialogs_search_tags.cpp:130`)
- [x] Give a tag a name of up to 12 letters, change or clear it, from its menu (M2, `history/view/history_view_context_menu.cpp:2837`)
- [x] Take a tag off a saved message (M2, `history/view/history_view_context_menu.cpp:2817`)

## Message effects

- [ ] Add an effect to a message from the menu of the send button, seeing which are free (M3, `menu/menu_send.cpp:670`)
- [ ] Add an effect to a GIF from its menu in the panel (M3, `chat_helpers/gifs_list_widget.cpp:470`)
- [ ] Add an effect to a sticker from its menu in the panel (M3, `chat_helpers/stickers_list_widget.cpp:3168`)
- [ ] Choose an effect from stickers for effects, or see that none was found (M3, `chat_helpers/stickers_list_widget.cpp:1607`)
- [ ] Preview an effect on the message before sending it (M3, `menu/menu_send.cpp:678`)
- [ ] See the effect of a message play when it is read (M3, `history/view/history_view_emoji_interactions.cpp:172`)
- [ ] Play the effect of a message again by a click on its icon (M3, `history/view/history_view_bottom_info.cpp:315`)
- [ ] Play the effect of a single emoji for both by clicking it, and see the one the other person starts (M3, `chat_helpers/emoji_interactions.cpp:81`)
