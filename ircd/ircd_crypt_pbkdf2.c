/*
 * PBKDF2-HMAC password mechanisms for operator authentication.
 * Distributed under the same GNU General Public License as Fish-IRCd.
 */
#include "config.h"
#include "ircd_crypt.h"
#include "ircd_crypt_pbkdf2.h"
#include "ircd_log.h"

#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SALT_BYTES 16
#define SHA256_ROUNDS 600000
#define SHA512_ROUNDS 210000
#define MIN_ROUNDS 10000
#define MAX_ROUNDS 1000000

static const char hex[] = "0123456789abcdef";

static void encode_hex(const unsigned char *in, size_t len, char *out)
{
  size_t i;
  for (i = 0; i < len; ++i) {
    out[2 * i] = hex[in[i] >> 4];
    out[2 * i + 1] = hex[in[i] & 15];
  }
  out[2 * len] = '\0';
}

static int decode_hex(const char *in, size_t len, unsigned char *out)
{
  size_t i;
  for (i = 0; i < len; ++i) {
    const char *a = strchr(hex, in[2 * i]);
    const char *b = strchr(hex, in[2 * i + 1]);
    if (!in[2 * i] || !in[2 * i + 1] || !a || !b)
      return 0;
    out[i] = (unsigned char)(((a - hex) << 4) | (b - hex));
  }
  return 1;
}

int ircd_pbkdf2_make_salt(const char *mechanism, char *salt, size_t size)
{
  unsigned char bytes[SALT_BYTES];
  char encoded[2 * SALT_BYTES + 1];
  int rounds;
  int written;

  if (!strcmp(mechanism, "sha256"))
    rounds = SHA256_ROUNDS;
  else if (!strcmp(mechanism, "sha512"))
    rounds = SHA512_ROUNDS;
  else
    return 0;

  if (RAND_bytes(bytes, sizeof(bytes)) != 1)
    return 0;
  encode_hex(bytes, sizeof(bytes), encoded);
  written = snprintf(salt, size, "%d$%s", rounds, encoded);
  return written >= 0 && (size_t)written < size;
}

static const char *pbkdf2(const char *key, const char *setting,
                          const EVP_MD *md, size_t digest_len)
{
  static char result[256];
  unsigned char salt[SALT_BYTES], digest[EVP_MAX_MD_SIZE], supplied[EVP_MAX_MD_SIZE];
  char encoded[2 * EVP_MAX_MD_SIZE + 1];
  const char *salt_text;
  char *end;
  unsigned long rounds;
  size_t setting_len, key_len;

  if (setting[0] < '1' || setting[0] > '9')
    return NULL;
  rounds = strtoul(setting, &end, 10);
  if (*end != '$' || rounds < MIN_ROUNDS || rounds > MAX_ROUNDS)
    return NULL;
  salt_text = end + 1;
  setting_len = strlen(salt_text);
  if ((setting_len != 2 * SALT_BYTES &&
       setting_len != 2 * SALT_BYTES + 1 + 2 * digest_len) ||
      !decode_hex(salt_text, SALT_BYTES, salt))
    return NULL;
  if (setting_len != 2 * SALT_BYTES &&
      (salt_text[2 * SALT_BYTES] != '$' ||
       !decode_hex(salt_text + 2 * SALT_BYTES + 1, digest_len, supplied)))
    return NULL;

  key_len = strlen(key);
  if (key_len > INT_MAX)
    return NULL;
  if (PKCS5_PBKDF2_HMAC(key, (int)key_len, salt, sizeof(salt),
                        (int)rounds, md, (int)digest_len, digest) != 1) {
    log_write(LS_OPER, L_ERROR, 0, "PBKDF2 password derivation failed");
    return NULL;
  }
  encode_hex(digest, digest_len, encoded);
  OPENSSL_cleanse(digest, sizeof(digest));
  {
    int written = snprintf(result, sizeof(result), "%lu$%.*s$%s", rounds,
                           2 * SALT_BYTES, salt_text, encoded);
    if (written < 0 || (size_t)written >= sizeof(result))
      return NULL;
  }
  return result;
}

static const char *pbkdf2_sha256(const char *key, const char *setting)
{
  return pbkdf2(key, setting, EVP_sha256(), 32);
}

static const char *pbkdf2_sha512(const char *key, const char *setting)
{
  return pbkdf2(key, setting, EVP_sha512(), 64);
}

void ircd_register_crypt_pbkdf2(void)
{
  static crypt_mech_t sha256 = {
    "sha256", "crypt_pbkdf2_sha256", "PBKDF2-HMAC-SHA-256 password hash.",
    pbkdf2_sha256, "$PBKDF2-SHA256$", 15
  };
  static crypt_mech_t sha512 = {
    "sha512", "crypt_pbkdf2_sha512", "PBKDF2-HMAC-SHA-512 password hash.",
    pbkdf2_sha512, "$PBKDF2-SHA512$", 15
  };
  ircd_crypt_register_mech(&sha256);
  ircd_crypt_register_mech(&sha512);
}
