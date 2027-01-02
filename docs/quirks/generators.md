# Generators: original behaviour we keep on purpose

For `pkg/tl`, `pkg/lng` and `pkg/emoji`. What belongs here is in [README.md](README.md).

| Where in the original | What it does | Where the port shows it |
|---|---|---|
| `.tl` files | A line whose id does not match its CRC32 is dropped unless it is on an exception list | TL generator |
| `generate_tl.py`, `MTPtrue` and `MTPnull` | A type whose only constructor is empty accepts any id | `tl` tests, `compare/tl.py` |
| `codegen_emoji`, `writeFindFromDictionary` | U+FE0F may follow every character of an emoji, and is counted in its length | `emoji` tests |
| `emoji_suggestions.cpp`, `Completer` | A code of several words counts one word more than the query used, so it comes after the codes of one word | `emoji` tests |
| `generate_tl.py`, requests | Reading a request accepts any id | `tl` tests, `compare/tl.py` |
| `generate_tl.py`, `addTextSerialize` | In a type with two words of flags, bit 31 of the first word takes one from the second, so the log can show wrong fields | `tl.dump`, `compare/tl.py` |
| `mtproto_dump_to_text.cpp:137` | The search for `invokeWithLayerN` starts at the second one, so the log calls the first an unknown type | `tl.dump`, `compare/tl.py` |
| `mtproto_dump_to_text.cpp`, gzip | A cut stream is shown as far as it goes | `tl.dump`, `compare/tl.py` |
| TL flags | The flags word is not always the first field | TL generator |
| `lang_tag.cpp:669`, `UpdatePluralRules` | An empty language code has the English rule, an unknown one has a single form | `compare/packs.py` |
