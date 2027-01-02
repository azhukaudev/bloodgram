# How it looks

Calm, dense enough for a day of work, and the same everywhere. The looks come from `ui` and `ui.kit`; this page says which of their values to take when. If a value you need is missing, ask the lead and do not invent one.

## Colours

Never write a colour as a number. Pictures, senders' names and what the server sends have their own.

| For | Take |
|---|---|
| Background of a window | `a.look.colors().bg` |
| A bubble, a field, a row under the pointer | `.surface` |
| The chosen row, a line between two areas | `.border` |
| Text | `.text` |
| The second line of a row, a time | `.muted` |
| What cannot be used now | `.subtle` |
| The one main button of a screen, a count of unread messages, what is switched on | `.accent` |
| A link, a name that opens something | `a.look.tint(.Link)` |
| Online, done | `.tint(.Ok)` |
| An error, and what cannot be undone | `.tint(.Danger)` |

The accent is red, so it never means "wrong" and never colours a text. The one exception is the name of the open folder in the column at the left.

## Sizes, in points

| | |
|---|---|
| Text | 13; 11.5 for a time or a count; 15 semibold for the title of a page; 20 for the first page |
| Space | 4, 8, 12, 16, 24 |
| Row of a chat | 56 high, picture 40 |
| Row of a person or a setting | 44 high, picture 32 |
| Column of the folders, at the left from the start | 72 wide, picture 24, name 11 on up to three lines |
| Head of a column | 44 |
| Head of the column in the upper left corner of a window | `shell.head`: 44 below red, yellow and green. A chat or a page that takes the whole window begins beside them, `shell.lead` |

Numbers that change in place use the face with digits of one width.

## What to take

| For | Take |
|---|---|
| A menu | `ui.kit.menu_with` |
| The main menu | `ui.kit.drawer` at the left edge, 300 wide and over the whole window. It slides in; `settings.draw_over` shows how |
| A line to type in | `parts.fields.field`, with `parts.fields.Secret` for a password. A field with a style of your own gets no `color`, or its hint is as bright as typed text |
| Pages over the chats, as the settings | `settings.frame`: a `ui.kit.dialog` 420 wide with a way back; the whole window below 460 |
| A question | `ui.kit.dialog`: one sentence, and buttons that say what they do, as "Delete" and "Cancel" |
| What is over in a moment | `ui.kit.toast` |
| Something small beside its button | `ui.kit.popover` |
| A sign | a symbol of the system through `v.icon`, or `ui.kit.icon_button`, always with a label for VoiceOver |
| A QR code | `parts.qr.encode` once, into the state; `parts.qr.drawing`, always dark on white |
| A long list | `v.list` with `ui.ListAt` |

A part that a second section needs moves to `pkg/parts`.

## Words

Phrases come from `lng`. Leave out a description when the layout already says it, and a label when the field or the button does.

## Movement

- What a person does a hundred times a day does not move: opening a chat, going through a list with the keys, typing.
- Everything else is over within 200 ms, starts where it was touched, and can be turned back halfway.
- Nothing jumps. What is still loading has its size from the start.

## Every screen has these

- Loading: nothing for 300 ms, then the shape of what comes. Empty. Failed, with a way on. No connection.
- A name of one letter, a name of 60 letters without a space, Arabic, an emoji as a name. A count of 0, 1 and 1,234,567.
- A window as small as it gets, and one as wide as the screen.
- The keyboard alone: Tab and arrows reach everything, Enter does it, Esc goes one step back.

Save pictures of the normal case in dark and in light and of the worst case, look at them, and put them into the pull request.
