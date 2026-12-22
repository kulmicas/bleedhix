#!/usr/bin/env python3
"""Write `needs { Ts }` on every function the checker says is missing it, until none is.

A function that reaches the syntax tree has to say so, and so does each of its callers."""
import re, subprocess, sys
for _ in range(40):
    out = subprocess.run([sys.argv[1], "check", "--all-errors"], capture_output=True, text=True)
    text = re.sub(r"\n +--> .*", "", out.stdout + out.stderr)
    todo = set(re.findall(r"service_wiring: .*?`bx\.Ts`.*?\(bx\.([\w.]+)\) at (src/\w+\.blood)", text))
    todo = {t for t in todo if t[1] != "src/commands.blood"}
    if not todo: break
    for name, path in todo:
        s = open(path).read()
        m = re.search(r"^((?:pub |priv )?fn " + re.escape(name) + r"\b[^\n]*?)(?: needs \{ ([^}]*) \})?( fails \{[^}\n]*\})?( \{(?: |$).*)$", s, re.M)
        if not m: raise SystemExit(f"cannot find {name} in {path}")
        s = s[:m.start()] + m[1] + " needs { " + (m[2] + ", " if m[2] else "") + "Ts }" + (m[3] or "") + m[4] + s[m.end():]
        open(path, "w").write(s)
    print(len(todo), "marked:", " ".join(sorted(n for n, _ in todo)))
print(text[-6000:])
