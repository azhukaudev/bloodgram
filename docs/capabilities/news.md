# news

News feed.

- Milestone M5, 66 abilities, about 16,000 lines in the original
- Needs [chatlist](chatlist.md), [chat](chat.md), [language](language.md)
- Most of it in the original: `dialogs/dialogs_news_list.cpp`, `dialogs/ui/dialogs_news_row.cpp`, `dialogs/dialogs_news_section.cpp`, `dialogs/dialogs_news_interests.cpp`, `api/api_news_feed.cpp`

## Opening the feed

- [ ] Open the news feed from the main menu, when the server allows it (M5, `window/window_main_menu.cpp:767`)
- [ ] Open the news feed in its own window from the menu of its row (M5, `window/window_main_menu.cpp:785`)
- [ ] Go back from the feed to where one was (M5, `dialogs/dialogs_news_section.cpp:288`)
- [ ] Read recommended posts in the tab "For You" (M5, `dialogs/dialogs_news_section.cpp:609`)
- [ ] Read posts of the added channels in the tab "Added" (M5, `dialogs/dialogs_news_section.cpp:610`)
- [ ] Keep the chosen tab of the feed on all devices (M5, `api/api_news_settings.cpp:308`)
- [ ] Open the menu of the feed (M5, `dialogs/dialogs_news_section.cpp:310`)
- [ ] Search in the feed from its menu, and cancel the search (M5, `dialogs/dialogs_news_section.cpp:499`)
- [ ] Open the settings of the feed from its menu (M5, `dialogs/dialogs_news_section.cpp:503`)
- [ ] Leave the search or the feed with Escape (M5, `dialogs/dialogs_news_section.cpp:1037`)

## Reading posts

- [ ] Have more posts load near the end of the feed (M5, `dialogs/dialogs_news_list.cpp:2274`)
- [ ] See why the feed is empty: no posts, no recommendations, nothing found (M5, `dialogs/dialogs_news_list.cpp:2169`)
- [ ] See that there are new posts above and jump to them (M5, `dialogs/dialogs_news_section.cpp:834`)
- [ ] Scroll the feed by a page with Page Up and Page Down (M5, `dialogs/dialogs_news_section.cpp:750`)
- [ ] Have posts marked as read while they scroll by, with the place kept on all devices (M5, `dialogs/dialogs_news_list.cpp:2459`)
- [ ] Have views and ratings of posts sent to the server, later when there is no connection (M5, `api/api_feed_events.cpp:288`)
- [ ] Switch the feed between short and full posts with a button (M5, `dialogs/dialogs_news_section.cpp:298`)
- [ ] Show the rest of a long post in place (M5, `dialogs/dialogs_news_list.cpp:2767`)
- [ ] Open a post in its channel by a click (M5, `dialogs/dialogs_news_list.cpp:2929`)
- [ ] See how long ago a post came out (M5, `dialogs/ui/dialogs_news_row.cpp:908`)
- [ ] See from whom a post was forwarded (M5, `dialogs/ui/dialogs_news_row.cpp:269`)
- [ ] See hidden media of a post under a spoiler (M5, `dialogs/ui/dialogs_news_row.cpp:1920`)
- [ ] Block screenshots while protected posts are shown (M5, `dialogs/dialogs_news_section.cpp:627`)
- [ ] Have posts translated by themselves as they show, and see that one is being translated (M5, `dialogs/dialogs_news_translate.cpp:253`)
- [ ] See from which language a post was translated (M5, `dialogs/ui/dialogs_news_row.cpp:374`)

## Menu of a post

- [ ] Mark a post as interesting (M5, `dialogs/dialogs_news_list.cpp:2811`)
- [ ] Mark a post as not interesting, which hides it (M5, `dialogs/dialogs_news_list.cpp:2816`)
- [ ] Rate a post by swiping it (M5, `dialogs/dialogs_news_list.cpp:2031`)
- [ ] Undo hiding a post, on the card in its place (M5, `dialogs/dialogs_news_hidden_card.cpp:210`)
- [ ] Hide all posts of the channel from that card, up to a limit of hidden channels (M5, `dialogs/dialogs_news_hidden_card.cpp:215`)
- [ ] See fewer posts like the hidden one, from that card (M5, `dialogs/dialogs_news_hidden_card.cpp:218`)
- [ ] Stop translating a language from the menu of a post (M5, `dialogs/dialogs_news_list.cpp:2827`)
- [ ] Undo a language left untranslated or open its settings from the note (M5, `dialogs/dialogs_news_list.cpp:1900`)
- [ ] Copy the link of a post in the feed (M5, `dialogs/dialogs_news_list.cpp:2845`)
- [ ] Unsubscribe from the channel of a post after a question (M5, `dialogs/dialogs_news_list.cpp:2869`)
- [ ] Forward a post of the feed (M5, `dialogs/dialogs_news_list.cpp:2860`)

## Advertisements

- [ ] See sponsored posts in the feed and open them (M5, `dialogs/dialogs_news_ad.cpp:339`)
- [ ] Hide or report a sponsored post from its menu (M5, `dialogs/dialogs_news_ad.cpp:345`)
- [ ] Copy the text of an advertisement in the feed (M5, `menu/menu_sponsored.cpp:530`)
- [ ] Read about advertisements in the feed and open the site to place one (M5, `menu/menu_sponsored.cpp:536`)

## Offers inside the feed

- [ ] Choose interests on a card in the feed and save them with a button (M5, `dialogs/dialogs_news_interests.cpp:401`)
- [ ] Be asked once which archived channels and folders feed the news (M5, `dialogs/dialogs_news_sources.cpp:116`)
- [ ] Accept the offer to translate posts (M5, `dialogs/dialogs_news_interests.cpp:739`)
- [ ] Put off the offer to translate posts (M5, `dialogs/dialogs_news_interests.cpp:744`)

## Settings of the feed

- [ ] Choose interests (M5, `settings/sections/settings_news.cpp:210`)
- [ ] Choose the language posts are translated to (M5, `settings/sections/settings_news.cpp:289`)
- [ ] Translate posts (M5, `settings/sections/settings_news.cpp:303`)
- [ ] Choose languages that are not translated, from a list that can show more (M5, `settings/sections/settings_news.cpp:321`)
- [ ] Show posts in the expanded form, on all devices (M5, `settings/sections/settings_news.cpp:383`)
- [ ] Include archived channels (M5, `settings/sections/settings_news.cpp:440`)
- [ ] Choose folders whose channels show in the feed (M5, `settings/sections/settings_news.cpp:492`)
- [ ] Save the settings of the feed, or see an error when they cannot be saved (M5, `dialogs/dialogs_news_interests.cpp:885`)
- [ ] Open the list of channels hidden from the feed (M5, `settings/sections/settings_news.cpp:350`)
- [ ] Search the hidden channels (M5, `settings/sections/settings_news_hidden_channels.cpp:236`)
- [ ] Open a hidden channel by a click or from its menu (M5, `settings/sections/settings_news_hidden_channels.cpp:173`)
- [ ] Show a hidden channel in the feed again, by its button or menu (M5, `settings/sections/settings_news_hidden_channels.cpp:177`)

## Channels in News

- [ ] Add a channel to News instead of the list of chats, from its page (M5, `info/profile/info_profile_actions.cpp:3246`)
- [ ] Add a channel to News from the bar under it (M5, `history/view/controls/history_view_channel_bar.cpp:571`)
- [ ] Add the channel of an article to News (M5, `iv/iv_cached_media.cpp:978`)
- [ ] Take the offer "Add to Chats", shown for a few seconds after adding a channel to News (M5, `history/view/controls/history_view_channel_bar.cpp:563`)
- [ ] Move a channel from News to the list of chats, from the menu of the bar (M5, `history/view/controls/history_view_channel_bar.cpp:239`)
- [ ] Remove a channel from News, from the menu of the bar (M5, `history/view/controls/history_view_channel_bar.cpp:245`)
- [ ] Confirm before removing a private channel from News, as its posts are lost (M5, `history/view/controls/history_view_channel_bar.cpp:219`)
- [ ] Remove a channel from the list of chats and keep it in News, from the menu of the bar (M5, `history/view/controls/history_view_channel_bar.cpp:285`)
- [ ] Turn the notifications of a joined channel on or off from the menu of the bar (M5, `history/view/controls/history_view_channel_bar.cpp:266`)
- [ ] Archive or unarchive a joined channel from the menu of the bar (M5, `history/view/controls/history_view_channel_bar.cpp:274`)
