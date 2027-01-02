# editor

Photo and video editor.

- Milestone M3, 78 abilities, about 20,000 lines in the original
- Needs [send-files](send-files.md), [stickers](stickers.md)
- Most of it in the original: `editor/scene/scene.cpp`, `editor/video/video_editor.cpp`, `editor/editor_trim_timeline.cpp`, `editor/color_picker.cpp`, `editor/photo_editor_controls.cpp`

## Open and finish

- [ ] Edit a picture before sending (M3, `editor/photo_editor_layer_widget.cpp:41`)
- [ ] Edit a video before sending: trim, crop, convert (M3, `editor/video/video_editor_layer.cpp:202`)
- [ ] Draw on a photo of a chat from its menu and send the result as a reply (M3, `history/view/history_view_draw_to_reply.cpp:51`)
- [ ] See that a picture is too narrow or broken to edit (M3, `editor/photo_editor_layer_widget.cpp:116`)
- [ ] Finish editing a photo or video with a button or Enter (M3, `editor/photo_editor_controls.cpp:1220`)
- [ ] Cancel editing a photo or video with a button or Esc (M3, `editor/photo_editor_controls.cpp:1232`)
- [ ] Save the edited picture to a file with Cmd+S, when saving is offered (M3, `editor/photo_editor.cpp:744`)
- [ ] Open the list of keys of the editor with a button or ? (M3, `editor/editor_keys_legend.cpp:285`)

## Crop and turn

- [ ] Move the crop frame of a photo or video by dragging it (M3, `editor/editor_crop.cpp:554`)
- [ ] Change the crop frame by its edges and corners, with a grid shown (M3, `editor/editor_crop.cpp:488`)
- [ ] Crop freely, when the proportions are not fixed (M3, `editor/photo_editor_controls.cpp:999`)
- [ ] Crop to the proportions of the original (M3, `editor/photo_editor_controls.cpp:993`)
- [ ] Crop to a square, 3:2, 16:9, 3:4 or 9:16 (M3, `editor/photo_editor_controls.cpp:994`)
- [ ] Crop in a fixed frame where one shape is needed, such as a profile photo (M3, `boxes/peers/edit_contact_box.cpp:873`)
- [ ] Zoom a picture inside a fixed frame with the wheel, finer with Shift (M3, `editor/editor_keys_legend.cpp:72`)
- [ ] Move a picture inside a fixed frame by dragging with the middle button (M3, `editor/editor_keys_legend.cpp:78`)
- [ ] Grow the canvas beyond the photo by dragging an edge with Cmd; holding Cmd makes room (M3, `editor/editor_keys_legend.cpp:92`)
- [ ] Rotate a photo or video by 90 degrees, also the background video of a story (M3, `editor/photo_editor_controls.cpp:1095`)
- [ ] Mirror a photo or video, also the background video of a story (M3, `editor/photo_editor_controls.cpp:1099`)

## Draw

- [ ] Switch between cropping and drawing (M3, `editor/photo_editor_controls.cpp:1103`)
- [ ] Draw with a pen on a photo or story; a click puts a dot (M3, `editor/color_picker.cpp:370`)
- [ ] Draw arrows by hand on a photo or story (M3, `editor/color_picker.cpp:373`)
- [ ] Draw with a marker on a photo or story (M3, `editor/color_picker.cpp:376`)
- [ ] Blur parts of a photo or story with a brush (M3, `editor/color_picker.cpp:379`)
- [ ] Erase drawn lines on a photo or story (M3, `editor/color_picker.cpp:382`)
- [ ] Choose a colour from the palette, for brushes, shapes and text of photos and stories (M3, `editor/color_picker.cpp:398`)
- [ ] Choose an own colour by hue and lightness (M3, `editor/color_picker.cpp:819`)
- [ ] Change the size of the brush (M3, `editor/color_picker.cpp:962`)
- [ ] Draw a chosen shape on a photo or story by dragging, regular with Shift (M3, `editor/scene/scene.cpp:490`)
- [ ] Choose a shape: circle (M3, `editor/photo_editor_controls.cpp:1164`)
- [ ] Choose a shape: rectangle (M3, `editor/photo_editor_controls.cpp:1169`)
- [ ] Choose a shape: star (M3, `editor/photo_editor_controls.cpp:1174`)
- [ ] Choose a shape: speech bubble (M3, `editor/photo_editor_controls.cpp:1179`)
- [ ] Choose a shape: arrow, bent later by its middle handle (M3, `editor/photo_editor_controls.cpp:1184`)
- [ ] Choose filled or outlined shapes (M3, `editor/photo_editor_controls.cpp:1193`)
- [ ] Place a shape at once with Shift and a click on the canvas or in the list of shapes (M3, `editor/editor_keys_legend.cpp:149`)
- [ ] Drop the chosen shape with Esc or the shapes button (M3, `editor/photo_editor_controls.cpp:791`)
- [ ] Get the last brush, colour, fill and text style again next time (M3, `editor/photo_editor.cpp:355`)

## Text

- [ ] Add text to a photo or story (M3, `editor/photo_editor_controls.cpp:776`)
- [ ] Edit added text with a double click, end with Esc (M3, `editor/scene/scene_item_text.cpp:847`)
- [ ] Insert an emoji into text from a panel (M3, `editor/scene/scene_text_editing.cpp:302`)
- [ ] Show text without a background (M3, `editor/scene/scene_item_text.cpp:881`)
- [ ] Show text in a frame (M3, `editor/scene/scene_item_text.cpp:885`)
- [ ] Show text on a half transparent background (M3, `editor/scene/scene_item_text.cpp:889`)
- [ ] Show text on an opaque background (M3, `editor/scene/scene_item_text.cpp:893`)
- [ ] Choose the font of text: default, italic, serif, condensed or monospace (M3, `editor/scene/scene_item_text.cpp:913`)
- [ ] Switch the alignment of text (M3, `editor/scene/scene_item_text.cpp:939`)

## Stickers and objects

- [ ] Add a sticker to a photo or story (M3, `editor/controllers/stickers_panel_controller.cpp:151`)
- [ ] Choose masks for a photo in their own tab (M3, `chat_helpers/tabbed_selector.cpp:1367`)
- [ ] Add an emoji or custom emoji to a photo or story (M3, `editor/controllers/stickers_panel_controller.cpp:154`)
- [ ] Add a picture from a file onto a photo or story, or see that it does not fit (M3, `editor/editor_paint.cpp:1249`)
- [ ] Drop an image onto the editor, in stories also video, audio or a link (M3, `editor/editor_paint.cpp:875`)
- [ ] Paste a picture onto a photo or story with Cmd+V (M3, `editor/editor_paint.cpp:878`)
- [ ] Select an object and move it by dragging; pressing it brings it to the top (M3, `editor/scene/scene_item_base.cpp:614`)
- [ ] Snap a moved object to guides with Shift (M3, `editor/editor_keys_legend.cpp:161`)
- [ ] Resize an object by its handle, stretch a shape with Cmd (M3, `editor/scene/scene_item_base.cpp:221`)
- [ ] Turn an object by its handle, by steps of 45 degrees with Shift (M3, `editor/scene/scene_item_base.cpp:233`)
- [ ] Duplicate an object from its menu or with Cmd+D (M3, `editor/scene/scene_item_base.cpp:545`)
- [ ] Flip an object from its menu, or with Cmd+S where that key does not save (M3, `editor/scene/scene_item_base.cpp:539`)
- [ ] Move the selected object up or down with Cmd+] and Cmd+[ (M3, `editor/editor_keys_legend.cpp:181`)
- [ ] Delete an object from its menu, with Delete or Backspace (M3, `editor/scene/scene_item_base.cpp:534`)
- [ ] Deselect an object with Esc (M3, `editor/scene/scene_item_base.cpp:637`)

## Canvas and undo

- [ ] Undo a change with the button or Cmd+Z (M3, `editor/photo_editor_controls.cpp:889`)
- [ ] Redo a change with the button or Cmd+Shift+Z (M3, `editor/photo_editor_controls.cpp:890`)
- [ ] Zoom the canvas of a photo at the pointer with Cmd and the wheel, or by pinching (M3, `editor/editor_keys_legend.cpp:109`)
- [ ] Move the zoomed canvas with the middle button (M3, `editor/editor_keys_legend.cpp:113`)

## Video

- [ ] Pause or play the edited video with a click (M3, `editor/video/video_editor.cpp:735`)
- [ ] Set the start and end of a video by dragging on the timeline (M3, `editor/editor_trim_timeline.cpp:942`)
- [ ] Move the whole trimmed range by dragging, with Shift from anywhere on it (M3, `editor/editor_trim_timeline.cpp:965`)
- [ ] Type exact start and end times after a click on the duration (M3, `editor/editor_trim_timeline.cpp:423`)
- [ ] Zoom the timeline of a video or of music with the wheel or by pinching, reset with a double tap (M3, `editor/editor_keys_legend.cpp:205`)
- [ ] Scroll a zoomed timeline with Shift and the wheel; a click goes back to the trimmed range (M3, `editor/editor_keys_legend.cpp:209`)
- [ ] Choose the cover frame of a video on the timeline and see it large (M3, `editor/editor_trim_timeline.cpp:962`)
- [ ] Set the cover of a video from a file (M3, `editor/video_cover.cpp:68`)
- [ ] Set the cover of a video from the clipboard (M3, `editor/video_cover.cpp:55`)
- [ ] Crop and edit the picture chosen as cover of a video (M3, `editor/video_cover.cpp:85`)
- [ ] Choose the quality of a sent video, from 360p to the original, and see the expected size (M3, `editor/video/video_quality_slider.cpp:200`)
- [ ] Send a video without sound as a GIF, or see why it cannot be one: too large (M3, `editor/video/video_editor.cpp:603`)
