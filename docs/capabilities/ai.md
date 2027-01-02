# ai

AI writing, agents, summaries.

- Milestone M5, 81 abilities, about 17,000 lines in the original
- Needs [compose](compose.md), [articles](articles.md), [premium](premium.md)
- Most of it in the original: `boxes/compose_ai_box.cpp`, `history/view/controls/history_view_agent_model_menu.cpp`, `ui/controls/labeled_emoji_tabs.cpp`, `boxes/create_ai_tone_box.cpp`, `boxes/create_ai_box.cpp`

## AI editor

- [ ] Open the AI editor from the button in the field, shown when the text is long enough (M5, `history/history_widget.cpp:1558`)
- [ ] Open the AI editor from the menu of the send button (M5, `menu/menu_send.cpp:923`)
- [ ] Open the AI editor for a caption (M5, `boxes/send_files_box.cpp:1682`)
- [ ] Close the hint about the AI button for good (M5, `history/view/controls/history_view_compose_ai_tooltip.cpp:59`)
- [ ] Hide the AI button (experimental) (M5, `settings/settings_experimental.cpp:476`)
- [ ] Rewrite the text in a chosen style (M5, `boxes/compose_ai_box.cpp:711`)
- [ ] Choose a style from a row of tabs that scrolls by dragging (M5, `boxes/compose_ai_box.cpp:1447`)
- [ ] See the style used last first (M5, `data/data_ai_compose_tones.cpp:313`)
- [ ] See a hint to choose a style on first use (M5, `boxes/compose_ai_box.cpp:2198`)
- [ ] Correct the spelling and grammar of the text (M5, `boxes/compose_ai_box.cpp:715`)
- [ ] Translate the text into another language (M5, `boxes/compose_ai_box.cpp:707`)
- [ ] Choose the target language of the translation (M5, `boxes/compose_ai_box.cpp:1725`)
- [ ] Choose a style for the translation (M5, `boxes/compose_ai_box.cpp:1750`)
- [ ] Give an own instruction and have a text written from it (M5, `boxes/compose_ai_box.cpp:290`)
- [ ] Add emoji to the result (M5, `boxes/compose_ai_box.cpp:803`)
- [ ] See what AI changed in the text (M5, `api/api_compose_with_ai.cpp:137`)
- [ ] Fold and unfold the original text (M5, `boxes/compose_ai_box.cpp:829`)
- [ ] Copy the result (M5, `boxes/compose_ai_box.cpp:836`)
- [ ] Put the result into the field (M5, `boxes/compose_ai_box.cpp:2594`)
- [ ] Send the result at once (M5, `boxes/compose_ai_box.cpp:2612`)
- [ ] Send the result silently or at a chosen time (M5, `boxes/compose_ai_box.cpp:2616`)
- [ ] See that a text is too long for the AI editor (M5, `boxes/compose_ai_box.cpp:2680`)
- [ ] See that AI requests have run out, and get more with Premium (M5, `boxes/compose_ai_box.cpp:2552`)
- [ ] Rewrite the name, description or intro of your bot with AI (M5, `boxes/peers/edit_bot_info_box.cpp:41`)
- [ ] Change the selected text or blocks of an article with AI (M5, `iv/editor/iv_editor_box.cpp:1839`)
- [ ] Write an article by AI from a request (M5, `iv/editor/iv_editor_box.cpp:1874`)
- [ ] Let AI write a text for an article from a description, see it and add it (M5, `boxes/create_ai_box.cpp:401`)
- [ ] Choose the language of an AI text for an article (M5, `boxes/create_ai_box.cpp:485`)
- [ ] Let AI add emoji to a text for an article (M5, `boxes/create_ai_box.cpp:121`)

## Writing styles

- [ ] Create an own style from the row of styles: icon, name and instructions (M5, `boxes/compose_ai_box.cpp:279`)
- [ ] Choose an icon for an own style (M5, `boxes/create_ai_tone_box.cpp:89`)
- [ ] Name an own style (M5, `boxes/create_ai_tone_box.cpp:484`)
- [ ] Write the instructions of an own style (M5, `boxes/create_ai_tone_box.cpp:487`)
- [ ] Show or hide yourself as the author of a style (M5, `boxes/create_ai_tone_box.cpp:492`)
- [ ] Open the menu of a style with the right button (M5, `ui/controls/labeled_emoji_tabs.cpp:229`)
- [ ] Edit an own style from its menu (M5, `boxes/compose_ai_box.cpp:2399`)
- [ ] Share the link of a style (M5, `boxes/compose_ai_box.cpp:2412`)
- [ ] Delete an own style for everybody who uses it, after a question (M5, `boxes/compose_ai_box.cpp:2425`)
- [ ] Remove a style made by somebody else from your list (M5, `boxes/compose_ai_box.cpp:2426`)
- [ ] See who made a style and open their profile (M5, `boxes/compose_ai_box.cpp:2034`)
- [ ] Open a style from its link or link preview, or learn that the link is not valid (M5, `data/data_ai_compose_tones.cpp:238`)
- [ ] Compare an example text before and after a style (M5, `boxes/preview_ai_tone_box.cpp:231`)
- [ ] See another example of what a style does (M5, `boxes/preview_ai_tone_box.cpp:314`)
- [ ] See how many people use a style (M5, `boxes/preview_ai_tone_box.cpp:513`)
- [ ] Add the style of a link to your list (M5, `boxes/preview_ai_tone_box.cpp:612`)
- [ ] See the limit of saved styles and raise it with Premium (M5, `boxes/create_ai_tone_box.cpp:736`)

## Rewriting by shortcut

- [ ] Rewrite the text of the field in place by shortcut, or be told to choose a style for it first (M5, `history/history_widget.cpp:2930`)
- [ ] Set the keyboard shortcut that applies a style (M5, `boxes/compose_ai_box.cpp:2357`)
- [ ] Bind a style to the shortcut from its menu or its preview (M5, `boxes/compose_ai_box.cpp:2370`)

## Automatic rewriting

- [ ] Have every message in a chat rewritten with the chosen AI settings (Premium) (M5, `boxes/compose_ai_box_chat_style.cpp:528`)
- [ ] See which AI settings are always used in a chat (M5, `boxes/compose_ai_box_chat_style.cpp:297`)
- [ ] See a mark on the send button and have the message rewritten when it is sent (M5, `history/view/controls/history_view_compose_ai_rewrite.cpp:145`)
- [ ] Cancel a running rewrite with a click on Send and get the original text back (M5, `history/view/controls/history_view_compose_ai_rewrite.cpp:115`)
- [ ] Send one message as written from the menu of the send button (M5, `history/view/controls/history_view_compose_ai_rewrite.cpp:271`)
- [ ] Turn off automatic rewriting of a chat from the menu of the send button (M5, `history/view/controls/history_view_compose_ai_rewrite.cpp:277`)
- [ ] See why an automatic rewrite failed (M5, `history/view/controls/history_view_compose_ai_rewrite.cpp:302`)

## Summaries and privacy

- [ ] Switch between a long message and its summary by the button on it (M5, `history/view/history_view_message.cpp:7583`)
- [ ] Go back from the summary to the full message by a click on its header (M5, `history/view/history_view_summary_header.cpp:76`)
- [ ] See the offer of Premium for summaries when the free ones are used up (M5, `history/view/history_view_transcribe_button.cpp:404`)
- [ ] Read who makes the summary by a click on its icon (M5, `history/view/history_view_summary_header.cpp:71`)
- [ ] Read how Cocoon keeps AI requests private, from the AI editor too (M5, `ui/boxes/about_cocoon_box.cpp:239`)
- [ ] Open the channel of Cocoon (M5, `ui/boxes/about_cocoon_box.cpp:219`)
- [ ] Open the site of Cocoon (M5, `ui/boxes/about_cocoon_box.cpp:226`)
- [ ] Write to the people behind Cocoon (M5, `ui/boxes/about_cocoon_box.cpp:232`)

## Agent bots

- [ ] Add the first API key to an agent bot from its page (M5, `info/profile/info_profile_agent_section.cpp:388`)
- [ ] Connect an API key from the "Choose model" button in the chat with an agent bot (M5, `history/view/controls/history_view_agent_model_pill.cpp:66`)
- [ ] Choose the AI provider for an agent bot (M5, `info/profile/info_profile_agent_connect_box.cpp:520`)
- [ ] Open the page where the provider gives the API key (M5, `info/profile/info_profile_agent_connect_box.cpp:286`)
- [ ] Enter an API key to connect the provider (M5, `info/profile/info_profile_agent_connect_box.cpp:443`)
- [ ] Start the bot right after its provider is connected (M5, `info/profile/info_profile_agent_connect_box.cpp:220`)
- [ ] Add another provider to an agent bot (M5, `info/profile/info_profile_agent_section.cpp:339`)
- [ ] Switch an agent bot to another connected provider (M5, `info/profile/info_profile_agent_section.cpp:248`)
- [ ] Delete a connected provider (M5, `info/profile/info_profile_agent_section.cpp:260`)
- [ ] See the model and effort of an agent bot under the field (M5, `history/view/controls/history_view_agent_model_pill.cpp:81`)
- [ ] See the model and effort of an agent bot under its name in the top bar (M5, `history/view/history_view_top_bar_widget.cpp:1979`)
- [ ] Open the list of models of an agent bot, and close it with Escape (M5, `history/view/controls/history_view_agent_model_pill.cpp:64`)
- [ ] Search the models by name (M5, `history/view/controls/history_view_agent_model_menu.cpp:955`)
- [ ] Read the description of each model in the list (M5, `history/view/controls/history_view_agent_model_menu.cpp:636`)
- [ ] Choose the model, the active one has a check (M5, `history/view/controls/history_view_agent_model_menu.cpp:974`)
- [ ] Set the effort of the model with a slider: Fast, Medium, Expert, Ultra (M5, `history/view/controls/history_view_agent_model_menu.cpp:883`)
- [ ] See why a model or effort was refused (M5, `history/view/controls/history_view_agent_model_menu.cpp:943`)
