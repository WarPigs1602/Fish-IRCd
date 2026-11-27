/* Tests for the Windows compatibility layer (regex engine, errno mapping,
 * process spawning). */
#include "regex.h"
#include "win32_compat.h"

#include <stdio.h>
#include <string.h>

static int failures;

#define CHECK(cond) \
  do { if (!(cond)) { printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

/* Returns 1 if \a re matches \a text; captures are copied into \a caps. */
static int rx(const char *re, const char *text, char caps[4][32])
{
  regex_t r;
  regmatch_t m[4];
  int i, ok;

  if (regcomp(&r, re, REG_EXTENDED) != 0)
    return -1;
  ok = regexec(&r, text, 4, m, 0) == 0;
  if (ok && caps) {
    for (i = 0; i < 4; i++) {
      caps[i][0] = '\0';
      if (m[i].rm_so != -1) {
        int n = m[i].rm_eo - m[i].rm_so;
        if (n > 31) n = 31;
        memcpy(caps[i], text + m[i].rm_so, n);
        caps[i][n] = '\0';
      }
    }
  }
  regfree(&r);
  return ok;
}

static void test_regex(void)
{
  char c[4][32];
  regex_t r;

  CHECK(rx("abc", "xxabcxx", NULL) == 1);
  CHECK(rx("^abc$", "xabc", NULL) == 0);
  CHECK(rx("^a.c$", "abc", NULL) == 1);
  CHECK(rx("a+b*", "caaab", c) == 1 && strcmp(c[0], "aaab") == 0);
  CHECK(rx("colou?r", "color", NULL) == 1);
  CHECK(rx("(foo|bar)baz", "xbarbaz", c) == 1 && strcmp(c[1], "bar") == 0);
  CHECK(rx("a{2,3}", "a", NULL) == 0);
  CHECK(rx("a{2,3}", "aaaa", c) == 1 && strcmp(c[0], "aaa") == 0);
  CHECK(rx("[0-9]+\\.[0-9]+", "v 12.34!", c) == 1 && strcmp(c[0], "12.34") == 0);
  CHECK(rx("[^a-c]x", "bx dx", c) == 1 && strcmp(c[0], "dx") == 0);
  CHECK(rx("[[:alpha:]]+", "123abc456", c) == 1 && strcmp(c[0], "abc") == 0);
  CHECK(rx("(a)(b)?c", "ac", c) == 1 && strcmp(c[1], "a") == 0 && c[2][0] == '\0');
  CHECK(rx("\\bfoo\\b", "a foo b", NULL) == 1);
  CHECK(rx("\\bfoo\\b", "afoob", NULL) == 0);
  CHECK(rx("\\d+", "ab 42", c) == 1 && strcmp(c[0], "42") == 0);
  CHECK(rx("(", "x", NULL) == -1);
  CHECK(rx("a**", "x", NULL) >= -1);
  CHECK(rx("[a", "x", NULL) == -1);
  CHECK(rx("a{3,2}", "x", NULL) == -1);

  /* A pathological pattern must terminate (and simply not match). */
  CHECK(rx("(a*)*b", "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaac", NULL) == 0);

  CHECK(regcomp(&r, "ABC", REG_EXTENDED | REG_ICASE) == 0);
  CHECK(regexec(&r, "xabcx", 0, NULL, 0) == 0);
  regfree(&r);
}

static void test_errno(void)
{
  CHECK(win_wsa_to_errno(WSAEWOULDBLOCK) == EWOULDBLOCK);
  CHECK(EWOULDBLOCK == EAGAIN);
  CHECK(win_wsa_to_errno(WSAECONNREFUSED) == ECONNREFUSED);
  CHECK(win_wsa_to_errno(WSAECONNRESET) == ECONNRESET);
  CHECK(strcmp(strerror(ECONNREFUSED), "Connection refused") == 0);
}

static void test_fd_table(void)
{
  SOCKET s;
  int fd;

  CHECK(win_net_startup());
  s = socket(AF_INET, SOCK_STREAM, 0);
  CHECK(s != INVALID_SOCKET);
  fd = win_sock_register(s);
  CHECK(fd >= FISH_SOCK_FD_BASE);
  CHECK(win_sock_get(fd) == s);
  CHECK(close(fd) == 0);
  CHECK(win_sock_get(fd) == INVALID_SOCKET);
}

static void test_spawn(void)
{
  char *argv[] = { "cmd.exe", "/c", "exit 7", NULL };
  pid_t pid = win_spawn("cmd.exe", argv, -1, -1, -1);
  int status = -1, i;
  pid_t got = 0;

  CHECK(pid > 0);
  for (i = 0; i < 100 && got == 0; i++) {
    Sleep(50);
    got = waitpid(-1, &status, WNOHANG);
  }
  CHECK(got == pid && status == 7);
}

static void test_spawn_server(void)
{
  char exe[MAX_PATH], dir[MAX_PATH], marker[MAX_PATH] = "", result[16] = "";
  char *argv[] = { "nonexistent-ircd.exe", "--spawn-check", marker,
                   "argument with spaces \\", dir, NULL };
  DWORD len;
  FILE *file;
  int i;

  len = GetModuleFileNameA(NULL, exe, sizeof(exe));
  CHECK(len > 0 && len < sizeof(exe));
  if (!len || len >= sizeof(exe))
    return;
  len = GetTempPathA(sizeof(dir), dir);
  CHECK(len > 0 && len < sizeof(dir));
  if (!len || len >= sizeof(dir))
    return;
  if (len > 3 && (dir[len - 1] == '\\' || dir[len - 1] == '/'))
    dir[len - 1] = '\0';
  CHECK(GetTempFileNameA(dir, "fis", 0, marker) != 0);
  if (marker[0] == '\0')
    return;
  CHECK(win_spawn_server(exe, argv, dir, 1));
  for (i = 0; i < 100; i++) {
    file = fopen(marker, "r");
    if (file) {
      if (fgets(result, sizeof(result), file)) {
        fclose(file);
        break;
      }
      fclose(file);
    }
    Sleep(50);
  }
  CHECK(strcmp(result, "ok") == 0);
  for (i = 0; i < 100 && !DeleteFileA(marker); i++)
    Sleep(50);
  CHECK(i < 100);
}

static int socket_pair(int pair[2])
{
  SOCKET listener = INVALID_SOCKET, a = INVALID_SOCKET, b = INVALID_SOCKET;
  struct sockaddr_in addr;
  int len = sizeof(addr);
  DWORD timeout = 3000;

  pair[0] = pair[1] = -1;
  listener = WSASocketW(AF_INET, SOCK_STREAM, 0, NULL, 0,
                        WSA_FLAG_OVERLAPPED | WSA_FLAG_NO_HANDLE_INHERIT);
  if (listener == INVALID_SOCKET)
    goto fail;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  if (bind(listener, (struct sockaddr *)&addr, sizeof(addr)) != 0 ||
      listen(listener, 1) != 0 ||
      getsockname(listener, (struct sockaddr *)&addr, &len) != 0)
    goto fail;
  a = WSASocketW(AF_INET, SOCK_STREAM, 0, NULL, 0,
                 WSA_FLAG_OVERLAPPED | WSA_FLAG_NO_HANDLE_INHERIT);
  if (a == INVALID_SOCKET || connect(a, (struct sockaddr *)&addr, len) != 0)
    goto fail;
  b = accept(listener, NULL, NULL);
  if (b == INVALID_SOCKET ||
      setsockopt(a, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof(timeout)) != 0)
    goto fail;
  closesocket(listener);
  pair[0] = win_sock_register(a);
  pair[1] = win_sock_register(b);
  if (pair[0] >= 0 && pair[1] >= 0)
    return 1;
  if (pair[0] >= 0) close(pair[0]); else closesocket(a);
  if (pair[1] >= 0) close(pair[1]); else closesocket(b);
  pair[0] = pair[1] = -1;
  return 0;
fail:
  if (listener != INVALID_SOCKET) closesocket(listener);
  if (a != INVALID_SOCKET) closesocket(a);
  if (b != INVALID_SOCKET) closesocket(b);
  return 0;
}

static int read_exact(int fd, char *buf, int size)
{
  int count, total = 0;
  while (total < size) {
    count = read(fd, buf + total, size - total);
    if (count <= 0)
      return 0;
    total += count;
  }
  return 1;
}

static void test_spawn_redirect(void)
{
  char exe[MAX_PATH], buf[32] = "";
  char *argv[] = { exe, "--stdio-check", NULL };
  char *missing[] = { "fish-ircd-nonexistent-iauth.exe", NULL };
  int io[2], err[2], status = -1, i;
  pid_t pid, got = 0;
  DWORD flags_io = 0, flags_err = 0, after = 0, len = GetModuleFileNameA(NULL, exe, sizeof(exe));

  CHECK(len > 0 && len < sizeof(exe));
  if (!len || len >= sizeof(exe))
    return;
  CHECK(socket_pair(io));
  if (io[0] < 0)
    return;
  CHECK(socket_pair(err));
  if (err[0] < 0) {
    close(io[0]); close(io[1]);
    return;
  }
  CHECK(SetHandleInformation((HANDLE)win_sock_get(io[1]), HANDLE_FLAG_INHERIT, 0));
  CHECK(SetHandleInformation((HANDLE)win_sock_get(err[1]), HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT));
  CHECK(GetHandleInformation((HANDLE)win_sock_get(io[1]), &flags_io));
  CHECK(GetHandleInformation((HANDLE)win_sock_get(err[1]), &flags_err));
  CHECK(win_spawn(missing[0], missing, io[1], io[1], err[1]) == -1 && errno == ENOENT);
  CHECK(GetHandleInformation((HANDLE)win_sock_get(io[1]), &after) &&
        (after & HANDLE_FLAG_INHERIT) == (flags_io & HANDLE_FLAG_INHERIT));
  CHECK(GetHandleInformation((HANDLE)win_sock_get(err[1]), &after) &&
        (after & HANDLE_FLAG_INHERIT) == (flags_err & HANDLE_FLAG_INHERIT));
  pid = win_spawn(exe, argv, io[1], io[1], err[1]);
  CHECK(GetHandleInformation((HANDLE)win_sock_get(io[1]), &after) &&
        (after & HANDLE_FLAG_INHERIT) == (flags_io & HANDLE_FLAG_INHERIT));
  CHECK(GetHandleInformation((HANDLE)win_sock_get(err[1]), &after) &&
        (after & HANDLE_FLAG_INHERIT) == (flags_err & HANDLE_FLAG_INHERIT));
  close(io[1]);
  close(err[1]);
  CHECK(pid > 0);
  if (pid > 0) {
    CHECK(write(io[0], "hello\n", 6) == 6);
    CHECK(read_exact(io[0], buf, 3) && memcmp(buf, "ok\n", 3) == 0);
    CHECK(read_exact(err[0], buf, 4) && memcmp(buf, "err\n", 4) == 0);
    for (i = 0; i < 100 && got == 0; i++) {
      Sleep(50);
      got = waitpid(pid, &status, WNOHANG);
    }
    CHECK(got == pid && status == 0);
    if (got == 0)
      win_kill(pid, SIGTERM);
  }
  close(io[0]);
  close(err[0]);
}

static int iauth_stub(const char *marker)
{
  SOCKET in = (SOCKET)GetStdHandle(STD_INPUT_HANDLE);
  SOCKET out = (SOCKET)GetStdHandle(STD_OUTPUT_HANDLE);
  WSADATA wsa;
  FILE *file;
  char line[1024], ip[128], reply[256];
  int used = 0, id, port;

  if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    return 1;
  file = fopen(marker, "w");
  if (!file)
    return 1;
  if ((send)(out, "O R\n", 4, 0) != 4) {
    fclose(file);
    return 1;
  }
  while (used < (int)sizeof(line) - 1 && recv(in, line + used, 1, 0) == 1) {
    if (line[used++] != '\n')
      continue;
    line[used] = '\0';
    if (strncmp(line, "-1 M ", 5) == 0) {
      fputs("ready\n", file);
      fflush(file);
    }
    if (sscanf(line, "%d C %127s %d", &id, ip, &port) == 3) {
      int len = snprintf(reply, sizeof(reply), "D %d %s %d\n", id, ip, port);
      fputs("client\n", file);
      fflush(file);
      if (len < 0 || len >= (int)sizeof(reply) || (send)(out, reply, len, 0) != len) {
        fclose(file);
        return 1;
      }
    }
    used = 0;
  }
  return fclose(file) == 0 ? 0 : 1;
}

int main(int argc, char **argv)
{
  if (argc == 3 && strcmp(argv[1], "--iauth-stub") == 0)
    return iauth_stub(argv[2]);
  if (argc == 2 && strcmp(argv[1], "--stdio-check") == 0) {
    char input[32];
    SOCKET in = (SOCKET)GetStdHandle(STD_INPUT_HANDLE);
    SOCKET out = (SOCKET)GetStdHandle(STD_OUTPUT_HANDLE);
    SOCKET err = (SOCKET)GetStdHandle(STD_ERROR_HANDLE);
    WSADATA wsa;
    int total = 0, count;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
      return 1;
    while (total < 6) {
      count = recv(in, input + total, 6 - total, 0);
      if (count <= 0)
        return 1;
      total += count;
    }
    if (memcmp(input, "hello\n", 6) != 0)
      return 1;
    if ((send)(out, "ok\n", 3, 0) != 3 || (send)(err, "err\n", 4, 0) != 4)
      return 2;
    return 0;
  }
  if (argc == 5 && strcmp(argv[1], "--spawn-check") == 0) {
    char cwd[MAX_PATH];
    FILE *file = fopen(argv[2], "w");
    if (!file)
      return 1;
    if (GetCurrentDirectoryA(sizeof(cwd), cwd) > 0 &&
        _stricmp(cwd, argv[4]) == 0 &&
        strcmp(argv[3], "argument with spaces \\") == 0)
      fputs("ok", file);
    else
      fputs("bad", file);
    return fclose(file) == 0 ? 0 : 1;
  }
  win_compat_init();
  test_regex();
  test_errno();
  test_fd_table();
  test_spawn();
  test_spawn_server();
  test_spawn_redirect();
  if (failures)
    printf("%d check(s) failed\n", failures);
  else
    printf("compat tests passed\n");
  return failures ? 1 : 0;
}
