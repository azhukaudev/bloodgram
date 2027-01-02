"""Runs the plural rules of the original and stores their hashes for the tests.

usage: rules.py TDESKTOP      writes pkg/lng/fixtures/plural.txt
"""
import os, re, subprocess, sys, tempfile

source = sys.argv[1] + '/Telegram/'
repo = os.path.abspath(os.path.dirname(__file__) + '/../../..')

def run(program):
    with tempfile.TemporaryDirectory() as d:
        open(d + '/a.cpp', 'w').write(program)
        subprocess.run(['clang++', '-std=c++20', '-O2', '-ffp-contract=on', '-w', d + '/a.cpp', '-o', d + '/a'], check=True)
        return subprocess.run([d + '/a'], check=True, capture_output=True, text=True).stdout

tag = open(source + 'SourceFiles/lang/lang_tag.cpp').read()
rules = ''.join(re.findall(r'^ushort ChoosePlural\w*\(int n.*?^}\n', tag, re.S | re.M))
shifts = '\n'.join(re.findall(r'^constexpr auto kShift\w+\s*= .*$', tag, re.M))
table = re.search(r'GeneratePluralRulesMap\(\) \{\n\treturn \{\n(.*?)\n\t\};', tag, re.S)[1]
pairs = re.findall(r'^\t\t\{ "([^"]+)", (ChoosePlural\w*) \}', table, re.M)
open(repo + '/pkg/lng/fixtures/plural.txt', 'w').write(run(f'''#include <cstdint>
#include <cstdio>
using ushort = unsigned short;
{shifts}
{rules}
int main() {{
	const struct {{ const char *code; ushort (*rule)(int, int, int, int, int, int); }} all[] = {{
		{{ "none", ChoosePlural1 }}, {', '.join(f'{{ "{c}", {f} }}' for c, f in pairs)} }};
	for (const auto &x : all) {{
		uint32_t h = 2166136261u;
		const auto add = [&](int n, int i, int v, int f) {{ h = (h ^ x.rule(n, i, v, v, f, f)) * 16777619u; }};
		for (int i = 0; i < 2000; i++) {{
			add(i, i, 0, 0);
			for (int f = 0; f <= 120; f++) add(-1, i, f < 10 ? 1 : f < 100 ? 2 : 3, f);
		}}
		for (int k = 1; k < 40; k++) add(k * 50000, k * 50000, 0, 0);
		printf("%s %u\\n", x.code, h);
	}}
}}
'''))
