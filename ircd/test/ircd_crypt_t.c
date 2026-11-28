#include "ircd_alloc.h"
#include "ircd_crypt.h"

#include <assert.h>
#include <string.h>

static void check_password(const char *password, const char *stored, int matches)
{
  char *result = ircd_crypt(password, stored);
  assert((result && strcmp(result, stored) == 0) == matches);
  if (result)
    MyFree(result);
}

int main(int argc, char **argv)
{
  const char *sha256 = "$PBKDF2-SHA256$10000$000102030405060708090a0b0c0d0e0f$"
    "eb6c81535592203c092b158f8d3909672362a6f5dbd00d9828044cbaa8b252e9";
  const char *sha512 = "$PBKDF2-SHA512$10000$000102030405060708090a0b0c0d0e0f$"
    "5e5984ca905a5524238b359871c12dc2203693181c65804017e8c5ffc00735f3d"
    "15df4aae5e04364f297372d8b429905b8c345e3a148008ab942145e0f8c55bb";

  ircd_crypt_init();
  check_password("password", sha256, 1);
  check_password("wrong", sha256, 0);
  check_password("password", sha512, 1);
  check_password("wrong", sha512, 0);
  check_password("password", "$PBKDF2-SHA256$0$000102030405060708090a0b0c0d0e0f$x", 0);
  check_password("password", "$PBKDF2-SHA512$1000001$000102030405060708090a0b0c0d0e0f$x", 0);
  check_password("password", "$PBKDF2-SHA256$10000$invalid", 0);
  check_password("password", "$PBKDF2-SHA256$10000$000102030405060708090a0b0c0d0e0g", 0);
  check_password("password", "$SMD5$ab$oKsM6dtDD2L1bKowOBX.7.", 1);
  check_password("wrong", "$SMD5$ab$oKsM6dtDD2L1bKowOBX.7.", 0);
  check_password("password", "$PLAIN$password", 1);
  check_password("wrong", "$PLAIN$password", 0);
#ifdef _WIN32
  check_password("password", "$CRYPT$abJnggxhB/yWI", 1);
  check_password("wrong", "$CRYPT$abJnggxhB/yWI", 0);
  check_password("password", "abJnggxhB/yWI", 1);
  check_password("password", "$CRYPT$!!JnggxhB/yWI", 0);
#endif
  if (argc > 1) {
    check_password("password", argv[1], 1);
    check_password("wrong", argv[1], 0);
  }
  return 0;
}
