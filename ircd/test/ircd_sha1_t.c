#include "ircd_sha1.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void check_digest(size_t length, const char *expected)
{
  unsigned char data[65];
  unsigned char digest[SHA1_DIGEST_LENGTH];
  char hex[SHA1_DIGEST_LENGTH * 2 + 1];
  SHA1_CTX ctx;
  size_t i;

  memset(data, 'a', sizeof(data));
  SHA1Init(&ctx);
  SHA1Update(&ctx, data, length);
  SHA1Final(digest, &ctx);
  for (i = 0; i < sizeof(digest); ++i)
    sprintf(hex + i * 2, "%02x", digest[i]);
  assert(strcmp(hex, expected) == 0);

  SHA1Init(&ctx);
  for (i = 0; i < length; ++i)
    SHA1Update(&ctx, data + i, 1);
  SHA1Final(digest, &ctx);
  for (i = 0; i < sizeof(digest); ++i)
    sprintf(hex + i * 2, "%02x", digest[i]);
  assert(strcmp(hex, expected) == 0);
}

int main(void)
{
  check_digest(0, "da39a3ee5e6b4b0d3255bfef95601890afd80709");
  check_digest(3, "7e240de74fb1ed08fa08d38063f6a6a91462a815");
  check_digest(55, "c1c8bbdc22796e28c0e15163d20899b65621d65a");
  check_digest(56, "c2db330f6083854c99d4b5bfb6e8f29f201be699");
  check_digest(63, "03f09f5b158a7a8cdad920bddc29b81c18a551f5");
  check_digest(64, "0098ba824b5c16427bd7a1122a5a442a25ec644d");
  check_digest(65, "11655326c708d70319be2610e8a57d9a5b959d3b");
  return 0;
}
