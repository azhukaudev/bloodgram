# business

Telegram Business.

- Milestone M5, 90 abilities, about 14,000 lines in the original
- Needs [settings](settings.md), [compose](compose.md), [premium](premium.md)
- Most of it in the original: `settings/business/settings_shortcut_messages.cpp`, `data/business/data_shortcut_messages.cpp`, `settings/business/settings_chatbots.cpp`, `settings/sections/settings_business.cpp`, `settings/business/settings_chat_links.cpp`

## Page of Telegram Business

- [ ] Open the business location (M5, `settings/sections/settings_business.cpp:99`)
- [ ] Open business hours (M5, `settings/sections/settings_business.cpp:108`)
- [ ] Open quick replies (M5, `settings/sections/settings_business.cpp:117`)
- [ ] Open greeting messages (M5, `settings/sections/settings_business.cpp:126`)
- [ ] Open away messages (M5, `settings/sections/settings_business.cpp:135`)
- [ ] Open chatbots of the business account (M5, `settings/sections/settings_business.cpp:144`)
- [ ] Open the chat introduction (M5, `settings/sections/settings_business.cpp:153`)
- [ ] Open links to a chat (M5, `settings/sections/settings_business.cpp:162`)
- [ ] Open folder tags from the business page (M5, `settings/sections/settings_business.cpp:171`)
- [ ] Hide or show ads (Premium) (M5, `settings/sections/settings_business.cpp:349`)
- [ ] See all business features and subscribe to Premium for them (M5, `settings/sections/settings_business.cpp:765`)

## Location and hours

- [ ] Set or remove the address of your business (M5, `settings/business/settings_location.cpp:138`)
- [ ] Set the place of your business on a map, or move it by clicking the map (M5, `settings/business/settings_location.cpp:158`)
- [ ] Show business hours on your profile, or not (M5, `settings/business/settings_working_hours.cpp:614`)
- [ ] Open or close a day of the week (M5, `settings/business/settings_working_hours.cpp:555`)
- [ ] Set opening and closing time of a day on a drum, also after midnight (M5, `settings/business/settings_working_hours.cpp:475`)
- [ ] Add a second set of hours to a day, or remove one (M5, `settings/business/settings_working_hours.cpp:343`)
- [ ] Choose the time zone of business hours (M5, `settings/business/settings_working_hours.cpp:672`)
- [ ] See whether a business is open now and when it opens (M5, `info/profile/info_profile_actions.cpp:640`)
- [ ] See the opening hours of a business for all days of the week (M5, `info/profile/info_profile_actions.cpp:781`)
- [ ] Switch opening hours of a business between my time and its local time (M5, `info/profile/info_profile_actions.cpp:682`)
- [ ] Open the location of a business on a map (M5, `info/profile/info_profile_actions.cpp:1811`)

## Quick replies

- [ ] Add a quick reply under a short name (Premium) (M5, `settings/business/settings_quick_replies.cpp:98`)
- [ ] Rename a quick reply (M5, `settings/business/settings_shortcut_messages.cpp:542`)
- [ ] Delete a quick reply with all its messages (M5, `settings/business/settings_shortcut_messages.cpp:585`)
- [ ] Open a quick reply to edit its messages (M5, `settings/business/settings_quick_replies.cpp:147`)
- [ ] Write a message into a quick reply, greeting or away message, up to a limit (M5, `settings/business/settings_shortcut_messages.cpp:1240`)
- [ ] Write a quick reply as an article (M5, `history/view/controls/history_view_compose_controls.cpp:5213`)
- [ ] Record a voice message for a quick reply, greeting or away message (M5, `settings/business/settings_shortcut_messages.cpp:1221`)
- [ ] Add files, photos and albums to a quick reply, greeting or away message (M5, `settings/business/settings_shortcut_messages.cpp:1451`)
- [ ] Add a sticker or GIF to a quick reply, greeting or away message (M5, `settings/business/settings_shortcut_messages.cpp:1498`)
- [ ] Edit a message of a quick reply (M5, `settings/business/settings_shortcut_messages.cpp:1258`)
- [ ] Delete selected messages of a quick reply (M5, `settings/business/settings_shortcut_messages.cpp:532`)
- [ ] Get own quick replies suggested after typing a slash in a private chat (M5, `chat_helpers/field_autocomplete.cpp:778`)
- [ ] Send a quick reply with all its messages by choosing it there (M5, `history/history_widget.cpp:2150`)
- [ ] Open the settings of quick replies from the list of suggestions (M5, `history/history_widget.cpp:2144`)

## Greeting and away messages

- [ ] Switch the greeting message on or off (M5, `settings/business/settings_greeting.cpp:177`)
- [ ] Create or edit the greeting message (M5, `settings/business/settings_greeting.cpp:244`)
- [ ] Choose after how many quiet days to greet again (M5, `settings/business/settings_greeting.cpp:281`)
- [ ] Switch the away message on or off (M5, `settings/business/settings_away_message.cpp:282`)
- [ ] Create or edit the away message (M5, `settings/business/settings_away_message.cpp:334`)
- [ ] Send the away message always (M5, `settings/business/settings_away_message.cpp:110`)
- [ ] Send the away message outside of business hours (M5, `settings/business/settings_away_message.cpp:111`)
- [ ] Send the away message in a period with a chosen start and end (M5, `settings/business/settings_away_message.cpp:112`)
- [ ] Send the away message only while you are offline (M5, `settings/business/settings_away_message.cpp:363`)

## Which chats

- [ ] Choose all private chats except some, for a greeting, an away message or a bot (M5, `settings/business/settings_recipients_helper.cpp:182`)
- [ ] Choose only selected chats for a greeting, an away message or a bot (M5, `settings/business/settings_recipients_helper.cpp:190`)
- [ ] Exclude single chats or kinds of chats (M5, `settings/business/settings_recipients_helper.cpp:245`)
- [ ] Include single chats or kinds of chats (M5, `settings/business/settings_recipients_helper.cpp:303`)
- [ ] Pick kinds of chats: new, existing, contacts, non-contacts (M5, `data/business/data_business_common.h:20`)

## Start page and links

- [ ] Set title and text of the start page of an empty chat with you (M5, `settings/business/settings_chat_intro.cpp:605`)
- [ ] Choose the sticker of the start page or a random one (M5, `settings/business/settings_chat_intro.cpp:307`)
- [ ] See a preview of the start page while editing (M5, `settings/business/settings_chat_intro.cpp:319`)
- [ ] Reset the start page to default (M5, `settings/business/settings_chat_intro.cpp:660`)
- [ ] See the greeting text and picture that a person set for new chats (M5, `history/view/history_view_about_view.cpp:275`)
- [ ] Open the settings of the own start page from that of another person (M5, `history/view/history_view_about_view.cpp:864`)
- [ ] Create a link to a chat with you with a preset message (Premium) (M5, `settings/business/settings_chat_links.cpp:778`)
- [ ] Name a chat link (M5, `settings/business/settings_chat_links.cpp:361`)
- [ ] Edit the message of a chat link (M5, `settings/business/settings_chat_links.cpp:617`)
- [ ] See how many clicks a chat link got (M5, `settings/business/settings_chat_links.cpp:147`)
- [ ] Copy a chat link (M5, `settings/business/settings_chat_links.cpp:596`)
- [ ] Share a chat link (M5, `settings/business/settings_chat_links.cpp:604`)
- [ ] Get the QR code of a chat link (M5, `settings/business/settings_chat_links.cpp:610`)
- [ ] Delete a chat link, and undo that (M5, `settings/business/settings_chat_links.cpp:632`)
- [ ] Copy the plain username or phone link to your chat (M5, `settings/business/settings_chat_links.cpp:820`)

## Bot that answers for you

- [ ] Find a bot by username or link to automate your chats, and try again after a failure (M5, `settings/business/settings_chatbots.cpp:711`)
- [ ] Connect a bot to your account; be warned when leaving without adding it (M5, `settings/business/settings_chatbots.cpp:744`)
- [ ] Remove the connected bot (M5, `settings/business/settings_chatbots.cpp:824`)
- [ ] Choose chats the connected bot may access (M5, `settings/business/settings_chatbots.cpp:793`)
- [ ] Choose what the connected bot may do, right by right (M5, `settings/business/settings_chatbots.cpp:868`)
- [ ] Let a connected bot read messages (M5, `data/business/data_business_chatbots.cpp:232`)
- [ ] Let a connected bot reply to messages (M5, `data/business/data_business_chatbots.cpp:233`)
- [ ] Let a connected bot mark messages as read (M5, `data/business/data_business_chatbots.cpp:234`)
- [ ] Let a connected bot delete messages it sent (M5, `data/business/data_business_chatbots.cpp:235`)
- [ ] Let a connected bot delete received messages (M5, `data/business/data_business_chatbots.cpp:236`)
- [ ] Let a connected bot edit your name (M5, `data/business/data_business_chatbots.cpp:239`)
- [ ] Let a connected bot edit your bio (M5, `data/business/data_business_chatbots.cpp:240`)
- [ ] Let a connected bot edit your profile photo (M5, `data/business/data_business_chatbots.cpp:241`)
- [ ] Let a connected bot edit your username (M5, `data/business/data_business_chatbots.cpp:242`)
- [ ] Let a connected bot see your gifts (M5, `data/business/data_business_chatbots.cpp:245`)
- [ ] Let a connected bot sell your gifts (M5, `data/business/data_business_chatbots.cpp:246`)
- [ ] Let a connected bot change your gift settings (M5, `data/business/data_business_chatbots.cpp:247`)
- [ ] Let a connected bot transfer your gifts (M5, `data/business/data_business_chatbots.cpp:248`)
- [ ] Let a connected bot transfer your Stars (M5, `data/business/data_business_chatbots.cpp:249`)
- [ ] Let a connected bot manage your stories (M5, `data/business/data_business_chatbots.cpp:252`)
- [ ] Be warned before a bot may manage gifts, Stars or the username (M5, `settings/business/settings_chatbots.cpp:879`)
- [ ] See in a bar above a chat that a bot answers there, only reads it, or is paused (M5, `history/view/history_view_contact_status.cpp:1317`)
- [ ] Pause the bot in one chat or let it go on (M5, `history/view/history_view_contact_status.cpp:1324`)
- [ ] Take a chat away from the bot (M5, `history/view/history_view_contact_status.cpp:1376`)
- [ ] Open the settings of the bot from the chat (M5, `history/view/history_view_contact_status.cpp:1371`)
