# The day of 0.0.1

[release.md](release.md) says what has to be done before. Here are the commands, in their order. The source is public already. Nothing of the release goes out before row 8, and the lead begins row 8 only after the user has said "go".

```sh
LAB=~/.config/bloodgram/lab
OUT=$LAB/release/0.0.1    # a new folder. The ZIP has the pair in it, so it never goes into a repository
REPO=azhukaudev/bloodgram
TAP=azhukaudev/homebrew-tap
```

## Before

| | Who | Do | It worked when |
|---|---|---|---|
| 1 | User | Copy `~/.config/bloodgram/signing` to a safe place | Without it the next version is another program for macOS |
| 2 | Lead | On the last commit of `main`: `tools/check`, `tools/sanitize`; Links: 600 walks each from 20000, 30000, 40000 and 50000 on, `WALK_SEEDS=20000:600 WALK_STEPS=90 blood test app/walk -k 'a walk' --timeout 7200 --show-output` and so on | Each ends with exit code 0, and each batch with `0 finds in 600 walks` |
| 3 | Lead | `git tag v0.0.1 && git switch --detach v0.0.1 && git status --porcelain`. The tag stays on this Mac | The last one prints nothing |
| 4 | Lead | `tools/source --libraries $OUT v0.0.1` | `ok:` |
| 5 | Links | `$LAB/release/rehearsal/stranger.sh`: clones the tag and builds it in an empty home folder, with the libraries of row 4 | `bloodgram --version` says 0.0.1 |
| 6 | Lead | `tools/bundle --zip $OUT`, then `cd $OUT && shasum -a 256 -c *.sha256`, then `T=$(mktemp -d)/Casks && mkdir $T && cp bloodgram.rb $T && brew style $T/bloodgram.rb`, since Homebrew knows a cask by the name of that folder | `ok: … signed with the certificate`, `OK`, `no offenses` |
| 7 | User | Use the program from this ZIP for a week, and once on another Mac, sent with AirDrop. Then say "go" | "Open Anyway" comes once, and no fault of step 4 in release.md |

After a fault: repair it on `main`, `git tag -d v0.0.1`, empty `$OUT`, and begin at row 2. The ZIP that goes out is the one that was tried, never one built again.

## After the "go"

| | Who | Do | It worked when |
|---|---|---|---|
| 8 | Lead | `git push origin v0.0.1` | `git ls-remote --tags https://github.com/$REPO` shows the commit of row 3 |
| 9 | Lead | `gh release create v0.0.1 -R $REPO --draft --verify-tag -t "Bloodgram 0.0.1" -F docs/versions/0.0.1.md $OUT/Bloodgram-0.0.1.zip $OUT/Bloodgram-0.0.1.zip.sha256 $OUT/Bloodgram-0.0.1-libraries.tar` | The draft has three files |
| 10 | Lead | `gh release edit v0.0.1 -R $REPO --draft=false` | In an empty folder: `curl -fLO https://github.com/$REPO/releases/download/v0.0.1/Bloodgram-0.0.1.zip && shasum -a 256 -c $OUT/*.sha256` says `OK` |
| 11 | Lead | In the folder of the tap, which is there already: read what it has, since all of it goes out. Put `$OUT/bloodgram.rb` into `Casks` and a line for it into its README, commit. Then `gh repo create $TAP --public` and `git push -u origin main` | `curl -f https://raw.githubusercontent.com/$TAP/main/Casks/bloodgram.rb` prints it with the checksum of row 6 |
| 12 | Lead | Put [these lines](#the-readme) into the README, by a pull request | `https://github.com/$REPO` shows them to somebody who is not signed in |
| 13 | User | On another Mac: `brew install --cask azhukaudev/tap/bloodgram`, open it, sign in | The chats are there. "About" leads to the source |

### The README

In place of the line "It is not released yet":

````md
[What 0.0.1 can do, how to start it and how to remove it](docs/versions/0.0.1.md)

## Install

macOS 15 or newer on Apple silicon:

```sh
brew install --cask azhukaudev/tap/bloodgram
```
````

Under "Build", behind the commands:

```md
If an address of a library has gone, take `Bloodgram-VERSION-libraries.tar` from [the release](https://github.com/azhukaudev/bloodgram/releases). It has the sources of all of them: unpack it and run `BLOODGRAM_SOURCES=FOLDER native/build.sh`.
```

## Back

- **Rows 8 and 9:** `gh release delete v0.0.1 -R $REPO`, then `git push --delete origin v0.0.1`.
- **After row 10:** take the cask out of the tap first (`git revert`, push), so nobody new installs it. Then `gh release edit v0.0.1 -R $REPO --draft`, which hides the ZIP. The source stays: whoever has the program may ask for it (GPLv3). Who installed it keeps it.
- **A repair is 0.0.2.** Never put another ZIP under the same version: its checksum is in the cask, and Homebrew would refuse it or not notice it.

## A move to the organisation, later

The user opens the settings of `$REPO`, "Transfer ownership", and names `bloodgram`. They need the right to create repositories there, and somebody without a sign-in has to see `https://github.com/bloodgram` (404 on 1 January). GitHub then [sends old links, `git clone`, `git fetch` and `git push` to the new place](https://docs.github.com/en/repositories/creating-and-managing-repositories/transferring-a-repository), and the files of a release, too (seen with a repository that had moved). So 0.0.1, its page "About" and its cask go on working. That ends for good when somebody makes a new repository or a fork at the old address. The next version names the new address everywhere, and the cask does at once.
