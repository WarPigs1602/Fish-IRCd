/*
 * Minimal POSIX extended regular expression engine for the Windows build.
 *
 * Windows has no <regex.h>; the S-line code only needs regcomp() with
 * REG_EXTENDED, regexec() with sub-match offsets and regfree().  This is a
 * small backtracking implementation of that subset (plus the common GNU
 * escapes \w \W \s \S \d \D \b \B \< \>).
 *
 * Differences from a full POSIX implementation:
 *  - matching is leftmost-first (Perl style), not leftmost-longest;
 *  - back-references are not supported;
 *  - the amount of backtracking is bounded; a pattern that exceeds the bound
 *    simply fails to match, so a pathological pattern cannot hang the server.
 */
#ifndef FISH_WIN32_REGEX_H
#define FISH_WIN32_REGEX_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int regoff_t;

typedef struct {
  void  *re_prog;   /**< Compiled program (private). */
  size_t re_nsub;   /**< Number of parenthesised sub-expressions. */
} regex_t;

typedef struct {
  regoff_t rm_so;
  regoff_t rm_eo;
} regmatch_t;

/* regcomp() flags */
#define REG_EXTENDED 0x01
#define REG_ICASE    0x02
#define REG_NOSUB    0x04
#define REG_NEWLINE  0x08

/* regexec() flags */
#define REG_NOTBOL   0x01
#define REG_NOTEOL   0x02

/* error codes */
#define REG_NOERROR  0
#define REG_NOMATCH  1
#define REG_BADPAT   2
#define REG_ECOLLATE 3
#define REG_ECTYPE   4
#define REG_EESCAPE  5
#define REG_ESUBREG  6
#define REG_EBRACK   7
#define REG_EPAREN   8
#define REG_EBRACE   9
#define REG_BADBR    10
#define REG_ERANGE   11
#define REG_ESPACE   12
#define REG_BADRPT   13

int    regcomp(regex_t *preg, const char *pattern, int cflags);
int    regexec(const regex_t *preg, const char *string, size_t nmatch,
               regmatch_t pmatch[], int eflags);
size_t regerror(int errcode, const regex_t *preg, char *errbuf, size_t errbuf_size);
void   regfree(regex_t *preg);

#ifdef __cplusplus
}
#endif

#endif /* FISH_WIN32_REGEX_H */
