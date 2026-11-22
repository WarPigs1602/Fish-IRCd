/** @file os_win32.c
 * @brief Windows (Winsock) implementation of the OS-dependent operations.
 *
 * This is the counterpart of os_generic.c.  Socket descriptors seen by the
 * rest of the server are small integers backed by the table in
 * windows/compat/win32_compat.c; they are translated to SOCKET handles here.
 */
#include "config.h"

#include "ircd_osdep.h"
#include "msgq.h"
#include "ircd_log.h"
#include "res.h"
#include "s_bsd.h"
#include "sys.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

#ifndef IPV6_V6ONLY
# define IPV6_V6ONLY 27
#endif
#ifndef IPV6_TCLASS
# define IPV6_TCLASS 39
#endif
#ifndef SO_EXCLUSIVEADDRUSE
# define SO_EXCLUSIVEADDRUSE ((int)(~SO_REUSEADDR))
#endif
#ifndef WSA_FLAG_NO_HANDLE_INHERIT
# define WSA_FLAG_NO_HANDLE_INHERIT 0x80
#endif

static int is_blocked(int error)
{
  return EWOULDBLOCK == error || ENOBUFS == error || EAGAIN == error;
}

/** Translate a descriptor and fail with EBADF when it is not a socket. */
#define SOCK_OR_FAIL(var, fd, retval) \
  SOCKET var = win_sock_get(fd); \
  if (var == INVALID_SOCKET) { errno = EBADF; return (retval); }

static void sockaddr_in_to_irc(const struct sockaddr_in *v4,
                               struct irc_sockaddr *irc)
{
    memset(&irc->addr, 0, 5*sizeof(int16_t));
    irc->addr.in6_16[5] = 0xffff;
    memcpy(&irc->addr.in6_16[6], &v4->sin_addr, sizeof(v4->sin_addr));
    irc->port = ntohs(v4->sin_port);
}

/** Native socket address type. */
#define sockaddr_native sockaddr_in6
/** Field name inside sockaddr_native to find address family. */
#define sn_family sin6_family

/** Convert native socket address to IRC format.
 * @param[in] v6 Native socket address.
 * @param[out] irc IRC format socket address.
 */
void sockaddr_to_irc(const struct sockaddr_in6 *v6, struct irc_sockaddr *irc)
{
    if (v6->sin6_family == AF_INET6) {
        memcpy(&irc->addr.in6_16[0], &v6->sin6_addr, sizeof(v6->sin6_addr));
        irc->port = ntohs(v6->sin6_port);
    }
    else if (v6->sin6_family == AF_INET) {
        sockaddr_in_to_irc((const struct sockaddr_in *)v6, irc);
    }
    else assert(0 && "Unhandled native address family");
}

/** Convert IRC socket address to native format.
 * @param[out] v6 Native socket address.
 * @param[in] irc IRC socket address.
 * @param[in] compat_fd If non-negative, an FD specifying address family.
 * @param[in] family Explicit address family, or zero for automatic.
 * @return Length of address written to \a v6.
 */
int sockaddr_from_irc(struct sockaddr_in6 *v6, const struct irc_sockaddr *irc, int compat_fd, int family)
{
    struct sockaddr_in6 sin6;
    int slen;
    SOCKET s;

    assert(irc != 0);
    slen = sizeof(sin6);
    s = (compat_fd >= 0) ? win_sock_get(compat_fd) : INVALID_SOCKET;
    if (family) {
        /* accept whatever user specified */
    } else if (s != INVALID_SOCKET
        && (0 == getsockname(s, (struct sockaddr*)&sin6, &slen)))
        family = sin6.sin6_family;
    else if ((irc == &VirtualHost_v4) || irc_in_addr_is_ipv4(&irc->addr))
        family = AF_INET;
    else
        family = AF_INET6;

    memset(v6, 0, sizeof(*v6));
    if (family == AF_INET) {
        struct sockaddr_in *v4 = (struct sockaddr_in*)v6;
        v4->sin_family = AF_INET;
        memcpy(&v4->sin_addr, &irc->addr.in6_16[6], sizeof(v4->sin_addr));
        v4->sin_port = htons(irc->port);
        return sizeof(*v4);
    }
    else {
        v6->sin6_family = AF_INET6;
        memcpy(&v6->sin6_addr, &irc->addr.in6_16[0], sizeof(v6->sin6_addr));
        v6->sin6_port = htons(irc->port);
        return sizeof(*v6);
    }
}

#ifdef DEBUGMODE
static unsigned long long ft_to_100ns(FILETIME ft)
{
  return ((unsigned long long)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
}

/** Send resource usage information to an enumerator function.
 * @param[in] cptr Client requesting information.
 * @param[in] uptime Wall time in seconds since the server started.
 * @param[in] enumerator Function to call to send a line to \a cptr.
 * @return Zero if some usage reports could not be sent, non-zero on success.
 */
int os_get_rusage(struct Client *cptr, int uptime, EnumFn enumerator)
{
  char buf[256];
  FILETIME created, exited, kernel, user;
  unsigned long long k, u;

  assert(0 != enumerator);
  if (!GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user))
    return 0;
  k = ft_to_100ns(kernel) / 10000000ULL;
  u = ft_to_100ns(user) / 10000000ULL;
  sprintf(buf, "CPU Secs %lu:%lu User %lu:%lu System %lu:%lu",
          (unsigned long)((k + u) / 60), (unsigned long)((k + u) % 60),
          (unsigned long)(u / 60), (unsigned long)(u % 60),
          (unsigned long)(k / 60), (unsigned long)(k % 60));
  (*enumerator)(cptr, buf);
  return 1;
}
#endif

/** Look up the most recent socket error for a socket file descriptor.
 * @param[in] fd File descriptor to check.
 * @return Error code (as an errno value) from the socket, or 0.
 */
int os_get_sockerr(int fd)
{
  int err = 0;
  int len = sizeof(err);
  SOCKET s = win_sock_get(fd);

  if (s != INVALID_SOCKET)
    getsockopt(s, SOL_SOCKET, SO_ERROR, (char*)&err, &len);
  return win_wsa_to_errno(err);
}

/** Set a file descriptor to non-blocking mode.
 * @param[in] fd %Socket file descriptor.
 * @return Non-zero on success, or zero on failure.
 */
int os_set_nonblocking(int fd)
{
  u_long on = 1;
  SOCK_OR_FAIL(s, fd, 0);

  if (ioctlsocket(s, FIONBIO, &on) != 0) {
    win_set_errno_from_wsa();
    return 0;
  }
  return 1;
}

/** Mark a socket's address as non-shareable.
 * Winsock's SO_REUSEADDR lets another process steal a bound port, so the
 * exclusive variant is the closest equivalent of the POSIX behaviour.
 * @param[in] fd %Socket file descriptor to manipulate.
 * @return Non-zero on success, or zero on failure.
 */
int os_set_reuseaddr(int fd)
{
  BOOL opt = TRUE;
  SOCK_OR_FAIL(s, fd, 0);

  return (0 == setsockopt(s, SOL_SOCKET, SO_EXCLUSIVEADDRUSE,
                          (const char*) &opt, sizeof(opt)));
}

/** Set a socket's send and receive buffer sizes.
 * @param[in] fd %Socket file descriptor to manipulate.
 * @param[in] ssize New send buffer size.
 * @param[in] rsize New receive buffer size.
 * @return Non-zero on success, or zero on failure.
 */
int os_set_sockbufs(int fd, unsigned int ssize, unsigned int rsize)
{
  int sopt = (int)ssize;
  int ropt = (int)rsize;
  SOCK_OR_FAIL(s, fd, 0);

  return (0 == setsockopt(s, SOL_SOCKET, SO_RCVBUF,
                          (const char*) &ropt, sizeof(ropt)) &&
          0 == setsockopt(s, SOL_SOCKET, SO_SNDBUF,
                          (const char*) &sopt, sizeof(sopt)));
}

/** Set a socket's "type of service" value.
 * Windows ignores IP_TOS unless a QoS policy is configured, so this is a
 * best-effort call that never reports failure.
 * @param[in] fd %Socket file descriptor to manipulate.
 * @param[in] tos New type of service value to use.
 * @param[in] family Address family of \a fd (AF_INET or AF_INET6).
 * @return Always non-zero.
 */
int os_set_tos(int fd, int tos, int family)
{
  SOCKET s = win_sock_get(fd);

  if (s != INVALID_SOCKET) {
    if (family == AF_INET)
      setsockopt(s, IPPROTO_IP, IP_TOS, (const char*)&tos, sizeof(tos));
    else if (family == AF_INET6)
      setsockopt(s, IPPROTO_IPV6, IPV6_TCLASS, (const char*)&tos, sizeof(tos));
  }
  return 1;
}

/** Disable IP options on a socket.
 * @param[in] fd %Socket file descriptor to manipulate.
 * @return Non-zero on success, or zero on failure.
 */
int os_disable_options(int fd)
{
  (void)fd;
  return 1;
}

/** Check the descriptor limit for the process.
 * @param[in] max_descriptors Ideal number of file descriptors.
 * @return Zero on success; positive number of possible file descriptors if
 * \a max_descriptors is too high.
 */
int os_set_fdlimit(unsigned int max_descriptors)
{
  /* Windows has no per-process descriptor limit; only our own table counts. */
  if (max_descriptors + FISH_SOCK_FD_BASE > 65536)
    return 65536 - FISH_SOCK_FD_BASE;
  return 0;
}

/** Attempt to read from a non-blocking socket.
 * @param[in] fd File descriptor to read from.
 * @param[out] buf Output buffer to read into.
 * @param[in] length Number of bytes to read.
 * @param[out] count_out Receives number of bytes actually read.
 * @return An IOResult value indicating status.
 */
IOResult os_recv_nonb(int fd, char* buf, unsigned int length,
                 unsigned int* count_out)
{
  int res;
  SOCKET s = win_sock_get(fd);
  assert(0 != buf);
  assert(0 != count_out);

  *count_out = 0;
  if (s == INVALID_SOCKET) {
    errno = EBADF;
    return IO_FAILURE;
  }
  if (0 < (res = recv(s, buf, (int)length, 0))) {
    *count_out = (unsigned) res;
    return IO_SUCCESS;
  } else if (res == 0) {
    errno = 0; /* or ECONNRESET? */
    return IO_FAILURE;
  } else {
    win_set_errno_from_wsa();
    return is_blocked(errno) ? IO_BLOCKED : IO_FAILURE;
  }
}

/** Attempt to read from a non-blocking UDP socket.
 * @param[in] fd File descriptor to read from.
 * @param[out] buf Output buffer to read into.
 * @param[in] length Number of bytes to read.
 * @param[out] length_out Receives number of bytes actually read.
 * @param[out] addr_out Peer address that sent the message.
 * @return An IOResult value indicating status.
 */
IOResult os_recvfrom_nonb(int fd, char* buf, unsigned int length,
                          unsigned int* length_out,
                          struct irc_sockaddr* addr_out)
{
  struct sockaddr_native addr;
  int len = sizeof(addr);
  int res;
  SOCKET s = win_sock_get(fd);
  assert(0 != buf);
  assert(0 != length_out);
  assert(0 != addr_out);

  *length_out = 0;
  if (s == INVALID_SOCKET) {
    errno = EBADF;
    return IO_FAILURE;
  }
  res = recvfrom(s, buf, (int)length, 0, (struct sockaddr*) &addr, &len);
  if (-1 < res) {
    sockaddr_to_irc(&addr, addr_out);
    *length_out = res;
    return IO_SUCCESS;
  } else {
    win_set_errno_from_wsa();
    /* A UDP socket reports an ICMP error for an earlier send this way. */
    if (errno == ECONNRESET)
      return IO_BLOCKED;
    return is_blocked(errno) ? IO_BLOCKED : IO_FAILURE;
  }
}

/** Attempt to write on a non-blocking UDP socket.
 * @param[in] fd File descriptor to write to.
 * @param[in] buf Output buffer to send from.
 * @param[in] length Number of bytes to write.
 * @param[out] count_out Receives number of bytes actually written.
 * @param[in] flags Flags for call to sendto().
 * @param[in] peer Destination address of the message.
 * @return An IOResult value indicating status.
 */
IOResult os_sendto_nonb(int fd, const char* buf, unsigned int length,
                        unsigned int* count_out, unsigned int flags,
                        const struct irc_sockaddr* peer)
{
  struct sockaddr_native addr;
  int res, size;
  SOCKET s = win_sock_get(fd);
  assert(0 != buf);

  if (count_out)
    *count_out = 0;
  if (s == INVALID_SOCKET) {
    errno = EBADF;
    return IO_FAILURE;
  }
  size = sockaddr_from_irc(&addr, peer, fd, 0);
  assert((addr.sn_family == AF_INET) == irc_in_addr_is_ipv4(&peer->addr));
  if (-1 < (res = sendto(s, buf, (int)length, (int)flags, (struct sockaddr*)&addr, size))) {
    if (count_out)
      *count_out = (unsigned) res;
    return IO_SUCCESS;
  } else {
    win_set_errno_from_wsa();
    return is_blocked(errno) ? IO_BLOCKED : IO_FAILURE;
  }
}

/** Attempt to write on a connected socket.
 * @param[in] fd File descriptor to write to.
 * @param[in] buf Output buffer to send from.
 * @param[in] length Number of bytes to write.
 * @param[out] count_out Receives number of bytes actually written.
 * @return An IOResult value indicating status.
 */
IOResult os_send_nonb(int fd, const char* buf, unsigned int length, 
                 unsigned int* count_out)
{
  int res;
  SOCKET s = win_sock_get(fd);
  assert(0 != buf);
  assert(0 != count_out);

  *count_out = 0;
  if (s == INVALID_SOCKET) {
    errno = EBADF;
    return IO_FAILURE;
  }
  if (-1 < (res = (send)(s, buf, (int)length, 0))) {
    *count_out = (unsigned) res;
    return IO_SUCCESS;
  } else {
    win_set_errno_from_wsa();
    return is_blocked(errno) ? IO_BLOCKED : IO_FAILURE;
  }
}

/** Attempt a vectored write on a connected socket.
 * @param[in] fd File descriptor to write to.
 * @param[in] buf Message queue to send from.
 * @param[out] count_in Number of bytes mapped from \a buf.
 * @param[out] count_out Receives number of bytes actually written.
 * @return An IOResult value indicating status.
 */
IOResult os_sendv_nonb(int fd, struct MsgQ* buf, unsigned int* count_in,
		       unsigned int* count_out)
{
  int res;
  int count;
  struct iovec iov[IOV_MAX];

  assert(0 != buf);
  assert(0 != count_in);
  assert(0 != count_out);

  *count_in = 0;
  *count_out = 0;
  count = msgq_mapiov(buf, iov, IOV_MAX, count_in);

  if (-1 < (res = win_writev(fd, iov, count))) {
    *count_out = (unsigned) res;
    return IO_SUCCESS;
  } else {
    return is_blocked(errno) ? IO_BLOCKED : IO_FAILURE;
  }
}

/** Open a TCP or UDP socket on a particular address.
 * @param[in] local Local address to bind to.
 * @param[in] type SOCK_STREAM or SOCK_DGRAM.
 * @param[in] port_name Port name (used in error diagnostics).
 * @param[in] family A specific address family to use, or 0 for automatic.
 * @return Bound descriptor, or -1 on error.
 */
int os_socket(const struct irc_sockaddr* local, int type, const char* port_name, int family)
{
  struct sockaddr_native addr;
  int size, fd;
  SOCKET s;

  assert(local != 0);
  if (!win_net_startup()) {
    report_error(SOCKET_ERROR_MSG, port_name, ENETDOWN);
    return -1;
  }
  size = sockaddr_from_irc(&addr, local, -1, family);
  s = WSASocketW(addr.sn_family, type, 0, NULL, 0,
                 WSA_FLAG_OVERLAPPED | WSA_FLAG_NO_HANDLE_INHERIT);
  if (s == INVALID_SOCKET) {
    win_set_errno_from_wsa();
    report_error(SOCKET_ERROR_MSG, port_name, errno);
    return -1;
  }
  fd = win_sock_register(s);
  if (fd < 0) {
    closesocket(s);
    report_error(CONNLIMIT_ERROR_MSG, port_name, 0);
    return -1;
  }
  if (fd > MAXCLIENTS - 1) {
    report_error(CONNLIMIT_ERROR_MSG, port_name, 0);
    close(fd);
    return -1;
  }
  if (!os_set_reuseaddr(fd)) {
    win_set_errno_from_wsa();
    report_error(REUSEADDR_ERROR_MSG, port_name, errno);
    close(fd);
    return -1;
  }
  if (!os_set_nonblocking(fd)) {
    report_error(NONB_ERROR_MSG, port_name, errno);
    close(fd);
    return -1;
  }
  if (local) {
    if (addr.sn_family == AF_INET6 && irc_in_addr_unspec(&local->addr)) {
      DWORD on = 1;
      setsockopt(s, IPPROTO_IPV6, IPV6_V6ONLY, (const char*)&on, sizeof(on));
    }
    if (bind(s, (struct sockaddr*)&addr, size)) {
      win_set_errno_from_wsa();
      report_error(BIND_ERROR_MSG, port_name, errno);
      close(fd);
      return -1;
    }
  }
  return fd;
}

/** Accept a connection on a socket.
 * @param[in] fd Listening file descriptor.
 * @param[out] peer Peer address of connection.
 * @return File descriptor for accepted connection.
 */
int os_accept(int fd, struct irc_sockaddr* peer)
{
  struct sockaddr_native addr;
  int addrlen = sizeof(addr);
  SOCKET ns;
  int new_fd;
  SOCKET s = win_sock_get(fd);

  memset(peer, 0, sizeof(*peer));
  if (s == INVALID_SOCKET) {
    errno = EBADF;
    return -1;
  }
  ns = accept(s, (struct sockaddr*)&addr, &addrlen);
  if (ns == INVALID_SOCKET) {
    win_set_errno_from_wsa();
    return -1;
  }
  new_fd = win_sock_register(ns);
  if (new_fd < 0) {
    closesocket(ns);
    errno = EMFILE;
    return -1;
  }
  sockaddr_to_irc(&addr, peer);
  return new_fd;
}

/** Start a non-blocking connection.
 * @param[in] fd Disconnected file descriptor.
 * @param[in] sin Target address for connection.
 * @return IOResult code indicating status.
 */
IOResult os_connect_nonb(int fd, const struct irc_sockaddr* sin)
{
  struct sockaddr_native addr;
  int size;
  SOCK_OR_FAIL(s, fd, IO_FAILURE);

  size = sockaddr_from_irc(&addr, sin, fd, 0);
  if (0 == connect(s, (struct sockaddr*) &addr, size))
    return IO_SUCCESS;
  win_set_errno_from_wsa();
  if (errno == EINPROGRESS || errno == EWOULDBLOCK)
    return IO_BLOCKED;
  return IO_FAILURE;
}

/** Get local address of a socket.
 * @param[in] fd File descriptor to operate on.
 * @param[out] sin_out Receives local socket address.
 * @return Non-zero on success; zero on error.
 */
int os_get_sockname(int fd, struct irc_sockaddr* sin_out)
{
  struct sockaddr_native addr;
  int len = sizeof(addr);
  SOCK_OR_FAIL(s, fd, 0);

  assert(0 != sin_out);
  if (getsockname(s, (struct sockaddr*) &addr, &len))
    return 0;
  sockaddr_to_irc(&addr, sin_out);
  return 1;
}

/** Get remote address of a socket.
 * @param[in] fd File descriptor to operate on.
 * @param[out] sin_out Receives remote socket address.
 * @return Non-zero on success; zero on error.
 */
int os_get_peername(int fd, struct irc_sockaddr* sin_out)
{
  struct sockaddr_native addr;
  int len = sizeof(addr);
  SOCK_OR_FAIL(s, fd, 0);

  assert(0 != sin_out);
  if (getpeername(s, (struct sockaddr*) &addr, &len))
    return 0;
  sockaddr_to_irc(&addr, sin_out);
  return 1;
}

/** Start listening on a socket.
 * @param[in] fd Disconnected file descriptor.
 * @param[in] backlog Maximum number of un-accept()ed connections to keep.
 * @return Non-zero on success; zero on error.
 */
int os_set_listen(int fd, int backlog)
{
  SOCK_OR_FAIL(s, fd, 0);

  if (listen(s, backlog) != 0) {
    win_set_errno_from_wsa();
    return 0;
  }
  return 1;
}

/** Allocate a connected pair of local sockets.
 * Winsock has no socketpair(), so a TCP connection over the loopback
 * interface stands in for it.  The accepted peer is verified against the
 * connecting socket so that no other local process can take its place.
 * @param[out] sv Array of two file descriptors.
 * @return Zero on success; non-zero number on error.
 */
int os_socketpair(int sv[2])
{
  SOCKET lst = INVALID_SOCKET, a = INVALID_SOCKET, b = INVALID_SOCKET;
  struct sockaddr_in addr, a_local, b_peer;
  int len, nodelay = 1, err = 0;

  if (!win_net_startup())
    return ENETDOWN;

  lst = WSASocketW(AF_INET, SOCK_STREAM, 0, NULL, 0,
                   WSA_FLAG_OVERLAPPED | WSA_FLAG_NO_HANDLE_INHERIT);
  a = WSASocketW(AF_INET, SOCK_STREAM, 0, NULL, 0,
                 WSA_FLAG_OVERLAPPED | WSA_FLAG_NO_HANDLE_INHERIT);
  if (lst == INVALID_SOCKET || a == INVALID_SOCKET)
    goto fail;

  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  addr.sin_port = 0;
  len = sizeof(addr);
  if (bind(lst, (struct sockaddr*)&addr, sizeof(addr)) != 0 ||
      listen(lst, 1) != 0 ||
      getsockname(lst, (struct sockaddr*)&addr, &len) != 0 ||
      connect(a, (struct sockaddr*)&addr, sizeof(addr)) != 0)
    goto fail;

  b = accept(lst, NULL, NULL);
  if (b == INVALID_SOCKET)
    goto fail;

  len = sizeof(a_local);
  if (getsockname(a, (struct sockaddr*)&a_local, &len) != 0)
    goto fail;
  len = sizeof(b_peer);
  if (getpeername(b, (struct sockaddr*)&b_peer, &len) != 0 ||
      a_local.sin_port != b_peer.sin_port ||
      a_local.sin_addr.s_addr != b_peer.sin_addr.s_addr) {
    WSASetLastError(WSAECONNABORTED);
    goto fail;
  }

  closesocket(lst);
  setsockopt(a, IPPROTO_TCP, TCP_NODELAY, (const char*)&nodelay, sizeof(nodelay));
  setsockopt(b, IPPROTO_TCP, TCP_NODELAY, (const char*)&nodelay, sizeof(nodelay));
  sv[0] = win_sock_register(a);
  sv[1] = win_sock_register(b);
  if (sv[0] < 0 || sv[1] < 0) {
    if (sv[0] >= 0) close(sv[0]); else closesocket(a);
    if (sv[1] >= 0) close(sv[1]); else closesocket(b);
    return EMFILE;
  }
  return 0;

fail:
  err = win_wsa_to_errno(WSAGetLastError());
  if (lst != INVALID_SOCKET) closesocket(lst);
  if (a != INVALID_SOCKET) closesocket(a);
  if (b != INVALID_SOCKET) closesocket(b);
  return err ? err : EIO;
}
