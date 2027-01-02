# payments

Invoices, cards, receipts.

- Milestone M5, 42 abilities, about 11,000 lines in the original
- Needs [message](message.md), [security](security.md)
- Most of it in the original: `history/history.cpp`, `payments/payments_checkout_process.cpp`, `payments/ui/payments_panel.cpp`, `payments/ui/payments_field.cpp`, `payments/ui/payments_form_summary.cpp`

## Invoice in a chat

- [ ] See the picture, title and price of an invoice that is not paid yet (M5, `history/view/media/history_view_invoice.cpp:63`)
- [ ] See that an invoice is a test, in the chat and in the form (M5, `history/view/media/history_view_invoice.cpp:79`)
- [ ] See that an invoice was paid and has a receipt (M5, `history/view/media/history_view_invoice.cpp:77`)
- [ ] See that a payment was made, once or as a subscription (M5, `history/history_item.cpp:8897`)
- [ ] Open the receipt with its date from the message about a payment (M5, `history/history_item.cpp:4624`)
- [ ] See that a payment was given back (M5, `history/history_item.cpp:7372`)

## Order

- [ ] Open the form of an invoice and pay it (M5, `payments/ui/payments_form_summary.cpp:84`)
- [ ] Pay an invoice inside a web app (M5, `inline_bots/bot_attach_web_view.cpp:1741`)
- [ ] See prices, shipping, tip and total of an order (M5, `payments/ui/payments_form_summary.cpp:370`)
- [ ] See prices with the right symbol, place and digits for each currency (M5, `ui/text/format_values.cpp:174`)
- [ ] Add a tip by typing an amount, up to the largest allowed (M5, `payments/ui/payments_form_summary.cpp:362`)
- [ ] Choose a suggested tip or take it back (M5, `payments/ui/payments_form_summary.cpp:404`)
- [ ] See who processes a payment (M5, `payments/ui/payments_panel.cpp:455`)
- [ ] See that an item is already paid (M5, `payments/payments_checkout_process.cpp:496`)
- [ ] Close the form without paying, after a confirmation if it was changed (M5, `payments/ui/payments_form_summary.cpp:178`)

## Name and delivery

- [ ] Enter a name for an order (M5, `payments/ui/payments_edit_information.cpp:166`)
- [ ] Enter an email for an order (M5, `payments/ui/payments_edit_information.cpp:174`)
- [ ] Enter a phone number for an order (M5, `payments/ui/payments_edit_information.cpp:182`)
- [ ] See that phone and email go to the payment provider (M5, `payments/ui/payments_edit_information.cpp:197`)
- [ ] Enter a shipping address, and open it again from the form (M5, `payments/ui/payments_form_summary.cpp:522`)
- [ ] See that delivery to the chosen country is not available (M5, `payments/payments_checkout_process.cpp:547`)
- [ ] Save shipping information for later (M5, `payments/ui/payments_edit_information.cpp:209`)
- [ ] Choose a shipping method with its price; be asked for it before paying (M5, `payments/ui/payments_form_summary.cpp:533`)

## Card and payment method

- [ ] Open the choice of payment method (M5, `payments/ui/payments_form_summary.cpp:501`)
- [ ] Choose another payment method of the shop (M5, `payments/ui/payments_panel.cpp:670`)
- [ ] Pay with a saved card (M5, `payments/ui/payments_panel.cpp:676`)
- [ ] Add a new card and confirm it (M5, `payments/ui/payments_panel.cpp:680`)
- [ ] Enter card number, expiry date and code; Backspace goes to the previous field (M5, `payments/ui/payments_edit_card.cpp:307`)
- [ ] Enter the name of the card holder (M5, `payments/ui/payments_edit_card.cpp:339`)
- [ ] Enter billing country and zip code (M5, `payments/ui/payments_edit_card.cpp:355`)
- [ ] Save card information for later (M5, `payments/ui/payments_edit_card.cpp:378`)
- [ ] See that saving a card needs two-step verification, and set a password (M5, `payments/payments_checkout_process.cpp:920`)
- [ ] Enter the account password to pay with a saved card (M5, `payments/payments_checkout_process.cpp:896`)
- [ ] Enter a card on the page of a payment provider (M5, `payments/ui/payments_panel.cpp:456`)
- [ ] Save data entered on the page of a payment provider (M5, `payments/ui/payments_panel.cpp:473`)

## Terms, warnings and errors

- [ ] Accept the terms of a purchase; be asked for it before paying (M5, `payments/ui/payments_panel.cpp:763`)
- [ ] Accept the terms of a subscription (M5, `payments/ui/payments_panel.cpp:762`)
- [ ] Open the terms of a shop (M5, `payments/ui/payments_panel.cpp:780`)
- [ ] See once per bot that Telegram does not see card data (M5, `payments/ui/payments_panel.cpp:735`)
- [ ] See that the card was declined (M5, `payments/payments_checkout_process.cpp:563`)
- [ ] See that a payment failed and the card was not billed (M5, `payments/payments_checkout_process.cpp:592`)
- [ ] See that the bot did not answer in time (M5, `payments/payments_checkout_process.cpp:596`)
