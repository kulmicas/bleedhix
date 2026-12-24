#!/usr/bin/env python3
"""Open, split, move, resize, exit and close panes of terminals and files at random in the real program.

usage: pane_fuzz.py BX [SECONDS] [SEED...]    SEED runs just those; without any, the seeds that failed once
                                              run first, then new ones for SECONDS (40)
All along, opening a shell and pressing Ctrl-D must leave the screen as it was, every pane must have its status
line, and one must have the keys. After a run every edit must be in its file, the other files unchanged, and no
process left, but for the jobs of a shell that was killed."""
import concurrent.futures, os, pathlib, random, signal, subprocess, sys, time

SECS = float(sys.argv[2]) if len(sys.argv) > 2 else 40
SEEDS = [int(s) for s in sys.argv[3:]]
sys.path.insert(0, str(pathlib.Path(__file__).parent))
import panes, term
from panes import BELOW, RIGHT, Bad, Bx, T

# Seeds that found a fault in bx, kept so that it stays fixed.
FOUND = []
term.FILES = {**term.FILES, "c.txt": "sea\n" * 40}


def running():
    out = subprocess.run(["ps", "-axo", "pid=,ppid=,stat=,command="], capture_output=True, text=True).stdout
    return {int(a): (int(b), c, d) for a, b, c, d in (l.split(None, 3) for l in out.splitlines() if len(l.split(None, 3)) == 4)}


def under(pid):
    now, found, todo = running(), {}, [pid]
    while todo:
        p = todo.pop()
        for a, (b, _, what) in now.items():
            if b == p:
                found[a] = what
                todo.append(a)
    return found


class Run(Bx):
    def __init__(self, seed):
        self.r = random.Random(seed)
        super().__init__(f"fuzz{seed}", self.r.choice(["-c wrap.toml a.txt", "a.txt", "--vsplit a.txt b.txt", "-c wrap.toml --hsplit a.txt b.txt"]))
        self.bx = next(p for p, what in under(int(self.run("display", "-p", "#{pane_pid}"))).items() if what.split()[0].endswith(os.path.basename(term.bx)))
        self.kids, self.text, self.did = {}, term.FILES["c.txt"], []

    def focused(self):
        """The name and mode of the pane with the keys, once the screen makes sense."""
        def look():
            now = self.names()
            on = [n for n in now or [] if n[1]]
            return on[0] if len(on) == 1 else None
        return self.until("the panes make no sense", look)

    def normal(self):
        if self.focused()[1] == "TERM":
            self.type("-C-\\")
            self.until("still typing into the terminal", lambda: self.focused()[1] == "NOR")

    def step(self):
        r, n = self.r, self.r.randrange(16)
        wide, high = (int(x) for x in self.run("display", "-p", "#{pane_width} #{pane_height}").split())
        many = len(self.names() or []) > 4 or wide < 80 or high < 20
        if n < 5 and not many:
            keys = r.choice([RIGHT, BELOW, RIGHT, BELOW, [":terminal!", "-Enter"], [":vterminal sleep 40", "-Enter"], [":hterminal seq 30; sleep 0.2; exit 3", "-Enter"]])
            self.did.append("".join(keys))
            self.normal()
            self.type(*keys)
        elif n < 7 and not many:
            self.did.append("open and Ctrl-D")
            self.normal()
            # A command that ends meanwhile would change the screen for its own reasons.
            time.sleep(0.4)
            was = self.look()
            self.shell_with(*r.choice([RIGHT, BELOW, [":terminal!", "-Enter"]]))
            if r.random() < 0.4: self.line("python3 -q"), self.see(">>>"), self.type("-C-d"), time.sleep(0.3)
            self.type("-C-d")
            self.back(was)
        elif n < 9:
            keys = r.choice(["-M-h", "-M-j", "-M-k", "-M-l"])
            self.did.append(keys)
            self.type(keys)
        elif n == 9 and not many:
            keys = ["-C-w", r.choice("svtHJKLw")]
            self.did.append("".join(keys))
            self.normal()
            self.type(*keys)
        elif n == 10:
            size = r.choice([(100, 24), (100, 24), (160, 50), (60, 14), (20, 6), (9, 3), (130, 24)])
            self.did.append(f"resize {size}")
            self.run("resize-window", "-t", "s", "-x", str(size[0]), "-y", str(size[1]))
            time.sleep(0.1)
            if size[0] < 80 or size[1] < 20: self.run("resize-window", "-t", "s", "-x", "100", "-y", "24"), time.sleep(0.1)
        elif n < 13 and self.focused() == (T, "TERM"):
            how = r.choice([["-C-d"], ["-C-d"], ["exit 5", "-Enter"], ["false", "-Enter", "-C-d"], ["sleep 0.3; exit 1", "-Enter", "-M-h", "-M-k"], ["sleep 30 &", "-Enter"], ["cat", "-Enter", "word", "-Enter", "-C-d"], ["kill -9 $$", "-Enter"]])
            self.did.append("".join(how))
            self.type(*how)
            # Keys typed after a shell has gone are the file's.
            time.sleep(0.5)
        elif n == 13:
            how = r.choice([":q", ":bc", ":bn", ":bp"])
            self.normal()
            if how != ":q" or len(self.names()) > 1:
                self.did.append(how)
                self.line(how)
        elif n == 14:
            shells = [p for p, what in under(self.bx).items() if "zsh" in what]
            if shells:
                self.did.append("kill a shell")
                os.kill(r.choice(shells), signal.SIGKILL)
        else:
            mark = f"<{r.randrange(10**9)}>"
            self.did.append(f"edit {mark}")
            self.normal()
            self.line(":o c.txt")
            self.type("g", "g", "i")
            self.until("no insert mode", lambda: self.focused()[1] == "INS")
            self.type(mark, "-Escape")
            self.text = mark + self.text
            if r.random() < 0.5: self.line(":w")
        time.sleep(r.random() * 0.1)
        self.kids.update(under(self.bx))
        self.focused()

    def finish(self):
        self.normal()
        self.line(":o c.txt")
        self.line(":w")
        self.until("the edits are not all in the file", lambda: (self.work / "c.txt").read_text() == self.text)
        self.kids.update(under(self.bx))
        self.quit(self.r.choice([":qa", ":qa!"]))
        # A shell that is killed cannot end its background jobs, in tmux no more than here.
        killed = any("kill" in d for d in self.did)
        left = [p for p, what in self.kids.items() if not (killed and what == "sleep 30")]
        self.until("still running", lambda: not [p for p in left if running().get(p, (0, "", ""))[2] == self.kids[p]], 3)
        self.same(c_txt=self.text)


def one(seed):
    t = None
    try:
        t = Run(seed)
        for _ in range(t.r.randrange(8, 22)):
            t.step()
        t.finish()
        return seed, len(t.did), None
    except (Bad, OSError, ValueError, IndexError, StopIteration) as e:
        return seed, 0, f"{type(e).__name__}: {e}\n    did: {t.did if t else ''}"
    finally:
        if t:
            for p in t.kids:
                try: os.kill(p, signal.SIGKILL) if running().get(p, (0, "", ""))[2] == t.kids[p] else None
                except ProcessLookupError: pass
            t.end()


def main():
    end, done, base = time.time() + SECS, [], (int(time.time()) * 1000 + os.getpid()) % 10**8
    with concurrent.futures.ThreadPoolExecutor(6) as pool:
        done += pool.map(one, SEEDS or FOUND)
        while not SEEDS and time.time() < end:
            done += pool.map(one, range(base, base + 12))
            base += 12
    for seed, _, why in done:
        if why: print(f"BAD seed {seed}: {why}")
    bad = sum(1 for d in done if d[2])
    print(f"{len(done)} runs, {sum(d[1] for d in done)} steps, {bad} bad")
    return bool(bad)


sys.exit(main())
