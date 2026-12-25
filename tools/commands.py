#!/usr/bin/env python3
"""Write src/commands.blood from the source. A command is any `fn name(mut e: Editor) {`, `needs` aside, that is
neither `pub` nor `priv`; the `///` line above it is its help text."""
import pathlib, re
src = pathlib.Path(__file__).parent.parent / "src"
found = {}
for path in sorted(src.glob("*.blood")):
    if path.name == "commands.blood" or path.name.endswith("_tests.blood"): continue
    for m in re.finditer(r"((?:^///.*\n)*)^fn ([a-z0-9_]+)\(mut e: Editor\)(?: needs \{ Ts \})? \{", path.read_text(), re.M):
        found[m[2]] = " ".join(line[3:].strip() for line in m[1].splitlines())
names = sorted(found)
out = ['namespace bx', '', '// Written by tools/commands.py; do not edit.', '',
       '/// Every command: what keys, `:` and the command palette run. A command only changes the',
       '/// editor; reading files and running programs is asked for through `Editor.jobs`.',
       f'pub const COMMANDS: [(str, str); {len(names)}] = [']
out += [f'    ("{n}", "{found[n].replace(chr(92), chr(92)*2).replace(chr(34), chr(92)+chr(34))}"),' for n in names]
out += [']', '', 'pub fn run_command(mut e: Editor, id: u32) needs { Ts } {', '    match id {']
out += [f'        {i} => {n}(mut e)' for i, n in enumerate(names)]
out += ['        _ => {}', '    }', '}', '', 'pub fn find_command(name: str) -> Option<u32> {', '    let lo: u64 = 0',
        '    let hi: u64 = COMMANDS.len()', '    while lo < hi {', '        let mid = (lo + hi) / 2',
        '        if COMMANDS[mid].0 == name { return .Some(mid.to_u32()) }',
        '        if COMMANDS[mid].0 < name { lo = mid + 1 } else { hi = mid }', '    }', '    .None', '}', '']
typed = []
for path in sorted(src.glob("*.blood")):
    for m in re.finditer(r"^/// :(\S+?)((?: \S+)*?) - (.*)\nfn (ex_[a-z_]+)\(", path.read_text(), re.M):
        name, *others = m[1].split("|") if m[1] != "pipe||" else ["pipe", "|"]
        typed.append((name, " ".join(others), m[2].strip(), m[3], m[4]))
typed.sort()
typed_names = []
for i, (a, b, _, _, _) in enumerate(typed):
    typed_names.append((a, i))
    for alias in b.split():
        typed_names.append((alias, i))
typed_names.sort()
out += ['/// Every `:` command: name, other names, usage and help. `!` in the usage means it can be forced;',
        '/// `...` that it takes the rest of the line as it is.',
        f'const TYPED: [(str, str, str, str); {len(typed)}] = [']
out += [f'    ("{a}", "{b}", "{c}", "{d}"),' for a, b, c, d, _ in typed]
out += [']', '', f'const TYPED_NAMES: [(str, u32); {len(typed_names)}] = [']
out += [f'    ("{n}", {i}),' for n, i in typed_names]
out += [']', '', 'pub fn run_typed(mut e: Editor, id: u32, a: Args) needs { Ts } {', '    match id {']
out += [f'        {i} => {t[4]}(mut e, a)' for i, t in enumerate(typed)]
out += ['        _ => {}', '    }', '}', '', 'pub fn find_typed(name: str) -> Option<u32> {',
        '    if name.is_empty() { return .None }',
        '    let lo: u64 = 0', '    let hi: u64 = TYPED_NAMES.len()',
        '    while lo < hi {', '        let mid = (lo + hi) / 2',
        '        if TYPED_NAMES[mid].0 == name { return .Some(TYPED_NAMES[mid].1) }',
        '        if TYPED_NAMES[mid].0 < name { lo = mid + 1 } else { hi = mid }', '    }',
        '    .None', '}', '']
(src / "commands.blood").write_text("\n".join(out))
print(len(names), "commands,", len(typed), "typed")
bound = set(re.findall(r"^[nsi]+ \S+ (\w+)$", (src / "keymap.blood").read_text(), re.M))
if bound - set(names): raise SystemExit(f"bound to no command: {sorted(bound - set(names))}")
