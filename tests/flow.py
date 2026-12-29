#!/usr/bin/env python3
"""What happens in which order: jobs, the steps of a bound key, and language servers that are slow or go away.

usage: flow.py BX [WORD]    WORD runs only the cases whose name holds it
"""
import concurrent.futures, fcntl, json, os, pathlib, pty, re, select, shutil, struct, sys, tempfile, termios, threading, time

ESC, RET = "\x1b", "\r"


def serve(name, log, how):
    """A language server that answers what `how` says, as late as it says, and writes down what it is told."""
    lock = threading.Lock()

    def send(d):
        b = json.dumps(d).encode()
        with lock:
            sys.stdout.buffer.write(b"Content-Length: %d\r\n\r\n" % len(b) + b)
            sys.stdout.buffer.flush()

    def answer(m):
        what = m["method"]
        time.sleep(how.get("delay", {}).get(what, 0))
        if what in how.get("dies", []):
            os._exit(1)
        if what in how.get("refuses", []):
            return send({"jsonrpc": "2.0", "id": m["id"], "error": {"code": -32000, "message": "refused " + what}})
        send({"jsonrpc": "2.0", "id": m["id"], "result": {"capabilities": how["caps"]} if what == "initialize" else how.get("answers", {}).get(what)})

    while True:
        n = 0
        while line := sys.stdin.buffer.readline().strip():
            if line.lower().startswith(b"content-length"):
                n = int(line.split(b":")[1])
        if not n:
            return
        m = json.loads(sys.stdin.buffer.read(n))
        with lock, open(log, "a") as f:
            f.write(json.dumps([name, m.get("method"), m.get("params")]) + "\n")
        if "method" in m and "id" in m:
            threading.Thread(target=answer, args=(m,), daemon=True).start()


class Editor:
    """bx in a pty and a folder of its own. `servers` gets the folder and gives each C server's behaviour."""

    def __init__(self, files, args, config="", servers=None):
        self.top = pathlib.Path(tempfile.mkdtemp(prefix="bx-flow")).resolve()
        self.dir, self.log, self.out = self.top / "w", self.top / "log", b""
        # Without a config there is only the one of another editor, which is not for bx.
        conf = self.top / f"home/.config/{'hx2' if config is None else 'bleedhix'}"
        conf.mkdir(parents=True)
        self.dir.mkdir()
        for name, text in files.items():
            (self.dir / name).mkdir() if text is None else (self.dir / name).write_text(text)
        (conf / "config.toml").write_text(f"[editor.lsp]\nenable = {'true' if servers else 'false'}\n{config or OTHERS}")
        if servers:
            all = servers(self.dir)
            text = "".join(f"[language-server.{n}]\ncommand = \"python3\"\nargs = {json.dumps([os.path.abspath(__file__), '--serve', n, str(self.log), json.dumps(how)])}\n" for n, how in all.items())
            (conf / "languages.toml").write_text(text + f'[[language]]\nname = "c"\nlanguage-servers = {json.dumps(list(all))}\n')
        self.pid, self.fd = pty.fork()
        if self.pid == 0:
            os.chdir(self.dir)
            os.environ.update(HOME=str(self.top / "home"), TERM="xterm-256color", COLORTERM="truecolor")
            os.execv(BX, [BX, *args])
        fcntl.ioctl(self.fd, termios.TIOCSWINSZ, struct.pack("HHHH", 30, 110, 0, 0))
        self.wait(0.6)
        if servers:
            self.until(lambda: all.keys() <= {n for n, _, _ in self.told()}, 10)

    def wait(self, secs):
        end = time.time() + secs
        while (left := end - time.time()) > 0:
            if select.select([self.fd], [], [], min(left, 0.02))[0]:
                try:
                    self.out += os.read(self.fd, 1 << 16)
                except OSError:
                    return

    def until(self, good, secs=6):
        end = time.time() + secs
        while not good() and time.time() < end:
            self.wait(0.05)
        self.wait(0.1)

    def send(self, *keys):
        for k in keys:
            os.write(self.fd, k.encode())
            self.wait(0.2)

    def shown(self):
        """What was drawn since the last look, without the escape codes."""
        out, self.out = self.out, b""
        return re.sub(rb"\x1b\[[0-9;?<>=:]*[a-zA-Z]", b"", out).decode("utf8", "replace")

    def text(self, name):
        path = self.dir / name
        return path.read_text() if path.exists() else None

    def told(self, *methods):
        lines = [json.loads(x) for x in self.log.read_text().splitlines()] if self.log.exists() else []
        return [x for x in lines if not methods or x[1] in methods]

    def copies(self, whole=(), utf8=()):
        """Each server's copy of every open file, made from what it was told and read as that server would."""
        out = {}
        for name, method, p in self.told():
            if method == "initialize":
                out[name] = {}
            elif method in ("textDocument/didOpen", "textDocument/didChange", "textDocument/didClose"):
                file = p["textDocument"]["uri"].split("/")[-1]
                if method.endswith("didClose"):
                    del out[name][file]
                elif method.endswith("didOpen"):
                    out[name][file] = p["textDocument"]["text"]
                for c in p.get("contentChanges", []):
                    assert ("range" in c) != (name in whole), f"{name} was told {c}"
                    enc, unit = ("utf-8", 1) if name in utf8 else ("utf-16-le", 2)
                    old = out[name].get(file, "")

                    def at(place):
                        line = old.split("\n")[place["line"]]
                        before = line.encode(enc)[:place["character"] * unit].decode(enc, "replace")
                        return sum(len(x) + 1 for x in old.split("\n")[:place["line"]]) + len(before)

                    out[name][file] = old[:at(c["range"]["start"])] + c["text"] + old[at(c["range"]["end"]):] if "range" in c else c["text"]
        return out

    def close(self):
        try:
            os.kill(self.pid, 9)
        except OSError:
            pass
        os.waitpid(self.pid, 0)
        os.close(self.fd)
        shutil.rmtree(self.top, ignore_errors=True)


CASES = {}


def case(*args, **how):
    def add(f):
        CASES[f.__name__.replace("_", " ")] = (f, args, how)
        return f
    return add


OTHERS = '[editor]\nscrolloff = 1\n[keys.normal]\nX = ":set scrolloff 2"\n'


@case({"a.txt": "aaa\n"}, ["a.txt"], config=None)
def only_bx_s_own_config_is_used(e):
    """There is none at first; saving it makes its folder and uses it at once."""
    e.shown()
    e.send(":get scrolloff" + RET)
    assert "scrolloff = 5" in e.shown()
    e.send(":config-open" + RET, 'itheme = "heisenberg"\r[editor]\rscrolloff = 3\r[keys.normal]\rX = ":set scrolloff 4"', ESC, ":w" + RET)
    assert "and in use" in e.shown()
    assert (e.top / "home/.config/bleedhix/config.toml").read_text().startswith('theme = "heisenberg"\n[editor]\nscrolloff = 3\n')
    e.send(":get scrolloff" + RET)
    assert "scrolloff = 3" in e.shown()
    e.send(":theme" + RET)
    assert "heisenberg" in e.shown()
    e.send("X", ":get scrolloff" + RET)
    assert "scrolloff = 4" in e.shown()


@case({"a.txt": "aaa\n"}, ["a.txt"], config="[editor]\nscrolloff = 3\n")
def a_broken_config_changes_nothing(e):
    e.send(":config-open" + RET, "ggOscrolloff = = 9", ESC)
    e.shown()
    e.send(":w" + RET)
    said = e.shown()
    assert "config.toml, line 1" in said and "nothing in the config was changed" in said
    e.send(":get scrolloff" + RET)
    assert "scrolloff = 3" in e.shown()
    e.send("ggxd", ":w" + RET)
    assert "and in use" in e.shown()


TWO = {"a.txt": "aaa\n", "b.txt": "bbb\n"}


@case(TWO, ["a.txt"])
def wa_saves_the_rest_when_one_has_no_name(e):
    e.send("iX", ESC, ":new" + RET, "iY", ESC, ":o b.txt" + RET, "iZ", ESC)
    e.shown()
    e.send(":wa" + RET)
    assert (e.text("a.txt"), e.text("b.txt")) == ("Xaaa\n", "Zbbb\n")
    # Saving b.txt went well, but that is not all there is to say.
    assert e.shown().rstrip().endswith("no path set!")


@case(TWO, ["a.txt"])
def wqa_stays_when_one_has_no_name(e):
    e.send("iX", ESC, ":new" + RET, "iY", ESC, ":wqa" + RET, ":o b.txt" + RET, "iZ", ESC, ":w" + RET)
    assert (e.text("a.txt"), e.text("b.txt")) == ("Xaaa\n", "Zbbb\n")


@case(TWO, ["a.txt"])
def wq_stays_when_the_save_fails(e):
    e.send("iX", ESC)
    (e.dir / "a.txt").write_text("someone else\n")
    e.send(":wq" + RET, ":w c.txt" + RET)
    assert (e.text("a.txt"), e.text("c.txt")) == ("someone else\n", "Xaaa\n")


@case(TWO, ["a.txt"])
def bca_closes_the_rest_when_one_is_unsaved(e):
    e.send("iX", ESC, ":o b.txt" + RET, ":bca" + RET)
    e.shown()
    e.send(" b")
    shown = e.shown()
    assert "a.txt" in shown and "b.txt" not in shown


@case({**TWO, "sub": None}, ["a.txt", "sub", "b.txt"])
def a_directory_among_the_files_stops_none(e):
    e.send("iQ", ESC, ":w" + RET)
    assert (e.text("a.txt"), e.text("b.txt")) == ("aaa\n", "Qbbb\n")


BOUND = """[keys.normal]
C-t = ["select_all", ":pipe sleep 0.3; sort", "collapse_selection", "goto_file_start", ":w"]
C-g = [":w", ":bc!"]
C-y = [":o b.txt", "insert_at_line_end"]
C-l = [":pipe sleep 5", ":w c.txt"]
[keys.insert]
C-t = [":w", "normal_mode", "goto_line_start"]
"""


@case({"a.txt": "c\nb\na\n"}, ["a.txt"], BOUND)
def a_bound_keys_steps_wait_for_a_program(e):
    # Keys typed meanwhile come after all of them.
    e.send("\x14iZ")
    e.until(lambda: e.text("a.txt") == "a\nb\nc\n")
    e.send(ESC, ":w d.txt" + RET)
    assert (e.text("a.txt"), e.text("d.txt")) == ("a\nb\nc\n", "Za\nb\nc\n")


@case(TWO, ["a.txt"], BOUND)
def a_bound_key_opens_a_file_and_goes_on_there(e):
    e.send("\x19", "Q", ESC, ":w" + RET)
    assert (e.text("a.txt"), e.text("b.txt")) == ("aaa\n", "bbbQ\n")


@case(TWO, ["a.txt"], BOUND)
def a_step_that_fails_ends_the_bound_key(e):
    e.send("iX", ESC)
    (e.dir / "a.txt").write_text("someone else\n")
    e.send("\x07", ":w c.txt" + RET)
    assert e.text("c.txt") == "Xaaa\n"


@case(TWO, ["a.txt"], BOUND)
def Esc_ends_the_bound_key(e):
    e.send("\x0c", ESC, "iX", ESC, ":w" + RET)
    assert (e.text("a.txt"), e.text("c.txt")) == ("Xaaa\n", None)


@case(TWO, ["a.txt"], BOUND)
def a_bound_key_leaves_insert_mode_after_a_save(e):
    e.send("lliX", "\x14", "iY", ESC, ":w b.txt!" + RET, ":w c.txt" + RET)
    assert (e.text("a.txt"), e.text("c.txt")) == ("aaXa\n", "YaaXa\n")


@case(TWO, ["a.txt"], BOUND)
def a_macro_replays_a_bound_key(e):
    e.send("Q", "\x19", "Q", ESC, "Q", ":o a.txt" + RET, "q", ":w c.txt" + RET)
    assert e.text("c.txt") == "bbbQQ\n"


def server(delay={}, answers={}, dies=[], refuses=[], **caps):
    return {"caps": {"textDocumentSync": 2, **caps}, "delay": delay, "answers": answers, "dies": dies, "refuses": refuses}


SLOW = {"initialize": 1}


@case({"a.c": "// ééé\n"}, ["a.c"], servers=lambda w: {"quick": server(), "whole": server(SLOW, textDocumentSync=1), "bytes": server(SLOW, positionEncoding="utf-8")})
def servers_that_start_slowly_have_the_text_right(e):
    e.send("Ax", ESC)
    e.wait(1.3)
    e.send("Ay", ESC)
    e.wait(0.3)
    assert e.copies(whole=["whole"], utf8=["bytes"]) == dict.fromkeys(["quick", "whole", "bytes"], {"a.c": "// éééxy\n"})


def fixer(n, offers):
    return server(answers={"textDocument/codeAction": [{"title": "fix by " + n, "command": "do-" + n}] if offers else []}, codeActionProvider=True, executeCommandProvider={"commands": ["do-" + n]})


def pick_again_after_a_restart(e):
    e.wait(0.3)
    e.send(" a")
    e.until(lambda: b"fix by" in e.out)
    e.send(ESC, ":lsp-restart one" + RET)
    e.until(lambda: len(e.told("initialized")) == 3)
    e.shown()
    e.send(" '", RET)
    e.wait(0.3)
    return [(n, p["command"]) for n, _, p in e.told("workspace/executeCommand")]


@case({"a.c": "int a;\n"}, ["a.c"], servers=lambda w: {"one": fixer("one", True), "two": fixer("two", False)})
def an_action_goes_to_no_other_server(e):
    assert pick_again_after_a_restart(e) == []
    assert "is gone" in e.shown()


@case({"a.c": "int a;\n"}, ["a.c"], servers=lambda w: {"one": fixer("one", False), "two": fixer("two", True)})
def an_action_still_goes_to_its_own_server(e):
    assert pick_again_after_a_restart(e) == [("two", "do-two")]


def span(line, a, b):
    return {"start": {"line": line, "character": a}, "end": {"line": line, "character": b}}


GOTO, RENAME, FORMAT, HOVER = ("textDocument/" + x for x in ("definition", "rename", "formatting", "hover"))
ALL = dict(definitionProvider=True, renameProvider=True, documentFormattingProvider=True, hoverProvider=True)


def smart(w, files=["a.c"], **how):
    """A server that finds things on line 2, renames the name after `int ` to NEW, and formats by adding DONE."""
    return server(answers={
        GOTO: {"uri": f"file://{w}/a.c", "range": span(1, 0, 0)},
        RENAME: {"changes": {f"file://{w}/{f}": [{"range": span(0, 4, 5), "newText": "NEW"}] for f in files}},
        FORMAT: [{"range": span(0, 0, 0), "newText": "DONE "}],
        HOVER: {"contents": "about this"},
    }, **ALL, **how)


C = {"a.c": "int a;\nint b;\n"}
AB = {"a.c": "int a;\n", "b.c": "int a;\n"}


@case(C, ["a.c"], servers=lambda w: {"one": smart(w, delay={GOTO: 3, RENAME: 3})})
def a_slow_answer_is_still_used(e):
    e.wait(0.3)
    e.send("llll", " r", "\x15NEW" + RET)
    e.wait(3.3)
    e.send("gd")
    e.wait(3.3)
    e.send("iZ", ESC, ":w" + RET)
    assert e.text("a.c") == "int NEW;\nZint b;\n"


@case(C, ["a.c"], servers=lambda w: {"one": smart(w, delay={GOTO: 60})})
def no_answer_at_all_is_said(e):
    e.wait(0.3)
    e.send("gd")
    e.shown()
    e.until(lambda: b"too long" in e.out, 12)
    assert "one took too long to answer" in e.shown()


@case(C, ["a.c"], servers=lambda w: {"one": smart(w), "two": smart(w, delay={GOTO: 60})})
def one_silent_server_does_not_hold_up_another(e):
    e.wait(0.3)
    e.send("gd")
    e.wait(2.4)
    e.send("iZ", ESC, ":w" + RET)
    assert e.text("a.c") == "int a;\nZint b;\n"


@case(C, ["a.c"], servers=lambda w: {"one": smart(w, refuses=[HOVER, GOTO])})
def a_refusal_is_said_as_the_server_put_it(e):
    e.wait(0.3)
    for keys, what in (("gd", GOTO), (" k", HOVER)):
        e.shown()
        e.send(keys)
        e.wait(0.3)
        assert what.split("/")[1] in e.shown()


@case(C, ["a.c"], servers=lambda w: {"one": smart(w, dies=[GOTO])})
def a_server_that_stops_is_said(e):
    e.wait(0.3)
    e.shown()
    e.send("gd")
    e.wait(0.5)
    shown = e.shown()
    assert "server one stopped" in shown and "No definition" not in shown


@case(AB, ["b.c", "a.c"], servers=lambda w: {"one": smart(w, ["a.c", "b.c"], delay={RENAME: 1.5})})
def a_rename_is_dropped_when_another_file_changed_meanwhile(e):
    e.wait(0.3)
    e.send("llll", " r", "\x15NEW" + RET, ":o b.c" + RET, "iQQ", ESC)
    e.wait(1.6)
    assert "nothing was renamed" in e.shown()
    e.send(":wa" + RET)
    assert (e.text("a.c"), e.text("b.c")) == ("int a;\n", "QQint a;\n")


@case(C, ["a.c"], servers=lambda w: {"one": smart(w, delay={FORMAT: 1})})
def Esc_cancels_formatting(e):
    e.wait(0.3)
    e.send(":format" + RET, ESC)
    e.wait(1.3)
    e.send(":w b.c" + RET)
    assert "cancelled" in e.shown() and e.text("b.c") == C["a.c"]


@case(C, ["a.c"], servers=lambda w: {"one": smart(w, delay={FORMAT: 1})})
def formatting_waits_for_the_server(e):
    e.wait(0.3)
    e.send(":format" + RET, ":w b.c" + RET)
    e.until(lambda: e.text("b.c"))
    assert e.text("b.c") == "DONE " + C["a.c"]


@case({"a.c": "int a;\n"}, ["a.c"], servers=lambda w: {"one": server()})
def servers_hear_of_a_moved_file(e):
    e.wait(0.3)
    e.send(":mv b.c" + RET, "iZ", ESC)
    e.wait(0.3)
    assert e.copies() == {"one": {"b.c": "Zint a;\n"}}
    e.send(":w c.c" + RET, "iY", ESC)
    e.wait(0.3)
    assert e.copies() == {"one": {"c.c": "ZYint a;\n"}}
    e.send(":mv d.txt" + RET, "iX", ESC, ":w" + RET)
    e.wait(0.3)
    assert e.copies() == {"one": {}} and e.text("d.txt") == "ZYXint a;\n"


@case(C, ["a.c"], servers=lambda w: {"one": server(answers={RENAME: {"documentChanges": [
    {"kind": "rename", "oldUri": f"file://{w}/a.c", "newUri": f"file://{w}/b.c"},
    {"textDocument": {"uri": f"file://{w}/b.c", "version": None}, "edits": [{"range": span(0, 4, 5), "newText": "NEW"}]}]}}, **ALL)})
def a_server_moves_an_open_file_and_edits_it(e):
    e.wait(0.3)
    e.send("llll", " r", "\x15NEW" + RET)
    e.wait(0.5)
    e.send(":w" + RET)
    assert (e.text("a.c"), e.text("b.c")) == (None, "int NEW;\nint b;\n")
    assert e.copies() == {"one": {"b.c": "int NEW;\nint b;\n"}}


@case(AB, ["a.c"], servers=lambda w: {"one": smart(w, ["a.c", "b.c"])})
def a_rename_moves_nobody_into_the_other_files(e):
    e.wait(0.3)
    e.send("llll", " r", "\x15NEW" + RET)
    e.wait(0.5)
    e.send("\x0f", "iZ", ESC, ":w" + RET)
    assert "Z" in e.text("a.c") and e.text("b.c") == "int a;\n"
    # The other file is open and unsaved, and its edit can be undone.
    e.send(":w" + RET, ":wa" + RET)
    assert e.text("b.c") == "int NEW;\n"
    e.send(":o b.c" + RET, "u", ":w" + RET)
    assert e.text("b.c") == "int a;\n"


def renamer(to="b.c", **options):
    """A server whose rename moves a.c, and then edits it under its new name."""
    return lambda w: {"one": server(answers={RENAME: {"documentChanges": [
        {"kind": "rename", "oldUri": f"file://{w}/a.c", "newUri": f"file://{w}/{to}", "options": options},
        {"textDocument": {"uri": f"file://{w}/{to}", "version": None}, "edits": [{"range": span(0, 0, 0), "newText": "NEW "}]}]}}, **ALL)}


def rename_and_save(e):
    e.wait(0.3)
    e.send("llll", " r", "\x15NEW" + RET)
    e.wait(0.4)
    shown = e.shown()
    e.send(":wa" + RET)
    return {p.name: p.read_text() for p in e.dir.iterdir()}, shown


KEPT = {"a.c": "int a;\n", "b.c": "keep\n"}


@case(KEPT, ["a.c"], servers=renamer())
def a_server_overwrites_no_file(e):
    files, shown = rename_and_save(e)
    assert files == KEPT and "not renamed" in shown


@case(KEPT, ["a.c"], servers=renamer(ignoreIfExists=True))
def a_server_may_pass_over_a_file_that_exists(e):
    files, shown = rename_and_save(e)
    assert files == {"a.c": "int a;\n", "b.c": "NEW keep\n"} and "not renamed" not in shown


@case(KEPT, ["a.c"], servers=renamer(overwrite=True, ignoreIfExists=True))
def a_server_overwrites_a_file_when_it_says_so(e):
    assert rename_and_save(e)[0] == {"b.c": "NEW int a;\n"}


@case({"a.c": "int a;\n"}, ["a.c"], servers=renamer("A.c"))
def a_server_changes_only_the_case_of_a_name(e):
    assert rename_and_save(e)[0] == {"A.c": "NEW int a;\n"}


# More cases go above this line.


LINES = {"a.txt": "".join(f"line {i}\n" for i in range(1, 101))}


@case(LINES, ["a.txt"])
def a_file_that_changed_is_read_again(e):
    """The cursor stays on its line though lines come before it and after it, and undo brings the old text back."""
    e.send("50gg")
    (e.dir / "a.txt").write_text("new\nnew\n" + LINES["a.txt"].replace("line 90\n", ""))
    e.until(lambda: b"read again" in e.out)
    e.send("iX", ESC, ":w" + RET)
    now = "new\nnew\n" + LINES["a.txt"].replace("line 90\n", "").replace("line 50\n", "Xline 50\n")
    assert e.text("a.txt") == now
    e.send("uu", ":w" + RET)
    assert e.text("a.txt") == LINES["a.txt"]


@case(LINES, ["a.txt"])
def unsaved_edits_outlive_a_change_on_disk(e):
    e.send("iX", ESC)
    (e.dir / "a.txt").write_text("theirs\n")
    e.until(lambda: b"changed on disk" in e.out)
    e.wait(1.5)
    # Said once.
    assert e.shown().count("changed on disk") == 1
    e.send(":w" + RET)
    assert e.text("a.txt") == "theirs\n"
    e.send(":w!" + RET)
    assert e.text("a.txt") == "X" + LINES["a.txt"]


@case(LINES, ["a.txt"])
def a_file_that_goes_away_keeps_its_text(e):
    (e.dir / "a.txt").unlink()
    e.wait(1.5)
    assert "read again" not in e.shown()
    e.send(":w" + RET)
    assert e.text("a.txt") == LINES["a.txt"]


@case(LINES, ["a.txt"])
def a_file_is_not_read_while_it_is_being_written(e):
    with open(e.dir / "a.txt", "w") as f:
        for i in range(30):
            f.write(f"part {i}\n")
            f.flush()
            e.wait(0.05)
    e.until(lambda: b"read again" in e.out)
    e.wait(1.5)
    assert e.shown().count("read again") == 1
    e.send("ge", "iX", ESC, ":w" + RET)
    assert e.text("a.txt") == "".join(f"part {i}\n" for i in range(29)) + "Xpart 29\n"


@case({"a.txt": "a needle\n", "b.txt": "it needs\n", "c.txt": "none\n", "d.txt": "zebra\n"}, ["b.txt"])
def a_search_that_grows_misses_nothing(e):
    e.send(" /", "need")
    e.wait(0.3)
    e.send("le")
    e.wait(0.3)
    e.send(RET, "iX", ESC, ":w" + RET)
    assert e.text("a.txt") == "a Xneedle\n"
    # Not what the letters say, but a pattern: it may be in files that had no match.
    e.send(" /", "zq")
    e.wait(0.3)
    e.send("|zeb")
    e.wait(0.3)
    e.send(RET, "iX", ESC, ":w" + RET)
    assert e.text("d.txt") == "Xzebra\n"
    # A file that got its match after the last search was closed.
    e.send(" /", "needl")
    e.wait(0.3)
    e.send(ESC)
    (e.dir / "c.txt").write_text("needles\n")
    e.send(" /", "needles")
    e.wait(0.3)
    e.send(RET, "iX", ESC, ":w" + RET)
    assert e.text("c.txt") == "Xneedles\n"


@case({"a.c": "".join(f"int f{i}(void) {{ return {i}; }}\n" + "/* */\n" * (i == 5) for i in range(20000))}, ["a.c"])
def colours_follow_without_another_key(e):
    e.send("ggO")
    e.wait(0.5)
    e.shown()
    # The first functions are a comment now: the same letters in another colour.
    e.send("/*")
    e.wait(0.5)
    assert "return" in e.shown()


def run(name):
    f, args, how = CASES[name]
    e = Editor(*args, **how)
    try:
        f(e)
        return None
    except AssertionError as x:
        line = x.__traceback__.tb_next.tb_lineno
        return f"line {line}; last drawn: {e.shown()[-300:]!r}; files: { {p.name: p.read_text() for p in e.dir.iterdir() if p.is_file()} }; told: {[x[:2] for x in e.told()]}"
    finally:
        e.close()


if sys.argv[1] == "--serve":
    serve(sys.argv[2], sys.argv[3], json.loads(sys.argv[4]))
    sys.exit()
BX = os.path.abspath(sys.argv[1])
names = [n for n in CASES if len(sys.argv) < 3 or sys.argv[2] in n]
bad = 0
with concurrent.futures.ThreadPoolExecutor(8) as pool:
    for name, why in zip(names, pool.map(run, names)):
        bad += why is not None
        print(f"{'BAD ' if why else 'ok  '} {name}{': ' + why if why else ''}")
print(f"{len(names)} cases, {bad} bad")
sys.exit(bad > 0)
