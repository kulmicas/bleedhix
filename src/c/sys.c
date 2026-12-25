// The few system calls Blood's std has no way to reach.
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#ifdef __APPLE__
#include <copyfile.h>
#endif
extern char **environ;

typedef struct { int pid, in, out, err; } BxChild;

static void own(int fd, int nonblock) {
  fcntl(fd, F_SETFD, FD_CLOEXEC);
  if (nonblock) fcntl(fd, F_SETFL, fcntl(fd, F_GETFL) | O_NONBLOCK);
}
// Reads and writes on a terminal's other end return at once, and children do not get it.
void bx_calm(int fd) { own(fd, 1); }
// The process group in front in the terminal whose other end is `fd`, or 0.
int bx_front(int fd) { int g = tcgetpgrp(fd); return g > 1 ? g : 0; }
int bx_runs(int group) { return group > 1 && kill(-group, 0) == 0; }
// Starts a child whose ends are non-blocking pipes we can poll. `args` is each argument followed
// by a NUL. stderr joins stdout when `merge`. The child leads its own process group so the whole
// job can be stopped.
int bx_spawn(const char *args, size_t len, const char *cwd, size_t cwd_len, int merge, BxChild *c) {
  char *argv[64], dir[4096];
  int n = 0, i[2], o[2], r[2] = {-1, -1};
  for (size_t at = 0; at < len && n < 63; at += strlen(args + at) + 1) argv[n++] = (char *)args + at;
  argv[n] = NULL;
  if (!n || cwd_len >= sizeof dir) return EINVAL;
  // A child that stops reading must fail our write, not end the editor. Children get the default back.
  signal(SIGPIPE, SIG_IGN);
  memcpy(dir, cwd, cwd_len); dir[cwd_len] = 0;
  if (pipe(i)) return errno;
  if (pipe(o)) { int e = errno; close(i[0]); close(i[1]); return e; }
  if (!merge && pipe(r)) { int e = errno; close(i[0]); close(i[1]); close(o[0]); close(o[1]); return e; }
  own(i[0], 0); own(i[1], 1); own(o[0], 1); own(o[1], 0);
  if (!merge) { own(r[0], 1); own(r[1], 0); }
  posix_spawn_file_actions_t a;
  posix_spawnattr_t t;
  sigset_t none, def;
  sigemptyset(&none); sigfillset(&def);
  posix_spawn_file_actions_init(&a);
  posix_spawnattr_init(&t);
  posix_spawn_file_actions_adddup2(&a, i[0], 0);
  posix_spawn_file_actions_adddup2(&a, o[1], 1);
  posix_spawn_file_actions_adddup2(&a, merge ? o[1] : r[1], 2);
  if (cwd_len) posix_spawn_file_actions_addchdir_np(&a, dir);
  posix_spawnattr_setpgroup(&t, 0);
  posix_spawnattr_setsigmask(&t, &none);
  posix_spawnattr_setsigdefault(&t, &def);
  posix_spawnattr_setflags(&t, POSIX_SPAWN_SETPGROUP | POSIX_SPAWN_SETSIGMASK | POSIX_SPAWN_SETSIGDEF);
  int e = posix_spawnp(&c->pid, argv[0], &a, &t, argv, environ);
  posix_spawn_file_actions_destroy(&a);
  posix_spawnattr_destroy(&t);
  close(i[0]); close(o[1]);
  if (!merge) close(r[1]);
  if (e) { close(i[1]); close(o[0]); if (!merge) close(r[0]); return e; }
  c->in = i[1]; c->out = o[0]; c->err = r[0];
  return 0;
}
// -1: would block. 0: closed. Else bytes moved.
long bx_read(int fd, void *p, size_t n) { long r = read(fd, p, n); return r >= 0 ? r : errno == EAGAIN || errno == EINTR ? -1 : 0; }
// Single-threaded scratch buffer so non-blocking reads on idle pipes do zero memset/alloc.
static uint8_t bx_rx[65536];
long bx_read_peek(int fd) { return bx_read(fd, bx_rx, sizeof bx_rx); }
void bx_read_copy(void *p, size_t n) { if (n <= sizeof bx_rx) memcpy(p, bx_rx, n); }
long bx_write(int fd, const void *p, size_t n) { long r = write(fd, p, n); return r >= 0 ? r : errno == EAGAIN || errno == EINTR ? -1 : 0; }
void bx_close(int fd) { close(fd); }
// Stop as Ctrl-Z would. A session leader has no shell to come back to.
void bx_pause(void) { if (getsid(0) != getpid()) kill(0, SIGTSTP); }
void bx_kill(int pid) { if (pid > 1) kill(-pid, SIGKILL); }
// The exit status, 128 + the signal, or -1 while it runs.
int bx_wait(int pid) {
  if (pid <= 0) return 0;
  int s;
  pid_t r = waitpid(pid, &s, WNOHANG);
  if (r == 0) return -1;
  if (r < 0) return 128;
  return WIFEXITED(s) ? WEXITSTATUS(s) : 128 + WTERMSIG(s);
}
void bx_reap(int pid) {
  if (pid <= 1) return;
  kill(-pid, SIGKILL);
  int s;
  waitpid(pid, &s, WNOHANG);
}

static int zpath(char *out, const char *p, size_t n) { if (n >= 4096) return -1; memcpy(out, p, n); out[n] = 0; return 0; }

// Bit 0: we may write to it. Bit 1: it has other names (hard links). -1: not there.
int bx_facts(const char *path, size_t n) {
  char p[4096];
  struct stat s;
  if (zpath(p, path, n) || stat(p, &s)) return -1;
  return (access(p, W_OK) == 0) | (s.st_nlink > 1) << 1;
}
// Give `to` the owner, mode, and on macOS the attributes and access list of `from`. 0 when all took.
int bx_dress(const char *from, size_t fn, const char *to, size_t tn) {
  char f[4096], t[4096];
  struct stat s, now;
  if (zpath(f, from, fn) || zpath(t, to, tn) || stat(f, &s) || stat(t, &now)) return -1;
#ifdef __APPLE__
  if (copyfile(f, t, NULL, COPYFILE_XATTR | COPYFILE_ACL)) return -1;
#endif
  if ((s.st_uid != now.st_uid || s.st_gid != now.st_gid) && chown(t, s.st_uid, s.st_gid)) return -1;
  return chmod(t, s.st_mode & 07777);
}

// The working directory: its length, or -1.
int64_t bx_cwd(char *into, uint64_t room) { return getcwd(into, room) ? (int64_t)strlen(into) : -1; }
int bx_pid(void) { return (int)getpid(); }
