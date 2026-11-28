/*
 * Fish-IRCd Windows compatibility layer.
 *
 * This header is force-included (/FI or -include) into every translation
 * unit of the Windows build.  It provides the small subset of POSIX that the
 * server relies on on top of the Win32 / Winsock API, for both MSVC and
 * MinGW-w64.
 *
 * Socket descriptors: the server treats sockets as small integers that are
 * used as array indices.  Winsock SOCKET handles are large, so every socket
 * is registered in a table (see win32_compat.c) and the server only ever
 * sees the table index.  close()/read()/write()/send() transparently
 * dispatch between sockets and CRT file descriptors.
 */
#ifndef FISH_WIN32_COMPAT_H
#define FISH_WIN32_COMPAT_H

#ifdef _WIN32

#ifndef WIN32_LEAN_AND_MEAN
# define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
# define NOMINMAX
#endif
#ifndef _CRT_SECURE_NO_WARNINGS
# define _CRT_SECURE_NO_WARNINGS
#endif
#ifndef _CRT_RAND_S
# define _CRT_RAND_S
#endif
#ifndef _CRT_NONSTDC_NO_WARNINGS
# define _CRT_NONSTDC_NO_WARNINGS
#endif
#ifndef _WINSOCK_DEPRECATED_NO_WARNINGS
# define _WINSOCK_DEPRECATED_NO_WARNINGS
#endif
/* Keep the Windows headers from leaking short, generic identifiers.  A few
 * sources (those using the IP helper API) need the full set of headers. */
#ifndef FISH_FULL_WINDOWS_H
# define NOGDI
# define NOUSER
# define NOSERVICE
# define NOMCX
# define NOIME
# define NOCRYPT
# define NOSOUND
# define NOCOMM
# define NOKANJI
# define NOHELP
# define NOPROFILER
# define NODEFERWINDOWPOS
#endif

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <io.h>
#include <process.h>
#include <direct.h>
#include <fcntl.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>

/* Names from the Windows headers that collide with server identifiers. */
#undef ERROR
#undef small
#undef IN
#undef OUT
#undef OPTIONAL
#undef DELETE
#undef interface
#undef IGNORE
#undef FORCEINLINE

/* Winsock errors are mapped onto POSIX errno values; EAGAIN and
 * EWOULDBLOCK must be the same value, as on Linux. */
#undef EWOULDBLOCK
#define EWOULDBLOCK EAGAIN

/* The CRT rejects X_OK; the .exe suffix decides executability on Windows. */
#undef X_OK
#define X_OK 0

#ifdef _MSC_VER
/* GCC builtins used by the server. */
# include <intrin.h>
static __inline int win_clz(unsigned int x)
{
  unsigned long i;
  return _BitScanReverse(&i, x) ? 31 - (int)i : 32;
}
# define __builtin_clz(x) win_clz(x)
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __MINGW32__
typedef int uid_t;
typedef int gid_t;
# ifndef gmtime_r
#  define gmtime_r(t, out)    (gmtime_s((out), (t)) == 0 ? (out) : NULL)
#  define localtime_r(t, out) (localtime_s((out), (t)) == 0 ? (out) : NULL)
# endif
#endif

#ifdef _MSC_VER
typedef int pid_t;
typedef int uid_t;
typedef int gid_t;
typedef unsigned short mode_t;
# ifndef _SSIZE_T_DEFINED
typedef SSIZE_T ssize_t;
#  define _SSIZE_T_DEFINED
# endif
# define strcasecmp  _stricmp
# define strncasecmp _strnicmp
# define strtok_r    strtok_s
# define getpid      _getpid
# define __attribute__(x)
# ifndef F_OK
#  define F_OK 0
#  define R_OK 4
#  define W_OK 2
# endif
# ifndef STDIN_FILENO
#  define STDIN_FILENO  0
#  define STDOUT_FILENO 1
#  define STDERR_FILENO 2
# endif
# ifndef S_ISDIR
#  define S_ISDIR(m) (((m) & _S_IFMT) == _S_IFDIR)
#  define S_ISREG(m) (((m) & _S_IFMT) == _S_IFREG)
# endif
#else
# include <unistd.h>
# include <sys/time.h>
# include <strings.h>
#endif

#ifndef S_IRUSR
# define S_IRUSR _S_IREAD
# define S_IWUSR _S_IWRITE
# define S_IXUSR 0
# define S_IRGRP 0
# define S_IWGRP 0
# define S_IXGRP 0
# define S_IROTH 0
# define S_IWOTH 0
# define S_IXOTH 0
#endif
#ifndef O_NOCTTY
# define O_NOCTTY 0
#endif
#ifndef O_NONBLOCK
# define O_NONBLOCK 0
#endif
#ifndef O_BINARY
# define O_BINARY 0
#endif

/* POSIX signals that do not exist on Windows. */
#ifndef SIGHUP
# define SIGHUP   1
#endif
#ifndef SIGPIPE
# define SIGPIPE  13
#endif
#ifndef SIGALRM
# define SIGALRM  14
#endif
#ifndef SIGCHLD
# define SIGCHLD  17
#endif
#ifndef SIGWINCH
# define SIGWINCH 28
#endif

/* ---- sockets / file descriptors ------------------------------------- */

/** Lowest descriptor number handed out for sockets (CRT files stay below). */
#define FISH_SOCK_FD_BASE 64

int      win_sock_register(SOCKET s);
SOCKET   win_sock_get(int fd);
int      win_is_sock(int fd);
int      win_close(int fd);
int      win_read(int fd, void *buf, unsigned int len);
int      win_write(int fd, const void *buf, unsigned int len);
int      win_send(int fd, const void *buf, int len, int flags);
void     win_set_errno_from_wsa(void);
int      win_wsa_to_errno(int wsaerr);
const char *win_strerror(int err);
int      win_net_startup(void);

#define close(fd)            win_close(fd)
#define read(fd, buf, len)   win_read((fd), (buf), (len))
#define write(fd, buf, len)  win_write((fd), (buf), (len))
#define send(fd, buf, len, flags) win_send((fd), (buf), (len), (flags))
#define strerror(e)          win_strerror(e)

/* ---- vectored I/O ---------------------------------------------------- */

struct iovec {
  void  *iov_base;
  size_t iov_len;
};

int  win_writev(int fd, const struct iovec *iov, int iovcnt);
#define writev(fd, iov, cnt) win_writev((fd), (iov), (cnt))

#ifndef IOV_MAX
# define IOV_MAX 64
#endif

/* ---- misc POSIX ------------------------------------------------------- */

#ifdef _MSC_VER
int  gettimeofday(struct timeval *tv, void *tz);
unsigned int sleep(unsigned int seconds);
int  getopt(int argc, char *const argv[], const char *optstring);
extern char *optarg;
extern int   optind, opterr, optopt;
struct tm *gmtime_r(const time_t *t, struct tm *out);
struct tm *localtime_r(const time_t *t, struct tm *out);
#else
# undef sleep
# define sleep(s) Sleep((DWORD)(s) * 1000)
#endif

/* No alarms; the server uses its own timer queue. */
static __inline int win_noop(int v) { (void)v; return 0; }
#define alarm(s) ((unsigned int)win_noop((int)(s)))

/* sigaction() emulation on top of the CRT signal(). */
struct sigaction {
  void (*sa_handler)(int);
  int sa_flags;
  int sa_mask;
};
#define SA_RESTART 0
#define sigset_t   int
#define sigemptyset(s) (*(s) = 0)
#define sigaddset(s, n) win_noop(n)
int win_sigaction(int sig, const struct sigaction *act, struct sigaction *old);
#define sigaction(sig, act, old) win_sigaction((sig), (act), (old))
int win_kill(pid_t pid, int sig);
#define kill(pid, sig) win_kill((pid), (sig))

/* waitpid() for processes started with win_spawn(). */
#define WNOHANG 1
#define WIFEXITED(s)   1
#define WEXITSTATUS(s) (s)
#define WIFSIGNALED(s) 0
#define WTERMSIG(s)    0
pid_t win_waitpid(pid_t pid, int *status, int options);
#define waitpid(pid, status, opts) win_waitpid((pid), (status), (opts))

/* fcntl() record locking is only used for the pid file. */
#ifndef F_SETLK
# define F_SETLK 6
# define F_WRLCK 1
# define SEEK_SET_LOCK 0
struct flock {
  short l_type;
  short l_whence;
  long  l_start;
  long  l_len;
  pid_t l_pid;
};
#endif
int win_fcntl_lock(int fd, int cmd, struct flock *lock);
#define fcntl(fd, cmd, arg) win_fcntl_lock((fd), (cmd), (arg))

#define umask(m)   win_noop((int)(m))
#define setsid()   win_noop(0)
#define getuid()   1
#define geteuid()  1
#define getgid()   1
#define getegid()  1
#define setuid(u)  win_noop((int)(u))

/** Remove POSIX-only CRT behaviour that would abort the process: invalid
 * descriptors passed to the CRT are reported through errno instead. */
void win_compat_init(void);
/** Close every registered socket (used before restarting the server). */
void win_close_all_sockets(void);

/* uname() */
struct utsname {
  char sysname[64];
  char nodename[256];
  char release[64];
  char version[128];
  char machine[64];
};
int uname(struct utsname *buf);

/* syslog() emulation: messages go to the debugger output only. */
#define LOG_EMERG   0
#define LOG_ALERT   1
#define LOG_CRIT    2
#define LOG_ERR     3
#define LOG_WARNING 4
#define LOG_NOTICE  5
#define LOG_INFO    6
#define LOG_DEBUG   7
#define LOG_PID     0x01
#define LOG_NDELAY  0x08
#define LOG_USER    (1<<3)
#define LOG_MAIL    (2<<3)
#define LOG_DAEMON  (3<<3)
#define LOG_AUTH    (4<<3)
#define LOG_LPR     (6<<3)
#define LOG_NEWS    (7<<3)
#define LOG_UUCP    (8<<3)
#define LOG_CRON    (9<<3)
#define LOG_LOCAL0  (16<<3)
#define LOG_LOCAL1  (17<<3)
#define LOG_LOCAL2  (18<<3)
#define LOG_LOCAL3  (19<<3)
#define LOG_LOCAL4  (20<<3)
#define LOG_LOCAL5  (21<<3)
#define LOG_LOCAL6  (22<<3)
#define LOG_LOCAL7  (23<<3)
void openlog(const char *ident, int option, int facility);
void syslog(int priority, const char *fmt, ...);
void closelog(void);

/* Process creation used by the iauth and restart code.  A negative fd leaves
 * the corresponding standard handle untouched. */
pid_t win_spawn(const char *path, char *const argv[], int fd_in, int fd_out, int fd_err);
/* Start a child that uses ordinary standard I/O (stdin, stdout, stderr are
 * anonymous pipes, so any language runtime works). Threads copy the data
 * between the pipes and the sockets \a fd_io (stdin and stdout) and
 * \a fd_err (stderr). The descriptors are duplicated and stay owned by the
 * caller, who may close them afterwards. */
pid_t win_spawn_piped(const char *path, char *const argv[], int fd_io, int fd_err);
/* Start the server with its original working directory, optionally detached. */
int win_spawn_server(const char *path, char *const argv[], const char *directory, int detached);
/* Quote a NULL-terminated argument vector into a CreateProcess() command line;
 * the result must be released with free(). */
char *win_build_command_line(char *const argv[]);
/* Run the handler registered for a signal as if it had been raised;
 * returns 0 when no handler is registered. */
int win_raise_signal(int sig);

/* ---- Windows service support (win32_service.c) ------------------------ */

/** Default name of the Windows service. */
#define FISH_SERVICE_NAME "FishIRCd"

/* The functions returning unsigned long return 0 or a Windows error code. */
/** Connect the process to the Service Control Manager (the "-S" option). */
unsigned long win_service_connect(const char *name);
/** Tell the Service Control Manager that the server is up. */
void win_service_running(void);
/** Non-zero when running under the Service Control Manager. */
int win_service_active(void);
/** Create the service; \a args are the server options after "-S <name>". */
unsigned long win_service_install(const char *name, const char *exe, char *const args[]);
/** Stop and delete the service. */
unsigned long win_service_uninstall(const char *name);
/** Wait for the service to stop, then start it again (used by RESTART). */
unsigned long win_service_restart_helper(const char *name);
/** Write a message to the Windows Event Log (only when running as service). */
int win_eventlog_write(int priority, const char *message);
/** Text for a Windows error code. */
const char *win_error_message(unsigned long error);

/* BSD random() and getpass() used by umkpasswd. */
long  win_random(void);
void  win_srandom(unsigned int seed);
char *win_getpass(const char *prompt);
#define random()     win_random()
#define srandom(s)   win_srandom(s)
#define getpass(p)   win_getpass(p)

#ifdef __cplusplus
}
#endif

#endif /* _WIN32 */
#endif /* FISH_WIN32_COMPAT_H */
