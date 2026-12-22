#!/usr/bin/env python3
"""Writes src/c/assets.c, which puts every file under runtime/ into the program.

Blood cannot embed files, so the C compiler does. Run it after changing runtime/:
the hash in the output is what makes the build notice."""
import hashlib, os
root = os.path.join(os.path.dirname(__file__), '..')
base = os.path.join(root, 'runtime')
files = sorted(os.path.relpath(os.path.join(d, f), base) for d, _, fs in os.walk(base) for f in fs if not f.startswith('.'))
sha = hashlib.sha256()
for f in files: sha.update(f.encode() + b'\0' + open(os.path.join(base, f), 'rb').read())
out = [f'// Written by tools/assets.py; do not edit. {sha.hexdigest()[:16]}', '#include <stdint.h>', '#include <string.h>', '',
'#ifdef __APPLE__', '#define SECTION ".section __TEXT,__const\\n"', '#define SYM(n) "_" #n', '#else', '#define SECTION ".section .rodata\\n"', '#define SYM(n) #n', '#endif',
'#define FILE_DATA(n, path) \\', '  __asm__(SECTION ".globl " SYM(bx_a##n) "\\n" SYM(bx_a##n) ":\\n.incbin \\"" path "\\"\\n" \\',
'          ".globl " SYM(bx_z##n) "\\n" SYM(bx_z##n) ":\\n.byte 0\\n.text\\n"); \\', '  extern const uint8_t bx_a##n[], bx_z##n[];', '']
out += [f'FILE_DATA({i}, "{f}")' for i, f in enumerate(files)]
out += ['', 'static const struct { const char *name; const uint8_t *from, *to; } files[] = {']
out += [f'  {{"{f}", bx_a{i}, bx_z{i}}},' for i, f in enumerate(files)]
out += ['};', '', '// The size of a built-in file, or -1. Copies it when it fits in `into`.',
'int64_t bx_asset(const uint8_t *name, uint64_t n, uint8_t *into, uint64_t room) {',
'  for (uint64_t i = 0; i < sizeof files / sizeof *files; i++) {',
'    if (strlen(files[i].name) != n || memcmp(files[i].name, name, n)) continue;',
'    uint64_t size = (uint64_t)(files[i].to - files[i].from);',
'    if (size <= room) memcpy(into, files[i].from, size);',
'    return (int64_t)size;', '  }', '  return -1;', '}', '']
open(os.path.join(root, 'src/c/assets.c'), 'w').write('\n'.join(out))
print(len(files), 'files')
