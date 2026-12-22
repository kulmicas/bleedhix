#!/usr/bin/env python3
"""Write src/commands.blood from the source. A command is any `fn name(mut e: Editor) {` that is
neither `pub` nor `priv`; the `///` line above it is its help text."""
import pathlib, re
src = pathlib.Path(__file__).parent.parent / "src"
found = {}
for path in sorted(src.glob("*.blood")):
    if path.name == "commands.blood" or path.name.endswith("_tests.blood"): continue
    for m in re.finditer(r"((?:^///.*\n)*)^fn ([a-z0-9_]+)\(mut e: Editor\) \{", path.read_text(), re.M):
        found[m[2]] = " ".join(line[3:].strip() for line in m[1].splitlines())
names = sorted(found)
out = ['namespace bx', '', '// Written by tools/commands.py; do not edit.', '',
       '/// Every command: what keys, `:` and the command palette run. A command only changes the',
       '/// editor; reading files and running programs is asked for through `Editor.jobs`.',
       f'const COMMANDS: [(str, str); {len(names)}] = [']
out += [f'    ("{n}", "{found[n].replace(chr(92), chr(92)*2).replace(chr(34), chr(92)+chr(34))}"),' for n in names]
out += [']', '', 'pub fn run_command(mut e: Editor, id: u32) {', '    match id {']
out += [f'        {i} => {n}(mut e)' for i, n in enumerate(names)]
out += ['        _ => {}', '    }', '}', '', 'pub fn find_command(name: str) -> Option<u32> {', '    let lo: u64 = 0',
        '    let hi: u64 = COMMANDS.len()', '    while lo < hi {', '        let mid = (lo + hi) / 2',
        '        if COMMANDS[mid].0 == name { return .Some(mid.to_u32()) }',
        '        if COMMANDS[mid].0 < name { lo = mid + 1 } else { hi = mid }', '    }', '    .None', '}', '']
(src / "commands.blood").write_text("\n".join(out))
print(len(names), "commands")
bound = set(re.findall(r"^[nsi]+ \S+ (\w+)$", (src / "keymap.blood").read_text(), re.M))
if bound - set(names): raise SystemExit(f"bound to no command: {sorted(bound - set(names))}")
