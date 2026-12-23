# What hx2 added, and what happens to it

Source: the 30 commits in `5fca842..4738a4e` of kulmicas/hx2. A feature counts
if it still exists at `4738a4e`, or if a commit in the range added it and a
later one removed it.

**Keep** means same behavior. **Improve** means same job, changed behavior or
design. **Drop** means it does not come over.

M1 is the first milestone (edit Bleedhix in Bleedhix). M2 is the embedded terminal and
what is left of your own features.

## Embedded terminal

| Feature | Commits | Verdict | When | Reason |
| --- | --- | --- | --- | --- |
| `:terminal` / `:vterminal` open a shell or command in a split | 3a449ba, 4529620 | keep | M2 | Used through `space x t` and `space x v`. |
| Terminal is a buffer: switching away keeps the shell running | 3ab7fdf | keep | M2 | One buffer list covers files and shells. |
| Terminal mode with its own keymap | 3ab7fdf | keep | M2 | A mode is the simplest way to say "keys go to the program". |
| `Alt-h/j/k/l` move between splits, in and out of terminals | 73f453a | keep | M1 | Works on all splits, so it lands with splits. |
| `Ctrl-\` menu: h/j/k/l, n, v, s, q, literal `Ctrl-\` | 3a449ba, 73f453a | keep | M2 | macOS terminals often do not send Alt. |
| Each terminal remembers typing or browsing | 73f453a | keep | M2 | Focus returns to what you were doing. |
| Scrollback opens as a normal buffer for search and yank | 3a449ba | improve | M2 | hx2 copies the whole scrollback on every switch. Bleedhix copies it once, on `Ctrl-\ n`. |
| Wheel and `Shift-PageUp/Down` scroll; label shows distance | e5f996b | keep | M2 | |
| Wheel goes to the program when it asked for the mouse | e5f996b, 76e0c2d | keep | M2 | vim, htop and less need it. |
| Shell closes its split on exit; a one-off command leaves its output | 3a449ba | keep | M2 | |
| OSC 52 clipboard fallback | 4529620 | keep | M2 | Copying over SSH depends on it. |
| OSC 9;4 progress, OSC 7501 status, `rex focus` at the edge | 4529620 | keep | M2 | You use Rex. Active only when `REX_BLOCK` is set, so it costs nothing elsewhere. |

## Build and run

Dropped on 2026-12-23: you never used `:build`, `:run` or `:rerun`. `Ctrl-r` runs
`./run.sh`, language servers show most errors, and the terminal shows the rest.

| Feature | Commits | Verdict | When | Reason |
| --- | --- | --- | --- | --- |
| `:build` finds the build command by project file | 37185da, c885f80 | drop | | |
| `:build` opens a `build.sh` template when there is nothing to build | 4738a4e | drop | | |
| Build runs in a bottom split and focus stays in the code | 37185da | drop | | |
| Clean, silent builds close their split | 91ca862 | drop | | |
| Status line: duration, errors, warnings | 8b27e54 | drop | | |
| Build errors become diagnostics in the files they name | 8b27e54, c885f80 | drop | | |
| Hide a build error the language server already shows | 8b27e54 | drop | | |
| `gf` on `path:line:col`; opens beside build output, not over it | 8b27e54 | keep | M1 | Needed for grep output and compiler errors anyway. |
| `:run` picks a `#!` script, with its opening comment as a summary | 8b27e54 | drop | | |
| `:rerun` | 8b27e54 | drop | | |
| `space x` menu | 8b27e54 | improve | M2 | Only opens terminals: `t` below, `v` beside. |
| clangd "no flags" tip | 8b27e54, 4738a4e | keep | M2 | One-time and short. It explains made-up "file not found" errors. |

## Editor and language servers

| Feature | Commits | Verdict | When | Reason |
| --- | --- | --- | --- | --- |
| `Esc` in the completion menu | 17d86e5, 724e64a | drop | | The extra `Esc` existed only for a waiting Copilot suggestion. One `Esc` closes the menu and leaves insert mode. |
| `:lsp-restart` clears old diagnostics | 37185da | keep | M1 | |
| Newline indentation around half-typed code | 350d8d5 | keep | M1 | This is a parser recovery fix, so it is a test case for experiment 1. |
| Project config in `.helix/` applies without a global one | 37185da | improve | M1 | Same rule, but the folder is `.bleedhix/`. |
| Inline diagnostics (`[editor.inline-diagnostics]`) | config, not a commit | keep | M1 | From Helix, but your config sets it. |

## Look and reload

| Feature | Commits | Verdict | When | Reason |
| --- | --- | --- | --- | --- |
| `SIGUSR1` reloads config, `SIGUSR2` reloads the theme | 76e0c2d, 3190871 | improve | M2 | One signal, `SIGUSR1`, reloads both. Loading is fast enough that the split is not needed. |
| Omarchy theme hook | 76e0c2d | keep | M2 | Linux only. One file in the installer. |
| 19 themes | b875051 | improve | M1 | Start with `aura-dark`, the one you use. Theme files stay in Helix's format, so any theme can be dropped in. |

## Distribution

| Feature | Commits | Verdict | When | Reason |
| --- | --- | --- | --- | --- |
| Own config, cache and data folders | b85318d | keep | M1 | `~/.config/bleedhix`, `~/.cache/bleedhix`. |
| `install.sh`, and uninstall | b85318d | improve | M2 | One binary with grammars, queries and theme built in. No runtime folder to copy. |
| `release.sh` | b85318d, 791826d | drop | | Nothing is published yet. |
| Grammars fetched and built by a script | 4738a4e | improve | M1 | Grammars are pinned, vendored and linked in. |
| Shell completions, desktop entry | b85318d, 76e0c2d | drop | | `bx FILE` needs neither. |

## Removed

| Feature | Commits | Verdict | Reason |
| --- | --- | --- | --- |
| Copilot: suggestions, sign-in, `space x c`, `Tab`/`Ctrl-l`/`Ctrl-f` | 9949457, 4056ec8, 54ccfb7, 3190871 | drop | You ruled it out. `Tab` becomes plain smart-tab again. |
| `:build-setup` and `:lsp-settings` menus | 37185da, 6c6f030 | drop | hx2 already removed them in 4738a4e. |
| CI removal, crate reshuffles, dependency pruning, docs | e49209c, b875051, ed9da1e, 09e7b53, 8767997, 202bb84, e0e5b5b, 13fee42, bca9606, 4738a4e | n/a | These are about hx2's own code, not features. |
