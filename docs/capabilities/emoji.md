# emoji

Panel with emoji, stickers and GIFs.

- Milestone M3, 64 abilities, about 18,000 lines in the original
- Needs [compose](compose.md), [media](media.md)
- Most of it in the original: `chat_helpers/emoji_list_widget.cpp`, `chat_helpers/stickers_list_footer.cpp`, `chat_helpers/tabbed_selector.cpp`, `ui/controls/tabbed_search.cpp`, `chat_helpers/emoji_picker_overlay.cpp`

## Open the panel

- [ ] Open the panel of emoji, stickers and GIFs with the button in the field (M3, `history/history_widget.cpp:1763`)
- [x] Open the panel by pointing at its button and close it by leaving (M3, `chat_helpers/tabbed_panel.cpp:291`)
- [ ] Let the panel open only by a click, not by pointing (experimental) (M3, `settings/settings_experimental.cpp:493`)
- [ ] Keep the panel open as a column beside the chat by clicking its button again (M3, `chat_helpers/tabbed_section.cpp:26`)
- [ ] Close the column with the panel (M3, `history/view/controls/history_view_compose_controls.cpp:6394`)
- [x] Switch between emoji, stickers and GIFs with tabs (M3, `chat_helpers/tabbed_selector.cpp:1361`)
- [ ] Switch between emoji, stickers and GIFs with a swipe (M3, `chat_helpers/tabbed_selector.cpp:591`)
- [ ] Go to the top of a tab by clicking it again (M3, `chat_helpers/tabbed_selector.cpp:1386`)
- [ ] Come back to the tab that was open last time (M3, `chat_helpers/tabbed_selector.cpp:1452`)
- [ ] See that stickers or GIFs are not allowed in this chat, in their tab (M3, `chat_helpers/tabbed_selector.cpp:1219`)
- [ ] Open the emoji panel from a button in name and caption fields of boxes (M3, `ui/controls/emoji_button_factory.cpp:112`)

## Pick an emoji

- [x] See recent emoji and emoji by kind: people, nature, food and more (M3, `chat_helpers/emoji_list_widget.cpp:4399`)
- [ ] Insert an emoji from the panel at the cursor, a custom one too (M3, `history/history_widget.cpp:1789`)
  Plain ones are there. Custom ones wait until after 0.0.1, about 250 lines: `messages.getEmojiStickers` as a fifth list in `app/data/stickers.blood`, their packs below the seven kinds in the tab,
  the check for Premium (free in Saved Messages) and the link `addemoji`. `Compose.Insert`, the field and the box of a pack can take them already.
- [x] Jump to a pack or a kind of emoji by clicking its picture in the row (M3, `chat_helpers/stickers_list_footer.cpp:908`)
- [ ] Scroll the row of packs by dragging it (M3, `chat_helpers/stickers_list_footer.cpp:877`)
- [ ] See the names of emoji by pointing at them (M3, `chat_helpers/emoji_list_widget.cpp:4182`)
- [ ] See which emoji pack belongs to the group (M3, `chat_helpers/emoji_list_widget.cpp:2461`)
- [ ] See which emoji packs are made by you (M3, `chat_helpers/emoji_list_widget.cpp:2460`)
- [ ] Open the rest of a pack that is not added and shows only its first rows (M3, `chat_helpers/emoji_list_widget.cpp:2988`)
- [ ] Use the emoji of collectible gifts (M3, `data/stickers/data_stickers.cpp:1137`)
- [x] Move through the emoji with the arrow keys (M3, `chat_helpers/emoji_list_widget_keyboard.cpp:57`)
- [x] Jump to the first and last emoji with Home and End (M3, `chat_helpers/emoji_list_widget_keyboard.cpp:41`)
- [x] Move a page through the emoji with PageUp and PageDown (M3, `chat_helpers/emoji_list_widget_keyboard.cpp:48`)
- [ ] Choose emoji for a sticker or effect from a short row (M3, `chat_helpers/emoji_picker_overlay.cpp:418`)
- [ ] Open the short row of emoji to the full list (M3, `chat_helpers/emoji_picker_overlay.cpp:425`)
- [ ] Close the full list of emoji with Escape (M3, `chat_helpers/emoji_picker_overlay.cpp:666`)
- [ ] Unlock custom and animated emoji with Premium from their preview (M3, `boxes/premium_preview_box.cpp:1228`)

## Skin tones

- [x] Choose one skin tone for all emoji (M3, `chat_helpers/emoji_list_widget.cpp:194`)
- [x] Choose the skin tone of one emoji by holding it (M3, `chat_helpers/emoji_list_widget.cpp:2971`)
- [x] Choose the skin tone of one emoji the first time it is clicked (M3, `chat_helpers/emoji_list_widget.cpp:2968`)

## Menu of an emoji

- [x] Copy an emoji from the panel (M3, `chat_helpers/emoji_list_widget.cpp:2107`)
- [x] Remove an emoji from the recent ones (M3, `chat_helpers/emoji_list_widget.cpp:2133`)
- [x] Clear all recent emoji, after a question (M3, `chat_helpers/emoji_list_widget.cpp:2157`)

## Search in the panel

- [x] Search emoji by words, in the languages of the keyboard and the program; see when none is found (M3, `chat_helpers/emoji_list_widget.cpp:660`)
- [ ] Search by a group such as food, love or approval with a click on its icon, in every tab (M3, `ui/controls/tabbed_search.cpp:351`)
- [ ] Scroll the icons of groups with the wheel or by dragging (M3, `ui/controls/tabbed_search.cpp:785`)
- [ ] Narrow the search to Premium stickers or emoji (M3, `ui/controls/tabbed_search.cpp:530`)
- [ ] Show only one of the found packs by clicking it above the results (M3, `chat_helpers/emoji_list_widget.cpp:3047`)
- [ ] Drag the row of found packs sideways (M3, `chat_helpers/emoji_list_widget.cpp:2958`)
- [ ] Go back from one found pack to all results (M3, `chat_helpers/emoji_list_widget.cpp:3043`)
- [x] Clear the search in the panel with its cross (M3, `ui/controls/tabbed_search.cpp:667`)
- [ ] Leave the search of the panel with the back arrow (M3, `ui/controls/tabbed_search.cpp:670`)
- [x] Leave the search of the panel with Escape (M3, `ui/controls/tabbed_search.cpp:711`)

## GIFs

- [x] Send a GIF from the panel with a click (M3, `history/history_widget.cpp:1797`)
- [ ] Start a caption for a GIF from its menu, or take the typed text as its caption (M3, `chat_helpers/gifs_list_widget.cpp:448`)
- [ ] Search GIFs by words or by groups of feelings, and see when none is found (M3, `chat_helpers/gifs_list_widget.cpp:884`)
- [ ] Send a photo or other result found by an inline bot from the panel (M3, `history/history_widget.cpp:1802`)
- [ ] Save a found GIF to the own ones, from the panel or from results of an inline bot (M3, `chat_helpers/gifs_list_widget.cpp:64`)
- [x] Remove a GIF from the own ones (M3, `chat_helpers/gifs_list_widget.cpp:63`)
- [x] See saved GIFs from other devices, or that there are none yet (M3, `apiwrap.cpp:3671`)
- [x] See saved GIFs without a connection (M3, `storage/storage_account.cpp:2488`)
- [x] Find a GIF that you sent among the saved ones (M3, `data/stickers/data_stickers.cpp:453`)
- [x] See that saved GIFs are full and the oldest one was replaced; Premium keeps more (M3, `data/stickers/data_stickers.cpp:56`)

## Emoji and dice in the chat

- [ ] Click a big animated emoji to play its effect, seen by both sides at the same time in a private chat (M3, `history/view/media/history_view_custom_emoji.cpp:171`)
- [ ] See an emoji effect that the other side starts in a private chat (M3, `api/api_updates.cpp:1320`)
- [ ] See that the other person watches the effect of your emoji (M3, `history/view/history_view_top_bar_widget.cpp:1056`)
- [x] Click an animated emoji without an effect to play it again (M3, `history/view/media/history_view_sticker.cpp:527`)
- [ ] Click a dice, slot machine or other game emoji to see how to send it (M3, `history/view/media/history_view_dice.cpp:38`)
- [ ] See that Premium emoji are free in Saved Messages, with a button to go there (M3, `history/view/history_view_sticker_toast.cpp:229`)

## Settings of emoji

- [ ] Choose the emoji set of the interface (M3, `settings/sections/settings_stickers.cpp:618`)
- [x] Show single emoji large (M3, `settings/sections/settings_stickers.cpp:727`)
- [ ] Replace typed emoticons with emoji (M3, `settings/sections/settings_stickers.cpp:739`)
- [ ] Suggest emoji while typing (M3, `settings/sections/settings_stickers.cpp:751`)
- [ ] Suggest animated emoji while typing (M3, `settings/sections/settings_stickers.cpp:763`)
