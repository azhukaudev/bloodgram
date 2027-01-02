# passport

Telegram Passport.

- Milestone M5, 47 abilities, about 12,000 lines in the original
- Needs [security](security.md), [links](links.md), [send-files](send-files.md)
- Most of it in the original: `passport/passport_form_controller.cpp`, `passport/passport_panel_controller.cpp`, `passport/ui/passport_details_row.cpp`, `passport/passport_panel_edit_scans.cpp`, `passport/passport_panel_edit_document.cpp`

## Request of a service

- [ ] See which bot asks for personal data (M5, `passport/passport_panel_form.cpp:75`)
- [ ] Read the privacy policy of the service (M5, `passport/passport_panel_form.cpp:135`)
- [ ] Fill in a requested part of the data (M5, `passport/passport_panel_form.cpp:105`)
- [ ] See which documents a service accepts, when one of several is enough (M5, `passport/passport_form_view_controller.cpp:307`)
- [ ] Authorize a service to get the requested data, and see that it succeeded (M5, `passport/passport_panel_form.cpp:38`)
- [ ] Return to the service that asked for the data (M5, `passport/passport_form_controller.cpp:2758`)
- [ ] Confirm stopping the authorization (M5, `passport/passport_form_controller.cpp:2726`)
- [ ] Start again when the request or the data changed meanwhile (M5, `passport/passport_form_controller.cpp:2361`)
- [ ] Update the program when it is too old for a request (M5, `passport/passport_panel_controller.cpp:962`)
- [ ] See in the chat which data and documents were sent to a bot (M5, `history/history_item.cpp:6712`)

## Password

- [ ] Create a password to encrypt the data, needed before anything else (M5, `passport/passport_panel_controller.cpp:698`)
- [ ] Confirm the recovery email with a code (M5, `passport/passport_panel_controller.cpp:731`)
- [ ] Cancel a password setup that waits for the email, after a confirmation (M5, `passport/passport_panel_controller.cpp:721`)
- [ ] Enter the password to open the passport data (M5, `passport/passport_panel_password.cpp:50`)
- [ ] Skip the Passport password for a while after typing it (M5, `data/data_session.cpp:1943`)
- [ ] Recover a forgotten password by email, or see that no email was set (M5, `passport/passport_panel_password.cpp:52`)
- [ ] See a warning that Passport data is lost when the password is reset (M5, `boxes/passcode_box.cpp:884`)

## Documents and scans

- [ ] Choose the type of document to upload (M5, `passport/passport_panel_edit_document.cpp:102`)
- [ ] Upload or replace the front side of a document (M5, `passport/passport_panel_edit_scans.cpp:620`)
- [ ] Upload or replace the main page of a document (M5, `passport/passport_panel_edit_scans.cpp:623`)
- [ ] Upload or replace the reverse side of a document (M5, `passport/passport_panel_edit_scans.cpp:627`)
- [ ] Upload or replace a selfie with the document when it is asked for (M5, `passport/passport_panel_edit_scans.cpp:631`)
- [ ] Upload scans of a document, several files at once, up to the limit (M5, `passport/passport_panel_edit_scans.cpp:227`)
- [ ] Upload scans of a translation when it is asked for (M5, `passport/passport_panel_edit_scans.cpp:542`)
- [ ] See the upload state of a scan (M5, `passport/passport_panel_controller.cpp:46`)
- [ ] See that a scan is too large, has wrong dimensions or cannot be read (M5, `passport/passport_panel_controller.cpp:1096`)
- [ ] Delete a scan (M5, `passport/passport_panel_edit_scans.cpp:95`)
- [ ] Restore a deleted scan (M5, `passport/passport_panel_edit_scans.cpp:98`)
- [ ] Save a document and its details, after the uploads have finished (M5, `passport/passport_panel_edit_document.cpp:221`)
- [ ] Confirm leaving with unsaved changes (M5, `passport/passport_panel_controller.cpp:1430`)

## Personal details and address

- [ ] Enter the name in latin letters, and in the language of the country of residence (M5, `passport/passport_panel_controller.cpp:316`)
- [ ] Enter birth and expiry dates as day, month and year (M5, `passport/ui/passport_details_row.cpp:563`)
- [ ] Go to the previous part of a date with Backspace (M5, `passport/ui/passport_details_row.cpp:495`)
- [ ] Choose citizenship or country of residence from a list (M5, `passport/ui/passport_details_row.cpp:348`)
- [ ] Choose the gender (M5, `passport/ui/passport_details_row.cpp:904`)

## Phone and email

- [ ] Use the phone number or email of the account (M5, `passport/passport_panel_edit_contact.cpp:258`)
- [ ] Enter another phone number, a wrong one is refused (M5, `passport/passport_panel_edit_contact.cpp:294`)
- [ ] Enter another email (M5, `passport/passport_panel_edit_contact.cpp:303`)
- [ ] Save a phone number or email (M5, `passport/passport_panel_edit_contact.cpp:237`)
- [ ] Enter the code that confirms a phone number or email, a wrong one is refused (M5, `passport/passport_panel_edit_contact.cpp:122`)
- [ ] Send the confirmation code again (M5, `passport/passport_panel_edit_contact.cpp:153`)
- [ ] Open Fragment to get the code for an anonymous number (M5, `passport/passport_panel_edit_contact.cpp:143`)

## Deleting data

- [ ] Delete a document after a confirmation, with its details if wanted (M5, `passport/passport_panel_controller.cpp:814`)
- [ ] Delete personal details (M5, `passport/passport_panel_controller.cpp:821`)
- [ ] Delete address information (M5, `passport/passport_panel_controller.cpp:824`)
- [ ] Delete a saved email (M5, `passport/passport_panel_controller.cpp:826`)
- [ ] Delete a saved phone number (M5, `passport/passport_panel_controller.cpp:828`)
