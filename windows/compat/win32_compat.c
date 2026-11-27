/*
 * Fish-IRCd Windows compatibility layer (implementation).
 * See win32_compat.h for an overview.
 */
#ifdef _WIN32

#include "win32_compat.h"

#include <stdarg.h>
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
  }
  return 0;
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

static char *build_command_line(char *const argv[])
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
  char *cmdline = build_command_line(argv);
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

pid_t win_spawn(const char *path, char *const argv[], int fd_in, int fd_out, int fd_err)
{
  STARTUPINFOEXA si;
  PROCESS_INFORMATION pi;
  SIZE_T attr_size = 0;
  HANDLE inherit[3];
  DWORD inherit_flags[3], n_inherit = 0, marked = 0, flags = 0, error;
  BOOL redirect = (fd_in >= 0 || fd_out >= 0 || fd_err >= 0);
  char *cmdline;
  int i, slot = -1;
  HANDLE waiter;

  (void)path; /* argv[0] is resolved by CreateProcess like execvp() would */
  cmdline = build_command_line(argv);
  if (!cmdline)
    return -1;

  memset(&si, 0, sizeof(si));
  memset(&pi, 0, sizeof(pi));
  si.StartupInfo.cb = sizeof(si);

  if (redirect) {
    HANDLE std_in = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE std_out = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE std_err = GetStdHandle(STD_ERROR_HANDLE);

    if (fd_in >= 0) std_in = std_handle_for(fd_in);
    if (fd_out >= 0) std_out = std_handle_for(fd_out);
    if (fd_err >= 0) std_err = std_handle_for(fd_err);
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
  errno = ESRCH;
  return -1;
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

  (void)priority;
  va_start(ap, fmt);
  vsnprintf(msg, sizeof(msg), fmt, ap);
  va_end(ap);
  snprintf(line, sizeof(line), "%s: %s\n", syslog_ident, msg);
  OutputDebugStringA(line);
}

void closelog(void)
{
}

#endif /* _WIN32 */
