# voice

Recording voice and video messages, dictation, voice to text.

- Milestone M3, 77 abilities, about 23,000 lines in the original
- Needs [compose](compose.md), [player](player.md)
- Most of it in the original: `history/view/controls/history_view_voice_record_bar.cpp`, `ui/controls/round_video_recorder.cpp`, `history/view/controls/history_view_voice_live_text.cpp`, `speech/speech_store.cpp`, `history/view/media/history_view_document.cpp`

## Recording

- [ ] Hold the button to record a voice or video message and release it to send (M3, `history/view/controls/history_view_voice_record_bar.cpp:2866`)
- [ ] Switch between voice and video message by clicking the record button of an empty field (M3, `ui/controls/send_button.cpp:104`)
- [x] See a hint on how to record when the button is only clicked (M3, `history/history_widget.cpp:1526`)
- [x] Record a voice message by Cmd+R in an open chat, already locked (M3, `core/shortcuts.cpp:630`)
- [ ] Record a round video message by a key; none is set at first (M3, `core/shortcuts.cpp:148`)
- [x] Lock a recording by dragging up, to go on without holding (M3, `history/view/controls/history_view_voice_record_bar.cpp:2800`)
- [x] Cancel a recording by releasing the button outside the field (M3, `history/view/controls/history_view_voice_record_bar.cpp:3297`)
- [x] Cancel a recording with the cancel button (M3, `history/view/controls/history_view_voice_record_bar.cpp:2888`)
- [ ] Pause a voice or video message (M3, `history/view/controls/history_view_voice_record_bar.cpp:2737`)
- [ ] Go on recording a paused voice or video message (M3, `history/view/controls/history_view_voice_record_bar.cpp:2747`)
- [x] See the level of the microphone while recording (M3, `media/audio/media_audio_capture.cpp:249`)
- [ ] Record from the chosen microphone (M3, `media/audio/media_audio_capture.cpp:198`)
- [x] Have a recording stop at its longest, 100 minutes for voice, and wait for sending when locked (M3, `history/view/controls/history_view_voice_record_bar.cpp:3396`)
- [ ] Record a round video message of up to 60 seconds (M3, `ui/controls/round_video_recorder.cpp:45`)
- [ ] Record a video message as a circle, heart, hexagon or squircle (M3, `ui/controls/round_video_recorder.cpp:1786`)
- [ ] Change the shape of a video message while recording it (M3, `ui/controls/round_video_recorder.cpp:1804`)
- [ ] Learn that some shapes of video messages need Premium (M3, `ui/controls/round_video_recorder.cpp:1843`)
- [x] Be told that no microphone can be used when starting to record (M3, `history/history_widget.cpp:1486`)
- [ ] Be told that no camera can be used when starting to record (M3, `history/history_widget.cpp:1490`)
- [ ] Let others see that you record a voice or video message (M3, `history/view/controls/history_view_voice_record_bar.cpp:3403`)
- [ ] Be told that voice or video messages are not allowed in the chat (M3, `history/view/controls/history_view_voice_record_bar.cpp:3020`)
- [ ] Be told that a person does not accept voice and video messages (M3, `history/view/controls/history_view_voice_record_bar.cpp:3042`)

## Checking and sending

- [x] Listen to a paused recording before sending (M3, `history/view/controls/history_view_voice_record_bar.cpp:1225`)
- [ ] Watch a paused video message before sending it (M3, `ui/controls/round_video_recorder.cpp:1931`)
- [x] Play or pause a recording with Space before sending (M3, `history/view/controls/history_view_voice_record_bar.cpp:4075`)
- [x] Seek in a paused recording (M3, `history/view/controls/history_view_voice_record_bar.cpp:1482`)
- [ ] Cut the start of a paused voice or video message (M3, `history/view/controls/history_view_voice_record_bar.cpp:1467`)
- [ ] Cut the end of a paused voice or video message (M3, `history/view/controls/history_view_voice_record_bar.cpp:1474`)
- [ ] Send a voice or video message that can be played once, in private chats (M3, `history/view/controls/history_view_voice_record_bar.cpp:620`)
- [x] Send a recording with the Send button, a voice message with its waveform (M3, `history/view/controls/history_view_voice_record_bar.cpp:2707`)
- [x] Send a locked recording with the key that sends messages, a paused one with Enter (M3, `history/view/controls/history_view_voice_record_bar.cpp:3318`)
- [x] Delete a paused recording after a question (M3, `history/view/controls/history_view_voice_record_bar.cpp:917`)
- [x] Confirm before Escape throws a recording away (M3, `history/view/controls/history_view_compose_controls.cpp:6307`)
- [x] Confirm before leaving a chat with a recording not sent (M3, `history/history_widget.cpp:7895`)
- [x] Be told that a message cannot be edited while recording (M3, `history/view/controls/history_view_compose_controls.cpp:6455`)

## Dictation

- [ ] See the recognized words live while a locked recording runs (M5, `history/view/controls/history_view_voice_live_text.cpp:704`)
- [ ] See that the language of the speech is being detected (M5, `history/view/controls/history_view_voice_live_text.cpp:716`)
- [ ] Have the spoken language detected (M5, `history/view/controls/history_view_voice_live_text.cpp:1158`)
- [ ] Choose the language spoken while recording; its model loads when missing (M5, `history/view/controls/history_view_voice_live_text.cpp:1170`)
- [ ] Choose the regional variant of the language spoken (M5, `history/view/controls/history_view_voice_live_text.cpp:1181`)
- [ ] Have dictation start in the language of the keyboard or the one used last (M5, `speech/speech_routing.cpp:179`)
- [ ] Dictate Uzbek in Latin letters mixed with Russian (M5, `speech/speech_catalog.cpp:151`)
- [ ] Send the recognized text instead of the voice message while recording (M5, `history/view/controls/history_view_voice_live_text.cpp:381`)
- [ ] Send the recognized text after pausing the recording (M5, `history/view/controls/history_view_voice_live_text.cpp:384`)
- [ ] Go on recording after a pause and add to the recognized text (M5, `speech/speech_recognizer.cpp:269`)
- [ ] Edit the recognized text by clicking it (M5, `history/view/controls/history_view_voice_live_text.cpp:1492`)
- [ ] Send the edited recognized text with the key that sends messages (M5, `history/view/controls/history_view_voice_live_text.cpp:1239`)
- [ ] Improve the recognized text with AI (M5, `history/view/controls/history_view_voice_live_text.cpp:386`)
- [ ] Rewrite the recognized text in a style from a menu (M5, `history/view/controls/history_view_voice_live_text.cpp:1269`)
- [ ] Open all styles for the recognized text (M5, `history/view/controls/history_view_voice_live_text.cpp:1257`)
- [ ] Bring back the original recognized text (M5, `history/view/controls/history_view_voice_live_text.cpp:401`)
- [ ] Open the settings of dictation while recording (M5, `history/view/controls/history_view_voice_live_text.cpp:371`)

## Settings of dictation

- [ ] Open dictation and transcription from call settings, where the server or Premium allows it (M5, `settings/sections/settings_calls.cpp:394`)
- [ ] Turn the live text while speaking on or off (M5, `settings/sections/settings_dictation.cpp:230`)
- [ ] Have the spoken language recognized by itself (M5, `settings/sections/settings_dictation.cpp:458`)
- [ ] Choose which languages dictation uses (M5, `settings/sections/settings_dictation.cpp:421`)
- [ ] Choose the variant of a language for dictation, which is kept (M5, `settings/sections/settings_dictation.cpp:340`)
- [ ] Load the model of a language and see the progress (M5, `settings/sections/settings_dictation.cpp:402`)
- [ ] Load models by themselves only when voice messages of private chats load by themselves (M5, `speech/speech_store.cpp:326`)
- [ ] See the size of a dictation model (M5, `settings/sections/settings_dictation.cpp:352`)
- [ ] Cancel loading a dictation model (M5, `settings/sections/settings_dictation.cpp:417`)
- [ ] Update the model of a language (M5, `settings/sections/settings_dictation.cpp:396`)
- [ ] Delete all dictation models after a question (M5, `settings/sections/settings_dictation.cpp:532`)
- [ ] Choose to turn voice messages into text on the device (M5, `settings/sections/settings_dictation.cpp:571`)
- [ ] Choose to turn voice messages into text in the cloud, with Premium (M5, `settings/sections/settings_dictation.cpp:572`)

## Voice to text

- [ ] Turn a voice message into text under it, and hide the text again, by the button on it (M5, `history/view/history_view_transcribe_button.cpp:393`)
- [ ] Turn a round video message into text and hide it again (M5, `history/view/media/history_view_gif.cpp:1799`)
- [ ] Turn a voice or video message into text on this Mac without the server (M5, `api/api_transcribes.cpp:412`)
- [ ] Be told to turn on Dictation of macOS for transcripts on this Mac (M5, `api/api_transcribes.cpp:68`)
- [ ] See how many free transcriptions are left this week (M5, `api/api_transcribes.cpp:144`)
- [ ] Be told that a voice message is too long for a transcript or for a free one (M5, `history/view/history_view_transcribe_button.cpp:420`)
- [ ] See the offer of Premium when free transcriptions are used up (M5, `history/view/history_view_transcribe_button.cpp:406`)
- [ ] Be told that no words were found in a voice message (M5, `history/view/media/history_view_document.cpp:749`)
- [ ] Open the whole long transcript of a voice message (M5, `history/view/media/history_view_document.cpp:1661`)
- [ ] Follow the spoken word in the transcript while a voice message plays (M5, `history/view/media/history_view_document.cpp:2095`)
- [ ] Rate a transcript as good from the menu of the message, once (M5, `menu/menu_item_rate_transcribe.cpp:117`)
- [ ] Rate a transcript as bad from the menu of the message, once (M5, `menu/menu_item_rate_transcribe.cpp:122`)
