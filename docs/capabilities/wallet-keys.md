# wallet-keys

Making, backing up, restoring and unlocking the keys of the wallet.

- Milestone M5, 55 abilities, about 12,000 lines in the original
- Needs [security](security.md)
- Most of it in the original: `wallet/wallet_content.cpp`, `wallet/wallet_key_protection.cpp`, `wallet/wallet_unlock.cpp`, `platform/mac/wallet_protection_mac.mm`, `storage/storage_domain.cpp`

## Keys & Backup

- [ ] Open Keys & Backup from the menu of the wallet (M5, `wallet/wallet_content.cpp:16687`)
- [ ] Open the recovery phrase from Keys & Backup, if this device may show it (M5, `wallet/wallet_content.cpp:13360`)
- [ ] Read what the recovery phrase is for and the warnings: never share it, who has it owns the money (M5, `wallet/wallet_content.cpp:10272`)
- [ ] Enter the two-step password to see or change the keys (M5, `wallet/wallet_content.cpp:10194`)
- [ ] See how long to wait for the wallet keys when the password or this session is too new (M5, `wallet/wallet_content.cpp:9944`)
- [ ] Show the recovery phrase after the two-step password, wallet passcode or Touch ID (M5, `wallet/wallet_content.cpp:10345`)
- [ ] Look at the recovery phrase of the own wallet as numbered words (M5, `wallet/wallet_content.cpp:9903`)
- [ ] Turn on the encrypted backup of the key at Telegram, not offered for an imported wallet (M5, `wallet/wallet_content.cpp:13318`)

## Turning off the backup

- [ ] Open the switch-off of the encrypted backup in Keys & Backup (M5, `wallet/wallet_content.cpp:13298`)
- [ ] Confirm turning off the backup after reading that only the phrase will restore the wallet (M5, `wallet/wallet_content.cpp:12147`)
- [ ] Choose to get a new secret phrase while turning off the backup; address and balance stay (M5, `wallet/wallet_content.cpp:12068`)
- [ ] See the network fee of a new phrase, and add funds when the balance does not cover it (M5, `wallet/wallet_content.cpp:11936`)
- [ ] Write down the new secret phrase and go on to a test (M5, `wallet/wallet_content.cpp:11891`)
- [ ] Be asked "Sure done?" when the phrase was dismissed too fast (M5, `wallet/wallet_content.cpp:11512`)
- [ ] Type three asked words of the phrase to prove it was written down (M5, `wallet/wallet_content.cpp:11626`)
- [ ] Be asked before leaving the unfinished switch-off of the backup (M5, `wallet/wallet_content.cpp:11433`)
- [ ] See that the encrypted backup of the wallet was turned off (M5, `wallet/wallet_content.cpp:11707`)
- [ ] See that changing the phrase failed and the old one still counts (M5, `wallet/wallet_content.cpp:11795`)

## Restoring the key

- [ ] Restore the wallet from a banner when this device can only look at it (M5, `wallet/wallet_content.cpp:15478`)
- [ ] Restore the key on this device from the encrypted backup with the two-step password (M5, `wallet/wallet_content.cpp:10836`)
- [ ] Restore the wallet from its recovery phrase in Keys & Backup when there is no backup (M5, `wallet/wallet_content.cpp:13377`)
- [ ] Be asked to restore the wallet when its key was changed in another app (M5, `wallet/wallet_content.cpp:6027`)
- [ ] See that the entered recovery phrase is not valid and try again (M5, `wallet/wallet_content.cpp:10553`)
- [ ] See the address of the wallet a wrong recovery phrase belongs to (M5, `wallet/wallet_content.cpp:10608`)
- [ ] See that an entered recovery phrase is outdated because the keys were changed (M5, `wallet/wallet_content.cpp:10613`)

## Entering a recovery phrase

- [ ] Choose between 12 and 24 words when importing a wallet (M5, `wallet/wallet_content.cpp:12470`)
- [ ] Take a suggested word by click or with Up, Down and Enter, hide the list with Escape (M5, `wallet/wallet_content.cpp:12923`)
- [ ] Paste a word or the whole phrase with a button in the field (M5, `wallet/wallet_content.cpp:12943`)
- [ ] Paste a whole phrase into one field to fill all; other than 12 or 24 words gives an error (M5, `wallet/wallet_content.cpp:12970`)
- [ ] Clear one word of the recovery phrase with a button in the field (M5, `wallet/wallet_content.cpp:12954`)
- [ ] Move between the words of a recovery phrase with Tab and Shift+Tab (M5, `wallet/wallet_content.cpp:12983`)
- [ ] Go back to the previous word with Backspace in an empty field (M5, `wallet/wallet_content.cpp:13027`)

## Another wallet

- [ ] Delete the wallet after a warning and the password, then choose what replaces it (M5, `wallet/wallet_content.cpp:13394`)
- [ ] Create a new wallet in place of the current one (M5, `wallet/wallet_content.cpp:13109`)
- [ ] Import another wallet by its recovery phrase in place of the current one (M5, `wallet/wallet_content.cpp:13126`)
- [ ] Settle the conflict with an old wallet on this device before an action that needs the key (M5, `wallet/wallet_content.cpp:11039`)
- [ ] Copy the address of an old wallet that is still kept on this device (M5, `wallet/wallet_content.cpp:13198`)
- [ ] Show the recovery phrase of an old wallet kept on this device (M5, `wallet/wallet_content.cpp:13215`)
- [ ] Switch to the current wallet and remove the old one from this device (M5, `wallet/wallet_content.cpp:13221`)

## Protection

- [ ] Open Passcode Lock of the wallet from its menu, only when this device holds the key (M5, `wallet/wallet_content.cpp:16676`)
- [ ] Protect the keys with Touch ID, and try again when it failed (M5, `wallet/wallet_key_protection.cpp:935`)
- [ ] Turn off Touch ID for the wallet by choosing another protection (M5, `platform/mac/wallet_protection_mac.mm:506`)
- [ ] Protect only the wallet with a passcode of its own, without locking the app (M5, `wallet/wallet_key_protection.cpp:944`)
- [ ] Change the passcode of the wallet from the choice of protection (M5, `wallet/wallet_key_protection.cpp:572`)
- [ ] Keep the keys without asking anything, after a warning (M5, `wallet/wallet_key_protection.cpp:975`)
- [ ] Save the choice of protection of the wallet (M5, `wallet/wallet_key_protection.cpp:1413`)
- [ ] Choose what guards the keys of all accounts listed when the passcode of the app is turned off (M5, `wallet/wallet_key_protection.cpp:845`)
- [ ] Delete the stored wallet keys when they can no longer be opened (M5, `wallet/wallet_key_protection.cpp:1055`)
- [ ] Have the keys of the wallet stored encrypted on this device (M5, `storage/storage_domain.cpp:799`)

## Unlocking

- [ ] Confirm an action of the wallet with Touch ID (M5, `platform/mac/wallet_protection_mac.mm:480`)
- [ ] See why Touch ID did not open the wallet: failed, unavailable or not set up (M5, `wallet/wallet_unlock.cpp:185`)
- [ ] Unlock the wallet with the passcode; after too many wrong ones, wait (M5, `wallet/wallet_unlock.cpp:860`)
- [ ] Choose not to be asked for 15 minutes, with Touch ID or passcode (M5, `wallet/wallet_unlock.cpp:145`)
- [ ] Turn asking back on with "Ask next time" in the toast after unlocking (M5, `wallet/wallet_unlock.cpp:88`)
- [ ] Delete the keys of all accounts by "Forgot passcode?", after a warning, only if the app has no lock (M5, `wallet/wallet_unlock.cpp:722`)
