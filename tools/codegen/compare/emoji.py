"""Compares the dictionary of pkg/emoji with the C++ that the original's own codegen_emoji wrote.

usage: emoji.py BUILD      BUILD is the build folder of the original (`oracle/tdesktop/out` in the lab)

`FindIndex` there is 25,000 lines of nested `switch` and `if`. This reads every path through them. The rest of the
tables is compared by the tests of pkg/emoji, which hold the answers of the built original.
"""
import os, re, sys

repo = os.path.abspath(os.path.dirname(__file__) + '/../../..')
cpp = open(sys.argv[1] + '/Telegram/lib_ui/gen/emoji.cpp').read()
body = cpp[cpp.index('int FindIndex('):cpp.index('namespace internal {')]

theirs, strict, path = {}, set(), []
for line in body.splitlines():
    depth = len(line) - len(line.lstrip('\t'))
    if m := re.match(r'\t+(?:case|if \(ch != end && ch->unicode\(\) ==) 0x(\w+)', line):
        path = path[:depth - 1] + [int(m[1], 16)]
    elif m := re.match(r'\t+return (\d+);', line):
        if m[1] != '0': theirs[tuple(path[:depth - 1])] = int(m[1])
        elif depth > 1: strict.add(tuple(path[:depth - 2]))

text = open(repo + '/pkg/emoji/gen/trie.blood').read()
flat = [int(x) for x in re.search(r'= \[\n(.*?)\]', text, re.S)[1].replace('\n', ' ').split(',') if x.strip()]
nodes = [flat[i:i + 4] for i in range(0, len(flat), 4)]
ours, todo = {}, [(0, ())]
while todo:
    n, key = todo.pop()
    unit, value, first, count = nodes[n]
    if value: ours[key] = value
    units = [nodes[c][0] for c in range(first, first + count)]
    assert units == sorted(set(units)), key
    todo += [(c, key + (nodes[c][0],)) for c in range(first, first + count)]

table = open(repo + '/pkg/emoji/gen/table.blood').read()
ours_strict = {int(x) + 1 for x in re.search(r'POSTFIX_REQUIRED: .*= \[(.*)\]', table)[1].split(',')}
bad = sum(theirs.get(k) != ours.get(k) for k in theirs.keys() | ours.keys()) + ({theirs[k] for k in strict} != ours_strict)
print(f'{len(theirs)} ids and aliases, {len(strict)} only with U+FE0F, {len(nodes)} nodes; {bad} differ')
sys.exit(bad != 0)
