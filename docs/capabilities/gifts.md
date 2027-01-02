# gifts

Giving, receiving and upgrading gifts, collections, wearing them.

- Milestone M5, 101 abilities, about 23,000 lines in the original
- Needs [stars](stars.md), [profile](profile.md)
- Most of it in the original: `boxes/star_gift_box.cpp`, `info/peer_gifts/info_peer_gifts_widget.cpp`, `info/peer_gifts/info_peer_gifts_common.cpp`, `settings/settings_credits_graphics.cpp`, `boxes/star_gift_preview_box.cpp`

## Sending a gift

- [ ] Send a gift from the menu of a person, or of a channel that accepts gifts (M5, `window/window_peer_menu.cpp:1747`)
- [ ] Send a gift from the profile (M5, `info/profile/info_profile_top_bar.cpp:1463`)
- [ ] Send a gift to a channel with the button at its bottom (M5, `history/history_widget.cpp:3150`)
- [ ] Send a gift with the button in the field, on a birthday or if the other person turned it on (M5, `history/history_widget.cpp:4407`)
- [ ] See birthdays of contacts above the chats, send a gift from there or dismiss the reminder (M5, `dialogs/suggestions/suggestion_birthday_contacts.cpp:59`)
- [ ] Pick who gets a gift from the contacts, with a search (M5, `boxes/star_gift_box.cpp:2425`)
- [ ] See contacts with a birthday first when choosing who gets a gift (M5, `boxes/star_gift_box.cpp:2025`)
- [ ] See frequent contacts when choosing who gets a gift (M5, `boxes/star_gift_box.cpp:2027`)
- [ ] Buy a gift for oneself (M5, `boxes/star_gift_box.cpp:2019`)
- [ ] Send a message to a person from the menu of the gift recipient list (M5, `boxes/star_gift_box.cpp:1824`)
- [ ] Open a short profile from the menu of the gift recipient list (M5, `boxes/star_gift_box.cpp:1828`)
- [ ] Open the profile of the recipient from the gift page (M5, `boxes/star_gift_box.cpp:1737`)
- [ ] Show all gifts, own gifts, or only collectibles when sending (M5, `boxes/star_gift_box.cpp:886`)
- [ ] Send an own collectible gift from the tab of own gifts (M5, `boxes/star_gift_box.cpp:4749`)
- [ ] Give Telegram Premium for several months, paid with money or with Stars (M5, `boxes/star_gift_box.cpp:1761`)
- [ ] Open what Premium and what Stars are from the gift page (M5, `boxes/star_gift_box.cpp:1756`)
- [ ] See that a person accepts no gifts, no gifts of this kind, or no comments with them (M5, `boxes/star_gift_box.cpp:2559`)
- [ ] See that a gift is only for Premium users, and subscribe (M5, `boxes/star_gift_box.cpp:4781`)
- [ ] See until when a gift is locked and why (M5, `boxes/star_gift_box.cpp:1510`)
- [ ] See how many of a limited gift are left and sold, and how many you may still buy (M5, `boxes/star_gift_box.cpp:1444`)
- [ ] See facts about a sold out gift (M5, `boxes/star_gift_box.cpp:1343`)
- [ ] Add a message with emoji and formatting, if the person accepts messages (M5, `boxes/star_gift_box.cpp:5164`)
- [ ] See a preview of a gift message as it will look in the chat (M5, `boxes/star_gift_box.cpp:5150`)
- [ ] Hide the own name on a sent gift (M5, `boxes/star_gift_box.cpp:5213`)
- [ ] Pay in advance for the upgrade of a gift that is being sent (M5, `boxes/star_gift_box.cpp:1382`)
- [ ] Buy a gift for Stars, then see what was spent and how many more can be sent (M5, `boxes/star_gift_box.cpp:5291`)

## Gifts in a chat

- [ ] See in the chat that a gift was sent or received, and open it (M5, `history/history_item.cpp:7585`)
- [ ] See how many copies of a limited gift there are, and in its details how many are left (M5, `history/view/media/history_view_premium_gift.cpp:407`)
- [ ] Unpack a gift whose upgrade the sender paid for (M5, `history/view/media/history_view_premium_gift.cpp:284`)
- [ ] See that a gift was refunded, or was burned and cannot be opened (M5, `history/view/media/history_view_premium_gift.cpp:397`)
- [ ] See in the chat that a gift was upgraded or crafted, or was transferred and to whom (M5, `history/history_item.cpp:7718`)
- [ ] See a collectible in the chat with its model, symbol, backdrop and message, and open it (M5, `history/view/media/history_view_unique_gift.cpp:582`)
- [ ] Open the author of a gift from "released by", in the chat and in its details (M5, `history/view/media/history_view_premium_gift.cpp:367`)
- [ ] Send another gift to a person from the menu of the message about a sent gift (M5, `history/view/history_view_context_menu.cpp:2458`)
- [ ] Send a gift in return, from the menu of a received gift's message or from its details (M5, `history/view/history_view_context_menu.cpp:2459`)
- [ ] Open a collectible from its link or link preview (M5, `history/view/media/history_view_web_page.cpp:172`)
- [ ] Open a collection of gifts from its link preview (M5, `history/view/media/history_view_web_page.cpp:212`)

## Details of a gift

- [ ] See who sent a gift and when, or that the sender is hidden, and open the chat (M5, `boxes/star_gift_box.cpp:2743`)
- [ ] Open a small card of the person named in the details, with the emoji status (M5, `ui/controls/table_rows.cpp:290`)
- [ ] Get a hint for a value in the details by its question mark (M5, `ui/controls/table_rows.cpp:502`)
- [ ] See model, symbol and backdrop with their rarity: percent, uncommon, rare, epic, legendary (M5, `boxes/star_gift_cover_box.cpp:1066`)
- [ ] See the value of a collectible: first price, last sale, lowest and average market price (M5, `settings/settings_credits_graphics.cpp:2827`)
- [ ] Hide a gift from the profile or show it, from its menu or its details (M5, `settings/settings_credits_graphics.cpp:1265`)
- [ ] Convert a received gift to Stars, after a confirmation and within the time allowed (M5, `settings/settings_credits_graphics.cpp:250`)
- [ ] Delete a gift that is not upgraded, after a confirmation (M5, `settings/settings_credits_graphics.cpp:367`)
- [ ] Copy the link of a collectible gift (M5, `settings/settings_credits_graphics.cpp:1245`)
- [ ] Share a collectible gift (M5, `settings/settings_credits_graphics.cpp:1255`)
- [ ] Set a collectible gift as the theme of a chat (M5, `settings/settings_credits_graphics.cpp:1279`)
- [ ] Remove the sender and the original text from a collectible, for Stars (M5, `boxes/gift_premium_box.cpp:1537`)
- [ ] Transfer a collectible to another person, after a confirmation with the price in Stars, if any (M5, `settings/settings_credits_graphics.cpp:1344`)
- [ ] See in how long a gift can be transferred (M5, `boxes/transfer_gift_box.cpp:2218`)
- [ ] Open the short page of a giver or receiver from the details of a gift (M5, `boxes/gift_premium_box.cpp:1876`)
- [ ] Set a collectible gift as the theme of a chosen chat (M5, `boxes/transfer_gift_box.cpp:1898`)

## Upgrading

- [ ] Upgrade an own gift to a collectible, and see that it was upgraded (M5, `boxes/star_gift_box.cpp:4270`)
- [ ] Pay for the upgrade of another person's gift (M5, `boxes/star_gift_box.cpp:4202`)
- [ ] See what an upgraded gift offers, also before paying for the upgrade (M5, `boxes/premium_preview_box.cpp:945`)
- [ ] Keep the sender's name and comment on an upgraded gift (M5, `boxes/star_gift_box.cpp:4152`)
- [ ] See how the price of an upgrade falls, with a countdown to the next lower price (M5, `boxes/star_gift_box.cpp:4372`)
- [ ] Skip the animation of an upgrade (M5, `boxes/star_gift_box.cpp:3697`)
- [ ] Sell a gift right after its upgrade (M5, `boxes/star_gift_box.cpp:3553`)
- [ ] Go on to upgrade the next gift (M5, `settings/settings_credits_graphics.cpp:2677`)
- [ ] Browse all models, backdrops and symbols of a gift, also before upgrading it (M5, `boxes/star_gift_preview_box.cpp:1611`)
- [ ] Combine a chosen model, symbol and backdrop in a preview (M5, `boxes/star_gift_preview_box.cpp:1135`)
- [ ] Watch random combinations of a collectible (M5, `boxes/star_gift_preview_box.cpp:1542`)
- [ ] Switch between primary and craftable models of a collectible (M5, `boxes/star_gift_preview_box.cpp:1180`)

## Wearing

- [ ] Wear a collectible as the own emoji status; needs Premium (M5, `boxes/star_gift_box.cpp:2938`)
- [ ] Take off a worn gift (M5, `settings/settings_credits_graphics.cpp:1361`)
- [ ] Wear a collectible as a channel, if its level is high enough (M5, `boxes/star_gift_box.cpp:2905`)

## Gifts on a profile

- [ ] See the gifts of a user or channel, with the latest ones on the tab (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:2725`)
- [ ] Open your gifts from the stories page (M5, `info/stories/info_stories_inner_widget.cpp:505`)
- [ ] Open a gift pinned at the top of a profile (M5, `info/profile/info_profile_top_bar.cpp:3726`)
- [ ] Open the details of a gift on a profile (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1309`)
- [ ] Use the menu of a gift in the list of gifts (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1246`)
- [ ] See on a card that a gift is on sale, limited, sold out, for auction or needs Premium (M5, `info/peer_gifts/info_peer_gifts_common.cpp:1261`)
- [ ] See the number of a gift or its supply on its card (M5, `info/peer_gifts/info_peer_gifts_common.cpp:1284`)
- [ ] See which own gifts are hidden from the profile (M5, `info/peer_gifts/info_peer_gifts_common.cpp:1039`)
- [ ] Pin a collectible to the top of the profile (M5, `settings/settings_credits_graphics.cpp:1205`)
- [ ] Unpin a gift (M5, `settings/settings_credits_graphics.cpp:1196`)
- [ ] Choose which pinned gift to replace when the limit is reached (M5, `settings/settings_credits_graphics.cpp:1211`)
- [ ] Reorder pinned gifts by dragging (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:2013`)
- [ ] Sort the gifts of a profile by date or by value (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1832`)
- [ ] Show or leave out gifts that are not limited (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1881`)
- [ ] Show or leave out limited gifts (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1891`)
- [ ] Show or leave out gifts that can be upgraded (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1902`)
- [ ] Show or leave out unique gifts (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1913`)
- [ ] Show or leave out displayed gifts, as the owner or an admin who may post (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1928`)
- [ ] Show or leave out hidden gifts, as the owner or an admin who may post (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1936`)
- [ ] Clear all filters when no gifts match (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1338`)
- [ ] Manage a channel's gifts if you may post in it (M5, `data/data_peer.cpp:767`)
- [ ] Transfer a channel's gifts only as its owner (M5, `data/data_peer.cpp:774`)
- [ ] Turn on notices about new gifts of an own channel (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:2664`)

## Collections

- [ ] Show gifts of one collection by its tab (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1592`)
- [ ] Create a named collection from the last tab or the menu of the page, up to a limit (M5, `info/peer_gifts/info_peer_gifts_collections.cpp:38`)
- [ ] Put a gift into a collection from its menu (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1238`)
- [ ] Take a gift out of the opened collection (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1257`)
- [ ] Add or remove several gifts of a collection at once, also from an empty collection (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1423`)
- [ ] Reorder gifts in a collection by dragging (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:2007`)
- [ ] Share the link of a collection of gifts, if the owner has a username (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1061`)
- [ ] Rename a collection of gifts (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1065`)
- [ ] Reorder collections by dragging their tabs; start and end this from their menu (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1070`)
- [ ] Delete a collection from the menu of its tab, after a confirmation (M5, `info/peer_gifts/info_peer_gifts_widget.cpp:1114`)
