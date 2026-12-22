# Bleedhex design

Each entry is a decision and the measurement behind it. Unless noted, numbers
come from an Apple M4 with 16 GB, macOS 27.2, Blood 0.0.19.

## Reference: hx2 at 4738a4e

Built with Rust 1.90 in 2m16s (`--profile opt`). Results on this Mac:

- 177 of 177 keystroke tests pass. They are the reference for behavior.
- Two tests fail:
  - `key_encoder_respects_legacy_vs_kitty_and_decckm`: `Alt-b` in the embedded
    terminal sends `b` instead of `Esc b` on macOS. A real bug. Do not copy it.
  - `test_coding_newline_indents`: `NoRootConfig`. The test cannot load one
    language's config. Not an editor bug.
- `scripts/grammars.sh` builds nothing on macOS and still reports success. BSD
  `xargs -I` turns the tabs in its input into spaces. With the tabs kept, all
  75 grammars build.
- Unit tests need `integration` off and keystroke tests need it on. With one
  setting for both, ten unit tests fail for no real reason.

## 1. Syntax: the C tree-sitter library

Blood's `tree_sitter` package and the C library (0.26.9), both called from
Blood. "Kept" is the share of highlight spans within 30 lines of a half-typed
line that stay correct. It is the median over 60 random places.

| | C library | Blood package |
| --- | --- | --- |
| Python, Rust, TypeScript, Markdown, Blood | all parse | none: needs external scanners |
| C, error-free files: same tree as the C library | - | 9 of 9 |
| C, 69 KB: full parse | 3.8 ms | 1.0 ms |
| C, 69 KB: reparse after one letter, median / p99 | 82 / 505 µs | 10 / 923 µs |
| C, half-typed `if (x`, `foo(a,`, `struct p {`, `int y =`, `"abc`: kept | 98-100% | 50-53% |
| C, real file with macros the grammar rejects: spans found | 18,605 | 7,320 |
| Adding a language | compile `parser.c` and `scanner.c` | convert `parser.c` to `.bstb`, port the scanner, fork the package |

The Blood package is faster on valid code. It loses the rest of the file as
soon as a line is unfinished, and an editor shows unfinished lines most of the
time. Look again when it has cost-based error recovery and pluggable scanners.

`TSNode` passes by value between Blood and C, so the binding needs no C shim.
