# premium

Premium, boosts, giveaways, limits.

- Milestone M5, 122 abilities, about 29,000 lines in the original
- Needs [settings](settings.md), [links](links.md), [emoji](emoji.md)
- Most of it in the original: `settings/sections/settings_premium.cpp`, `info/channel_statistics/boosts/create_giveaway_box.cpp`, `api/api_premium.cpp`, `boxes/peers/replace_boost_box.cpp`, `boxes/premium_preview_box.cpp`

## Getting Premium

- [ ] Subscribe to Premium (M5, `settings/sections/settings_premium.cpp:1545`)
- [ ] Choose how many months of Premium to buy, with the discount (M5, `settings/sections/settings_premium.cpp:1106`)
- [ ] See each Premium feature in a moving preview, change with arrows or keys, and open its page (M5, `settings/sections/settings_premium.cpp:1159`)
- [ ] See the list of limits that Premium doubles (M5, `boxes/premium_preview_box.cpp:1551`)
- [ ] See the list of features Premium adds to stories (M5, `boxes/premium_preview_box.cpp:1700`)
- [ ] See that the account already has Premium, bought or as a gift (M5, `settings/sections/settings_premium.cpp:1331`)
- [ ] See that Premium cannot be bought in this place (M5, `settings/sections/settings_premium.cpp:1655`)
- [ ] See a message when Premium starts (M5, `window/window_session_controller.cpp:2632`)
- [ ] Be warned that Premium was not paid and will end (M5, `dialogs/suggestions/suggestion_premium_grace.cpp:36`)
- [ ] Be offered above the chats to get, upgrade to yearly or restore Premium, with the discount (M5, `dialogs/suggestions/suggestion_premium_offer.cpp:63`)

## Where Premium is needed

- [ ] Open Premium from a notice about a locked feature (M5, `settings/sections/settings_premium.cpp:1761`)
- [ ] See that only Premium users may write to a person: empty chat, field, sharing; get it there (M5, `history/view/history_view_about_view.cpp:1084`)
- [ ] See that a custom emoji or sticker needs Premium: in a message, the field, a topic icon (M5, `history/view/history_view_sticker_toast.cpp:249`)
- [ ] Unlock an emoji pack that needs Premium, from its box or from the panel (M5, `boxes/sticker_set_box.cpp:995`)
- [ ] See the Premium offer when choosing a reaction that needs Premium (M5, `history/history_inner_widget.cpp:591`)
- [ ] See that tags in Saved Messages need Premium, and open the page about them (M5, `history/view/reactions/history_view_reactions_selector.cpp:1482`)
- [ ] See that rich formatting of typed or pasted text needs Premium (M5, `chat_helpers/rich_paste_toast.cpp:145`)
- [ ] Be offered Premium when applying a name colour (M5, `boxes/peers/edit_peer_color_box.cpp:2069`)
- [ ] See the Premium offer when turning on folder tags without it (M5, `settings/sections/settings_folders.cpp:1062`)
- [ ] Buy Premium to be able to add people who limit invitations (M5, `boxes/peers/add_participants_box.cpp:264`)
- [ ] See up to 10 similar channels or bots, or 100 with Premium, with an offer below them (M5, `info/similar_peers/info_similar_peers_widget.cpp:161`)
- [ ] See when a person with hidden last seen was online, by sharing yours or with Premium (M5, `info/profile/info_profile_top_bar.cpp:3461`)

## Emoji status

- [ ] Choose an emoji status by clicking the badge in settings (M5, `settings/sections/settings_main.cpp:221`)
- [ ] Set an emoji status from the panel; needs Premium (M5, `info/profile/info_profile_emoji_status_panel.cpp:309`)
- [ ] Search an emoji status by words or groups (M5, `chat_helpers/emoji_list_widget.cpp:657`)
- [ ] Set an emoji status for an hour, 8 hours, a day, a week or an own time, from an emoji's menu (M5, `info/profile/info_profile_emoji_status_panel.cpp:305`)
- [ ] Set a custom emoji from a message, a pack or the panel as your status, with Premium (M5, `menu/menu_emoji_status.cpp:80`)
- [ ] Remove a custom emoji that is your status now, from its menu (M5, `menu/menu_emoji_status.cpp:81`)
- [ ] Take back a change of emoji status from the message that tells of it (M5, `menu/menu_emoji_status.cpp:53`)
- [ ] Learn about another person's emoji status by a click on it, and unlock statuses from there (M5, `history/view/history_view_message.cpp:4589`)
- [ ] Open the emoji pack of another user's status (M5, `settings/sections/settings_premium.cpp:954`)
- [ ] See the Premium offer when a bot asks to set an emoji status (M5, `inline_bots/bot_attach_web_view.cpp:571`)
- [ ] Set an emoji status from the main menu, with Premium (M5, `window/window_main_menu.cpp:633`)
- [ ] Choose an emoji status from the recent ones (M5, `data/data_emoji_statuses.cpp:68`)
- [ ] Choose a collectible gift as emoji status (M5, `data/data_emoji_statuses.cpp:88`)

## Sponsored messages

- [x] See sponsored messages in a channel, between the posts and at the end (M5, `data/components/sponsored_messages.cpp:146`)
- [x] Open the page or chat of a sponsored message (M5, `data/components/sponsored_messages.cpp:810`)
- [x] Report a sponsored message and choose the reason (M5, `data/components/sponsored_messages.cpp:834`)
- [ ] Read what sponsored messages are, and open their privacy policy (M5, `boxes/about_sponsored_box.cpp:27`)
- [ ] Hide a sponsored message, or all of them; needs Premium (M5, `api/api_premium.cpp:846`)
- [ ] Open the photo or video of an ad (M5, `history/view/media/history_view_web_page.cpp:333`)

## Gift codes and giveaways

- [ ] Open gifted Premium from its message (M5, `history/view/media/history_view_premium_gift.cpp:350`)
- [ ] Open a gift code from its message or link preview: what it gives, to whom, from whom (M5, `history/view/media/history_view_premium_gift.cpp:354`)
- [ ] Activate Premium with a gift code (M5, `boxes/gift_premium_box.cpp:1032`)
- [ ] Send a Premium gift link to a friend (M5, `boxes/gift_premium_box.cpp:988`)
- [ ] See that Premium is active already and when a gift link can be used, and share the link (M5, `boxes/gift_premium_box.cpp:901`)
- [ ] See that a gift link was made for somebody else and is not used yet (M5, `boxes/gift_premium_box.cpp:1089`)
- [ ] See in the chat that a giveaway started or ended (M5, `history/history_item.cpp:7307`)
- [ ] See the prizes of a giveaway and the extra prize, in the chat and in the list of chats (M5, `history/view/media/history_view_giveaway.cpp:104`)
- [ ] See who can take part in a giveaway: all or new members, and from which countries (M5, `history/view/media/history_view_giveaway.cpp:165`)
- [ ] Open a channel that takes part in a giveaway (M5, `history/view/media/history_view_giveaway.cpp:184`)
- [ ] See the date when the winners are chosen (M5, `history/view/media/history_view_giveaway.cpp:218`)
- [ ] Read the rules of a giveaway, what is needed and whether you take part, by its button (M5, `history/view/history_view_view_button.cpp:53`)
- [ ] See why you cannot take part: you are an admin, joined too early, or live elsewhere (M5, `boxes/gift_premium_box.cpp:1377`)
- [ ] See that you won in a giveaway, and view the prize (M5, `boxes/gift_premium_box.cpp:1211`)
- [ ] See that the prizes of a giveaway were cancelled (M5, `boxes/gift_premium_box.cpp:1433`)
- [ ] See the winners of a giveaway and how many more there are, and open one (M5, `history/view/media/history_view_giveaway.cpp:275`)
- [ ] See that prizes of a giveaway were not claimed (M5, `history/view/media/history_view_giveaway.cpp:297`)
- [ ] Go to the giveaway from the message with its results (M5, `history/view/media/history_view_giveaway.cpp:268`)
- [ ] See when a gift link was used, or that it has expired or is broken (M5, `boxes/gift_premium_box.cpp:1002`)

## Making a giveaway

- [ ] Open getting boosts by gifts from the page of boosts (M5, `info/channel_statistics/boosts/info_boosts_inner_widget.cpp:246`)
- [ ] Start a giveaway of Premium with random winners (M5, `info/channel_statistics/boosts/create_giveaway_box.cpp:323`)
- [ ] Give Premium to chosen subscribers to get boosts (M5, `info/channel_statistics/boosts/create_giveaway_box.cpp:323`)
- [ ] Go back from chosen people to random winners (M5, `info/channel_statistics/boosts/create_giveaway_box.cpp:425`)
- [ ] Choose the number of winners or prizes of a giveaway (M5, `info/channel_statistics/boosts/create_giveaway_box.cpp:796`)
- [ ] Add channels and groups that people must join, with a warning for private ones (M5, `info/channel_statistics/boosts/create_giveaway_box.cpp:914`)
- [ ] Let all members take part in a giveaway, or only new ones (M5, `info/channel_statistics/boosts/create_giveaway_box.cpp:1014`)
- [ ] Limit a giveaway to people from chosen countries, with a search (M5, `info/channel_statistics/boosts/create_giveaway_box.cpp:984`)
- [ ] Choose how long the given Premium lasts (M5, `info/channel_statistics/boosts/create_giveaway_box.cpp:1080`)
- [ ] Add a prize of your own to a giveaway (M5, `info/channel_statistics/boosts/create_giveaway_box.cpp:1132`)
- [ ] Set when a giveaway ends (M5, `info/channel_statistics/boosts/create_giveaway_box.cpp:1291`)
- [ ] Show the list of winners when a giveaway ends (M5, `info/channel_statistics/boosts/create_giveaway_box.cpp:1347`)
- [ ] See giveaways that are paid already, and start one (M5, `info/channel_statistics/boosts/info_boosts_inner_widget.cpp:386`)
- [ ] Open the boost statistics after starting a giveaway (M5, `info/channel_statistics/boosts/create_giveaway_box.cpp:1497`)
- [ ] Start a giveaway of Stars (M5, `info/channel_statistics/boosts/create_giveaway_box.cpp:516`)
- [ ] Choose how many Stars to give away, with more options on request (M5, `info/channel_statistics/boosts/create_giveaway_box.cpp:692`)
- [ ] Open a prize in Stars from its message (M5, `history/view/media/history_view_premium_gift.cpp:335`)

## Boosts

- [ ] Boost a group or channel from its menu (M5, `window/window_peer_menu.cpp:1356`)
- [ ] Open the boosts of a channel or group from its menu (M5, `window/window_peer_menu.cpp:1388`)
- [ ] Boost a channel or group, or boost it again, from its link, its preview or its menu (M5, `ui/boxes/boost_box.cpp:330`)
- [ ] See how many boosts a channel or group lacks for the next level (M5, `ui/boxes/boost_box.cpp:399`)
- [ ] See how many boosts there are and which features each boost level unlocks (M5, `ui/boxes/boost_box.cpp:128`)
- [ ] See that a chat is boosted by you already, and when you may boost again (M5, `ui/boxes/boost_box.cpp:665`)
- [ ] Choose which of your boosts to move here from other chats; confirm if it is the only one (M5, `boxes/peers/replace_boost_box.cpp:290`)
- [ ] See that boosts need Premium, and open its page (M5, `ui/boxes/boost_box.cpp:706`)
- [ ] See that Premium from a gift cannot be used for boosts (M5, `ui/boxes/boost_box.cpp:694`)
- [ ] See how many more boosts you get for giving Premium to a friend (M5, `ui/boxes/boost_box.cpp:679`)
- [ ] Boost a group to be free of slow mode and limits on writing, from the field or a message (M5, `ui/boxes/boost_box.cpp:407`)
- [ ] Be asked for boosts when a level is too low: stories, look, translation, reactions (M5, `info/channel_statistics/boosts/info_boosts_widget.cpp:109`)
- [ ] See the level, the boosts and how many are missing to the next level on the page of boosts (M5, `info/channel_statistics/boosts/info_boosts_inner_widget.cpp:134`)
- [ ] Copy the link for boosting, from the page of boosts and from the box that boosts (M5, `info/channel_statistics/boosts/info_boosts_inner_widget.cpp:210`)
- [ ] Share the link for boosting (M5, `info/channel_statistics/boosts/info_boosts_inner_widget.cpp:215`)
- [ ] See who boosted a chat and until when, and open the person (M5, `info/channel_statistics/boosts/info_boosts_inner_widget.cpp:421`)
- [ ] Switch between boosts and gifts in the list of boosts (M5, `info/channel_statistics/boosts/info_boosts_inner_widget.cpp:440`)
- [ ] Open the gift code behind a boost (M5, `info/channel_statistics/boosts/info_boosts_inner_widget.cpp:408`)
- [ ] See gifts and giveaways that nobody claimed yet (M5, `data/data_boosts.h:42`)
- [ ] See the boosts of a member next to the name and open the boosts of the group (M5, `history/view/history_view_name_line.cpp:221`)
- [ ] See in the chat who boosted the group (M5, `history/history_item.cpp:7344`)
- [ ] Get voice messages turned into text for all in a group from a boost level (M5, `data/data_premium_limits.cpp:300`)
- [ ] Open the boost statistics from the box that asks for boosts (M5, `ui/boxes/boost_box.cpp:825`)

## Limits

- [ ] See a limit when you reach it, on a scale with the Premium one, and raise it with Premium (M5, `boxes/premium_limits_box.cpp:463`)
- [ ] Pin 5 chats, or 10 with Premium (M5, `data/data_premium_limits.cpp:96`)
- [ ] Pin 100 chats in the archive, or 200 with Premium (M5, `data/data_premium_limits.cpp:108`)
- [ ] Pin 5 chats in Saved Messages, or 100 with Premium (M5, `data/data_premium_limits.cpp:124`)
- [ ] See the limit of pinned topics: 5, for everybody (M5, `boxes/premium_limits_box.cpp:934`)
- [ ] See the limit of joined channels and groups: 500, or 1000 with Premium (M5, `boxes/premium_limits_box.cpp:573`)
- [ ] Leave inactive channels when too many are joined (M5, `boxes/premium_limits_box.cpp:620`)
- [ ] Own 10 public links, or 20 with Premium (M5, `data/data_premium_limits.cpp:136`)
- [ ] Create 10 folders, or 30 with Premium (M5, `data/data_premium_limits.cpp:58`)
- [ ] Put 100 chats in a folder, or 200 with Premium (M5, `data/data_premium_limits.cpp:77`)
- [ ] Create 3 links to a folder, or 20 with Premium (M5, `data/data_premium_limits.cpp:89`)
- [ ] Join 2 shared folders, or 20 with Premium (M5, `data/data_premium_limits.cpp:70`)
- [ ] Write a message of 4096 characters, or 8192 with Premium (M5, `data/data_premium_limits.cpp:155`)
- [ ] Write a caption of 1024 characters, or 2048 with Premium (M5, `data/data_premium_limits.cpp:143`)
- [ ] Send files up to 2 GB, or 4 GB with Premium (M5, `data/data_premium_limits.cpp:169`)
- [ ] Save 200 GIFs, or 400 with Premium (M5, `data/data_premium_limits.cpp:34`)
- [x] Keep 5 favourite stickers, or 10 with Premium (M5, `data/data_premium_limits.cpp:46`)
- [ ] Write a bio of 70 characters, or 140 with Premium (M5, `data/data_premium_limits.cpp:176`)
- [ ] Create 20 bots, or 40 with Premium (M5, `data/data_premium_limits.cpp:193`)
- [ ] Save 5 AI writing styles, or 20 with Premium (M5, `data/data_premium_limits.cpp:200`)
- [ ] Write a story caption of 200 characters, or 2048 with Premium (M5, `data/data_premium_limits.cpp:207`)
- [ ] Have 50 active stories, post 7 a week and 30 a month, or 100, 70 and 300 with Premium (M5, `data/data_premium_limits.cpp:221`)
