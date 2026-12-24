#!/usr/bin/env python3
"""Run programs in bx's terminal and in plain tmux with the same keys, and compare every cell: text,
colours and style.  usage: screens.py BX [NAME...]

The user's own shell and claude run with their real settings. The shell's history goes elsewhere."""
import concurrent.futures, fcntl, os, pathlib, pty, re, select, shutil, struct, subprocess, sys, tempfile, termios, time

bx = os.path.abspath(sys.argv[1])
W, H = 110, 34
root = pathlib.Path(tempfile.mkdtemp(prefix="bxscreens")).resolve()
HOME = os.path.expanduser("~")
VARS = f"-u TMUX -u TMUX_PANE -u TERM_PROGRAM -u TERM_PROGRAM_VERSION HOME='{HOME}' ZDOTDIR='{root}/zsh' TERM=xterm-256color COLORTERM=truecolor LESSHISTFILE=-"
(root / "zsh").mkdir()
(root / "zsh/.zshrc").write_text(f"source '{HOME}/.zshrc'\nHISTFILE='{root}/zsh/history'\n")
(root / "home").mkdir()
code = "".join(f"int f{i}(char *s) {{ return s[{i}] == 'é' ? {i} : 0; }} // 日本語 🙂 line {i}\n" for i in range(200))

# What to run; then keys, `-Name` for a named one, each step compared once both stand still.
CASES = {
    "zsh": ("exec zsh", [["ls -G /usr", "-Enter"], ["printf '\\033[1;31mred\\033[0m \\033[4;38;5;208mline\\033[0m \\033[48;2;10;60;90mblue\\033[0m\\n'", "-Enter"], ["echo " + "wrap me " * 30], ["-C-a", "-C-k", "git -C / st"], ["-C-u", "clear", "-Enter"], ["seq 60", "-Enter"], ["ec", "-Tab"]]),
    "vim": ("vim -n -u NONE -N -c 'syntax on' -c 'set ruler number' code.c", [["20j"], [":split", "-Enter"], ["-C-f", "-C-f"], ["onew text é 日本", "-Escape"], ["/line 77", "-Enter"], ["v5jd"], ["u"], [":set list nowrap", "-Enter"], [":help", "-Enter"]]),
    "less": ("less code.c", [["-Space"], ["/line 9", "-Enter"], ["n", "n"], ["b"], ["G"], ["g", "10j"], ["-S", "-Enter"], ["h"], ["q"]]),
    "fzf": ("ls -R /usr/share/zoneinfo | fzf", [["Eur"], ["-Up", "-Up"], ["-BSpace"], ["-C-u", "zzzzz"], ["-C-u", "-PageUp"]]),
    "claude": ("cd '" + os.path.dirname(os.path.dirname(os.path.abspath(__file__))) + "'; exec claude", [["/"], ["-Down", "-Down"], ["-Escape"], ["-C-u", "not sent é 日本"], ["-C-u"]]),
}
# Screens that never stand still are recorded once, and the recording shown in both.
RECORDED = {"top": ("top -s 1 -l 0", 3.5), "claude recorded": ("claude", 4), "htop": ("htop -d 5", 3)}
bad = 0


class Pane:
    def __init__(self, name, rows, command, cwd):
        self.tmux = ["tmux", "-L", f"bxscr{os.getpid()}{name}", "-f", "/dev/null"]
        self.run("new-session", "-d", "-x", str(W), "-y", str(rows), command, cwd=cwd)
        self.run("set", "-g", "escape-time", "0")
        self.run("set", "-g", "default-terminal", "tmux-256color")

    def run(self, *a, cwd=None):
        return subprocess.run([*self.tmux, *a], capture_output=True, text=True, cwd=cwd).stdout

    def shot(self):
        return self.run("capture-pane", "-e", "-p", "-N")

    def cursor(self):
        """Its row and column, when it shows."""
        x, y, on = self.run("display-message", "-p", "#{cursor_x} #{cursor_y} #{cursor_flag}").split()
        return (int(y), int(x)) if on == "1" else None

    def still(self, secs=6, quiet=0.35):
        end, last, since = time.time() + secs, None, time.time()
        while time.time() < end:
            now = self.shot()
            if now != last:
                last, since = now, time.time()
            elif time.time() - since > quiet:
                break
            time.sleep(0.05)
        return last

    def type(self, keys):
        for k in keys:
            self.run("send-keys", *([k[1:]] if k[0] == "-" and len(k) > 2 else ["-l", k]))
            time.sleep(0.05)


def cells(shot, rows):
    """{(row, column): (character, foreground, background, style)}, blanks left out."""
    out = {}
    fg, bg, st = "", "", frozenset()
    for r, line in enumerate(shot.split("\n")[:rows]):
        c = 0
        for m in re.finditer(r"\x1b\[([\d;:]*)m|\x1b\]8;.*?\x1b\\|\x1b\(.|(.)", line):
            if m[1] is not None:
                p = [x for x in re.split("[;]", m[1] or "0")]
                i = 0
                while i < len(p):
                    n = p[i]
                    if n in ("", "0"): fg, bg, st = "", "", frozenset()
                    elif n in ("38", "48"):
                        k = 5 if p[i + 1] == "2" else 3
                        v = ";".join(p[i + 1:i + k])
                        i += k - 1
                        if n == "38": fg = v
                        else: bg = v
                    elif n == "39": fg = ""
                    elif n == "49": bg = ""
                    elif n.isdigit() and (30 <= int(n) <= 37 or 90 <= int(n) <= 97): fg = "5;%d" % (int(n) - 30 if int(n) < 90 else int(n) - 82)
                    elif n.isdigit() and (40 <= int(n) <= 47 or 100 <= int(n) <= 107): bg = "5;%d" % (int(n) - 40 if int(n) < 100 else int(n) - 92)
                    else: st = st | {n}
                    i += 1
            elif m[2]:
                ch = m[2]
                if ch in "\ufe0f\u200d" or 0x300 <= ord(ch) < 0x370: continue
                wide = 2 if ord(ch) >= 0x1100 and (ord(ch) < 0x1160 or 0x2e80 <= ord(ch) < 0xa4d0 or 0xac00 <= ord(ch) < 0xd7a4 or 0xff00 <= ord(ch) < 0xff61 or 0x1f300 <= ord(ch) < 0x1faff) else 1
                out[r, c] = (ch, fg, bg, st)
                c += wide
    return out


PROGRAMS = {"vim", "less", "claude"}


def compare(name, step, a, b, ground, cursor):
    """`a` is bx, whose own text colours stand for the default ones, and whose cursor is a cell in reverse."""
    one, two = cells(a, H), cells(b, H)
    if cursor:
        x = two.get(cursor, (" ", "", "", frozenset()))
        two[cursor] = (*x[:3], x[3] ^ {"7"})
    differ = []
    for k in sorted(set(one) | set(two)):
        x, y = one.get(k, (" ", "", "", frozenset())), two.get(k, (" ", "", "", frozenset()))
        x = (x[0], "" if x[1] == ground[0] else x[1], "" if x[2] == ground[1] else x[2], x[3])
        # The colour of a blank cell's text cannot be seen.
        if x[0] == y[0] == " " and not (x[3] | y[3]) & {"4", "7", "9"}: x, y = (" ", "", x[2], ""), (" ", "", y[2], "")
        if x != y: differ.append((k, x, y))
    say = f"{name:16} {step:28} {W * H - len(differ)} of {W * H} cells the same"
    for k, x, y in differ[:4]: say += f"\n      {k}: bx {x}, tmux {y}"
    if differ and os.environ.get("SHOW"): say += "\n" + a + "\n-----\n" + b
    return bool(differ), say


def in_bx(name, command, cwd):
    script = cwd / "run.sh"
    script.write_text(f"exec env {VARS} sh -c '{command.replace(chr(39), chr(39) + chr(92) + chr(39) * 2)}'\n")
    p = Pane("b" + name, H + 2, f"env HOME='{root}/home' TERM=tmux-256color COLORTERM=truecolor '{bx}' -c /dev/null", cwd)
    p.still()
    p.type([":terminal! sh run.sh", "-Enter"])
    return p


def record(command, secs, cwd, out):
    pid, fd = pty.fork()
    if pid == 0:
        os.chdir(cwd)
        os.execvp("sh", ["sh", "-c", f"exec env {VARS} {command}"])
    fcntl.ioctl(fd, termios.TIOCSWINSZ, struct.pack("HHHH", H, W, 0, 0))
    got, end = b"", time.time() + secs
    while time.time() < end:
        if select.select([fd], [], [], 0.05)[0]:
            try: got += os.read(fd, 65536)
            except OSError: break
    os.kill(pid, 9)
    os.waitpid(pid, 0)
    out.write_bytes(got)
    return len(got)


def one(name):
    cwd = root / ("in-" + name.replace(" ", "-"))
    cwd.mkdir()
    (cwd / "code.c").write_text(code)
    said, wrong = [], 0
    if name in RECORDED:
        command, secs = RECORDED[name]
        if not shutil.which(command.split()[0]): return 0, [f"{name:16} is not installed"]
        n = record(command, secs, cwd, cwd / "bytes")
        command, steps = "stty raw -echo; cat bytes; sleep 60", []
        said.append(f"{name:16} recorded, {n} bytes")
    else:
        command, steps = CASES[name]
        if name in PROGRAMS and not shutil.which(name): return 0, [f"{name:16} is not installed"]
    a, b = in_bx(name.replace(" ", ""), command, cwd), None
    try:
        b = Pane("t" + name.replace(" ", ""), H, "sh run.sh", cwd)
        for step in [["start"], *steps]:
            if step != ["start"]:
                a.type(step)
                b.type(step)
            x, y = a.still(), b.still()
            w, s = compare(name, " ".join(step)[:28], x, y, ground, b.cursor())
            wrong += w
            said.append(s)
    finally:
        a.run("kill-server")
        if b: b.run("kill-server")
    return wrong, said


# bx's own text colours, from a character without any.
p = Pane("ground", H + 2, f"env HOME='{root}/home' TERM=tmux-256color COLORTERM=truecolor '{bx}' -c /dev/null", root)
p.still()
p.type([":terminal! printf Q; sleep 9", "-Enter"])
time.sleep(0.6)
ground = cells(p.shot(), 1)[0, 0][1:3]
p.run("kill-server")
names = sys.argv[2:] or [*CASES, *RECORDED]
with concurrent.futures.ThreadPoolExecutor(4) as pool:
    for wrong, said in pool.map(one, names):
        bad += wrong
        print("\n".join(said), flush=True)
shutil.rmtree(root, ignore_errors=True)
print(bad, "screens differ")
sys.exit(bool(bad))
