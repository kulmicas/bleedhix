// Loaded into bx by run.py: makes the Nth change to the watched folder go wrong.
//   FAIL_DIR  only calls on files below this folder count
//   FAIL_AT   which call, from 1; 0 only counts
//   FAIL_HOW  kill: die before the call. half: do half of a write, then die. full: from that call
//             on the disk has no room, so writes that need more fail, until FAIL_DIR/room exists.
//             eio: that one call fails.
//   FAIL_LOG  gets a line for each call
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#ifdef __APPLE__
#include <copyfile.h>
#define HOOK(name) __attribute__((used)) static struct { const void *new, *old; } hook_##name __attribute__((section("__DATA,__interpose"))) = {(const void *)my_##name, (const void *)name};
#define REAL(name) name
#define MY(name) my_##name
#else
#include <dlfcn.h>
#define HOOK(name)
#define REAL(name) ((__typeof__(&name))dlsym(RTLD_NEXT, #name))
#define MY(name) name
#endif

static int count;
static int below(const char *p) { const char *d = getenv("FAIL_DIR"); return d && p && !strncmp(p, d, strlen(d)); }
static const char *path_of(int fd, char *b) {
#ifdef __APPLE__
  return fcntl(fd, F_GETPATH, b) == 0 ? b : NULL;
#else
  char l[64]; snprintf(l, sizeof l, "/proc/self/fd/%d", fd);
  ssize_t n = readlink(l, b, PATH_MAX - 1); if (n < 0) return NULL; b[n] = 0; return b;
#endif
}
static int is(const char *how) { const char *h = getenv("FAIL_HOW"); return h && !strcmp(h, how); }
// 0: go on. 1: fail with errno set. 2: do half, then die.
static int turn(const char *what, const char *path, int grows) {
  if (!below(path)) return 0;
  int at = atoi(getenv("FAIL_AT") ? getenv("FAIL_AT") : "0"), n = ++count;
  int log = getenv("FAIL_LOG") ? REAL(open)(getenv("FAIL_LOG"), O_WRONLY | O_CREAT | O_APPEND, 0644) : -1;
  if (log >= 0) { char b[PATH_MAX + 64]; int k = snprintf(b, sizeof b, "%d %s %s\n", n, what, path); REAL(write)(log, b, k); close(log); }
  if (!at || n < at) return 0;
  if (is("full")) {
    char room[PATH_MAX]; struct stat s;
    snprintf(room, sizeof room, "%s/room", getenv("FAIL_DIR"));
    if (!grows || stat(room, &s) == 0) return 0;
    errno = ENOSPC; return 1;
  }
  if (n > at) return 0;
  if (is("eio")) { errno = EIO; return 1; }
  if (is("half") && grows) return 2;
  kill(getpid(), SIGKILL);
  return 1;
}
static int grows(int fd, off_t end) { struct stat s; return fstat(fd, &s) || end > s.st_size; }

ssize_t MY(write)(int fd, const void *p, size_t n) {
  char b[PATH_MAX]; struct stat s; off_t at = lseek(fd, 0, SEEK_CUR);
  if (fstat(fd, &s) || !S_ISREG(s.st_mode)) return REAL(write)(fd, p, n);
  int t = turn("write", path_of(fd, b), grows(fd, at + (off_t)n));
  if (t == 1) return -1;
  if (t == 2) { REAL(write)(fd, p, n / 2); kill(getpid(), SIGKILL); }
  return REAL(write)(fd, p, n);
}
ssize_t MY(pwrite)(int fd, const void *p, size_t n, off_t at) {
  char b[PATH_MAX];
  int half = is("half"), t = turn("pwrite", path_of(fd, b), half || grows(fd, at + (off_t)n));
  if (t == 1) return -1;
  if (t == 2) { REAL(pwrite)(fd, p, n / 2, at); kill(getpid(), SIGKILL); }
  return REAL(pwrite)(fd, p, n, at);
}
int MY(ftruncate)(int fd, off_t n) { char b[PATH_MAX]; return turn("ftruncate", path_of(fd, b), 0) ? -1 : REAL(ftruncate)(fd, n); }
int MY(fsync)(int fd) { char b[PATH_MAX]; return turn("fsync", path_of(fd, b), 0) ? -1 : REAL(fsync)(fd); }
int MY(rename)(const char *a, const char *z) { return turn("rename", z, 0) ? -1 : REAL(rename)(a, z); }
int MY(renameat)(int d, const char *a, int e, const char *z) { return turn("renameat", z, 0) ? -1 : REAL(renameat)(d, a, e, z); }
int MY(unlink)(const char *a) { return turn("unlink", a, 0) ? -1 : REAL(unlink)(a); }
int MY(unlinkat)(int d, const char *a, int f) { return turn("unlinkat", a, 0) ? -1 : REAL(unlinkat)(d, a, f); }
int MY(chmod)(const char *a, mode_t m) { return turn("chmod", a, 0) ? -1 : REAL(chmod)(a, m); }
int MY(open)(const char *a, int f, ...) {
  va_list v; va_start(v, f); int m = f & O_CREAT ? va_arg(v, int) : 0; va_end(v);
  struct stat s;
  if (f & (O_CREAT | O_TRUNC) && turn(f & O_TRUNC ? "open-truncate" : "open-create", a, stat(a, &s) != 0)) return -1;
  return REAL(open)(a, f, m);
}
#ifdef __APPLE__
static int my_copyfile(const char *a, const char *z, copyfile_state_t s, copyfile_flags_t f) { return turn("copyfile", z, 0) ? -1 : copyfile(a, z, s, f); }
HOOK(write) HOOK(pwrite) HOOK(ftruncate) HOOK(fsync) HOOK(rename) HOOK(renameat) HOOK(unlink) HOOK(unlinkat) HOOK(chmod) HOOK(open) HOOK(copyfile)
#endif
