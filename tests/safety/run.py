#!/usr/bin/env python3
"""Break saving at every step, in the real program, and check that no text is ever lost.

usage: run.py BX [WORK_DIR]

The kinds of file run side by side. FAIL_LIB names a ready-made fail.c library, for a machine without a compiler.

Each case edits a file in bx under tmux and saves it with one system call going wrong (fail.c).
After a kill the file must hold the old or the new text whole, or the old text must be whole in
the backup folder and bx must say so when the file is opened again. After a failed save the file
must hold the old text, bx must say it failed, and a second save must work once there is room.
"""
import multiprocessing, os, pathlib, shutil, subprocess, sys, tempfile, time

bx = os.path.abspath(sys.argv[1])
here = pathlib.Path(__file__).parent
work = pathlib.Path(sys.argv[2] if len(sys.argv) > 2 else tempfile.mkdtemp()).resolve() / "safety"
work.mkdir(parents=True, exist_ok=True)
mac = sys.platform == "darwin"
lib = os.environ.get("FAIL_LIB") or work / ("fail.dylib" if mac else "fail.so")
if "FAIL_LIB" not in os.environ and __name__ == "__main__":
    subprocess.run(["cc", "-w", "-O1", "-dynamiclib" if mac else "-shared", *([] if mac else ["-fPIC", "-ldl"]), "-o", lib, here / "fail.c"], check=True)
OLD = "".join(f"old line {i}\n" for i in range(3000))
NEW = "new " + OLD
tmux = []
bad = []


def screen():
    return subprocess.run([*tmux, "capture-pane", "-t", "s", "-p"], capture_output=True, text=True).stdout


def wait(*words, secs=8):
    end = time.time() + secs
    while time.time() < end:
        s = screen()
        for w in words:
            if w in s:
                return w
        time.sleep(0.02)
    return None


class Run:
    """bx with one file, in a folder of its own."""

    def __init__(self, kind):
        self.dir = work / "case"
        shutil.rmtree(self.dir, ignore_errors=True)
        self.home = self.dir / "home"
        self.home.mkdir(parents=True)
        self.file = self.dir / "a.txt"
        self.file.write_text(OLD)
        self.kind = kind
        if kind == "hard link":
            os.link(self.file, self.dir / "b.txt")
        if kind == "symbolic link":
            self.file.rename(self.dir / "real.txt")
            self.file.symlink_to("real.txt")
        if kind == "new file":
            self.file.unlink()
        self.log = work / "log"
        self.log.unlink(missing_ok=True)

    def start(self, at=0, how="kill"):
        env = {"HOME": self.home, "FAIL_DIR": self.dir, "FAIL_AT": at, "FAIL_HOW": how, "FAIL_LOG": self.log, "DYLD_INSERT_LIBRARIES" if mac else "LD_PRELOAD": lib}
        words = " ".join(f"{k}='{v}'" for k, v in env.items())
        subprocess.run([*tmux, "kill-server"], capture_output=True)
        new = lambda: subprocess.run([*tmux, "new-session", "-d", "-s", "s", "-x", "150", "-y", "20", f"env {words} '{bx}' a.txt; echo EXIT $?; sleep 100"], cwd=self.dir, capture_output=True).returncode == 0
        # The old server may still be on its way out.
        for _ in range(40):
            if new(): break
            time.sleep(0.05)
        assert wait("NOR"), screen()

    def keys(self, *k):
        subprocess.run([*tmux, "send-keys", "-t", "s", *k], check=True)

    def edit_and_save(self):
        self.keys("g", "g", "i")
        self.keys("-l", NEW if self.kind == "new file" else "new ") if self.kind != "new file" else self.keys("-l", "new text")
        self.keys("Escape")
        assert wait("[+]"), screen()
        time.sleep(0.05)
        self.keys(":", "w", "Enter")

    def old(self):
        return None if self.kind == "new file" else OLD

    def new(self):
        return "new text\n" if self.kind == "new file" else NEW

    def now(self):
        return self.file.read_text() if self.file.exists() else None

    def backups(self):
        return [p for p in (self.home / ".local/state/bleedhix").glob("*.backup")]


def check(ok, what):
    if not ok:
        bad.append(what)
        print("BAD ", what, "\n", screen())


def broken(kind):
    """Every step of saving one kind of file, going wrong in every way."""
    total, ends = 0, {}
    r = Run(kind)
    r.start()
    r.edit_and_save()
    assert wait("written"), screen()
    check(r.now() == r.new(), f"{kind}: saved text")
    check(kind != "symbolic link" or r.file.is_symlink(), f"{kind}: is still a link")
    check(kind != "hard link" or (r.dir / "b.txt").read_text() == NEW, f"{kind}: both names have the text")
    steps = [l.split() for l in r.log.read_text().splitlines()]
    print(f"{kind}: {len(steps)} steps: {' '.join(s[1] for s in steps)}")
    for at in range(1, len(steps) + 1):
        for how in ["kill", "half", "full", "eio"]:
            total += 1
            name = f"{kind}, {how} at {at} ({steps[at - 1][1]})"
            r = Run(kind)
            r.start(at, how)
            r.edit_and_save()
            got = wait("EXIT", "written", "cannot save", "Cannot", "cannot")
            ends[got] = ends.get(got, 0) + 1
            if got == "EXIT":
                whole = r.now() in (r.old(), r.new())
                saved = [b for b in r.backups() if b.read_text() == OLD]
                check(whole or saved, f"{name}: the text is gone")
                if r.backups() and not whole:
                    r.start()
                    check(wait("cut short"), f"{name}: nothing said about the backup")
            elif got == "written":
                check(r.now() == r.new(), f"{name}: said written, but the file differs")
            else:
                check(got, f"{name}: said nothing")
                check(r.now() == r.old() or any(b.read_text() == OLD for b in r.backups()), f"{name}: the old text is gone")
                check("[+]" in screen(), f"{name}: the text is no longer marked as changed")
                (r.dir / "room").touch()
                r.keys("Escape")
                time.sleep(0.05)
                r.keys(":", "w", "Enter")
                check(wait("written"), f"{name}: could not save later")
                check(r.now() == r.new(), f"{name}: later save differs")
    return total, ends


def refused(_):
    # A file that may not be written, and one another program changed.
    r = Run("plain")
    r.file.chmod(0o444)
    r.start()
    r.edit_and_save()
    check(wait("read only"), "read-only: refused")
    check(r.now() == OLD, "read-only: untouched")
    r.keys(":", "w", "!", "Enter")
    check(wait("written"), "read-only: forced")
    check(r.now() == NEW and r.file.stat().st_mode & 0o777 == 0o444, "read-only: forced text and mode")
    r = Run("plain")
    r.start()
    r.file.write_text("theirs\n")
    r.edit_and_save()
    check(wait("modified by an external process"), "changed elsewhere: refused")
    check(r.now() == "theirs\n", "changed elsewhere: untouched")
    check("[+]" in screen(), "changed elsewhere: ours is still there")
    r.keys(":", "w", "!", "Enter")
    check(wait("written") and r.now() == NEW, "changed elsewhere: forced")
    return 2, {}


def part(job):
    """One part, in a folder and a tmux of its own."""
    global work, tmux
    work = work / job.replace(" ", "-")
    work.mkdir(exist_ok=True)
    tmux = ["tmux", "-L", "bxsafety-" + job.replace(" ", "-"), "-f", "/dev/null"]
    try:
        return *(refused if job == "refused" else broken)(job), bad
    finally:
        subprocess.run([*tmux, "kill-server"], capture_output=True)


if __name__ == "__main__":
    jobs = ["plain", "symbolic link", "hard link", "new file", "refused"]
    total, ends = 0, {}
    with multiprocessing.get_context("fork").Pool(len(jobs)) as pool:
        for n, how, wrong in pool.imap(part, jobs, chunksize=1):
            total += n
            bad += wrong
            for k, v in how.items():
                ends[k] = ends.get(k, 0) + v
    print(f"{total} cases, {len(bad)} bad; how they ended: {ends}")
    for b in bad:
        print("  ", b)
    sys.exit(bool(bad))
