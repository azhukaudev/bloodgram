# search

Search for chats, messages, posts; search inside a chat.

- Milestone M2, 101 abilities, about 18,000 lines in the original
- Needs [chatlist](chatlist.md), [chat](chat.md)
- Most of it in the original: `dialogs/ui/dialogs_suggestions.cpp`, `dialogs/dialogs_inner_widget.cpp`, `history/view/controls/history_view_compose_search.cpp`, `dialogs/dialogs_widget.cpp`, `dialogs/ui/top_peers_strip.cpp`

## Opening the search

- [x] Search with Cmd+F: in the open chat, or among all chats and messages (M2, `core/shortcuts.cpp:581`)
- [x] Start a search by typing anywhere over the list (M2, `dialogs/dialogs_widget.cpp:5068`)
- [x] Start a search by pasting text over the list (M2, `dialogs/dialogs_widget.cpp:5139`)
- [ ] Open the search with a button when the list is narrow (M2, `dialogs/dialogs_widget.cpp:602`)
- [ ] Drop a chat into the search field to search inside it (M2, `dialogs/dialogs_widget.cpp:509`)
- [ ] Search inside the archive from its menu (M2, `window/window_peer_menu.cpp:2123`)
- [x] Clear and leave the search with its cross (M2, `dialogs/dialogs_widget.cpp:550`)
- [ ] Leave the search with the back button of the mouse (M2, `dialogs/dialogs_widget.cpp:2133`)
- [x] Leave the search, or the chat it is limited to, with Backspace in an empty field (M2, `dialogs/dialogs_widget.cpp:5047`)

Still open: `ui` does not tell the back button of the mouse from the others. The search in one chat stands in the head of that chat, and Backspace leaves it, too.

## Before typing

- [x] See the people one writes to most and open a chat from the strip (M2, `dialogs/ui/dialogs_suggestions.cpp:1880`)
- [x] Expand or collapse the strip of frequent contacts (M2, `dialogs/ui/top_peers_strip.cpp:113`)
- [x] See unread counts on frequent contacts (M2, `dialogs/ui/top_peers_strip.cpp:877`)
- [x] See who of the frequent contacts is online (M2, `dialogs/ui/top_peers_strip.cpp:862`)
- [x] Open the menu of a frequent contact (M2, `dialogs/ui/top_peers_strip.cpp:904`)
- [x] Remove a person from frequent contacts (M2, `dialogs/ui/dialogs_suggestions.cpp:1916`)
- [x] Turn off and forget frequent contacts (M2, `dialogs/ui/dialogs_suggestions.cpp:1918`)
- [x] See chats opened from the search lately, or a note when there are none (M2, `data/components/recent_peers.cpp:24`)
- [x] Remove one chat from recent searches (M2, `dialogs/ui/dialogs_suggestions.cpp:1067`)
- [x] Clear all recent searches after a question, from the menu or the link above them (M2, `dialogs/ui/dialogs_suggestions.cpp:1069`)
- [ ] Open a recent or suggested chat from its menu (M2, `dialogs/ui/dialogs_suggestions.cpp:260`)
- [ ] Open a recent or suggested chat in a new window: by its menu or the middle button (M2, `dialogs/ui/dialogs_suggestions.cpp:237`)
- [ ] View the profile of a recent or suggested chat from its menu (M2, `dialogs/ui/dialogs_suggestions.cpp:278`)
- [ ] Preview a recent, suggested or frequent chat by Option+click (M2, `dialogs/ui/dialogs_suggestions.cpp:739`)
- [ ] Preview a suggested chat by press and hold on its picture (M2, `dialogs/ui/dialogs_suggestions.cpp:750`)
- [x] Move through suggestions with the arrow and page keys (M2, `dialogs/ui/dialogs_suggestions.cpp:2156`)

Still open: recent and frequent chats open from their menu, here or in a new window, and by the middle button. The menu also shows their profile and puts them in a folder. The channels of the tab Channels are missing, and will take the same menu. Who has turned frequent contacts off cannot turn them on again here before the privacy settings have that row (`Store.toggle_top`).

## Tabs of the search

- [ ] Look for chats in the tab Chats (M2, `dialogs/ui/dialogs_suggestions.cpp:1811`)
- [ ] Look for channels in the tab Channels (M2, `dialogs/ui/dialogs_suggestions.cpp:1812`)
- [ ] See the channels one joined in the tab Channels, or a hint to join some (M2, `dialogs/ui/dialogs_suggestions.cpp:1176`)
- [ ] Show more or fewer joined channels (M2, `dialogs/ui/dialogs_suggestions.cpp:970`)
- [ ] See channels recommended for the account, similar to the ones it reads (M2, `dialogs/ui/dialogs_suggestions.cpp:1420`)
- [ ] Look for bots and apps in the tab Apps (M5, `dialogs/ui/dialogs_suggestions.cpp:1813`)
- [ ] Look for photos of all chats (M3, `dialogs/ui/dialogs_suggestions.cpp:1815`)
- [ ] Look for videos of all chats (M3, `dialogs/ui/dialogs_suggestions.cpp:1816`)
- [ ] Look for links of all chats (M3, `dialogs/ui/dialogs_suggestions.cpp:1818`)
- [ ] Look for files of all chats (M3, `dialogs/ui/dialogs_suggestions.cpp:1819`)
- [ ] Look for music of all chats (M3, `dialogs/ui/dialogs_suggestions.cpp:1822`)
- [ ] Look for voice messages of all chats (M3, `dialogs/ui/dialogs_suggestions.cpp:1826`)
- [ ] Switch the tabs of the search by swiping (M2, `dialogs/ui/dialogs_suggestions.cpp:2115`)

## Finding chats

- [x] Find a chat by its name, in Latin letters or typed in the wrong keyboard layout (M2, `data/data_peer.cpp:1183`)
- [x] Find Saved Messages, Replies and Verification Codes by their English or local names (M2, `data/data_peer.cpp:1192`)
- [x] See people, groups, channels and bots found on the server by name or username below own chats (M2, `dialogs/dialogs_inner_widget.cpp:1763`)
- [ ] See sponsored chats in results with an "Ad" button (M2, `dialogs/dialogs_inner_widget.cpp:1797`)
- [ ] Open the menu of a sponsored result to hide or report it (M2, `dialogs/dialogs_inner_widget.cpp:4716`)
- [x] Open the first result with Enter (M2, `dialogs/dialogs_widget.cpp:3153`)

Still open: for four letters or more the original also asks for sponsored chats (`contacts.getSponsoredPeers`), between the messages and the people. We do not ask before we can show them with their "Ad" button and report that they were seen. At the first letter the original asks for messages without words, by a slip of the code that loads the next page; we do not. An @ alone finds no own chats, there and here: the original looks it up as the beginning of a word of a name (`dialogs/dialogs_inner_widget.cpp:4942`), and it cuts names at every @. Unread mentions have no part in it.

## Finding messages

- [x] See messages found in all chats and how many there are (M2, `dialogs/dialogs_inner_widget.cpp:1923`)
- [x] See "no results" with the words of the query (M2, `dialogs/dialogs_inner_widget.cpp:219`)
- [x] Follow "Search in All Messages" when a filter gives no results (M2, `dialogs/dialogs_inner_widget.cpp:233`)
- [x] Find a message by pasting its link in the search (M2, `api/api_single_message_search.cpp:66`)
- [x] Limit found messages to all, private, group chats or channels, from a menu above them (M2, `dialogs/dialogs_inner_widget.cpp:256`)
- [x] Include or leave out archived chats in found messages (M2, `dialogs/dialogs_inner_widget.cpp:6563`)
- [x] Switch the place of the search from a menu (M2, `dialogs/ui/chat_search_in.cpp:306`)
- [x] Search in all own chats instead of the open one (M2, `dialogs/ui/chat_search_in.cpp:64`)
- [x] Search only in the open chat (M2, `dialogs/ui/chat_search_in.cpp:70`)
- [x] Search only in the open topic (M2, `dialogs/ui/chat_search_in.cpp:66`)
- [ ] Search in all chats of a community (M4, `dialogs/ui/chat_search_in.cpp:82`)
- [x] Leave the place the search is limited to (M2, `dialogs/ui/chat_search_in.cpp:452`)
- [x] Go to a found message in its chat from its menu (M2, `dialogs/dialogs_inner_widget.cpp:4408`)
- [x] Open a found message in a new window from its menu (M2, `dialogs/dialogs_inner_widget.cpp:4487`)
- [x] Copy the link of a found post from its menu (M2, `dialogs/dialogs_inner_widget.cpp:4441`)
- [x] Delete a found message from its menu (M2, `dialogs/dialogs_inner_widget.cpp:4452`)
- [ ] Cancel the download of a found file from its menu (M2, `dialogs/dialogs_inner_widget.cpp:4416`)
- [ ] Show a found file in Finder from its menu (M2, `dialogs/dialogs_inner_widget.cpp:4422`)
- [ ] Save a found file under another name from its menu (M2, `dialogs/dialogs_inner_widget.cpp:4431`)
- [ ] Archive, mute or add to a folder the chat of a found message, from its menu (M2, `window/window_peer_menu.cpp:2006`)
- [ ] See sender, chat and topic of voice messages found by search (M2, `overview/overview_voice_search.cpp:50`)

## Hashtags and public posts

- [x] Search a hashtag or cashtag by clicking it (M2, `core/click_handler_types.cpp:819`)
- [x] Search by #word or $TICKER, with the sign put in front and kept (M2, `dialogs/ui/chat_search_in.cpp:195`)
- [x] Pick a recent hashtag while typing one, or see a hint after a bare # (M2, `dialogs/dialogs_inner_widget.cpp:6454`)
- [x] Delete a recent hashtag from the suggestions (M2, `dialogs/dialogs_inner_widget.cpp:6450`)
- [x] Search for a hashtag in public posts (M2, `dialogs/ui/chat_search_in.cpp:78`)
- [x] See a few public posts for a hashtag inside the results (M2, `dialogs/dialogs_inner_widget.cpp:1841`)
- [x] Show all public posts for a hashtag from "Show more" (M2, `dialogs/dialogs_inner_widget.cpp:1855`)
- [ ] Search public posts by words in the tab Posts (M5, `dialogs/ui/dialogs_suggestions.cpp:1814`)
- [ ] Run a free search in public posts and see how many are left today (M5, `dialogs/ui/posts_search_intro.cpp:217`)
- [ ] See when the next free search in posts opens (M5, `dialogs/ui/posts_search_intro.cpp:233`)
- [ ] Pay stars for a search in public posts after the free ones, and see how many it cost (M5, `dialogs/ui/dialogs_suggestions.cpp:2544`)
- [ ] Subscribe to Premium from the page of the search in posts, which needs it (M5, `dialogs/ui/posts_search_intro.cpp:213`)
- [x] Search a hashtag in one chat by a link of the form #tag@name (M2, `window/window_session_controller.cpp:834`)

## Inside a chat

- [x] Open the search in a chat by the button in the top bar (M2, `history/view/history_view_top_bar_widget.cpp:355`)
- [x] Search the messages of a chat while typing, or at once with Enter (M2, `history/view/controls/history_view_compose_search.cpp:386`)
- [x] Find messages also in the basic group a supergroup came from (M2, `api/api_messages_search_merged.cpp:16`)
- [x] Choose, see and change whose messages to find, by a button or by typing "from:" (M2, `history/view/controls/history_view_compose_search.cpp:1156`)
- [x] Pick the member from a list with own search (M2, `dialogs/dialogs_search_from_controllers.cpp:61`)
- [x] Pick the group itself to find anonymous messages of admins (M2, `dialogs/dialogs_search_from_controllers.cpp:64`)
- [x] Remove the chosen person from the search with Backspace (M2, `history/view/controls/history_view_compose_search.cpp:676`)
- [x] Filter Saved Messages by a tag (M2, `history/view/controls/history_view_compose_search.cpp:608`)
- [x] Jump to a date chosen in a calendar while searching a chat (M2, `history/view/controls/history_view_compose_search.cpp:1145`)
- [x] Jump from a day in the calendar to its first message (M2, `data/data_search_calendar.cpp:335`)
- [x] Go to the next or previous result with buttons (M2, `history/view/controls/history_view_compose_search.cpp:813`)
- [x] Go to the next or previous result with Cmd+G and Cmd+Shift+G, or F3 and Shift+F3 (M2, `history/view/controls/history_view_compose_search.cpp:832`)
- [x] See the number of the current result and of all, or that nothing was found (M2, `history/view/controls/history_view_compose_search.cpp:872`)
- [x] Show the results as a list or in the chat (M2, `history/view/controls/history_view_compose_search.cpp:1168`)
- [x] Open a message from the list of results (M2, `history/view/controls/history_view_compose_search.cpp:1111`)
- [x] Load more results on scroll (M2, `history/view/controls/history_view_compose_search.cpp:1121`)
- [x] Scroll the list of results with Page Up and Page Down (M2, `history/view/controls/history_view_compose_search.cpp:312`)
- [x] Leave the list of results, then the search, with Escape (M2, `history/view/controls/history_view_compose_search.cpp:435`)
- [x] Close the search in a chat with its cross (M2, `history/view/controls/history_view_compose_search.cpp:381`)
- [x] Search in pinned messages with Cmd+F (M2, `history/view/history_view_pinned_section.cpp:360`)
- [ ] See the found words inside the transcript of a voice message (M3, `history/view/media/history_view_document.cpp:2342`)
- [ ] Search inside the chat also when the window has one column (experimental) (M4, `settings/settings_experimental.cpp:477`)

A click on the number of the current result opens the list. Enter on words that are already found goes to the next result; the original goes back to the first one. In a narrow chat the search has no buttons for the calendar and for a person; the day over the messages opens the calendar, and "from:" the list of people. In the search of pinned messages the calendar goes to the first pinned message from the chosen day on, or else to the newest; the day over that list goes to the chat. Of a group that hides its members the list of people has the admins.
