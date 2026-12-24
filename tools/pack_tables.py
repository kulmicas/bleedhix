#!/usr/bin/env python3
"""Makes the parse tables in vendor/grammars small, as vendor.py does after copying them.

usage: pack_tables.py [GRAMMAR...]

A grammar's table has a row for each state and a column for each symbol, and is mostly
repetition. tree-sitter writes some states out whole and lists the others, which takes 14 MB for
Bleedhix's grammars. This puts columns that are alike next to each other, cuts each row into
pieces of 32, and a piece into blocks of 4, and keeps one of each. `ts_language_lookup` in
vendor/tree-sitter/src/language.h reads the result, in the same time for every state."""
import concurrent.futures, os, re, subprocess, sys, tempfile
root = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
grammars = os.path.join(root, 'vendor/grammars')
MARK = '// Packed by tools/pack_tables.py.'

PROGRAM = r'''
#include "parser.c"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N STATE_COUNT
#define S SYMBOL_COUNT
// Number the distinct records of `k` among `n`, in the order they come. Returns how many there are.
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
  // The whole table, by column.
  uint16_t *whole = calloc((size_t)S * N, 2);
  for (size_t i = 0; i < LARGE_STATE_COUNT; i++) for (size_t s = 0; s < S; s++) whole[s * N + i] = ts_parse_table[i][s];
#if STATE_COUNT > LARGE_STATE_COUNT
  for (size_t i = LARGE_STATE_COUNT; i < N; i++) {
    const uint16_t *p = &ts_small_parse_table[ts_small_parse_table_map[i - LARGE_STATE_COUNT]];
    for (unsigned groups = *p++; groups; groups--) {
      uint16_t value = *p++;
      // As in a search, the first place that names a symbol counts.
      for (unsigned n = *p++; n; n--, p++) if (!whole[(size_t)*p * N + i]) whole[(size_t)*p * N + i] = value;
    }
  }
#endif
  // Equal columns become one, and each is followed by the one most like it.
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
  // Rows of pieces of blocks. Block 0 and piece 0 are the empty ones, which the row in front makes sure of.
  size_t width = (count + 31) / 32, n = (N + 1) * width;
  uint16_t *cells = calloc(n * 32, 2);
  for (size_t i = 0; i < N; i++) for (unsigned c = 0; c < count; c++) cells[((i + 1) * width) * 32 + c] = cols[(size_t)order[c] * N + i];
  uint16_t *block = malloc(n * 8 * 2), *blocks = malloc(n * 32 * 2);
  unsigned block_count = number(cells, n * 8, 4, block, blocks);
  uint16_t *piece = malloc(n * 2), *pieces = malloc(n * 8 * 2);
  unsigned piece_count = number(block, n, 8, piece, pieces);
  // Read it back as the library will.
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

def pack(name):
    path = os.path.join(grammars, name, 'parser.c')
    text = open(path).read()
    if MARK in text: return name, None
    with tempfile.TemporaryDirectory() as dir:
        main, exe = os.path.join(dir, 'main.c'), os.path.join(dir, 'main')
        open(main, 'w').write(PROGRAM)
        # Stands in for the scanner: the program never parses.
        stubs = os.path.join(dir, 'stubs.c')
        open(stubs, 'w').write(''.join(f'void {f}(void) {{}}\n' for f in sorted(set(re.findall(r'\w+_external_scanner_(?:create|destroy|scan|serialize|deserialize)\b', text)))))
        subprocess.run([os.environ.get('CC', 'cc'), '-O2', '-w', '-I', os.path.dirname(path), main, stubs, '-o', exe], check=True)
        done = subprocess.run([exe], capture_output=True, text=True)
    if done.returncode: sys.exit(f'{name}: {done.stderr}')
    # The first of the three gives way to the new ones, once the others are gone.
    for array, new in [(r'uint16_t ts_parse_table\[LARGE_STATE_COUNT\]\[SYMBOL_COUNT\]', None), (r'uint16_t ts_small_parse_table\[\]', ''),
                       (r'uint32_t ts_small_parse_table_map\[\]', '')]:
        # A grammar with only large states has just the first.
        text, n = re.subn(r'static (?:const )?' + array + r' = \{\n.*?\n\};\n', '@TABLES@' if new is None else '', text, count=1, flags=re.S)
        if not n and new is None: sys.exit(f'{name}: no {array}')
    text = text.replace('@TABLES@', MARK + '\n' + done.stdout)
    text, n = re.subn(r'\.parse_table = [^,]*,', '.parse_table = ts_parse_table,', text)
    if n != 1: sys.exit(f'{name}: no .parse_table')
    if '.small_parse_table =' not in text:
        text = text.replace('.parse_table = ts_parse_table,', '.parse_table = ts_parse_table,\n    .small_parse_table = ts_small_parse_table,\n    .small_parse_table_map = ts_small_parse_table_map,')
    open(path, 'w').write(text)
    return name, int(done.stderr)

def main(names):
    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        for name, size in pool.map(pack, names or sorted(d for d in os.listdir(grammars) if os.path.isdir(os.path.join(grammars, d)))):
            print(name, 'was packed before' if size is None else f'{size} bytes')
if __name__ == '__main__': main(sys.argv[1:])
