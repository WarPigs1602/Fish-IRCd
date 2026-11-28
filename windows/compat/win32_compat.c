/*
 * Fish-IRCd Windows compatibility layer (implementation).
 * See win32_compat.h for an overview.
 */
#ifdef _WIN32

#include "win32_compat.h"

#include <fcntl.h>
#include <stdarg.h>
#include <stdlib.h>
#ifdef _MSC_VER
# include <crtdbg.h>
#endif

/* The compat header redirects these; here we need the real thing. */
#undef close
#undef read
#undef write
#undef send
#undef strerror
#undef writev
#undef sigaction
#undef kill
#undef waitpid
#undef fcntl
#undef sleep
#undef random
#undef srandom
#undef getpass
#define FISH_MAX_FDS 65536

static SOCKET sock_tab[FISH_MAX_FDS];
static int sock_tab_ready;
static int sock_lowest_free = FISH_SOCK_FD_BASE;
static int wsa_started;

/** Start Winsock (once) and initialise the descriptor table. */
int win_net_startup(void)
{
  int i;
  WSADATA wsa;

  if (wsa_started)
    return 1;
  if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    return 0;
  for (i = 0; i < FISH_MAX_FDS; i++)
    sock_tab[i] = INVALID_SOCKET;
  sock_tab_ready = 1;
  wsa_started = 1;
  return 1;
}

/** Register a Winsock socket and return the small integer used for it. */
int win_sock_register(SOCKET s)
{
  int i;

  if (!win_net_startup())
    return -1;
  for (i = sock_lowest_free; i < FISH_MAX_FDS; i++) {
    if (sock_tab[i] == INVALID_SOCKET) {
      sock_tab[i] = s;
      sock_lowest_free = i + 1;
      return i;
    }
  }
  return -1;
}

SOCKET win_sock_get(int fd)
{
  if (!sock_tab_ready || fd < FISH_SOCK_FD_BASE || fd >= FISH_MAX_FDS)
    return INVALID_SOCKET;
  return sock_tab[fd];
}

int win_is_sock(int fd)
{
  return win_sock_get(fd) != INVALID_SOCKET;
}

static void invalid_param_handler(const wchar_t *expr, const wchar_t *func,
                                  const wchar_t *file, unsigned int line,
                                  uintptr_t reserved)
{
  (void)expr; (void)func; (void)file; (void)line; (void)reserved;
}

void win_compat_init(void)
{
  _set_invalid_parameter_handler(invalid_param_handler);
  /* Unix files have no text mode: keep "\n" and 0x1A untouched in logs, the
   * pid file and configuration files. */
  _set_fmode(_O_BINARY);
#ifdef _MSC_VER
  _CrtSetReportMode(_CRT_ASSERT, 0);
#endif
  win_net_startup();
}

void win_close_all_sockets(void)
{
  int i;

  if (!sock_tab_ready)
    return;
  for (i = FISH_SOCK_FD_BASE; i < FISH_MAX_FDS; i++) {
    if (sock_tab[i] != INVALID_SOCKET) {
      closesocket(sock_tab[i]);
      sock_tab[i] = INVALID_SOCKET;
    }
  }
  sock_lowest_free = FISH_SOCK_FD_BASE;
}

/* ---- errno mapping --------------------------------------------------- */

int win_wsa_to_errno(int e)
{
  switch (e) {
  case 0:                   return 0;
  case WSAEWOULDBLOCK:      return EWOULDBLOCK;
  case WSAEINPROGRESS:      return EINPROGRESS;
  case WSAEALREADY:         return EALREADY;
  case WSAENOTSOCK:         return ENOTSOCK;
  case WSAEDESTADDRREQ:     return EDESTADDRREQ;
  case WSAEMSGSIZE:         return EMSGSIZE;
  case WSAEPROTONOSUPPORT:  return EPROTONOSUPPORT;
  case WSAEOPNOTSUPP:       return EOPNOTSUPP;
  case WSAEAFNOSUPPORT:     return EAFNOSUPPORT;
  case WSAEADDRINUSE:       return EADDRINUSE;
  case WSAEADDRNOTAVAIL:    return EADDRNOTAVAIL;
  case WSAENETDOWN:         return ENETDOWN;
  case WSAENETUNREACH:      return ENETUNREACH;
  case WSAENETRESET:        return ENETRESET;
  case WSAECONNABORTED:     return ECONNABORTED;
  case WSAECONNRESET:       return ECONNRESET;
  case WSAENOBUFS:          return ENOBUFS;
  case WSAEISCONN:          return EISCONN;
  case WSAENOTCONN:         return ENOTCONN;
  case WSAESHUTDOWN:        return EPIPE;
  case WSAETIMEDOUT:        return ETIMEDOUT;
  case WSAECONNREFUSED:     return ECONNREFUSED;
  case WSAEHOSTUNREACH:     return EHOSTUNREACH;
  case WSAEHOSTDOWN:        return EHOSTUNREACH;
  case WSAEACCES:           return EACCES;
  case WSAEINTR:            return EINTR;
  case WSAEBADF:            return EBADF;
  case WSAEINVAL:           return EINVAL;
  case WSAEMFILE:           return EMFILE;
  case WSAEFAULT:           return EFAULT;
  default:                  return EIO;
  }
}

void win_set_errno_from_wsa(void)
{
  errno = win_wsa_to_errno(WSAGetLastError());
}

const char *win_strerror(int err)
{
  switch (err) {
  case EWOULDBLOCK:     return "Resource temporarily unavailable";
  case EINPROGRESS:     return "Operation now in progress";
  case EALREADY:        return "Operation already in progress";
  case ENOTSOCK:        return "Socket operation on non-socket";
  case EDESTADDRREQ:    return "Destination address required";
  case EMSGSIZE:        return "Message too long";
  case EPROTONOSUPPORT: return "Protocol not supported";
  case EOPNOTSUPP:      return "Operation not supported";
  case EAFNOSUPPORT:    return "Address family not supported";
  case EADDRINUSE:      return "Address already in use";
  case EADDRNOTAVAIL:   return "Cannot assign requested address";
  case ENETDOWN:        return "Network is down";
  case ENETUNREACH:     return "Network is unreachable";
  case ENETRESET:       return "Network dropped connection on reset";
  case ECONNABORTED:    return "Software caused connection abort";
  case ECONNRESET:      return "Connection reset by peer";
  case ENOBUFS:         return "No buffer space available";
  case EISCONN:         return "Socket is already connected";
  case ENOTCONN:        return "Socket is not connected";
  case ETIMEDOUT:       return "Connection timed out";
  case ECONNREFUSED:    return "Connection refused";
  case EHOSTUNREACH:    return "No route to host";
  default:              return strerror(err);
  }
}

/* ---- descriptor I/O -------------------------------------------------- */

int win_close(int fd)
{
  SOCKET s = win_sock_get(fd);

  if (s != INVALID_SOCKET) {
    sock_tab[fd] = INVALID_SOCKET;
    if (fd < sock_lowest_free)
      sock_lowest_free = fd;
    if (closesocket(s) != 0) {
      win_set_errno_from_wsa();
      return -1;
    }
    return 0;
  }
  return _close(fd);
}

int win_read(int fd, void *buf, unsigned int len)
{
  SOCKET s = win_sock_get(fd);

  if (s != INVALID_SOCKET) {
    int r = recv(s, (char *)buf, (int)len, 0);
    if (r < 0)
      win_set_errno_from_wsa();
    return r;
  }
  return _read(fd, buf, len);
}

int win_write(int fd, const void *buf, unsigned int len)
{
  SOCKET s = win_sock_get(fd);

  if (s != INVALID_SOCKET) {
    int r = (send)(s, (const char *)buf, (int)len, 0);
    if (r < 0)
      win_set_errno_from_wsa();
    return r;
  }
  return _write(fd, buf, len);
}

int win_send(int fd, const void *buf, int len, int flags)
{
  SOCKET s = win_sock_get(fd);
  int r;

  if (s == INVALID_SOCKET) {
    errno = ENOTSOCK;
    return -1;
  }
  r = (send)(s, (const char *)buf, len, flags);
  if (r < 0)
    win_set_errno_from_wsa();
  return r;
}

int win_writev(int fd, const struct iovec *iov, int iovcnt)
{
  SOCKET s = win_sock_get(fd);
  int i, total = 0;

  if (s != INVALID_SOCKET) {
    WSABUF bufs[IOV_MAX];
    DWORD sent = 0;

    if (iovcnt > IOV_MAX)
      iovcnt = IOV_MAX;
    for (i = 0; i < iovcnt; i++) {
      bufs[i].buf = (CHAR *)iov[i].iov_base;
      bufs[i].len = (ULONG)iov[i].iov_len;
    }
    if (WSASend(s, bufs, (DWORD)iovcnt, &sent, 0, NULL, NULL) != 0) {
      win_set_errno_from_wsa();
      return -1;
    }
    return (int)sent;
  }

  for (i = 0; i < iovcnt; i++) {
    int r = _write(fd, iov[i].iov_base, (unsigned int)iov[i].iov_len);
    if (r < 0)
      return total ? total : -1;
    total += r;
    if ((size_t)r < iov[i].iov_len)
      break;
  }
  return total;
}

/* ---- time / sleep / reentrant helpers -------------------------------- */

#ifdef _MSC_VER
int gettimeofday(struct timeval *tv, void *tz)
{
  FILETIME ft;
  ULARGE_INTEGER u;

  (void)tz;
  if (tv) {
    GetSystemTimePreciseAsFileTime(&ft);
    u.LowPart = ft.dwLowDateTime;
    u.HighPart = ft.dwHighDateTime;
    u.QuadPart -= 116444736000000000ULL; /* 1601 -> 1970 */
    tv->tv_sec = (long)(u.QuadPart / 10000000ULL);
    tv->tv_usec = (long)((u.QuadPart % 10000000ULL) / 10ULL);
  }
  return 0;
}

unsigned int sleep(unsigned int seconds)
{
  Sleep(seconds * 1000U);
  return 0;
}

struct tm *gmtime_r(const time_t *t, struct tm *out)
{
  return gmtime_s(out, t) == 0 ? out : NULL;
}

struct tm *localtime_r(const time_t *t, struct tm *out)
{
  return localtime_s(out, t) == 0 ? out : NULL;
}

/* ---- getopt ---------------------------------------------------------- */

char *optarg;
int optind = 1, opterr = 1, optopt;

int getopt(int argc, char *const argv[], const char *optstring)
{
  static int nextchar;
  const char *spec;
  char c;

  optarg = NULL;
  if (optind >= argc || argv[optind] == NULL)
    return -1;
  if (nextchar == 0) {
    if (argv[optind][0] != '-' || argv[optind][1] == '\0')
      return -1;
    if (argv[optind][1] == '-' && argv[optind][2] == '\0') {
      optind++;
      return -1;
    }
    nextchar = 1;
  }

  c = argv[optind][nextchar++];
  spec = strchr(optstring, c);
  if (c == ':' || spec == NULL) {
    optopt = c;
    if (argv[optind][nextchar] == '\0') {
      optind++;
      nextchar = 0;
    }
    if (opterr && optstring[0] != ':')
      fprintf(stderr, "%s: illegal option -- %c\n", argv[0], c);
    return '?';
  }

  if (spec[1] == ':') {
    if (argv[optind][nextchar] != '\0') {
      optarg = &argv[optind][nextchar];
      optind++;
    } else if (optind + 1 < argc) {
      optarg = argv[optind + 1];
      optind += 2;
    } else {
      optopt = c;
      optind++;
      nextchar = 0;
      if (opterr && optstring[0] != ':')
        fprintf(stderr, "%s: option requires an argument -- %c\n", argv[0], c);
      return optstring[0] == ':' ? ':' : '?';
    }
    nextchar = 0;
  } else if (argv[optind][nextchar] == '\0') {
    optind++;
    nextchar = 0;
  }
  return c;
}
#endif /* _MSC_VER */

/* ---- signals ---------------------------------------------------------- */

#define FISH_NSIG 32

static void (*sig_handlers[FISH_NSIG])(int);
static int ctrl_handler_installed;

static BOOL WINAPI console_ctrl_handler(DWORD type)
{
  int sig;
  void (*h)(int);

  switch (type) {
  case CTRL_C_EVENT:
  case CTRL_BREAK_EVENT:
    sig = SIGINT;
    break;
  case CTRL_CLOSE_EVENT:
  case CTRL_LOGOFF_EVENT:
  case CTRL_SHUTDOWN_EVENT:
    sig = SIGTERM;
    break;
  default:
    return FALSE;
  }
  h = sig_handlers[sig];
  if (h == SIG_IGN)
    return TRUE;
  if (h == SIG_DFL || h == NULL)
    return FALSE;
  h(sig);
  return TRUE;
}

/* Signals from other processes (kill -HUP on Unix) arrive as named events
 * "Global\FishIRCd-<pid>-<signal>". The default security descriptor lets only
 * the owner, administrators and SYSTEM signal the process. */
static const int remote_signals[] = { SIGHUP, SIGINT, SIGTERM };
#define FISH_REMOTE_SIGNALS ((int)(sizeof(remote_signals) / sizeof(remote_signals[0])))

static HANDLE remote_events[FISH_REMOTE_SIGNALS];
static int remote_started;

static void remote_event_name(char *name, size_t size, DWORD pid, int sig)
{
  snprintf(name, size, "Global\\FishIRCd-%lu-%d", (unsigned long)pid, sig);
}

static DWORD WINAPI remote_signal_thread(LPVOID arg)
{
  (void)arg;
  for (;;) {
    DWORD r = WaitForMultipleObjects(FISH_REMOTE_SIGNALS, remote_events,
                                     FALSE, INFINITE);
    if (r < WAIT_OBJECT_0 + FISH_REMOTE_SIGNALS)
      win_raise_signal(remote_signals[r - WAIT_OBJECT_0]);
    else
      return 0;
  }
}

static void remote_signals_start(void)
{
  char name[64];
  HANDLE thread;
  int i;

  remote_started = 1;
  for (i = 0; i < FISH_REMOTE_SIGNALS; i++) {
    remote_event_name(name, sizeof(name), GetCurrentProcessId(),
                      remote_signals[i]);
    remote_events[i] = CreateEventA(NULL, FALSE, FALSE, name);
    if (!remote_events[i])
      goto fail;
  }
  thread = CreateThread(NULL, 0, remote_signal_thread, NULL, 0, NULL);
  if (thread) {
    CloseHandle(thread);
    return;
  }
fail:
  /* Without the events only the console and the service can signal us. */
  for (i = 0; i < FISH_REMOTE_SIGNALS; i++)
    if (remote_events[i]) {
      CloseHandle(remote_events[i]);
      remote_events[i] = NULL;
    }
}

static int is_remote_signal(int sig)
{
  int i;

  for (i = 0; i < FISH_REMOTE_SIGNALS; i++)
    if (remote_signals[i] == sig)
      return 1;
  return 0;
}

static int kill_other_process(pid_t pid, int sig)
{
  char name[64];
  HANDLE handle;
  DWORD error;

  if (sig == 0) {
    handle = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, (DWORD)pid);
    if (handle) {
      CloseHandle(handle);
      return 0;
    }
  } else if (is_remote_signal(sig)) {
    remote_event_name(name, sizeof(name), (DWORD)pid, sig);
    handle = OpenEventA(EVENT_MODIFY_STATE, FALSE, name);
    if (handle) {
      BOOL ok = SetEvent(handle);

      CloseHandle(handle);
      if (ok)
        return 0;
      errno = EPERM;
      return -1;
    }
  } else {
    errno = EINVAL;
    return -1;
  }
  error = GetLastError();
  errno = error == ERROR_ACCESS_DENIED ? EPERM : ESRCH;
  return -1;
}

int win_sigaction(int sig, const struct sigaction *act, struct sigaction *old)
{
  if (sig <= 0 || sig >= FISH_NSIG) {
    errno = EINVAL;
    return -1;
  }
  if (old) {
    old->sa_handler = sig_handlers[sig];
    old->sa_flags = 0;
    old->sa_mask = 0;
  }
  if (act) {
    sig_handlers[sig] = act->sa_handler;
    if ((sig == SIGINT || sig == SIGTERM) && !ctrl_handler_installed) {
      SetConsoleCtrlHandler(console_ctrl_handler, TRUE);
      ctrl_handler_installed = 1;
    }
    if (is_remote_signal(sig) && act->sa_handler != SIG_DFL &&
        act->sa_handler != SIG_IGN && !remote_started)
      remote_signals_start();
  }
  return 0;
}

int win_raise_signal(int sig)
{
  void (*h)(int);

  if (sig <= 0 || sig >= FISH_NSIG)
    return 0;
  h = sig_handlers[sig];
  if (!h || h == SIG_IGN || h == SIG_DFL)
    return 0;
  h(sig);
  return 1;
}

/* ---- child processes -------------------------------------------------- */

#define FISH_MAX_CHILDREN 32

struct child {
  pid_t pid;
  HANDLE handle;
  int done;
  int status;
};

static struct child children[FISH_MAX_CHILDREN];
static CRITICAL_SECTION child_lock;
static volatile LONG child_lock_ready;

static void child_lock_init(void)
{
  if (InterlockedCompareExchange(&child_lock_ready, 1, 0) == 0)
    InitializeCriticalSection(&child_lock);
}

static DWORD WINAPI child_waiter(LPVOID arg)
{
  struct child *c = (struct child *)arg;
  DWORD code = 0;
  void (*h)(int);

  WaitForSingleObject(c->handle, INFINITE);
  GetExitCodeProcess(c->handle, &code);
  EnterCriticalSection(&child_lock);
  c->status = (int)code;
  c->done = 1;
  LeaveCriticalSection(&child_lock);
  h = sig_handlers[SIGCHLD];
  if (h && h != SIG_IGN && h != SIG_DFL)
    h(SIGCHLD); /* wakes the event loop, which then calls waitpid() */
  return 0;
}

static char *quote_arg(const char *arg, char *out)
{
  if (*arg && !strpbrk(arg, " \t\"")) {
    strcpy(out, arg);
    return out + strlen(out);
  }
  *out++ = '"';
  for (;; arg++) {
    int bs = 0;

    while (*arg == '\\') {
      bs++;
      arg++;
    }
    if (*arg == '\0') {
      memset(out, '\\', bs * 2); /* backslashes before the closing quote */
      out += bs * 2;
      break;
    }
    if (*arg == '"') {
      memset(out, '\\', bs * 2 + 1);
      out += bs * 2 + 1;
      *out++ = '"';
    } else {
      memset(out, '\\', bs);
      out += bs;
      *out++ = *arg;
    }
  }
  *out++ = '"';
  *out = '\0';
  return out;
}

static HANDLE std_handle_for(int fd)
{
  SOCKET s = win_sock_get(fd);

  if (s != INVALID_SOCKET)
    return (HANDLE)s;
  return (HANDLE)_get_osfhandle(fd);
}

static int spawn_errno(DWORD error)
{
  switch (error) {
  case ERROR_FILE_NOT_FOUND:
  case ERROR_PATH_NOT_FOUND: return ENOENT;
  case ERROR_ACCESS_DENIED: return EACCES;
  case ERROR_INVALID_HANDLE: return EBADF;
  case ERROR_INVALID_PARAMETER: return EINVAL;
  case ERROR_NOT_ENOUGH_MEMORY:
  case ERROR_OUTOFMEMORY: return ENOMEM;
  default: return EIO;
  }
}

static void restore_handle_flags(HANDLE *handles, DWORD *flags, DWORD count)
{
  DWORD i;
  for (i = 0; i < count; i++) {
    if (!SetHandleInformation(handles[i], HANDLE_FLAG_INHERIT,
                              flags[i] & HANDLE_FLAG_INHERIT)) {
      char message[128];
      snprintf(message, sizeof(message),
               "Failed to restore process handle flags (Windows error %lu)\n",
               (unsigned long)GetLastError());
      fputs(message, stderr);
      OutputDebugStringA(message);
    }
  }
}

char *win_build_command_line(char *const argv[])
{
  char *cmdline, *p;
  size_t len = 1;
  int i;

  for (i = 0; argv[i]; i++)
    len += strlen(argv[i]) * 2 + 3;
  cmdline = (char *)malloc(len);
  if (!cmdline)
    return NULL;
  p = cmdline;
  for (i = 0; argv[i]; i++) {
    if (i)
      *p++ = ' ';
    p = quote_arg(argv[i], p);
  }
  *p = '\0';
  return cmdline;
}

int win_spawn_server(const char *path, char *const argv[], const char *directory, int detached)
{
  STARTUPINFOA si;
  PROCESS_INFORMATION pi;
  char *cmdline = win_build_command_line(argv);
  BOOL created;
  DWORD error;

  if (!cmdline) {
    SetLastError(ERROR_NOT_ENOUGH_MEMORY);
    return 0;
  }
  memset(&si, 0, sizeof(si));
  memset(&pi, 0, sizeof(pi));
  si.cb = sizeof(si);
  created = CreateProcessA(path, cmdline, NULL, NULL, FALSE,
                           detached ? DETACHED_PROCESS | CREATE_NEW_PROCESS_GROUP : 0,
                           NULL, directory, &si, &pi);
  error = created ? ERROR_SUCCESS : GetLastError();
  free(cmdline);
  if (!created) {
    SetLastError(error);
    return 0;
  }
  CloseHandle(pi.hThread);
  CloseHandle(pi.hProcess);
  return 1;
}

/* Start a child with the given standard handles (when \a redirect is set);
 * the handles are made inheritable only for the duration of the call. */
static pid_t spawn_argv(char *const argv[], BOOL redirect,
                        HANDLE std_in, HANDLE std_out, HANDLE std_err)
{
  STARTUPINFOEXA si;
  PROCESS_INFORMATION pi;
  SIZE_T attr_size = 0;
  HANDLE inherit[3];
  DWORD inherit_flags[3], n_inherit = 0, marked = 0, flags = 0, error;
  char *cmdline;
  int i, slot = -1;
  HANDLE waiter;

  cmdline = win_build_command_line(argv);
  if (!cmdline)
    return -1;

  memset(&si, 0, sizeof(si));
  memset(&pi, 0, sizeof(pi));
  si.StartupInfo.cb = sizeof(si);

  if (redirect) {
    inherit[n_inherit++] = std_in;
    if (std_out != std_in)
      inherit[n_inherit++] = std_out;
    if (std_err != std_in && std_err != std_out)
      inherit[n_inherit++] = std_err;
    for (i = 0; i < (int)n_inherit; i++) {
      if (!GetHandleInformation(inherit[i], &inherit_flags[i]) ||
          !SetHandleInformation(inherit[i], HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT)) {
        error = GetLastError();
        restore_handle_flags(inherit, inherit_flags, marked);
        free(cmdline);
        errno = spawn_errno(error);
        SetLastError(error);
        return -1;
      }
      marked++;
    }
    si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
    si.StartupInfo.hStdInput = std_in;
    si.StartupInfo.hStdOutput = std_out;
    si.StartupInfo.hStdError = std_err;

    InitializeProcThreadAttributeList(NULL, 1, 0, &attr_size);
    si.lpAttributeList = (LPPROC_THREAD_ATTRIBUTE_LIST)malloc(attr_size);
    if (!si.lpAttributeList) {
      restore_handle_flags(inherit, inherit_flags, marked);
      free(cmdline);
      errno = ENOMEM;
      SetLastError(ERROR_NOT_ENOUGH_MEMORY);
      return -1;
    }
    if (!InitializeProcThreadAttributeList(si.lpAttributeList, 1, 0, &attr_size)) {
      error = GetLastError();
      free(si.lpAttributeList);
      restore_handle_flags(inherit, inherit_flags, marked);
      free(cmdline);
      errno = spawn_errno(error);
      SetLastError(error);
      return -1;
    }
    if (!UpdateProcThreadAttribute(si.lpAttributeList, 0,
                                   PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
                                   inherit, n_inherit * sizeof(HANDLE), NULL, NULL)) {
      error = GetLastError();
      DeleteProcThreadAttributeList(si.lpAttributeList);
      free(si.lpAttributeList);
      restore_handle_flags(inherit, inherit_flags, marked);
      free(cmdline);
      errno = spawn_errno(error);
      SetLastError(error);
      return -1;
    }
    flags |= EXTENDED_STARTUPINFO_PRESENT;
  }

  if (!CreateProcessA(NULL, cmdline, NULL, NULL, redirect ? TRUE : FALSE, flags,
                      NULL, NULL, &si.StartupInfo, &pi)) {
    error = GetLastError();
    if (redirect) {
      DeleteProcThreadAttributeList(si.lpAttributeList);
      free(si.lpAttributeList);
      restore_handle_flags(inherit, inherit_flags, marked);
    }
    free(cmdline);
    errno = spawn_errno(error);
    SetLastError(error);
    return -1;
  }
  if (redirect) {
    DeleteProcThreadAttributeList(si.lpAttributeList);
    free(si.lpAttributeList);
    restore_handle_flags(inherit, inherit_flags, marked);
  }
  free(cmdline);
  CloseHandle(pi.hThread);

  child_lock_init();
  EnterCriticalSection(&child_lock);
  for (i = 0; i < FISH_MAX_CHILDREN; i++) {
    if (children[i].pid == 0) {
      slot = i;
      break;
    }
  }
  if (slot >= 0) {
    children[slot].pid = (pid_t)pi.dwProcessId;
    children[slot].handle = pi.hProcess;
    children[slot].done = 0;
    children[slot].status = 0;
  }
  LeaveCriticalSection(&child_lock);

  if (slot >= 0) {
    waiter = CreateThread(NULL, 0, child_waiter, &children[slot], 0, NULL);
    if (waiter)
      CloseHandle(waiter);
  }
  return (pid_t)pi.dwProcessId;
}

/* Windows cannot run "#!" scripts. When argv[0] names a script, return a
 * new argument vector (release with free()) that starts its interpreter:
 * "#!/usr/bin/perl -w" runs "perl -w script", and "#!/usr/bin/env python3"
 * runs "python3 script". The interpreter is found through PATH. */
static char **shebang_argv(char *const argv[])
{
  char found[MAX_PATH], line[512], *interp, *rest, *end, *base, **out, *text;
  FILE *file;
  int argc = 0, n = 0, i;

  if (!argv[0] || !SearchPathA(NULL, argv[0], NULL, sizeof(found), found, NULL))
    return NULL;
  file = fopen(found, "rb");
  if (!file)
    return NULL;
  end = fgets(line, sizeof(line), file);
  fclose(file);
  if (!end || line[0] != '#' || line[1] != '!')
    return NULL;
  line[strcspn(line, "\r\n")] = '\0';

  interp = line + 2 + strspn(line + 2, " \t");
  rest = interp + strcspn(interp, " \t");
  if (*rest)
    *rest++ = '\0';
  rest += strspn(rest, " \t");
  base = interp;
  for (end = interp; *end; end++)
    if (*end == '/' || *end == '\\')
      base = end + 1;
  if (!strcmp(base, "env") && *rest) {
    interp = rest;
    rest = interp + strcspn(interp, " \t");
    if (*rest)
      *rest++ = '\0';
    rest += strspn(rest, " \t");
    base = interp;
  }
  if (!*interp)
    return NULL;
  if (base != interp && base[0])
    interp = base;
  /* Strip trailing blanks from the single optional argument. */
  for (end = rest + strlen(rest); end > rest && (end[-1] == ' ' || end[-1] == '\t'); end--)
    end[-1] = '\0';

  while (argv[argc])
    argc++;
  out = (char **)malloc((argc + 4) * sizeof(*out) + strlen(interp) + strlen(rest) + 2);
  if (!out)
    return NULL;
  text = (char *)(out + argc + 4);
  out[n++] = text;
  strcpy(text, interp);
  text += strlen(interp) + 1;
  if (*rest) {
    out[n++] = text;
    strcpy(text, rest);
  }
  for (i = 0; i < argc; i++)
    out[n++] = argv[i];
  out[n] = NULL;
  return out;
}

static pid_t spawn_handles(char *const argv[], BOOL redirect,
                           HANDLE std_in, HANDLE std_out, HANDLE std_err)
{
  char **script = shebang_argv(argv);
  pid_t pid = spawn_argv(script ? script : argv, redirect, std_in, std_out, std_err);
  int saved = errno;

  free(script);
  errno = saved;
  return pid;
}

pid_t win_spawn(const char *path, char *const argv[], int fd_in, int fd_out, int fd_err)
{
  BOOL redirect = (fd_in >= 0 || fd_out >= 0 || fd_err >= 0);

  (void)path; /* argv[0] is resolved by CreateProcess like execvp() would */
  return spawn_handles(argv, redirect,
                       fd_in >= 0 ? std_handle_for(fd_in) : GetStdHandle(STD_INPUT_HANDLE),
                       fd_out >= 0 ? std_handle_for(fd_out) : GetStdHandle(STD_OUTPUT_HANDLE),
                       fd_err >= 0 ? std_handle_for(fd_err) : GetStdHandle(STD_ERROR_HANDLE));
}

/* ---- child with ordinary standard I/O --------------------------------- */

/* A duplicated socket shared by the bridge threads that use it. */
struct bridge_sock {
  SOCKET sock;
  volatile LONG refs;
};

struct bridge {
  struct bridge_sock *bs;
  HANDLE pipe;
};

static void bridge_sock_release(struct bridge_sock *bs)
{
  if (InterlockedDecrement(&bs->refs) == 0) {
    closesocket(bs->sock);
    free(bs);
  }
}

/* Child output (pipe) -> server (socket). */
static DWORD WINAPI bridge_pipe_to_sock(LPVOID arg)
{
  struct bridge *b = (struct bridge *)arg;
  char buf[4096];
  DWORD got, off;
  int sent;

  while (ReadFile(b->pipe, buf, sizeof(buf), &got, NULL)) {
    for (off = 0; off < got; off += (DWORD)sent) {
      sent = send(b->bs->sock, buf + off, (int)(got - off), 0);
      if (sent <= 0)
        goto done;
    }
  }
done:
  CloseHandle(b->pipe);
  shutdown(b->bs->sock, SD_SEND);
  bridge_sock_release(b->bs);
  free(b);
  return 0;
}

/* Server (socket) -> child input (pipe). */
static DWORD WINAPI bridge_sock_to_pipe(LPVOID arg)
{
  struct bridge *b = (struct bridge *)arg;
  char buf[4096];
  DWORD written, off;
  int got;

  while ((got = recv(b->bs->sock, buf, sizeof(buf), 0)) > 0) {
    for (off = 0; off < (DWORD)got; off += written) {
      if (!WriteFile(b->pipe, buf + off, (DWORD)got - off, &written, NULL))
        goto done;
    }
  }
done:
  CloseHandle(b->pipe); /* the child sees end-of-file on its stdin */
  bridge_sock_release(b->bs);
  free(b);
  return 0;
}

/* Start a bridge thread; it owns \a pipe and one reference to \a bs. */
static int bridge_start(struct bridge_sock *bs, HANDLE pipe, int to_pipe)
{
  struct bridge *b = (struct bridge *)malloc(sizeof(*b));
  HANDLE thread;

  if (b) {
    b->bs = bs;
    b->pipe = pipe;
    thread = CreateThread(NULL, 0, to_pipe ? bridge_sock_to_pipe : bridge_pipe_to_sock,
                          b, 0, NULL);
    if (thread) {
      CloseHandle(thread);
      return 1;
    }
    free(b);
  }
  CloseHandle(pipe);
  bridge_sock_release(bs);
  return 0;
}

static struct bridge_sock *bridge_sock_dup(SOCKET s, LONG refs)
{
  WSAPROTOCOL_INFOW info;
  struct bridge_sock *bs;

  if (WSADuplicateSocketW(s, GetCurrentProcessId(), &info) != 0)
    return NULL;
  bs = (struct bridge_sock *)malloc(sizeof(*bs));
  if (!bs)
    return NULL;
  bs->sock = WSASocketW(FROM_PROTOCOL_INFO, FROM_PROTOCOL_INFO, FROM_PROTOCOL_INFO,
                        &info, 0, WSA_FLAG_OVERLAPPED | WSA_FLAG_NO_HANDLE_INHERIT);
  if (bs->sock == INVALID_SOCKET) {
    free(bs);
    return NULL;
  }
  bs->refs = refs;
  return bs;
}

pid_t win_spawn_piped(const char *path, char *const argv[], int fd_io, int fd_err)
{
  SOCKET s_io = win_sock_get(fd_io), s_err = win_sock_get(fd_err);
  struct bridge_sock *io = NULL, *err = NULL;
  HANDLE in_r = NULL, in_w = NULL, out_r = NULL, out_w = NULL, err_r = NULL, err_w = NULL;
  pid_t pid;
  int saved;

  (void)path; /* argv[0] is resolved by CreateProcess like execvp() would */
  if (s_io == INVALID_SOCKET || s_err == INVALID_SOCKET) {
    errno = EBADF;
    return -1;
  }
  io = bridge_sock_dup(s_io, 2);
  err = bridge_sock_dup(s_err, 1);
  if (!io || !err || !CreatePipe(&in_r, &in_w, NULL, 0) ||
      !CreatePipe(&out_r, &out_w, NULL, 0) || !CreatePipe(&err_r, &err_w, NULL, 0)) {
    saved = io && err ? spawn_errno(GetLastError()) : EMFILE;
    goto fail;
  }

  pid = spawn_handles(argv, TRUE, in_r, out_w, err_w);
  saved = errno;
  CloseHandle(in_r);
  CloseHandle(out_w);
  CloseHandle(err_w);
  if (pid < 0) {
    in_r = out_w = err_w = NULL;
    goto fail;
  }

  /* Each bridge owns its pipe end; a failure to start one stops the child. */
  if (!bridge_start(io, out_r, 0)) {
    bridge_sock_release(io);
    CloseHandle(in_w);
    bridge_start(err, err_r, 0);
    win_kill(pid, SIGTERM);
    errno = EAGAIN;
    return -1;
  }
  if (!bridge_start(io, in_w, 1)) {
    bridge_start(err, err_r, 0);
    win_kill(pid, SIGTERM);
    errno = EAGAIN;
    return -1;
  }
  if (!bridge_start(err, err_r, 0)) {
    win_kill(pid, SIGTERM);
    errno = EAGAIN;
    return -1;
  }
  return pid;

fail:
  if (in_r) CloseHandle(in_r);
  if (in_w) CloseHandle(in_w);
  if (out_r) CloseHandle(out_r);
  if (out_w) CloseHandle(out_w);
  if (err_r) CloseHandle(err_r);
  if (err_w) CloseHandle(err_w);
  if (io) { closesocket(io->sock); free(io); }
  if (err) { closesocket(err->sock); free(err); }
  errno = saved;
  return -1;
}

pid_t win_waitpid(pid_t pid, int *status, int options)
{
  int i;
  pid_t found = -1;

  (void)options;
  child_lock_init();
  EnterCriticalSection(&child_lock);
  for (i = 0; i < FISH_MAX_CHILDREN; i++) {
    if (children[i].pid != 0 && children[i].done &&
        (pid <= 0 || children[i].pid == pid)) {
      found = children[i].pid;
      if (status)
        *status = children[i].status;
      CloseHandle(children[i].handle);
      children[i].pid = 0;
      children[i].handle = NULL;
      break;
    }
  }
  LeaveCriticalSection(&child_lock);
  return found > 0 ? found : 0;
}

int win_kill(pid_t pid, int sig)
{
  int i;

  /* pid 0 means "my process group": terminate our children instead. */
  if (pid == 0 || pid == (pid_t)GetCurrentProcessId()) {
    if (pid == 0) {
      child_lock_init();
      EnterCriticalSection(&child_lock);
      for (i = 0; i < FISH_MAX_CHILDREN; i++)
        if (children[i].pid != 0 && !children[i].done)
          TerminateProcess(children[i].handle, 1);
      LeaveCriticalSection(&child_lock);
    } else if (sig > 0 && sig < FISH_NSIG && sig_handlers[sig] &&
               sig_handlers[sig] != SIG_IGN && sig_handlers[sig] != SIG_DFL) {
      sig_handlers[sig](sig);
    }
    return 0;
  }

  child_lock_init();
  EnterCriticalSection(&child_lock);
  for (i = 0; i < FISH_MAX_CHILDREN; i++) {
    if (children[i].pid == pid && !children[i].done) {
      if (sig != 0)
        TerminateProcess(children[i].handle, 1);
      LeaveCriticalSection(&child_lock);
      return 0;
    }
  }
  LeaveCriticalSection(&child_lock);
  return kill_other_process(pid, sig);
}

/* ---- pid file locking ------------------------------------------------- */

int win_fcntl_lock(int fd, int cmd, struct flock *lock)
{
  HANDLE h = (HANDLE)_get_osfhandle(fd);

  (void)lock;
  if (cmd != F_SETLK || h == INVALID_HANDLE_VALUE) {
    errno = EINVAL;
    return -1;
  }
  /* Lock a byte far past the pid text so other tools can still read it. */
  if (!LockFile(h, 0x7fffffff, 0, 1, 0)) {
    errno = EACCES;
    return -1;
  }
  return 0;
}

/* ---- random() / getpass() --------------------------------------------- */

long win_random(void)
{
  unsigned int a = 0, b = 0;

  if (rand_s(&a) != 0 || rand_s(&b) != 0)
    return (long)rand();
  return (long)(((a << 15) ^ b) & 0x7fffffffU);
}

void win_srandom(unsigned int seed)
{
  srand(seed); /* win_random() is seeded by the OS; kept for API symmetry */
}

char *win_getpass(const char *prompt)
{
  static char buf[128];
  size_t n = 0;
  HANDLE in = GetStdHandle(STD_INPUT_HANDLE);
  DWORD mode = 0, got;
  char ch;
  int console = GetConsoleMode(in, &mode);

  fputs(prompt, stderr);
  fflush(stderr);
  if (console)
    SetConsoleMode(in, mode & ~ENABLE_ECHO_INPUT);
  while (n < sizeof(buf) - 1 && ReadFile(in, &ch, 1, &got, NULL) && got == 1) {
    if (ch == '\n')
      break;
    if (ch != '\r')
      buf[n++] = ch;
  }
  buf[n] = '\0';
  if (console) {
    SetConsoleMode(in, mode);
    fputs("\n", stderr);
  }
  return buf;
}

/* ---- uname / syslog --------------------------------------------------- */

int uname(struct utsname *buf)
{
  typedef LONG (WINAPI *rtl_get_version_fn)(OSVERSIONINFOW *);
  OSVERSIONINFOW vi;
  HMODULE ntdll;
  rtl_get_version_fn fn;
  DWORD n = sizeof(buf->nodename);
  SYSTEM_INFO si;

  memset(buf, 0, sizeof(*buf));
  strcpy(buf->sysname, "Windows");
  GetComputerNameExA(ComputerNameDnsHostname, buf->nodename, &n);
  memset(&vi, 0, sizeof(vi));
  vi.dwOSVersionInfoSize = sizeof(vi);
  ntdll = GetModuleHandleA("ntdll.dll");
  fn = ntdll ? (rtl_get_version_fn)(void *)GetProcAddress(ntdll, "RtlGetVersion") : NULL;
  if (fn && fn(&vi) == 0) {
    sprintf(buf->release, "%lu.%lu", vi.dwMajorVersion, vi.dwMinorVersion);
    sprintf(buf->version, "build %lu", vi.dwBuildNumber);
  }
  GetNativeSystemInfo(&si);
  switch (si.wProcessorArchitecture) {
  case PROCESSOR_ARCHITECTURE_AMD64: strcpy(buf->machine, "x86_64"); break;
  case PROCESSOR_ARCHITECTURE_ARM64: strcpy(buf->machine, "arm64"); break;
  case PROCESSOR_ARCHITECTURE_INTEL: strcpy(buf->machine, "i686"); break;
  default:                           strcpy(buf->machine, "unknown"); break;
  }
  return 0;
}

static char syslog_ident[64];

void openlog(const char *ident, int option, int facility)
{
  (void)option;
  (void)facility;
  strncpy(syslog_ident, ident ? ident : "ircd", sizeof(syslog_ident) - 1);
}

void syslog(int priority, const char *fmt, ...)
{
  char msg[1024];
  char line[1100];
  va_list ap;

  va_start(ap, fmt);
  vsnprintf(msg, sizeof(msg), fmt, ap);
  va_end(ap);
  if (win_eventlog_write(priority, msg))
    return;
  snprintf(line, sizeof(line), "%s: %s\n", syslog_ident, msg);
  OutputDebugStringA(line);
}

void closelog(void)
{
}

#endif /* _WIN32 */
