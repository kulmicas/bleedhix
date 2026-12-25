#!/usr/bin/env python3
"""Makes the parse tables in vendor/grammars small, as vendor.py does after copying them.

usage: pack_tables.py [GRAMMAR...]

Two stages:
1. Pack tree-sitter's parse_table + small_parse_table into deduplicated 32-column pieces of
   4-column blocks (`ts_language_lookup` in vendor/tree-sitter/src/language.h reads this).
2. Zstd-compress `ts_small_parse_table` (byte-split), `ts_parse_actions`, `ts_lex_modes`, and
   `ts_primary_state_ids` into one `ts_packed_z[]` payload unpacked lazily on first use of each
   grammar (`bx_language_install` in src/c/syntax.c)."""
import concurrent.futures, os, re, struct, subprocess, sys, tempfile
root = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
grammars = os.path.join(root, 'vendor/grammars')
MARK = '// Packed by tools/pack_tables.py.'
MARK_Z = '// Zstd-packed by tools/pack_tables.py.'

def zstd_compress(data: bytes) -> bytes:
    try:
        from compression import zstd
        return zstd.compress(data, level=19)
    except ImportError:
        return subprocess.check_output(['zstd', '-19', '--single-segment', '-c'], input=data, stderr=subprocess.DEVNULL)

STAGE1 = r'''
#include "parser.c"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N STATE_COUNT
#define S SYMBOL_COUNT
static unsigned number(const uint16_t *all, size_t n, size_t k, uint16_t *id, uint16_t *out) {
  size_t room = 1;
  while (room < n * 2) room *= 2;
  uint32_t *table = calloc(room, sizeof *table);
  unsigned count = 0;
  for (size_t i = 0; i < n; i++) {
    uint64_t h = 14695981039346656037u;
    for (size_t j = 0; j < k; j++) h = (h ^ all[i * k + j]) * 1099511628211u;
    size_t at = (h ^ h >> 29) & (room - 1);
    while (table[at] && memcmp(out + (table[at] - 1) * k, all + i * k, k * 2)) at = (at + 1) & (room - 1);
    if (!table[at]) {
      if (count > UINT16_MAX) { fprintf(stderr, "too many pieces\n"); exit(1); }
      memcpy(out + count * k, all + i * k, k * 2);
      table[at] = ++count;
    }
    id[i] = (uint16_t)(table[at] - 1);
  }
  free(table);
  return count;
}
static void print(const uint16_t *x, size_t n) {
  for (size_t i = 0; i < n; i++) printf("%u,%s", x[i], i % 32 == 31 || i + 1 == n ? "\n" : "");
}
int main(void) {
  uint16_t *whole = calloc((size_t)S * N, 2);
  for (size_t i = 0; i < LARGE_STATE_COUNT; i++) for (size_t s = 0; s < S; s++) whole[s * N + i] = ts_parse_table[i][s];
#if STATE_COUNT > LARGE_STATE_COUNT
  for (size_t i = LARGE_STATE_COUNT; i < N; i++) {
    const uint16_t *p = &ts_small_parse_table[ts_small_parse_table_map[i - LARGE_STATE_COUNT]];
    for (unsigned groups = *p++; groups; groups--) {
      uint16_t value = *p++;
      for (unsigned n = *p++; n; n--, p++) if (!whole[(size_t)*p * N + i]) whole[(size_t)*p * N + i] = value;
    }
  }
#endif
  uint16_t *same = malloc(S * 2), *cols = malloc((size_t)S * N * 2);
  unsigned count = number(whole, S, N, same, cols);
  unsigned *place = malloc(count * sizeof *place), last = 0;
  char *used = calloc(count, 1);
  uint16_t *order = malloc(count * 2);
  used[0] = 1; place[0] = 0; order[0] = 0;
  for (unsigned k = 1; k < count; k++) {
    unsigned least = ~0u, best = 0;
    for (unsigned j = 0; j < count; j++) {
      if (used[j]) continue;
      unsigned apart = 0;
      const uint16_t *x = cols + (size_t)last * N, *y = cols + (size_t)j * N;
      for (size_t i = 0; i < N; i++) apart += x[i] != y[i];
      if (apart < least) { least = apart; best = j; }
    }
    used[best] = 1; place[best] = k; order[k] = (uint16_t)best; last = best;
  }
  uint16_t *column = malloc(S * 2);
  for (size_t s = 0; s < S; s++) column[s] = (uint16_t)place[same[s]];
  size_t width = (count + 31) / 32, n = (N + 1) * width;
  uint16_t *cells = calloc(n * 32, 2);
  for (size_t i = 0; i < N; i++) for (unsigned c = 0; c < count; c++) cells[((i + 1) * width) * 32 + c] = cols[(size_t)order[c] * N + i];
  uint16_t *block = malloc(n * 8 * 2), *blocks = malloc(n * 32 * 2);
  unsigned block_count = number(cells, n * 8, 4, block, blocks);
  uint16_t *piece = malloc(n * 2), *pieces = malloc(n * 8 * 2);
  unsigned piece_count = number(block, n, 8, piece, pieces);
  for (size_t i = 0; i < N; i++) for (size_t s = 0; s < S; s++) {
    unsigned c = column[s];
    uint16_t b = pieces[piece[(i + 1) * width + (c >> 5)] * 8 + (c >> 2 & 7)];
    if (blocks[b * 4 + (c & 3)] != whole[s * N + i]) { fprintf(stderr, "wrong at %zu %zu\n", i, s); return 1; }
  }
  size_t rows = N * width;
  printf("static const uint16_t ts_parse_table[SYMBOL_COUNT] = {\n");
  print(column, S);
  printf("};\n\nstatic const uint16_t ts_small_parse_table[] = {\n");
  print(piece + width, rows);
  print(pieces, (size_t)piece_count * 8);
  print(blocks, (size_t)block_count * 4);
  printf("};\n\nstatic const uint32_t ts_small_parse_table_map[] = {%zu, %zu, %zu};\n", width, rows, rows + (size_t)piece_count * 8);
  fprintf(stderr, "%zu", 2 * (S + rows + (size_t)piece_count * 8 + (size_t)block_count * 4) + 12);
}
'''

STAGE2 = r'''
#include "parser.c"
#include <stdio.h>
#include <stdlib.h>
int main(void) {
  size_t spt_n = sizeof(ts_small_parse_table) / sizeof(uint16_t);
  size_t spt = sizeof(ts_small_parse_table);
  size_t pa = sizeof(ts_parse_actions);
  size_t lm = sizeof(ts_lex_modes);
  size_t ps = HAS_PS ? sizeof(PS_ARR) : 0;
  fprintf(stderr, "%u %u %u %zu %zu %zu %zu\n",
          ts_small_parse_table_map[0], ts_small_parse_table_map[1], ts_small_parse_table_map[2],
          spt, pa, lm, ps);
  // Byte-split small_parse_table (low bytes then high bytes) for better compression.
  uint8_t *split = malloc(spt);
  for (size_t i = 0; i < spt_n; i++) {
    split[i] = (uint8_t)(ts_small_parse_table[i] & 0xff);
    split[spt_n + i] = (uint8_t)(ts_small_parse_table[i] >> 8);
  }
  fwrite(split, 1, spt, stdout);
  free(split);
  fwrite(ts_parse_actions, 1, pa, stdout);
  fwrite(ts_lex_modes, 1, lm, stdout);
  if (ps) fwrite(PS_ARR, 1, ps, stdout);
  return 0;
}
'''

def run_helper(path, text, code, extra_defs=()):
    with tempfile.TemporaryDirectory() as d:
        main, exe = os.path.join(d, 'main.c'), os.path.join(d, 'main')
        open(main, 'w').write(code)
        stubs = os.path.join(d, 'stubs.c')
        open(stubs, 'w').write(''.join(f'void {f}(void) {{}}\n' for f in sorted(set(re.findall(r'\w+_external_scanner_(?:create|destroy|scan|serialize|deserialize)\b', text)))))
        cmd = [os.environ.get('CC', 'cc'), '-O2', '-w', *extra_defs, '-I', os.path.dirname(path), '-I', os.path.join(root, 'vendor/tree-sitter/include'), '-I', os.path.join(root, 'vendor/tree-sitter/src'), main, stubs, '-o', exe]
        subprocess.run(cmd, check=True)
        return subprocess.run([exe], capture_output=True)

def pack(name):
    path = os.path.join(grammars, name, 'parser.c')
    text = open(path).read()
    if MARK_Z in text: return name, None
    # Stage 1: pack parse_table + small_parse_table if not already packed.
    if MARK not in text:
        done = run_helper(path, text, STAGE1)
        if done.returncode: sys.exit(f'{name} stage1: {done.stderr.decode()}')
        for array, new in [(r'uint16_t ts_parse_table\[LARGE_STATE_COUNT\]\[SYMBOL_COUNT\]', None), (r'uint16_t ts_small_parse_table\[\]', ''),
                           (r'uint32_t ts_small_parse_table_map\[\]', '')]:
            text, n = re.subn(r'static (?:const )?' + array + r' = \{\n.*?\n\};\n', '@TABLES@' if new is None else '', text, count=1, flags=re.S)
            if not n and new is None: sys.exit(f'{name}: no {array}')
        text = text.replace('@TABLES@', MARK + '\n' + done.stdout.decode())
        text, n = re.subn(r'\.parse_table = [^,]*,', '.parse_table = ts_parse_table,', text)
        if n != 1: sys.exit(f'{name}: no .parse_table')
        if '.small_parse_table =' not in text:
            text = text.replace('.parse_table = ts_parse_table,', '.parse_table = ts_parse_table,\n    .small_parse_table = ts_small_parse_table,\n    .small_parse_table_map = ts_small_parse_table_map,')
        open(path, 'w').write(text)

    # Stage 2: zstd-compress small_parse_table (byte-split) + parse_actions + lex_modes + primary_state_ids.
    has_ps = 'ts_primary_state_ids' in text
    defs = ['-DHAS_PS=1', '-DPS_ARR=ts_primary_state_ids'] if has_ps else ['-DHAS_PS=0', '-DPS_ARR=ts_parse_table']
    done2 = run_helper(path, text, STAGE2, defs)
    if done2.returncode: sys.exit(f'{name} stage2: {done2.stderr.decode()}')
    w, p_off, b_off, spt_b, pa_b, lm_b, ps_b = [int(x) for x in done2.stderr.decode().split()]
    comp = zstd_compress(done2.stdout)

    # Remove the 4 uncompressed arrays and replace with ts_packed_z[] + extended map[8].
    for pat in [
        r'static const uint16_t ts_small_parse_table\[\] = \{\n.*?\n\};\n',
        r'static const uint32_t ts_small_parse_table_map\[\] = \{.*?\};\n',
        r'static (?:const )?TSParseActionEntry ts_parse_actions\[\] = \{\n.*?\n\};\n',
        r'static (?:const )?TSLex(?:er)?Mode ts_lex_modes\[STATE_COUNT\] = \{\n.*?\n\};\n',
        r'static (?:const )?TSStateId ts_primary_state_ids\[STATE_COUNT\] = \{\n.*?\n\};\n',
    ]:
        text = re.sub(pat, '', text, count=1, flags=re.S)

    lines = [MARK_Z, 'static const uint8_t ts_packed_z[] = {']
    for i in range(0, len(comp), 24):
        lines.append('  ' + ','.join(str(b) for b in comp[i:i + 24]) + ',')
    lines.append('};')
    lines.append(f'static const uint32_t ts_small_parse_table_map[8] = {{{w}, {p_off}, {b_off}, {len(comp)}, {spt_b}, {pa_b}, {lm_b}, {ps_b}}};')
    text = text.replace(MARK + '\n', '\n'.join(lines) + '\n', 1)

    for old, new in [
        (r'\.small_parse_table = [^,]*,', '.small_parse_table = (const uint16_t *)ts_packed_z,'),
        (r'\.parse_actions = [^,]*,', '.parse_actions = NULL,'),
        (r'\.lex_modes = [^,]*,', '.lex_modes = NULL,'),
        (r'\.primary_state_ids = [^,]*,', '.primary_state_ids = NULL,'),
    ]:
        text = re.sub(old, new, text)

    open(path, 'w').write(text)
    return name, len(comp)

def main(names):
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        for name, size in pool.map(pack, names or sorted(d for d in os.listdir(grammars) if os.path.isdir(os.path.join(grammars, d)))):
            print(name, 'was zstd-packed before' if size is None else f'{size} bytes compressed')
if __name__ == '__main__': main(sys.argv[1:])
