#!/usr/bin/env python3
"""Send keys as a kitty terminal does, and compare what a program in bx's terminal receives with what
Ghostty's own encoder sends (ghostty-keys.jsonl: per key, the bytes for each set of flags).

usage: term_keys.py BX"""
import concurrent.futures, fcntl, json, os, pathlib, pty, re, select, shutil, signal, struct, sys, tempfile, termios, time

here = pathlib.Path(__file__).resolve().parent
bx = os.path.abspath(sys.argv[1])
KEYS = [json.loads(l) for l in open(here / "ghostty-keys.jsonl")]
OURS = {"ctrl+\\"}
# What is known to differ, and does no harm: lock keys are not told of, a release says more or less
# about its key, and Option's own characters come as Alt keys when a program asks for everything.
LOCKS = {"a with caps lock on"}
RELEASES = {"shift+a", "ctrl+shift+a", "keypad 1", "keypad +"}
KNOWN = {
    0: {"ctrl+shift+a", "shift+enter", "menu key"}, 1: {"scroll lock"}, 3: {"scroll lock"} | LOCKS, 5: {"scroll lock"},
    7: {"scroll lock"} | LOCKS | RELEASES, 15: {"caps lock"} | LOCKS | RELEASES,
    31: {"caps lock", "option+b types ∫ (US)", "option+7 types | (Nordic)", "option+8 types [ (Nordic)"} | LOCKS | RELEASES,
}
LISTENER = """import os, sys, tty
f = int(sys.argv[1]); out = open(sys.argv[2], "wb", buffering=0); tty.setraw(0)
os.write(1, b"READY" + (b"\\x1b[>%du" % f if f else b""))
while b := os.read(0, 4096): out.write(b)
"""


class Outer:
    """The terminal bx runs in: it answers what flags are on, and keeps the stack of them."""

    def __init__(self):
        self.dir = pathlib.Path(tempfile.mkdtemp(prefix="bxtermkeys"))
        (self.dir / "listen.py").write_text(LISTENER)
        (self.dir / "a.txt").write_text("one\n")
        self.log = self.dir / "log"
        self.log.write_bytes(b"")
        self.stack, self.text = [0], b""
        self.pid, self.fd = pty.fork()
        if self.pid == 0:
            os.chdir(self.dir)
            os.environ.update(HOME=str(self.dir), TERM="xterm-256color", COLORTERM="truecolor", SHELL="/bin/sh")
            os.execv(bx, [bx, "a.txt"])
        fcntl.ioctl(self.fd, termios.TIOCSWINSZ, struct.pack("HHHH", 24, 80, 0, 0))
        self.until(lambda: self.stack[-1] == 5)

    def pump(self, secs):
        if not select.select([self.fd], [], [], secs)[0]: return
        b = os.read(self.fd, 65536)
        self.text += b
        for m in re.finditer(rb"\x1b\[([<>=?])([\d;]*)u|\x1b\[c", b):
            if m[1] is None:
                os.write(self.fd, b"\x1b[?62;22c")
                continue
            n = [int(x or 0) for x in m[2].split(b";")]
            if m[1] == b">": self.stack.append(n[0])
            elif m[1] == b"<": del self.stack[-max(1, n[0]):]
            elif m[1] == b"=": self.stack[-1] = n[0]
            else: os.write(self.fd, b"\x1b[?%du" % self.stack[-1])

    def until(self, good, secs=5):
        end = time.time() + secs
        while not good():
            if time.time() > end: return False
            self.pump(0.005)
        return True

    def send(self, text):
        os.write(self.fd, text if isinstance(text, bytes) else text.encode())

    def listen(self, flags):
        self.text = b""
        self.send(f":terminal exec python3 listen.py {flags} log\r")
        return self.until(lambda: b"READY" in self.text and self.stack[-1] == 5 | flags)

    def end(self):
        os.close(self.fd)
        try: os.kill(self.pid, signal.SIGKILL)
        except ProcessLookupError: pass
        os.waitpid(self.pid, 0)
        shutil.rmtree(self.dir, ignore_errors=True)


def same(b):
    """Without the `1`s that may be left out."""
    return re.sub(rb"\[1;1([A-HPQS])", rb"[\1", re.sub(rb":1([A-Zu~])", rb"\1", b))


def keys(flags):
    t = Outer()
    try:
        if not t.listen(flags): return f"flags {flags}: the outer terminal was asked for {t.stack}", True
        bad, n = {}, 0
        for k in KEYS:
            if k["key"] in OURS: continue
            n += 1
            want = same(bytes.fromhex(k[str(flags)].replace(" ", "")))
            at = t.log.stat().st_size
            for part in k[str(5 | flags)].split():
                t.send(bytes.fromhex(part))
                t.pump(0.01)
            got = lambda: same(t.log.read_bytes()[at:])
            if not t.until(lambda: got() == want, 0.15): bad[k["key"]] = (want, got())
        said = f"flags {flags}: {n - len(bad)} of {n} keys as Ghostty sends them; " + ("the known ones differ" if set(bad) == KNOWN[flags] else "")
        for k in sorted(set(bad) ^ KNOWN[flags]): said += f"\n   {'NEW' if k in bad else 'no longer'}: {k} {bad.get(k, '')}"
        return said, bool(set(bad) - KNOWN[flags])
    finally: t.end()


def back(how):
    """Whatever ends typing into a program that asked for every key, files get plain keys again."""
    t = Outer()
    try:
        if not t.listen(31): return f"{how}: flags never came on", True
        if how == "browse": t.send("\x1b[92;5u\x1b[92;5:3u")
        elif how == "program killed": os.system(f"pkill -9 -f {t.dir}/log || pkill -9 -P {t.pid}")
        elif how == "split":
            t.send("\x1b[92;5u")
            t.until(lambda: t.stack[-1] == 5)
            t.send(":vs a.txt\r\x1b[104;3u")
            time.sleep(0.1)
            t.send("i")
            if not t.until(lambda: t.stack[-1] == 31): return f"{how}: flags did not come on again", True
            t.send("\x1b[108;3u")
        if not t.until(lambda: t.stack[-1] == 5): return f"{how}: flags stayed {t.stack}", True
        if how != "split": t.send(":bc\r")
        t.pump(0.1)
        t.send("iX\x1b[27u:w\r")
        if not t.until(lambda: (t.dir / "a.txt").read_text() == "Xone\n"): return f"{how}: the file holds {(t.dir / 'a.txt').read_text()!r}", True
        t.send(":qa\r")
        if not t.until(lambda: t.stack == [0]): return f"{how}: bx left the flags {t.stack}", True
        return f"{how}: files get plain keys again", False
    finally: t.end()


with concurrent.futures.ThreadPoolExecutor(5) as pool:
    done = [*pool.map(keys, KNOWN), *pool.map(back, ["browse", "program killed", "split"])]
for said, _ in done: print(said)
print(sum(b for _, b in done), "bad")
sys.exit(any(b for _, b in done))
