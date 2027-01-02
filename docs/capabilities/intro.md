# intro

Sign in.

- Milestone M1, 54 abilities, about 12,000 lines in the original
- Needs [shell](shell.md), [data](data.md)
- Most of it in the original: `intro/intro_widget.cpp`, `intro/intro_step.cpp`, `ui/boxes/country_select_box.cpp`, `intro/intro_qr.cpp`, `settings/settings_intro.cpp`

## First page

- [x] Start signing in from a first page (M1, `intro/intro_start.cpp:35`)
- [x] Continue in the language of the system or in English from the sign-in page (M1, `intro/intro_widget.cpp:279`)
- [ ] Open the settings for language, proxy, windows, scale and theme before signing in (M1, `intro/intro_widget.cpp:87`)
- [x] Go back a step with the button or Esc (M1, `intro/intro_widget.cpp:148`)
- [x] Go back to the account that is signed in when adding another one (M1, `intro/intro_widget.cpp:893`)
- [ ] Update the program from the sign-in page (M6, `intro/intro_widget.cpp:327`)
- [x] See the state of the connection on the sign-in page (M1, `intro/intro_widget.cpp:94`)
- [x] See a message of the service while signing in (M1, `intro/intro_widget.cpp:262`)
- [ ] Change language, connection, scale and theme before signing in, and open the FAQ (M1, `settings/settings_intro.cpp:65`)

## Phone number

- [x] Type a phone number and see it grouped as in its country, with dashes for missing digits (M1, `intro/intro_phone.cpp:62`)
- [x] Choose the country from a list, opened with a click, Enter or Space (M1, `ui/boxes/country_select_box.cpp:174`)
- [x] Search a country by name or code (M1, `ui/boxes/country_select_box.cpp:177`)
- [x] Move through the list of countries with the arrow keys (M1, `ui/boxes/country_select_box.cpp:204`)
- [x] See the country that fits the typed code, or that the code is wrong (M1, `intro/intro_phone.cpp:78`)
- [x] Type the country code and go on into the number, extra digits move over (M1, `ui/widgets/fields/special_fields.cpp:107`)
- [x] Go back from the empty number into the country code with Backspace (M1, `ui/widgets/fields/special_fields.cpp:140`)
- [x] See that a phone number is wrong or was used too often to sign in (M1, `intro/intro_phone.cpp:281`)
- [x] Write an e-mail to support when the phone number is banned (M1, `intro/intro_phone.cpp:283`)
- [x] Go to the account that is already here when its number is typed or its sign-in ends (M1, `intro/intro_phone.cpp:192`)
- [x] Go from the phone number to signing in with a QR code (M1, `intro/intro_phone.cpp:127`)

## Code

- [x] Type the code that came in Telegram, by text message, call or e-mail, and see when it is wrong (M1, `intro/intro_code.cpp:400`)
- [x] Ask for the code by text message when it does not come in Telegram (M1, `intro/intro_code.cpp:46`)
- [x] See the time until Telegram calls with the code, and that it is calling or has called (M1, `intro/intro_code.cpp:124`)
- [x] Open Fragment to get the code of an anonymous number (M1, `intro/intro_code.cpp:368`)
- [x] Have the code of a sign-in link filled in (M1, `intro/intro_code.cpp:58`)
- [x] Have the code sent by itself when all digits are typed or pasted, only digits are kept (M1, `intro/intro_code_input.cpp:290`)
- [x] Paste the code from the menu of the field (M1, `intro/intro_code_input.cpp:309`)
- [x] Move between the digits of the code with the arrows, Home and End (M1, `intro/intro_code_input.cpp:269`)
- [x] Set an e-mail for sign-in codes when the server demands it, and confirm it with a code (M1, `intro/intro_email.cpp:128`)

## Password

- [x] Type the password of two-step verification, see its hint and that it is wrong (M1, `intro/intro_password_check.cpp:66`)
- [x] Be told to update when the program is too old for the password of the account (M1, `intro/intro_code.cpp:354`)
- [x] Recover the password with a code sent to the e-mail, after a warning that Passport data is lost (M1, `intro/intro_password_check.cpp:48`)
- [x] Go back from the recovery code to the password (M1, `intro/intro_password_check.cpp:49`)
- [x] Set a new password after recovering access (M1, `intro/intro_password_check.cpp:242`)
- [x] See what to do when no recovery e-mail is set or it is out of reach (M1, `intro/intro_password_check.cpp:323`)
- [x] Delete the account and start anew when the password is lost, after a question (M1, `intro/intro_widget.cpp:625`)
- [x] See how long to wait before the account can be deleted and started anew (M1, `intro/intro_widget.cpp:609`)

## QR code and passkey

- [x] Sign in by scanning a QR code with the phone, renewed before it runs out (M1, `intro/intro_qr.cpp:309`)
- [x] Go from the QR code to the phone number (M1, `intro/intro_qr.cpp:372`)
- [ ] Sign in with a passkey, and see when that failed; a password may still be asked (M1, `intro/intro_qr.cpp:397`)
- [ ] Scan a QR code with the phone that holds the passkey, and follow the steps until done (M1, `webauthn/cable_box.cpp:113`)
- [ ] See that a passkey from a phone needs Bluetooth, or that this Mac has none (M1, `webauthn/cable_box.cpp:217`)
- [ ] Cancel the passkey through a phone, or see that it failed (M1, `webauthn/cable_box.cpp:174`)
- [ ] Use a security key for the passkey; see when none is found or it holds none for Telegram (M1, `webauthn/cable_box.cpp:225`)
- [ ] Choose the account when a security key holds passkeys of several (M1, `webauthn/webauthn_common.cpp:522`)

## New account

- [ ] Choose a photo, first and last name for a new account (M1, `intro/intro_signup.cpp:28`)
- [x] Type the last name first in languages with that order (M1, `intro/intro_signup.cpp:35`)
- [x] Read the terms of service when signing up (M1, `intro/intro_widget.cpp:523`)
- [x] Agree to the terms of service or decline them when signing up (M1, `intro/intro_widget.cpp:662`)

## After signing in

- [x] See new terms of service, then accept them or decline and delete the account (M1, `apiwrap.cpp:428`)
- [ ] Take over whether accounts are muted, and show folders right from the first start of an account (M4, `intro/intro_step.cpp:239`)
- [x] Confirm your age when the terms of service ask for it (M1, `window/window_lock_widgets.cpp:584`)
- [x] Decline new terms and delete the account, after two questions (M1, `window/window_controller.cpp:368`)
- [ ] Go to the channel named in the terms after agreeing to them (M1, `window/window_controller.cpp:316`)
