# stars

Stars, paid messages, paid media, subscriptions, earnings.

- Milestone M5, 120 abilities, about 30,000 lines in the original
- Needs [payments](payments.md), [reactions](reactions.md)
- Most of it in the original: `info/channel_statistics/earn/info_channel_earn_list.cpp`, `settings/settings_credits_graphics.cpp`, `settings/sections/settings_credits.cpp`, `info/bot/starref/info_bot_starref_common.cpp`, `info/bot/starref/info_bot_starref_join_widget.cpp`

## Balance and payments

- [ ] See the own balance of Stars, or of Grams, on its page in the settings (M5, `settings/sections/settings_credits.cpp:637`)
- [ ] Buy a package of Stars on the page or in a box, with more packages on request (M5, `settings/sections/settings_credits.cpp:603`)
- [ ] Read the terms of Stars (M5, `settings/settings_credits_graphics.cpp:835`)
- [ ] Buy missing Stars when they are too few for a gift, message, reaction or payment (M5, `settings/settings_credits_graphics.cpp:3377`)
- [ ] See that the balance is already enough when a top-up link asks for fewer Stars (M5, `core/local_url_handlers.cpp:1703`)
- [ ] See examples of what Stars buy by clicking a hint (M5, `core/local_url_handlers.cpp:1360`)
- [ ] Add Grams on Fragment from the page of the balance (M5, `settings/sections/settings_credits.cpp:590`)
- [ ] See the balance in the box of an offer and add Stars or Grams when they are too few (M5, `history/view/controls/history_view_suggest_options.cpp:705`)
- [ ] Gift Stars: choose a frequent contact or another person, then a package (M5, `settings/sections/settings_credits.cpp:1089`)
- [ ] Open the details of gifted Stars from the message (M5, `history/view/media/history_view_premium_gift.cpp:342`)
- [ ] Pay a bot or an invoice with Stars (M5, `boxes/send_credits_box.cpp:207`)
- [ ] Open the terms of a purchase with Stars (M5, `boxes/send_credits_box.cpp:107`)
- [ ] See that a bot refused a payment with Stars or did not answer in time (M5, `boxes/send_credits_box.cpp:437`)
- [ ] See the receipt of a payment with Stars (M5, `payments/payments_non_panel_process.cpp:143`)

## Transactions and subscriptions

- [ ] Look through all, incoming or outgoing transactions of Stars and Grams (M5, `settings/sections/settings_credits.cpp:420`)
- [ ] See what each star payment was for: reaction, paid messages, giveaway, commission (M5, `ui/effects/credits_graphics.cpp:541`)
- [ ] See where Stars came from: App Store, Google Play, Fragment, ads, a bot (M5, `ui/effects/credits_graphics.cpp:321`)
- [ ] Open the details of a transaction of oneself, a channel or a bot (M5, `settings/sections/settings_credits.cpp:429`)
- [ ] See a refund of a payment (M5, `settings/settings_credits_graphics.cpp:3211`)
- [ ] Open the message that belongs to a Stars transaction (M5, `boxes/gift_premium_box.cpp:2034`)
- [ ] Copy the ID of a Stars transaction (M5, `boxes/gift_premium_box.cpp:2147`)
- [ ] Open the link of a transaction on the blockchain (M5, `boxes/gift_premium_box.cpp:2182`)
- [ ] Change the fee for incoming messages from a transaction (M5, `settings/settings_credits_graphics.cpp:2182`)
- [ ] See the list of subscriptions paid with Stars and until when they last (M5, `settings/sections/settings_credits.cpp:264`)
- [ ] Open a subscription: since when it runs, when it renews or ends (M5, `settings/sections/settings_credits.cpp:277`)
- [ ] Cancel a subscription paid with Stars (M5, `settings/settings_credits_graphics.cpp:2506`)
- [ ] Renew a cancelled subscription (M5, `settings/settings_credits_graphics.cpp:2543`)
- [ ] Pay again for an ended subscription and join its channel again (M5, `settings/settings_credits_graphics.cpp:2545`)
- [ ] Be warned that stars run out for a subscription (M5, `dialogs/suggestions/suggestion_low_credits_subs.cpp:57`)
- [ ] Subscribe to a paid channel from an invite link (M5, `api/api_chat_invite.cpp:198`)
- [ ] See a star on channels with a paid subscription (M5, `dialogs/dialogs_row.cpp:478`)
- [ ] Subscribe to a bot for Stars every month (M5, `boxes/send_credits_box.cpp:197`)
- [ ] See the monthly fee and the income of a paid invite link (M5, `boxes/peers/edit_peer_invite_link.cpp:594`)
- [ ] See the subscription of a person who joined by a paid link, with a link to the terms (M5, `boxes/peers/edit_peer_invite_link.cpp:873`)
- [ ] See history entries for gifts by name: sold, bought, sent, converted, transferred (M5, `ui/effects/credits_graphics.cpp:570`)

## Paid messages

- [ ] See how many Stars a person takes for a message, with a button to buy Stars (M5, `history/view/history_view_about_view.cpp:1111`)
- [ ] See how many Stars a channel takes for a direct message, or that it is free (M5, `history/view/history_view_about_view.cpp:1118`)
- [ ] See in the empty field how many Stars a message or comment costs (M5, `history/view/controls/history_view_compose_controls.cpp:3657`)
- [ ] Confirm the price and pay for a message in a chat that charges Stars (M5, `history/history_widget.cpp:6905`)
- [ ] Turn off the question about the price for this chat (M5, `history/history_item_helpers.cpp:506`)
- [ ] Be told that the price of a message changed, before it is paid (M5, `apiwrap.cpp:731`)
- [ ] See the price in Stars for sending files to a chat that charges for messages (M5, `boxes/send_files_box.cpp:1353`)
- [ ] Have a recording pause for a confirmation of the price before it is sent (M5, `history/view/controls/history_view_voice_record_bar.cpp:3419`)
- [ ] See the price on Send and confirm it when sharing to chats that charge for messages (M5, `boxes/share_box.cpp:773`)
- [ ] See the price on Send in the editor of articles and confirm it (M5, `iv/editor/iv_editor_box.cpp:1900`)
- [ ] Undo paid messages for a moment before they are charged (M5, `history/history_paid_send.cpp:66`)
- [ ] See how many Stars were paid for a message, above it and in the tooltip of the time (M5, `history/view/history_view_message.cpp:1037`)
- [ ] See in a bar above the chat how much a person pays for each message to you (M5, `history/view/history_view_contact_status.cpp:1572`)
- [ ] Let a person write to you for free from that bar, with an optional refund (M5, `history/view/history_view_contact_status.cpp:1634`)
- [ ] Make a link that lets people write to you without paying, lasting or one that expires (M5, `info/profile/info_profile_free_codes.cpp:37`)
- [ ] Revoke a link for free messages and make a new one (M5, `info/profile/info_profile_free_codes.cpp:44`)
- [ ] Charge members of a group Stars for each message and set the price (M5, `boxes/peers/edit_peer_permissions_box.cpp:1279`)
- [ ] Set the price in Stars of direct messages to a channel (M5, `data/data_session.cpp:6267`)
- [ ] See that the price of messages in a group was changed (M5, `history/history_item.cpp:7811`)
- [ ] See the price in Stars on the send button in a chat where messages are paid (M5, `ui/controls/send_button.cpp:85`)

## Paid media

- [ ] Send photos and videos for a price in Stars, in a channel that may do so (M5, `boxes/send_files_box.cpp:298`)
- [ ] See a blurred preview with the price on paid media (M5, `history/view/media/history_view_media.cpp:432`)
- [ ] Unlock paid media of a channel or person by click, after a confirmation (M5, `history/view/media/history_view_media_common.cpp:410`)
- [ ] See one price over a paid album and buy it whole by a click on any item (M5, `history/view/media/history_view_media_grouped.cpp:543`)
- [ ] See a note for whom the Stars went after unlocking paid media (M5, `history/view/media/history_view_media_common.cpp:380`)
- [ ] See paid media open when it was bought on another device (M5, `api/api_views.cpp:58`)
- [ ] See the price that was paid for media in the viewer (M5, `media/view/media_view_overlay_widget.cpp:2311`)
- [ ] Be told that paid media cannot be forwarded to a channel without the right (M5, `history/history_item.cpp:3770`)

## Paid reactions

- [ ] Turn on paid reactions with Stars in a channel, with a link to read more (M5, `boxes/peers/edit_peer_reactions.cpp:929`)
- [ ] See the Stars reaction in a channel before anybody sent it (M5, `history/view/reactions/history_view_reactions.cpp:941`)
- [ ] Add one star by a click on the paid reaction of a post (M5, `history/view/history_view_element.cpp:3101`)
- [ ] Open the box of the paid reaction by a right click on it or from the strip of reactions (M5, `history/history_inner_widget.cpp:585`)
- [ ] Choose with a slider how many Stars to send to a post; see the balance and what was sent (M5, `payments/ui/payments_reaction_box.cpp:599`)
- [ ] Choose as whom your Star reaction is shown (M5, `payments/ui/payments_reaction_box.cpp:125`)
- [ ] Hide your name from the top senders (M5, `payments/ui/payments_reaction_box.cpp:622`)
- [ ] See the top senders of Stars for a post (M5, `payments/ui/payments_reaction_box.cpp:259`)
- [ ] Open a top sender of Stars from the list (M5, `payments/ui/payments_reaction_box.cpp:123`)
- [ ] Open the terms of Star reactions (M5, `payments/ui/payments_reaction_box.cpp:640`)
- [ ] See after sending whether a paid reaction went with a name or anonymously (M5, `history/view/history_view_paid_reaction_toast.cpp:150`)
- [ ] Take back a paid reaction for a few seconds after sending (M5, `history/view/history_view_paid_reaction_toast.cpp:169`)

## Earnings

- [ ] Open the balance and earnings of a channel or bot from its profile, menu or settings (M5, `info/profile/info_profile_actions.cpp:3497`)
- [ ] Open the statistics of the own Stars (M5, `settings/sections/settings_credits.cpp:1071`)
- [ ] Learn how a channel or bot earns money (M5, `info/channel_statistics/earn/info_channel_earn_list.cpp:425`)
- [ ] Copy the link of the page about TON from its menu (M5, `info/channel_statistics/earn/info_channel_earn_list.cpp:88`)
- [ ] See charts of what ads in a channel earned and their impressions, by hours and days (M5, `info/channel_statistics/earn/info_channel_earn_list.cpp:642`)
- [ ] See a chart of the revenue in Stars of a channel or bot (M5, `info/bot/earn/info_bot_earn_list.cpp:151`)
- [ ] See the available, recent and total rewards of a channel or bot (M5, `info/channel_statistics/earn/info_channel_earn_list.cpp:795`)
- [ ] Look through all, incoming or outgoing transactions of a channel or bot, in Grams and Stars (M5, `info/channel_statistics/earn/info_channel_earn_list.cpp:1002`)
- [ ] See the details of a transaction in Grams and copy its address (M5, `info/channel_statistics/earn/info_channel_earn_list.cpp:1274`)
- [ ] Open a TON transaction in a blockchain explorer (M5, `info/channel_statistics/earn/info_channel_earn_list.cpp:1259`)
- [ ] Collect the rewards of a channel in Grams through Fragment (M5, `info/channel_statistics/earn/info_channel_earn_list.cpp:928`)
- [ ] Withdraw own earned Grams to the wallet with the password, or through Fragment (M5, `settings/sections/settings_credits.cpp:1003`)
- [ ] Withdraw all earned Stars or an amount, from the smallest allowed up to the balance, with password (M5, `settings/settings_credits_graphics.cpp:3675`)
- [ ] See when Stars can be withdrawn next (M5, `settings/settings_credits_graphics.cpp:3781`)
- [ ] Buy ads with the Stars that a channel or bot earned (M5, `settings/settings_credits_graphics.cpp:3615`)
- [ ] Copy the link for buying ads (M5, `settings/settings_credits_graphics.cpp:3628`)
- [ ] Turn off ads in an own channel of high enough level (M5, `info/channel_statistics/earn/info_channel_earn_list.cpp:1452`)
- [ ] See a warning that the reward for a paid post is lost when it is deleted early (M5, `boxes/delete_messages_box.cpp:508`)
- [ ] Turn off adverts in a channel from a boost level (M5, `data/data_premium_limits.cpp:288`)

## Affiliate programs

- [ ] Open the affiliate programs for oneself, a channel or a bot from its page of earnings or settings (M5, `settings/sections/settings_credits.cpp:1106`)
- [ ] Browse all affiliate programs that can be joined (M5, `info/bot/starref/info_bot_starref_join_widget.cpp:830`)
- [ ] Sort affiliate programs by profitability, revenue or date (M5, `info/bot/starref/info_bot_starref_join_widget.cpp:777`)
- [ ] Open a program from the list or a bot's profile: commission, duration, daily revenue per user (M5, `info/bot/starref/info_bot_starref_join_widget.cpp:566`)
- [ ] Choose which own account, channel or bot receives the commissions before joining (M5, `info/bot/starref/info_bot_starref_common.cpp:222`)
- [ ] Join an affiliate program and get a referral link (M5, `info/bot/starref/info_bot_starref_common.cpp:701`)
- [ ] Open the terms of affiliate programs (M5, `info/bot/starref/info_bot_starref_common.cpp:706`)
- [ ] See the affiliate programs that you have joined (M5, `info/bot/starref/info_bot_starref_join_widget.cpp:744`)
- [ ] Open a joined program: its link, who gets the commissions, how many people used it (M5, `info/bot/starref/info_bot_starref_join_widget.cpp:548`)
- [ ] Copy the referral link by a click on it, with the button or from the menu (M5, `info/bot/starref/info_bot_starref_common.cpp:483`)
- [ ] Open the app of a joined program from its menu (M5, `info/bot/starref/info_bot_starref_join_widget.cpp:629`)
- [ ] Leave a program and revoke the referral link from the menu, after a confirmation (M5, `info/bot/starref/info_bot_starref_join_widget.cpp:659`)
- [ ] Set up the affiliate program of a bot (M5, `boxes/peers/edit_peer_info_box.cpp:2248`)
- [ ] Set the commission of the affiliate program of your bot (M5, `info/bot/starref/info_bot_starref_setup_widget.cpp:625`)
- [ ] Set how long affiliates earn from a referred user (M5, `info/bot/starref/info_bot_starref_setup_widget.cpp:680`)
- [ ] Look at the affiliate programs of other bots (M5, `info/bot/starref/info_bot_starref_setup_widget.cpp:724`)
- [ ] Start or update the program of the own bot, confirming that it cannot be weakened later (M5, `info/bot/starref/info_bot_starref_setup_widget.cpp:567`)
- [ ] End the program of the own bot after a warning about the consequences (M5, `info/bot/starref/info_bot_starref_setup_widget.cpp:742`)
- [ ] See when a new affiliate program can be started after ending one (M5, `info/bot/starref/info_bot_starref_setup_widget.cpp:550`)
- [ ] Add an own bot without a program to the affiliate programs from the row for it (M5, `info/bot/starref/info_bot_starref_join_widget.cpp:446`)

## Star rating

- [ ] See the level of a person's Star rating on the profile (M5, `ui/controls/stars_rating.cpp:484`)
- [ ] Open what a person's star rating means by a click on the level (M5, `ui/controls/stars_rating.cpp:453`)
- [ ] See how many Stars are left to the next level (M5, `ui/controls/stars_rating.cpp:89`)
- [ ] Switch between the rating now and the one with pending stars (M5, `ui/controls/stars_rating.cpp:301`)
- [ ] See that a rating is negative and why (M5, `ui/controls/stars_rating.cpp:262`)
- [ ] Read what raises and lowers the star rating (M5, `ui/controls/stars_rating.cpp:354`)
