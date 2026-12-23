# Bleedhix design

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

## 2. Text: one flat buffer and an array of line starts

Prototypes of three stores, same edits, random source-like text. Every one
gave back the original bytes after undo. Times in µs unless noted.

| | Flat | Piece table | Rope (treap of 1 KB chunks) |
| --- | --- | --- | --- |
| 100 KB: insert one letter, median / p99 | 0.7 / 1.5 | 0.2 / 0.5 | 0.1 / 0.2 |
| 100 KB: 1,000 cursors type / undo | 27 / 29 | 1,057 / 1,585 | 77 / 77 |
| 100 MB: load | 33-38 ms | 3 ms | 33 ms |
| 100 MB: insert one letter, median / p99 | 1.3-1.5 / 2.9-3.3 ms | 0.002 / 0.004 ms | 0.001 / 0.001 ms |
| 100 MB: 1,000 cursors type / undo | 9-17 / 11-32 ms | 3 / 2 ms | 0.6 / 0.2 ms |
| 100 MB: whole text as one slice, for the parser and search | free | 6 ms | 17 ms |
| 100 MB: memory over the file | 13 MB | 0 MB | 40 MB |
| Prototype lines | 90 | 92 | 166 |

Flat loses only on huge files, and there an edit still takes about 3 ms. In
return the parser, regex search, saving and language servers all read the text
directly, with no copy and no chunk edges to handle. Offsets are 32-bit, so
the limit is 4 GB. The piece table's cursor numbers use a plain list of
pieces; a tree would fix them and cost more code than the rope.

## 3. Screen: draw straight onto the `terminal` package

One editor scene (160x50, two splits, gutters, coloured text, status lines, a
completion popup) drawn three ways. Times run from the keypress reaching the
program to the finished output bytes, median / p99 of 2,000. No real terminal
was involved.

| | `terminal` only | `tui` | `tui`, text on a canvas |
| --- | --- | --- | --- |
| Type a letter | 34 / 43-64 µs | 86 / 122 µs | 42 / 68-96 µs |
| Scroll a line | 50 / 64 µs | 104 / 146-179 µs | 58 / 92-97 µs |
| Bytes sent: type, scroll | 67, 2,325 | 69, 2,351 | 61, 2,350 |
| Binary | 334 KB | 581 KB (both modes) | |
| Lines to draw the scene | 57 with its test loop | 88 with both modes and its test loop | |

All three are too fast to feel. The bytes match because `tui` uses the same
grid and encoder. `tui` adds 12,000 lines of layout, focus and mouse handling
for an editor whose layout is a tree of splits and one popup.

## 4. Embedded terminal: libghostty-vt 1.0.2

Both emulators ran from Blood on the same recordings: vim, htop 3.5.3 and a
4.9 MB coloured compiler log, on a 120x40 screen.

| | libghostty-vt | Blood `vt` |
| --- | --- | --- |
| Cells that differ from tmux on vim, htop, build log | 0 | 0 |
| Random output, shrunken disagreements: tmux sides with | 16 | 9 |
| 4.9 MB log | 8.9-9.2 ms | 5.7 ms |
| Read the whole screen, median | 22 µs | 17-18 µs |
| Memory after the log | 18 MB | 18 MB |
| Test program | 1,482 KB | 1,078 KB |
| Binding we maintain | 199 lines of C, 27 of Blood | none |
| Added to the repo per platform | 2.8 MB stripped, about 1 MB in git, plus 0.6 MB of headers | nothing |

tmux sided with neither in 31 of the 60 shrunken cases, and with both in 4.
Resets, emoji and resizes were left out of that count. `vt` keeps separate tab
stops for the alternate screen and mishandles a tab at the right edge. It is
leaner but not at least as correct, so ghostty stays. This is close: `vt` is
faster and free to carry, so look again once those two bugs are fixed.

The binding is C, compiled against ghostty's headers, so the compiler checks
every constant and struct. hx2 copies them by hand into 934 lines of Rust.

- hx2's `Alt-b` bug: `ghostty_key_encoder_set_from_terminal` turns Option-as-Alt
  off on every call. Setting it afterwards sends `Esc b`.
- Emoji made of several characters need mode 2027, which ghostty leaves off.
- Remove debug symbols before vendoring: 12.5 MB becomes 2.8 MB and still links.
- Open: the Linux libraries must be built with Zig 0.17. Only macOS is ready.

## 5. Concurrency: one thread, one `poll`

The loop waits on the keyboard and every child at once. Keys are handled
first. Each other source gets one read of at most 64 KB per turn, then keys
are checked again. Output redraws at most every 8 ms; a key redraws at once.
Writes to children never block: they queue. There are no locks or threads.

Time from writing a key to a pty until its finished frame comes back, 400 keys:

| Load | Median | p99 | Max |
| --- | --- | --- | --- |
| None | 0.29 ms | 0.80 ms | 1.1 ms |
| Language server that never reads; 1.6 MB queued | 0.30 ms | 0.95 ms | 1.5 ms |
| Build printing 9.3 GB during the run | 0.07 ms | 0.12 ms | 0.2 ms |
| Terminal flood through ghostty, 84 MB | 0.07 ms | 0.26 ms | 1.3 ms |
| All three, two runs | 0.08 ms | 0.29-0.35 ms | 2.0, 17.9 ms |

The 17.9 ms is one key in 800; its cause is unknown. Idle is slower than
loaded, probably because the CPU has gone to sleep between keys.

Anything slow that is not I/O (walking a tree, searching files, parsing a huge
file) must run in slices or on a worker, or it blocks this loop.

## Smaller decisions

- **Commands change the editor and nothing else.** Files, programs and the
  clipboard are asked for through a job queue that the loop works off. Keystroke
  tests therefore run the real commands without a terminal.
- **`src/commands.blood` is generated** from the functions themselves
  (`tools/commands.py`), so a command, its `:` name and its help cannot drift.
- **Saving** writes a new file beside the old one and renames it. Symlinks are
  followed. Hard links and folders we may not write are saved in place, with the
  old text kept in `~/.local/state/bleedhix` until the write is done.
- **Undo** keeps edits, not copies. Typing at any number of cursors grows one
  step; before that, undoing 100 letters in a 100 MB file took 200 ms, now 13.
- **Language servers** run in the same loop. Questions carry a deadline, and an
  answer that opens a list or jumps is dropped if a key was pressed meanwhile.
  Edits are recorded as they happen and sent before the next question.
- **Git change marks** use our own line diff (Myers). Blood's `diff` package is
  11,500 lines and wants native callbacks.
- **Themes, queries and language settings** are linked in with `.incbin`, because
  Blood cannot embed a file. The program needs no runtime folder.
- **16 grammars are vendored**: 88 MB of generated C, 5.4 MB compressed in git,
  7 s to compile once.
- **Config** is hx2's format. `~/.config/bleedhix` is read first, else hx2's
  folder. A setting bx does not know is named on screen, not ignored.

## Where Blood gets in the way

Changes the design:

- `blood lsp` offers hover, definition, symbols, folding and diagnostics. It has
  no completion, references, rename or formatting, and used 634 MB on this
  source. In Blood files, bx completes from `workspace/symbol` and the words in
  open files instead. That knows names, not types.

Does not:

- `std.sys.IoChild` does not expose its descriptors, so one thread cannot wait
  on several children: `let c = spawn_io(..)?` gives nothing to pass to `poll`.
  A small C file starts children instead.
- `blood check` refuses `provide { std.sys.Host }` in any function but the
  package's entry, so everything that reaches the parser says `needs { Ts }`
  (`tools/needs.py` writes it).
- A closure called in a loop and then moved breaks the build:
  `tests/blood/closure-then-move.md`. No function values are stored.
- Blood's grammar gives one text two trees, depending on the edits before:
  `tests/blood/two-trees.md`. Colours are made equal for both; `A-o` may still
  stop at a different node.

## Targets, set before building

hx2 at 4738a4e, optimised build, aura-dark, language servers off, 120x40 pty,
Apple M4. Latency runs from writing the key to the first byte of the redraw.
Memory is macOS's physical footprint. A run counts only if the screen came back
in colour; an earlier set without grammars was thrown away.

| | hx2 | Target for bx |
| --- | --- | --- |
| Start, 45 KB C file, median | 45 ms | 25 ms |
| Start, 91 KB Rust file, median | 140 ms | 50 ms |
| Type, C file, median / p99 | 4.6 / 8.2 ms | 1.5 / 4 ms |
| Type, Rust file, median / p99 | 10.6 / 34.1 ms | 2 / 8 ms |
| Move down, Rust file, median / p99 | 0.5 / 2.8 ms | 0.5 / 2 ms |
| Start, 100 MB text file | 75 ms | 150 ms |
| Type, 100 MB text file, median / p99 | 0.8 / 2.8 ms | 3 / 6 ms |
| Memory, Rust file | 17 MB | 17 MB |
| Memory, 100 MB text file | 123 MB | 125 MB |
| Program | 11.8 MB, plus 54 MB for 75 grammars | 20 MB with 15 languages inside |
| Own code | 100,126 lines of Rust | 15,000 lines of Blood |
| Packages | 200 in Cargo.lock | 10 |

The 100 MB targets are looser than hx2 on purpose: decision 2 trades about
1.5 ms per edit at that size for simpler, faster ordinary files. hx2 shows a
100 MB Rust file without colours, and bx may do the same.

## Results

Same machine, files and settings, the two editors in turns, 4 rounds
(`tools/measure.py`). The machine was not idle: load 3 to 5. **Bold** misses its
target.

| | hx2 | bx | Target |
| --- | --- | --- | --- |
| Start, 45 KB C | 48.1 ms | 11.7 ms | 25 |
| Start, 91 KB Rust | 140.5 ms | 44.7 ms | 50 |
| Start, 100 MB text | 73.8 ms | 40.3 ms | 150 |
| Type, C, median / p99 | 4.53 / 8.03 ms | **2.10 / 4.29 ms** | 1.5 / 4 |
| Type, Rust, median / p99 | 10.26 / 29.20 ms | 1.85 / 3.26 ms | 2 / 8 |
| Type, 100 MB text, median / p99 | 0.77 / 2.59 ms | **4.16 / 9.51 ms** | 3 / 6 |
| Move down, Rust, median / p99 | 1.37 / 3.16 ms | **0.95 / 4.64 ms** | 0.5 / 2 |
| Undo: C, Rust, 100 MB | 8.5, 23.0, 1.3 ms | 1.2, 2.3, 11.1 ms | - |
| Memory: C, Rust, 100 MB | 12, 20, 124 MB | 4.8, 7.8, 114 MB | -, 17, 125 |
| Program | 11.8 MB + 54 MB of grammars | 19.9 MB | 20 MB |
| Own code | 100,126 lines | 9,800 Blood, 350 C, 1,200 tests | 15,000 |
| Packages | 200 | 7 | 10 |
| Vendored | - | tree-sitter 34,800 lines, scanners 6,500, generated parsers 2.9 million | - |

- Typing in C: about 0.75 ms of each key is tree-sitter recovering from the
  unfinished line. In a part of the file without an error a key takes 0.7 ms.
- Typing in 100 MB: each edit moves the rest of the flat buffer. Decision 2.
- Keys with a server sending 200 problems nonstop (`tests/flood`), until the
  typed character is drawn: median 1.10 ms against 0.72 ms quiet, p99 1.86
  against 2.00.

Checks: hx2's keystroke tests with no unlisted difference; 1,296 texts reached
by random edits, parsed the same as from nothing, and undone to the same bytes;
Unicode's grapheme tests; five real language servers in tmux (`tests/live.py`);
saves broken at every step, with no text lost (`tests/safety`).

### Against upstream Helix

Helix 25.07.1 from Homebrew, the latest release, measured the same way: our
aura-dark theme in both, language servers off, in turns, 3 rounds. The machine
was busier, load 5 to 7. Median / p99; **bold** is where Helix wins.

| | Helix | bx |
| --- | --- | --- |
| Start: 45 KB C, 91 KB Rust, 100 MB text | 23.6, 110.6, 72.2 ms | 11.3, 48.7, 51.3 ms |
| Type, C | 4.46 / 9.17 ms | 1.98 / 5.76 ms |
| Type, Rust | 10.45 / 33.08 ms | 1.69 / 5.18 ms |
| Type, 100 MB text | 0.77 / 4.07 ms | **4.66 / 11.47 ms** |
| Move down, C | 1.47 / 5.22 ms | 0.68 / 3.75 ms |
| Move down, Rust | 1.43 / 6.00 ms | 0.86 / 5.17 ms |
| Move down, 100 MB text | 0.82 / 4.01 ms | 0.27 / 1.26 ms |
| Undo: C, Rust, 100 MB | 7.0, 23.4, 0.9 ms | 1.2, 1.4, **7.5** ms |
| Memory: C, Rust, 100 MB | 11, 19, 126 MB | 3.9, 6.1, 114 MB |
| Program | 26.5 MB, plus 194 MB of grammars (245 files) | 19.9 MB, 16 grammars inside |

## Linux

Ubuntu 26.04, x86-64, glibc 2.43, on a 2-CPU VPS. Cross-compiled on the Mac,
since the server is too small to build on (`tools/tests_as_program.py` turns
the tests into one program).

- All 24 tests pass, the 825 keystroke cases among them. 78 broken saves lose
  nothing. Typing takes 0.40 ms median, 0.81 p99; with the flooding server 2.32
  and 4.03.
- It found a bug on both systems: writing to a program that had stopped reading
  (`|head`, a crashed language server) killed bx with SIGPIPE, unsaved text and
  all. Now that write fails and bx goes on. `tests/live.py hangup` checks it.
- **Untested:** arm64, real language servers on Linux, and building there.
