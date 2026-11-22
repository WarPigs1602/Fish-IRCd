/*
 * IRC - Internet Relay Chat, ircd/engine_wsapoll.c
 * Based on engine_poll.c, Copyright (C) 2001 Kevin L. Mitchell <klmitch@mit.edu>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 1, or (at your option)
 * any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */
/** @file
 * @brief Winsock WSAPoll() event engine.
 *
 * Socket descriptors known to the server are table indices (see
 * win32_compat.c); they are translated to SOCKET handles for every poll.
 * The poll array is rebuilt from the registered sockets on each pass so
 * that no unused slots are ever handed to WSAPoll().
 */
#include "config.h"

#include "ircd_events.h"

#include "ircd.h"
#include "ircd_alloc.h"
#include "ircd_log.h"
#include "s_debug.h"

#include <errno.h>
#include <time.h>

#define POLL_ERROR_THRESHOLD	20	/**< after 20 poll errors, restart */
#define ERROR_EXPIRE_TIME	3600	/**< expire errors after an hour */

#define POLLREADFLAGS  (POLLRDNORM)
#define POLLWRITEFLAGS (POLLWRNORM)

/** Array of active Socket structures. */
static struct Socket** sockList;
/** Interest events (SOCK_EVENT_*) of each slot's socket. */
static unsigned int* sockEvents;
/** Scratch pollfd array handed to WSAPoll(). */
static WSAPOLLFD* pollfdList;
/** Slot index each scratch pollfd entry belongs to. */
static unsigned int* pollIndex;
/** Socket each scratch pollfd entry belongs to when it was built. */
static struct Socket** pollSock;
/** Number of slots in use (highest used slot plus one). */
static unsigned int poll_count;
/** Maximum number of sockets supported. */
static unsigned int poll_max;

/** Number of recent errors from poll(). */
static int errors = 0;
/** Periodic timer to forget errors. */
static struct Timer clear_error;

/** Decrement the error count (once per hour).
 * @param[in] ev Expired timer event (ignored).
 */
static void
error_clear(struct Event* ev)
{
  if (!--errors) /* remove timer when error count reaches 0 */
    timer_del(ev_timer(ev));
}

/** Initialize the WSAPoll() engine.
 * @param[in] max_sockets Maximum number of sockets to support.
 * @return Non-zero on success, or zero on failure.
 */
static int
engine_init(int max_sockets)
{
  int i;

  if (!win_net_startup())
    return 0;

  sockList = (struct Socket**) MyMalloc(sizeof(struct Socket*) * max_sockets);
  sockEvents = (unsigned int*) MyMalloc(sizeof(unsigned int) * max_sockets);
  pollfdList = (WSAPOLLFD*) MyMalloc(sizeof(WSAPOLLFD) * max_sockets);
  pollIndex = (unsigned int*) MyMalloc(sizeof(unsigned int) * max_sockets);
  pollSock = (struct Socket**) MyMalloc(sizeof(struct Socket*) * max_sockets);

  for (i = 0; i < max_sockets; i++) {
    sockList[i] = 0;
    sockEvents[i] = 0;
  }

  poll_count = 0;
  poll_max = max_sockets;

  return 1;
}

/** Figure out what events go with a given state.
 * @param[in] state %Socket state to consider.
 * @param[in] events User-specified preferred event set.
 * @return Actual set of preferred events.
 */
static unsigned int
state_to_events(enum SocketState state, unsigned int events)
{
  switch (state) {
  case SS_CONNECTING: /* connecting socket */
    return SOCK_EVENT_WRITABLE;

  case SS_LISTENING: /* listening socket */
  case SS_NOTSOCK: /* our signal socket */
    return SOCK_EVENT_READABLE;

  case SS_CONNECTED: case SS_DATAGRAM: case SS_CONNECTDG:
    return events; /* ordinary socket */
  }

  /*NOTREACHED*/
  return 0;
}

/** Add a socket to the event engine.
 * @param[in] sock Socket to add to engine.
 * @return Non-zero on success, or zero on error.
 */
static int
engine_add(struct Socket* sock)
{
  unsigned int i;

  assert(0 != sock);

  for (i = 0; i < poll_count && sockList[i]; i++) /* Find an empty slot */
    ;

  if (i >= poll_count) { /* ok, need to allocate another off the list */
    if (poll_count >= poll_max) { /* bounds-check... */
      log_write(LS_SYSTEM, L_ERROR, 0,
		"Attempt to add socket %d (> %d) to event engine", sock->s_fd,
		poll_max);
      return 0;
    }

    i = poll_count++;
  }

  s_ed_int(sock) = i; /* set engine data */
  sockList[i] = sock; /* enter socket into data structures */
  sockEvents[i] = state_to_events(s_state(sock), s_events(sock));

  Debug((DEBUG_ENGINE, "wsapoll: Adding socket %d to engine on %d [%p], state %s",
	 s_fd(sock), s_ed_int(sock), sock, state_to_name(s_state(sock))));

  return 1; /* success */
}

/** Handle state transition for a socket.
 * @param[in] sock Socket changing state.
 * @param[in] new_state New state for socket.
 */
static void
engine_state(struct Socket* sock, enum SocketState new_state)
{
  assert(0 != sock);
  assert(sock == sockList[s_ed_int(sock)]);

  Debug((DEBUG_ENGINE, "wsapoll: Changing state for socket %p to %s", sock,
	 state_to_name(new_state)));

  sockEvents[s_ed_int(sock)] = state_to_events(new_state, s_events(sock));
}

/** Handle change to preferred socket events.
 * @param[in] sock Socket getting new interest list.
 * @param[in] new_events New set of interesting events for socket.
 */
static void
engine_events(struct Socket* sock, unsigned int new_events)
{
  assert(0 != sock);
  assert(sock == sockList[s_ed_int(sock)]);

  Debug((DEBUG_ENGINE, "wsapoll: Changing event mask for socket %p to [%s]", sock,
	 sock_flags(new_events)));

  sockEvents[s_ed_int(sock)] = state_to_events(s_state(sock), new_events);
}

/** Remove a socket from the event engine.
 * @param[in] sock Socket being destroyed.
 */
static void
engine_delete(struct Socket* sock)
{
  assert(0 != sock);
  assert(sock == sockList[s_ed_int(sock)]);

  Debug((DEBUG_ENGINE, "wsapoll: Deleting socket %d (%d) [%p], state %s",
	 s_fd(sock), s_ed_int(sock), sock, state_to_name(s_state(sock))));

  sockList[s_ed_int(sock)] = 0;
  sockEvents[s_ed_int(sock)] = 0;

  while (poll_count > 0 && sockList[poll_count - 1] == 0)
    poll_count--;
}

/** Build the WSAPoll() array from the registered sockets.
 * @return Number of entries in the array.
 */
static unsigned int
build_pollfds(void)
{
  unsigned int i, n = 0;
  SOCKET s;

  for (i = 0; i < poll_count; i++) {
    if (!sockList[i])
      continue;
    s = win_sock_get(s_fd(sockList[i]));
    if (s == INVALID_SOCKET)
      continue; /* closed behind our back; the owner will notice */

    pollfdList[n].fd = s;
    pollfdList[n].events = 0;
    pollfdList[n].revents = 0;
    if (sockEvents[i] & SOCK_EVENT_READABLE)
      pollfdList[n].events |= POLLREADFLAGS;
    if (sockEvents[i] & SOCK_EVENT_WRITABLE)
      pollfdList[n].events |= POLLWRITEFLAGS;
    pollIndex[n] = i;
    pollSock[n] = sockList[i];
    n++;
  }
  return n;
}

/** Run engine event loop.
 * @param[in] gen Lists of generators of various types.
 */
static void
engine_loop(struct Generators* gen)
{
  int wait;
  int nfds;
  unsigned int n, k;
  int errcode;
  int codesize;
  struct Socket *sock;
  SHORT revents;

  while (running) {
    wait = timer_next(gen) ? (int)((timer_next(gen) - CurrentTime) * 1000) : -1;
    if (timer_next(gen) && wait < 0)
      wait = 0;

    n = build_pollfds();
    if (n == 0) {
      /* WSAPoll() rejects an empty set; just sleep until the next timer. */
      if (wait != 0)
	Sleep(wait < 0 ? 1000 : (DWORD)wait);
      nfds = 0;
    } else {
      nfds = WSAPoll(pollfdList, n, wait);
    }

    CurrentTime = time(0); /* set current time... */

    if (nfds < 0) {
      win_set_errno_from_wsa();
      if (errno != EINTR) {
	log_write(LS_SOCKET, L_ERROR, 0, "WSAPoll() error: %m");
	if (!errors++)
	  timer_add(timer_init(&clear_error), error_clear, 0, TT_PERIODIC,
		    ERROR_EXPIRE_TIME);
	else if (errors > POLL_ERROR_THRESHOLD) /* too many errors... */
	  server_restart("too many poll errors");
      }
      Sleep(10); /* avoid spinning on a persistent failure */
      continue;
    }

    for (k = 0; nfds && k < n; k++) {
      sock = pollSock[k];
      if (sockList[pollIndex[k]] != sock) /* removed by an earlier callback */
	continue;

      revents = pollfdList[k].revents;

      gen_ref_inc(sock); /* can't have it going away on us */

      if (s_state(sock) != SS_NOTSOCK) {
	errcode = 0; /* check for errors on socket */
	codesize = sizeof(errcode);
	if (getsockopt(pollfdList[k].fd, SOL_SOCKET, SO_ERROR, (char*)&errcode,
		       &codesize) != 0)
	  errcode = WSAGetLastError();
	errcode = win_wsa_to_errno(errcode);

	if (errcode) { /* an error occurred; generate an event */
	  Debug((DEBUG_ENGINE, "wsapoll: Error %d on fd %d (index %u), socket %p",
		 errcode, s_fd(sock), pollIndex[k], sock));
	  event_generate(ET_ERROR, sock, errcode);
	  gen_ref_dec(sock); /* careful not to leak ref counts */
	  nfds--;
	  continue;
	}
      }

      if (revents & POLLNVAL) { /* handle no longer valid */
	event_generate(ET_ERROR, sock, EBADF);
	gen_ref_dec(sock);
	nfds--;
	continue;
      }

      /* Winsock reports a peer's FIN as POLLHUP; let any pending data be read
       * first and detect the end of the stream through recv() below. */
      if ((revents & POLLHUP) && !(revents & POLLREADFLAGS)) {
	Debug((DEBUG_ENGINE, "wsapoll: EOF from client (POLLHUP)"));
	event_generate(ET_EOF, sock, 0);
	gen_ref_dec(sock);
	nfds--;
	continue;
      }

      switch (s_state(sock)) {
      case SS_CONNECTING:
	if (revents & POLLWRITEFLAGS) { /* connect completed */
	  Debug((DEBUG_ENGINE, "wsapoll: Connection completed"));
	  event_generate(ET_CONNECT, sock, 0);
	  nfds--;
	}
	break;

      case SS_LISTENING:
	if (revents & POLLREADFLAGS) { /* ready for accept */
	  Debug((DEBUG_ENGINE, "wsapoll: Ready for accept"));
	  event_generate(ET_ACCEPT, sock, 0);
	  nfds--;
	}
	break;

      case SS_NOTSOCK:
	if (revents & POLLREADFLAGS) { /* data on socket */
	  Debug((DEBUG_ENGINE, "wsapoll: signal socket readable"));
	  event_generate(ET_READ, sock, 0);
	  nfds--;
	}
	break;

      case SS_CONNECTED:
	if (revents & POLLREADFLAGS) { /* data on socket */
	  char c;

	  switch (recv(pollfdList[k].fd, &c, 1, MSG_PEEK)) { /* check EOF */
	  case SOCKET_ERROR: /* error occurred?!? */
	    errcode = win_wsa_to_errno(WSAGetLastError());
	    if (errcode == EWOULDBLOCK) {
	      Debug((DEBUG_ENGINE, "wsapoll: Resource temporarily unavailable?"));
	      gen_ref_dec(sock);
	      continue;
	    }
	    Debug((DEBUG_ENGINE, "wsapoll: Uncaught error!"));
	    event_generate(ET_ERROR, sock, errcode);
	    break;

	  case 0: /* EOF from client */
	    Debug((DEBUG_ENGINE, "wsapoll: EOF from client"));
	    event_generate(ET_EOF, sock, 0);
	    break;

	  default: /* some data can be read */
	    Debug((DEBUG_ENGINE, "wsapoll: Data to be read"));
	    event_generate(ET_READ, sock, 0);
	    break;
	  }
	}
	if (revents & POLLWRITEFLAGS) { /* socket writable */
	  Debug((DEBUG_ENGINE, "wsapoll: Data can be written"));
	  event_generate(ET_WRITE, sock, 0);
	}
	if (revents & (POLLREADFLAGS | POLLWRITEFLAGS))
	  nfds--;
	break;

      case SS_DATAGRAM: case SS_CONNECTDG:
	if (revents & POLLREADFLAGS) { /* socket readable */
	  Debug((DEBUG_ENGINE, "wsapoll: Datagram to be read"));
	  event_generate(ET_READ, sock, 0);
	}
	if (revents & POLLWRITEFLAGS) { /* socket writable */
	  Debug((DEBUG_ENGINE, "wsapoll: Datagram can be written"));
	  event_generate(ET_WRITE, sock, 0);
	}
	if (revents & (POLLREADFLAGS | POLLWRITEFLAGS))
	  nfds--;
	break;
      }

      gen_ref_dec(sock); /* we're done with it */
    }

    timer_run(); /* execute any pending timers */
  }
}

/** Descriptor for WSAPoll() event engine. */
struct Engine engine_wsapoll = {
  "WSAPoll()",		/* Engine name */
  engine_init,		/* Engine initialization function */
  0,			/* Engine signal registration function */
  engine_add,		/* Engine socket registration function */
  engine_state,		/* Engine socket state change function */
  engine_events,	/* Engine socket events mask function */
  engine_delete,	/* Engine socket deletion function */
  engine_loop		/* Core engine event loop */
};
