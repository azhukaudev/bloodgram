# contacts

Contacts, new chat, add, edit, block.

- Milestone M4, 65 abilities, about 16,000 lines in the original
- Needs [profile](profile.md), [chatlist](chatlist.md)
- Most of it in the original: `boxes/peer_list_box.cpp`, `history/history.cpp`, `boxes/peers/edit_contact_box.cpp`, `ui/controls/userpic_button.cpp`, `history/view/history_view_contact_status.cpp`

## List of contacts

- [x] Open contacts from the main menu (M4, `window/window_main_menu.cpp:738`)
- [x] Open contacts by Cmd+J (M4, `core/shortcuts.cpp:622`)
- [x] See the list of own contacts (M4, `boxes/contacts_box.cpp:460`)
- [x] Sort contacts by name or by last seen time (M4, `boxes/contacts_box.cpp:439`)
- [x] See contacts grouped by their first letter (M4, `boxes/peer_list_section_headers.cpp:78`)
- [ ] Jump to a letter in the list of contacts (M4, `boxes/peer_list_section_index.cpp:206`)
- [ ] Open the chat with a contact in a new window with the middle button (M4, `boxes/contacts_box.cpp:471`)
- [ ] Select a contact from its menu in the list (M4, `boxes/contacts_box.cpp:206`)
- [ ] Select contacts with Cmd+click (M4, `boxes/contacts_box.cpp:184`)
- [ ] Select several contacts by dragging over them (M4, `boxes/contacts_box.cpp:238`)
- [ ] Delete the selected contacts (M4, `boxes/contacts_box.cpp:453`)
- [ ] Undo the deletion of contacts (M4, `boxes/contacts_box.cpp:343`)
- [x] Find people by name on the server from a list of contacts (M4, `boxes/peer_list_controllers.cpp:288`)

## Every list of people

- [x] Search in a list of people or chats (M4, `boxes/peer_list_box.cpp:121`)
- [ ] Search several lists of people at once (M4, `boxes/peer_lists_box.cpp:90`)
- [x] Clear the search in a list of people with Escape (M4, `boxes/peer_list_box.cpp:242`)
- [x] Move through a list of people with the arrow and page keys (M4, `boxes/peer_list_box.cpp:233`)
- [ ] Select several rows of a list by dragging over them (M4, `boxes/peer_list_box.cpp:1888`)

## Add a contact

- [x] Add a contact from the list of contacts (M4, `boxes/contacts_box.cpp:463`)
- [x] Add a new contact from the empty list of chats (M4, `dialogs/dialogs_inner_widget.cpp:5699`)
- [x] Enter first name, last name and phone number of a new contact (M4, `boxes/add_contact_box.cpp:295`)
- [x] Save a new contact by phone number and open the chat with it (M4, `boxes/add_contact_box.cpp:519`)
- [x] See that a new contact has not joined Telegram yet, and try another number (M4, `boxes/add_contact_box.cpp:368`)
- [x] Add a person you chat with to your contacts, from the page or its menu (M4, `boxes/peers/edit_contact_box.cpp:289`)
- [x] Share your phone number with a person while adding them to contacts (M4, `boxes/peers/edit_contact_box.cpp:796`)
- [x] See that the number of a person is hidden until they add you (M4, `boxes/peers/edit_contact_box.cpp:313`)
- [ ] Add a phone number in a message to contacts (M4, `core/phone_click_handler.cpp:329`)
- [ ] See an error when a contact link has expired (M4, `core/local_url_handlers.cpp:620`)

## Edit a contact

- [x] Open a contact for editing, from the page or its menu (M4, `boxes/peers/edit_contact_box.cpp:288`)
- [x] Change the first name of a contact (M4, `boxes/peers/edit_contact_box.cpp:324`)
- [x] Change the last name of a contact (M4, `boxes/peers/edit_contact_box.cpp:331`)
- [ ] Copy the name from the box that edits a contact (M4, `boxes/peers/edit_contact_box.cpp:171`)
- [x] Write a private note of up to 128 characters about a contact; see by how many it is too long (M4, `boxes/peers/edit_contact_box.cpp:452`)
- [x] Format the note: bold, italic, underline, strikethrough, spoiler (M4, `boxes/peers/edit_contact_box.cpp:455`)
- [ ] Put emoji and custom emoji into the note (M4, `boxes/peers/edit_contact_box.cpp:513`)
- [x] See your private note about a contact on their page (M4, `info/profile/info_profile_actions.cpp:844`)
- [x] Edit your private note about a contact from their page (M4, `info/profile/info_profile_actions.cpp:864`)
- [x] Delete your private note about a contact from their page (M4, `info/profile/info_profile_actions.cpp:871`)
- [x] Delete a contact after a question, from the box, the page or its menu (M4, `boxes/peers/edit_contact_box.cpp:756`)

## Photo and birthday of a contact

- [ ] Set a photo of a contact that only you see, after reading who will see it (M4, `boxes/peers/edit_contact_box.cpp:663`)
- [ ] Suggest a profile photo or video to a person, only in a chat that has messages (M4, `boxes/peers/edit_contact_box.cpp:631`)
- [ ] Choose a file for the photo of a contact, to set or to suggest (M4, `boxes/peers/edit_contact_box.cpp:819`)
- [ ] Take the photo of a contact from the clipboard, to set or to suggest (M4, `boxes/peers/edit_contact_box.cpp:853`)
- [ ] Build the photo of a contact from an emoji or a sticker (M4, `boxes/peers/edit_contact_box.cpp:859`)
- [ ] Give a contact the original photo back, after a question (M4, `boxes/peers/edit_contact_box.cpp:700`)
- [ ] Suggest a date of birth to a contact who has not set one (M4, `boxes/peers/edit_contact_box.cpp:586`)

## Share a contact

- [ ] Share a contact from the page or its menu, only when the phone number is known (M4, `info/profile/info_profile_actions.cpp:2999`)
- [ ] Share a contact with several chats and a comment (M4, `window/window_peer_menu_contact.cpp:100`)

## Block

- [x] Block a user from the page or the menu of the chat (M4, `window/window_peer_menu.cpp:988`)
- [x] Report spam while blocking a user (M4, `window/window_peer_menu.cpp:2722`)
- [x] Delete the chat while blocking a user (M4, `window/window_peer_menu.cpp:2734`)
- [x] Unblock a user from the page or the menu of the chat (M4, `window/window_peer_menu.cpp:983`)
- [x] Unblock a person, or restart a bot, with the button in place of the field (M4, `history/history_widget.cpp:494`)
- [ ] Block people selected in the list of chats (M4, `dialogs/dialogs_selection.cpp:541`)
- [ ] Block the sender of a reply from the Replies chat, and delete this message (M4, `history/history_inner_widget.cpp:3929`)
- [ ] Delete all replies of a sender and report spam while blocking them from the Replies chat (M4, `window/window_peer_menu.cpp:2750`)

## Chat with a stranger

- [x] Add an unknown person to contacts from the bar above the chat (M4, `history/view/history_view_contact_status.cpp:1001`)
- [x] Block an unknown person from the bar above the chat, also with a report of spam (M4, `history/view/history_view_contact_status.cpp:1011`)
- [x] Share the own phone number from the bar above the chat, after a question (M4, `history/view/history_view_contact_status.cpp:1071`)
- [x] Tell Telegram that a person marked as spam is no spammer (M4, `history/view/history_view_contact_status.cpp:1034`)
- [x] Report a group or channel as spam and leave it from the bar above the chat or its topics (M4, `history/view/history_view_contact_status.cpp:1138`)
- [x] Report as spam a bot that another person added (M4, `history/view/history_view_contact_status.cpp:1161`)
- [x] Hide the bar about an unknown person or chat (M4, `history/view/history_view_contact_status.cpp:1190`)
- [ ] See that an unknown person has no official account, or who verified it (M4, `history/view/history_view_about_view.cpp:508`)
- [x] See when an unknown sender last changed the photo or the name (M4, `history/history.cpp:4324`)
