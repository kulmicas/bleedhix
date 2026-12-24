#!/usr/bin/env python3
"""Open terminals beside files in the real program and end them, and compare what is left with tmux.

usage: panes.py BX [WORD...]    WORD runs only the cases whose name holds it
"""
import concurrent.futures, os, pathlib, re, subprocess, sys, time

sys.path.insert(0, str(pathlib.Path(__file__).parent))
import term
from term import Bad, alive

LONG = "".join(f"line {i} " + "words that wrap " * (i % 9) + "\n" for i in range(1, 301))
term.FILES = {"a.txt": LONG, "b.txt": "bee\n" * 90, "wrap.toml": "[editor.soft-wrap]\nenable = true\n"}
CASES = []
RIGHT, BELOW = [" ", "v"], [" ", "t"]
RUN_RIGHT = [":vterminal "]


def case(f):
    CASES.append(f)
    return f


def panes(screen, width):
    """The panes on a screen of bx, as (left, top, width, height, name, mode), where only the focused one has a mode."""
    rows = [r.ljust(200) for r in screen.split("\n")[:-1]]
    bar = lambda s: re.match(r"^ (?:(NOR|TERM|INS|SEL) |    ) ?(\[terminal\] \S+|…|\[scratch\]|\w+\.txt)", s)

    def within(x, y, w, h):
        cols = [c for c in range(x, x + w) if all(rows[r][c] == "│" for r in range(y, y + h))]
        if cols:
            edges = [x - 1, *cols, x + w]
            return [p for a, b in zip(edges, edges[1:]) for p in within(a + 1, y, b - a - 1, h)]
        ends = [r for r in range(y, y + h) if all(bar(s) for s in rows[r][x : x + w].split("│"))]
        if not ends or ends[-1] != y + h - 1:
            raise Bad(f"no status line under the pane at {x},{y} {w}x{h}\n{screen}")
        if len(ends) == 1:
            m = bar(rows[ends[0]][x : x + w])
            # Only a terminal's name is ever too long for its pane here.
            return [(x, y, w, h, m[2].replace("…", "[terminal]"), m[1])]
        return [p for a, b in zip([y - 1, *ends], ends) for p in within(x, a + 1, w, b - a)]

    return within(0, 0, width, len(rows))


class Bx(term.Bx):
    def __init__(self, name, args="-c wrap.toml a.txt", **k):
        super().__init__(name, args, **k)

    def screen(self):
        # tmux leaves out empty rows at the end only when they are cut off, so the count stays right.
        return self.run("capture-pane", "-p").removesuffix("\n")

    def look(self):
        """Every cell on screen with its colours, so cursors and selections too, but for the line of messages. The
        colour of a blank's text and whether it is bold are left out: nobody sees them."""
        self.still()
        rows, style = [], {}
        for row in self.run("capture-pane", "-p", "-e").removesuffix("\n").split("\n")[:-1]:
            cells = []
            for sgr, c in re.findall(r"\x1b\[([\d;:]*)m|(.)", row):
                if c:
                    cells.append((c, *(v for k, v in sorted(style.items()) if c != " " or k not in ("3", "on1"))))
                    continue
                for a in re.findall(r"[34]8;2;\d+;\d+;\d+|[34]8;5;\d+|\d+", sgr or "0"):
                    if a == "0":
                        style = {}
                    elif a[0] in "34" and len(a) > 1:
                        style.pop(a[0], None)
                        if a[1:] != "9":
                            style[a[0]] = a
                    else:
                        style["on" + a] = a
            rows.append(cells)
        # tmux leaves out some blanks at a row's end and not others that look the same. A cursor is never many blanks.
        blanks = [c for r in rows for c in r if c[0] == " "]
        plain = {c for c in set(blanks) if len(c) < 3 and blanks.count(c) > 15}
        for cells in rows:
            while cells and cells[-1] in plain:
                cells.pop()
        return rows

    def panes(self):
        return panes(self.screen(), int(self.run("display", "-p", "#{pane_width}")))

    def still(self):
        was, same = None, 0
        while same < 3:
            now = self.run("capture-pane", "-p", "-e")
            same = same + 1 if now == was else 0
            was = now
            time.sleep(0.04)

    def names(self):
        try:
            return [(p[4].split(" ")[0], p[5]) for p in self.panes()]
        except (Bad, IndexError):
            return None

    def has(self, *want, secs=5):
        """Wait for these panes, left to right and top to bottom, with the mode of the focused one."""
        want = [w if isinstance(w, tuple) else (w, None) for w in want]
        self.until(f"wanted panes {want}", lambda: self.names() == want, secs)

    def shell_with(self, *keys):
        """Open a shell with these keys, and note its process."""
        self.type(*keys)
        self.see(" TERM ")
        self.line(f"clear; echo $$ > '{self.dir}/pid'; echo MARK$((40+2))")
        self.see("MARK42")

    def back(self, was):
        """The screen is what it was, soon."""
        end = time.time() + 3
        while (now := self.look()) != was:
            if time.time() > end:
                n = next(i for i, (a, b) in enumerate(zip(now, was)) if a != b)
                raise Bad(f"row {n} differs: {[(a, b) for a, b in zip(was[n], now[n]) if a != b][:3]}, {len(was[n])} and {len(now[n])} cells, the last {was[n][-1:]} and {now[n][-1:]}\n{self.screen()}")


T, A, B = "[terminal]", "a.txt", "b.txt"
TERM = (T, "TERM")
NOR = lambda name: (name, "NOR")


# Opening.


@case
def it_opens_beside_the_file(t):
    for keys, below in ((RIGHT, 0), (BELOW, 1), ([":vterminal", "-Enter"], 0), ([":terminal", "-Enter"], 0), ([":hterminal", "-Enter"], 1), ([" ", "x", "v"], 0), ([" ", "x", "t"], 1)):
        t.shell_with(*keys)
        t.has(A, TERM)
        f, s = t.panes()
        if (s[1] > f[1], s[0] > f[0]) != (bool(below), not below):
            raise Bad(f"{keys} put it at {s}")
        # Both have the same share, and the program knows its own.
        if abs(f[2] - s[2]) > 1 or abs(f[3] - s[3]) > 1:
            raise Bad(f"{keys}: {f} and {s}")
        t.line("stty size")
        t.see(f"{s[3] - 1} {s[2]}")
        pid = t.shell()
        t.type("-C-d")
        t.has(NOR(A))
        t.dead(pid)
    t.quit()
    t.same()


@case
def a_command_runs_beside_the_file(t):
    t.type(*RUN_RIGHT, "echo OUT$((1+1)); sleep 60", "-Enter")
    t.see("OUT2")
    t.has(A, TERM)
    t.leave()
    t.quit()


@case
def with_a_bang_it_covers_the_file(t):
    t.type("150G", "3", "l")
    was = t.look()
    t.shell_with(":terminal!", "-Enter")
    t.has(TERM)
    # Its text, once read, scrolls the view; the file goes back to its own place all the same.
    t.line("seq 200")
    t.see("200")
    t.leave()
    t.type("g", "g", "i")
    t.type("-C-d")
    t.back(was)
    t.quit()


# Ctrl-D.


@case
def ctrl_d_leaves_everything_as_it_was(t):
    for lay in ([], ["-C-w", "v", "g", "e"], ["-C-w", "s", "g", "g", "-M-k"], ["-C-w", "v", ":o b.txt", "-Enter", "-C-w", "s", "30G", "-M-h"], ["-C-w", "o"]):
        t.type(*lay, "120G", "g", "g", "20j", "9l")
        # A selection stays; select mode ends, as when the keys go to another pane.
        t.type("v", "j", "3w", "-Escape")
        was = t.look()
        for keys in (RIGHT, BELOW, [":terminal!", "-Enter"]):
            t.shell_with(*keys)
            t.type("-C-d")
            t.back(was)
    t.quit()
    t.same()


@case
def ctrl_d_ends_only_the_program_in_front(t):
    t.shell_with(*RIGHT)
    for start, seen in (("python3 -q", ">>>"), ("cat; echo CAT$((1+1))", None), ("sh -c 'cat; echo IN$((2+2))'; echo OUT$((2+2))", None)):
        t.line(start)
        if seen:
            t.see(seen)
        else:
            t.line("typed")
            t.until("no echo", lambda: t.screen().count("typed") >= 2)
        t.type("-C-d")
        time.sleep(0.3)
        t.has(A, TERM)
        t.line("echo ALIVE$((1+1)); clear")
    t.type("-C-d")
    t.has(NOR(A))
    t.quit()


@case
def ctrl_d_beside_a_line_does_not_end_the_shell(t):
    t.shell_with(*RIGHT)
    t.type("echo x", "-C-d")
    time.sleep(0.3)
    t.has(A, TERM)
    t.type("-C-c", "-C-d")
    t.has(NOR(A))
    t.quit()


@case
def a_file_keeps_the_place_i_scrolled_it_to(t):
    t.type("120G")
    t.shell_with(*BELOW)
    t.type("-M-k", "-C-d", "-M-j")
    top = t.screen().split("\n")[0]
    t.type("-C-d")
    t.has(NOR(A))
    t.still()
    if t.screen().split("\n")[0] != top:
        raise Bad(f"the first row was {top!r}\n{t.screen()}")
    t.quit()


@case
def a_window_resized_meanwhile(t):
    t.type("120G")
    was = t.look()
    t.shell_with(*BELOW)
    for w, h in ((60, 12), (30, 6), (140, 40), (100, 24)):
        t.run("resize-window", "-t", "s", "-x", str(w), "-y", str(h))
        t.still()
    t.type("-C-d")
    t.back(was)
    t.quit()


# Which pane closes, and where the keys go.


@case
def one_shell_in_two_panes(t):
    t.shell_with(*RIGHT)
    t.leave()
    t.type("-C-w", "s", "i")
    t.has(A, T, TERM)
    t.type("-C-d")
    t.has(NOR(A))
    t.dead(t.shell())
    # A pane that held a file gets it back, and the one split off it for the shell closes.
    t.shell_with(":terminal!", "-Enter")
    t.leave()
    t.type("-C-w", "v", "i")
    t.has(T, TERM)
    t.type("-C-d")
    t.has(NOR(A))
    t.quit()


@case
def a_file_visited_in_the_shells_pane(t):
    t.shell_with(*RIGHT)
    t.leave()
    t.line(":o b.txt")
    t.has(A, NOR(B))
    t.type("g", "a", "i")
    t.has(A, TERM)
    t.type("-C-d")
    t.has(NOR(A))
    t.quit()


@case
def a_shell_hidden_behind_a_file(t):
    t.shell_with(*RIGHT)
    t.line("sleep 1.5; exit 3")
    t.leave()
    t.type("i", "-C-\\")
    t.line(":o b.txt")
    t.has(A, NOR(B))
    t.dead(t.shell())
    time.sleep(0.2)
    t.has(A, NOR(B))
    t.quit()


@case
def it_ends_while_i_type_elsewhere(t):
    t.shell_with(*RIGHT)
    t.line("sleep 0.7; exit 3")
    t.type("-M-h", "i")
    said = "".join(f"w{i} " for i in range(30))
    for w in re.findall(r"\S+ ", said):
        t.type(w)
    t.has((A, "INS"))
    t.type("-Escape")
    t.line(":w")
    t.see("written")
    t.same(a_txt=said + LONG)
    # All of it is one change.
    t.type("u")
    t.line(":w")
    t.until("undo took back only a part", lambda: (t.work / "a.txt").read_text() == LONG)
    t.quit()


@case
def focus_goes_where_the_keys_were(t):
    t.type("-C-w", "v", ":o b.txt", "-Enter", "-M-h")
    t.has(NOR(A), B)
    t.shell_with(*RIGHT)
    t.type("-M-l", "-M-h")
    t.has(A, TERM, B)
    t.type("-C-d")
    t.has(A, NOR(B))
    t.quit()


@case
def swapped_and_turned(t):
    t.shell_with(*RIGHT)
    t.leave()
    t.type("-C-w", "H", "i")
    t.has(TERM, A)
    t.type("-C-d")
    t.has(NOR(A))
    t.shell_with(*RIGHT)
    t.leave()
    t.type("-C-w", "t", "i")
    t.type("-C-d")
    t.has(NOR(A))
    t.quit()


# The last pane.


@case
def the_last_pane_shows_the_file_again(t):
    t.type("i", "X", "-Escape")
    t.shell_with(*RIGHT)
    t.leave()
    t.type("-C-w", "o", "i")
    t.has(TERM)
    t.type("-C-d")
    t.has(NOR(A))
    t.see("Xline 1")
    t.line(":qa")
    t.see("1 unsaved buffer")
    t.quit(":qa!")
    t.same()


@case
def two_panes_and_nothing_but_the_shell(t):
    t.shell_with(*RIGHT)
    t.leave()
    t.type("-C-w", "s", "-M-h")
    t.line(":q")
    t.type("-M-j", "i")
    t.has(T, TERM)
    t.type("-C-d")
    t.has(NOR(A))
    t.quit()


# Bad ends, and output to read.


@case
def a_failed_exit_closes_too(t):
    for how in (["false", "-Enter", "-C-d"], ["exit 7", "-Enter"], ["kill -9 $$", "-Enter"]):
        t.shell_with(*RIGHT)
        t.type(*how)
        t.has(NOR(A))
        t.dead(t.shell())
    t.quit()


@case
def a_shell_that_cannot_start_says_so(t):
    t.quit()
    for shell, why in (("/usr/bin/false", "exit status 1"), ("/no/such/shell", "")):
        x = Bx("start" + str(len(shell)), shell=shell)
        try:
            x.type(*RIGHT)
            x.until("nothing was said", lambda: re.search(why or "cannot start|exit status", x.screen().split("\n")[-1]))
            # Whatever pane is there closes as any other, and the file is whole.
            if len(x.names()) > 1:
                x.line(":bc")
            x.has(NOR(A))
            x.quit()
            x.same()
        finally:
            x.end()


@case
def output_stays_to_be_read(t):
    (t.work / "s.sh").write_text("seq 100; sleep 0.8; echo LAST$((1+1)); exit 4\n")
    for unfocused in (False, True):
        t.type("120G")
        was = t.look()
        t.type(*RUN_RIGHT, "sh s.sh", "-Enter")
        t.see("100")
        if unfocused:
            t.type("-M-h")
        t.see("exit status 4")
        t.has(*([NOR(A), T] if unfocused else [A, NOR(T)]))
        # The end is on screen, as it was while it ran.
        t.see("LAST2")
        if unfocused:
            t.type("-M-l")
        t.see("LAST2")
        t.line(":bc")
        t.back(was)
    t.quit()


@case
def bc_and_q(t):
    was = t.look()
    t.shell_with(*RIGHT)
    t.leave()
    t.line(":bc")
    t.back(was)
    t.dead(t.shell())
    # `:q` closes the pane and leaves the program running, as before.
    t.shell_with(*RIGHT)
    t.leave()
    t.line(":q")
    t.back(was)
    if not alive(t.shell()):
        raise Bad("the shell ended with its view")
    t.quit()
    t.dead(t.shell())


# The same steps in tmux, with `less` on the file.


class Tmux:
    def __init__(self, name):
        self.out = Bx.__new__(Bx)
        self.sock = f"panes{os.getpid()}-{name}"
        self.dir = term.pathlib.Path(term.tempfile.mkdtemp(prefix="bxpane")).resolve()
        (self.dir / ".zshrc").write_text("PS1='$ '\n")
        (self.dir / "a.txt").write_text(LONG)
        self.run("-f", "/dev/null", "new-session", "-d", "-x", "100", "-y", "23", "-c", str(self.dir), "-e", f"HOME={self.dir}", "less a.txt")
        self.run("set", "-g", "default-shell", "/bin/zsh")

    def run(self, *a):
        env = {k: v for k, v in os.environ.items() if k != "TMUX"}
        return subprocess.run(["tmux", "-L", self.sock, *a], capture_output=True, text=True, env=env).stdout

    def step(self, s):
        if s in ("right", "below"):
            self.run("split-window", "-h" if s == "right" else "-v", "-c", str(self.dir))
            end = time.time() + 5
            while "$" not in self.run("capture-pane", "-p") and time.time() < end:
                time.sleep(0.05)
        elif s in "hjkl":
            self.run("select-pane", {"h": "-L", "j": "-D", "k": "-U", "l": "-R"}[s])
        else:
            self.run("send-keys", *(["C-d"] if s == "C-d" else [s, "Enter"]))
        time.sleep(0.25)

    def panes(self):
        rows = self.run("list-panes", "-F", "#{pane_left} #{pane_top} #{pane_width} #{pane_height} #{pane_active} #{pane_start_command}").splitlines()
        got = [(*map(int, r.split()[:4]), "file" if "less" in r else "shell", r.split()[4] == "1") for r in rows]
        return sorted(got)

    def end(self):
        self.run("kill-server")
        term.shutil.rmtree(self.dir, ignore_errors=True)


class Same(Bx):
    read = Bx.panes

    def step(self, s):
        if s in ("right", "below"):
            # From a shell, the keys are bx's only after Ctrl-\.
            if " TERM " in self.screen():
                self.leave()
            self.type(*(RIGHT if s == "right" else BELOW))
            self.see(" TERM ")
            self.until("no prompt", lambda: "$" in self.screen())
            self.still()
        elif s in "hjkl":
            self.type("-M-" + s)
        else:
            self.type(*(["-C-d"] if s == "C-d" else [s, "-Enter"]))
        time.sleep(0.25)

    def panes(self):
        return sorted((x, y, w, h, "shell" if n.startswith(T) else "file", bool(m)) for x, y, w, h, n, m in self.read())


STEPS = [
    ["right", "C-d"],
    ["below", "C-d"],
    ["right", "python3 -q", "C-d", "C-d"],
    ["below", "cat", "C-d", "C-d"],
    ["right", "h", "l", "C-d"],
    ["below", "k", "right", "C-d"],
    ["below", "k", "right", "j", "C-d"],
    ["right", "h", "below", "l", "C-d"],
    ["right", "below", "C-d"],
    ["right", "h", "right", "l", "C-d"],
    ["right", "sleep 0.6; exit 3", "h", "sleep"],
    ["below", "false", "C-d"],
    ["right", "exit 5"],
]


@case
def panes_and_focus_as_in_tmux(t):
    t.quit()

    def compare(i):
        steps, b, m = STEPS[i], Same(f"same{i}"), Tmux(str(i))
        try:
            most = 0
            for n, s in enumerate(steps):
                if s == "sleep":
                    time.sleep(1)
                else:
                    b.step(s)
                    m.step(s)
                x, y = b.panes(), m.panes()
                short = lambda ps: [p[4:] for p in ps]
                if short(x) != short(y):
                    return f"after {steps[:n + 1]} bx has {x}, tmux {y}"
                # bx gives every pane of a row the same share, tmux halves one: the same while there are two panes.
                most = max(most, len(x))
                if most == 2 and any(abs(p - q) > 1 for a, c in zip(x, y) for p, q in zip(a[:4], c[:4])):
                    return f"after {steps[:n + 1]} the sizes are {x}, in tmux {y}"
        except Bad as e:
            return f"{steps}: {e}"
        finally:
            b.end()
            m.end()

    with concurrent.futures.ThreadPoolExecutor(4) as pool:
        bad = [r for r in pool.map(compare, range(len(STEPS))) if r]
    if bad:
        raise Bad(f"{len(bad)} of {len(STEPS)} differ\n" + "\n".join(bad))


def one(f):
    begun, t = time.time(), None
    try:
        t = Bx(f.__name__)
        f(t)
        return f.__name__, None, time.time() - begun
    except (Bad, OSError, ValueError, TypeError, IndexError) as e:
        return f.__name__, f"{type(e).__name__}: {e}", time.time() - begun
    finally:
        if t:
            t.end()


def main():
    todo = [f for f in CASES if not sys.argv[2:] or any(w in f.__name__ for w in sys.argv[2:])]
    begun = time.time()
    with concurrent.futures.ThreadPoolExecutor(6) as pool:
        done = list(pool.map(one, todo))
    for name, why, _ in done:
        print(f"{'BAD' if why else 'ok '} {name}{': ' + why if why else ''}")
    bad = sum(1 for d in done if d[1])
    print(f"{len(done)} cases, {bad} bad, in {time.time() - begun:.0f} s")
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
