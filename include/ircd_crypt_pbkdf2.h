#ifndef INCLUDED_ircd_crypt_pbkdf2_h
#define INCLUDED_ircd_crypt_pbkdf2_h

#include <stddef.h>

void ircd_register_crypt_pbkdf2(void);
int ircd_pbkdf2_make_salt(const char *mechanism, char *salt, size_t size);

#endif
