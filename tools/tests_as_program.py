#!/usr/bin/env python3
"""Copy the source to DIR with the tests as a program, to cross-compile and run where Blood is not installed.
usage: tests_as_program.py DIR, then in DIR: blood build --target TRIPLE -o bx-tests
`bx-tests N` runs test N from the root of the repository; without N it lists them."""
import pathlib, re, shutil, sys
root, out = pathlib.Path(__file__).parent.parent, pathlib.Path(sys.argv[1])
shutil.copytree(root, out, ignore=shutil.ignore_patterns(".git", ".ref", "build", "art", "store-main", "*.lock.tmp"), dirs_exist_ok=True)
NEEDS = "needs { std.sys.Fs, std.sys.Env, std.sys.Stdio, std.sys.Clock, Sys, Ts } fails { std.sys.IoError, std.Malformed, std.json.Bad, BadKey }"
names = []
for path in sorted((out / "src").glob("*.blood")):
    if '\ntest "' not in path.read_text(): continue
    lines, inside = [], False
    for line in path.read_text().splitlines():
        if m := re.match(r'test "(.*)" \{$', line):
            line, inside = f"fn as_program_{len(names)}() {NEEDS} {{", True
            names.append(m[1])
        elif inside and re.match(r"    provide \{.*\} \{$", line):
            line = "    if true {"
        elif line == "}": inside = False
        lines.append(line)
    path.unlink()
    path.with_name(path.stem.replace("_tests", "_checks") + ".blood").write_text("\n".join(lines) + "\n")
arms = "\n".join(f"            {i} => as_program_{i}()?" for i in range(len(names)))
listing = "\n".join(f'{i} {n}' for i, n in enumerate(names)).replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n")
main = (out / "src/main.blood").read_text()
start = main.index("pub fn main() -> u8 {")
end = main.index("\n}\n", start) + 3
(out / "src/main.blood").write_text(main[:start] + f'''pub fn main() -> u8 {{
    provide {{ Sys, Ts, terminal.HostSys, std.os.Libc, std.os.ExitCleanup, std.sys.Host }} {{
        let args = std.os.args()
        if args.is_empty() {{ std.sys.Stdio.eprintln("{listing}"); return 0 }}
        let done: Option<bool> = try {{ match number(args[0]) ?? 999 {{
{arms}
            _ => fail BadKey {{ text: args[0].clone() }}
        }}; true }}
        if done.is_some() {{ 0 }} else {{ 1 }}
    }}
}}
''' + main[end:])
print(len(names), "tests")
