#!/usr/bin/env python3
"""Type in the real program as a terminal with the kitty keyboard protocol does.

usage: keys.py COMMAND [WORD]    COMMAND is bx, or another editor to compare with
                                 WORD runs only the cases whose name holds it

The terminal here sends each key the way the flags the editor asked for say. Between the keys it
sends keys that type nothing: Shift alone, Caps Lock, volume. They must change nothing, so every
case ends in a saved file with the same text as without them. A terminal that sends more than it
was asked for must do no harm either, so these come whatever the flags are.
"""
import concurrent.futures, fcntl, os, pathlib, pty, re, select, shlex, shutil, struct, sys, tempfile, termios, time

ESC, RET, BACK = "\x1b", "\r", "\x7f"
TEXT = "one two\nthree\n"
# What is typed, with `~` where the silent keys go and `_` for a pause; then the file, and its text.
SILENT = {
    "insert": ("i~a~b~" + ESC, "a", "abone two\nthree\n"),
    "prompt": (":~s~o~r~t~\x15w c~.txt~" + RET + "_", "c.txt", TEXT),
    "search": ("/~t~h~r~" + RET + "~d", "a", "one two\nee\n"),
    "picker": (" ~f_~b~e~e~" + RET + "_iZ" + ESC, "bee", "Zbee\n"),
    "g": ("g~e~iZ" + ESC, "a", "one two\nZthree\n"),
    "r": ("r~x", "a", "xne two\nthree\n"),
    "f": ("f~w~d", "a", "o\nthree\n"),
    "count": ("2~l~iZ" + ESC, "a", "onZe two\nthree\n"),
    "m i w": ("m~i~w~d", "a", " two\nthree\n"),
    "C-w": ("\x17~o~iZ" + ESC, "a", "Zone two\nthree\n"),
    "register": ('x"~a~yd"~a~p', "a", "three\none two\n"),
    "select": ("v~l~l~d", "a", " two\nthree\n"),
    "insert C-r": ("eyi\x12~\"~" + ESC, "a", "oneone two\nthree\n"),
    "backspace": ("i~a~b~" + BACK + "~" + ESC, "a", "aone two\nthree\n"),
    "prompt backspace": (":~w c~x~" + BACK + "~.txt~" + RET + "_", "c.txt", TEXT),
    "macro": ("Q~A~b~" + ESC + "~Qq", "a", "one twobb\nthree\n"),
}
KEYS = {
    "Shift": (57441, 2), "Control": (57442, 5), "Option": (57443, 3), "Command": (57444, 9), "right Shift": (57447, 2),
    "AltGr": (57453, 1), "Caps Lock": (57358, 65), "Num Lock": (57360, 129), "Print Screen": (57361, 1), "Menu": (57363, 1),
    "keypad 5 without Num Lock": (57427, 1), "volume up": (57439, 1),
}
# Keys that do type, as Ghostty's encoder sends them: with flags 31, with fewer, and the character.
TYPED = [
    ("\x1b[55;3;124u\x1b[55;3:3u", "|", "|"), ("\x1b[56;3;91u\x1b[56;3:3u", "[", "["), ("\x1b[98;3;8747u\x1b[98;3:3u", "∫", "∫"),
    ("\x1b[50;;64u\x1b[50;1:3u", "@", "@"), ("\x1b[246::59;;246u\x1b[246::59;1:3u", "ö", "ö"), ("\x1b[101;;233u\x1b[101;1:3u", "é", "é"),
    ("你", "你", "你"), ("\x1b[97;65;65u\x1b[97;65:3u", "A", "A"), ("\x1b[97:65;2;65u\x1b[97;2:3u", "A", "A"),
    ("\x1b[106;;106u\x1b[106;1:2;106u\x1b[106;1:3u", "jj", "jj"), ("\x1b[57400;;49u\x1b[57400::49;1:3u", "1", "1"),
    ("\x1b[57413;;43u\x1b[57413::43;1:3u", "+", "+"),
    ("\x1b[57404u", "\x1b[57404u", "5"), ("\x1b[57409u", "\x1b[57409u", "."),
    # A character of a symbol font, is text though it lies near the key codes.
    ("\x1b[0;;57520u", "\ue0b0", "\ue0b0"),
]


def encode(c, flags):
    o = ord(c)
    if flags & 8:
        if c == BACK:
            return "\x1b[127u\x1b[127;1:3u"
        if c == RET or c == ESC:
            return f"\x1b[{o if c == ESC else 13}u\x1b[{o if c == ESC else 13};1:3u"
        if o < 32:
            return f"\x1b[{o + 96};5u\x1b[{o + 96};5:3u"
        if c.isupper():
            return f"\x1b[{ord(c.lower())}:{o};2;{o}u\x1b[{ord(c.lower())};2:3u"
        return f"\x1b[{o};;{o}u\x1b[{o};1:3u"
    if flags & 1 and c == ESC:
        return "\x1b[27u"
    if flags & 1 and o < 32 and c != RET:
        return f"\x1b[{o + 96};5u"
    return c


class Editor:
    def __init__(self, command, dir):
        self.flags, self.asked, self.out = 0, 0, b""
        self.pid, self.fd = pty.fork()
        if self.pid == 0:
            os.chdir(dir)
            os.environ.update(HOME=str(dir / "home"), TERM="xterm-256color", COLORTERM="truecolor")
            argv = [*shlex.split(command), "a.txt"]
            os.execvp(argv[0], argv)
        fcntl.ioctl(self.fd, termios.TIOCSWINSZ, struct.pack("HHHH", 24, 80, 0, 0))

    def read(self, secs, until=b""):
        """Answer as a terminal does, for so long or until the text is seen. False when the editor is gone."""
        end = time.time() + secs
        while time.time() < end:
            if not select.select([self.fd], [], [], 0.01)[0]:
                continue
            try:
                b = os.read(self.fd, 1 << 16)
            except OSError:
                b = b""
            if not b:
                return False
            for m in re.finditer(rb"\x1b\[(?:([>=])(\d+)[;\d]*u|(<)\d*u|(\?u)|(0?c))", b):
                if m[1]:
                    self.flags = self.asked = int(m[2])
                elif m[3]:
                    self.flags = 0
                else:
                    os.write(self.fd, b"\x1b[?%du" % self.flags if m[4] else b"\x1b[?62;22c")
            self.out += b
            if until and until in self.out:
                break
        return True

    def send(self, s):
        os.write(self.fd, s.encode())
        self.read(0.012)

    def finish(self):
        """Save, quit, and say whether that went well."""
        for c in ":wqa" + RET:
            self.send(encode(c, self.flags))
        gone = not self.read(2)
        if not gone:
            os.kill(self.pid, 9)
        os.waitpid(self.pid, 0)
        os.close(self.fd)
        return gone


def run(command, name, typed, silent, file, want):
    dir = pathlib.Path(tempfile.mkdtemp(prefix="bxkeys")).resolve()
    try:
        (dir / "home").mkdir()
        (dir / ".git").mkdir()
        (dir / "a.txt").write_text(TEXT)
        (dir / "bee.txt").write_text("bee\n")
        e = Editor(command, dir)
        e.read(5, b"three")
        e.read(0.15)
        for c in typed if isinstance(typed, list) else [None, *typed]:
            if c is None:
                continue
            if isinstance(c, tuple):
                e.send(c[0] if e.flags & 8 else c[1])
            elif c == "~":
                if silent:
                    code, mods = silent
                    e.send(f"\x1b[{code};{mods}u\x1b[{code};1:3u")
            elif c == "_":
                e.read(0.4)
            else:
                e.send(encode(c, e.flags))
        quit = e.finish()
        path = dir / (file if "." in file else file + ".txt")
        got = path.read_text() if path.exists() else None
        if got == want and quit:
            return name, None, e.asked
        return name, f"{got!r}, not {want!r}" + ("" if quit else "; it did not quit"), e.asked
    finally:
        shutil.rmtree(dir, ignore_errors=True)


def main():
    command, only = sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else ""
    if os.path.exists(command):
        command = shlex.quote(os.path.abspath(command))
    jobs = [(where, typed, None, file, want) for where, (typed, file, want) in SILENT.items()]
    jobs += [(f"{key}: {where}", typed, code, file, want) for key, code in KEYS.items() for where, (typed, file, want) in SILENT.items()]
    # What types a character must type it, in the text, in a prompt and after `r`.
    for full, few, text in TYPED:
        k = (full, few)
        jobs.append((f"{text} typed: insert", ["i", k, ESC], None, "a", text + TEXT))
        jobs.append((f"{text} typed: prompt", [*":w x", k, *".txt", RET, "_"], None, f"x{text}.txt", TEXT))
        if len(text) == 1:
            jobs.append((f"{text} typed: r", ["r", k], None, "a", text + TEXT[1:]))
    # Command with a letter belongs to the terminal or the system: here it is no `d`.
    d = ("\x1b[100;9u\x1b[100;9:3u", "\x1b[100;9u")
    jobs.append(("Command+d: normal", [d], None, "a", TEXT))
    jobs.append(("F25: insert", ["i", ("\x1b[57388u\x1b[57388;1:3u", "\x1b[57388u"), ESC], None, "a", TEXT))
    jobs.append(("Alt+Backspace: insert", [*"iab cd", ("\x1b[127;3u\x1b[127;3:3u", "\x1b\x7f"), ESC], None, "a", "ab " + TEXT))
    jobs = [j for j in jobs if only in j[0]]
    begun = time.time()
    with concurrent.futures.ThreadPoolExecutor(6) as pool:
        done = list(pool.map(lambda j: run(command, *j), jobs))
    bad = [(n, why) for n, why, _ in done if why]
    for n, why in bad:
        print(f"BAD {n}: {why}")
    print(f"{len(done)} cases, {len(bad)} bad, in {time.time() - begun:.0f} s; the editor asked for flags {sorted({f for *_, f in done})}")
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
