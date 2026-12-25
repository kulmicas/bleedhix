#!/usr/bin/env python3
"""Writes src/c/assets.c, packing every runtime/ asset with zstd.

Blood cannot embed files, so the C compiler does. Run it after changing runtime/:
the hash in the output is what makes the build notice."""
import hashlib, os, subprocess

def zstd_compress(data: bytes) -> bytes:
    try:
        from compression import zstd
        return zstd.compress(data, level=19)
    except ImportError:
        return subprocess.check_output(['zstd', '-19', '--single-segment', '-c'], input=data, stderr=subprocess.DEVNULL)

root = os.path.join(os.path.dirname(__file__), '..')
base = os.path.join(root, 'runtime')
files = sorted(
    os.path.relpath(os.path.join(d, f), base)
    for d, _, fs in os.walk(base)
    for f in fs
    if not f.startswith('.') and 'LICENSE' not in os.path.relpath(os.path.join(d, f), base)
)
sha = hashlib.sha256()
blob = bytearray()
rows = []
for f in files:
    raw = open(os.path.join(base, f), 'rb').read()
    sha.update(f.encode() + b'\0' + raw)
    comp = zstd_compress(raw)
    rows.append((f, len(blob), len(comp), len(raw)))
    blob.extend(comp)

out = [
    f'// Written by tools/assets.py; do not edit. {sha.hexdigest()[:16]}',
    '#include <stdint.h>',
    '#include <string.h>',
    '',
    'static const uint8_t blob[] = {',
]
for i in range(0, len(blob), 24):
    out.append('  ' + ','.join(str(b) for b in blob[i:i + 24]) + ',')
out += [
    '};',
    '',
    'static const struct { const char *name; uint32_t off, comp, raw; } files[] = {',
]
for name, off, comp, raw in rows:
    out.append(f'  {{"{name}", {off}, {comp}, {raw}}},')
out += [
    '};',
    '',
    '// The compressed size of a built-in file, or -1. Writes uncompressed size to `raw`, and copies',
    '// the compressed bytes into `into` when they fit in `room`.',
    'int64_t bx_asset(const uint8_t *name, uint64_t n, uint8_t *into, uint64_t room, uint64_t *raw) {',
    '  uint64_t lo = 0, hi = sizeof files / sizeof *files;',
    '  while (lo < hi) {',
    '    uint64_t mid = lo + (hi - lo) / 2;',
    '    const char *s = files[mid].name;',
    '    size_t sl = strlen(s);',
    '    int cmp = memcmp(s, name, sl < n ? sl : n);',
    '    if (cmp == 0 && sl == n) {',
    '      if (raw) *raw = files[mid].raw;',
    '      if (files[mid].comp <= room) memcpy(into, blob + files[mid].off, files[mid].comp);',
    '      return (int64_t)files[mid].comp;',
    '    }',
    '    if (cmp < 0 || (cmp == 0 && sl < n)) lo = mid + 1; else hi = mid;',
    '  }',
    '  return -1;',
    '}',
    '',
]
open(os.path.join(root, 'src/c/assets.c'), 'w').write('\n'.join(out))
print(f'{len(files)} files, {len(blob)} bytes compressed')
