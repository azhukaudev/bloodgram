"""Compares the language packs of pkg/lng with the original's lang_instance.cpp and lang_file_parser.cpp.

usage: packs.py BUILD TDESKTOP      BUILD is the build folder of the original (`oracle/tdesktop/out` in the lab)

It makes random languages, updates from the server and language files, whole and broken ones, and plays the same steps
in both programs. After each step both print the state: every text, plural forms, names, versions. SEED picks others.
"""
import atexit, os, random, re, shutil, struct, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

build, original = map(os.path.abspath, sys.argv[1:3])
repo = os.path.abspath(os.path.dirname(__file__) + '/../../..')
work = os.path.realpath(tempfile.mkdtemp(prefix='redgram-packs-'))
atexit.register(shutil.rmtree, work, ignore_errors=True)
files = work + '/files'
os.mkdir(files)
rnd = random.Random(int(os.environ.get('SEED', 11)))
some = lambda p: rnd.random() < p

phrases = {}
for k, v in re.findall(r'^"([\w#]+)" = "((?:\\.|[^"\\])*)";', open(original + '/Telegram/Resources/langs/lang.strings', encoding='utf-8').read(), re.M):
    phrases[k] = v.replace('\\n', '\n').replace('\\"', '"').replace('\\\\', '\\')
stems = sorted({k.split('#')[0] for k in phrases})
plurals = sorted({k.split('#')[0] for k in phrases if '#' in k})
FORMS = ['#zero', '#one', '#two', '#few', '#many', '#other']
# Set while the base of a dialect gets its texts. When the dialect loses one, the original shows that of the base even with
# a wrong tag, so there would be no right answer to compare with.
whole = False
def a_text(key):
    """A translation: the English text turned around, and often something wrong in it."""
    parts = re.split(r'(\{\w+\})', phrases.get(key) or phrases.get(key.split('#')[0] + '#other') or 'text {count} {user}')
    if some(0.5): rnd.shuffle(parts)
    text = ''.join(p if p.startswith('{') else p[::-1] for p in parts)
    if some(0.3): text = rnd.choice(['Привет ', 'שלום ', '中文🎉', 'oo', 'e\u0301', ' ']) + text
    raw = text.encode()
    for _ in range(0 if whole else rnd.choice([0, 0, 0, 0, 1, 2])):
        at = rnd.randrange(len(raw) + 1)
        raw = raw[:at] + rnd.choice([b'{', b'}', b'{}', b'{user}', b'{user}', b'{count}', b'{nothing}', b'{us er}', b'{count', b'\xff', b'\xd0', b'\xe4\xb8', b'"', b'\\', b'\n', b'\0', b'{USER}']) + raw[at + rnd.randrange(2):]
    return b'' if some(0.03) else raw

def a_key(stems=stems):
    key = rnd.choice(plurals if some(0.3) else stems)
    return rnd.choice(['', 'cloud_x', 'lng_no_such_key', key + '#', key + 'x', key.upper(), 'lng_', 'lng_ключ']) if some(0.04) else key

# TL
u32 = lambda x: struct.pack('<I', x & 0xffffffff)
def tl(b):
    head = bytes([len(b)]) + b if len(b) < 254 else b'\xfe' + struct.pack('<I', len(b))[:3] + b
    return head + bytes(-len(head) % 4)
def tl_strings(n):
    out, last = b'', 'lng_cancel'
    for _ in range(n):
        key = last if some(0.1) else a_key()
        last = key
        k = tl(key.encode())
        kind = rnd.random()
        if kind < 0.2: out += u32(0x2979eeb2) + k
        elif key in plurals or kind < 0.25:
            flags = rnd.randrange(32)
            out += u32(0x6c47ac9f) + u32(flags) + k + b''.join(tl(a_text(key + f)) for i, f in enumerate(FORMS[:5]) if flags >> i & 1) + tl(a_text(key + '#other'))
        else: out += u32(0xcad181f6) + k + tl(a_text(key))
    return u32(0x1cb5c415) + u32(n) + out

def language_file():
    out = b''
    for _ in range(rnd.randrange(40)):
        k = a_key() + (rnd.choice(FORMS) if some(0.3) else '')
        v = a_text(k).replace(b'\\', b'\\\\').replace(b'"', b'\\"').replace(b'\n', b'\\n' if some(0.98) else b'\n')
        space = lambda: rnd.choice([b'', b' ', b'\t', b'\r\n', b' // note "x" /*\n', b'/* a\r\nb\n"c" // */', b'/**/', b'//\r\n', b'\n'])
        out += space() + b'"' + k.encode() + b'"' + space() + b'=' + space() + b'"' + v + b'"' + space() + b';' + space()
    if some(0.3) and out:
        at = rnd.randrange(len(out))
        out = out[:at] + rnd.choice([b'', b'"', b';', b'=', b'\\', b'/*', b'//', b'\n', b'\\"']) + out[at + rnd.randrange(3):]
    way = rnd.random()
    if way < 0.6: return out
    if way < 0.7: return b'\xef\xbb\xbf' + out
    if way < 0.75: return out[:rnd.randrange(5)]
    text = out.decode('utf-8', 'replace')
    out = rnd.choice([lambda: b'\xff\xfe' + text.encode('utf-16-le'), lambda: b'\xfe\xff' + text.encode('utf-16-be'), lambda: text.encode('utf-16-le'), lambda: text.encode('utf-16-be')])()
    if some(0.3) and out:
        at = rnd.randrange(len(out))
        # No half of a surrogate pair: the original writes ? for it and the port U+FFFD.
        out = out[:at] + bytes([rnd.choice([*range(0xd8), *range(0xe0, 256)])]) + out[at + 1:]
    return out[:-rnd.randrange(1, 4)] if some(0.3) else out

IDS = ['ru', 'en', 'de', 'pt-br', 'pt_PT', 'ar', 'lv', 'pl', 'be', 'mo', 'fil', 'uk', 'zh-hans-raw', 'sr-latn', 'SR_Latn', 'sr-cyrl', 'ro-md', 'fr-ca-x', '-ru', '--ru', 'ru-', 'uzbekcyr', 'classic-ru',
    'x', 'klingon']
# The original does not open a file of less than three bytes.
NAMES = ['strings_ru_RU.strings', 'tdesktop_-ar.strings', 'plain.strings', 'x_abcd_EF.s', 'x_abc_EFG.s', 'x_ab_CDE.s_pl_PL.t', '_de_DEUT.a_uk_UA.', 'fr_FR.strings', 'x_-abcd.y', 'no_dot', 'sub_ru_RU.d/lv_LV', 'имя_be_BY.strings']
os.mkdir(files + '/sub_ru_RU.d')
for name in NAMES: open(f'{files}/{name}', 'wb').write(language_file().ljust(3))

steps = []
def step(op, *args): steps.append((op, [a if isinstance(a, bytes) else str(a).encode() for a in args]))
SWITCH, UPDATE, FILE, AGAIN, STRINGS, PARSE = range(6)
for _ in range(int(os.environ.get('ROUNDS', 260))):
    current, base, version = None, None, [0, 0]
    if some(0.25):
        name = rnd.choice(NAMES)
        step(FILE, f'{files}/{name}', open(f'{files}/{name}', 'rb').read())
        step(AGAIN)
    for _ in range(rnd.randrange(1, 9)):
        if current is None or some(0.15):
            current, base = rnd.choice(['', *IDS]), rnd.choice(['', '', *IDS])
            step(SWITCH, current, rnd.choice(['', '', *IDS]), base, rnd.choice(['', 'Name', 'Imię']), rnd.choice(['', 'Имя']))
            version = [0, 0]
        elif some(0.15): step(AGAIN)
        else:
            part = 1 if base and some(0.45) else 0
            came, version[part] = version[part], version[part] + rnd.randrange(5)
            lang = (base if part else current) or 'en'
            whole = part == 1
            step(UPDATE, part, u32(0xf385c1f6) + tl(lang.encode()) + u32(rnd.randrange(came + 1)) + u32(version[part]) + tl_strings(rnd.randrange(14)))
            whole = False
    if some(0.5): step(STRINGS, tl_strings(rnd.randrange(20)))
    for _ in range(3): step(PARSE, language_file())
with open(work + '/in.bin', 'wb') as f:
    for op, args in steps: f.write(u32(op) + u32(len(args)) + b''.join(u32(len(a)) + a for a in args))

# The original.
open(work + '/main.cpp', 'w').write(r'''
#include <sstream>
#include <fstream>
#include <variant>
#define private public
#define protected public
#include "core/application.h"
#include "lang/lang_instance.h"
#undef private
#undef protected
#include "lang/lang_file_parser.h"
#include "lang/lang_tag.h"
#include "lang_auto_counts.h"
#include "scheme.h"
#include <cstdio>
#include <unistd.h>

alignas(Core::Application) static char Place[sizeof(Core::Application)];
static auto &Made() { return const_cast<std::unique_ptr<Lang::Instance>&>(reinterpret_cast<Core::Application*>(Place)->_langpack); }
namespace Core { Application &App() { return *reinterpret_cast<Application*>(Place); } }
namespace Local { void writeLangPack() {} }
namespace Test { void NoteLangRead(ushort) {} }

static uint32_t Mix(uint32_t h, uint32_t v) { return (h ^ v) * 16777619u; }
static uint32_t Text(uint32_t h, const QString &s) { for (const auto ch : s) h = Mix(h, ch.unicode()); return Mix(h, 0x10000u); }
static QByteArray U(const QString &s) { return s.toUtf8(); }

static void Fresh() {
	Made() = std::make_unique<Lang::Instance>();
	Lang::UpdatePluralRules(u"en"_q);
}
static std::vector<QString> Names; // The tags.
static std::vector<QByteArray> Keys;
// The four units of a tag as the port has them, `{name}`.
static QString Braces(QString s) {
	for (auto i = 0; i + 3 < s.size(); ++i) {
		if (s[i] == QChar(0x10) && s[i + 1] == QChar(0x20)) s.replace(i, 4, '{' + Names[s[i + 2].unicode() - 0x20] + '}');
	}
	return s;
}
static QString Shown(int i) {
	const auto &p = *Made();
	const auto own = p._nonDefaultSet[i] != 0;
	const auto base = p._base && (p._base->_nonDefaultSet[i] != 0);
	const auto english = Braces(Lang::GetOriginalValue(i));
	const auto text = Braces(p.getValue(i));
	// A bug that the port leaves out: when a dialect loses a text, an empty one of its base does not come back.
	return (base && !own && text == english) ? p._base->getNonDefaultValue(Keys[i]) : text;
}
static void State(FILE *out) {
	using namespace Lang;
	const auto &p = *Made();
	auto texts = 2166136261u, own = 2166136261u;
	for (auto i = 0; i != kKeysCount; ++i) {
		texts = Text(texts, Shown(i));
		if (i + 5 < kKeysCount) own = Mix(own, p.isNonDefaultPlural(i));
	}
	fprintf(out, "texts %u own %u id %s/%s", texts, own, U(p.id()).constData(), U(p.baseId()).constData());
	fprintf(out, " version %d %d name %s %s custom %d cloud %s %s %s", p.version(Pack::Current), p.version(Pack::Base), U(p.name()).constData(), U(p.nativeName()).constData(), p.isCustom(),
		U(p.langPackName()).constData(), U(p.cloudLangCode(Pack::Current)).constData(), U(p.cloudLangCode(Pack::Base)).constData());
	auto h = 2166136261u;
	for (const auto key : { "lng_cancel", "lng_language_name", "lng_menu_contacts", "lng_contacts_count#other", "cloud_x" }) h = Text(h, p.getNonDefaultValue(key));
	for (const auto n : { 0., 1., 2., 3., 5., 11., 21., 100., 1.5, 0.21 }) h = Mix(h, Plural(kPluralKeyBaseForCloudValue, n, lt_count).keyShift);
	fprintf(out, " more %u\n", h);
}
int main(int argc, char *argv[]) {
	using namespace Lang;
	QLocale::setDefault(QLocale(QLocale::English, QLocale::UnitedStates));
	if (chdir(argv[3])) return 1;
	new (&Made()) std::unique_ptr<Lang::Instance>();
	Fresh();
	std::ifstream tags(argv[4]), keys(argv[5]);
	for (std::string one; tags >> one;) Names.push_back(QString::fromStdString(one));
	for (std::string one; keys >> one;) Keys.push_back(QByteArray::fromStdString(one));
	std::ifstream file(argv[1], std::ios::binary);
	const auto number = [&] { auto v = uint32_t(); file.read(reinterpret_cast<char*>(&v), 4); return v; };
	const auto out = fopen(argv[2], "w");
	for (auto op = number(); file; op = number()) {
		auto a = std::vector<QByteArray>(number());
		for (auto &one : a) { one = QByteArray(number(), 0); file.read(one.data(), one.size()); }
		const auto text = [&](int i) { return a[i].isEmpty() ? QString() : QString::fromUtf8(a[i]); };
		const auto strings = [&](const QByteArray &raw) {
			auto from = reinterpret_cast<const mtpPrime*>(raw.constData());
			auto result = MTPVector<MTPLangPackString>();
			if (!result.read(from, from + raw.size() / 4)) printf("bad vector\n");
			return result;
		};
		switch (op) {
		case 0: Made()->switchToId({ text(0), text(1), text(2), text(3), text(4) }); State(out); break;
		case 1: {
			auto from = reinterpret_cast<const mtpPrime*>(a[1].constData());
			auto difference = MTPLangPackDifference();
			if (!difference.read(from, from + a[1].size() / 4)) printf("bad difference\n");
			Made()->applyDifference(a[0] == "1" ? Pack::Base : Pack::Current, difference.c_langPackDifference());
			State(out);
		} break;
		case 2: Fresh(); Made()->switchToCustomFile(text(0)); State(out); break;
		case 3: { const auto bytes = Made()->serialize(); Fresh(); Made()->fillFromSerialized(bytes, 0); State(out); } break;
		case 4: {
			auto h = 2166136261u;
			const auto all = Instance::ParseStrings(strings(a[0]));
			for (const auto &[key, value] : all) h = Text(Mix(h, key), Braces(value));
			fprintf(out, "%d strings %u\n", int(all.size()), h);
		} break;
		case 5: {
			{ QFile f("parsed_x"); (void)f.open(QIODevice::WriteOnly); f.write(a[0]); }
			auto h = 2166136261u;
			auto parser = FileParser(FileParser::ReadFile("parsed_x", QString()), [&](QLatin1String key, const QByteArray &value) { h = Text(Text(h, QString(key)), QString::fromUtf8(value)); });
			fprintf(out, "file %u %s\n", h, U(parser.errors()).constData());
		} break;
		}
	}
	fclose(out);
}
''')
indices = [l.split('\t') for l in open(build + '/Telegram/gen/lang_auto.indices').read().splitlines()]
open(work + '/keys', 'w').write('\n'.join(k + form for k, _, n in sorted(indices, key=lambda x: int(x[1])) for form in (FORMS if n == '6' else [''])))
def run_original():
    subprocess.run([repo + '/tools/original', 'lang/lang_instance.cpp,td_lang,td_scheme', work + '/main.cpp', work + '/in.bin', work + '/original.txt', files, build + '/Telegram/gen/lang_auto.tags', work + '/keys'],
        check=True, env=os.environ | {'ORIGINAL': os.path.dirname(build)})

# The port.
os.makedirs(work + '/ws/trip')
for name in ('tl', 'lng'): shutil.copytree(f'{repo}/pkg/{name}', f'{work}/ws/{name}')
open(work + '/ws/workspace.blood', 'w').write('Workspace { members: ["tl", "lng", "trip"] }\n')
open(work + '/ws/trip/package.blood', 'w').write('Package { name: "trip", version: "0.0.1", caps: [.Fs, .Env, .Stdio], entry: "trip.main", deps: ['
    + ', '.join(f'Dep {{ name: "{n}", source: .Workspace{", allow_ffi: true, caps: [.Fs]" if n == "lng" else ""} }}' for n in ('tl', 'lng')) + '] }\n')
open(work + '/ws/trip/main.blood', 'w').write(r'''namespace trip

@overflow(wrap)
fn mix(h: u32, v: u32) -> u32 { (h ^ v) * 16777619 }
fn text(h0: u32, s: str) -> u32 {
    let h = h0
    for u in std.utf16.utf8_to_utf16(s) { h = mix(h, u.to_u32()) }
    mix(h, 0x10000)
}
fn bit(b: bool) -> i64 { if b { 1 } else { 0 } }
const START: u32 = 2166136261

fn state(p: lng.Pack) -> str {
    let texts = START
    let own = START
    let slots = lng.SLOTS.to_u16()
    for i in 0u16..slots {
        texts = text(texts, lng.Key.now(lng.Key { i }, p))
        if i + 5 < slots { own = mix(own, if p.has_own_plural(i.to_u64()) { 1 } else { 0 }) }
    }
    let out = "texts $texts own $own id ${p.id()}/${p.id(.Base)}"
    out.push(" version ${p.version()} ${p.version(.Base)} name ${p.name()} ${p.native_name()} custom ${bit(p.is_custom())} cloud ${p.cloud_name()} ${p.cloud_code(.Current)} ${p.cloud_code(.Base)}")
    let h = START
    for key in ["lng_cancel", "lng_language_name", "lng_menu_contacts", "lng_contacts_count#other", "cloud_x"] { h = text(h, p.own_value(key)) }
    for n in [0.0f64, 1.0, 2.0, 3.0, 5.0, 11.0, 21.0, 100.0, 1.5, 0.21] { h = mix(h, p.form_of(n).to_u32()) }
    out.push(" more $h\n")
    out
}
fn shown(b: [u8]) -> str { tl.Str.of_bytes(b).shown() }

fn play(mut p: lng.Pack, op: u32, a: Vec<Vec<u8>>) -> str fails { tl.Bad } {
    match op {
        0 => { p.switch_to(lng.Language { id: shown(a[0]), plural_id: shown(a[1]), base_id: shown(a[2]), name: shown(a[3]), native_name: shown(a[4]) }) }
        1 => {
            let r = tl.In.new(a[1].clone())
            if !p.apply_difference(if a[0][0] == '1' { .Base } else { .Current }, tl.LangPackDifference.read(mut r)?) { return "refused\n" }
        }
        2 => {
            p = lng.Pack.english()
            p.switch_to_file(shown(a[0]), a[1])
        }
        3 => {
            let saved = p.save()
            p = lng.Pack.english()
            if !p.load(saved) { return "not loaded\n" }
        }
        4 => {
            let r = tl.In.new(a[0].clone())
            r.expect(0x1cb5c415)?
            let strings: Vec<tl.LangPackString> = []
            for _ in 0..r.u32()? { strings.push(tl.LangPackString.read(mut r)?) }
            let all = lng.parse_strings(strings)
            let h = START
            for one in all { h = text(mix(h, one.key.i.to_u32()), one.text) }
            return "${all.len()} strings $h\n"
        }
        _ => {
            let f = lng.parse_file(a[0])
            let h = START
            for one in f.values { h = text(text(h, one.key), one.value) }
            return "file $h ${f.error}\n"
        }
    }
    state(p)
}

pub fn main() fails { std.sys.IoError, tl.Bad } {
    provide { std.sys.Host } {
        let args = std.os.args()
        let all = std.sys.Fs.read(args[0])?
        let out = std.bytes.Bytes.new()
        let p = lng.Pack.english()
        let at: u64 = 0
        while at < all.len() {
            let op = std.bytes.load_u32_le(all, at)
            let n = std.bytes.load_u32_le(all, at + 4)
            at += 8
            let a: Vec<Vec<u8>> = []
            for _ in 0..n {
                let size = std.bytes.load_u32_le(all, at).to_u64()
                a.push(all.view_of()[at + 4..at + 4 + size].to_vec())
                at += 4 + size
            }
            out.push_str(play(mut p, op, a)?)
        }
        std.sys.Fs.write(args[1], std.bytes.Bytes.into_vec(move out))?
    }
}
''')
def run_port():
    subprocess.run(['blood', 'pkg', 'lock'], cwd=work + '/ws', check=True, stdout=subprocess.DEVNULL)
    subprocess.run(['blood', 'build', 'trip.main', '-o', work + '/port'], cwd=work + '/ws', check=True)

with ThreadPoolExecutor() as pool:
    for job in [pool.submit(run_original), pool.submit(run_port)]: job.result()
subprocess.run([work + '/port', work + '/in.bin', work + '/port.txt'], cwd=files, check=True)

a, b = (open(f'{work}/{name}.txt', 'rb').read().split(b'\n')[:-1] for name in ('original', 'port'))
differ = [i for i in range(max(len(a), len(b))) if a[i:i + 1] != b[i:i + 1]]
for i in differ[:int(os.environ.get('SHOW', 5))]:
    op, args = steps[i]
    print('DIFFERS', i, op, [x if len(x) < 300 else x[:300] + b'...' for x in args], '\n  original', a[i:i + 1], '\n  port    ', b[i:i + 1])
count = lambda *ops: sum(s[0] in ops for s in steps)
print(f'{count(SWITCH, FILE)} languages, {count(UPDATE)} updates, {count(AGAIN)} saved packs, {count(STRINGS)} answers, {count(PARSE)} files of which {sum(l.startswith(b"file") and l.count(b" ") > 2 for l in a)} have an error; {len(differ)} differ')
sys.exit(bool(differ))
