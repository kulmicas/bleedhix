// Written by tools/assets.py; do not edit. 04df88f8f2fd2fbe
#include <stdint.h>
#include <string.h>

#ifdef __APPLE__
#define SECTION ".section __TEXT,__const\n"
#define SYM(n) "_" #n
#else
#define SECTION ".section .rodata\n"
#define SYM(n) #n
#endif
#define FILE_DATA(n, path) \
  __asm__(SECTION ".globl " SYM(bx_a##n) "\n" SYM(bx_a##n) ":\n.incbin \"" path "\"\n" \
          ".globl " SYM(bx_z##n) "\n" SYM(bx_z##n) ":\n.byte 0\n.text\n"); \
  extern const uint8_t bx_a##n[], bx_z##n[];

FILE_DATA(0, "guide.md")
FILE_DATA(1, "languages.toml")
FILE_DATA(2, "queries/LICENSE")
FILE_DATA(3, "queries/_javascript/highlights.scm")
FILE_DATA(4, "queries/_jsx/highlights.scm")
FILE_DATA(5, "queries/_jsx/textobjects.scm")
FILE_DATA(6, "queries/_typescript/highlights.scm")
FILE_DATA(7, "queries/_typescript/textobjects.scm")
FILE_DATA(8, "queries/bash/highlights.scm")
FILE_DATA(9, "queries/bash/injections.scm")
FILE_DATA(10, "queries/bash/textobjects.scm")
FILE_DATA(11, "queries/blood/highlights.scm")
FILE_DATA(12, "queries/blood/textobjects.scm")
FILE_DATA(13, "queries/c/highlights.scm")
FILE_DATA(14, "queries/c/injections.scm")
FILE_DATA(15, "queries/c/textobjects.scm")
FILE_DATA(16, "queries/cpp/highlights.scm")
FILE_DATA(17, "queries/cpp/injections.scm")
FILE_DATA(18, "queries/cpp/textobjects.scm")
FILE_DATA(19, "queries/css/highlights.scm")
FILE_DATA(20, "queries/css/injections.scm")
FILE_DATA(21, "queries/css/textobjects.scm")
FILE_DATA(22, "queries/ecma/highlights.scm")
FILE_DATA(23, "queries/ecma/injections.scm")
FILE_DATA(24, "queries/ecma/textobjects.scm")
FILE_DATA(25, "queries/go/highlights.scm")
FILE_DATA(26, "queries/go/injections.scm")
FILE_DATA(27, "queries/go/textobjects.scm")
FILE_DATA(28, "queries/html/highlights.scm")
FILE_DATA(29, "queries/html/injections.scm")
FILE_DATA(30, "queries/html/textobjects.scm")
FILE_DATA(31, "queries/javascript/highlights.scm")
FILE_DATA(32, "queries/javascript/injections.scm")
FILE_DATA(33, "queries/javascript/textobjects.scm")
FILE_DATA(34, "queries/json/highlights.scm")
FILE_DATA(35, "queries/json/injections.scm")
FILE_DATA(36, "queries/json/textobjects.scm")
FILE_DATA(37, "queries/jsx/highlights.scm")
FILE_DATA(38, "queries/jsx/injections.scm")
FILE_DATA(39, "queries/jsx/textobjects.scm")
FILE_DATA(40, "queries/lua/highlights.scm")
FILE_DATA(41, "queries/lua/injections.scm")
FILE_DATA(42, "queries/lua/textobjects.scm")
FILE_DATA(43, "queries/markdown.inline/highlights.scm")
FILE_DATA(44, "queries/markdown.inline/injections.scm")
FILE_DATA(45, "queries/markdown/highlights.scm")
FILE_DATA(46, "queries/markdown/injections.scm")
FILE_DATA(47, "queries/python/highlights.scm")
FILE_DATA(48, "queries/python/injections.scm")
FILE_DATA(49, "queries/python/textobjects.scm")
FILE_DATA(50, "queries/rust/highlights.scm")
FILE_DATA(51, "queries/rust/injections.scm")
FILE_DATA(52, "queries/rust/textobjects.scm")
FILE_DATA(53, "queries/toml/highlights.scm")
FILE_DATA(54, "queries/toml/injections.scm")
FILE_DATA(55, "queries/toml/textobjects.scm")
FILE_DATA(56, "queries/tsx/highlights.scm")
FILE_DATA(57, "queries/tsx/injections.scm")
FILE_DATA(58, "queries/tsx/textobjects.scm")
FILE_DATA(59, "queries/typescript/highlights.scm")
FILE_DATA(60, "queries/typescript/injections.scm")
FILE_DATA(61, "queries/typescript/textobjects.scm")
FILE_DATA(62, "queries/yaml/highlights.scm")
FILE_DATA(63, "queries/yaml/injections.scm")
FILE_DATA(64, "queries/yaml/textobjects.scm")
FILE_DATA(65, "themes/aura-dark.toml")
FILE_DATA(66, "themes/blood-light.toml")
FILE_DATA(67, "themes/blood.toml")
FILE_DATA(68, "themes/catppuccin-latte.toml")
FILE_DATA(69, "themes/catppuccin-mocha.toml")
FILE_DATA(70, "themes/flexoki-dark.toml")
FILE_DATA(71, "themes/flexoki-light.toml")
FILE_DATA(72, "themes/gruvbox-dark.toml")
FILE_DATA(73, "themes/gruvbox-light.toml")
FILE_DATA(74, "themes/heisenberg.toml")
FILE_DATA(75, "themes/licenses/aura.LICENSE")
FILE_DATA(76, "themes/licenses/catppuccin.LICENSE")
FILE_DATA(77, "themes/licenses/rose-pine.LICENSE")
FILE_DATA(78, "themes/rose-pine-dawn.toml")
FILE_DATA(79, "themes/rose-pine.toml")

static const struct { const char *name; const uint8_t *from, *to; } files[] = {
  {"guide.md", bx_a0, bx_z0},
  {"languages.toml", bx_a1, bx_z1},
  {"queries/LICENSE", bx_a2, bx_z2},
  {"queries/_javascript/highlights.scm", bx_a3, bx_z3},
  {"queries/_jsx/highlights.scm", bx_a4, bx_z4},
  {"queries/_jsx/textobjects.scm", bx_a5, bx_z5},
  {"queries/_typescript/highlights.scm", bx_a6, bx_z6},
  {"queries/_typescript/textobjects.scm", bx_a7, bx_z7},
  {"queries/bash/highlights.scm", bx_a8, bx_z8},
  {"queries/bash/injections.scm", bx_a9, bx_z9},
  {"queries/bash/textobjects.scm", bx_a10, bx_z10},
  {"queries/blood/highlights.scm", bx_a11, bx_z11},
  {"queries/blood/textobjects.scm", bx_a12, bx_z12},
  {"queries/c/highlights.scm", bx_a13, bx_z13},
  {"queries/c/injections.scm", bx_a14, bx_z14},
  {"queries/c/textobjects.scm", bx_a15, bx_z15},
  {"queries/cpp/highlights.scm", bx_a16, bx_z16},
  {"queries/cpp/injections.scm", bx_a17, bx_z17},
  {"queries/cpp/textobjects.scm", bx_a18, bx_z18},
  {"queries/css/highlights.scm", bx_a19, bx_z19},
  {"queries/css/injections.scm", bx_a20, bx_z20},
  {"queries/css/textobjects.scm", bx_a21, bx_z21},
  {"queries/ecma/highlights.scm", bx_a22, bx_z22},
  {"queries/ecma/injections.scm", bx_a23, bx_z23},
  {"queries/ecma/textobjects.scm", bx_a24, bx_z24},
  {"queries/go/highlights.scm", bx_a25, bx_z25},
  {"queries/go/injections.scm", bx_a26, bx_z26},
  {"queries/go/textobjects.scm", bx_a27, bx_z27},
  {"queries/html/highlights.scm", bx_a28, bx_z28},
  {"queries/html/injections.scm", bx_a29, bx_z29},
  {"queries/html/textobjects.scm", bx_a30, bx_z30},
  {"queries/javascript/highlights.scm", bx_a31, bx_z31},
  {"queries/javascript/injections.scm", bx_a32, bx_z32},
  {"queries/javascript/textobjects.scm", bx_a33, bx_z33},
  {"queries/json/highlights.scm", bx_a34, bx_z34},
  {"queries/json/injections.scm", bx_a35, bx_z35},
  {"queries/json/textobjects.scm", bx_a36, bx_z36},
  {"queries/jsx/highlights.scm", bx_a37, bx_z37},
  {"queries/jsx/injections.scm", bx_a38, bx_z38},
  {"queries/jsx/textobjects.scm", bx_a39, bx_z39},
  {"queries/lua/highlights.scm", bx_a40, bx_z40},
  {"queries/lua/injections.scm", bx_a41, bx_z41},
  {"queries/lua/textobjects.scm", bx_a42, bx_z42},
  {"queries/markdown.inline/highlights.scm", bx_a43, bx_z43},
  {"queries/markdown.inline/injections.scm", bx_a44, bx_z44},
  {"queries/markdown/highlights.scm", bx_a45, bx_z45},
  {"queries/markdown/injections.scm", bx_a46, bx_z46},
  {"queries/python/highlights.scm", bx_a47, bx_z47},
  {"queries/python/injections.scm", bx_a48, bx_z48},
  {"queries/python/textobjects.scm", bx_a49, bx_z49},
  {"queries/rust/highlights.scm", bx_a50, bx_z50},
  {"queries/rust/injections.scm", bx_a51, bx_z51},
  {"queries/rust/textobjects.scm", bx_a52, bx_z52},
  {"queries/toml/highlights.scm", bx_a53, bx_z53},
  {"queries/toml/injections.scm", bx_a54, bx_z54},
  {"queries/toml/textobjects.scm", bx_a55, bx_z55},
  {"queries/tsx/highlights.scm", bx_a56, bx_z56},
  {"queries/tsx/injections.scm", bx_a57, bx_z57},
  {"queries/tsx/textobjects.scm", bx_a58, bx_z58},
  {"queries/typescript/highlights.scm", bx_a59, bx_z59},
  {"queries/typescript/injections.scm", bx_a60, bx_z60},
  {"queries/typescript/textobjects.scm", bx_a61, bx_z61},
  {"queries/yaml/highlights.scm", bx_a62, bx_z62},
  {"queries/yaml/injections.scm", bx_a63, bx_z63},
  {"queries/yaml/textobjects.scm", bx_a64, bx_z64},
  {"themes/aura-dark.toml", bx_a65, bx_z65},
  {"themes/blood-light.toml", bx_a66, bx_z66},
  {"themes/blood.toml", bx_a67, bx_z67},
  {"themes/catppuccin-latte.toml", bx_a68, bx_z68},
  {"themes/catppuccin-mocha.toml", bx_a69, bx_z69},
  {"themes/flexoki-dark.toml", bx_a70, bx_z70},
  {"themes/flexoki-light.toml", bx_a71, bx_z71},
  {"themes/gruvbox-dark.toml", bx_a72, bx_z72},
  {"themes/gruvbox-light.toml", bx_a73, bx_z73},
  {"themes/heisenberg.toml", bx_a74, bx_z74},
  {"themes/licenses/aura.LICENSE", bx_a75, bx_z75},
  {"themes/licenses/catppuccin.LICENSE", bx_a76, bx_z76},
  {"themes/licenses/rose-pine.LICENSE", bx_a77, bx_z77},
  {"themes/rose-pine-dawn.toml", bx_a78, bx_z78},
  {"themes/rose-pine.toml", bx_a79, bx_z79},
};

// The size of a built-in file, or -1. Copies it when it fits in `into`.
int64_t bx_asset(const uint8_t *name, uint64_t n, uint8_t *into, uint64_t room) {
  for (uint64_t i = 0; i < sizeof files / sizeof *files; i++) {
    if (strlen(files[i].name) != n || memcmp(files[i].name, name, n)) continue;
    uint64_t size = (uint64_t)(files[i].to - files[i].from);
    if (size <= room) memcpy(into, files[i].from, size);
    return (int64_t)size;
  }
  return -1;
}
