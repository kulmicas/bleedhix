#!/usr/bin/env python3
"""Compare the colours of two editors on the same files, cell by cell, in tmux.

usage: colours.py BX HX2 FILE[:LINE]...
Each opens the file at the line in the same window; text cells whose foreground differs are listed.
"""
import collections, re, subprocess, sys, time

T = ["tmux", "-L", "bxcolour", "-f", "/dev/null"]
W, H = 160, 50

def screen(cmd):
    subprocess.run(T + ["kill-session", "-t", "c"], capture_output=True)
    subprocess.run(T + ["new-session", "-d", "-s", "c", "-x", str(W), "-y", str(H), cmd], check=True)
    time.sleep(1.5)
    out = subprocess.run(T + ["capture-pane", "-t", "c", "-p", "-e", "-N"], capture_output=True, text=True).stdout
    subprocess.run(T + ["kill-session", "-t", "c"], capture_output=True)
    rows, fg = [], None
    for line in out.split("\n"):
        row, i = [], 0
        while i < len(line):
            m = re.match(r"\x1b\[([0-9;:]*)m", line[i:])
            if m:
                p = m[1].split(";")
                j = 0
                while j < len(p):
                    if p[j] in ("", "0", "39"): fg = None
                    elif p[j] in ("38", "48"):
                        n = 5 if p[j + 1] == "2" else 3
                        if p[j] == "38": fg = tuple(p[j + 2:j + n])
                        j += n - 1
                    j += 1
                i += m.end()
            else:
                row.append((line[i], fg)); i += 1
        rows.append(row)
    return rows

def body(rows):
    """Text by line number: hx2 and bx have different gutters."""
    out = {}
    for r in rows:
        m = re.match(r"[ ▍▔┃│●]*(\d+) ", "".join(c for c, _ in r))
        if m: out[int(m[1])] = [x for x in r[m.end():]]
    return out

def strip(cells):
    while cells and cells[0][0] in " │": cells = cells[1:]
    return cells

bx, hx = sys.argv[1:3]
for f in sys.argv[3:]:
    a, b = body(screen(f"{bx} {f}")), body(screen(f"{hx} {f}"))
    same = diff = 0
    seen = collections.Counter()
    for n in sorted(a.keys() & b.keys()):
        x, y = strip(a[n]), strip(b[n])
        seen_word, last = "", None
        for (c, p), (d, q) in zip(x, y):
            if c != d: break
            if c == " ": continue
            if p == q:
                same += 1
                if last: seen[(seen_word, *last)] += 1
                last = None
                continue
            diff += 1
            if last == (p, q): seen_word += c
            else:
                if last: seen[(seen_word, *last)] += 1
                seen_word = c
            last = (p, q)
        if last: seen[(seen_word, *last)] += 1
    print(f"{f}: {same} same, {diff} differ")
    for (w, p, q), k in seen.most_common(12): print(f"   {k:3} {w[:30]!r} bx {p} hx2 {q}")
