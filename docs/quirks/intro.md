# Signing in: original behaviour we keep on purpose

For `app/intro`. What belongs here is in [README.md](README.md).

| Where in the original | What it does | Where the port shows it |
|---|---|---|
| `intro_phone.cpp:214`, `special_fields.cpp:213` | `auth.sendCode` gets the number as it stands in the fields, with the spaces of its country: `+999 66 2 0001`. All later requests get the digits only | `app/intro` test "a person signs in with the keyboard alone" |
| `intro_code.cpp:199` | Leaving the page of the code asks for `auth.cancelCode`, but the page and its sender are deleted in the same call, before the request goes out. So the server never hears of it, and we do not send it. Found by reading, not by a run | none |
