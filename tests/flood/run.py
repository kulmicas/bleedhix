#!/usr/bin/env python3
"""Time typing in bx while a broken language server floods it. usage: run.py BX FILE.c

Each key types a character that is nowhere else, and its time ends when that character is drawn.
"""
import fcntl, os, pathlib, pty, select, struct, sys, tempfile, termios, time

bx, file = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
server = pathlib.Path(__file__).parent.resolve() / "server.py"


def run(name, servers):
    home = pathlib.Path(tempfile.mkdtemp())
    (home / ".config/bleedhex").mkdir(parents=True)
    (home / ".config/bleedhex/config.toml").write_text(f"[editor.lsp]\nenable = {servers}\n")
    (home / ".config/bleedhex/languages.toml").write_text(f'[language-server.clangd]\ncommand = "python3"\nargs = ["{server}"]\n')
    pid, fd = pty.fork()
    if pid == 0:
        os.environ.update(HOME=str(home), TERM="xterm-256color", COLORTERM="truecolor")
        os.execv(bx, [bx, file])
    fcntl.ioctl(fd, termios.TIOCSWINSZ, struct.pack("HHHH", 40, 120, 0, 0))
    got = 0

    def until(want, secs):
        nonlocal got
        out, a = b"", time.perf_counter()
        while time.perf_counter() - a < secs:
            if select.select([fd], [], [], 0.001)[0]:
                b = os.read(fd, 1 << 16)
                got += len(b)
                out = out[-8:] + b
                if want and want in out:
                    return (time.perf_counter() - a) * 1e3
        return None

    until(None, 2.5)
    os.write(fd, b"o")
    until(None, 0.3)
    got, begun, times = 0, time.perf_counter(), []
    for i in range(400):
        c = chr(0x4E00 + i).encode()
        os.write(fd, c)
        times.append(until(c, 2) or 2000)
        until(None, 0.01)
        if i % 40 == 39:
            os.write(fd, b"\r")
            until(None, 0.02)
    rate = got / (time.perf_counter() - begun) / 1024
    os.kill(pid, 9)
    os.waitpid(pid, 0)
    times.sort()
    print(f"{name:12} median {times[200]:.2f} ms, p99 {times[396]:.2f} ms, worst {times[-1]:.1f} ms; {rate:.0f} KB/s drawn")


run("quiet", "false")
run("flooded", "true")
