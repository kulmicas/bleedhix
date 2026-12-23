#!/usr/bin/env python3
"""Edit small projects in the real program with real language servers, and check the screen and the
saved files. usage: live.py BX [NAME...]   Projects whose server is not installed are skipped.
Without names, all of them run side by side."""
import os, pathlib, re, shutil, subprocess, sys, tempfile, time

bx = os.path.abspath(sys.argv[1])
only = sys.argv[2:]
root = pathlib.Path(tempfile.mkdtemp(prefix="bxlive")).resolve()
tmux = ["tmux", "-L", f"bxlive{os.getpid()}", "-f", "/dev/null"]
bad = []


def screen():
    return subprocess.run([*tmux, "capture-pane", "-t", "s", "-p"], capture_output=True, text=True).stdout


def see(*words, secs=30, gone=False):
    end = time.time() + secs
    while time.time() < end:
        s = screen()
        if all((w in s) != gone for w in words):
            return True
        time.sleep(0.03)
    bad.append(f"{case}: {'still' if gone else 'never'} saw {words}")
    print(bad[-1], "\n" + screen())
    return False


def keys(*ks):
    """Each word is a key for tmux; text after `=` is typed as it is."""
    for k in ks:
        subprocess.run([*tmux, "send-keys", "-t", "s", *(["-l", k[1:]] if k[0] == "=" and len(k) > 1 else [k])], check=True)
        time.sleep(0.03)


def start(name, files, open_):
    global case, here
    case, here = name, root / name
    here.mkdir()
    (root / "home").mkdir(exist_ok=True)
    for f, text in files.items():
        (here / f).parent.mkdir(parents=True, exist_ok=True)
        (here / f).write_text(text)
    subprocess.run([*tmux, "kill-server"], capture_output=True)
    env = f"HOME='{root / 'home'}' RUSTUP_HOME='{os.environ.get('RUSTUP_HOME', os.path.expanduser('~/.rustup'))}' CARGO_HOME='{os.environ.get('CARGO_HOME', os.path.expanduser('~/.cargo'))}' PATH=\"$PATH:{os.path.expanduser('~/.blood/bin')}\""
    subprocess.run([*tmux, "new-session", "-d", "-s", "s", "-x", "150", "-y", "40", f"env {env} '{bx}' {open_}; echo EXIT; sleep 100"], cwd=here, check=True)
    see("NOR", secs=5)


def complete(text, want):
    """Type, and ask again while the server is not ready. The menu shows names in a column of their own."""
    keys(*(["=" + text] if text else []))
    before = len(bad)
    for _ in range(60):
        end = time.time() + 1
        while time.time() < end:
            if any(re.search(rf" {want}(\(\S*)? +(method|field|property|function)\b", l) for l in screen().splitlines()):
                return
            time.sleep(0.05)
        keys("C-x")
    see("completion of " + text, secs=0)


def saved(file, want):
    end = time.time() + 5
    while time.time() < end and (here / file).read_text() != want:
        time.sleep(0.05)
    got = (here / file).read_text()
    if got != want:
        bad.append(f"{case}: {file} holds {got!r}, not {want!r}")
        print(bad[-1], "\n" + screen())


def python():
    start("python", {"pyproject.toml": "", "m.py": "def greet(name: str) -> str:\n    return 'hi ' + name\n", "main.py": "from m import greet\n\nprint(greet(1))\n"}, "main.py")
    see("●", "cannot be assigned")
    keys("3", "G", "f", "1", "=\\;", "=c", '="x"', "Escape")
    see("cannot be assigned", gone=True)
    # Into the other file and back.
    keys("3", "G", "f", "g", "g", "d")
    see("m.py", "return 'hi '")
    keys("C-o")
    see("main.py")
    # Complete a name, pick it, save.
    keys("g", "e", "o", "=gre")
    see("greet", "function")
    keys("Tab", '=("y")', "Escape")
    # Rename everywhere: this file changes, the other is opened and changed too.
    keys("3", "G", "f", "g", "space", "r", "C-u", "=salute", "Enter")
    see("print(salute(", "salute(\"y\")")
    keys(":", "=wa", "Enter")
    saved("main.py", 'from m import salute\n\nprint(salute("x"))\nsalute("y")\n')
    saved("m.py", "def salute(name: str) -> str:\n    return 'hi ' + name\n")


def rust():
    start("rust", {"Cargo.toml": '[package]\nname = "demo"\nversion = "0.1.0"\nedition = "2021"\n', "src/main.rs": "fn main() {\n    let v: Vec<u32> = Vec::new();\n    println!(\"{}\", v.len());\n}\n"}, "src/main.rs")
    keys("3", "G", "O")
    see("rust-analyzer", gone=True, secs=60)
    complete("v.pus", "push")
    keys("Tab", "=1", "Escape", "A", "=\\;", "Escape")
    keys(":", "=w", "Enter")
    see("cannot borrow", secs=60)
    # The fix the compiler offers.
    keys("2", "G", "=fv", "space", "a")
    see("mutable")
    keys("=mutable", "Enter")
    see("let mut v")
    keys(":", "=w", "Enter")
    see("cannot borrow", gone=True, secs=60)
    saved("src/main.rs", "fn main() {\n    let mut v: Vec<u32> = Vec::new();\n    v.push(1);\n    println!(\"{}\", v.len());\n}\n")


def typescript():
    # The server needs a TypeScript with tsserver; TSSERVER names its lib folder when none is global.
    config = root / "home/.config/bleedhix/languages.toml"
    config.parent.mkdir(parents=True, exist_ok=True)
    if "TSSERVER" in os.environ:
        config.write_text(f'[language-server.typescript-language-server.config.tsserver]\npath = "{os.environ["TSSERVER"]}"\n')
    start("typescript", {"tsconfig.json": "{}", "a.ts": "interface User { name: string; age: number }\nconst u: User = { name: \"a\", age: 3 };\nconsole.log(u.agee);\n"}, "a.ts")
    see("agee' does not exist")
    keys("3", "G", "=f)", "h", "d", "i", "BSpace")
    complete("", "age")
    keys("Tab", "Escape", ":", "=w", "Enter")
    see("does not exist", gone=True)
    saved("a.ts", "interface User { name: string; age: number }\nconst u: User = { name: \"a\", age: 3 };\nconsole.log(u.age);\n")


def go():
    start("go", {"go.mod": "module demo\ngo 1.21\n", "main.go": "package main\n\nimport \"fmt\"\n\nfunc main() {\n  x := 1\n      fmt.Println( x )\n}\n"}, "main.go")
    keys("7", "G", "o", "=fmt.Prin")
    see("Println", "function")
    keys("Escape", "u", "=x", ":", "=w", "Enter")
    see("written")
    saved("main.go", "package main\n\nimport \"fmt\"\n\nfunc main() {\n\tx := 1\n\tfmt.Println(x)\n}\n")


def blood():
    start("blood", {"package.blood": 'Package { name: "demo" }\n', "main.blood": "namespace demo\n\npub fn twice(n: u64) -> u64 { n * 2 }\n\npub fn four() -> u64 { twice(2) }\n", "other.blood": "namespace demo\n\npub fn eight() -> u64 { twice(four()) }\n"}, "other.blood")
    keys("3", "G", "=fw", "g", "d")
    see("main.blood", "n * 2")
    keys("C-o")
    see("other.blood")
    # The server cannot complete, so names come from its list of the project's symbols.
    keys("g", "e", "o", "=fn nine() -> u64 { twi")
    see("twice", "function")
    keys("Tab", "=(4) + 1 }", "Escape", ":", "=w", "Enter")
    saved("other.blood", "namespace demo\n\npub fn eight() -> u64 { twice(four()) }\nfn nine() -> u64 { twice(4) + 1 }\n")
    keys("g", "e", "o", "=fn bad() -> u64 { \"x\" }", "Escape", ":", "=w", "Enter")
    see("●")


def hangup():
    """Commands and servers that stop reading must not end the editor."""
    config = root / "home/.config/bleedhix/languages.toml"
    config.parent.mkdir(parents=True, exist_ok=True)
    config.write_text('[language-server.clangd]\ncommand = "sh"\nargs = ["-c", "exec 0<&-; sleep 0.5"]\n')
    text = "int a;\n" * 200000
    start("hangup", {"a.c": text}, "a.c")
    see("clangd stopped")
    for command in ["true", "head -c 1", "exec 0<&-; sleep 0.2"]:
        keys("%", "|", "=" + command, "Enter")
        see("[+]")
        keys("u")
        see("[+]", gone=True)
    keys("g", "g", "i", "=// ")
    see("INS")
    # Esc and the next key are one Alt key when they arrive together.
    keys("Escape")
    see("INS", gone=True)
    keys(":", "=w", "Enter")
    see("written")
    saved("a.c", "// " + text)


programs = {"python": "pyright-langserver", "rust": "rust-analyzer", "typescript": "typescript-language-server", "go": "gopls", "blood": "blood", "hangup": None}
if not only:
    runs = [subprocess.Popen([sys.executable, __file__, bx, name]) for name in programs]
    sys.exit(any([r.wait() for r in runs]))
for name, program in programs.items():
    if name not in only:
        continue
    if program and not shutil.which(program, path=os.environ["PATH"] + ":" + os.path.expanduser("~/.blood/bin")):
        print(f"{name}: skipped, no {program}")
        continue
    before, begun = len(bad), time.time()
    globals()[name]()
    print(f"{name}: {'ok' if len(bad) == before else 'BAD'} in {time.time() - begun:.1f} s")
subprocess.run([*tmux, "kill-server"], capture_output=True)
shutil.rmtree(root, ignore_errors=True)
sys.exit(bool(bad))
