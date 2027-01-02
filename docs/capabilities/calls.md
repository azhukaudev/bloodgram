# calls

Calls between two people.

- Milestone M5, 79 abilities, about 16,000 lines in the original
- Needs [profile](profile.md), [notifications](notifications.md)
- Most of it in the original: `calls/calls_call.cpp`, `calls/calls_panel.cpp`, `calls/calls_instance.cpp`, `settings/sections/settings_calls.cpp`, `calls/calls_box_controller.cpp`

## Calls window

- [ ] Open the list of recent calls from the main menu (M5, `window/window_main_menu.cpp:744`)
- [ ] See for each logged call whether it was incoming, outgoing or missed, and when it was (M5, `calls/calls_box_controller.cpp:449`)
- [ ] See repeated calls with one person as one row with a count (M5, `calls/calls_box_controller.cpp:501`)
- [ ] See a note when there were no calls yet (M5, `calls/calls_box_controller.cpp:667`)
- [ ] Open the message of a logged call in its chat by a click or from the menu (M5, `calls/calls_box_controller.cpp:675`)
- [ ] Call a person again from the call log (M5, `calls/calls_box_controller.cpp:686`)
- [ ] Delete an entry of the call log with all calls in it (M5, `calls/calls_box_controller.cpp:654`)
- [ ] Clear the whole call log (M5, `calls/calls_box_controller.cpp:789`)
- [ ] Clear the call log for the other side too (M5, `calls/calls_box_controller.cpp:795`)
- [ ] Open call settings from the calls window (M5, `calls/calls_box_controller.cpp:970`)

## Starting a call

- [ ] Call a person by the button in the top bar of the chat or on the profile (M5, `history/view/history_view_top_bar_widget.cpp:155`)
- [ ] Start a voice call from the right-click menu of the call button (M5, `history/view/history_view_top_bar_widget.cpp:474`)
- [ ] Start a video call from the right-click menu of the call button (M5, `history/view/history_view_top_bar_widget.cpp:477`)
- [ ] Start a call by Cmd+Shift+K in a private chat (M5, `core/shortcuts.cpp:634`)
- [ ] Call back by clicking a call in the chat (M5, `history/view/media/history_view_call.cpp:79`)
- [ ] Start a prepared call with its button or Enter (M5, `calls/calls_panel.cpp:310`)
- [ ] Start a prepared call with video right away (M5, `calls/calls_panel.cpp:1858`)
- [ ] Cancel a call before it starts or when the line is busy (M5, `calls/calls_panel.cpp:150`)
- [ ] Call again a person who was busy (M5, `calls/calls_panel.cpp:512`)
- [ ] See that a person does not accept calls because of privacy settings (M5, `calls/calls_instance.cpp:287`)
- [ ] See that the other person's app does not support calls (M5, `calls/calls_call.cpp:1782`)
- [ ] See that a call failed because of the sound card (M5, `calls/calls_call.cpp:1805`)
- [ ] Return to the current call when starting another one (M5, `calls/calls_instance.cpp:281`)
- [ ] Confirm ending a call before joining a video chat or live stream (M5, `calls/calls_instance.cpp:468`)

## Receiving a call

- [ ] Get rung by a call from a person, with sound and a window (M5, `calls/calls_call.cpp:438`)
- [ ] Answer an incoming call with its button (M5, `calls/calls_panel.cpp:514`)
- [ ] Decline an incoming call with its button (M5, `calls/calls_panel.cpp:147`)
- [ ] Accept a call with Enter or decline it with Escape (M5, `calls/calls_panel.cpp:313`)
- [ ] Have a call end by itself when nobody answers or it cannot connect (M5, `mtproto/mtproto_config.h:35`)
- [ ] Grant access to microphone and camera when a call needs them, in system settings after a refusal (M5, `calls/calls_instance.cpp:1262`)
- [ ] Accept calls on this device or not, from call settings and notification settings (M5, `settings/sections/settings_calls.cpp:422`)

## During a call

- [ ] See the state of a call: ringing, connecting, busy, failed, ended (M5, `calls/calls_panel.cpp:1959`)
- [ ] See how long the call lasts (M5, `calls/calls_panel.cpp:1997`)
- [ ] See the signal strength of a call (M5, `calls/calls_signal_bars.cpp:28`)
- [ ] Compare four emoji to check that a call is encrypted (M5, `calls/calls_emoji_fingerprint.cpp:201`)
- [ ] Hear sounds for ringing, busy, connecting and ended calls (M5, `calls/calls_instance.cpp:190`)
- [ ] End a call (M5, `calls/calls_panel.cpp:518`)
- [ ] Mute or unmute the microphone in a call (M5, `calls/calls_panel.cpp:437`)
- [ ] Switch the microphone in a call by Cmd+Shift+I (M5, `core/shortcuts.cpp:635`)
- [ ] Turn the camera on or off, or learn why not: no camera, no support there, not connected yet (M5, `calls/calls_panel.cpp:469`)
- [ ] Switch the camera in a call by Cmd+Shift+O (M5, `core/shortcuts.cpp:636`)
- [ ] Share a chosen screen or window in a call (M5, `calls/calls_panel.cpp:462`)
- [ ] Share system audio together with the screen in a call (M5, `calls/calls_call.cpp:1632`)
- [ ] Stop sharing the screen in a call (M5, `calls/calls_panel.cpp:450`)
- [ ] Choose the camera during a call (M5, `calls/calls_panel.cpp:1130`)
- [ ] Choose speakers and microphone during a call by the small arrow on the button (M5, `calls/calls_panel.cpp:1136`)
- [ ] Choose the system default device in the device menu of a call (M5, `calls/ui/calls_device_menu.cpp:140`)
- [ ] Change the volume of the other person up to 200%, kept for each person (M5, `calls/calls_panel.cpp:1175`)
- [ ] See the photo of the person you call (M5, `calls/calls_userpic.cpp:57`)
- [ ] See your own camera picture in a corner of the call window (M5, `calls/calls_video_bubble.cpp:104`)
- [ ] See that the other person's microphone is off (M5, `calls/calls_panel.cpp:948`)
- [ ] See that the other person's battery is low (M5, `calls/calls_panel.cpp:985`)

## Window and bar

- [ ] Pin the call window on top of other windows; it stays there unless maximized (M5, `calls/calls_panel.cpp:1335`)
- [ ] Show a call in full screen with a button or shortcut, and leave it with Escape (M5, `calls/calls_panel.cpp:1355`)
- [ ] Minimize the active call window with a shortcut (M5, `calls/calls_instance.cpp:1190`)
- [ ] See controls hide when the pointer leaves the call window (M5, `calls/calls_panel.cpp:332`)
- [ ] See the name of a call button on hover when labels are hidden (M5, `calls/calls_panel.cpp:1692`)
- [ ] Close the call window and keep the call going (M5, `calls/calls_panel.cpp:1801`)
- [ ] Open the call window from the bar in the main window (M5, `calls/calls_top_bar.cpp:417`)
- [ ] Mute the current call or video chat from the bar in the main window (M5, `calls/calls_top_bar.cpp:291`)
- [ ] End the current call from the bar in the main window (M5, `calls/calls_top_bar.cpp:425`)
- [ ] Keep the computer awake during a call (M5, `calls/calls_panel.cpp:1832`)
- [ ] Have the active call hung up before the program quits (M5, `calls/calls_instance.cpp:933`)

## After a call

- [ ] See how long a finished call took (M5, `calls/calls_panel.cpp:1931`)
- [ ] Rate the quality of a finished call with one to five stars (M5, `calls/calls_rate_call.cpp:128`)
- [ ] Write a comment after a low rating of a call (M5, `ui/boxes/rate_call_box.cpp:85`)
- [ ] Close the window of a finished call (M5, `calls/calls_rate_call.cpp:461`)
- [x] See in the chat when a call was, how long it lasted and whether it was missed or declined (M5, `history/view/media/history_view_call.cpp:55`)

## Settings

- [ ] Choose the speakers (M3, `settings/sections/settings_calls.cpp:167`)
- [ ] Choose the microphone and see its level (M3, `settings/sections/settings_calls.cpp:204`)
- [ ] Use the same devices for calls (M5, `settings/sections/settings_calls.cpp:242`)
- [ ] Choose other speakers for calls (M5, `settings/sections/settings_calls.cpp:276`)
- [ ] Choose another microphone for calls (M5, `settings/sections/settings_calls.cpp:291`)
- [ ] Choose the camera and see its picture (M5, `settings/sections/settings_calls.cpp:355`)
- [ ] Use the default device of the system (M3, `settings/sections/settings_calls.cpp:522`)
- [ ] See chosen devices that are not connected now (M3, `settings/sections/settings_calls.cpp:534`)
- [ ] Open system settings from the choice of microphone when access is not allowed (M3, `settings/sections/settings_calls.cpp:762`)
- [ ] Open the sound settings of the system (M5, `settings/sections/settings_calls.cpp:441`)
- [ ] Have calls connect without the proxy, which never carries them (M5, `mtproto/mtproto_proxy_data.cpp:504`)
