"""Compares pkg/tl with the C++ that the original's own generate_tl.py wrote.

usage: tl.py BUILD TDESKTOP      BUILD is the build folder of the original (`oracle/tdesktop/out` in the lab)

It makes random records for every constructor and every request, then broken copies of them, and gives both programs
the same bytes. Each program reads a record and writes it again, and dumps it as text for the log. Compared: whether the
read works, how much is left, the bytes written and the text. More records are only dumped, or read as a string.
"""
import atexit, os, random, re, shutil, struct, subprocess, sys, tempfile, zlib
from concurrent.futures import ThreadPoolExecutor

build, original = map(os.path.abspath, sys.argv[1:3])
repo = os.path.abspath(os.path.dirname(__file__) + '/../../..')
rnd = random.Random(int(os.environ.get('SEED', 7)))

# The scheme, read without the Blood generator.
ctors, types, order, requests = {}, {}, [], set()

def crc(name, fields, result):
    s = f'{name} {fields}= {result}'
    s = re.sub(r' \w+:flags2?\.\d+\?true', '', s).replace('<', ' ').replace('>', ' ').replace('  ', ' ').strip()
    return zlib.crc32(s.replace(':bytes ', ':string ').replace('?bytes ', '?string ').encode())

for file in ('mtproto.tl', 'api.tl'):
    functions = False
    for line in open(f'{original}/Telegram/SourceFiles/mtproto/scheme/{file}', encoding='utf-8'):
        line = line.split('//')[0].strip()
        if line.startswith('---'): functions = line == '---functions---'
        m = re.match(r'([\w.]+)(#[0-9a-f]+)?([^=]*)=\s*([\w.<>]+);$', line)
        if not m or '?' in m[3].split() or '[' in m[3] or m[4] == 'Bool' and not functions: continue
        fields = [f for f in m[3].split() if f != '{X:Type}']
        id = int(m[2][1:], 16) if m[2] else crc(m[1], ''.join(f + ' ' for f in fields), m[4])
        ctors[m[1]] = (id, [tuple(f.split(':', 1)) for f in fields], m[4])
        result = m[1] if functions else m[4]
        if functions: requests.add(m[1])
        if result not in types:
            types[result] = []
            order.append(result)
        types[result].append(m[1])

# How deep the shallowest value of a type is, so that random values end.
depth = {t: 10**6 for t in types}
def need(t):
    if '?' in t or t.lower().startswith('vector<'): return 0
    return depth[t] if t in depth else ctor_depth(t) if t in ctors else 0
def ctor_depth(c): return 1 + max([need(t) for _, t in ctors[c][1]] or [0])
again = True
while again:
    again = False
    for t, names in types.items():
        d = min(map(ctor_depth, names))
        if d < depth[t]: depth[t], again = d, True

def string(b):
    o = (bytes([len(b)]) if len(b) < 254 else struct.pack('<I', len(b) << 8 | 254)) + b
    return o + b'\0' * (-len(o) % 4)

# What stands for the `X` of `invokeWithLayer` and the like.
QUERY = 'users.getUsers'

def text():
    k = rnd.random()
    if k < .02: return b'\xef\xbb\xbfa'
    if k < .04: return rnd.randbytes(rnd.randrange(60, 70))
    if k < .1: return b''
    if k < .17: return rnd.randbytes(rnd.randrange(1, 40))
    if k < .2: return 'длинный '.encode() * rnd.randrange(20, 90)
    return ''.join(rnd.choice('abcdefg hiйцу😀') for _ in range(rnd.randrange(1, 45))).encode()

def value(t, d):
    if t == 'int': return rnd.randbytes(4)
    if t in ('long', 'double'): return rnd.randbytes(8)
    if t in ('string', 'bytes'): return string(text())
    if t == 'int128': return rnd.randbytes(16)
    if t == 'int256': return rnd.randbytes(32)
    if t == 'Bool': return struct.pack('<I', rnd.choice([0x997275b5, 0xbc799737]))
    if t == 'true': return b''
    m = re.match(r'([Vv])ector<(.*)>$', t)
    if m:
        n = rnd.randrange(3) if d > 0 else 0
        head = struct.pack('<I', 0x1cb5c415) if m[1] == 'V' else b''
        return head + struct.pack('<I', n) + b''.join(value(m[2], d - 1) for _ in range(n))
    if t == '!X': return record(QUERY, d - 1)
    if t in types: return record(rnd.choice(types[t]) if d > 0 else min(types[t], key=ctor_depth), d - 1)
    return body(t, d - 1)

def body(c, d):
    out, words = b'', {}
    fields = ctors[c][1]
    for name, t in fields:
        if t == '#':
            word = rnd.getrandbits(32)
            if d <= 0:
                for _, other in fields:
                    if other.startswith(name + '.'): word &= ~(1 << int(other.split('.')[1].split('?')[0]))
            words[name] = word
            out += struct.pack('<I', word)
            continue
        if '?' in t:
            flag, t = t.split('?')
            word, bit = flag.split('.')
            if not words[word] >> int(bit) & 1: continue
        out += value(t, d)
    return out

def record(c, d): return struct.pack('<I', ctors[c][0]) + body(c, d)

good = [(i, record(c, d)) for i, t in enumerate(order) for c in types[t] for d in range(5)]

def broken(b):
    words = len(b) // 4
    at = rnd.randrange(words) * 4
    k = rnd.randrange(5)
    if k == 0: return b[:at]
    if k == 1: return b[:at] + rnd.randbytes(4) + b[at + 4:]
    if k == 2: return b[:at] + struct.pack('<I', rnd.randrange(8)) + b[at + 4:]
    if k == 3: return b[:at] + b[at + 4:]
    bit = rnd.randrange(32)
    return b[:at] + struct.pack('<I', struct.unpack_from('<I', b, at)[0] ^ 1 << bit) + b[at + 4:]

bad = [(i, broken(b)) for i, b in good for _ in range(5)]

# Only for the dump: what the scheme does not have.
DUMP, STRING = 1 << 20, 1 << 20 | 1
def message(b): return rnd.randbytes(12) + struct.pack('<I', len(b)) + b
def gzip(b, name=b''):
    z = zlib.compressobj(rnd.randrange(10), zlib.DEFLATED, -15)
    head = b'\x1f\x8b\x08' + (b'\x08' if name else b'\0') + b'\0' * 6 + (name + b'\0' if name else b'')
    return head + z.compress(b) + z.flush() + struct.pack('<II', zlib.crc32(b), len(b))
def packed(b): return struct.pack('<I', 0x3072cfa1) + string(b)
some = [b for _, b in rnd.sample(good, 900)]
layers = [int(x, 16) for x in re.findall(r'mtpc_invokeWithLayer\d+ = (0x\w+)', open(original + '/Telegram/SourceFiles/mtproto/core_types.h').read())]
special = [struct.pack('<I', id) + b for id, b in zip(layers * 3, some)]
for b in some:
    z = gzip(b)
    at = rnd.randrange(1, len(z)) # A debug build stops at an empty one.
    special += [packed(z), packed(gzip(b, b'name')), packed(z[:at]), packed(z + b'rest'), packed(z[:at] + rnd.randbytes(1) + z[at + 1:]),
        struct.pack('<I', 0xf35c6d01) + rnd.randbytes(8) + rnd.choice([b, packed(z), struct.pack('<III', 0x1cb5c415, 1, 5)])]
    n = rnd.randrange(4)
    special.append(struct.pack('<II', 0x73f1f8dc, rnd.choice([n, n, n, n + 1, 1 << 31])) + b''.join(message(x) for x in rnd.sample(some, n)))
for n in range(1, 60): special += [packed(gzip(bytes(4 * n))), packed(gzip(bytes(4 * n))[:-8]), packed(gzip(rnd.randbytes(n * 8))[:-rnd.randrange(1, 12)])]
special += [b'', bytes(4), b'\xff' * 4 + message(some[0])]
strings = [text() for _ in range(1500)] + [rnd.choice(some[:50])[:rnd.randrange(40)] for _ in range(300)]
records = good + bad + [(DUMP, b) for b in special] + [(STRING, string(b)) for b in strings]

work = tempfile.mkdtemp(prefix='redgram-tl-')
atexit.register(shutil.rmtree, work, ignore_errors=True)
open(work + '/in.bin', 'wb').write(b''.join(struct.pack('<II', i, len(b)) + b for i, b in records))

# The original.
def cpp_name(t):
    if t not in requests: return 'MTP' + t.replace('.', '_')
    name = 'MTP' + t.replace('.', '_')
    return f'tl::boxed<{name}<tl::boxed<MTP{QUERY.replace(".", "_")}>>>' if ('query', '!X') in ctors[t][1] else f'tl::boxed<{name}>'
open(work + '/main.cpp', 'w').write('''#include "scheme.h"
#include "mtproto/details/mtproto_dump_to_text.h"
#include <cstdio>
void put(FILE *out, const void *data, uint32 size) { fwrite(&size, 4, 1, out); fwrite(data, 1, size, out); }
template <typename T> void trip(const mtpPrime *from, const mtpPrime *end, FILE *out) {
	T x;
	mtpBuffer to;
	const uint32 ok = x.read(from, end);
	if (ok) x.write(to);
	const uint32 head[2] = { ok, ok ? uint32(end - from) : 0 };
	fwrite(head, 4, 2, out);
	put(out, to.constData(), to.size() * 4);
}
int main(int, char **argv) {
	FILE *in = fopen(argv[1], "rb"), *out = fopen(argv[2], "wb");
	uint32 head[2];
	while (fread(head, 4, 2, in) == 2) {
		mtpBuffer b(4 + head[1] / 4);
		for (auto i = 0; i != 4; ++i) b[i] = i + 1;
		fread(b.data() + 4, 4, b.size() - 4, in);
		const auto from = b.constData() + 4, end = b.constData() + b.size();
		switch (head[0]) {
''' + ''.join(f'\t\tcase {i}: trip<{cpp_name(t)}>(from, end, out); break;\n' for i, t in enumerate(order)) + f'''		case {STRING}: {{
			auto start = from;
			MTPstring s;
			if (!s.read(start, end)) abort();
			const auto text = qs(s);
			const auto shown = text.toUtf8();
			put(out, shown.constData(), shown.size());
		}} break;
''' + '''		}
		auto start = b.constData();
		const auto text = MTP::details::DumpToText(start, end).toUtf8();
		put(out, text.constData(), text.size());
	}
	fclose(out);
}
''')
def run_original():
    subprocess.run([repo + '/tools/original', 'td_scheme,mtproto/details/mtproto_dump_to_text.cpp', work + '/main.cpp', work + '/in.bin', work + '/original.bin'],
        check=True, env=os.environ | {'ORIGINAL': os.path.dirname(build)})

# The port.
def blood_name(t):
    camel = lambda n: ''.join(p[:1].upper() + p[1:] for p in n.split('_') if p)
    space, _, name = t.rpartition('.')
    space = 'tl.' + ('rpc.' if t in requests else '') + (space + '.' if space else '')
    return space + camel(name) + (f'<{blood_name(QUERY)}>' if t in requests and ('query', '!X') in ctors[t][1] else '')
os.makedirs(work + '/ws/trip')
shutil.copytree(f'{repo}/pkg/tl', f'{work}/ws/tl')
open(work + '/ws/workspace.blood', 'w').write('Workspace { members: ["tl", "trip"] }\n')
open(work + '/ws/trip/package.blood', 'w').write(
    'Package { name: "trip", version: "0.0.1", deps: [Dep { name: "tl", source: .Workspace }], caps: [.Fs, .Env, .Stdio], entry: "trip.main" }\n')
open(work + '/ws/trip/main.blood', 'w').write('''namespace trip

priv fn trip<T: tl.Object>(mut r: tl.In, mut w: tl.Out) -> u64 fails { tl.Bad } {
    let x = T.read(mut r)?
    x.write(mut w)
    r.left()
}

priv fn again(kind: u32, mut r: tl.In, mut w: tl.Out) -> u64 fails { tl.Bad } {
    match kind {
''' + ''.join(f'        {i} => trip<{blood_name(t)}>(mut r, mut w)?\n' for i, t in enumerate(order)) + '''        _ => fail tl.Bad { at: 0, id: kind }
    }
}

pub fn main() fails { std.sys.IoError } {
    provide { std.sys.Host } {
        let args = std.os.args()
        let all = std.sys.Fs.read(args[0])?
        let out = std.bytes.Bytes.new()
        let at: u64 = 0
        while at < all.len() {
            let kind = std.bytes.load_u32_le(all, at)
            let n = std.bytes.load_u32_le(all, at + 4).to_u64()
            let bytes = all.view_of()[at + 8..at + 8 + n]
            let from = tl.In.new(bytes.to_vec())
            let w = tl.Out.new()
            if kind < ''' + str(DUMP) + ''' {
                let left = (try again(kind, mut from, mut w)).ok()
                out.push_u32_le(if left.is_some() { 1 } else { 0 })
                out.push_u32_le(((left ?? 0) / 4).to_u32())
                put(mut out, w.b.view_of()[0..if left.is_some() { w.b.len() } else { 0 }])
            } else if kind == ''' + str(STRING) + ''' {
                let s = (try tl.Str.read(mut from)).ok() ?? tl.Str.of("")
                put(mut out, std.bytes.of_str(s.shown()))
            }
            let message: Vec<u8> = [1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0]
            for b in bytes { message.push(b) }
            put(mut out, tl.dump(message))
            at += 8 + n
        }
        std.sys.Fs.write(args[1], std.bytes.Bytes.into_vec(move out))?
    }
}

priv fn put(mut out: std.bytes.Bytes, b: [u8]) {
    out.push_u32_le(b.len().to_u32())
    out.push_bytes(b)
}
''')
def run_port():
    subprocess.run(['blood', 'build', '--dev', 'trip.main', '-o', work + '/port'], cwd=work + '/ws', check=True)
    subprocess.run([work + '/port', work + '/in.bin', work + '/port.bin'], check=True)

with ThreadPoolExecutor() as pool:
    for job in [pool.submit(run_original), pool.submit(run_port)]: job.result()

def plain(text):
    """The log is ours: it has all digits of a real number, and the id of a type has no sign."""
    text = re.sub(rb'(\S+) \[DOUBLE\]', lambda m: b'%g' % (float(m[1]) + 0.), text)
    return re.sub(rb'vector<0x-(\w+)>', lambda m: b'vector<0x%x>' % (2**32 - int(m[1], 16)), text)

def results(name):
    data, at, out = open(f'{work}/{name}.bin', 'rb').read(), 0, []
    def block():
        nonlocal at
        n = struct.unpack_from('<I', data, at)[0]
        at += 4 + n
        return data[at - n:at]
    for kind, _ in records:
        head = ()
        if kind < DUMP:
            head = struct.unpack_from('<II', data, at)
            at += 8
            head += (block(),)
        elif kind == STRING:
            # Qt drops a byte order mark, and then the offsets of the server are wrong by one.
            head = (block().removeprefix(b'\xef\xbb\xbf'),)
        out.append((head, plain(block())))
    assert at == len(data)
    return out

a, b = results('original'), results('port')
differ = [i for i in range(len(records)) if a[i] != b[i]]
for i in differ[:10]:
    name = order[records[i][0]] if records[i][0] < DUMP else 'special'
    print('DIFFERS', name, records[i][1][:40].hex(), a[i][0] == b[i][0])
    if a[i][1] != b[i][1]:
        x, y = a[i][1], b[i][1]
        at = next((j for j in range(min(len(x), len(y))) if x[j] != y[j]), min(len(x), len(y)))
        print('  original', x[max(at - 60, 0):at + 60], '\\n  port    ', y[max(at - 60, 0):at + 60])
same = sum(a[i][0] == (1, 0, r[1]) for i, r in enumerate(good))
print(f'{len(ctors)} constructors, {len(types) - len(requests)} types, {len(requests)} requests; {len(good)} good records, {same} come back as they were; '
    f'{len(bad)} broken records, {sum(x[0][0] for x in a[len(good):len(good) + len(bad)])} of them readable; {len(special)} more dumps, {len(strings)} strings; '
    f'{sum(len(x[1]) for x in a) >> 20} MB of text, '
    f'{sum(b"[ERROR]" in x[1] for x in a)} with an error, {sum(b"[GZIPPED]" in x[1] for x in a)} gzipped, {sum(b"[HIDDEN]" in x[1] for x in a)} hidden; {len(differ)} differ')
sys.exit(bool(differ))
