# statistics

Statistics of channels, groups, posts.

- Milestone M5, 39 abilities, about 12,000 lines in the original
- Needs [profile](profile.md), [stories](stories.md)
- Most of it in the original: `statistics/chart_widget.cpp`, `info/statistics/info_statistics_list_controllers.cpp`, `info/statistics/info_statistics_inner_widget.cpp`, `api/api_statistics.cpp`, `statistics/widgets/point_details_widget.cpp`

## Opening statistics

- [ ] Open the statistics of a channel or group from its menu, with the right to see them (M5, `window/window_peer_menu.cpp:1378`)
- [ ] Open the statistics of a channel post from its menu, from 10 views or with the right to see them (M5, `history/view/history_view_context_menu.cpp:1378`)
- [ ] Open the statistics of a story (M5, `media/view/media_view_overlay_widget.cpp:2676`)

## Channel or group

- [ ] See an overview with changes: members, views, shares, reactions, share with notifications on (M5, `info/statistics/info_statistics_inner_widget.cpp:339`)
- [ ] See growth of a channel or group (M5, `info/statistics/info_statistics_inner_widget.cpp:201`)
- [ ] See joins and leaves over time (M5, `info/statistics/info_statistics_inner_widget.cpp:205`)
- [ ] See languages of the audience (M5, `info/statistics/info_statistics_inner_widget.cpp:225`)
- [ ] See how notifications of a channel are switched over time (M5, `info/statistics/info_statistics_inner_widget.cpp:209`)
- [ ] See views of a channel by hour (M5, `info/statistics/info_statistics_inner_widget.cpp:213`)
- [ ] See where views of a channel come from (M5, `info/statistics/info_statistics_inner_widget.cpp:217`)
- [ ] See where new followers of a channel come from (M5, `info/statistics/info_statistics_inner_widget.cpp:221`)
- [ ] See views and shares of posts over time (M5, `info/statistics/info_statistics_inner_widget.cpp:229`)
- [ ] See Instant View interactions (M5, `info/statistics/info_statistics_inner_widget.cpp:233`)
- [ ] See reactions to posts by emotion (M5, `info/statistics/info_statistics_inner_widget.cpp:237`)
- [ ] See story interactions and story reactions by emotion (M5, `info/statistics/info_statistics_inner_widget.cpp:241`)
- [ ] See new group members by source (M5, `info/statistics/info_statistics_inner_widget.cpp:258`)
- [ ] See kinds of messages sent in a group (M5, `info/statistics/info_statistics_inner_widget.cpp:266`)
- [ ] See actions of members in a group (M5, `info/statistics/info_statistics_inner_widget.cpp:270`)
- [ ] See the busiest hours and days of a group (M5, `info/statistics/info_statistics_inner_widget.cpp:274`)
- [ ] See top members of a group (M5, `info/statistics/info_statistics_inner_widget.cpp:759`)
- [ ] See top admins of a group (M5, `info/statistics/info_statistics_inner_widget.cpp:768`)
- [ ] See top inviters of a group (M5, `info/statistics/info_statistics_inner_widget.cpp:777`)
- [ ] Open a person from the lists of top members (M5, `info/statistics/info_statistics_list_controllers.cpp:299`)
- [ ] See recent posts and stories with views, shares and reactions, and show more of them (M5, `info/statistics/info_statistics_recent_message.cpp:158`)
- [ ] Open the statistics of a recent post or story from the list (M5, `info/statistics/info_statistics_inner_widget.cpp:892`)

## Post, story or poll

- [ ] See statistics of one post or story: views, reactions, public and private shares, charts (M5, `api/api_statistics.cpp:401`)
- [ ] See who shared a post or story publicly, and open the share (M5, `info/statistics/info_statistics_list_controllers.cpp:376`)
- [ ] View the profile of who shared a post (M5, `info/statistics/info_statistics_list_controllers.cpp:399`)
- [ ] Go from statistics to the message (M5, `info/statistics/info_statistics_inner_widget.cpp:76`)
- [ ] Open the story from its statistics (M5, `info/statistics/info_statistics_widget.cpp:83`)
- [ ] See votes of a poll over time (M5, `info/statistics/info_statistics_inner_widget.cpp:824`)

## Charts and export

- [ ] Choose the shown period of a chart by dragging its edges (M5, `statistics/chart_widget.cpp:293`)
- [ ] See values at a point of a chart by moving the mouse (M5, `statistics/chart_widget.cpp:1197`)
- [ ] Zoom into a day of a chart by clicking its details (M5, `statistics/chart_widget.cpp:1178`)
- [ ] Zoom out of a day in a chart (M5, `statistics/chart_widget.cpp:1339`)
- [ ] Hide or show one line of a chart, at least one stays (M5, `statistics/widgets/chart_lines_filter_widget.cpp:221`)
- [ ] See rewards of a day in Stars, TON and USD in a chart of earnings (M5, `statistics/widgets/point_details_widget.cpp:238`)
- [ ] Export statistics to a spreadsheet (xlsx) (M5, `info/statistics/info_statistics_export.cpp:68`)
- [ ] Open the folder with the exported statistics (M5, `info/statistics/info_statistics_export.cpp:100`)
