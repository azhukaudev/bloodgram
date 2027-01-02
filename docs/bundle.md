# The program for a person

`tools/bundle` makes `Bloodgram.app`, which a person starts and signs in with.

1. Telegram wants to know each program. Sign in at <https://my.telegram.org>, open "API development tools" and create an app. The page shows its `api_id` and `api_hash`.
2. Write both into `~/.config/bloodgram/telegram-api`, a line each, first the `api_id`. Then nobody else may read it: `chmod 600 ~/.config/bloodgram/telegram-api`.
3. Run `tools/certificate` once. It makes the certificate that the program is signed with. See [The signature](#the-signature).
4. Run `tools/bundle`. It prints where the program is: `build.noindex/Bloodgram.app`. Move it where you like and start it.

Your accounts are in `~/Library/Application Support/Bloodgram`. A new bundle takes them over.

## For other people

`tools/bundle --zip` makes three files in `build.noindex`, which git ignores:

- `Bloodgram-VERSION.zip`, the program as other people get it. It needs our certificate, see [The signature](#the-signature).
- `Bloodgram-VERSION.zip.sha256`, its checksum. `shasum -a 256 -c` reads it.
- `bloodgram.rb`, the cask for the tap `azhukaudev/homebrew-tap`: `tools/cask/bloodgram.rb` with the version and the checksum.

The tool unpacks the ZIP again and compares: the signature, each file and who may read it. It uploads nothing. The key is in the ZIP, readable for every user of the other Mac, because each of them may start the program. So never put the ZIP into the repository.

The cask leaves the quarantine of macOS as it is, and tells the person how to allow the first start. `brew uninstall --zap` moves our folders in `~/Library` to the Trash, and with them the accounts. What a person saved in `~/Downloads/Bloodgram` stays.

## The licences

`Contents/Resources/Licences` has our own licence, `LEGAL`, and `Libraries.txt` with those of everything that is linked in. That is `native/licences.txt`. `tools/licences` writes it from the sources of the libraries, and `tools/bundle_test` fails when a library or Blood has changed since.

## The key

The pair is a secret. `tools/bundle` puts it into `Contents/Resources/telegram-api`, and only the program in that bundle reads it (`net.Api`). The original has its pair in its binary. Here it never reaches the compiler, because the cache of Blood keeps every source. Whoever gets the bundle can read the pair, as in the original.

Every other build has the pair for tests, `net.API_ID`. It asks for `--folder PATH` and never opens the folder of the person, whose accounts belong to the other pair.

## When it ends by itself

- `~/Library/Logs/Bloodgram/ended.txt` has the last ten times: when, the version, the kind of the fault, the function with file and line, and the addresses that led there. No names and no texts of chats, so a person can send it to somebody. `atos -o Bloodgram.app/Contents/MacOS/Bloodgram ADDRESS` says what it knows about an address, with the program of the same version.
- `~/Library/Logs/DiagnosticReports/Bloodgram-*.ips` is from macOS, for faults in the libraries. For a fault that the code in Blood finds, macOS writes nothing.
- `~/Library/Logs/Bloodgram/network.txt` has what was slow (700 ms and more): the kind of the request, how long it waited here, on the way and here again, gaps in the updates, and how the connection goes. An `Event` has no field for a name, a text, a number or an address. One run writes 64 KB at most. Code: `app/journal`.

The program writes its own at the next start. Until then the words of the fault are in `last-words` in the folder of the accounts, and there may be a name or a text in them: send only `ended.txt`. Started from a terminal, it says everything there and keeps nothing.

## Links

The bundle claims no links. With `--links` it claims `tg:`, `tonsite:` and `ton:`, and macOS may take them from Telegram as soon as it sees the bundle. `tools/bundle --plist` shows what a bundle would claim.

## The signature

`tools/certificate` makes a certificate named "Bloodgram", valid for 20 years, in `~/.config/bloodgram/signing`. Nobody has to trust it. It only has to stay the same: macOS then sees one program in all versions and asks once for the microphone, notifications and the folder for downloads.

Keep a copy of that folder in a safe place. It holds the private key, so whoever has it can sign a program that macOS takes for this one. Without it the next version is another program for macOS, and it asks again. The tool never replaces a certificate that is there.

The certificate is in a keychain file of its own, whose password is beside it. `tools/bundle` opens it, signs and shuts it again. The login keychain, the list of keychains and the trust settings stay as they are.

Both ways of signing switch on the hardened runtime of macOS: no other program can put its code into ours, where it would have the accounts and the microphone. `tools/Bloodgram.entitlements` names the only right that it asks for, the microphone. `tools/bundle` refuses a bundle without the runtime or with any other right, and `tools/bundle --check APP` looks at one that is there. `leaks` and a debugger cannot look into such a program either, while `sample`, `footprint` and `ps` can. A program straight from `blood build app.main` is open to all of them.

Without that folder `tools/bundle` signs only for this Mac. Its last line says which of both it was, and names the folder.

A bundle for a test gets a certificate of its own. `BLOODGRAM_SIGNING` names another folder for both tools: `BLOODGRAM_SIGNING=FOLDER tools/certificate` makes it, and `BLOODGRAM_SIGNING=FOLDER tools/bundle` signs with it. `BLOODGRAM_API` does the same for the pair.

On another Mac macOS stops the first start, because Apple does not know the certificate. The person allows it once in System Settings, Privacy & Security, "Open Anyway".
