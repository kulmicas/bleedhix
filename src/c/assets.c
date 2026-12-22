// Written by tools/assets.py; do not edit. 4e32d55b7041b147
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

FILE_DATA(0, "themes/aura-dark.toml")
FILE_DATA(1, "themes/licenses/aura.LICENSE")

static const struct { const char *name; const uint8_t *from, *to; } files[] = {
  {"themes/aura-dark.toml", bx_a0, bx_z0},
  {"themes/licenses/aura.LICENSE", bx_a1, bx_z1},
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
