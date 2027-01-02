# Working on Bloodgram

Bloodgram is a Telegram client for the desktop, written in Blood. It gives people what Telegram Desktop 7.6 gives them, and it talks to Telegram's servers the way that program does. It does not copy its looks: the interface is made with Blood's own library, `ui`. Target of 0.0.1: macOS on Apple silicon.

Read these before you write code: [docs/architecture.md](docs/architecture.md), [docs/release.md](docs/release.md), which says what 0.0.1 needs and what waits, your row in [docs/plan.md](docs/plan.md), and the `blood` skill if you have it. `blood guide ui` and the README of the package `ui` explain the library. If you build a section of `app`, [docs/section.md](docs/section.md) and [docs/look.md](docs/look.md) come next.

## Everybody can read this

This repository is public. Each commit, branch, title and text of a pull request is there for everybody at once, and nobody can take it back.

- Nothing about the user, their Mac, their chats, their money or their pictures: not in code, tests or pages, and not in a commit or a pull request. Leave out the folders of this Mac, also when the path begins with `~/`, and what a program printed about it. `tools/check` looks for some of them, but after a push that is too late.
- Pictures show made-up people and chats, never a real account.
- The pair of `api_id` and `api_hash`, the certificate and a ZIP of the program never go into a commit, not even for a moment. `tools/check` looks for the pair, but after a push that is too late: look before.
- A fault that a stranger could use against a person goes to the lead and not into a pull request, until it is repaired.
- A merged branch is deleted.

## Where things are

| | Path |
|---|---|
| The original, commit `9c7a5c6e29`. Read only | `~/.config/bloodgram/original`, a link to the checkout |
| The lab: prototypes, briefs, the scripted original and the decision log. It is not public | `~/.config/bloodgram/lab`, a link to it |
| Blood 0.0.30 | `export PATH="$HOME/.blood/bin:$PATH"` |

## Rules

- **Same abilities, own looks.** Everything a person can do in the original, they can do here. Where a button is and what it looks like is ours to choose.
- **What the server sees is not ours to choose.** Requests, their order where it matters, limits, files, encryption and the way updates are applied follow the original. Read its code before you write yours, and do not write from memory.
- Take what `ui`, `ui.kit`, `ui.app` and `ui.desktop` have before you make something. If they lack it, look in `pkg/parts`, then ask the lead. Do not build a second list, menu or text field.
- Do not copy bugs of the original, unless the server or a stored file depends on them.
- Keep labels few. Leave out a description when the layout already says it.
- Edit only the folders of your work item. If you need a change elsewhere, say so in your result.
- A test with random input takes its seed from outside. Run it with at least five other seeds before a pull request.
- Say which command showed a result. Say what you did not check.
- If the design does not fit what you find, stop and report it with a small example. Do not work around it.

`tools/original PART FILE.cpp` links a C++ file with the object files of the original and runs it in about 4 seconds. Use it when bytes have to be right: messages to the server, keys, encrypted files.

## Before a pull request

```sh
tools/check app/chat app/life_tests.blood   # native libraries, check, lint, and the tests of what you name
```

Name every folder that you touched, and `app/life_tests.blood`, which runs the whole program, when you touched `app`. The lead joins several pull requests on a local branch and runs `tools/check` alone on the result, before each is merged on its own: that is all tests and the build, and only one such run fits on this Mac at a time. If a test outside of your folders fails there, you get it back.

The check compares the generated code with the original's sources, so it needs the checkout of the original.

A fresh checkout has no native libraries. `tools/check` fetches them; `native/build.sh` does it alone, in about a second.

A pull request that changes a screen shows a picture of it, made by a test without a window (`Runner.open_headless`).

Look at the exit code of `tools/check`, not only at the number of tests: a warning of `blood lint` fails it. One of them is `unwired_export`, a `pub fn` or bare `fn` that only tests reach. Make it a free `priv fn` until something calls it; the test files beside it can call that, but not a `priv fn Type.method`.

Merge `origin/main` into your branch and run the check on the result. Do not force-push a branch that has a pull request.

Open the pull request with the base `main` and `stack: false`. One with another base is merged into that branch and never reaches `main`. If your work needs a pull request that is still open, wait for it: each one becomes a single commit of `main`, so a branch that holds another one clashes later.

A branch ends when its pull request is merged. Look at its state before you push: a later commit is on no pull request and gets lost. Start the next change on a new branch from the newest `origin/main`.

Titles look like `feat(chat): select messages`. The title is all that the history of `main` keeps of a pull request, so it says what changed for a person or for the next reader. Keep one topic per pull request. The lead thread reviews and merges.

## Limits

- Never open, read, copy or start a Telegram that is installed here: not `/Applications/Telegram Desktop.app`, not `~/Library/Application Support/Telegram Desktop`, nor any other `tdata` that is not a fixture.
- Never read `~/Desktop`, `~/Documents` or `~/Downloads`.
- No sign-in and no sign-up on Telegram. Only `mtp` tests may reach the network, and only the test data centre.
- No names, email addresses or other personal details in requests to outside services, fixtures or commits. Only the author line of a commit has the user's name.
- No `sudo`. Do not upgrade or remove installed tools.
- The user works on this machine. A test window must not take the keyboard or come to the front: use headless tests, and open a window only when nothing else can answer the question.
- Test bundles use the id `io.github.bloodgram.lab` and claim no links.
- Full app builds, builds of the original and native library builds run through `tools/heavy`. Full test runs are for the lead and wait for each other in `tools/check`; while you work, run single test files. Put `tools/turn` before `blood test`, `blood check` and `blood lint`: two run at a time, and the others wait. One command at a time for each thread. Run `blood check` without a name first in a fresh checkout, after a change of Blood, and whenever `blood check app` or a test refuses names from the tests of other packages (`unbound_name`, such as `mtp.Host`) or `blood test` ends with exit 2: Blood has not loaded all packages, or has thrown them away because the shared cache was too large. If that check fails, its output has the real error; when it passes, the names are back. If single test files still stop there, run `blood check --all-errors` once. After that run `blood check app` before the first `blood test`: it names an error of a type soon, while `blood test --all-errors` over the same code ran for an hour without a word.
- Keep 25 GB of disk free. Only the lead runs `tools/tidy`, which makes room: it takes packages that a running `tools/check` still needs. Never run `blood cache prune` alone: it takes packages from all other checkouts.
