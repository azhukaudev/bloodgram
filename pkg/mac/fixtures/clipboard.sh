#!/bin/sh
# Copies from Telegram Desktop's own code to Bloodgram and back, on pasteboards that no other program looks at.
cd "$(dirname "$0")/../../.."
PATH="$HOME/.blood/bin:$PATH"
cpp=pkg/mac/fixtures/clipboard.cpp
board=bloodgram.test.$$
tools/original td_ui $cpp write $board.theirs 2>/dev/null || exit 1
THEIRS=$board.theirs OURS=$board.ours blood test mac -k "read each other" || exit 1
for kind in ours ours.picture ours.jpeg; do
    tools/original td_ui $cpp read $board.$kind 2>/dev/null | sed "/^[a-z]* *$/d; s/^/$kind: /" &
done
wait
