#!/usr/bin/env python3
"""Run programs in bx's terminal, and check that no text of theirs reaches a file, that they get the keys
they should, and that they end when they should.

usage: term.py BX [WORD...]    WORD runs only the cases whose name holds it
"""
import concurrent.futures, hashlib, os, pathlib, re, shutil, signal, subprocess, sys, tempfile, time, unicodedata

bx = os.path.abspath(sys.argv[1])
FILES = {"a.txt": "one\ntwo\n", "b.txt": "bee\n", "deep/c.txt": "sea\n"}
CASES = []


def case(f):
    CASES.append(f)
    return f


class Bad(Exception):
    pass


class Bx:
    """bx in a tmux and a folder of its own. `T` in what is typed makes text that is in no command line."""

    def __init__(self, name, args="b.txt a.txt", shell="/bin/zsh", cols=100, rows=24):
        self.dir = pathlib.Path(tempfile.mkdtemp(prefix="bxterm")).resolve()
        self.home, self.work = self.dir / "home", self.dir / "work"
        self.home.mkdir()
        (self.home / ".zshrc").write_text("PS1='$ '\n")
        for f, text in FILES.items():
            (self.work / f).parent.mkdir(parents=True, exist_ok=True)
            (self.work / f).write_text(text)
        (self.work / ".git").mkdir()
        self.tmux = ["tmux", "-L", f"bxterm{os.getpid()}-{name}", "-f", "/dev/null"]
        env = f"HOME='{self.home}' SHELL={shell} TERM=xterm-256color COLORTERM=truecolor"
        self.run("new-session", "-d", "-x", str(cols), "-y", str(rows), f"cd '{self.work}'; env {env} '{bx}' {args}; echo EXIT $?; exec sleep 60")
        self.run("set", "-g", "escape-time", "0")
        self.see("NOR")
        self.before = self.sums()

    def run(self, *a):
        return subprocess.run([*self.tmux, *a], capture_output=True, text=True).stdout

    def screen(self):
        return self.run("capture-pane", "-p")

    def sums(self):
        return {str(p.relative_to(self.work)): hashlib.sha256(p.read_bytes()).hexdigest() for p in sorted(self.work.rglob("*")) if p.is_file()}

    def until(self, what, good, secs=5):
        end = time.time() + secs
        while not (got := good()):
            if time.time() > end:
                raise Bad(f"{what}\n{self.screen().rstrip()}")
            time.sleep(0.02)
        return got

    def see(self, text, secs=5):
        self.until(f"never saw {text!r}", lambda: text in self.screen(), secs)

    def gone(self, text, secs=5):
        self.until(f"still saw {text!r}", lambda: text not in self.screen(), secs)

    def type(self, *keys):
        """Text as it is, or a key's name for tmux when it starts with a dash: `-Enter`."""
        for k in keys:
            self.run("send-keys", *([k[1:]] if k[0] == "-" and len(k) > 2 else ["-l", k.replace(";", "\\;") if k.endswith(";") else k]))
            # A key soon after Escape would be one with Alt.
            time.sleep(0.06 if k == "-Escape" else 0.02)

    def line(self, text):
        self.type(text, "-Enter")

    def terminal(self, command=""):
        """Open a terminal in this view, and for a shell wait until it is one, print a mark and note its process."""
        self.line(":terminal! " + command if command else ":terminal!")
        if not command:
            self.line(f"echo $$ > '{self.dir}/pid'; echo MARK$((40+2))")
            self.see("MARK42")

    def leave(self):
        """Stop typing into the terminal."""
        self.type("-C-\\")
        self.see(" NOR ")

    def shell(self):
        return int((self.dir / "pid").read_text())

    def quit(self, how=":qa"):
        self.line(how)
        self.see("EXIT 0", 3)

    def same(self, **but):
        """Every file as it was, `but` for those that should now hold what is given."""
        want = dict(self.before)
        for f, text in but.items():
            want[f.replace("_", ".")] = hashlib.sha256(text.encode()).hexdigest()
        now = self.sums()
        if now != want:
            raise Bad(f"files changed: {sorted(set(now.items()) ^ set(want.items()))}")

    def dead(self, *pids, secs=3):
        self.until(f"still running: {pids}", lambda: not any(alive(p) for p in pids), secs)

    def end(self):
        self.run("kill-server")
        shutil.rmtree(self.dir, ignore_errors=True)


def alive(pid):
    return bool(subprocess.run(["ps", "-o", "pid=", "-p", str(pid)], capture_output=True, text=True).stdout.strip())


# What a terminal shows is no file's text.


@case
def w_has_nowhere_to_write(t):
    t.terminal()
    for how in (":w", ":wa", ":w!", ":wq", ":up", ":wbc"):
        t.leave()
        t.line(how)
        time.sleep(0.15)
        t.see("[terminal]")
        t.type("i")
        t.see(" TERM ")
    t.same()
    t.leave()
    t.quit()
    t.same()


@case
def w_path_writes_a_copy(t):
    t.terminal()
    t.leave()
    t.line(":w copy.txt")
    t.see("written")
    t.see("[terminal]")
    copy = (t.work / "copy.txt").read_text()
    if "MARK42" not in copy or not copy.endswith("\n"):
        raise Bad(f"the copy holds {copy!r}")
    # Later output and saves leave the copy alone.
    t.type("i")
    t.line("echo LATER$((1+1))")
    t.see("LATER2")
    t.leave()
    for how in (":w", ":wa", ":x copy.txt"):
        t.line(how)
        time.sleep(0.15)
    t.same(copy_txt=copy)


@case
def w_path_spares_an_open_file(t):
    t.terminal()
    t.leave()
    for path in ("a.txt", "b.txt"):
        t.line(f":w {path}")
        t.see("already exists")
    t.quit()
    t.same()


@case
def editing_the_text_changes_nothing(t):
    t.terminal()
    for keys in (["%", "d"], ["%", "c"], ["g", "g", "O"], ["x", "p"], ["%", ">"], ["%", "|", "sort", "-Enter"], ["%", "R"], ["r", "x"], [":mv moved.txt", "-Enter"], [":sort", "-Enter"], [":line-ending crlf", "-Enter"], [":read a.txt", "-Enter"], ["u"], ["%", "~"], ["%", "J"]):
        t.leave()
        t.type(*keys, "-Escape")
        time.sleep(0.05)
        t.line(":wa")
        time.sleep(0.05)
        if "MARK42" not in t.screen():
            raise Bad(f"{keys} changed the text\n{t.screen()}")
        t.type("i")
        t.see(" TERM ")
    t.same()
    t.line("echo STILL$((1+1))")
    t.see("STILL2")
    t.leave()
    t.quit()
    t.same()


@case
def the_file_below_is_not_edited(t):
    t.terminal()
    t.leave()
    t.type("%", "d", "-Escape")
    for how in (":w", ":wa", ":bp", ":wa"):
        t.line(how)
        time.sleep(0.1)
    t.quit()
    t.same()


# Buffers and views.


@case
def bc_ends_the_program(t):
    t.terminal()
    t.line("sleep 98765 &")
    pids = t.until("no job", lambda: subprocess.run(["pgrep", "-P", str(t.shell())], capture_output=True, text=True).stdout.split())
    t.leave()
    t.line(":bc")
    t.dead(t.shell(), *map(int, pids))
    t.gone("[terminal]")
    t.see("one")
    # The file is back, and takes edits as before.
    t.type("i", "X", "-Escape")
    t.line(":w")
    t.see("written")
    t.same(a_txt="Xone\ntwo\n")
    t.quit()


@case
def bn_keeps_it_running(t):
    t.terminal()
    t.line("kept=yes")
    t.leave()
    t.line(":bn")
    t.gone("[terminal]")
    t.type("i", "Q", "-Escape")
    t.see("Qbee")
    t.line(":w")
    t.see("written")
    t.line(":bp")
    t.see("[terminal]")
    t.type("i")
    t.line("echo $kept$kept")
    t.see("yesyes")
    t.leave()
    t.quit()
    if (t.work / "a.txt").read_text() == "Qone\ntwo\n":
        t.same(a_txt="Qone\ntwo\n")
    else:
        t.same(b_txt="Qbee\n")


@case
def ga_goes_and_comes_back(t):
    t.terminal()
    t.leave()
    t.type("g", "a")
    t.gone("[terminal]")
    t.type("g", "a")
    t.see("[terminal]")
    t.type("i")
    t.line("echo BACK$((1+1))")
    t.see("BACK2")
    t.leave()
    t.quit()
    t.same()


@case
def q_closes_the_view_only(t):
    t.line(":vsplit")
    t.terminal()
    t.leave()
    t.line(":q")
    t.gone("[terminal]")
    if not alive(t.shell()):
        raise Bad("the shell ended with its view")
    t.type("g", "a")
    t.see("[terminal]")
    t.line(":q")
    t.see("EXIT 0")
    t.dead(t.shell())
    t.same()


@case
def unsaved_files_still_stop_a_quit(t):
    t.type("i", "X", "-Escape")
    t.terminal()
    t.leave()
    t.line(":qa")
    t.see("1 unsaved buffer")
    if not alive(t.shell()):
        raise Bad("the shell is gone though bx did not quit")
    t.quit(":qa!")
    t.dead(t.shell())
    t.same()


# How programs end.


@case
def exit_brings_the_file_back(t):
    t.terminal()
    t.line("exit")
    t.gone("[terminal]")
    t.see("one")
    t.type("i", "X", "-Escape")
    t.line(":w")
    t.see("written")
    t.quit()
    t.same(a_txt="Xone\ntwo\n")


@case
def a_command_leaves_its_output(t):
    t.terminal("seq 5; echo DONE$((1+1)); exit 3")
    t.see("DONE2")
    t.see("exit status 3")
    t.see(" NOR ")
    t.line(":w")
    time.sleep(0.1)
    t.line(":w out.txt")
    t.see("written")
    out = (t.work / "out.txt").read_text()
    if out.rstrip("\n") != "1\n2\n3\n4\n5\nDONE2":
        raise Bad(repr(out))
    t.quit()
    t.same(out_txt=out)


@case
def a_command_that_is_not_there(t):
    t.terminal("no-such-program")
    t.see("exit status 127")
    t.quit()
    t.same()


@case
def quitting_ends_everything(t):
    t.terminal()
    t.line("sleep 98764 & sleep 98763 & sleep 98762")
    pids = t.until("no jobs", lambda: len(p := subprocess.run(["pgrep", "-P", str(t.shell())], capture_output=True, text=True).stdout.split()) == 3 and p)
    t.leave()
    t.quit()
    t.dead(t.shell(), *map(int, pids))
    t.same()


@case
def quitting_past_a_program_that_ignores_hang_up(t):
    t.terminal()
    t.line(f"""python3 -c 'import signal,time,os; [signal.signal(s, signal.SIG_IGN) for s in (1,2,3,15)]; open("{t.dir}/deaf","w").write(str(os.getpid())); print("DE"+"AF"); time.sleep(60)'""")
    t.see("DEAF")
    deaf = int((t.dir / "deaf").read_text())
    t.leave()
    begun = time.time()
    t.quit()
    if time.time() - begun > 1.5:
        raise Bad(f"quitting took {time.time() - begun:.1f} s")
    t.dead(t.shell(), deaf)
    t.same()


@case
def killing_bx_ends_the_shell(t):
    t.type("i", "X", "-Escape")
    t.terminal()
    t.line("sleep 98761 & sleep 98760")
    pids = t.until("no jobs", lambda: len(p := subprocess.run(["pgrep", "-P", str(t.shell())], capture_output=True, text=True).stdout.split()) == 2 and p)
    me = int(subprocess.run(["ps", "-o", "ppid=", "-p", str(t.shell())], capture_output=True, text=True).stdout)
    if "bx" not in subprocess.run(["ps", "-o", "comm=", "-p", str(me)], capture_output=True, text=True).stdout:
        raise Bad("the shell's parent is not bx")
    # A shell that is hung up while it starts a job may leave the job running.
    time.sleep(0.5)
    os.kill(me, signal.SIGKILL)
    t.see("EXIT 137")
    t.dead(t.shell(), *map(int, pids))
    t.same()


@case
def wide_text_stays_inside_its_view(t):
    """Two-column characters at every offset, in a view of odd width beside a file."""
    (t.work / "wide.py").write_text("for i in range(300): print(' ' * (i % 3) + '日本🙂한' * 40)\nprint('END', flush=True)\nimport time; time.sleep(60)\n")
    t.line(":vsplit a.txt")
    t.terminal("python3 wide.py")
    t.see("END")
    for w in (100, 99, 98, 97):
        t.run("resize-window", "-t", "s", "-x", str(w), "-y", "24")
        time.sleep(0.25)
        # The bar between the views is in the same column on every row.
        rows = [r for r in t.screen().split("\n") if "│" in r]
        at = {sum(2 if unicodedata.east_asian_width(c) in "WF" else 1 for c in r[: r.index("│")]) for r in rows}
        if len(rows) < 20 or len(at) != 1: raise Bad(f"at width {w} the views' bar is in columns {at} on {len(rows)} rows")


@case
def a_paste_goes_to_the_program(t):
    """As one paste where the program asks for that."""
    t.terminal()
    t.run("set-buffer", "echo PAS$((1+1))TED")
    t.run("paste-buffer", "-p")
    t.type("-Enter")
    t.see("PAS2TED")
    (t.work / "paste.py").write_text("""import sys,termios,tty
o=termios.tcgetattr(0); tty.setraw(0); sys.stdout.write('\\x1b[?2004hREADY'); sys.stdout.flush()
b=b''
while not b.endswith(b'~~'): b+=sys.stdin.buffer.raw.read(100)
termios.tcsetattr(0,termios.TCSANOW,o); print('\\r\\nGOT', b)
""")
    t.line("clear; python3 paste.py")
    t.see("READY")
    t.run("set-buffer", "ab\ncé~")
    t.run("paste-buffer", "-p", "-r")
    t.type("~")
    t.see("GOT")
    if "\\x1b[200~ab\\nc\\xc3\\xa9~\\x1b[201~~" not in (got := t.screen().replace("\n", "")):
        raise Bad(got)
    (t.work / "paste.py").unlink()


@case
def the_wheel_goes_back_through_the_output(t):
    """And typing goes on at the prompt."""
    t.terminal()
    t.line("seq 1 200; echo LAST")
    t.see("LAST")
    wheel = lambda up, n: [t.type(f"\x1b[<{64 if up else 65};10;5M") for _ in range(n)]
    wheel(True, 10)
    t.gone("LAST")
    if not re.search(r"^ *\d* *165$", t.screen(), re.M): raise Bad(t.screen())
    t.line("echo BACK$((1+1))")
    t.see("BACK2")
    wheel(True, 5)
    t.gone("BACK2")
    wheel(False, 6)
    t.see("BACK2")
    t.line("echo MORE$((1+1))")
    t.see("MORE2")
    t.same()


@case
def after_the_wheel_ctrl_backslash_stays_in_the_text(t):
    """What is typed then is for bx, not for the shell."""
    t.terminal()
    t.line("seq 1 200; echo LAST")
    t.see("LAST")
    t.type(*["\x1b[<64;10;5M"] * 5)
    t.gone("LAST")
    t.type("-C-\\")
    t.line("/^77$")
    t.see(" NOR ")
    if not re.search(r"^ *\d+ +77$", t.screen(), re.M): raise Bad(t.screen())
    t.type("i")
    t.line("echo BACK$((1+1))")
    t.see("BACK2")
    t.same()


@case
def the_wheel_goes_to_a_program_that_wants_it(t):
    (t.work / "wheel.py").write_text("""import sys,termios,tty
o=termios.tcgetattr(0); tty.setraw(0); sys.stdout.write('\\x1b[?1000h\\x1b[?1006hREADY'); sys.stdout.flush()
b=b''
while b.count(b'M')<2: b+=sys.stdin.buffer.raw.read(100)
termios.tcsetattr(0,termios.TCSANOW,o); print('\\x1b[?1000l\\r\\nGOT', b)
""")
    t.terminal()
    t.line("python3 wheel.py")
    t.see("READY")
    t.type("\x1b[<64;10;5M", "\x1b[<65;12;6M")
    t.see("GOT")
    if "\\x1b[<64;10;5M\\x1b[<65;12;6M" not in t.screen(): raise Bad(t.screen())
    (t.work / "wheel.py").unlink()


@case
def alt_h_goes_to_the_neighbour_used_last(t):
    """a.txt over b.txt on the left, a tall c.txt on the right."""
    t.line(":vsplit deep/c.txt")
    t.type("-M-h")
    t.line(":hsplit b.txt")
    where = lambda: re.search(r" NOR +(\S+)", t.screen())[1]
    for keys, want in [(["-M-l"], "deep/c.txt"), (["-M-h"], "b.txt"), (["-M-k"], "a.txt"), (["-M-l"], "deep/c.txt"), (["-M-h"], "a.txt"), (["-M-j", "-M-l", "-M-h"], "b.txt")]:
        t.type(*keys)
        time.sleep(0.1)
        if where() != want: raise Bad(f"after {keys} in {where()}, not {want}\n{t.screen()}")


def one(f):
    begun = time.time()
    t = None
    try:
        t = Bx(f.__name__)
        f(t)
        return f.__name__, None, time.time() - begun
    except (Bad, OSError, ValueError) as e:
        return f.__name__, f"{type(e).__name__}: {e}", time.time() - begun
    finally:
        if t:
            t.end()


def main():
    words = sys.argv[2:]
    todo = [f for f in CASES if not words or any(w in f.__name__ for w in words)]
    begun = time.time()
    with concurrent.futures.ThreadPoolExecutor(6) as pool:
        done = list(pool.map(one, todo))
    bad = [d for d in done if d[1]]
    for name, why, _ in bad:
        print(f"BAD {name}: {why}\n")
    print(f"{len(done)} cases, {len(bad)} bad, in {time.time() - begun:.0f} s")
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
