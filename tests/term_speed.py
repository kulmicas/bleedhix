#!/usr/bin/env python3
"""How long a typed character takes to be drawn beside a program that prints without a pause.

usage: term_speed.py BX OLD-BX [ROUNDS]    about 15 s a round; nothing else should be running
Runs alternate. A build without terminals gets the same flood in a pty of its own, so the machine is as busy.
`control` is a program that only echoes, beside the same flood: what is slow there is not bx."""
import fcntl, os, pathlib, pty, random, select, struct, sys, tempfile, termios, time

new, old = map(os.path.abspath, sys.argv[1:3])
rounds = int(sys.argv[3]) if len(sys.argv) > 3 else 4
KEYS = 250
home = pathlib.Path(tempfile.mkdtemp(prefix="bxspeed"))
(home / ".config/bleedhix").mkdir(parents=True)
(home / ".config/bleedhix/config.toml").write_text("[editor.lsp]\nenable = false\n")
(home / "text.c").write_text("".join(f"int f{i}(void) {{ return {i}; }}\n" for i in range(5000)))
r = random.Random(1)
(home / "flood").write_text("".join(f"\x1b[3{r.randrange(8)}m{'word ' * r.randrange(3, 15)}\x1b[0m {i}\r\n" for i in range(4000)))
(home / "flood.sh").write_text(f"while :; do cat {home}/flood; done")
(home / "echo.py").write_text("import os,tty\ntty.setraw(0)\nwhile b:=os.read(0,999): os.write(1,b)")


def start(argv):
    pid, fd = pty.fork()
    if pid == 0:
        os.chdir(home)
        os.environ.update(HOME=str(home), TERM="xterm-256color", COLORTERM="truecolor", SHELL="/bin/sh")
        os.execvp(argv[0], argv)
    fcntl.ioctl(fd, termios.TIOCSWINSZ, struct.pack("HHHH", 50, 160, 0, 0))
    return pid, fd


def run(what, bx, flood):
    """The milliseconds of every key. `flood` is inside bx, outside it, or absent."""
    progs = [start([bx, "text.c"] if bx else ["python3", "echo.py"])]
    if flood == "outside": progs.append(start(["/bin/sh", "flood.sh"]))
    main = progs[0][1]
    fds = [fd for _, fd in progs]
    read = 0

    def pump(secs, want=None):
        nonlocal read
        end, tail = time.perf_counter() + secs, b""
        while (left := end - time.perf_counter()) > 0:
            for fd in select.select(fds, [], [], left)[0]:
                b = os.read(fd, 1 << 16)
                if fd == main:
                    tail = tail[-8:] + b
                    if want and want in tail: return True
                else: read += len(b)
        return False

    pump(0.4)
    if flood == "inside" or what == "in a program":
        os.write(main, b":vsplit\r")
        pump(0.1)
        os.write(main, b":term! sh flood.sh\r")
        pump(0.4)
        os.write(main, b"\x1bh")
        pump(0.1)
    if what == "in a program":
        os.write(main, b":term! python3 echo.py\r")
        pump(0.4)
    elif bx:
        os.write(main, b"o")
        pump(0.1)
    took = []
    for i in range(KEYS):
        c = chr(0x4E00 + i).encode()
        a = time.perf_counter()
        os.write(main, c)
        if not pump(2, c): print(f"key {i} was never drawn ({what})")
        took.append((time.perf_counter() - a) * 1000)
        pump(0.002 + r.random() * 0.01)
        if i % 30 == 29: os.write(main, b"\r\n" if not bx else b"\r")
    for pid, fd in progs:
        os.kill(pid, 9)
        os.close(fd)
        os.waitpid(pid, 0)
    return took


CASES = [
    ("old bx, no flood", "in a file", old, None), ("new bx, no flood", "in a file", new, None),
    ("old bx, flood outside it", "in a file", old, "outside"), ("new bx, flood outside it", "in a file", new, "outside"),
    ("new bx, flood in a view beside", "in a file", new, "inside"), ("new bx, in a program, flood beside", "in a program", new, "inside"),
    ("control, flood outside it", "", None, "outside"),
]
got = {c[0]: [] for c in CASES}
print("load", os.getloadavg()[0])
for n in range(rounds):
    for name, *rest in CASES[:: 1 if n % 2 == 0 else -1]: got[name].append(run(*rest))
print("load", os.getloadavg()[0])
for name, runs in got.items():
    v = sorted(sum(runs, []))
    each = " ".join(f"{sorted(x)[len(x) * 99 // 100]:.1f}" for x in runs)
    print(f"{name:36} median {v[len(v) // 2]:5.2f}  p99 {v[len(v) * 99 // 100]:5.2f}  worst {v[-1]:5.1f} ms  ({len(v)} keys; p99 of each run {each})")
