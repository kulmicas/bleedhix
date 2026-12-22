#!/usr/bin/env python3
"""Measure terminal editors side by side on a 120x40 pty: start, key latency, memory.

usage: measure.py ROUNDS FILE... -- NAME=COMMAND NAME=COMMAND

The editors take turns, so that what else the machine does hits both. Start runs from the fork to
the first frame that shows the file's first word. Latency runs from writing a key to the first
output after it. Memory is macOS's physical footprint, or RSS on Linux. A run without colours for
source code is worth nothing: check the last column.
"""
import fcntl, os, pty, re, select, shlex, struct, subprocess, sys, termios, time

split = sys.argv.index("--")
rounds, files = int(sys.argv[1]), sys.argv[2:split]
editors = [a.split("=", 1) for a in sys.argv[split + 1:]]


class Run:
    def __init__(self, command, file):
        self.begun = time.perf_counter()
        self.pid, self.fd = pty.fork()
        if self.pid == 0:
            os.environ.update(TERM="xterm-256color", COLORTERM="truecolor")
            argv = [*shlex.split(command), file]
            os.execvp(argv[0], argv)
        fcntl.ioctl(self.fd, termios.TIOCSWINSZ, struct.pack("HHHH", 40, 120, 0, 0))

    def read(self, wait):
        if not select.select([self.fd], [], [], wait)[0]:
            return b""
        b = os.read(self.fd, 1 << 16)
        # Terminals answer these, and editors wait for the answers.
        for ask, answer in ((b"\x1b[c", b"\x1b[?62;22c"), (b"\x1b[0c", b"\x1b[?62;22c"), (b"\x1b[?u", b"\x1b[?0u"), (b"\x1b[6n", b"\x1b[1;1R")):
            if ask in b:
                os.write(self.fd, answer)
        return b

    def started(self, word):
        out = b""
        while time.perf_counter() - self.begun < 5:
            out += self.read(0.01)
            if word in re.sub(rb"\x1b\[[0-9;:?]*[a-zA-Z]", b"", out):
                break
        return (time.perf_counter() - self.begun) * 1e3

    def settle(self, quiet=0.4, limit=15):
        out, last, end = b"", time.time(), time.time() + limit
        while time.time() < end and time.time() - last < quiet:
            b = self.read(0.05)
            if b:
                out, last = out + b, time.time()
        return out

    def latency(self, keys, before=b"", after=b""):
        if before:
            os.write(self.fd, before)
            self.settle()
        times = []
        for k in keys:
            a, first = time.perf_counter(), None
            os.write(self.fd, k)
            while time.perf_counter() - a < 1:
                b = self.read(0.004)
                if b:
                    first = first or time.perf_counter()
                elif first:
                    break
            if first:
                times.append((first - a) * 1e3)
            time.sleep(0.004)
        if after:
            os.write(self.fd, after)
            self.settle()
        return times

    def memory(self):
        if sys.platform != "darwin":
            return int(re.search(r"VmRSS:\s+(\d+)", open(f"/proc/{self.pid}/status").read())[1]) / 1024
        out = subprocess.run(["footprint", "-p", str(self.pid)], capture_output=True, text=True).stdout
        m = re.search(r"Footprint: ([\d.]+) (\w+)", out)
        return float(m[1]) * {"KB": 1 / 1024, "MB": 1, "GB": 1024}[m[2]] if m else 0

    def stop(self):
        os.kill(self.pid, 9)
        os.close(self.fd)
        os.waitpid(self.pid, 0)


def at(times, share):
    times = sorted(times)
    return times[min(len(times) - 1, int(len(times) * share))] if times else float("nan")


print(f"{'':22}{'start':>8}{'move':>7}{'p99':>7}{'type':>7}{'p99':>7}{'undo':>7}{'memory':>8}{'colours':>9}")
for file in files:
    word = open(file, "rb").read(4000).split()[0][:12]
    got = {name: dict(start=[], move=[], type=[], undo=[], memory=[], colours=0) for name, _ in editors}
    for _ in range(rounds):
        for _ in range(7):
            for name, command in editors:
                r = Run(command, file)
                got[name]["start"].append(r.started(word))
                r.stop()
        for name, command in editors:
            g, r = got[name], Run(command, file)
            g["colours"] = len(set(re.findall(rb"38;2;[0-9;]*|38;5;[0-9]*", r.settle())))
            g["move"] += r.latency([b"j"] * 200)
            g["type"] += r.latency([bytes([97 + i % 26]) if i % 6 else b" " for i in range(300)], b"o", b"\x1b")
            g["undo"] += r.latency([b"u"])
            g["memory"].append(r.memory())
            r.stop()
    for name, _ in editors:
        g = got[name]
        print(f"{os.path.basename(file)[:14]:15}{name:7}{at(g['start'], .5):8.1f}{at(g['move'], .5):7.2f}{at(g['move'], .99):7.2f}{at(g['type'], .5):7.2f}{at(g['type'], .99):7.2f}{at(g['undo'], .5):7.1f}{at(g['memory'], .5):8.1f}{g['colours']:9}")
