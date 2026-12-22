#!/usr/bin/env python3
"""Check every method name in src/ against the LSP specification's metaModel.json, given as the argument."""
import json, pathlib, re, sys
m = json.load(open(sys.argv[1]))
known = {x["method"] for x in m["requests"] + m["notifications"]}
src = pathlib.Path(__file__).parent.parent / "src"
used = {w for p in ("lsp", "smart", "menu", "io") for w in re.findall(r'\\?"((?:textDocument|workspace|window|codeAction|completionItem|\$\$)/[A-Za-z/]+|initialized?|shutdown|exit)\\?"', (src / f"{p}.blood").read_text())}
bad = sorted(w for w in used if w.replace("$$", "$") not in known)
print(f"{len(used)} methods used, {len(bad)} unknown {bad}")
sys.exit(bool(bad))
