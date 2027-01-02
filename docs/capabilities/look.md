# look

Themes, wallpapers, colours, fonts, scale.

- Milestone M4, 120 abilities, about 32,000 lines in the original
- Needs [settings](settings.md), [chat](chat.md)
- Most of it in the original: `window/themes/window_theme.cpp`, `ui/chat/chat_theme.cpp`, `ui/widgets/color_editor.cpp`, `boxes/peers/edit_peer_color_box.cpp`, `settings/sections/settings_chat.cpp`

## Themes

- [x] Follow the dark mode of the system (M4, `settings/sections/settings_chat.cpp:2464`)
- [x] Get the night theme at the first start when the system is dark (M1, `storage/localstorage.cpp:1244`)
- [x] Switch the night mode from the main menu, which first offers to stop following the system (M4, `window/window_main_menu.cpp:830`)
- [ ] See that theme and night mode cannot change while the theme editor is open (M4, `settings/sections/settings_chat.cpp:2316`)
- [ ] Use the classic theme (M4, `window/themes/window_themes_embedded.cpp:360`)
- [ ] Use the day theme (M4, `window/themes/window_themes_embedded.cpp:371`)
- [ ] Use the tinted theme (M4, `window/themes/window_themes_embedded.cpp:382`)
- [ ] Use the night theme (M4, `window/themes/window_themes_embedded.cpp:393`)
- [ ] Choose the accent colour of a theme (M4, `settings/sections/settings_chat.cpp:747`)
- [ ] Use the accent colour of the system (M4, `settings/sections/settings_chat.cpp:756`)
- [ ] Choose an own accent colour (M4, `settings/sections/settings_chat.cpp:383`)
- [ ] Read text in bubbles on any accent colour, colours are moved until contrast is enough (M4, `ui/chat/chat_theme_readability.cpp:638`)
- [ ] Find the chosen theme and wallpaper after a restart (M2, `storage/localstorage.cpp:1100`)
- [ ] Preview a theme by clicking its file, with its own wallpaper (M4, `data/data_document_resolver.cpp:284`)
- [ ] Try a theme from a file or link and apply it (M4, `media/view/media_view_overlay_widget.cpp:5754`)
- [ ] Close the preview of a theme without applying it (M4, `media/view/media_view_overlay_widget.cpp:5770`)
- [ ] Share the link of a theme from its preview (M4, `media/view/media_view_overlay_widget.cpp:5777`)
- [ ] Keep a theme that was just applied (M4, `window/themes/window_theme_warning.cpp:33`)
- [ ] Go back to the theme before with the button, Escape or by waiting, with the seconds shown (M4, `window/themes/window_theme_warning.cpp:34`)
- [ ] Load a colour palette from a file by typing loadcolors in settings (M4, `settings/settings_codes.cpp:111`)

## Cloud themes

- [ ] Apply a cloud theme by clicking it (M4, `settings/sections/settings_chat.cpp:2364`)
- [ ] Show all cloud themes (M4, `settings/sections/settings_chat.cpp:2373`)
- [ ] View a theme from a link or link preview before using it, or see that it has no desktop version (M4, `data/data_cloud_themes.cpp:391`)
- [ ] Get your current cloud theme updated when its author changes it (M4, `data/data_cloud_themes.cpp:307`)
- [ ] Copy the link of a cloud theme (M4, `window/themes/window_themes_cloud_list.cpp:803`)
- [ ] Edit an own cloud theme from its menu (M4, `window/themes/window_themes_cloud_list.cpp:816`)
- [ ] Delete a cloud theme after a question (M4, `window/themes/window_themes_cloud_list.cpp:822`)

## Theme editor and choice of a colour

- [ ] Create a theme from the current colours, from the menu of chat settings (M4, `settings/sections/settings_chat.cpp:1481`)
- [ ] Start a new theme from an existing file (M4, `window/themes/window_theme_editor_box.cpp:728`)
- [ ] Add own colours or a file to your cloud theme that has none for the desktop (M4, `window/themes/window_theme_editor_box.cpp:721`)
- [ ] Search the colours in the theme editor by name or value, or see that none match (M4, `window/themes/window_theme_editor_block.cpp:388`)
- [ ] Change one colour of a theme, opened with a click or Enter (M4, `window/themes/window_theme_editor_block.cpp:326`)
- [ ] Move in the theme editor or close it with keys (M4, `window/themes/window_theme_editor.cpp:891`)
- [ ] Import a theme from a file into the editor (M4, `window/themes/window_theme_editor.cpp:760`)
- [ ] Export a theme to a file (M4, `window/themes/window_theme_editor.cpp:755`)
- [ ] Show the file of the edited theme in Finder (M4, `window/themes/window_theme_editor.cpp:765`)
- [ ] Save the theme from the editor; it needs an account, no lock, and tells when it fails (M4, `window/themes/window_theme_editor.cpp:844`)
- [ ] Name a theme (M4, `window/themes/window_theme_editor_box.cpp:848`)
- [ ] Set the link of a theme, or see that it is taken (M4, `window/themes/window_theme_editor_box.cpp:880`)
- [ ] Set the wallpaper of a theme from a file while saving (M4, `window/themes/window_theme_editor_box.cpp:113`)
- [ ] Repeat the wallpaper of a theme as tiles (M4, `window/themes/window_theme_editor_box.cpp:117`)
- [ ] Save a theme to the cloud (M4, `window/themes/window_theme_editor_box.cpp:966`)
- [ ] See that new colours were added to an old theme (M4, `window/themes/window_theme_editor.cpp:555`)
- [ ] Confirm closing the theme editor (M4, `window/themes/window_theme_editor.cpp:939`)
- [ ] Come back to the open theme editor after a restart (M4, `window/window_controller.cpp:408`)
- [ ] Pick a colour in a square of shades with a hue slider (M4, `ui/widgets/color_editor.cpp:866`)
- [ ] Set the opacity of a colour with a slider (M4, `ui/widgets/color_editor.cpp:871`)
- [ ] Type a colour as hue, saturation and brightness (M4, `ui/widgets/color_editor.cpp:1174`)
- [ ] Type a colour as red, green and blue (M4, `ui/widgets/color_editor.cpp:1188`)
- [ ] Type or paste a colour as six or eight hex digits (M4, `ui/widgets/color_editor.cpp:1199`)
- [ ] Change a number of a colour with the wheel or the up and down keys (M4, `ui/widgets/color_editor.cpp:721`)
- [ ] Return to the old colour by a click on its half of the sample (M4, `ui/widgets/color_editor.cpp:1120`)
- [ ] Go through the colour fields with Enter, the last Enter saves (M4, `ui/widgets/color_editor.cpp:961`)

## Wallpaper

- [ ] Choose a wallpaper from the gallery (M4, `boxes/background_box.cpp:163`)
- [ ] Choose a wallpaper from an image file (M4, `boxes/background_box.cpp:176`)
- [ ] Apply a theme file chosen as wallpaper (M4, `settings/sections/settings_chat.cpp:701`)
- [ ] Preview a wallpaper with sample messages before it is applied (M4, `boxes/background_preview_box.cpp:485`)
- [ ] Blur a wallpaper made of a photo (M4, `boxes/background_preview_box.cpp:546`)
- [ ] Dim a wallpaper with a slider in the dark theme (M4, `boxes/background_preview_box.cpp:344`)
- [ ] Switch the preview of a wallpaper between light and dark (M4, `boxes/background_preview_box.cpp:505`)
- [ ] Apply a wallpaper to all chats (M4, `boxes/background_preview_box.cpp:496`)
- [ ] Use a wallpaper of up to four colours with a pattern (M4, `data/data_wall_paper.cpp:228`)
- [ ] See the gradient of the wallpaper turn a step with each sent message (M4, `ui/chat/chat_theme.cpp:928`)
- [ ] Repeat a small wallpaper as tiles (M4, `settings/sections/settings_chat.cpp:1817`)
- [ ] Copy the link of a wallpaper with its blur, pattern and colours (M4, `boxes/background_preview_box.cpp:842`)
- [ ] View a wallpaper from its link preview (M4, `history/view/media/history_view_web_page.cpp:182`)
- [ ] Delete a wallpaper from the gallery (M4, `boxes/background_box.cpp:376`)
- [ ] Reset the wallpaper to the default one (M4, `boxes/background_box.cpp:306`)

## Wallpaper and theme of one chat

- [ ] Apply a wallpaper to one private chat for oneself only (M4, `boxes/background_preview_box.cpp:761`)
- [ ] Apply a wallpaper to a private chat for both people (Premium) (M4, `boxes/background_preview_box.cpp:769`)
- [ ] Apply a wallpaper to a group for all its members (needs a boost level) (M4, `boxes/background_preview_box.cpp:491`)
- [ ] Apply a wallpaper to a channel for all its readers (needs a boost level) (M4, `boxes/background_preview_box.cpp:493`)
- [ ] Remove the own wallpaper of one chat (M4, `boxes/background_box.cpp:338`)
- [ ] Remove the wallpaper of a channel or group (M4, `boxes/background_box.cpp:186`)
- [ ] See in a chat that a wallpaper was set, and set the other person's too after a preview (M4, `history/view/media/history_view_theme_document.cpp:583`)
- [ ] Remove a wallpaper that the other person set for both, after a question (M4, `history/view/media/history_view_theme_document.cpp:582`)
- [ ] Change the theme of the chat from the message about the own wallpaper (M4, `history/view/media/history_view_theme_document.cpp:623`)
- [ ] Choose the theme or wallpaper of a private chat from its menu, not while recording a voice message (M4, `window/window_peer_menu.cpp:1534`)
- [ ] Try a theme from the strip of emoji in the chat before applying it (M4, `ui/chat/choose_theme_controller.cpp:500`)
- [ ] Scroll the strip of chat themes with the wheel or by dragging (M4, `ui/chat/choose_theme_controller.cpp:508`)
- [ ] Apply the chosen theme to the chat for both sides (M4, `ui/chat/choose_theme_controller.cpp:294`)
- [ ] Choose no theme for a chat (M4, `ui/chat/choose_theme_controller.cpp:176`)
- [ ] Use a collectible gift of yours as a chat theme, with its symbols in the pattern (M4, `ui/chat/choose_theme_controller.cpp:222`)
- [ ] Confirm moving a gift theme that is already used in another chat (M4, `ui/chat/choose_theme_controller.cpp:343`)
- [ ] Change the wallpaper of a chat from the strip of chat themes (M4, `ui/chat/choose_theme_controller.cpp:298`)
- [ ] Close the choice of chat themes with Escape and get the old theme back (M4, `ui/chat/choose_theme_controller.cpp:528`)
- [ ] See in the chat that its theme was changed, or a gift was set as the theme (M4, `history/history_item.cpp:6935`)

## Colours of name and profile

- [ ] Switch between the styles of your profile and of your name (M4, `boxes/peers/edit_peer_color_box.cpp:2454`)
- [ ] See a preview of your page while choosing its style (M4, `boxes/peers/edit_peer_color_box.cpp:2395`)
- [ ] Choose the colours of your profile and apply them (Premium) (M4, `boxes/peers/edit_peer_color_box.cpp:2320`)
- [ ] Add an emoji pattern to your profile, or take it away (M4, `boxes/peers/edit_peer_color_box.cpp:736`)
- [ ] Reset the colour of your profile (M4, `boxes/peers/edit_peer_color_box.cpp:2234`)
- [ ] Go from the profile colour to the name colour through the link (M4, `boxes/peers/edit_peer_color_box.cpp:2252`)
- [ ] Choose the colour of your name and of links and replies to you from a grid (Premium) (M4, `boxes/peers/edit_peer_color_box.cpp:1919`)
- [ ] See an example of a reply in the chosen name colour (M4, `boxes/peers/edit_peer_color_box.cpp:288`)
- [ ] Add an emoji pattern to replies to your messages, or take it away (M4, `boxes/peers/edit_peer_color_box.cpp:733`)
- [ ] Choose one of your collectible gifts as the style of your name or profile (M4, `boxes/peers/edit_peer_color_box.cpp:1137`)
- [ ] Try a gift on sale as the style of your name or profile, and buy it to apply it (M4, `boxes/peers/edit_peer_color_box.cpp:1354`)
- [ ] Wear a collectible gift as an emoji status from the profile style box (M4, `boxes/peers/edit_peer_color_box.cpp:2372`)
- [ ] See that your profile style or name colour was changed (M4, `boxes/peers/edit_peer_color_box.cpp:549`)

## Font and scale

- [ ] Choose the font of the program (M4, `settings/sections/settings_chat.cpp:2501`)
- [ ] Search the installed fonts (M4, `ui/boxes/choose_font_box.cpp:873`)
- [ ] Move through the list of fonts with the arrow keys (M4, `ui/boxes/choose_font_box.cpp:914`)
- [ ] Use the font of the system (M4, `ui/boxes/choose_font_box.cpp:543`)
- [ ] Use the default font of the program (M4, `ui/boxes/choose_font_box.cpp:542`)
- [ ] See a preview of a font with sample messages (M4, `ui/boxes/choose_font_box.cpp:718`)
- [ ] Restart the program to apply another font (M4, `settings/sections/settings_chat.cpp:2513`)
- [x] Change the interface scale with a list of sizes from 75% to 200% (M4, `settings/sections/settings_main.cpp:1130`). The original has a slider from 50% to 300% in steps of 5, on a Retina screen to 200%. `ui` takes 75% to 200%
- [x] Use the standard interface scale (M4, `settings/sections/settings_main.cpp:1085`)
- [ ] See a preview while the scale slider moves (M4, `settings/sections/settings_main.cpp:1183`). Dropped: the whole program changes at once
- [ ] Restart the program to apply a new interface scale (M4, `settings/sections/settings_main.cpp:1170`). Dropped: no restart is needed
- [ ] Reset the interface scale to 100% when the window does not fit the screen (M4, `window/window_main_menu.cpp:1007`). Dropped: the smallest window fits every Mac at every scale

## Messages, emoji and menu

- [ ] Show messages as bubbles (M4, `settings/sections/settings_chat.cpp:1022`)
- [ ] Show messages in a plain style, without bubbles and wallpaper (M4, `settings/sections/settings_chat.cpp:1023`)
- [ ] Adapt the layout of messages to wide windows (M4, `settings/sections/settings_chat.cpp:1826`)
- [ ] Use small corners of message bubbles (experimental) (M4, `settings/settings_experimental.cpp:473`)
- [ ] Let messages take the full width (experimental) (M4, `settings/settings_experimental.cpp:474`)
- [ ] Open the box with the styles of emoji (M4, `chat_helpers/emoji_sets_manager.cpp:549`)
- [ ] Choose the style of emoji, after its download with size, progress and failure shown (M4, `chat_helpers/emoji_sets_manager.cpp:392`)
- [ ] See snow in the main menu in the days around New Year (M4, `ui/effects/snowflakes.cpp:76`)
