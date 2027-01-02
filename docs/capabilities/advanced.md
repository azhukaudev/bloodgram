# advanced

Data and storage, proxy, power saving, experimental.

- Milestone M4, 82 abilities, about 15,000 lines in the original
- Needs [settings](settings.md), [transfer](transfer.md)
- Most of it in the original: `boxes/connection_box.cpp`, `settings/sections/settings_local_storage.cpp`, `storage/storage_account.cpp`, `mtproto/mtproto_proxy_data.cpp`, `data/data_session.cpp`

## Proxies

- [x] Open the settings of the connection and proxy, showing what is in use (M4, `settings/sections/settings_advanced.cpp:124`)
- [x] Open the list of proxies from the mark of the connection, a shield while a proxy is in use (M4, `window/window_connecting_widget.cpp:521`)
- [x] Turn the proxy off (M4, `boxes/connection_box.cpp:1377`)
- [x] Use the proxy settings of the system (M4, `boxes/connection_box.cpp:1384`)
- [x] Use an own proxy for the connection (M4, `boxes/connection_box.cpp:1391`)
- [x] Allow connections through IPv6 (M4, `boxes/connection_box.cpp:1366`)
- [x] Let the program switch to the next working proxy by itself when the current one fails (M4, `boxes/connection_box.cpp:1398`)
- [x] Choose after how many seconds without connection the proxy is switched (M4, `boxes/connection_box.cpp:1421`)
- [x] See the list of saved proxies (M4, `boxes/connection_box.cpp:1296`)
- [x] See whether each proxy works, its ping, or that it does not answer (M4, `boxes/connection_box.cpp:1016`)
- [x] Connect through a proxy by clicking it in the list (M4, `boxes/connection_box.cpp:1648`)
- [x] Turn off a proxy that does not work when the program offers it (M4, `core/application.cpp:981`)
- [x] Open Telegram in the browser when the web proxy cannot connect (M4, `core/application.cpp:258`)
- [x] Connect to a proxy by its name through other addresses when the first one fails (M4, `mtproto/connection_resolving.cpp:136`)

## Adding a proxy

- [x] Add a proxy by hand (M4, `boxes/connection_box.cpp:1802`)
- [x] Add an MTPROTO proxy with its secret; see that it is wrong or not supported, or may show a sponsor (M4, `boxes/connection_box.cpp:2007`)
- [x] Add a SOCKS5 proxy, with a user name and password if it needs them (M4, `boxes/connection_box.cpp:2008`)
- [x] Add an HTTP proxy, with a user name and password if it needs them (M4, `boxes/connection_box.cpp:2009`)
- [x] Add a WEB proxy by its https address with a host name, with a warning that it runs its owner's page (M4, `boxes/connection_box.cpp:2010`)
- [x] Enter host and port of a proxy, or paste both as one text into the host field (M4, `boxes/connection_box.cpp:1880`)
- [x] Add proxies from links in the clipboard with a button (M4, `boxes/connection_box.cpp:1328`)
- [x] Paste proxy links into the list with Cmd+V (M4, `boxes/connection_box.cpp:1289`)
- [x] Drop the link of a proxy on the window to connect with it (M4, `history/history_drag_area.cpp:555`)

## Menu of a proxy

- [x] Edit a saved proxy (M4, `boxes/connection_box.cpp:1213`)
- [x] Copy the link of a proxy (M4, `boxes/connection_box.cpp:1227`)
- [x] Show the QR code of a proxy (M4, `boxes/connection_box.cpp:1230`)
- [x] Copy the QR code of a proxy as an image (M4, `boxes/connection_box.cpp:296`)
- [x] Open the page of a WEB proxy in the browser (M4, `boxes/connection_box.cpp:1222`)
- [x] Delete a proxy (M4, `boxes/connection_box.cpp:1239`)
- [x] Restore a proxy that was just deleted (M4, `boxes/connection_box.cpp:1235`)
- [x] Select a proxy from its menu (M4, `boxes/connection_box.cpp:1217`)

## Several proxies

- [x] Select several proxies by dragging over them (M4, `boxes/connection_box.cpp:1720`)
- [x] Select a range of proxies with Shift+click (M4, `boxes/connection_box.cpp:1701`)
- [x] Share the selected proxies (M4, `boxes/connection_box.cpp:1798`)
- [x] Delete the selected proxies (M4, `boxes/connection_box.cpp:1795`)
- [x] Copy proxy links from the list with Cmd+C (M4, `boxes/connection_box.cpp:1285`)
- [x] Copy the links of all saved proxies from the menu of the list (M4, `boxes/connection_box.cpp:1493`)
- [x] Delete all proxies (M4, `boxes/connection_box.cpp:1334`)

## Downloads

- [x] Choose the folder for downloads (M4, `settings/sections/settings_advanced.cpp:156`)
- [x] Ask where to save each file (M4, `settings/sections/settings_advanced.cpp:193`)
- [x] Open the list of downloads from settings (M4, `settings/sections/settings_advanced.cpp:179`)

## Local storage

- [x] Open the settings of local storage (M4, `settings/sections/settings_advanced.cpp:170`)
- [ ] See how much of the disk the program takes (M4, `settings/sections/settings_local_storage.cpp:1076`)
- [ ] See the disk divided between Telegram, other files and free space (M4, `settings/sections/settings_local_storage.cpp:1168`)
- [ ] See size and share of a kind of file by pointing at the storage chart (M4, `settings/sections/settings_local_storage.cpp:794`)
- [ ] Choose the kinds of files to clear (M4, `settings/sections/settings_local_storage.cpp:1346`)
- [ ] Clear the chosen kinds of cached files (M4, `settings/sections/settings_local_storage.cpp:1674`)
- [x] Clear the whole cache (M4, `settings/sections/settings_local_storage.cpp:1673`)
- [x] See progress while the cache is cleared, then how much space was freed (M4, `settings/sections/settings_local_storage.cpp:1717`)
- [x] Limit the size of the cache (M4, `settings/sections/settings_local_storage.cpp:2057`)
- [x] Limit the size of cached large media apart (M4, `settings/sections/settings_local_storage.cpp:2071`)
- [x] Set after what time cached files are deleted (M4, `settings/sections/settings_local_storage.cpp:2085`)
- [x] Apply new limits of the cache (M4, `settings/sections/settings_local_storage.cpp:2095`)

## Power saving

- [ ] Open power saving from the advanced settings (M4, `settings/sections/settings_advanced.cpp:942`)
- [ ] Save power by itself on low battery or in the power mode of the system (M4, `settings/settings_power_saving.cpp:75`)
- [ ] Switch autoplay of stickers in the panel (M4, `settings/settings_power_saving.cpp:262`)
- [ ] Switch autoplay of stickers in chats (M4, `settings/settings_power_saving.cpp:265`)
- [ ] Switch autoplay of emoji in the panel (M4, `settings/settings_power_saving.cpp:270`)
- [ ] Switch autoplay of emoji in the reactions menu (M4, `settings/settings_power_saving.cpp:273`)
- [ ] Switch autoplay of emoji in messages (M4, `settings/settings_power_saving.cpp:274`)
- [ ] Switch autoplay of emoji statuses (M4, `settings/settings_power_saving.cpp:275`)
- [ ] Switch turning of the wallpaper (M4, `settings/settings_power_saving.cpp:280`)
- [ ] Switch the animated spoiler effect (M4, `settings/settings_power_saving.cpp:283`)
- [ ] Switch effects in messages (M4, `settings/settings_power_saving.cpp:284`)
- [ ] Switch animated profile pictures (M4, `settings/settings_power_saving.cpp:285`)
- [ ] Switch animations in calls (M4, `settings/settings_power_saving.cpp:290`)
- [ ] Switch animations of the interface (M4, `settings/settings_power_saving.cpp:297`)

## Experimental settings

- [ ] Open the experimental settings (M4, `settings/sections/settings_advanced.cpp:1325`)
- [ ] Switch an experimental setting (M4, `settings/settings_experimental.cpp:313`)
- [ ] Search the experimental settings (M4, `settings/settings_experimental.cpp:712`)
- [ ] Restart to apply an experimental setting that needs it (M4, `settings/settings_experimental.cpp:305`)
- [ ] Restore the default values of the experimental settings (M4, `settings/settings_experimental.cpp:426`)
- [ ] Copy a link to one experimental setting (M4, `settings/settings_experimental.cpp:183`)
- [ ] Export the experimental settings as a code (M4, `settings/settings_experimental.cpp:660`)
- [ ] Import experimental settings from a code (M4, `settings/settings_experimental.cpp:675`)
- [ ] Prefer IPv6 (experimental) (M4, `settings/settings_experimental.cpp:533`)
- [ ] Switch debug logs by typing debugmode in settings (M4, `settings/settings_codes.cpp:76`)
- [ ] Show the log file by typing viewlogs in settings (M4, `settings/settings_codes.cpp:84`)
- [ ] Load other addresses of data centres from a file by typing endpoints in settings (M4, `settings/settings_codes.cpp:118`)
- [ ] Allow inspecting web views (experimental) (M4, `settings/settings_experimental.cpp:536`)

## Playing media

- [ ] Decode video with the graphics card (M4, `settings/sections/settings_advanced.cpp:950`)
- [ ] Stop playing the next track by itself (experimental) (M4, `settings/settings_experimental.cpp:500`)
