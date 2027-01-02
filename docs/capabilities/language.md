# language

Language, translation, spelling.

- Milestone M4, 51 abilities, about 13,000 lines in the original
- Needs [settings](settings.md), [message-menu](message-menu.md)
- Most of it in the original: `boxes/language_box.cpp`, `lang/lang_instance.cpp`, `chat_helpers/spellchecker_common.cpp`, `lang/lang_cloud_manager.cpp`, `history/view/history_view_translate_bar.cpp`

## Language of the interface

- [x] Choose the language of the interface, also before signing in (M1, `boxes/language_box.cpp:1469`)
- [x] Search the languages of the interface by name (M1, `boxes/language_box.cpp:1482`)
- [x] Choose an interface language with the arrow keys (M1, `boxes/language_box.cpp:365`)
- [ ] See recently used languages first, with custom ones marked (M4, `storage/localstorage.cpp:1330`)
- [x] Try again when the list of languages did not load (M1, `boxes/language_list_loader.cpp:124`)
- [ ] See the restart question in the old and new language when a restart is needed (M1, `lang/lang_cloud_manager.cpp:513`). Dropped: nothing keeps its words, so a new language never needs a restart
- [x] Find the chosen language after a restart without a connection (M1, `storage/localstorage.cpp:1278`)
- [x] Have changed phrases come from the server without an update of the program (M1, `lang/lang_instance.cpp:670`)
- [ ] Be offered the language of the system once after signing in when none was chosen (M4, `lang/lang_cloud_manager.cpp:377`)
- [ ] Copy the link of an interface language (M4, `boxes/language_box.cpp:573`)
- [ ] Remove an own interface language from the list (M4, `boxes/language_box.cpp:583`)
- [ ] Restore an interface language that was just removed (M4, `boxes/language_box.cpp:579`)
- [ ] Switch language from a link, after seeing how complete it is, or why that cannot be done (M4, `lang/lang_cloud_manager.cpp:96`)
- [ ] Open the page for translators from the question about a language (M4, `lang/lang_cloud_manager.cpp:85`)
- [ ] Load an own language file, by typing loadlang in settings, and see what is wrong in it (M4, `lang/lang_cloud_manager.cpp:527`)
- [ ] See names of currencies in the chosen language (M4, `platform/mac/specific_mac.mm:584`)

## Spelling

- [ ] See misspelled words and take a suggestion from their menu (M4, `chat_helpers/spellchecker_common.cpp:725`)
- [ ] Add a word to the own dictionary from its menu (M4, `chat_helpers/spellchecker_common.cpp:726`)
- [ ] Remove a word from the own dictionary from its menu (M4, `chat_helpers/spellchecker_common.cpp:727`)
- [ ] Ignore a misspelled word from its menu (M4, `chat_helpers/spellchecker_common.cpp:728`)
- [ ] Switch the check of spelling (M4, `settings/sections/settings_advanced.cpp:996`)
- [ ] Use the text replacements of the system while typing (M4, `settings/sections/settings_advanced.cpp:623`)

## Settings of translation

- [ ] Show or hide the Translate button in the menu of messages (M4, `boxes/language_box.cpp:1566`)
- [ ] Offer to translate entire chats with a bar (Premium) (M4, `boxes/language_box.cpp:1622`)
- [ ] Choose the languages that are never offered for translation, at least one (M4, `boxes/language_box.cpp:1664`)
- [ ] Translate with the translation of the Mac instead of Telegram (M4, `boxes/language_box.cpp:1593`)
- [ ] Translate messages through Telegram (M4, `lang/translate_mtproto_provider.cpp:104`)
- [ ] Translate on the Mac itself with the translation of macOS (M4, `platform/mac/translate_provider_mac.mm:56`)
- [ ] Translate messages through an own service at an address (experimental option) (M4, `lang/translate_url_provider.cpp:184`)
- [ ] Have languages of the keyboard known for translation and emoji suggestions (M4, `platform/mac/specific_mac.mm:613`)

## Translating a message

- [ ] Translate the text of a message in a box from its menu (M4, `history/history_inner_widget.cpp:3790`)
- [ ] Translate the selected text or the selected messages (M4, `history/view/history_view_context_menu.cpp:1935`)
- [ ] Translate a rich message or article with its layout (M4, `boxes/translate_box.cpp:227`)
- [ ] Translate the transcription of a voice message together with its caption (M4, `history/view/history_view_context_menu.cpp:2011`)
- [ ] Translate a poll with its options (M4, `history/view/history_view_context_menu.cpp:2486`)
- [ ] Choose another language for a translation, with a search; the choice is kept (M4, `boxes/translate_box.cpp:493`)
- [ ] Show the whole original text above its translation (M4, `boxes/translate_box_content.cpp:167`)
- [ ] Select a part of a translation (M4, `boxes/translate_box_content.cpp:190`)
- [ ] Copy a translation, unless copying is not allowed in the chat (M4, `boxes/translate_box_content.cpp:89`)
- [ ] See that a language pack of the system is missing for a translation (M4, `boxes/translate_box_content.cpp:217`)

## Translating a chat

- [ ] Translate the whole chat with the bar above it, message by message (M4, `history/view/history_view_translate_bar.cpp:286`)
- [ ] Show the original of a translated chat again (M4, `history/view/history_view_translate_bar.cpp:389`)
- [ ] Return to the original of a channel that is translated by itself (M4, `history/view/history_view_translate_bar.cpp:385`)
- [ ] Open the menu of the translation bar (M4, `history/view/history_view_translate_bar.cpp:308`)
- [ ] Choose the language into which a chat is translated (M4, `history/view/history_view_translate_bar.cpp:453`)
- [ ] Never translate from one language, by the menu of the bar (M4, `history/view/history_view_translate_bar.cpp:474`)
- [ ] Change the list of languages that are not translated from the note about it (M4, `history/view/history_view_translate_bar.cpp:533`)
- [ ] Hide the translation bar of one chat (M4, `history/view/history_view_translate_bar.cpp:484`)
- [ ] Bring back the hidden translation bar by the note, which a right click closes (M4, `history/view/history_view_translate_bar.cpp:555`)
- [ ] Turn translation of a chat on again from its menu after hiding it (Premium) (M4, `window/window_peer_menu.cpp:1145`)
- [ ] Read who translates the messages, by a row in the menu of the bar (M4, `history/view/history_view_translate_bar.cpp:513`)
