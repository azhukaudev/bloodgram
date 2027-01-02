# ton-connect

Connecting the wallet to apps, requests to sign and pay.

- Milestone M5, 38 abilities, about 14,000 lines in the original
- Needs [wallet](wallet.md), [links](links.md)
- Most of it in the original: `wallet/wallet_ton_connect_request.cpp`, `wallet/wallet_ton_connect.cpp`, `wallet/wallet_ton_connect_request_box.cpp`, `wallet/wallet_ton_connect_login.cpp`, `wallet/wallet_ton_connect_box.cpp`

## Connecting an app

- [ ] Connect a TON site to the wallet by a TON Connect link (M5, `core/local_url_handlers.cpp:1825`)
- [ ] Connect the wallet while logging in to a site or app (M5, `boxes/url_auth_box.cpp:642`)
- [ ] See what a connected app may do: see address and balance, ask for approval (M5, `wallet/wallet_ton_connect_box.cpp:214`)
- [ ] See that an app asks to prove who owns the wallet (M5, `wallet/wallet_ton_connect_box.cpp:224`)
- [ ] Connect the wallet to an app (M5, `wallet/wallet_ton_connect_box.cpp:254`)
- [ ] Decline or close the box for connecting an app (M5, `wallet/wallet_ton_connect_box.cpp:253`)
- [ ] Restore the wallet before connecting an app when this device has no key (M5, `wallet/wallet_ton_connect_box.cpp:203`)
- [ ] See that a connect link has expired (M5, `wallet/wallet_ton_connect.cpp:1466`)
- [ ] See that an app gave wrong data about itself and cannot be connected (M5, `wallet/wallet_ton_connect.cpp:1412`)

## Connected apps

- [ ] Open Connected Apps from the menu of the wallet, only when an app is connected (M5, `wallet/wallet_content.cpp:16697`)
- [ ] See name, domain and connection date of each connected app, or that there are none (M5, `wallet/wallet_ton_connect_box.cpp:361`)
- [ ] Disconnect an app from the list after a confirmation, or see that it failed (M5, `wallet/wallet_ton_connect_box.cpp:352`)
- [ ] Read what connected apps can and cannot do under their list (M5, `wallet/wallet_ton_connect_box.cpp:663`)

## Requests of apps

- [ ] See what a connected app asks for in a service message and click it to review (M5, `wallet/wallet_ton_connect.cpp:123`)
- [ ] Unlock or restore the wallet to look at an app's request (M5, `wallet/wallet_ton_connect_request_box.cpp:426`)
- [ ] See what a request does: transfer, contract call, contract deploy, unknown (M5, `wallet/wallet_ton_connect_request_box.cpp:172`)
- [ ] See an estimate of what comes in and goes out when a request is confirmed (M5, `wallet/wallet_ton_connect_request_box.cpp:644`)
- [ ] Be warned that the preview of an app's request failed or is not complete (M5, `wallet/wallet_ton_connect_request_box.cpp:521`)
- [ ] See all recipients of an app's request (M5, `wallet/wallet_ton_connect_request_box.cpp:660`)
- [ ] See the network fee of an app's request (M5, `wallet/wallet_ton_connect_request_box.cpp:293`)
- [ ] Open the details of a request and go back (M5, `wallet/wallet_ton_connect_request_box.cpp:614`)
- [ ] See every message of an app's request (M5, `wallet/wallet_ton_connect_request_box.cpp:707`)
- [ ] Look at the raw payload of a message in an app's request (M5, `wallet/wallet_ton_connect_request_box.cpp:344`)
- [ ] Confirm an app's request (M5, `wallet/wallet_ton_connect_request_box.cpp:567`)
- [ ] Decline an app's request (M5, `wallet/wallet_ton_connect_request_box.cpp:562`)
- [ ] Close an app's request without an answer (M5, `wallet/wallet_ton_connect_request_box.cpp:402`)
- [ ] Decline a request that asks for something the wallet cannot do (M5, `wallet/wallet_ton_connect_request_box.cpp:498`)
- [ ] See that a request expired, was answered on another device, is for another key or a disconnected app (M5, `wallet/wallet_ton_connect_request.cpp:2091`)

## Signing data

- [ ] Sign text or data for an app (M5, `wallet/wallet_ton_connect_request_box.cpp:895`)
- [ ] Copy the data an app asks to sign (M5, `wallet/wallet_ton_connect_request_box.cpp:770`)
- [ ] Be warned before signing data that cannot be read (M5, `wallet/wallet_ton_connect_request_box.cpp:831`)

## Results

- [ ] See in a service message that a request was accepted, declined or has expired (M5, `history/history_item.cpp:9012`)
- [ ] See whether a transaction asked by a bot was sent (M5, `wallet/wallet_ton_connect_bot.cpp:479`)
- [ ] See that data was signed for a bot (M5, `wallet/wallet_ton_connect_bot.cpp:450`)
- [ ] See that a request of a bot has expired (M5, `wallet/wallet_ton_connect_bot.cpp:335`)

## Signing in on a site

- [ ] Choose whether to connect the wallet too when signing in on a site (M5, `wallet/wallet_ton_connect_login.cpp:198`)
- [ ] Restore the wallet key from the sign-in box of a site (M5, `wallet/wallet_ton_connect_login.cpp:221`)
- [ ] Copy the wallet address shown in the sign-in box of a site (M5, `wallet/wallet_ton_connect_login.cpp:324`)
