#!/usr/bin/env python3
"""Try to break bx's terminal with hostile programs, resizes in a flood, and kills at random moments.

usage: term_fuzz.py BX [SECONDS] [SEED...]    SEED runs just those; without any, the seeds that failed once
                                              run first, then new ones for SECONDS (40)
After each run every file must be whole, bx must still take an edit (unless it was killed), and no
process may be left."""
import concurrent.futures, fcntl, os, pathlib, pty, random, re, select, shutil, signal, struct, subprocess, sys, tempfile, termios, time

bx = os.path.abspath(sys.argv[1])
SECS = float(sys.argv[2]) if len(sys.argv) > 2 else 40
# Seeds that found a fault in bx, kept so that it stays fixed. Both: the wheel, then Ctrl-\\.
FOUND = [99985424, 99986512]
TEXT = "one\ntwo\n" * 500

NOISE = r'''
import os, random, signal, sys, time
r = random.Random(int(sys.argv[1])); how = sys.argv[2]; end = time.time() + 30
def bits():
    k = r.randrange(16)
    n = lambda: str(r.choice([0, 1, 2, 5, 9, 24, 80, 255, 1000, 65535, 99999999999999999999, r.randrange(300)]))
    if k < 3: return bytes(r.randrange(256) for _ in range(r.randrange(60)))
    if k < 7: return b"\x1b[" + r.choice(["", "?", ">", "=", "<", "!", " "]).encode() + r.choice([";", ":"]).join(n() for _ in range(r.randrange(6))).encode() + bytes([r.randrange(0x40, 0x7f)])
    if k == 7: return b"\x1b]" + r.choice(["0;", "2;", "4;1;?", "7;file://x/", "8;;http://a", "10;?", "11;?", "52;c;aGk=", "52;c;?", "9;4;1;50", "133;A", "1337;x"]).encode() + os.urandom(0) + r.choice([b"\x07", b"\x1b\\", b""])
    if k == 8: return r.choice([b"\x1bP", b"\x1b_", b"\x1b^", b"\x1bX"]) + bytes(r.randrange(32, 127) for _ in range(r.randrange(200))) + r.choice([b"\x1b\\", b""])
    if k == 9: return b"\x1b" + bytes([r.randrange(0x20, 0x7f)])
    if k == 10: return r.choice([b"\x1b[?1049h", b"\x1b[?1049l", b"\x1b[?47h", b"\x1b[?6h", b"\x1b[?69h\x1b[5;9s", b"\x1b[3;9r", b"\x1b[r", b"\x1bc", b"\x1b[!p", b"\x1b[>31u", b"\x1b[<9u", b"\x1b[?2026h", b"\x1b[?25l"])
    if k < 13: return "".join(r.choice(["é", "日", "🙂", "👨‍👩‍👧", "e\u0301" * r.randrange(1, 40), "\u202e", "\u200d", "\ufe0f", "한", "\u0600", "\U000e0001", "a"]) for _ in range(r.randrange(30))).encode()
    if k == 13: return b"\r\n" * r.randrange(1, 90)
    if k == 14: return b"\x1b[c\x1b[6n\x1b[5n\x1b[>q\x1b[?u\x1b[18t" * r.randrange(1, 40)
    return b"x" * r.randrange(3000)
if how == "deaf":
    for s in (1, 2, 3, 13, 15, 20): signal.signal(s, signal.SIG_IGN)
if how == "raw":
    import tty; tty.setraw(0)
while time.time() < end:
    b = b"".join(bits() for _ in range(r.randrange(1, 200)))
    try: os.write(1, b)
    except OSError:
        if how != "deaf": break
        time.sleep(0.05)
    if r.random() < 0.1: time.sleep(r.random() * 0.02)
'''


def running():
    return [tuple(map(int, l.split()[:2])) for l in subprocess.run(["ps", "-axo", "pid=,ppid="], capture_output=True, text=True).stdout.splitlines()]


def under(pid):
    kids, found, todo = running(), [], [pid]
    while todo:
        p = todo.pop()
        for a, b in kids:
            if b == p:
                found.append(a)
                todo.append(a)
    return found


class Run:
    def __init__(self, seed):
        self.r = random.Random(seed)
        self.dir = pathlib.Path(tempfile.mkdtemp(prefix="bxfuzz")).resolve()
        (self.dir / "noise.py").write_text(NOISE)
        (self.dir / "home").mkdir()
        # The random keys may edit a.txt and b.txt, unsaved. c.txt is opened only to save an edit.
        self.files = {"a.txt": TEXT, "b.txt": "bee\n", "c.txt": TEXT}
        for f, t in self.files.items(): (self.dir / f).write_text(t)
        self.out, self.cut, self.dead = b"", 0, False
        self.pid, self.fd = pty.fork()
        if self.pid == 0:
            os.chdir(self.dir)
            os.environ.update(HOME=str(self.dir / "home"), TERM="xterm-256color", COLORTERM="truecolor", SHELL="/bin/sh")
            os.execv(bx, [bx, "b.txt", "a.txt"])
        os.set_blocking(self.fd, False)
        self.size(80, 24)
        self.pump(0.3)

    def size(self, w, h):
        fcntl.ioctl(self.fd, termios.TIOCSWINSZ, struct.pack("HHHH", h, w, 0, 0))

    def pump(self, secs):
        end = time.time() + secs
        while True:
            left = end - time.time()
            if select.select([self.fd], [], [], max(0, min(left, 0.02)))[0]:
                try: b = os.read(self.fd, 1 << 18)
                except OSError: b = b""
                if not b:
                    self.dead = True
                    return
                self.out += b
                for m in re.finditer(rb"\x1b\[(\?u|c)", b): self.send(b"\x1b[?5u" if m[1] == b"?u" else b"\x1b[?62;22c")
            if time.time() >= end: return

    def send(self, b):
        b = b if isinstance(b, bytes) else b.encode()
        end = time.time() + 5
        while b:
            try: b = b[os.write(self.fd, b):]
            except BlockingIOError: self.pump(0.01)
            except OSError: return
            if time.time() > end: raise AssertionError("bx stopped reading keys")

    def until(self, good, secs, what):
        end = time.time() + secs
        while not good():
            if time.time() > end: raise AssertionError(what)
            if self.dead: raise AssertionError(f"bx ended: {what}")
            self.pump(0.01)

    def edit(self, how="after"):
        """bx still takes an edit of the file, soon."""
        self.size(80, 24)
        self.pump(0.05)
        mark = f"<{self.r.randrange(1 << 30)}>"
        # Read before the keys go out: bx can have saved by the time they are all sent.
        want = mark + (self.dir / "c.txt").read_text()
        begun = time.time()
        self.send("\x1b[92;5u")
        self.pump(0.03)
        self.send("\x1b[27u:o c.txt\rggi" + mark + "\x1b[27u:w\r")
        self.until(lambda: (self.dir / "c.txt").read_text() == want, 4, f"no edit was saved {how}")
        self.files["c.txt"] = want
        return time.time() - begun

    def whole(self):
        for f, t in self.files.items():
            now = (self.dir / f).read_text()
            if now != t: raise AssertionError(f"{f} changed: {now[:80]!r}")
        for f in self.dir.iterdir():
            if f.name not in (*self.files, "noise.py", "home"): raise AssertionError(f"a file {f.name} came from nowhere")


# What bx itself asks the outer terminal at its start and says at its end, seen in a run without a terminal.
OWN = set()


def learn():
    t = Run(0)
    t.send(":qa!\r")
    t.pump(1)
    OWN.update(m[0] for m in re.finditer(rb"\x1b[\]P_][^\x07\x1b]*(\x07|\x1b\\)", t.out))
    os.close(t.fd)
    os.waitpid(t.pid, 0)
    shutil.rmtree(t.dir)


def filtered(out):
    """Nothing a program prints gets to the outer terminal as a command."""
    for own in OWN: out = out.replace(own, b"")
    for m in re.finditer(rb"\x1b([\]PX^_])([^\x07\x1b]{0,30})", out):
        raise AssertionError(f"bx sent {m[0]!r}")
    for m in re.finditer(rb"\x1b\[([^\x40-\x7e]*)([\x40-\x7e])", out):
        if m[2] not in b"mHJKABCDGdXu" and not re.fullmatch(rb"\?[\d;]+[hl]|\?u|c|\?[\d;]+\$p|[\d;]* q|>\d*q|\d*n|\d*;?\d*r|[\d;]*[tSTLMP@b]|\?\d+n", m[1] + m[2]): raise AssertionError(f"bx sent {m[0]!r}")


def one(seed):
    t = Run(seed)
    r, kids = t.r, []
    plan = r.choice(["noise", "noise", "noise", "raw", "deaf", "stuck", "kill", "kill"])
    try:
        how = {"kill": r.choice(["plain", "raw"]), "noise": "plain"}.get(plan, plan)
        opened = r.choice([":terminal!", ":terminal", ":hterminal"])
        if plan == "stuck": t.send(f"{opened} exec python3 -c 'import time,tty; tty.setraw(0); time.sleep(60)'\r")
        elif r.random() < 0.5: t.send(f"{opened} exec python3 noise.py {seed} {how}\r")
        else: t.send(f"{opened}\rpython3 noise.py {seed} {how}\r")
        t.pump(0.15)
        # A program that does not read must not stop bx, however much waits for it.
        if plan == "stuck": t.send("x" * r.choice([1000, 70_000, 300_000]))
        for _ in range(r.randrange(3, 30)):
            k = r.randrange(12)
            if k < 4: t.size(r.choice([1, 2, 5, 20, 80, 81, 200, 500]), r.choice([1, 2, 3, 10, 24, 60, 200]))
            elif k == 4: t.send("\x1b[92;5u")
            elif k == 5: t.send("i")
            elif k == 6: t.send(r.choice([":vsplit\r", ":split\r", ":bn\r", "\x1b[104;3u", "\x1b[108;3u", "\x1b[106;3u"]))
            elif k == 8: t.send(f"\x1b[<{r.choice([0, 64, 65, 35])};{r.randrange(1, 90)};{r.randrange(1, 30)}M")
            else: t.send("".join(r.choice("ab\t\r ") for _ in range(9)))
            t.pump(r.random() * 0.06)
        kids = under(t.pid)
        if plan == "kill":
            # In the middle of a save, as likely as not.
            if r.random() < 0.6:
                t.size(80, 24)
                t.send("\x1b[92;5u\x1b[27u:o c.txt\rggiNEW\x1b[27u:w\r")
                t.pump(r.random() * 0.12)
            kids = under(t.pid)
            os.kill(t.pid, signal.SIGKILL)
            now = (t.dir / "c.txt").read_text()
            if now.endswith(TEXT) and re.fullmatch("(NEW)?", now[:-len(TEXT)]) is not None: t.files["c.txt"] = now
            for f in t.dir.glob("*.bx-tmp"): f.unlink()
        else:
            slow = t.edit("beside " + plan)
            if slow > 1.5: raise AssertionError(f"an edit took {slow:.1f} s")
            begun = time.time()
            t.send(r.choice([":qa!\r", ":bca!\r:qa!\r"]))
            t.until(lambda: t.dead, 3, "bx did not quit") if not t.dead else None
            if time.time() - begun > 1.6: raise AssertionError(f"quitting took {time.time() - begun:.1f} s")
        end = time.time() + 2
        # A program that ignores a hang-up can only be ended by bx, and that was killed.
        while left := [p for p in kids if any(a == p for a, _ in running())]:
            if time.time() > end: raise AssertionError(f"left running: {left} " + subprocess.run(["ps", "-o", "pid,stat,command", "-p", ",".join(map(str, left))], capture_output=True, text=True).stdout)
            time.sleep(0.1)
        t.whole()
        filtered(t.out)
        return seed, plan, None
    except AssertionError as e:
        seen = re.sub(rb"\x1b\[[^\x40-\x7e]*[\x40-\x7e]", b" ", t.out[-6000:])
        return seed, plan, f"{e}\n    last drawn: {re.sub(rb' +', b' ', seen)[-700:]!r}"
    finally:
        for p in {t.pid, *kids, *under(t.pid)}:
            try: os.kill(p, signal.SIGKILL)
            except ProcessLookupError: pass
        os.close(t.fd)
        os.waitpid(t.pid, 0)
        shutil.rmtree(t.dir, ignore_errors=True)


def main():
    seeds, end = [int(s) for s in sys.argv[3:]], time.time() + SECS
    first = seeds or FOUND
    learn()
    done, base = [], (int(time.time()) * 1000 + os.getpid()) % 10**8
    with concurrent.futures.ThreadPoolExecutor(5) as pool:
        done += pool.map(one, first)
        while not seeds and time.time() < end:
            done += pool.map(one, range(base, base + 20))
            base += 20
    plans = {}
    for seed, plan, why in done:
        plans[plan] = plans.get(plan, 0) + 1
        if why: print(f"BAD seed {seed} ({plan}): {why}")
    bad = sum(1 for d in done if d[2])
    print(f"{len(done)} runs {plans}, {bad} bad")
    return bool(bad)


sys.exit(main())
