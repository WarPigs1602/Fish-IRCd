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

int main(void)
{
  win_compat_init();
  test_regex();
  test_errno();
  test_fd_table();
  test_spawn();
  if (failures)
    printf("%d check(s) failed\n", failures);
  else
    printf("compat tests passed\n");
  return failures ? 1 : 0;
}
