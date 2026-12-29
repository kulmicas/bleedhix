// The tree-sitter calls Bleedhix makes. Trees are pointers the editor keeps as numbers; nodes
// never cross over, only byte ranges do.
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <tree_sitter/api.h>
#include "parser.h"

_Static_assert(sizeof(TSParseActionEntry) == 8, "TSParseActionEntry size");
_Static_assert(sizeof(TSLexMode) == 4 && sizeof(TSLexerMode) == 6, "TSLexMode size");

#define LANGUAGES(X) X(bash) X(blood) X(c) X(cpp) X(css) X(dockerfile) X(embedded_template) X(go) X(html) \
  X(javascript) X(json) X(lua) X(make) X(markdown) X(markdown_inline) X(python) X(ruby) X(rust) X(toml) X(tsx) \
  X(typescript) X(typst) X(yaml)
#define DECLARE(n) const TSLanguage *tree_sitter_##n(void);
LANGUAGES(DECLARE)

typedef struct { uint32_t from, to; } BxSpan;
typedef struct { const char *text; uint32_t len; uint32_t ticks; struct timespec end; } BxSource;

static const struct { const char *name; size_t len; const TSLanguage *(*fn)(void); } langs[] = {
#define ENTRY(l) {#l, sizeof #l - 1, tree_sitter_##l},
  LANGUAGES(ENTRY)
#undef ENTRY
};
static TSLanguage ready_langs[sizeof langs / sizeof *langs];
static bool lang_ready[sizeof langs / sizeof *langs];

// Look up a built-in grammar. `out` receives:
// - if ready: out[0] = (uintptr_t)TSLanguage*, out[1] = 0, out[2] = 0
// - if packed: out[0] = index, out[1] = compressed bytes, out[2] = uncompressed bytes
// Returns true if found.
bool bx_language_info(const char *name, size_t n, uint64_t out[3]) {
  for (size_t i = 0; i < sizeof langs / sizeof *langs; i++) {
    if (langs[i].len != n || memcmp(langs[i].name, name, n)) continue;
    if (lang_ready[i]) { out[0] = (uintptr_t)&ready_langs[i]; out[1] = 0; out[2] = 0; return true; }
    const TSLanguage *raw = langs[i].fn();
    if (raw->parse_actions) {
      ready_langs[i] = *raw;
      lang_ready[i] = true;
      out[0] = (uintptr_t)&ready_langs[i]; out[1] = 0; out[2] = 0;
      return true;
    }
    const uint32_t *m = raw->small_parse_table_map;
    out[0] = i;
    out[1] = m[3];
    out[2] = (uint64_t)m[4] + m[5] + m[6] + m[7];
    return true;
  }
  return false;
}

void bx_language_copy(uint64_t idx, uint8_t *dst, size_t n) {
  if (idx >= sizeof langs / sizeof *langs) return;
  const TSLanguage *raw = langs[idx].fn();
  uint32_t comp = raw->small_parse_table_map[3];
  if (n >= comp) memcpy(dst, raw->small_parse_table, comp);
}

uint64_t bx_language_install(uint64_t idx, const uint8_t *data, size_t n) {
  if (idx >= sizeof langs / sizeof *langs) return 0;
  if (lang_ready[idx]) return (uintptr_t)&ready_langs[idx];
  const TSLanguage *raw = langs[idx].fn();
  const uint32_t *m = raw->small_parse_table_map;
  size_t spt = m[4], pa = m[5], lm = m[6], ps = m[7];
  if (n < spt + pa + lm + ps) return 0;
  size_t a_spt = (spt + 7u) & ~7u, a_pa = (pa + 7u) & ~7u, a_lm = (lm + 7u) & ~7u;
  uint8_t *buf = malloc(a_spt + a_pa + a_lm + ps);
  if (!buf) return 0;
  uint16_t *t = (uint16_t *)buf;
  size_t half = spt / 2;
  for (size_t i = 0; i < half; i++) t[i] = (uint16_t)data[i] | ((uint16_t)data[half + i] << 8);
  memcpy(buf + a_spt, data + spt, pa);
  memcpy(buf + a_spt + a_pa, data + spt + pa, lm);
  if (ps) memcpy(buf + a_spt + a_pa + a_lm, data + spt + pa + lm, ps);
  ready_langs[idx] = *raw;
  ready_langs[idx].small_parse_table = t;
  ready_langs[idx].parse_actions = (const TSParseActionEntry *)(buf + a_spt);
  ready_langs[idx].lex_modes = (const TSLexerMode *)(buf + a_spt + a_pa);
  if (ps) ready_langs[idx].primary_state_ids = (const TSStateId *)(buf + a_spt + a_pa + a_lm);
  lang_ready[idx] = true;
  return (uintptr_t)&ready_langs[idx];
}

static const char *read_source(void *p, uint32_t at, TSPoint pt, uint32_t *n) {
  BxSource *s = p;
  (void)pt;
  *n = at < s->len ? s->len - at : 0;
  return at < s->len ? s->text + at : "";
}
static bool out_of_time(TSParseState *p) {
  BxSource *s = p->payload;
  if (++s->ticks & 63u) return false;
  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now);
  return now.tv_sec > s->end.tv_sec || (now.tv_sec == s->end.tv_sec && now.tv_nsec > s->end.tv_nsec);
}

// In query_facts.c and tree-sitter's query.c.
const uint8_t *bx_query_known(uint64_t key, uint32_t *size);
extern const uint8_t *(*ts_query_known)(uint64_t key, uint32_t *size);
uint64_t ts_query_key(const TSLanguage *l, const char *src, uint32_t n);
uint32_t ts_query_facts(const TSQuery *q, uint8_t *out, uint32_t room);

TSParser *bx_parser(void) {
  ts_query_known = bx_query_known;
  return ts_parser_new();
}

// Parse the text, or the given ranges of it. NULL when `budget_us` ran out: call again with the
// same text to go on. `fresh` drops what an unfinished call left.
TSTree *bx_parse(TSParser *p, const TSLanguage *l, const TSTree *old, const char *text, size_t len,
                 const BxSpan *parts, size_t n, uint64_t budget_us, bool fresh) {
  if (fresh) ts_parser_reset(p);
  if (ts_parser_language(p) != l && !ts_parser_set_language(p, l)) return NULL;
  TSRange *r = n ? calloc(n, sizeof *r) : NULL;
  uint32_t at = 0, row = 0, line = 0;
  for (size_t i = 0; i < n; i++) {
    for (int end = 0; end < 2; end++) {
      uint32_t to = end ? parts[i].to : parts[i].from;
      for (; at < to && at < len; at++) if (text[at] == '\n') { row++; line = at + 1; }
      TSPoint pt = {row, at - line};
      if (end) { r[i].end_byte = to; r[i].end_point = pt; } else { r[i].start_byte = to; r[i].start_point = pt; }
    }
  }
  bool good = ts_parser_set_included_ranges(p, r, (uint32_t)n);
  free(r);
  if (!good) return NULL;
  BxSource s = {text, (uint32_t)len, 0, {0, 0}};
  if (budget_us) {
    clock_gettime(CLOCK_MONOTONIC, &s.end);
    s.end.tv_sec += (time_t)(budget_us / 1000000);
    s.end.tv_nsec += (long)(budget_us % 1000000) * 1000;
    if (s.end.tv_nsec >= 1000000000) { s.end.tv_sec++; s.end.tv_nsec -= 1000000000; }
  }
  TSInput in = {&s, read_source, TSInputEncodingUTF8, NULL};
  TSParseOptions o = {&s, budget_us ? out_of_time : NULL};
  return ts_parser_parse_with_options(p, old, in, o);
}

void bx_tree_delete(TSTree *t) { ts_tree_delete(t); }
// For the tests: where two trees first differ, or -1; and whether a tree holds an error.
int64_t bx_differ(const TSTree *a, const TSTree *b) {
  TSTreeCursor x = ts_tree_cursor_new(ts_tree_root_node(a)), y = ts_tree_cursor_new(ts_tree_root_node(b));
  int64_t at = -1;
  for (;;) {
    TSNode m = ts_tree_cursor_current_node(&x), n = ts_tree_cursor_current_node(&y);
    TSPoint p = ts_node_start_point(m), q = ts_node_start_point(n);
    if (ts_node_symbol(m) != ts_node_symbol(n) || ts_node_start_byte(m) != ts_node_start_byte(n) || ts_node_end_byte(m) != ts_node_end_byte(n) ||
        ts_node_is_missing(m) != ts_node_is_missing(n) || ts_node_is_extra(m) != ts_node_is_extra(n) || p.row != q.row || p.column != q.column ||
        ts_tree_cursor_current_field_id(&x) != ts_tree_cursor_current_field_id(&y) || ts_node_child_count(m) != ts_node_child_count(n)) { at = ts_node_start_byte(m); break; }
    if (ts_tree_cursor_goto_first_child(&x)) { ts_tree_cursor_goto_first_child(&y); continue; }
    bool more = true;
    while (!ts_tree_cursor_goto_next_sibling(&x)) if (!ts_tree_cursor_goto_parent(&x)) { more = false; break; } else ts_tree_cursor_goto_parent(&y);
    if (!more) break;
    ts_tree_cursor_goto_next_sibling(&y);
  }
  ts_tree_cursor_delete(&x);
  ts_tree_cursor_delete(&y);
  return at;
}
bool bx_has_error(const TSTree *t) { return ts_node_has_error(ts_tree_root_node(t)); }
void bx_tree_edit(TSTree *t, TSInputEdit e) { ts_tree_edit(t, &e); }

TSQuery *bx_query_new(const TSLanguage *l, const char *src, size_t n, uint32_t *at) {
  TSQueryError e;
  return ts_query_new(l, src, (uint32_t)n, at, &e);
}
void bx_query_delete(TSQuery *q) { if (q) ts_query_delete(q); }

// For the tests: whether what is known beforehand about a query is what tree-sitter finds.
bool bx_query_foreseen(const TSLanguage *l, const char *src, size_t n) {
  uint32_t at, size = 0;
  TSQueryError e;
  const uint8_t *known = bx_query_known(ts_query_key(l, src, (uint32_t)n), &size);
  ts_query_known = NULL;
  TSQuery *q = ts_query_new(l, src, (uint32_t)n, &at, &e);
  ts_query_known = bx_query_known;
  if (!q) return false;
  uint8_t *found = malloc(size + 1);
  bool same = known && ts_query_facts(q, found, size) == size && !memcmp(found, known, size);
  free(found);
  ts_query_delete(q);
  return same;
}

static size_t say(char *out, size_t room, size_t at, const char *s, size_t n) {
  if (at + n <= room) memcpy(out + at, s, n);
  return at + n;
}
// A query's capture names, one per line, then a line per predicate: the pattern's number and
// its words, each after a tab, `@` before captures and `=` before strings. Returns the size.
size_t bx_query_text(const TSQuery *q, char *out, size_t room) {
  size_t at = 0;
  uint32_t n;
  for (uint32_t i = 0; i < ts_query_capture_count(q); i++) {
    const char *s = ts_query_capture_name_for_id(q, i, &n);
    at = say(out, room, at, s, n);
    at = say(out, room, at, "\n", 1);
  }
  for (uint32_t p = 0; p < ts_query_pattern_count(q); p++) {
    uint32_t steps;
    const TSQueryPredicateStep *s = ts_query_predicates_for_pattern(q, p, &steps);
    for (uint32_t i = 0; i < steps; i++) {
      if (i == 0 || s[i - 1].type == TSQueryPredicateStepTypeDone) {
        char num[12];
        int k = 0, v = (int)p;
        do { num[11 - k++] = (char)('0' + v % 10); v /= 10; } while (v);
        at = say(out, room, at, "\t", 1);
        at = say(out, room, at, num + 12 - k, (size_t)k);
      }
      if (s[i].type == TSQueryPredicateStepTypeDone) { at = say(out, room, at, "\n", 1); continue; }
      bool cap = s[i].type == TSQueryPredicateStepTypeCapture;
      const char *w = cap ? ts_query_capture_name_for_id(q, s[i].value_id, &n) : ts_query_string_value_for_id(q, s[i].value_id, &n);
      at = say(out, room, at, cap ? "\t@" : "\t=", 2);
      // Keep words on one line.
      for (uint32_t j = 0; j < n; j++) at = w[j] == '\n' ? say(out, room, at, "\x01", 1) : w[j] == '\t' ? say(out, room, at, "\x02", 1) : say(out, room, at, w + j, 1);
    }
  }
  return at;
}

// Every match that touches from..to: pattern, number of captures, then for each capture its
// name's index, start, end and the node's kind. Returns how many numbers that is.
size_t bx_matches(const TSQuery *q, const TSTree *t, uint32_t from, uint32_t to, uint32_t *out, size_t room) {
  static TSQueryCursor *c;
  if (!c) { c = ts_query_cursor_new(); ts_query_cursor_set_match_limit(c, 256); }
  ts_query_cursor_set_byte_range(c, from, to);
  ts_query_cursor_exec(c, q, ts_tree_root_node(t));
  size_t at = 0;
  TSQueryMatch m;
  while (ts_query_cursor_next_match(c, &m)) {
    if (at + 2 + 4u * m.capture_count <= room) {
      uint32_t *o = out + at;
      *o++ = m.pattern_index;
      *o++ = m.capture_count;
      for (int i = 0; i < m.capture_count; i++) {
        TSNode n = m.captures[i].node;
        *o++ = m.captures[i].index;
        *o++ = ts_node_start_byte(n);
        *o++ = ts_node_end_byte(n);
        *o++ = ts_node_symbol(n);
      }
    }
    at += 2 + 4u * m.capture_count;
  }
  return at;
}

static TSNode node_at(const TSTree *t, uint32_t a, uint32_t b) {
  TSNode n = ts_node_descendant_for_byte_range(ts_tree_root_node(t), a, b);
  return ts_node_is_null(n) ? ts_tree_root_node(t) : n;
}
static BxSpan span(TSNode n) { return (BxSpan){ts_node_start_byte(n), ts_node_end_byte(n)}; }

enum { EXPAND, FIRST_CHILD, NEXT, PREVIOUS, NAMED, NAMED_PARENT };
// From the smallest node around a..b to another one.
void bx_step(const TSTree *t, uint32_t a, uint32_t b, int how, BxSpan *out) {
  TSNode n = node_at(t, a, b), up;
  *out = (BxSpan){a, b};
  switch (how) {
  case EXPAND:
    while (ts_node_start_byte(n) == a && ts_node_end_byte(n) == b && !ts_node_is_null(up = ts_node_parent(n))) n = up;
    break;
  case FIRST_CHILD: if (ts_node_child_count(n)) n = ts_node_child(n, 0); break;
  case NEXT: case PREVIOUS:
    for (;;) {
      TSNode s = how == NEXT ? ts_node_next_sibling(n) : ts_node_prev_sibling(n);
      if (!ts_node_is_null(s)) { n = s; break; }
      if (ts_node_is_null(up = ts_node_parent(n))) break;
      n = up;
    }
    break;
  default:
    n = ts_node_named_descendant_for_byte_range(ts_tree_root_node(t), a, b);
    if (ts_node_is_null(n)) return;
    if (how == NAMED_PARENT) {
      uint32_t from = ts_node_start_byte(n);
      while ((ts_node_start_byte(n) == from || !ts_node_is_named(n)) && !ts_node_is_null(up = ts_node_parent(n))) n = up;
    }
  }
  *out = span(n);
}

// The named children of the node at a..b, or of its nearest parent with several. Returns how many.
size_t bx_children(const TSTree *t, uint32_t a, uint32_t b, bool siblings, BxSpan *out, size_t room) {
  TSNode n = node_at(t, a, b), up;
  if (siblings) do {
    if (ts_node_is_null(up = ts_node_parent(n))) return 0;
    n = up;
  } while (ts_node_child_count(n) < 2);
  size_t k = 0;
  for (uint32_t i = 0; i < ts_node_named_child_count(n); i++, k++) if (k < room) out[k] = span(ts_node_named_child(n, i));
  return k;
}

// What is left of a..b, a node of kind `symbol`, without its children, or its named ones only.
size_t bx_gaps(const TSTree *t, uint32_t a, uint32_t b, uint32_t symbol, bool named, BxSpan *out, size_t room) {
  TSNode n = node_at(t, a, b), up;
  while (ts_node_symbol(n) != symbol && !ts_node_is_null(up = ts_node_parent(n)) && ts_node_start_byte(up) == a && ts_node_end_byte(up) == b) n = up;
  size_t k = 0;
  uint32_t at = a;
  for (uint32_t i = 0; i < ts_node_child_count(n); i++) {
    TSNode c = ts_node_child(n, i);
    if (named && !ts_node_is_named(c)) continue;
    if (ts_node_start_byte(c) > at) { if (k < room) out[k] = (BxSpan){at, ts_node_start_byte(c)}; k++; }
    if (ts_node_end_byte(c) > at) at = ts_node_end_byte(c);
  }
  if (at < b) { if (k < room) out[k] = (BxSpan){at, b}; k++; }
  return k;
}

static char partner(char c) {
  switch (c) {
  case '(': return ')'; case '[': return ']'; case '{': return '}'; case '<': return '>';
  case '"': case '\'': case '`': case '|': return c;
  default: return 0;
  }
}
static bool take_pair(uint32_t open, uint32_t close, uint32_t a, uint32_t b, uint32_t *left, BxSpan *out) {
  if (open > a || close + 1 < b || (out->to && open >= out->from)) return false;
  *out = (BxSpan){open, close};
  return !--*left;
}
// The nth pair of brackets or quotes around a..b, counting `left` down. They are looked for
// among each parent's children, so ones inside strings and comments do not count. `out` is the
// last pair found, for going on from in the language around this one.
bool bx_pair(const TSTree *t, const char *text, size_t len, uint32_t a, uint32_t b, uint32_t *left, BxSpan *out) {
  for (TSNode n = node_at(t, a, a); !ts_node_is_null(n); n = ts_node_parent(n)) {
    uint32_t stack[256], depth = 0, kids = ts_node_child_count(n);
    BxSpan whole = span(n);
    // A string that is one token.
    if (!kids && whole.to - whole.from > 1 && whole.to <= len && memchr("\"'`", text[whole.from], 3) && text[whole.to - 1] == text[whole.from]
        && take_pair(whole.from, whole.to - 1, a, b, left, out)) return true;
    for (uint32_t i = 0; i < kids; i++) {
      BxSpan s = span(ts_node_child(n, i));
      if (s.to - s.from != 1 || s.from >= len) continue;
      if (depth && partner(text[stack[depth - 1]]) == text[s.from]) {
        uint32_t open = stack[--depth];
        if (take_pair(open, s.from, a, b, left, out)) return true;
      } else if (partner(text[s.from]) && depth < 256) stack[depth++] = s.from;
    }
  }
  return false;
}
