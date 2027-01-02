# security

Passcode and lock, sessions, two-step verification, passkeys, connected sites.

- Milestone M4, 85 abilities, about 22,000 lines in the original
- Needs [settings](settings.md), [intro](intro.md)
- Most of it in the original: `boxes/passcode_box.cpp`, `settings/sections/settings_local_passcode.cpp`, `settings/sections/settings_active_sessions.cpp`, `settings/sections/settings_websites.cpp`, `api/api_authorizations.cpp`

## Setting the local passcode

- [ ] Open the passcode settings from the privacy page (M4, `settings/sections/settings_privacy_security.cpp:623`)
- [ ] Set a local passcode, typed twice; see when the two differ (M4, `settings/sections/settings_local_passcode.cpp:458`)
- [ ] See how strong a new passcode is while typing it (M4, `ui/widgets/passcode_strength_meter.cpp:75`)
- [ ] Get advice for a weak passcode: too short, a word, also Russian, a row of keys, a date (M4, `ui/widgets/passcode_strength_meter.cpp:26`)
- [ ] Enter the passcode to open passcode settings; see when it is wrong or tried too often (M4, `settings/sections/settings_local_passcode.cpp:460`)
- [ ] Change the passcode; the new one must differ (M4, `settings/sections/settings_local_passcode.cpp:1394`)
- [ ] Turn the passcode off after a question (M4, `settings/sections/settings_local_passcode.cpp:1271`)
- [ ] Leave passcode settings by itself after a time without activity (M4, `settings/sections/settings_local_passcode.cpp:108`)
- [ ] Lock the program too, or not, with the passcode that guards the wallet (M5, `settings/sections/settings_local_passcode.cpp:1404`)
- [ ] Choose after how long without use the program locks: 1 or 5 minutes, 1 or 5 hours (M4, `settings/sections/settings_local_passcode.cpp:1536`)
- [ ] Enter an own time in hours and minutes for the automatic lock (M4, `boxes/auto_lock_box.cpp:82`)
- [ ] Let Touch ID unlock, or not (M4, `settings/sections/settings_local_passcode.cpp:1621`)
- [ ] Let the Apple Watch unlock, or not (M4, `settings/sections/settings_local_passcode.cpp:1623`)
- [ ] Let the password of the Mac unlock, or not (M4, `settings/sections/settings_local_passcode.cpp:1624`)
- [ ] See that starting hidden is not possible with a passcode (M4, `settings/sections/settings_advanced.cpp:768`)
- [ ] Have the passcode removed after logging out of the last account, and try again if that fails (M4, `main/main_domain.cpp:502`)

## Locking

- [ ] Lock the program with the button next to search (M4, `dialogs/dialogs_widget.cpp:567`)
- [ ] Open passcode settings from the menu of the lock button (M4, `dialogs/dialogs_widget.cpp:584`)
- [ ] Lock the program with Cmd+L (M4, `core/shortcuts.cpp:568`)
- [ ] Have the program lock itself after a time without activity (M4, `core/application.cpp:1608`)
- [ ] Be asked before locking while a message is recorded; the recording stops (M4, `core/application.cpp:1483`)
- [ ] Have media stop and all other windows and editors hide at the lock, and return afterwards (M4, `core/application.cpp:1451`)
- [ ] See a menu bar icon menu without accounts and notifications while locked (M4, `tray.cpp:98`)
- [ ] Not be able to drop anything on the program while it is locked: `app/drag.blood` takes it now (M4, `history/history_drag_area.cpp:504`)

## Unlocking

- [ ] Unlock with the local passcode; see when it is wrong (M4, `window/window_lock_widgets.cpp:379`)
- [ ] Wait after three wrong passcodes, 5 to 30 seconds (M4, `window/window_lock_widgets.cpp:389`)
- [ ] Unlock with Touch ID, Apple Watch or the password of the Mac, after one passcode entry since start (M4, `window/window_lock_widgets.cpp:337`)
- [ ] Read that a forgotten passcode means signing in again, and log out of all accounts (M4, `window/window_lock_widgets.cpp:217`)
- [ ] Enter the passcode in a box to go on with an action while the program is locked (M4, `window/window_unlock_passcode_box.cpp:146`)

## Two-step verification

- [ ] Open two-step verification from the privacy page, or go on with an unfinished setup (M4, `settings/sections/settings_privacy_security.cpp:560`)
- [ ] Set a password for two-step verification, typed twice (M4, `settings/cloud_password/settings_cloud_password_start.cpp:50`)
- [ ] Add a hint to the password, or skip it (M4, `settings/cloud_password/settings_cloud_password_hint.cpp:80`)
- [ ] Set a recovery e-mail address, or skip it after a warning (M4, `settings/cloud_password/settings_cloud_password_email.cpp:187`)
- [ ] Confirm the recovery e-mail address with a code, or get the code again (M4, `settings/cloud_password/settings_cloud_password_email_confirm.cpp:273`)
- [ ] Abort setting up two-step verification while the e-mail address is not confirmed (M4, `settings/cloud_password/settings_cloud_password_email_confirm.cpp:91`)
- [ ] Enter the password to open its settings, with the hint shown, again after some time (M4, `settings/cloud_password/settings_cloud_password_input.cpp:398`)
- [ ] Change the password (M4, `settings/cloud_password/settings_cloud_password_manage.cpp:149`)
- [ ] Change or set the recovery e-mail address later (M4, `settings/cloud_password/settings_cloud_password_manage.cpp:160`)
- [ ] Turn off two-step verification after a question (M4, `settings/cloud_password/settings_cloud_password_manage.cpp:228`)
- [ ] Set a new password with a code from the recovery e-mail address, and see that it worked (M4, `settings/cloud_password/settings_cloud_password_input.cpp:469`)
- [ ] Without that e-mail address, ask for a reset of the password and wait a week (M4, `settings/cloud_password/settings_cloud_password_input.cpp:291`)
- [ ] See when the password can be reset, or how long to wait before the next try (M4, `settings/cloud_password/settings_cloud_password_input.cpp:477`)
- [ ] Cancel a requested password reset (M4, `settings/cloud_password/settings_cloud_password_input.cpp:518`)
- [ ] Reset the password when the waiting time is over (M4, `settings/cloud_password/settings_cloud_password_input.cpp:473`)
- [ ] Be asked if the password is still remembered: confirm, check it or change it (M4, `settings/sections/settings_main.cpp:1013`)
- [ ] Update the program when it is too old for the password settings of the account (M4, `settings/sections/settings_privacy_security.cpp:421`)

## Email for sign-in codes

- [ ] Change the e-mail for sign-in codes, with a code sent to it; confirm first when a link asked (M4, `settings/sections/settings_privacy_security.cpp:707`)
- [ ] Be asked to set an e-mail for sign-in codes (M4, `data/components/promo_suggestions.cpp:259`)
- [ ] Set that e-mail on a screen the server asks for, and enter its code; see why it was refused (M4, `window/window_setup_email.cpp:236`)
- [ ] Skip that screen when it is allowed, or see that another device has set the e-mail (M4, `window/window_setup_email.cpp:119`)
- [ ] Switch to another account from the screen about the e-mail (M4, `window/window_setup_email.cpp:141`)
- [ ] Log out from the screen about the e-mail (M4, `window/window_setup_email.cpp:132`)

## Passkeys

- [ ] Open passkeys from the privacy page, or read about them when there are none (M4, `settings/sections/settings_privacy_security.cpp:663`)
- [ ] Create a passkey with Touch ID or iCloud Keychain, up to a limit; see when it fails (M4, `settings/sections/settings_passkeys.cpp:98`)
- [ ] Scan a QR code with a phone to add a passkey kept on that phone (M4, `webauthn/cable_box.cpp:112`)
- [ ] Touch a security key to add a passkey or sign in, or cancel; see when no key is found (M4, `webauthn/webauthn_common.cpp:142`)
- [ ] Enter the PIN of a security key; see when it is wrong or blocked (M4, `webauthn/webauthn_common.cpp:164`)
- [ ] See when a passkey was created and last used (M4, `settings/sections/settings_passkeys.cpp:283`)
- [ ] Delete a passkey after a question (M4, `settings/sections/settings_passkeys.cpp:244`)
- [ ] See that the system does not support passkeys (M4, `settings/sections/settings_passkeys.cpp:478`)

## Sessions and websites

- [x] Open the sessions, with their count (M4, `settings/sections/settings_privacy_security.cpp:782`)
- [x] See all sessions with program, place and time, and which are online (M4, `api/api_authorizations.cpp:143`)
- [x] See the session of this device (M4, `settings/sections/settings_active_sessions.cpp:878`)
- [x] See sign-ins that did not give the password (M4, `settings/sections/settings_active_sessions.cpp:923`)
- [x] Rename this device in the list of sessions (M4, `settings/sections/settings_active_sessions.cpp:122`)
- [x] Open a session to see its program, system, IP address and place (M4, `settings/sections/settings_active_sessions.cpp:409`)
- [ ] Let a session take calls or not (M4, `api/api_authorizations.cpp:254`)
- [x] End one session after a question, from the list or its details (M4, `settings/sections/settings_active_sessions.cpp:831`)
- [x] End all other sessions after a question (M4, `settings/sections/settings_active_sessions.cpp:911`)
- [x] Choose after how long without use other sessions end (M4, `settings/sections/settings_active_sessions.cpp:949`)
- [x] Confirm a new sign-in from the bar above the chats, which names device and place (M4, `dialogs/ui/dialogs_top_bar_suggestion_content.cpp:318`)
- [x] Reject a new sign-in there: it is ended, and you read what to do, for at least five seconds (M4, `dialogs/ui/dialogs_top_bar_suggestion_content.cpp:319`)
- [ ] Read an explanation at the top of the chat with sign-in codes (M4, `history/view/history_view_about_view.cpp:1037`)
- [ ] Open websites signed in with Telegram from the privacy page (M4, `settings/sections/settings_privacy_security.cpp:759`)
- [ ] See sites and bots signed in with Telegram, each with browser, IP address and place (M4, `api/api_websites.cpp:46`)
- [ ] Disconnect a website after a question, from the list or its details (M4, `settings/sections/settings_websites.cpp:541`)
- [ ] Block the bot of a website while disconnecting it (M4, `settings/sections/settings_websites.cpp:543`)
- [ ] Disconnect all websites after a question (M4, `settings/sections/settings_websites.cpp:591`)

## Restricted account

- [x] Read why the account is frozen and until when (M4, `chat_helpers/message_field.cpp:1744`)
- [ ] Appeal against the freeze of the account (M4, `chat_helpers/message_field.cpp:1773`)
- [x] See that the account is frozen in place of the field, and write only in the chat for an appeal (M4, `history/history_widget.cpp:9134`)
- [ ] Stop the deletion of the own account with a code sent to its phone; see when the code is wrong (M4, `api/api_confirm_phone.cpp:129`)
- [x] See a screen that asks to confirm the SIM card of the account on the phone (M4, `window/window_lock_widgets.cpp:462`)
- [x] Switch to another account from the screen about the SIM card (M4, `window/window_lock_widgets.cpp:494`)
- [x] Log out from the screen about the SIM card (M4, `window/window_lock_widgets.cpp:505`)
