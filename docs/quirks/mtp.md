# Network: original behaviour we keep on purpose

For `pkg/mtp`. What belongs here is in [README.md](README.md).

| Where in the original | What it does | Where the port shows it |
|---|---|---|
| `mtproto_dc_key_creator.cpp:167` | The factors of a `pq` above 63 bits go out without zeros in front. Those of a smaller one always have 4 bytes | `mtp` test of `pq` |
| `session_private.cpp:1627` | A container whose last message has a body of one int is refused, because the check wants more than four ints | `mtp` test of sessions, case `container-one-int` |
| `session_private.cpp:915` | A container leaves room for `initConnection` around a message that wants no answer, and never puts it there. As many zeros follow the last message | `mtp` case `room-for-nothing` |
| `mtproto_dc_options.cpp:741` | Only the first address of a data centre says whether it is a CDN | `mtp` case `cdn-by-its-first-address` |
