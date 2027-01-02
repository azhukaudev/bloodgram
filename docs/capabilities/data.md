# data

Updates, the store of chats and messages, local files, cache and its limits.

- Milestone M1, 25 abilities, about 11,000 lines in the original
- Needs [shell](shell.md)
- Most of it in the original: `storage/storage_account.cpp`, `api/api_updates.cpp`, `mtproto/mtp_instance.cpp`, `mtproto/special_config_request.cpp`, `data/data_session.cpp`

## Files on this computer

- [x] Start the program with local data before there is a connection (M1, `storage/localstorage.cpp:353`)
- [x] Find the settings of the program after a restart (M1, `storage/localstorage.cpp:427`)
- [ ] Have local data encrypted with the passcode (M4, `storage/storage_domain.cpp:97`)
- [ ] Have local data of older versions taken over (M1, `storage/storage_domain.cpp:470`). Left out: Bloodgram has no older version, and the folder of the original is not read. Our files have a version
- [x] Have all data of an account removed on log out (M1, `storage/storage_account.cpp:820`)
- [ ] Have temporary files kept in a folder of the account (M1, `storage/storage_account.cpp:205`)
- [ ] Find already downloaded files after a restart (M3, `storage/storage_account.cpp:1005`)
- [ ] Go on with a long video or audio where it was left, after a restart (M3, `storage/storage_account.cpp:2915`)
- [x] Find frequent and recent chats of search after a restart (M2, `storage/storage_account.cpp:3020`)
- [x] Find recently used hashtags after a restart (M2, `storage/storage_account.cpp:2676`)
- [ ] Find the last settings of an export (M5, `storage/storage_account.cpp:2813`)
- [ ] Let web apps keep data on this computer (M5, `storage/storage_account.cpp:3473`)

## Drafts

- [x] Find unsent drafts after a restart (M2, `storage/storage_account.cpp:1368`)
- [x] See a draft that you wrote on another device, and yours there (M2, `data/data_drafts.cpp:122`)

## Updates from the server

- [x] Get missed messages after sleep or a lost connection (M1, `api/api_updates.cpp:314`)
- [x] See announcements of the server as a box or a message from Telegram, and be logged out by one (M1, `api/api_updates.cpp:2610`)
- [x] See people come online and go offline at once (M2, `api/api_updates.cpp:2360`)
- [x] Look online to others only while a window is active and not idle (M2, `api/api_updates.cpp:1197`)
- [x] Report to the server which messages were delivered to this device (M2, `data/data_histories.cpp:716`)
- [x] Have the time spent on channel posts reported to the server (M2, `api/api_read_metrics.cpp:93`)
- [x] Have the account paused while the server holds it for a SIM check (M1, `api/api_updates.cpp:3260`)
- [x] Get messages of the service that only this program shows (M1, `data/data_session.cpp:5971`)

## Connection

- [x] Connect again at once after sleep or when the network of the Mac changes (M1, `platform/mac/integration_mac.mm:40`)
- [x] Connect without a proxy where Telegram's usual addresses are blocked (M1, `mtproto/special_config_request.cpp:283`)
- [x] Have a refused request sent again after the wait the server asks for (M1, `mtproto/mtp_instance.cpp:1597`)
