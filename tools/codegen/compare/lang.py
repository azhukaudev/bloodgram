"""Compares pkg/lng with the C++ that the original's own codegen_lang wrote.

usage: lang.py BUILD      BUILD is the build folder of the original (`oracle/tdesktop/out` in the lab)
"""
import glob, os, re, sys

gen = sys.argv[1] + '/Telegram/gen/'
repo = os.path.abspath(os.path.dirname(__file__) + '/../../..')
cpp = open(gen + 'lang_auto.cpp').read()
header = open(gen + 'lang_auto_keys.h').read()

def array(name):
    body = re.search(re.escape(name) + r'\[\] = \{(.*?)\};', cpp, re.S)[1]
    return [int(x, 0) for x in body.replace('\n', ' ').split(',') if x.strip()]

data, offsets = array('DefaultData'), array('Offsets')
tags = open(gen + 'lang_auto.tags').read().split()
base = {k: (int(i), int(n)) for k, i, n in (l.split('\t') for l in open(gen + 'lang_auto.indices').read().splitlines())}
phrase = {k: (t.replace('lngtag_', '').replace(' ', '').split(',') if t else [], int(i)) for t, k, i in re.findall(r'phrase<([^>]*)> (lng_\w+)\{ ushort\((\d+)\) \}', header)}

def original(slot):
    """The text, with `{tag}` again where the original has four units for it."""
    text = b''.join(c.to_bytes(2, 'little') for c in data[offsets[slot]:offsets[slot + 1]]).decode('utf-16-le')
    return re.sub('\x10\x20(.)\x10', lambda m: '{' + tags[ord(m[1]) - 32] + '}', text, flags=re.S)

unescape = lambda s: re.sub(r'\\(?:u\{(\w+)\}|(.))', lambda m: chr(int(m[1], 16)) if m[1] else {'n': '\n', 't': '\t'}.get(m[2], m[2]), s)
table = open(repo + '/pkg/lng/gen/english.blood').read()
english = [(k, unescape(t)) for k, t in re.findall(r'Entry \{ key: "([^"]+)", text: "((?:\\.|[^"\\])*)" \}', table)]
bad = 0
def wrong(*a):
    global bad
    bad += 1
    if bad < 10: print('DIFFERS', *a)

names = dict(re.findall(r'^        \.(\w+) => "(\w+)"', table, re.M))
mine = list(names.values())
if mine != tags: wrong('tags', mine, tags)
if len(english) != len(offsets) - 1: wrong('slots', len(english), len(offsets) - 1)
for slot, (key, text) in enumerate(english):
    name, _, form = key.partition('#')
    at, count = base[name]
    shift = ['zero', 'one', 'two', 'few', 'many', 'other'].index(form) if form else 0
    if at + shift != slot or (count == 6) != bool(form): wrong(key, slot, at, count)
    if original(slot) != text: wrong(key, original(slot), text)

plain = {k: int(i) for k, i in re.findall(r'^pub const (?:r#)?(\w+): Key = Key \{ i: (\d+) \}', ''.join(open(f).read() for f in glob.glob(repo + '/pkg/lng/gen/keys_*')), re.M)}
tagged = ''.join(open(f).read() for f in sorted(glob.glob(repo + '/pkg/lng/gen/tagged_*')))
structs = {n: re.findall(r'pub (?:r#)?(\w+): ', b) for n, b in re.findall(r'^pub struct (\w+) \{\n(.*?)^\}', tagged, re.M | re.S)}
calls = {n: (int(i), [names[t] for t in re.findall(r'tag: \.(\w+)', a)]) for n, i, a in re.findall(r'^pub fn (\w+)\.now[^\n]*?(?:counted\(p, |p\.texts\[)(\d+)([^\n]*)', tagged, re.M)}
for key, (wanted, slot) in phrase.items():
    short = key[4:]
    if not wanted:
        if plain.get(short) != slot: wrong(key, slot, plain.get(short))
        continue
    camel = ''.join(p[:1].upper() + p[1:] for p in short.split('_'))
    at, used = calls[camel]
    if english[at][0].endswith('#zero'): used = ['count'] + used
    if structs[camel] != wanted or used != wanted or at != slot: wrong(key, wanted, structs[camel], used, slot, at)
if len(plain) + len(structs) != len(phrase): wrong('phrases', len(plain) + len(structs), len(phrase))
print(f'{len(english)} texts, {len(phrase)} phrases, {len(tags)} tags; {bad} differ')
sys.exit(bad != 0)
