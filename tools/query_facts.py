#!/usr/bin/env python3
"""Writes src/c/query_facts.c: what tree-sitter's analysis finds out about each built-in query.

The analysis takes most of the time of opening a file, and its answer depends only on the query
and the grammar. Run this after changing runtime/queries/, runtime/languages.toml or a grammar.
A query that is not in the file still works, but slowly; the unit tests say which."""
import concurrent.futures, os, re, subprocess, tempfile, tomllib
root = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
vendor = os.path.join(root, 'vendor')

def zstd_decompress(data: bytes) -> bytes:
    try:
        from compression import zstd
        return zstd.decompress(data)
    except ImportError:
        return subprocess.check_output(['zstd', '-d', '-c'], input=data, stderr=subprocess.DEVNULL)

def source(lang, file):
    """As `query_source` in src/syntax.blood reads it."""
    try: own = open(os.path.join(root, 'runtime/queries', lang, file + '.scm'), encoding='utf-8', newline='').read()
    except FileNotFoundError: return ''
    out = ''
    for line in own.split('\n'):
        if not line.strip('\r'): continue
        if not line.startswith(';'): break
        if 'inherits' in line:
            for name in re.split('[:, ]', line.rstrip('\r').split('inherits', 1)[1]):
                if name: out += source(name, file) + '\n'
    return out + own

langs = tomllib.load(open(os.path.join(root, 'runtime/languages.toml'), 'rb'))['language']
jobs = []
for l in langs:
    for file in ('highlights', 'injections', 'textobjects'):
        s = source(l['name'], file)
        if s: jobs.append((l.get('grammar', l['name']), s))

MAIN = '''#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <tree_sitter/api.h>
#include "parser.h"
uint64_t ts_query_key(const TSLanguage *l, const char *src, uint32_t n);
uint32_t ts_query_facts(const TSQuery *q, uint8_t *out, uint32_t room);
const TSLanguage *tree_sitter_%s(void);
int main(int argc, char **argv) {
  static char src[1 << 20];
  static uint8_t out[1 << 20];
  TSLanguage lang = *tree_sitter_%s();
  if (!lang.parse_actions) {
    const uint32_t *m = lang.small_parse_table_map;
    uint32_t spt = m[4], pa = m[5], lm = m[6], ps = m[7];
    FILE *bf = fopen(argv[1], "rb");
    uint8_t *raw = malloc(spt + pa + lm + ps);
    fread(raw, 1, spt + pa + lm + ps, bf);
    fclose(bf);
    uint16_t *t = malloc(spt);
    size_t n = spt / 2;
    for (size_t i = 0; i < n; i++) t[i] = (uint16_t)raw[i] | ((uint16_t)raw[n + i] << 8);
    lang.small_parse_table = t;
    lang.parse_actions = (const TSParseActionEntry *)(raw + spt);
    lang.lex_modes = (const TSLexerMode *)(raw + spt + pa);
    if (ps) lang.primary_state_ids = (const TSStateId *)(raw + spt + pa + lm);
  }
  for (int i = 2; i < argc; i++) {
    FILE *f = fopen(argv[i], "rb");
    uint32_t n = (uint32_t)fread(src, 1, sizeof src, f), at;
    fclose(f);
    TSQueryError e;
    TSQuery *q = ts_query_new(&lang, src, n, &at, &e);
    if (!q) { fprintf(stderr, "%%s: error %%d at %%u\\n", argv[i], e, at); return 1; }
    uint32_t size = ts_query_facts(q, out, sizeof out);
    printf("%%016llx ", (unsigned long long)ts_query_key(&lang, src, n));
    for (uint32_t k = 0; k < size; k++) printf("%%02x", out[k]);
    puts("");
  }
}
'''
cc = os.environ.get('CC', 'cc')
def run(grammar, dir):
    dir = os.path.join(dir, grammar)
    os.mkdir(dir)
    main, exe = os.path.join(dir, 'main.c'), os.path.join(dir, 'main')
    open(main, 'w').write(MAIN % (grammar, grammar))
    here = os.path.join(vendor, 'grammars', grammar)
    ptxt = open(os.path.join(here, 'parser.c')).read()
    unpacked = os.path.join(dir, 'unpacked.bin')
    m = re.search(r'static const uint8_t ts_packed_z\[\] = \{\n(.*?)\n\};', ptxt, re.S)
    if m:
        comp = bytes(int(x) for x in re.findall(r'\d+', m.group(1)))
        open(unpacked, 'wb').write(zstd_decompress(comp))
    else:
        open(unpacked, 'wb').write(b'')
    files = [os.path.join(here, f) for f in ('parser.c', 'scanner.c', 'scanner.cc') if os.path.exists(os.path.join(here, f))]
    subprocess.run([cc, '-O1', '-w', '-I', f'{vendor}/tree-sitter/include', '-I', f'{vendor}/tree-sitter/src', main, f'{vendor}/tree-sitter/src/lib.c', *files, '-o', exe], check=True)
    paths = []
    for i, (g, s) in enumerate(jobs):
        if g != grammar: continue
        paths.append(os.path.join(dir, str(i)))
        open(paths[-1], 'w', encoding='utf-8', newline='').write(s)
    return subprocess.run([exe, unpacked, *paths], check=True, capture_output=True, text=True).stdout.splitlines()

with tempfile.TemporaryDirectory() as dir, concurrent.futures.ThreadPoolExecutor(4) as pool:
    lines = [x for out in pool.map(lambda g: run(g, dir), sorted({g for g, _ in jobs})) for x in out]
known = dict(x.split(' ') for x in lines)
data, rows = b'', []
for key in sorted(known):
    b = bytes.fromhex(known[key])
    rows.append(f'  {{0x{key}u, {len(data)}, {len(b)}}},')
    data += b
text = ''.join('\\%o' % b for b in data)
strings = re.findall(r'(?:\\[0-7]+){1,40}', text)
open(os.path.join(root, 'src/c/query_facts.c'), 'w').write('\n'.join([
    '// Written by tools/query_facts.py; do not edit. What `ts_query_facts` gives for each built-in query.',
    '#include <stddef.h>', '#include <stdint.h>', '',
    'static const struct { uint64_t key; uint32_t at, size; } queries[] = {', *rows, '};',
    'static const char facts[] =', *[f'  "{s}"' for s in strings], '  ;', '',
    '// The facts about the query with this key, or NULL.',
    'const uint8_t *bx_query_known(uint64_t key, uint32_t *size) {',
    '  size_t lo = 0, hi = sizeof queries / sizeof *queries;',
    '  while (lo < hi) {',
    '    size_t mid = lo + (hi - lo) / 2;',
    '    if (queries[mid].key == key) { *size = queries[mid].size; return (const uint8_t *)facts + queries[mid].at; }',
    '    if (queries[mid].key < key) lo = mid + 1; else hi = mid;',
    '  }', '  return NULL;', '}', '']))
print(len(known), 'queries,', len(data), 'bytes')
