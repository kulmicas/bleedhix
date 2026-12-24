#!/usr/bin/env python3
"""Writes src/c/query_facts.c: what tree-sitter's analysis finds out about each built-in query.

The analysis takes most of the time of opening a file, and its answer depends only on the query
and the grammar. Run this after changing runtime/queries/, runtime/languages.toml or a grammar.
A query that is not in the file still works, but slowly; the unit tests say which."""
import concurrent.futures, os, re, subprocess, tempfile, tomllib
root = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
vendor = os.path.join(root, 'vendor')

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
#include <tree_sitter/api.h>
uint64_t ts_query_key(const TSLanguage *l, const char *src, uint32_t n);
uint32_t ts_query_facts(const TSQuery *q, uint8_t *out, uint32_t room);
const TSLanguage *tree_sitter_%s(void);
int main(int argc, char **argv) {
  static char src[1 << 20];
  static uint8_t out[1 << 20];
  for (int i = 1; i < argc; i++) {
    FILE *f = fopen(argv[i], "rb");
    uint32_t n = (uint32_t)fread(src, 1, sizeof src, f), at;
    fclose(f);
    TSQueryError e;
    TSQuery *q = ts_query_new(tree_sitter_%s(), src, n, &at, &e);
    if (!q) { fprintf(stderr, "%%s: error %%d at %%u\\n", argv[i], e, at); return 1; }
    uint32_t size = ts_query_facts(q, out, sizeof out);
    printf("%%016llx ", (unsigned long long)ts_query_key(tree_sitter_%s(), src, n));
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
    open(main, 'w').write(MAIN % ((grammar,) * 3))
    here = os.path.join(vendor, 'grammars', grammar)
    files = [os.path.join(here, f) for f in ('parser.c', 'scanner.c', 'scanner.cc') if os.path.exists(os.path.join(here, f))]
    subprocess.run([cc, '-O1', '-w', '-I', f'{vendor}/tree-sitter/include', '-I', f'{vendor}/tree-sitter/src', main, f'{vendor}/tree-sitter/src/lib.c', *files, '-o', exe], check=True)
    paths = []
    for i, (g, s) in enumerate(jobs):
        if g != grammar: continue
        paths.append(os.path.join(dir, str(i)))
        open(paths[-1], 'w', encoding='utf-8', newline='').write(s)
    return subprocess.run([exe, *paths], check=True, capture_output=True, text=True).stdout.splitlines()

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
    '  for (size_t i = 0; i < sizeof queries / sizeof *queries; i++) {',
    '    if (queries[i].key != key) continue;',
    '    *size = queries[i].size;',
    '    return (const uint8_t *)facts + queries[i].at;',
    '  }', '  return NULL;', '}', '']))
print(len(known), 'queries,', len(data), 'bytes')
