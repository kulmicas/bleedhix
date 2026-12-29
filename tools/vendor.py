#!/usr/bin/env python3
"""Copies the pinned tree-sitter library and grammars into vendor/.

usage: vendor.py LIBRARY_DIR GRAMMARS_DIR BLOOD_GRAMMAR_DIR

LIBRARY_DIR holds tree-sitter's include/ and src/ (the copy in the tree-house-bindings
crate), GRAMMARS_DIR one checkout per grammar (hx2's runtime/grammars/sources, and beside them
ruby and embedded-template from github.com/tree-sitter).

Then it applies vendor/tree-sitter/bleedhix.patch, packs the parse tables and works out the
facts about each query. After changing the copy of tree-sitter, write the patch anew:

    git diff --relative=vendor/tree-sitter UNCHANGED -- vendor/tree-sitter/src > vendor/tree-sitter/bleedhix.patch

UNCHANGED is a commit with the library as it came, such as 07cc587."""
import os, re, shutil, subprocess, sys
root = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
lib, grammars, blood = sys.argv[1:]
# name: (checkout, directory in it)
LANGS = {n: (n, '.') for n in 'c cpp rust python go javascript html css json bash toml yaml lua ruby typst dockerfile make'.split()}
LANGS |= {'typescript': ('typescript', 'typescript'), 'tsx': ('typescript', 'tsx'),
          'markdown': ('markdown', 'tree-sitter-markdown'), 'markdown_inline': ('markdown', 'tree-sitter-markdown-inline'),
          'embedded_template': ('embedded-template', '.')}

def copy(a, b):
    os.makedirs(os.path.dirname(b), exist_ok=True)
    shutil.copyfile(a, b)

out = os.path.join(root, 'vendor/tree-sitter')
for d, _, fs in os.walk(lib):
    for f in fs:
        p = os.path.join(d, f)
        if 'wasm/' not in p and f.endswith(('.c', '.h', 'LICENSE')): copy(p, os.path.join(out, os.path.relpath(p, lib)))

subprocess.run(['patch', '-p1', '--batch', '-d', out, '-i', 'bleedhix.patch'], check=True)

pins = []
def grammar(name, top, sub):
    src, to = os.path.join(top, sub, 'src'), os.path.join(root, 'vendor/grammars', name)
    for d, _, fs in os.walk(src):
        for f in fs:
            if f.endswith(('.c', '.h', '.cc')): copy(os.path.join(d, f), os.path.join(to, os.path.relpath(os.path.join(d, f), src)))
    for f in os.listdir(top):
        if f.upper().startswith('LICENSE'): copy(os.path.join(top, f), os.path.join(to, 'LICENSE'))
    git = lambda *a: subprocess.run(['git', '-C', top, *a], capture_output=True, text=True).stdout.strip()
    pins.append(f"{name}\t{git('remote', 'get-url', 'origin')}\t{git('rev-parse', 'HEAD')}")
    return to

for name, (repo, sub) in LANGS.items():
    to = grammar(name, os.path.join(grammars, repo), sub)
    if repo == 'typescript':
        copy(os.path.join(grammars, repo, 'common/scanner.h'), os.path.join(to, 'common.h'))
        s = open(os.path.join(to, 'scanner.c')).read()
        open(os.path.join(to, 'scanner.c'), 'w').write(s.replace('../../common/scanner.h', 'common.h'))
grammar('blood', blood, '.')

# YAML's scanner is C++, but uses it only for a growing array. With these lines replaced it
# needs no C++ library.
y = os.path.join(root, 'vendor/grammars/yaml/scanner.cc')
s = open(y).read()
for a, b in [('#include <vector>', '#include "vector.h"'), ('using std::vector;', ''),
             ('return new Scanner();', 'Scanner *s = static_cast<Scanner *>(calloc(1, sizeof(Scanner))); s->deserialize(NULL, 0); return s;'),
             ('delete scanner;', 'free(scanner);')]:
    assert a in s, a
    s = s.replace(a, b)
s = s.replace('<tree_sitter/parser.h>', '"tree_sitter/parser.h"')
open(y, 'w').write(s)
for f, a, b in [('yaml/parser.c', '<tree_sitter/parser.h>', '"tree_sitter/parser.h"'), ('make/parser.c', '<tree_sitter/parser.h>', '"tree_sitter/parser.h"'),
                ('yaml/schema.generated.cc', 'namespace', '#include <stdint.h>\nnamespace')]:
    p = os.path.join(root, 'vendor/grammars', f)
    s = open(p).read()
    assert a in s, a
    open(p, 'w').write(s.replace(a, b, 1))
open(os.path.join(root, 'vendor/grammars/yaml/vector.h'), 'w').write('''// Stands in for std::vector in scanner.cc: a stack no deeper than YAML nesting can be saved.
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
template <typename T> struct vector {
  T at[2048];
  int n;
  typedef T *iterator;
  struct reverse_iterator {
    T *p;
    T &operator*() const { return p[-1]; }
    reverse_iterator &operator++() { --p; return *this; }
    reverse_iterator operator++(int) { reverse_iterator old = *this; --p; return old; }
    bool operator!=(const reverse_iterator &o) const { return p != o.p; }
    bool operator==(const reverse_iterator &o) const { return p == o.p; }
  };
  iterator begin() { return at; }
  iterator end() { return at + n; }
  reverse_iterator rbegin() { return reverse_iterator{at + n}; }
  reverse_iterator rend() { return reverse_iterator{at}; }
  size_t size() const { return (size_t)n; }
  T &back() { return at[n - 1]; }
  void clear() { n = 0; }
  void push_back(T x) { if (n < 2048) at[n++] = x; }
  void pop_back() { if (n > 0) n--; }
};
''')
open(os.path.join(root, 'vendor/grammars/PINS.tsv'), 'w').write('\n'.join(sorted(pins)) + '\n')
for tool in 'pack_tables.py', 'query_facts.py': subprocess.run([sys.executable, os.path.join(root, 'tools', tool)], check=True)
