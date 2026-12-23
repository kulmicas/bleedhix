# Handoff, 2026-12-23

Bleedhix (`bx`) is a modal terminal editor in Blood that replaces the user's Rust editor hx2.
hx2 shows what they use and how it behaves, not how to build it. Look for smaller, faster designs.

- `DESIGN.md`: each decision with its measurement, Blood's problems, results, Linux.
- `FEATURES.md`: every hx2 feature with keep, improve or drop.

## Where it stands

The first milestone, the editor itself, works and is committed. Nobody has used it for a real day
of work yet, so take the user's reports of wrong keys or screens before new work.

The user is taking a break. Start the next piece when they come back.

## Next: the embedded terminal

The user loves this feature. `FEATURES.md` lists what it must do under "Embedded terminal".
`:build`, `:run`, `:rerun` and the script runner are dropped; do not build them.

Decided and measured already (DESIGN.md, 4 and 5): libghostty-vt 1.0.2 behind a small C file,
Blood's `pty` package, and the one `poll` loop in `src/main.blood`.

`.ref/keep/terminal/live` is a working prototype: a shell in a pty, drawn through ghostty.

    cd .ref/keep/terminal/live && ~/.blood/bin/blood build -o live.out && ./live.out

- `ghostty.c` and `gvt.blood` are the whole binding (199 + 27 lines). Start from them.
- `../rec`, `../py`: recordings of vim, htop and a build log, and the scripts that compare with tmux.
- `../../one-loop`: a flooding terminal, a build and a stuck server in one loop, and its timing.

Order I would take:

1. Vendor the library. The macOS arm64 one is ready: 2.8 MB stripped, about 1 MB in git, plus
   0.6 MB of headers. Linux x86-64 and arm64 must be built with Zig 0.17, which is not installed;
   `.ref/hx2/scripts/fetch-libghostty-vt.sh` has the commands and checksums. **Tell the user what
   it adds to the repo and the binary before committing it.** Include its license and a rebuild
   script. A normal build must need neither Zig nor a download.
2. A terminal in a split that takes keys, resizes and closes. `Doc` and `View` are in
   `src/editor.blood`, splits in `src/pane.blood`, drawing in `src/draw.blood`.
3. `Ctrl-\` menu, scrollback as a normal buffer, `gf` on its output, mouse, OSC 52, Rex.
4. Prove it in tmux with vim and htop inside bx, and time typing while a terminal floods.

Known traps: ghostty turns Option-as-Alt off on every `key_encoder_set_from_terminal`, so set it
after (hx2 has this bug). Emoji of several characters need mode 2027.

The binary is 19.86 MB against a target of 20, so the library will pass it. Report that as a miss.

Smaller things left: `SIGUSR1` reload, the Omarchy theme hook, an installer, the clangd tip.

## Waiting for the user

I went ahead with these picks. The user has seen them twice and not answered; do not treat them
as confirmed.

1. Languages: the 15 in `runtime/languages.toml`.
2. Keys: hx2's, without Copilot.
3. Config: hx2's format, read from hx2's folder until `~/.config/bleedhix` exists.
4. License: MPL-2.0, with anything from Helix in its own folder. There is no LICENSE file yet.

`art/` holds the user's logo files, uncommitted. If they ask for a README: very minimal, no filler.

## Rules from the user

- Do not push or create a GitHub repo until they say so. Small working commits.
- For each design choice, measure, recommend one, carry on. Keep DESIGN.md short.
- When Blood gets in the way, make a tiny example in `tests/blood/` and tell them if it changes
  the design. Do not work around it quietly.
- Never lose data. Report misses as plainly as hits.

## Commands

Blood 0.0.19 is at `~/.blood/bin/blood`, not on PATH. Load the `blood` skill first.

    blood build -o build/bx                      # under a minute from nothing
    blood check && blood lint
    blood test --timeout=300                     # 24 tests, 825 hx2 keystroke cases among them
    python3 tests/live.py build/bx               # real servers in tmux; 6 of 6 ok
    python3 tests/safety/run.py build/bx         # 74 broken saves, 0 bad
    python3 tests/flood/run.py build/bx .ref/keep/measure/mid.c

- `blood lint` exits 1 today: four accepted style warnings (`empty_catch_swallow` three times,
  `clone_in_loop` once) and a list of advice. Look only for new ones.
- `tests/live.py typescript` needs `TSSERVER=` set to a `typescript/lib` folder; the user's path is
  in `~/.config/hx2/languages.toml`.
- `build/hx2-differences.txt` must be empty after the tests. Meant differences go in
  `tests/hx2/intended.txt`.
- New commands: `python3 tools/commands.py`. New needs: `python3 tools/needs.py ~/.blood/bin/blood`.
  Changes in `runtime/`: `python3 tools/assets.py`.
- Speed against hx2: `tools/measure.py`. hx2 is built at `.ref/hx2/target/opt/hx2` and needs
  `HELIX_RUNTIME=.ref/hx2/runtime`.
- Linux binary, from this Mac: `BLOOD_CC=$PWD/.ref/keep/linux/cc blood build --target
  x86_64-unknown-linux-gnu -o build/bx-linux`. It needs glibc 2.42 or newer. For the tests, use
  `tools/tests_as_program.py`.

`.ref/` is ignored by git and exists only on this Mac.

## Blood, learned the hard way

- `provide` works only in `main` or a test, so whatever reaches the parser says `needs { Ts }`.
- Never store a closure in `Editor` (`tests/blood/closure-then-move.md`). A command is a number.
- A bound value cannot be `mut`: take it with `std.mem.take`, change it, put it back.
- No view of `e.docs[d].text` may live across a call that takes `mut e`.
- Names are unique across the whole namespace, private ones too.
- `blood lsp` has no completion, references, rename or formatting.
- The Mac test runner hid a crash that Linux showed (SIGPIPE). Test the real program too.

## tmux, when driving bx

Send `Escape` on its own. A trailing `;` in `send-keys -l` is eaten; write `\;`. Backspace is
`BSpace`. Use a socket of your own (`-L name`) and kill only that.
