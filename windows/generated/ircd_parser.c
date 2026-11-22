/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 22 "ircd_parser.y"


#include "config.h"
#include "s_conf.h"
#include "class.h"
#include "client.h"
#include "crule.h"
#include "fileio.h"
#include "gline.h"
#include "hash.h"
#include "IPcheck.h"
#include "ircd.h"
#include "ircd_alloc.h"
#include "ircd_chattr.h"
#include "ircd_features.h"
#include "ircd_lexer.h"
#include "ircd_log.h"
#include "ircd_reply.h"
#include "ircd_snprintf.h"
#include "ircd_string.h"
#include "ircd_tls.h"
#include "list.h"
#include "listener.h"
#include "match.h"
#include "motd.h"
#include "numeric.h"
#include "numnicks.h"
#include "opercmds.h"
#include "parse.h"
#include "res.h"
#include "s_auth.h"
#include "s_bsd.h"
#include "s_conf.h"
#include "s_debug.h"
#include "s_misc.h"
#include "send.h"
#include "struct.h"
#include "sys.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX_STRINGS 80 /* Maximum number of feature params. */
#define USE_IPV4 (1 << 16)
#define USE_IPV6 (1 << 17)

  extern struct LocalConf   localConf;
  extern struct DenyConf*   denyConfList;
  extern struct CRuleConf*  cruleConfList;
  extern struct ServerConf* serverConfList;
  extern struct s_map*      GlobalServiceMapList;
  extern struct qline*      GlobalQuarantineList;
  extern struct wline*      GlobalWebircList;
  extern struct sline*      GlobalSList;

  int yylex(void);
  /* Now all the globals we need :/... */
  int tping, tconn, maxflood, maxlinks, sendq, port, invert, stringno, flags;
  char *name, *pass, *host, *ip, *username, *origin, *hub_limit;
  char *tls_certfile, *tls_ciphers, *tls_fingerprint, *tls_keyfile;
  char *tls_cacertfile, *tls_cacertdir;
  int tls_verifypeer, tls_systemca;
  struct SLink *hosts;
  char *stringlist[MAX_STRINGS];
  struct ListenerFlags listen_flags;
  struct ConnectionClass *c_class;
  struct DenyConf *dconf;
  struct ServerConf *sconf;
  struct s_map *smap;
  struct sline *spoof;
  struct Privs privs;
  struct Privs privs_dirty;

enum ConfigBlock
{
  BLOCK_ADMIN,
  BLOCK_CLASS,
  BLOCK_CLIENT,
  BLOCK_CONNECT,
  BLOCK_CRULE,
  BLOCK_FEATURES,
  BLOCK_GENERAL,
  BLOCK_IAUTH,
  BLOCK_INCLUDE,
  BLOCK_JUPE,
  BLOCK_KILL,
  BLOCK_MOTD,
  BLOCK_OPER,
  BLOCK_PORT,
  BLOCK_PSEUDO,
  BLOCK_QUARANTINE,
  BLOCK_UWORLD,
  BLOCK_WEBIRC,
  BLOCK_IPCHECK,
  BLOCK_SPOOFHOST,
  BLOCK_LAST_BLOCK
};

static void parse_error(char *pattern,...) {
  static char error_buffer[1024];
  va_list vl;
  va_start(vl,pattern);
  ircd_vsnprintf(NULL, error_buffer, sizeof(error_buffer), pattern, vl);
  va_end(vl);
  yyerror(error_buffer);
}

static int
permitted(enum ConfigBlock type)
{
  static const char *block_names[BLOCK_LAST_BLOCK+1] = {
    "Admin", "Class", "Client", "Connect", "CRule", "Features",
    "General", "IAuth", "Include", "Jupe", "Kill", "Motd", "Oper",
    "Port", "Pseudo", "Quarantine", "UWorld", "WebIRC", "IPCheck",
    "Spoofhost", NULL
  };

  if (lexer_allowed(type))
    return 1;
  parse_error("Block '%s' forbidden", block_names[type]);
  return 0;
}

static void free_slist(struct SLink **link) {
  struct SLink *next;
  while (*link != NULL) {
    next = (*link)->next;
    MyFree((*link)->value.cp);
    free_link(*link);
    *link = next;
  }
}


#line 207 "ircd_parser.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

/* Use api.header.include to #include this header
   instead of duplicating it here.  */
#ifndef YY_YY_IRCD_PARSER_H_INCLUDED
# define YY_YY_IRCD_PARSER_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    QSTRING = 258,                 /* QSTRING  */
    NUMBER = 259,                  /* NUMBER  */
    GENERAL = 260,                 /* GENERAL  */
    ADMIN = 261,                   /* ADMIN  */
    LOCATION = 262,                /* LOCATION  */
    CONTACT = 263,                 /* CONTACT  */
    CONNECT = 264,                 /* CONNECT  */
    CLASS = 265,                   /* CLASS  */
    PINGFREQ = 266,                /* PINGFREQ  */
    CONNECTFREQ = 267,             /* CONNECTFREQ  */
    MAXFLOOD = 268,                /* MAXFLOOD  */
    MAXLINKS = 269,                /* MAXLINKS  */
    MAXHOPS = 270,                 /* MAXHOPS  */
    SENDQ = 271,                   /* SENDQ  */
    NAME = 272,                    /* NAME  */
    HOST = 273,                    /* HOST  */
    IP = 274,                      /* IP  */
    USERNAME = 275,                /* USERNAME  */
    PASS = 276,                    /* PASS  */
    LOCAL = 277,                   /* LOCAL  */
    SECONDS = 278,                 /* SECONDS  */
    MINUTES = 279,                 /* MINUTES  */
    HOURS = 280,                   /* HOURS  */
    DAYS = 281,                    /* DAYS  */
    WEEKS = 282,                   /* WEEKS  */
    MONTHS = 283,                  /* MONTHS  */
    YEARS = 284,                   /* YEARS  */
    DECADES = 285,                 /* DECADES  */
    BYTES = 286,                   /* BYTES  */
    KBYTES = 287,                  /* KBYTES  */
    MBYTES = 288,                  /* MBYTES  */
    GBYTES = 289,                  /* GBYTES  */
    TBYTES = 290,                  /* TBYTES  */
    SERVER = 291,                  /* SERVER  */
    PORT = 292,                    /* PORT  */
    MASK = 293,                    /* MASK  */
    HUB = 294,                     /* HUB  */
    LEAF = 295,                    /* LEAF  */
    UWORLD = 296,                  /* UWORLD  */
    YES = 297,                     /* YES  */
    NO = 298,                      /* NO  */
    OPER = 299,                    /* OPER  */
    VHOST = 300,                   /* VHOST  */
    HIDDEN = 301,                  /* HIDDEN  */
    MOTD = 302,                    /* MOTD  */
    JUPE = 303,                    /* JUPE  */
    NICK = 304,                    /* NICK  */
    NUMERIC = 305,                 /* NUMERIC  */
    DESCRIPTION = 306,             /* DESCRIPTION  */
    CLIENT = 307,                  /* CLIENT  */
    KILL = 308,                    /* KILL  */
    CRULE = 309,                   /* CRULE  */
    REAL = 310,                    /* REAL  */
    REASON = 311,                  /* REASON  */
    TFILE = 312,                   /* TFILE  */
    RULE = 313,                    /* RULE  */
    ALL = 314,                     /* ALL  */
    FEATURES = 315,                /* FEATURES  */
    QUARANTINE = 316,              /* QUARANTINE  */
    PSEUDO = 317,                  /* PSEUDO  */
    PREPEND = 318,                 /* PREPEND  */
    USERMODE = 319,                /* USERMODE  */
    IAUTH = 320,                   /* IAUTH  */
    FAST = 321,                    /* FAST  */
    AUTOCONNECT = 322,             /* AUTOCONNECT  */
    PROGRAM = 323,                 /* PROGRAM  */
    TOK_IPV4 = 324,                /* TOK_IPV4  */
    TOK_IPV6 = 325,                /* TOK_IPV6  */
    DNS = 326,                     /* DNS  */
    WEBIRC = 327,                  /* WEBIRC  */
    WEBSOCKET = 328,               /* WEBSOCKET  */
    CLOAK = 329,                   /* CLOAK  */
    CLOUDFLARE = 330,              /* CLOUDFLARE  */
    IPCHECK = 331,                 /* IPCHECK  */
    EXCEPT = 332,                  /* EXCEPT  */
    INCLUDE = 333,                 /* INCLUDE  */
    FROM = 334,                    /* FROM  */
    TEOF = 335,                    /* TEOF  */
    TOKERR = 336,                  /* TOKERR  */
    TLS = 337,                     /* TLS  */
    CERTFILE = 338,                /* CERTFILE  */
    CACERTFILE = 339,              /* CACERTFILE  */
    CACERTDIR = 340,               /* CACERTDIR  */
    CIPHERS = 341,                 /* CIPHERS  */
    FINGERPRINT = 342,             /* FINGERPRINT  */
    KEYFILE = 343,                 /* KEYFILE  */
    VERIFYPEER = 344,              /* VERIFYPEER  */
    SYSTEMCA = 345,                /* SYSTEMCA  */
    SPOOFHOST = 346,               /* SPOOFHOST  */
    TPRIV_CHAN_LIMIT = 347,        /* TPRIV_CHAN_LIMIT  */
    TPRIV_MODE_LCHAN = 348,        /* TPRIV_MODE_LCHAN  */
    TPRIV_DEOP_LCHAN = 349,        /* TPRIV_DEOP_LCHAN  */
    TPRIV_WALK_LCHAN = 350,        /* TPRIV_WALK_LCHAN  */
    TPRIV_LOCAL_KILL = 351,        /* TPRIV_LOCAL_KILL  */
    TPRIV_REHASH = 352,            /* TPRIV_REHASH  */
    TPRIV_RESTART = 353,           /* TPRIV_RESTART  */
    TPRIV_DIE = 354,               /* TPRIV_DIE  */
    TPRIV_GLINE = 355,             /* TPRIV_GLINE  */
    TPRIV_LOCAL_GLINE = 356,       /* TPRIV_LOCAL_GLINE  */
    TPRIV_LOCAL_JUPE = 357,        /* TPRIV_LOCAL_JUPE  */
    TPRIV_LOCAL_BADCHAN = 358,     /* TPRIV_LOCAL_BADCHAN  */
    TPRIV_LOCAL_OPMODE = 359,      /* TPRIV_LOCAL_OPMODE  */
    TPRIV_OPMODE = 360,            /* TPRIV_OPMODE  */
    TPRIV_SET = 361,               /* TPRIV_SET  */
    TPRIV_WHOX = 362,              /* TPRIV_WHOX  */
    TPRIV_BADCHAN = 363,           /* TPRIV_BADCHAN  */
    TPRIV_SEE_CHAN = 364,          /* TPRIV_SEE_CHAN  */
    TPRIV_SHOW_INVIS = 365,        /* TPRIV_SHOW_INVIS  */
    TPRIV_SHOW_ALL_INVIS = 366,    /* TPRIV_SHOW_ALL_INVIS  */
    TPRIV_PROPAGATE = 367,         /* TPRIV_PROPAGATE  */
    TPRIV_UNLIMIT_QUERY = 368,     /* TPRIV_UNLIMIT_QUERY  */
    TPRIV_DISPLAY = 369,           /* TPRIV_DISPLAY  */
    TPRIV_SEE_OPERS = 370,         /* TPRIV_SEE_OPERS  */
    TPRIV_WIDE_GLINE = 371,        /* TPRIV_WIDE_GLINE  */
    TPRIV_FORCE_OPMODE = 372,      /* TPRIV_FORCE_OPMODE  */
    TPRIV_FORCE_LOCAL_OPMODE = 373, /* TPRIV_FORCE_LOCAL_OPMODE  */
    TPRIV_APASS_OPMODE = 374,      /* TPRIV_APASS_OPMODE  */
    TPRIV_LIST_CHAN = 375,         /* TPRIV_LIST_CHAN  */
    TPRIV_CHECK = 376,             /* TPRIV_CHECK  */
    TPRIV_XTRA_OPER = 377,         /* TPRIV_XTRA_OPER  */
    TPRIV_PARANOID = 378           /* TPRIV_PARANOID  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define QSTRING 258
#define NUMBER 259
#define GENERAL 260
#define ADMIN 261
#define LOCATION 262
#define CONTACT 263
#define CONNECT 264
#define CLASS 265
#define PINGFREQ 266
#define CONNECTFREQ 267
#define MAXFLOOD 268
#define MAXLINKS 269
#define MAXHOPS 270
#define SENDQ 271
#define NAME 272
#define HOST 273
#define IP 274
#define USERNAME 275
#define PASS 276
#define LOCAL 277
#define SECONDS 278
#define MINUTES 279
#define HOURS 280
#define DAYS 281
#define WEEKS 282
#define MONTHS 283
#define YEARS 284
#define DECADES 285
#define BYTES 286
#define KBYTES 287
#define MBYTES 288
#define GBYTES 289
#define TBYTES 290
#define SERVER 291
#define PORT 292
#define MASK 293
#define HUB 294
#define LEAF 295
#define UWORLD 296
#define YES 297
#define NO 298
#define OPER 299
#define VHOST 300
#define HIDDEN 301
#define MOTD 302
#define JUPE 303
#define NICK 304
#define NUMERIC 305
#define DESCRIPTION 306
#define CLIENT 307
#define KILL 308
#define CRULE 309
#define REAL 310
#define REASON 311
#define TFILE 312
#define RULE 313
#define ALL 314
#define FEATURES 315
#define QUARANTINE 316
#define PSEUDO 317
#define PREPEND 318
#define USERMODE 319
#define IAUTH 320
#define FAST 321
#define AUTOCONNECT 322
#define PROGRAM 323
#define TOK_IPV4 324
#define TOK_IPV6 325
#define DNS 326
#define WEBIRC 327
#define WEBSOCKET 328
#define CLOAK 329
#define CLOUDFLARE 330
#define IPCHECK 331
#define EXCEPT 332
#define INCLUDE 333
#define FROM 334
#define TEOF 335
#define TOKERR 336
#define TLS 337
#define CERTFILE 338
#define CACERTFILE 339
#define CACERTDIR 340
#define CIPHERS 341
#define FINGERPRINT 342
#define KEYFILE 343
#define VERIFYPEER 344
#define SYSTEMCA 345
#define SPOOFHOST 346
#define TPRIV_CHAN_LIMIT 347
#define TPRIV_MODE_LCHAN 348
#define TPRIV_DEOP_LCHAN 349
#define TPRIV_WALK_LCHAN 350
#define TPRIV_LOCAL_KILL 351
#define TPRIV_REHASH 352
#define TPRIV_RESTART 353
#define TPRIV_DIE 354
#define TPRIV_GLINE 355
#define TPRIV_LOCAL_GLINE 356
#define TPRIV_LOCAL_JUPE 357
#define TPRIV_LOCAL_BADCHAN 358
#define TPRIV_LOCAL_OPMODE 359
#define TPRIV_OPMODE 360
#define TPRIV_SET 361
#define TPRIV_WHOX 362
#define TPRIV_BADCHAN 363
#define TPRIV_SEE_CHAN 364
#define TPRIV_SHOW_INVIS 365
#define TPRIV_SHOW_ALL_INVIS 366
#define TPRIV_PROPAGATE 367
#define TPRIV_UNLIMIT_QUERY 368
#define TPRIV_DISPLAY 369
#define TPRIV_SEE_OPERS 370
#define TPRIV_WIDE_GLINE 371
#define TPRIV_FORCE_OPMODE 372
#define TPRIV_FORCE_LOCAL_OPMODE 373
#define TPRIV_APASS_OPMODE 374
#define TPRIV_LIST_CHAN 375
#define TPRIV_CHECK 376
#define TPRIV_XTRA_OPER 377
#define TPRIV_PARANOID 378

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 266 "ircd_parser.y"

 char *text;
 int num;

#line 511 "ircd_parser.c"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_IRCD_PARSER_H_INCLUDED  */
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_QSTRING = 3,                    /* QSTRING  */
  YYSYMBOL_NUMBER = 4,                     /* NUMBER  */
  YYSYMBOL_GENERAL = 5,                    /* GENERAL  */
  YYSYMBOL_ADMIN = 6,                      /* ADMIN  */
  YYSYMBOL_LOCATION = 7,                   /* LOCATION  */
  YYSYMBOL_CONTACT = 8,                    /* CONTACT  */
  YYSYMBOL_CONNECT = 9,                    /* CONNECT  */
  YYSYMBOL_CLASS = 10,                     /* CLASS  */
  YYSYMBOL_PINGFREQ = 11,                  /* PINGFREQ  */
  YYSYMBOL_CONNECTFREQ = 12,               /* CONNECTFREQ  */
  YYSYMBOL_MAXFLOOD = 13,                  /* MAXFLOOD  */
  YYSYMBOL_MAXLINKS = 14,                  /* MAXLINKS  */
  YYSYMBOL_MAXHOPS = 15,                   /* MAXHOPS  */
  YYSYMBOL_SENDQ = 16,                     /* SENDQ  */
  YYSYMBOL_NAME = 17,                      /* NAME  */
  YYSYMBOL_HOST = 18,                      /* HOST  */
  YYSYMBOL_IP = 19,                        /* IP  */
  YYSYMBOL_USERNAME = 20,                  /* USERNAME  */
  YYSYMBOL_PASS = 21,                      /* PASS  */
  YYSYMBOL_LOCAL = 22,                     /* LOCAL  */
  YYSYMBOL_SECONDS = 23,                   /* SECONDS  */
  YYSYMBOL_MINUTES = 24,                   /* MINUTES  */
  YYSYMBOL_HOURS = 25,                     /* HOURS  */
  YYSYMBOL_DAYS = 26,                      /* DAYS  */
  YYSYMBOL_WEEKS = 27,                     /* WEEKS  */
  YYSYMBOL_MONTHS = 28,                    /* MONTHS  */
  YYSYMBOL_YEARS = 29,                     /* YEARS  */
  YYSYMBOL_DECADES = 30,                   /* DECADES  */
  YYSYMBOL_BYTES = 31,                     /* BYTES  */
  YYSYMBOL_KBYTES = 32,                    /* KBYTES  */
  YYSYMBOL_MBYTES = 33,                    /* MBYTES  */
  YYSYMBOL_GBYTES = 34,                    /* GBYTES  */
  YYSYMBOL_TBYTES = 35,                    /* TBYTES  */
  YYSYMBOL_SERVER = 36,                    /* SERVER  */
  YYSYMBOL_PORT = 37,                      /* PORT  */
  YYSYMBOL_MASK = 38,                      /* MASK  */
  YYSYMBOL_HUB = 39,                       /* HUB  */
  YYSYMBOL_LEAF = 40,                      /* LEAF  */
  YYSYMBOL_UWORLD = 41,                    /* UWORLD  */
  YYSYMBOL_YES = 42,                       /* YES  */
  YYSYMBOL_NO = 43,                        /* NO  */
  YYSYMBOL_OPER = 44,                      /* OPER  */
  YYSYMBOL_VHOST = 45,                     /* VHOST  */
  YYSYMBOL_HIDDEN = 46,                    /* HIDDEN  */
  YYSYMBOL_MOTD = 47,                      /* MOTD  */
  YYSYMBOL_JUPE = 48,                      /* JUPE  */
  YYSYMBOL_NICK = 49,                      /* NICK  */
  YYSYMBOL_NUMERIC = 50,                   /* NUMERIC  */
  YYSYMBOL_DESCRIPTION = 51,               /* DESCRIPTION  */
  YYSYMBOL_CLIENT = 52,                    /* CLIENT  */
  YYSYMBOL_KILL = 53,                      /* KILL  */
  YYSYMBOL_CRULE = 54,                     /* CRULE  */
  YYSYMBOL_REAL = 55,                      /* REAL  */
  YYSYMBOL_REASON = 56,                    /* REASON  */
  YYSYMBOL_TFILE = 57,                     /* TFILE  */
  YYSYMBOL_RULE = 58,                      /* RULE  */
  YYSYMBOL_ALL = 59,                       /* ALL  */
  YYSYMBOL_FEATURES = 60,                  /* FEATURES  */
  YYSYMBOL_QUARANTINE = 61,                /* QUARANTINE  */
  YYSYMBOL_PSEUDO = 62,                    /* PSEUDO  */
  YYSYMBOL_PREPEND = 63,                   /* PREPEND  */
  YYSYMBOL_USERMODE = 64,                  /* USERMODE  */
  YYSYMBOL_IAUTH = 65,                     /* IAUTH  */
  YYSYMBOL_FAST = 66,                      /* FAST  */
  YYSYMBOL_AUTOCONNECT = 67,               /* AUTOCONNECT  */
  YYSYMBOL_PROGRAM = 68,                   /* PROGRAM  */
  YYSYMBOL_TOK_IPV4 = 69,                  /* TOK_IPV4  */
  YYSYMBOL_TOK_IPV6 = 70,                  /* TOK_IPV6  */
  YYSYMBOL_DNS = 71,                       /* DNS  */
  YYSYMBOL_WEBIRC = 72,                    /* WEBIRC  */
  YYSYMBOL_WEBSOCKET = 73,                 /* WEBSOCKET  */
  YYSYMBOL_CLOAK = 74,                     /* CLOAK  */
  YYSYMBOL_CLOUDFLARE = 75,                /* CLOUDFLARE  */
  YYSYMBOL_IPCHECK = 76,                   /* IPCHECK  */
  YYSYMBOL_EXCEPT = 77,                    /* EXCEPT  */
  YYSYMBOL_INCLUDE = 78,                   /* INCLUDE  */
  YYSYMBOL_FROM = 79,                      /* FROM  */
  YYSYMBOL_TEOF = 80,                      /* TEOF  */
  YYSYMBOL_TOKERR = 81,                    /* TOKERR  */
  YYSYMBOL_TLS = 82,                       /* TLS  */
  YYSYMBOL_CERTFILE = 83,                  /* CERTFILE  */
  YYSYMBOL_CACERTFILE = 84,                /* CACERTFILE  */
  YYSYMBOL_CACERTDIR = 85,                 /* CACERTDIR  */
  YYSYMBOL_CIPHERS = 86,                   /* CIPHERS  */
  YYSYMBOL_FINGERPRINT = 87,               /* FINGERPRINT  */
  YYSYMBOL_KEYFILE = 88,                   /* KEYFILE  */
  YYSYMBOL_VERIFYPEER = 89,                /* VERIFYPEER  */
  YYSYMBOL_SYSTEMCA = 90,                  /* SYSTEMCA  */
  YYSYMBOL_SPOOFHOST = 91,                 /* SPOOFHOST  */
  YYSYMBOL_TPRIV_CHAN_LIMIT = 92,          /* TPRIV_CHAN_LIMIT  */
  YYSYMBOL_TPRIV_MODE_LCHAN = 93,          /* TPRIV_MODE_LCHAN  */
  YYSYMBOL_TPRIV_DEOP_LCHAN = 94,          /* TPRIV_DEOP_LCHAN  */
  YYSYMBOL_TPRIV_WALK_LCHAN = 95,          /* TPRIV_WALK_LCHAN  */
  YYSYMBOL_TPRIV_LOCAL_KILL = 96,          /* TPRIV_LOCAL_KILL  */
  YYSYMBOL_TPRIV_REHASH = 97,              /* TPRIV_REHASH  */
  YYSYMBOL_TPRIV_RESTART = 98,             /* TPRIV_RESTART  */
  YYSYMBOL_TPRIV_DIE = 99,                 /* TPRIV_DIE  */
  YYSYMBOL_TPRIV_GLINE = 100,              /* TPRIV_GLINE  */
  YYSYMBOL_TPRIV_LOCAL_GLINE = 101,        /* TPRIV_LOCAL_GLINE  */
  YYSYMBOL_TPRIV_LOCAL_JUPE = 102,         /* TPRIV_LOCAL_JUPE  */
  YYSYMBOL_TPRIV_LOCAL_BADCHAN = 103,      /* TPRIV_LOCAL_BADCHAN  */
  YYSYMBOL_TPRIV_LOCAL_OPMODE = 104,       /* TPRIV_LOCAL_OPMODE  */
  YYSYMBOL_TPRIV_OPMODE = 105,             /* TPRIV_OPMODE  */
  YYSYMBOL_TPRIV_SET = 106,                /* TPRIV_SET  */
  YYSYMBOL_TPRIV_WHOX = 107,               /* TPRIV_WHOX  */
  YYSYMBOL_TPRIV_BADCHAN = 108,            /* TPRIV_BADCHAN  */
  YYSYMBOL_TPRIV_SEE_CHAN = 109,           /* TPRIV_SEE_CHAN  */
  YYSYMBOL_TPRIV_SHOW_INVIS = 110,         /* TPRIV_SHOW_INVIS  */
  YYSYMBOL_TPRIV_SHOW_ALL_INVIS = 111,     /* TPRIV_SHOW_ALL_INVIS  */
  YYSYMBOL_TPRIV_PROPAGATE = 112,          /* TPRIV_PROPAGATE  */
  YYSYMBOL_TPRIV_UNLIMIT_QUERY = 113,      /* TPRIV_UNLIMIT_QUERY  */
  YYSYMBOL_TPRIV_DISPLAY = 114,            /* TPRIV_DISPLAY  */
  YYSYMBOL_TPRIV_SEE_OPERS = 115,          /* TPRIV_SEE_OPERS  */
  YYSYMBOL_TPRIV_WIDE_GLINE = 116,         /* TPRIV_WIDE_GLINE  */
  YYSYMBOL_TPRIV_FORCE_OPMODE = 117,       /* TPRIV_FORCE_OPMODE  */
  YYSYMBOL_TPRIV_FORCE_LOCAL_OPMODE = 118, /* TPRIV_FORCE_LOCAL_OPMODE  */
  YYSYMBOL_TPRIV_APASS_OPMODE = 119,       /* TPRIV_APASS_OPMODE  */
  YYSYMBOL_TPRIV_LIST_CHAN = 120,          /* TPRIV_LIST_CHAN  */
  YYSYMBOL_TPRIV_CHECK = 121,              /* TPRIV_CHECK  */
  YYSYMBOL_TPRIV_XTRA_OPER = 122,          /* TPRIV_XTRA_OPER  */
  YYSYMBOL_TPRIV_PARANOID = 123,           /* TPRIV_PARANOID  */
  YYSYMBOL_124_ = 124,                     /* '+'  */
  YYSYMBOL_125_ = 125,                     /* '-'  */
  YYSYMBOL_126_ = 126,                     /* '*'  */
  YYSYMBOL_127_ = 127,                     /* '/'  */
  YYSYMBOL_128_ = 128,                     /* '}'  */
  YYSYMBOL_129_ = 129,                     /* ';'  */
  YYSYMBOL_130_ = 130,                     /* '('  */
  YYSYMBOL_131_ = 131,                     /* ')'  */
  YYSYMBOL_132_ = 132,                     /* '{'  */
  YYSYMBOL_133_ = 133,                     /* '='  */
  YYSYMBOL_134_ = 134,                     /* ','  */
  YYSYMBOL_YYACCEPT = 135,                 /* $accept  */
  YYSYMBOL_blocks = 136,                   /* blocks  */
  YYSYMBOL_block = 137,                    /* block  */
  YYSYMBOL_timespec = 138,                 /* timespec  */
  YYSYMBOL_factoredtimes = 139,            /* factoredtimes  */
  YYSYMBOL_factoredtime = 140,             /* factoredtime  */
  YYSYMBOL_timefactor = 141,               /* timefactor  */
  YYSYMBOL_sizespec = 142,                 /* sizespec  */
  YYSYMBOL_expr = 143,                     /* expr  */
  YYSYMBOL_jupeblock = 144,                /* jupeblock  */
  YYSYMBOL_145_1 = 145,                    /* $@1  */
  YYSYMBOL_jupeitems = 146,                /* jupeitems  */
  YYSYMBOL_jupeitem = 147,                 /* jupeitem  */
  YYSYMBOL_jupenick = 148,                 /* jupenick  */
  YYSYMBOL_generalblock = 149,             /* generalblock  */
  YYSYMBOL_150_2 = 150,                    /* $@2  */
  YYSYMBOL_generalitems = 151,             /* generalitems  */
  YYSYMBOL_generalitem = 152,              /* generalitem  */
  YYSYMBOL_generalnumeric = 153,           /* generalnumeric  */
  YYSYMBOL_generalname = 154,              /* generalname  */
  YYSYMBOL_generaldesc = 155,              /* generaldesc  */
  YYSYMBOL_generalvhost = 156,             /* generalvhost  */
  YYSYMBOL_generaldnsvhost = 157,          /* generaldnsvhost  */
  YYSYMBOL_generaldnsserver = 158,         /* generaldnsserver  */
  YYSYMBOL_generaltlscertfile = 159,       /* generaltlscertfile  */
  YYSYMBOL_generaltlskeyfile = 160,        /* generaltlskeyfile  */
  YYSYMBOL_adminblock = 161,               /* adminblock  */
  YYSYMBOL_162_3 = 162,                    /* $@3  */
  YYSYMBOL_adminitems = 163,               /* adminitems  */
  YYSYMBOL_adminitem = 164,                /* adminitem  */
  YYSYMBOL_adminlocation = 165,            /* adminlocation  */
  YYSYMBOL_admincontact = 166,             /* admincontact  */
  YYSYMBOL_classblock = 167,               /* classblock  */
  YYSYMBOL_168_4 = 168,                    /* $@4  */
  YYSYMBOL_classitems = 169,               /* classitems  */
  YYSYMBOL_classitem = 170,                /* classitem  */
  YYSYMBOL_classname = 171,                /* classname  */
  YYSYMBOL_classpingfreq = 172,            /* classpingfreq  */
  YYSYMBOL_classconnfreq = 173,            /* classconnfreq  */
  YYSYMBOL_classmaxflood = 174,            /* classmaxflood  */
  YYSYMBOL_classmaxlinks = 175,            /* classmaxlinks  */
  YYSYMBOL_classsendq = 176,               /* classsendq  */
  YYSYMBOL_classusermode = 177,            /* classusermode  */
  YYSYMBOL_connectblock = 178,             /* connectblock  */
  YYSYMBOL_179_5 = 179,                    /* $@5  */
  YYSYMBOL_connectitems = 180,             /* connectitems  */
  YYSYMBOL_connectitem = 181,              /* connectitem  */
  YYSYMBOL_connectname = 182,              /* connectname  */
  YYSYMBOL_connectpass = 183,              /* connectpass  */
  YYSYMBOL_connectclass = 184,             /* connectclass  */
  YYSYMBOL_connecthost = 185,              /* connecthost  */
  YYSYMBOL_connectport = 186,              /* connectport  */
  YYSYMBOL_connectvhost = 187,             /* connectvhost  */
  YYSYMBOL_connectleaf = 188,              /* connectleaf  */
  YYSYMBOL_connecthub = 189,               /* connecthub  */
  YYSYMBOL_connecthublimit = 190,          /* connecthublimit  */
  YYSYMBOL_connectmaxhops = 191,           /* connectmaxhops  */
  YYSYMBOL_connectauto = 192,              /* connectauto  */
  YYSYMBOL_connecttls = 193,               /* connecttls  */
  YYSYMBOL_uworldblock = 194,              /* uworldblock  */
  YYSYMBOL_195_6 = 195,                    /* $@6  */
  YYSYMBOL_uworlditems = 196,              /* uworlditems  */
  YYSYMBOL_uworlditem = 197,               /* uworlditem  */
  YYSYMBOL_uworldname = 198,               /* uworldname  */
  YYSYMBOL_uworldoper = 199,               /* uworldoper  */
  YYSYMBOL_operblock = 200,                /* operblock  */
  YYSYMBOL_201_7 = 201,                    /* $@7  */
  YYSYMBOL_operitems = 202,                /* operitems  */
  YYSYMBOL_operitem = 203,                 /* operitem  */
  YYSYMBOL_opername = 204,                 /* opername  */
  YYSYMBOL_operpass = 205,                 /* operpass  */
  YYSYMBOL_operhost = 206,                 /* operhost  */
  YYSYMBOL_operclass = 207,                /* operclass  */
  YYSYMBOL_priv = 208,                     /* priv  */
  YYSYMBOL_privtype = 209,                 /* privtype  */
  YYSYMBOL_yesorno = 210,                  /* yesorno  */
  YYSYMBOL_tlsfingerprint = 211,           /* tlsfingerprint  */
  YYSYMBOL_tlsciphers = 212,               /* tlsciphers  */
  YYSYMBOL_tlscertfile = 213,              /* tlscertfile  */
  YYSYMBOL_tlscertdir = 214,               /* tlscertdir  */
  YYSYMBOL_tlsverifypeer = 215,            /* tlsverifypeer  */
  YYSYMBOL_tlssystemca = 216,              /* tlssystemca  */
  YYSYMBOL_address_family = 217,           /* address_family  */
  YYSYMBOL_portblock = 218,                /* portblock  */
  YYSYMBOL_219_8 = 219,                    /* $@8  */
  YYSYMBOL_portitems = 220,                /* portitems  */
  YYSYMBOL_portitem = 221,                 /* portitem  */
  YYSYMBOL_portnumber = 222,               /* portnumber  */
  YYSYMBOL_portvhost = 223,                /* portvhost  */
  YYSYMBOL_portvhostnumber = 224,          /* portvhostnumber  */
  YYSYMBOL_portmask = 225,                 /* portmask  */
  YYSYMBOL_portserver = 226,               /* portserver  */
  YYSYMBOL_portwebsocket = 227,            /* portwebsocket  */
  YYSYMBOL_porthidden = 228,               /* porthidden  */
  YYSYMBOL_portwebirc = 229,               /* portwebirc  */
  YYSYMBOL_porttls = 230,                  /* porttls  */
  YYSYMBOL_portcloudflare = 231,           /* portcloudflare  */
  YYSYMBOL_portcloak = 232,                /* portcloak  */
  YYSYMBOL_clientblock = 233,              /* clientblock  */
  YYSYMBOL_234_9 = 234,                    /* $@9  */
  YYSYMBOL_clientitems = 235,              /* clientitems  */
  YYSYMBOL_clientitem = 236,               /* clientitem  */
  YYSYMBOL_clienthost = 237,               /* clienthost  */
  YYSYMBOL_clientip = 238,                 /* clientip  */
  YYSYMBOL_clientusername = 239,           /* clientusername  */
  YYSYMBOL_clientclass = 240,              /* clientclass  */
  YYSYMBOL_clientpass = 241,               /* clientpass  */
  YYSYMBOL_clientmaxlinks = 242,           /* clientmaxlinks  */
  YYSYMBOL_clientport = 243,               /* clientport  */
  YYSYMBOL_killblock = 244,                /* killblock  */
  YYSYMBOL_245_10 = 245,                   /* $@10  */
  YYSYMBOL_killitems = 246,                /* killitems  */
  YYSYMBOL_killitem = 247,                 /* killitem  */
  YYSYMBOL_killuhost = 248,                /* killuhost  */
  YYSYMBOL_killusername = 249,             /* killusername  */
  YYSYMBOL_killreal = 250,                 /* killreal  */
  YYSYMBOL_killreason = 251,               /* killreason  */
  YYSYMBOL_killreasonfile = 252,           /* killreasonfile  */
  YYSYMBOL_cruleblock = 253,               /* cruleblock  */
  YYSYMBOL_254_11 = 254,                   /* $@11  */
  YYSYMBOL_cruleitems = 255,               /* cruleitems  */
  YYSYMBOL_cruleitem = 256,                /* cruleitem  */
  YYSYMBOL_cruleserver = 257,              /* cruleserver  */
  YYSYMBOL_crulerule = 258,                /* crulerule  */
  YYSYMBOL_cruleall = 259,                 /* cruleall  */
  YYSYMBOL_motdblock = 260,                /* motdblock  */
  YYSYMBOL_261_12 = 261,                   /* $@12  */
  YYSYMBOL_motditems = 262,                /* motditems  */
  YYSYMBOL_motditem = 263,                 /* motditem  */
  YYSYMBOL_motdhost = 264,                 /* motdhost  */
  YYSYMBOL_motdfile = 265,                 /* motdfile  */
  YYSYMBOL_featuresblock = 266,            /* featuresblock  */
  YYSYMBOL_267_13 = 267,                   /* $@13  */
  YYSYMBOL_featureitems = 268,             /* featureitems  */
  YYSYMBOL_featureitem = 269,              /* featureitem  */
  YYSYMBOL_270_14 = 270,                   /* $@14  */
  YYSYMBOL_stringlist = 271,               /* stringlist  */
  YYSYMBOL_extrastring = 272,              /* extrastring  */
  YYSYMBOL_quarantineblock = 273,          /* quarantineblock  */
  YYSYMBOL_274_15 = 274,                   /* $@15  */
  YYSYMBOL_quarantineitems = 275,          /* quarantineitems  */
  YYSYMBOL_quarantineitem = 276,           /* quarantineitem  */
  YYSYMBOL_pseudoblock = 277,              /* pseudoblock  */
  YYSYMBOL_278_16 = 278,                   /* $@16  */
  YYSYMBOL_279_17 = 279,                   /* $@17  */
  YYSYMBOL_pseudoitems = 280,              /* pseudoitems  */
  YYSYMBOL_pseudoitem = 281,               /* pseudoitem  */
  YYSYMBOL_pseudoname = 282,               /* pseudoname  */
  YYSYMBOL_pseudoprepend = 283,            /* pseudoprepend  */
  YYSYMBOL_pseudonick = 284,               /* pseudonick  */
  YYSYMBOL_pseudoflags = 285,              /* pseudoflags  */
  YYSYMBOL_iauthblock = 286,               /* iauthblock  */
  YYSYMBOL_287_18 = 287,                   /* $@18  */
  YYSYMBOL_iauthitems = 288,               /* iauthitems  */
  YYSYMBOL_iauthitem = 289,                /* iauthitem  */
  YYSYMBOL_iauthprogram = 290,             /* iauthprogram  */
  YYSYMBOL_291_19 = 291,                   /* $@19  */
  YYSYMBOL_webircblock = 292,              /* webircblock  */
  YYSYMBOL_293_20 = 293,                   /* $@20  */
  YYSYMBOL_webircitems = 294,              /* webircitems  */
  YYSYMBOL_webircitem = 295,               /* webircitem  */
  YYSYMBOL_webircip = 296,                 /* webircip  */
  YYSYMBOL_webircpass = 297,               /* webircpass  */
  YYSYMBOL_webircdesc = 298,               /* webircdesc  */
  YYSYMBOL_webirchidden = 299,             /* webirchidden  */
  YYSYMBOL_ipcheckblock = 300,             /* ipcheckblock  */
  YYSYMBOL_301_21 = 301,                   /* $@21  */
  YYSYMBOL_ipcheckitems = 302,             /* ipcheckitems  */
  YYSYMBOL_ipcheckitem = 303,              /* ipcheckitem  */
  YYSYMBOL_ipcheck_except = 304,           /* ipcheck_except  */
  YYSYMBOL_ipcheck_except_ips = 305,       /* ipcheck_except_ips  */
  YYSYMBOL_ipcheck_except_ip_mask = 306,   /* ipcheck_except_ip_mask  */
  YYSYMBOL_includeblock = 307,             /* includeblock  */
  YYSYMBOL_308_22 = 308,                   /* $@22  */
  YYSYMBOL_309_23 = 309,                   /* $@23  */
  YYSYMBOL_spoofblock = 310,               /* spoofblock  */
  YYSYMBOL_311_24 = 311,                   /* $@24  */
  YYSYMBOL_312_25 = 312,                   /* $@25  */
  YYSYMBOL_spoofitems = 313,               /* spoofitems  */
  YYSYMBOL_spoofitem = 314,                /* spoofitem  */
  YYSYMBOL_spoofpassword = 315,            /* spoofpassword  */
  YYSYMBOL_spoofrealhost = 316,            /* spoofrealhost  */
  YYSYMBOL_spoofrealident = 317,           /* spoofrealident  */
  YYSYMBOL_blockspec = 318,                /* blockspec  */
  YYSYMBOL_blocktypes = 319,               /* blocktypes  */
  YYSYMBOL_blocktype = 320                 /* blocktype  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int16 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  65
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   769

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  135
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  186
/* YYNRULES -- Number of rules.  */
#define YYNRULES  394
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  755

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   378


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     130,   131,   126,   124,   134,   125,     2,   127,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,   129,
       2,   133,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,   132,     2,   128,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,   118,   119,   120,   121,   122,   123
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   273,   273,   273,   274,   274,   274,   274,   275,   275,
     275,   275,   275,   276,   276,   276,   276,   276,   277,   277,
     277,   277,   278,   278,   278,   282,   282,   284,   287,   289,
     294,   295,   296,   297,   298,   299,   300,   301,   304,   307,
     310,   313,   316,   319,   325,   329,   332,   335,   338,   345,
     350,   350,   353,   353,   354,   355,   362,   361,   392,   392,
     393,   393,   393,   393,   394,   394,   395,   395,   397,   406,
     418,   425,   442,   464,   472,   477,   483,   482,   499,   499,
     500,   500,   501,   510,   516,   516,   544,   544,   545,   545,
     545,   545,   546,   546,   546,   546,   547,   552,   556,   560,
     564,   568,   572,   579,   578,   645,   645,   646,   646,   646,
     646,   647,   647,   647,   647,   648,   648,   648,   649,   649,
     649,   650,   650,   650,   650,   651,   656,   661,   668,   673,
     677,   682,   686,   691,   696,   700,   701,   702,   706,   711,
     711,   714,   714,   715,   715,   716,   720,   727,   727,   768,
     768,   769,   769,   769,   769,   769,   770,   771,   776,   781,
     789,   797,   807,   808,   809,   810,   811,   812,   813,   814,
     815,   816,   817,   818,   819,   820,   821,   822,   823,   824,
     825,   826,   827,   828,   829,   830,   831,   832,   833,   834,
     835,   836,   837,   838,   839,   840,   841,   843,   843,   845,
     850,   855,   860,   865,   866,   867,   868,   874,   875,   876,
     877,   878,   882,   882,   944,   944,   945,   945,   945,   945,
     945,   946,   946,   946,   946,   946,   946,   946,   947,   947,
     947,   947,   948,   962,   972,   986,   992,   995,  1000,  1003,
    1008,  1011,  1016,  1019,  1024,  1027,  1032,  1035,  1040,  1043,
    1049,  1048,  1097,  1097,  1098,  1098,  1098,  1098,  1098,  1098,
    1098,  1099,  1112,  1126,  1131,  1138,  1143,  1147,  1153,  1152,
    1173,  1173,  1174,  1174,  1174,  1174,  1174,  1175,  1194,  1200,
    1206,  1213,  1221,  1220,  1254,  1254,  1255,  1255,  1255,  1257,
    1266,  1272,  1275,  1280,  1280,  1292,  1292,  1293,  1293,  1294,
    1303,  1309,  1309,  1312,  1312,  1315,  1314,  1325,  1325,  1326,
    1334,  1334,  1337,  1337,  1338,  1347,  1349,  1347,  1377,  1377,
    1378,  1378,  1378,  1378,  1379,  1384,  1389,  1403,  1408,  1408,
    1419,  1419,  1420,  1422,  1421,  1431,  1430,  1478,  1478,  1479,
    1479,  1479,  1479,  1480,  1481,  1482,  1483,  1486,  1485,  1492,
    1492,  1493,  1494,  1495,  1496,  1497,  1506,  1509,  1506,  1514,
    1517,  1514,  1565,  1565,  1566,  1566,  1566,  1567,  1572,  1577,
    1583,  1584,  1585,  1586,  1587,  1588,  1589,  1590,  1591,  1592,
    1593,  1594,  1595,  1596,  1597,  1598,  1599,  1600,  1601,  1602,
    1603,  1604,  1605,  1606,  1607
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "QSTRING", "NUMBER",
  "GENERAL", "ADMIN", "LOCATION", "CONTACT", "CONNECT", "CLASS",
  "PINGFREQ", "CONNECTFREQ", "MAXFLOOD", "MAXLINKS", "MAXHOPS", "SENDQ",
  "NAME", "HOST", "IP", "USERNAME", "PASS", "LOCAL", "SECONDS", "MINUTES",
  "HOURS", "DAYS", "WEEKS", "MONTHS", "YEARS", "DECADES", "BYTES",
  "KBYTES", "MBYTES", "GBYTES", "TBYTES", "SERVER", "PORT", "MASK", "HUB",
  "LEAF", "UWORLD", "YES", "NO", "OPER", "VHOST", "HIDDEN", "MOTD", "JUPE",
  "NICK", "NUMERIC", "DESCRIPTION", "CLIENT", "KILL", "CRULE", "REAL",
  "REASON", "TFILE", "RULE", "ALL", "FEATURES", "QUARANTINE", "PSEUDO",
  "PREPEND", "USERMODE", "IAUTH", "FAST", "AUTOCONNECT", "PROGRAM",
  "TOK_IPV4", "TOK_IPV6", "DNS", "WEBIRC", "WEBSOCKET", "CLOAK",
  "CLOUDFLARE", "IPCHECK", "EXCEPT", "INCLUDE", "FROM", "TEOF", "TOKERR",
  "TLS", "CERTFILE", "CACERTFILE", "CACERTDIR", "CIPHERS", "FINGERPRINT",
  "KEYFILE", "VERIFYPEER", "SYSTEMCA", "SPOOFHOST", "TPRIV_CHAN_LIMIT",
  "TPRIV_MODE_LCHAN", "TPRIV_DEOP_LCHAN", "TPRIV_WALK_LCHAN",
  "TPRIV_LOCAL_KILL", "TPRIV_REHASH", "TPRIV_RESTART", "TPRIV_DIE",
  "TPRIV_GLINE", "TPRIV_LOCAL_GLINE", "TPRIV_LOCAL_JUPE",
  "TPRIV_LOCAL_BADCHAN", "TPRIV_LOCAL_OPMODE", "TPRIV_OPMODE", "TPRIV_SET",
  "TPRIV_WHOX", "TPRIV_BADCHAN", "TPRIV_SEE_CHAN", "TPRIV_SHOW_INVIS",
  "TPRIV_SHOW_ALL_INVIS", "TPRIV_PROPAGATE", "TPRIV_UNLIMIT_QUERY",
  "TPRIV_DISPLAY", "TPRIV_SEE_OPERS", "TPRIV_WIDE_GLINE",
  "TPRIV_FORCE_OPMODE", "TPRIV_FORCE_LOCAL_OPMODE", "TPRIV_APASS_OPMODE",
  "TPRIV_LIST_CHAN", "TPRIV_CHECK", "TPRIV_XTRA_OPER", "TPRIV_PARANOID",
  "'+'", "'-'", "'*'", "'/'", "'}'", "';'", "'('", "')'", "'{'", "'='",
  "','", "$accept", "blocks", "block", "timespec", "factoredtimes",
  "factoredtime", "timefactor", "sizespec", "expr", "jupeblock", "$@1",
  "jupeitems", "jupeitem", "jupenick", "generalblock", "$@2",
  "generalitems", "generalitem", "generalnumeric", "generalname",
  "generaldesc", "generalvhost", "generaldnsvhost", "generaldnsserver",
  "generaltlscertfile", "generaltlskeyfile", "adminblock", "$@3",
  "adminitems", "adminitem", "adminlocation", "admincontact", "classblock",
  "$@4", "classitems", "classitem", "classname", "classpingfreq",
  "classconnfreq", "classmaxflood", "classmaxlinks", "classsendq",
  "classusermode", "connectblock", "$@5", "connectitems", "connectitem",
  "connectname", "connectpass", "connectclass", "connecthost",
  "connectport", "connectvhost", "connectleaf", "connecthub",
  "connecthublimit", "connectmaxhops", "connectauto", "connecttls",
  "uworldblock", "$@6", "uworlditems", "uworlditem", "uworldname",
  "uworldoper", "operblock", "$@7", "operitems", "operitem", "opername",
  "operpass", "operhost", "operclass", "priv", "privtype", "yesorno",
  "tlsfingerprint", "tlsciphers", "tlscertfile", "tlscertdir",
  "tlsverifypeer", "tlssystemca", "address_family", "portblock", "$@8",
  "portitems", "portitem", "portnumber", "portvhost", "portvhostnumber",
  "portmask", "portserver", "portwebsocket", "porthidden", "portwebirc",
  "porttls", "portcloudflare", "portcloak", "clientblock", "$@9",
  "clientitems", "clientitem", "clienthost", "clientip", "clientusername",
  "clientclass", "clientpass", "clientmaxlinks", "clientport", "killblock",
  "$@10", "killitems", "killitem", "killuhost", "killusername", "killreal",
  "killreason", "killreasonfile", "cruleblock", "$@11", "cruleitems",
  "cruleitem", "cruleserver", "crulerule", "cruleall", "motdblock", "$@12",
  "motditems", "motditem", "motdhost", "motdfile", "featuresblock", "$@13",
  "featureitems", "featureitem", "$@14", "stringlist", "extrastring",
  "quarantineblock", "$@15", "quarantineitems", "quarantineitem",
  "pseudoblock", "$@16", "$@17", "pseudoitems", "pseudoitem", "pseudoname",
  "pseudoprepend", "pseudonick", "pseudoflags", "iauthblock", "$@18",
  "iauthitems", "iauthitem", "iauthprogram", "$@19", "webircblock", "$@20",
  "webircitems", "webircitem", "webircip", "webircpass", "webircdesc",
  "webirchidden", "ipcheckblock", "$@21", "ipcheckitems", "ipcheckitem",
  "ipcheck_except", "ipcheck_except_ips", "ipcheck_except_ip_mask",
  "includeblock", "$@22", "$@23", "spoofblock", "$@24", "$@25",
  "spoofitems", "spoofitem", "spoofpassword", "spoofrealhost",
  "spoofrealident", "blockspec", "blocktypes", "blocktype", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-656)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      33,  -103,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,   447,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,   -93,   -84,   -81,   -75,   -73,   -57,
     -54,   -29,   -12,    -9,    -7,     1,    10,    19,    25,    58,
      52,    55,   112,   541,   107,  -656,  -656,  -656,    18,    94,
     627,   323,   211,    29,   210,    22,    43,   144,    27,    63,
     158,   243,   139,   105,    45,   196,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,   162,   -58,
    -656,   146,   165,   167,   168,   205,    26,   -16,   213,    18,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,   209,   214,
       6,  -656,  -656,  -656,   215,   216,   217,   218,   219,   220,
     -21,   225,   223,   224,    90,   227,   627,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,   226,   228,   229,   230,   231,
     232,  -656,  -656,  -656,   233,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,   239,   323,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,   235,   236,   237,
     240,   241,   242,   244,   246,   247,   248,   149,  -656,  -656,
    -656,  -656,  -656,   250,   211,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,   249,   251,   255,    29,
    -656,  -656,   252,   253,   256,   257,   259,    96,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,   258,   260,   264,    22,  -656,
    -656,   261,   267,    43,  -656,   263,   265,   266,   268,   269,
     270,   271,   272,   144,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,   273,   274,   275,   276,   277,   283,    27,  -656,  -656,
    -656,  -656,  -656,   279,   280,   281,   321,    63,  -656,  -656,
    -656,  -656,    12,  -656,   317,    13,  -656,  -656,   318,   326,
     105,  -656,   322,   325,   327,   328,    -2,  -656,  -656,  -656,
    -656,  -656,   340,   -40,  -656,  -656,  -656,   341,   574,  -656,
     355,   357,   368,   385,   329,   330,   331,   332,   337,  -656,
     394,   402,   338,  -656,   456,     5,   465,   466,   467,   468,
    -656,   470,  -656,   471,    73,   342,   343,   344,   345,   346,
     347,    89,   353,  -656,     5,     5,     5,     5,     5,   484,
     489,   354,  -656,   113,   117,   102,   490,   102,   140,   179,
     183,   187,   194,   212,   367,  -656,   494,   495,   373,  -656,
     500,   501,   502,   503,   381,  -656,   508,   510,   386,  -656,
     511,   387,  -656,   515,     5,   517,   519,   523,   526,     5,
     401,  -656,   528,   532,   533,   534,   536,   414,  -656,   545,
     546,   222,   424,  -656,   421,   426,  -656,   554,   430,  -656,
      41,  -656,   433,  -656,   560,   561,   429,   562,   437,  -656,
    -656,     7,  -656,   438,  -656,    33,  -656,  -656,   132,   439,
     440,   441,   443,   570,   102,   571,   572,  -656,   448,   452,
    -656,   457,  -656,     5,   116,   458,   461,   462,   463,   469,
     475,   476,   478,   573,   593,   594,   596,   238,   245,   479,
     481,  -656,   483,     5,  -656,     3,   485,   487,    21,   143,
     491,   496,   509,  -656,  -656,  -656,   512,   514,   518,   539,
     555,   619,   520,   626,   522,   524,   525,   527,   529,   530,
     531,   540,   542,   544,   547,   548,  -656,   549,   550,  -656,
     551,   552,   553,   556,  -656,   557,   558,  -656,   559,  -656,
     563,   150,   564,   566,   567,   568,   170,  -656,   569,   575,
     576,   577,   578,  -656,   579,   581,   582,   583,  -656,   628,
    -656,   584,  -656,   497,   507,   535,   585,   587,    41,  -656,
    -656,  -656,  -656,   628,  -656,   588,   589,   590,   591,  -656,
    -656,  -656,  -656,   480,   537,   592,   595,   598,   132,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,   600,   652,   601,   602,
    -656,  -656,  -656,   135,     5,     5,     5,     5,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,   603,   604,   605,
     606,   607,   608,   609,   610,  -656,  -656,  -656,  -656,     3,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,   611,  -656,    14,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,     8,  -656,  -656,   654,
     658,   659,  -656,   612,  -656,     9,  -656,  -656,  -656,  -656,
    -656,   660,   671,   672,   613,  -656,  -656,   614,  -656,  -656,
    -656,   163,   163,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,   615,  -656,  -656,  -656,   616,   617,
     618,  -656,  -656,   620,   621,   622,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       0,     0,    56,    76,   103,    84,   212,   139,   147,   293,
      50,   250,   268,   282,   301,   310,   315,   328,   335,   347,
     356,   359,     0,     3,    11,     5,     4,     6,     7,     8,
       9,    10,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     1,     2,    24,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   370,   381,   375,   378,
     376,   388,   391,   387,   386,   384,   377,   385,   379,   374,
     380,   390,   389,   382,   392,   393,   383,   394,     0,     0,
     373,     0,     0,     0,     0,     0,     0,     0,     0,    59,
      60,    61,    63,    62,    64,    65,    66,    67,     0,     0,
       0,    79,    80,    81,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   106,   107,   108,   109,
     110,   111,   112,   113,   114,   115,   116,   117,   118,   119,
     120,   123,   124,   121,   122,     0,     0,     0,     0,     0,
       0,   190,   173,   166,     0,   162,   163,   164,   165,   167,
     168,   169,   170,   171,   172,   174,   180,   175,   176,   177,
     178,   179,   181,   182,   183,   184,   185,   186,   187,   188,
     191,   192,   193,   189,   194,   195,   196,     0,    87,    88,
      89,    90,    91,    92,    93,    94,    95,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   227,   230,
     231,   228,   229,     0,   215,   216,   217,   218,   219,   220,
     222,   225,   221,   226,   223,   224,     0,     0,     0,   142,
     143,   144,     0,     0,     0,     0,     0,     0,   149,   151,
     152,   153,   154,   155,   156,     0,     0,     0,   296,   297,
     298,     0,     0,    53,    54,     0,     0,     0,     0,     0,
       0,     0,     0,   253,   254,   255,   256,   257,   258,   259,
     260,     0,     0,     0,     0,     0,     0,   271,   272,   274,
     273,   276,   275,     0,     0,     0,     0,   285,   286,   287,
     288,   305,     0,   304,     0,     0,   313,   316,     0,     0,
     331,   332,     0,     0,     0,     0,     0,   337,   339,   340,
     341,   342,     0,     0,   349,   351,   357,     0,     0,   360,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    58,
       0,     0,     0,    78,     0,     0,     0,     0,     0,     0,
     132,     0,   131,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   105,     0,     0,     0,     0,     0,     0,
       0,     0,    86,     0,     0,   207,     0,   207,     0,     0,
       0,     0,     0,     0,     0,   214,     0,     0,     0,   141,
       0,     0,     0,     0,     0,   150,     0,     0,     0,   295,
       0,     0,    52,     0,     0,     0,     0,     0,     0,     0,
       0,   252,     0,     0,     0,     0,     0,     0,   270,     0,
       0,     0,     0,   284,     0,     0,   303,     0,     0,   312,
       0,   333,     0,   330,     0,     0,     0,     0,     0,   338,
     355,     0,   353,     0,   350,     0,   371,   372,     0,     0,
       0,     0,     0,     0,   207,     0,     0,    57,     0,     0,
      77,     0,    44,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   104,     0,    26,    28,    25,     0,     0,    38,     0,
       0,     0,     0,    85,   197,   198,     0,     0,     0,   208,
     209,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   213,     0,     0,   140,
       0,     0,     0,     0,   148,     0,     0,   294,     0,    51,
       0,     0,     0,     0,     0,     0,     0,   251,     0,     0,
       0,     0,     0,   269,     0,     0,     0,     0,   283,     0,
     302,     0,   311,     0,     0,     0,     0,     0,   319,   320,
     321,   322,   323,     0,   329,     0,     0,     0,     0,   336,
     352,   354,   348,     0,     0,     0,     0,     0,   363,   364,
     365,   366,    69,    71,    68,    70,     0,     0,     0,     0,
      82,    83,   127,     0,     0,     0,     0,     0,   134,   125,
     128,   126,   129,   133,   130,   135,   136,     0,     0,     0,
       0,     0,     0,     0,     0,   137,   138,    97,    27,     0,
      30,    31,    32,    33,    34,    35,    36,    37,    29,    98,
      99,    39,    40,    41,    42,    43,   100,   101,    96,   102,
     161,   236,   237,   210,   211,     0,   235,     0,   240,   241,
     242,   243,   238,   239,   248,   249,   246,   247,   244,   245,
     145,   146,   160,   157,   159,   158,   299,   300,    55,   264,
     266,   261,   262,   263,   265,   267,   277,   278,   279,   280,
     281,   289,   290,   291,   292,   309,     0,   308,   314,     0,
       0,     0,   327,     0,   318,     0,   343,   344,   346,   345,
     358,     0,     0,     0,     0,   362,    73,     0,    74,    75,
      49,    45,    46,    47,    48,   201,   202,   200,   199,   203,
     204,   205,   206,   232,     0,   233,   306,   307,     0,     0,
       0,   317,   334,     0,     0,     0,   361,    72,   234,   324,
     326,   325,   368,   369,   367
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -656,   234,   -22,   308,  -656,   191,  -656,   312,  -354,  -656,
    -656,   418,  -656,  -656,  -656,  -656,   580,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,   586,
    -656,  -656,  -656,  -656,   492,  -656,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,   623,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,   453,  -656,  -656,  -656,  -656,  -656,  -656,   444,  -656,
    -656,  -656,  -656,   -72,  -656,  -656,   -71,   -68,   -67,   -66,
     -65,   -64,  -367,  -656,  -656,   488,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
     420,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
    -656,   427,  -656,  -656,  -656,  -656,  -656,  -656,  -656,  -656,
     416,  -656,  -656,  -656,  -656,  -656,  -656,   459,  -656,  -656,
    -656,  -656,  -656,  -656,   409,  -656,   175,  -655,  -656,  -656,
    -656,   442,  -656,  -656,  -656,   184,  -656,  -656,  -656,  -656,
    -656,  -656,  -656,   434,  -656,  -656,  -656,  -656,  -656,  -656,
     432,  -656,  -656,  -656,  -656,  -656,  -656,  -656,   422,  -656,
    -656,   302,  -656,  -656,  -656,  -656,  -656,  -656,   171,  -656,
    -656,  -656,  -656,  -656,  -656,   423
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,    22,    23,   492,   493,   494,   638,   497,   495,    24,
      53,   272,   273,   274,    25,    45,   118,   119,   120,   121,
     122,   123,   124,   125,   126,   127,    26,    46,   130,   131,
     132,   133,    27,    48,   207,   208,   209,   210,   211,   212,
     213,   214,   215,    28,    47,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,    29,
      50,   248,   249,   250,   251,    30,    51,   257,   258,   259,
     260,   261,   262,   216,   217,   506,   159,   160,   161,   162,
     163,   164,   511,    31,    49,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   242,   243,   244,   245,    32,    54,
     282,   283,   284,   285,   286,   287,   288,   289,   290,    33,
      55,   296,   297,   298,   299,   300,   301,   302,    34,    56,
     306,   307,   308,   309,   310,    35,    52,   267,   268,   269,
     270,    36,    57,   312,   313,   434,   696,   697,    37,    58,
     315,   316,    38,    59,   440,   567,   568,   569,   570,   571,
     572,    39,    60,   319,   320,   321,   573,    40,    61,   326,
     327,   328,   329,   330,   331,    41,    62,   333,   334,   335,
     451,   452,    42,    63,   455,    43,    64,   458,   587,   588,
     589,   590,   591,   108,   109,   110
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      66,   474,   263,   264,   228,   229,   230,   231,   232,   472,
     450,   695,   695,   128,   129,   311,   314,   322,   734,   323,
     513,   337,   498,   499,   498,    44,   630,   631,   632,   633,
     634,   635,   636,   637,     1,   112,    67,   332,     2,     3,
     265,   737,     4,     5,   324,   291,   246,   292,    68,   325,
     737,    69,   641,   642,   643,   644,   645,    70,   563,    71,
     541,    82,   344,   113,   322,   546,   323,   346,   114,   115,
       6,   345,   347,   247,     7,    72,   338,     8,    73,   266,
       9,    10,   293,   294,   295,    11,    12,    13,   453,   116,
     564,   324,   271,    14,    15,    16,   325,   597,    17,   303,
     117,   128,   129,    74,   565,    18,   252,   566,   360,    19,
     111,    20,   361,   253,   254,   481,   482,   255,   171,   603,
      75,   304,   305,    76,    21,    77,   448,   604,   605,   606,
     607,   489,   490,    78,   352,   473,   580,   736,   742,   629,
     435,   438,    79,   735,   172,   604,   605,   606,   607,   173,
     584,    80,   585,   586,   275,   504,   505,    81,   276,   507,
     508,   311,   277,   278,   279,   280,   228,   229,   230,   231,
     232,   509,   510,   318,   365,   366,   367,   368,   256,   369,
     370,   281,   514,   515,    83,   263,   264,    84,   175,   176,
     177,   178,   179,   180,   181,   182,   183,   184,   185,   186,
     187,   188,   189,   190,   191,   192,   193,   194,   195,   196,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
     252,   516,   517,   371,   404,   518,   519,   253,   254,   520,
     521,   255,   171,   365,   366,   367,   522,   523,   369,   370,
     604,   605,   606,   607,    85,   608,   314,   218,   219,   220,
     721,   722,   723,   724,   524,   525,   221,   222,   172,   604,
     605,   606,   607,   173,   556,   557,   720,   604,   605,   606,
     607,   317,   646,   332,   604,   605,   606,   607,   339,   680,
     621,   622,   393,   223,   224,   225,   226,   623,   624,   606,
     607,   336,   256,   227,   604,   605,   606,   607,   340,   685,
     341,   342,   175,   176,   177,   178,   179,   180,   181,   182,
     183,   184,   185,   186,   187,   188,   189,   190,   191,   192,
     193,   194,   195,   196,   197,   198,   199,   200,   201,   202,
     203,   204,   205,   206,   165,   166,   167,   168,   343,   169,
     170,   348,   350,   450,   456,   171,   368,   351,   354,   355,
     356,   357,   358,   359,   362,   372,   363,   364,   459,   374,
     460,   375,   376,   377,   378,   379,   380,   381,   383,   384,
     385,   172,   461,   386,   387,   388,   173,   389,   394,   390,
     391,   392,   396,   398,   397,   400,   401,   174,   462,   402,
     403,   406,   408,   407,   410,   411,   413,   468,   414,   415,
     420,   416,   417,   418,   419,   469,   422,   423,   424,   425,
     426,   427,   429,   430,   431,   175,   176,   177,   178,   179,
     180,   181,   182,   183,   184,   185,   186,   187,   188,   189,
     190,   191,   192,   193,   194,   195,   196,   197,   198,   199,
     200,   201,   202,   203,   204,   205,   206,    65,     1,   432,
     437,   441,     2,     3,   442,   444,     4,     5,   445,   471,
     446,   447,   463,   464,   465,   466,   467,   470,   475,   476,
     477,   577,   478,   479,   480,   483,   484,   485,   486,   487,
     488,     1,   491,   503,     6,     2,     3,   501,     7,     4,
       5,     8,   502,   512,     9,    10,   526,   527,   528,    11,
      12,    13,   529,   530,   531,   532,   533,    14,    15,    16,
     534,   535,    17,   536,   538,   537,   539,     6,   540,    18,
     542,     7,   543,    19,     8,    20,   544,     9,    10,   545,
     547,   548,    11,    12,    13,   549,   550,   551,    21,   552,
      14,    15,    16,   553,    86,    17,    87,    88,   554,   555,
      89,    90,    18,   558,   559,   560,    19,   561,    20,   562,
     710,    66,   574,   575,   576,   578,   579,   582,   592,   593,
     594,    21,   595,   596,   598,   599,   617,   600,    91,    87,
      88,   601,    92,    89,    90,    93,   602,   609,    94,    95,
     610,   611,   612,    96,    97,    98,   618,   619,   613,   620,
      99,   100,   101,   102,   614,   615,   103,   616,   625,   653,
     626,    91,   627,   104,   639,    92,   640,   105,    93,   106,
     647,    94,    95,   655,   654,   648,    96,    97,    98,   657,
     699,   695,   107,    99,   100,   101,   102,   134,   649,   103,
     700,   650,   135,   651,   136,   137,   104,   652,   138,   656,
     105,   658,   106,   659,   660,   717,   661,   738,   662,   663,
     664,   739,   740,   743,   139,   107,   140,   141,   701,   665,
     711,   666,   142,   667,   744,   745,   668,   669,   670,   671,
     672,   673,   674,   496,   628,   675,   676,   677,   678,   583,
     500,   412,   679,   681,   143,   682,   683,   684,   686,   349,
     382,   405,   399,   421,   687,   688,   689,   690,   691,   144,
     692,   693,   694,   698,   702,   703,   353,   706,   707,   708,
     709,   436,   395,   433,   428,   712,   714,   409,   713,   716,
     718,   719,   725,   726,   727,   728,   729,   730,   731,   732,
     733,   741,   746,   747,   748,   749,   750,   751,   705,   752,
     753,   754,   704,   581,   443,   454,     0,   439,   449,   715,
       0,   457,     0,     0,     0,     0,     0,     0,     0,   373
};

static const yytype_int16 yycheck[] =
{
      22,   355,    74,    74,    72,    72,    72,    72,    72,     4,
       3,     3,     3,     7,     8,     3,     3,    19,     4,    21,
     387,    79,   376,   377,   378,   128,    23,    24,    25,    26,
      27,    28,    29,    30,     1,    17,   129,    77,     5,     6,
      18,   696,     9,    10,    46,    18,    17,    20,   132,    51,
     705,   132,    31,    32,    33,    34,    35,   132,    17,   132,
     414,     3,    36,    45,    19,   419,    21,    83,    50,    51,
      37,    45,    88,    44,    41,   132,   134,    44,   132,    57,
      47,    48,    55,    56,    57,    52,    53,    54,   128,    71,
      49,    46,    49,    60,    61,    62,    51,   464,    65,    36,
      82,     7,     8,   132,    63,    72,    10,    66,   129,    76,
       3,    78,   133,    17,    18,    42,    43,    21,    22,   473,
     132,    58,    59,   132,    91,   132,   128,   124,   125,   126,
     127,    42,    43,   132,   128,   130,   129,   129,   129,   493,
     128,   128,   132,   129,    48,   124,   125,   126,   127,    53,
      18,   132,    20,    21,    10,    42,    43,   132,    14,    42,
      43,     3,    18,    19,    20,    21,   234,   234,   234,   234,
     234,    69,    70,    68,    84,    85,    86,    87,    82,    89,
      90,    37,    42,    43,   132,   257,   257,   132,    92,    93,
      94,    95,    96,    97,    98,    99,   100,   101,   102,   103,
     104,   105,   106,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,   117,   118,   119,   120,   121,   122,   123,
      10,    42,    43,   133,   128,    42,    43,    17,    18,    42,
      43,    21,    22,    84,    85,    86,    42,    43,    89,    90,
     124,   125,   126,   127,   132,   129,     3,    36,    37,    38,
     604,   605,   606,   607,    42,    43,    45,    46,    48,   124,
     125,   126,   127,    53,    42,    43,   131,   124,   125,   126,
     127,   132,   129,    77,   124,   125,   126,   127,   132,   129,
      42,    43,   133,    72,    73,    74,    75,    42,    43,   126,
     127,   129,    82,    82,   124,   125,   126,   127,   133,   129,
     133,   133,    92,    93,    94,    95,    96,    97,    98,    99,
     100,   101,   102,   103,   104,   105,   106,   107,   108,   109,
     110,   111,   112,   113,   114,   115,   116,   117,   118,   119,
     120,   121,   122,   123,    11,    12,    13,    14,   133,    16,
      17,   128,   133,     3,     3,    22,    87,   133,   133,   133,
     133,   133,   133,   133,   129,   128,   133,   133,     3,   133,
       3,   133,   133,   133,   133,   133,   133,   128,   133,   133,
     133,    48,     4,   133,   133,   133,    53,   133,   128,   133,
     133,   133,   133,   128,   133,   133,   133,    64,     3,   133,
     133,   133,   128,   133,   133,   128,   133,     3,   133,   133,
     128,   133,   133,   133,   133,     3,   133,   133,   133,   133,
     133,   128,   133,   133,   133,    92,    93,    94,    95,    96,
      97,    98,    99,   100,   101,   102,   103,   104,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,   118,   119,   120,   121,   122,   123,     0,     1,   128,
     133,   133,     5,     6,   128,   133,     9,    10,   133,     3,
     133,   133,   133,   133,   133,   133,   129,   129,     3,     3,
       3,    42,     4,     3,     3,   133,   133,   133,   133,   133,
     133,     1,   129,   129,    37,     5,     6,     3,    41,     9,
      10,    44,     3,     3,    47,    48,   129,     3,     3,    52,
      53,    54,   129,     3,     3,     3,     3,    60,    61,    62,
     129,     3,    65,     3,     3,   129,   129,    37,     3,    72,
       3,    41,     3,    76,    44,    78,     3,    47,    48,     3,
     129,     3,    52,    53,    54,     3,     3,     3,    91,     3,
      60,    61,    62,   129,     3,    65,     5,     6,     3,     3,
       9,    10,    72,   129,   133,   129,    76,     3,    78,   129,
      80,   583,   129,     3,     3,     3,   129,   129,   129,   129,
     129,    91,   129,     3,     3,     3,     3,   129,    37,     5,
       6,   129,    41,     9,    10,    44,   129,   129,    47,    48,
     129,   129,   129,    52,    53,    54,     3,     3,   129,     3,
      59,    60,    61,    62,   129,   129,    65,   129,   129,    70,
     129,    37,   129,    72,   129,    41,   129,    76,    44,    78,
     129,    47,    48,     4,    69,   129,    52,    53,    54,     3,
     133,     3,    91,    59,    60,    61,    62,    10,   129,    65,
     133,   129,    15,   129,    17,    18,    72,   129,    21,   129,
      76,   129,    78,   129,   129,     3,   129,     3,   129,   129,
     129,     3,     3,     3,    37,    91,    39,    40,   133,   129,
     133,   129,    45,   129,     3,     3,   129,   129,   129,   129,
     129,   129,   129,   375,   493,   129,   129,   129,   129,   455,
     378,   273,   129,   129,    67,   129,   129,   129,   129,   119,
     208,   257,   249,   283,   129,   129,   129,   129,   129,    82,
     129,   129,   129,   129,   129,   128,   130,   129,   129,   129,
     129,   312,   234,   307,   297,   133,   128,   268,   133,   129,
     129,   129,   129,   129,   129,   129,   129,   129,   129,   129,
     129,   129,   129,   129,   129,   129,   129,   129,   573,   129,
     129,   129,   568,   451,   320,   333,    -1,   315,   326,   588,
      -1,   338,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   146
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int16 yystos[] =
{
       0,     1,     5,     6,     9,    10,    37,    41,    44,    47,
      48,    52,    53,    54,    60,    61,    62,    65,    72,    76,
      78,    91,   136,   137,   144,   149,   161,   167,   178,   194,
     200,   218,   233,   244,   253,   260,   266,   273,   277,   286,
     292,   300,   307,   310,   128,   150,   162,   179,   168,   219,
     195,   201,   261,   145,   234,   245,   254,   267,   274,   278,
     287,   293,   301,   308,   311,     0,   137,   129,   132,   132,
     132,   132,   132,   132,   132,   132,   132,   132,   132,   132,
     132,   132,     3,   132,   132,   132,     3,     5,     6,     9,
      10,    37,    41,    44,    47,    48,    52,    53,    54,    59,
      60,    61,    62,    65,    72,    76,    78,    91,   318,   319,
     320,     3,    17,    45,    50,    51,    71,    82,   151,   152,
     153,   154,   155,   156,   157,   158,   159,   160,     7,     8,
     163,   164,   165,   166,    10,    15,    17,    18,    21,    37,
      39,    40,    45,    67,    82,   180,   181,   182,   183,   184,
     185,   186,   187,   188,   189,   190,   191,   192,   193,   211,
     212,   213,   214,   215,   216,    11,    12,    13,    14,    16,
      17,    22,    48,    53,    64,    92,    93,    94,    95,    96,
      97,    98,    99,   100,   101,   102,   103,   104,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,   118,   119,   120,   121,   122,   123,   169,   170,   171,
     172,   173,   174,   175,   176,   177,   208,   209,    36,    37,
      38,    45,    46,    72,    73,    74,    75,    82,   212,   213,
     214,   215,   216,   220,   221,   222,   223,   224,   225,   226,
     227,   228,   229,   230,   231,   232,    17,    44,   196,   197,
     198,   199,    10,    17,    18,    21,    82,   202,   203,   204,
     205,   206,   207,   208,   211,    18,    57,   262,   263,   264,
     265,    49,   146,   147,   148,    10,    14,    18,    19,    20,
      21,    37,   235,   236,   237,   238,   239,   240,   241,   242,
     243,    18,    20,    55,    56,    57,   246,   247,   248,   249,
     250,   251,   252,    36,    58,    59,   255,   256,   257,   258,
     259,     3,   268,   269,     3,   275,   276,   132,    68,   288,
     289,   290,    19,    21,    46,    51,   294,   295,   296,   297,
     298,   299,    77,   302,   303,   304,   129,    79,   134,   132,
     133,   133,   133,   133,    36,    45,    83,    88,   128,   151,
     133,   133,   128,   164,   133,   133,   133,   133,   133,   133,
     129,   133,   129,   133,   133,    84,    85,    86,    87,    89,
      90,   133,   128,   180,   133,   133,   133,   133,   133,   133,
     133,   128,   169,   133,   133,   133,   133,   133,   133,   133,
     133,   133,   133,   133,   128,   220,   133,   133,   128,   196,
     133,   133,   133,   133,   128,   203,   133,   133,   128,   262,
     133,   128,   146,   133,   133,   133,   133,   133,   133,   133,
     128,   235,   133,   133,   133,   133,   133,   128,   246,   133,
     133,   133,   128,   255,   270,   128,   269,   133,   128,   276,
     279,   133,   128,   288,   133,   133,   133,   133,   128,   295,
       3,   305,   306,   128,   303,   309,     3,   320,   312,     3,
       3,     4,     3,   133,   133,   133,   133,   129,     3,     3,
     129,     3,     4,   130,   143,     3,     3,     3,     4,     3,
       3,    42,    43,   133,   133,   133,   133,   133,   133,    42,
      43,   129,   138,   139,   140,   143,   138,   142,   143,   143,
     142,     3,     3,   129,    42,    43,   210,    42,    43,    69,
      70,   217,     3,   217,    42,    43,    42,    43,    42,    43,
      42,    43,    42,    43,    42,    43,   129,     3,     3,   129,
       3,     3,     3,     3,   129,     3,     3,   129,     3,   129,
       3,   143,     3,     3,     3,     3,   143,   129,     3,     3,
       3,     3,     3,   129,     3,     3,    42,    43,   129,   133,
     129,     3,   129,    17,    49,    63,    66,   280,   281,   282,
     283,   284,   285,   291,   129,     3,     3,    42,     3,   129,
     129,   306,   129,   136,    18,    20,    21,   313,   314,   315,
     316,   317,   129,   129,   129,   129,     3,   217,     3,     3,
     129,   129,   129,   143,   124,   125,   126,   127,   129,   129,
     129,   129,   129,   129,   129,   129,   129,     3,     3,     3,
       3,    42,    43,    42,    43,   129,   129,   129,   140,   143,
      23,    24,    25,    26,    27,    28,    29,    30,   141,   129,
     129,    31,    32,    33,    34,    35,   129,   129,   129,   129,
     129,   129,   129,    70,    69,     4,   129,     3,   129,   129,
     129,   129,   129,   129,   129,   129,   129,   129,   129,   129,
     129,   129,   129,   129,   129,   129,   129,   129,   129,   129,
     129,   129,   129,   129,   129,   129,   129,   129,   129,   129,
     129,   129,   129,   129,   129,     3,   271,   272,   129,   133,
     133,   133,   129,   128,   280,   271,   129,   129,   129,   129,
      80,   133,   133,   133,   128,   313,   129,     3,   129,   129,
     131,   143,   143,   143,   143,   129,   129,   129,   129,   129,
     129,   129,   129,   129,     4,   129,   129,   272,     3,     3,
       3,   129,   129,     3,     3,     3,   129,   129,   129,   129,
     129,   129,   129,   129,   129
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int16 yyr1[] =
{
       0,   135,   136,   136,   137,   137,   137,   137,   137,   137,
     137,   137,   137,   137,   137,   137,   137,   137,   137,   137,
     137,   137,   137,   137,   137,   138,   138,   139,   139,   140,
     141,   141,   141,   141,   141,   141,   141,   141,   142,   142,
     142,   142,   142,   142,   143,   143,   143,   143,   143,   143,
     145,   144,   146,   146,   147,   148,   150,   149,   151,   151,
     152,   152,   152,   152,   152,   152,   152,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   162,   161,   163,   163,
     164,   164,   165,   166,   168,   167,   169,   169,   170,   170,
     170,   170,   170,   170,   170,   170,   171,   172,   173,   174,
     175,   176,   177,   179,   178,   180,   180,   181,   181,   181,
     181,   181,   181,   181,   181,   181,   181,   181,   181,   181,
     181,   181,   181,   181,   181,   182,   183,   184,   185,   186,
     187,   188,   189,   190,   191,   192,   192,   193,   193,   195,
     194,   196,   196,   197,   197,   198,   199,   201,   200,   202,
     202,   203,   203,   203,   203,   203,   203,   204,   205,   206,
     207,   208,   209,   209,   209,   209,   209,   209,   209,   209,
     209,   209,   209,   209,   209,   209,   209,   209,   209,   209,
     209,   209,   209,   209,   209,   209,   209,   209,   209,   209,
     209,   209,   209,   209,   209,   209,   209,   210,   210,   211,
     212,   213,   214,   215,   215,   216,   216,   217,   217,   217,
     217,   217,   219,   218,   220,   220,   221,   221,   221,   221,
     221,   221,   221,   221,   221,   221,   221,   221,   221,   221,
     221,   221,   222,   223,   224,   225,   226,   226,   227,   227,
     228,   228,   229,   229,   230,   230,   231,   231,   232,   232,
     234,   233,   235,   235,   236,   236,   236,   236,   236,   236,
     236,   237,   238,   239,   240,   241,   242,   243,   245,   244,
     246,   246,   247,   247,   247,   247,   247,   248,   249,   250,
     251,   252,   254,   253,   255,   255,   256,   256,   256,   257,
     258,   259,   259,   261,   260,   262,   262,   263,   263,   264,
     265,   267,   266,   268,   268,   270,   269,   271,   271,   272,
     274,   273,   275,   275,   276,   278,   279,   277,   280,   280,
     281,   281,   281,   281,   282,   283,   284,   285,   287,   286,
     288,   288,   289,   291,   290,   293,   292,   294,   294,   295,
     295,   295,   295,   296,   297,   298,   299,   301,   300,   302,
     302,   303,   304,   305,   305,   306,   308,   309,   307,   311,
     312,   310,   313,   313,   314,   314,   314,   315,   316,   317,
     318,   318,   319,   319,   320,   320,   320,   320,   320,   320,
     320,   320,   320,   320,   320,   320,   320,   320,   320,   320,
     320,   320,   320,   320,   320
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     3,     1,     1,     2,     1,     2,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     2,
       2,     2,     2,     2,     1,     3,     3,     3,     3,     3,
       0,     6,     2,     1,     1,     4,     0,     6,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     4,     4,
       4,     4,     6,     5,     5,     5,     0,     6,     2,     1,
       1,     1,     4,     4,     0,     6,     2,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     4,     4,     4,     4,
       4,     4,     4,     0,     6,     2,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     4,     4,     4,     4,     4,
       4,     2,     2,     4,     4,     4,     4,     4,     4,     0,
       6,     2,     1,     1,     1,     4,     4,     0,     6,     1,
       2,     1,     1,     1,     1,     1,     1,     4,     4,     4,
       4,     4,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     5,
       5,     5,     5,     5,     5,     5,     5,     0,     1,     1,
       2,     2,     0,     6,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     5,     5,     6,     4,     4,     4,     4,     4,
       4,     4,     4,     4,     4,     4,     4,     4,     4,     4,
       0,     6,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     4,     4,     4,     4,     4,     4,     4,     0,     6,
       2,     1,     1,     1,     1,     1,     1,     4,     4,     4,
       4,     4,     0,     6,     2,     1,     1,     1,     1,     4,
       4,     4,     4,     0,     6,     2,     1,     1,     1,     4,
       4,     0,     6,     2,     1,     0,     5,     2,     1,     1,
       0,     6,     2,     1,     4,     0,     0,     8,     2,     1,
       1,     1,     1,     1,     4,     4,     4,     2,     0,     6,
       2,     1,     1,     0,     5,     0,     6,     1,     2,     1,
       1,     1,     1,     4,     4,     4,     4,     0,     6,     1,
       2,     1,     3,     1,     2,     1,     0,     0,     7,     0,
       0,     8,     2,     1,     1,     1,     1,     4,     4,     4,
       1,     3,     3,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 24: /* block: error '}' ';'  */
#line 278 "ircd_parser.y"
                                                 { yyerrok; }
#line 2398 "ircd_parser.c"
    break;

  case 27: /* factoredtimes: factoredtimes factoredtime  */
#line 285 "ircd_parser.y"
{
  (yyval.num) = (yyvsp[-1].num) + (yyvsp[0].num);
}
#line 2406 "ircd_parser.c"
    break;

  case 29: /* factoredtime: expr timefactor  */
#line 290 "ircd_parser.y"
{
  (yyval.num) = (yyvsp[-1].num) * (yyvsp[0].num);
}
#line 2414 "ircd_parser.c"
    break;

  case 30: /* timefactor: SECONDS  */
#line 294 "ircd_parser.y"
                    { (yyval.num) = 1; }
#line 2420 "ircd_parser.c"
    break;

  case 31: /* timefactor: MINUTES  */
#line 295 "ircd_parser.y"
          { (yyval.num) = 60; }
#line 2426 "ircd_parser.c"
    break;

  case 32: /* timefactor: HOURS  */
#line 296 "ircd_parser.y"
        { (yyval.num) = 60 * 60; }
#line 2432 "ircd_parser.c"
    break;

  case 33: /* timefactor: DAYS  */
#line 297 "ircd_parser.y"
       { (yyval.num) = 60 * 60 * 24; }
#line 2438 "ircd_parser.c"
    break;

  case 34: /* timefactor: WEEKS  */
#line 298 "ircd_parser.y"
        { (yyval.num) = 60 * 60 * 24 * 7; }
#line 2444 "ircd_parser.c"
    break;

  case 35: /* timefactor: MONTHS  */
#line 299 "ircd_parser.y"
         { (yyval.num) = 60 * 60 * 24 * 7 * 4; }
#line 2450 "ircd_parser.c"
    break;

  case 36: /* timefactor: YEARS  */
#line 300 "ircd_parser.y"
        { (yyval.num) = 60 * 60 * 24 * 365; }
#line 2456 "ircd_parser.c"
    break;

  case 37: /* timefactor: DECADES  */
#line 301 "ircd_parser.y"
          { (yyval.num) = 60 * 60 * 24 * 365 * 10; }
#line 2462 "ircd_parser.c"
    break;

  case 38: /* sizespec: expr  */
#line 304 "ircd_parser.y"
                        {
			(yyval.num) = (yyvsp[0].num);
		}
#line 2470 "ircd_parser.c"
    break;

  case 39: /* sizespec: expr BYTES  */
#line 307 "ircd_parser.y"
                              { 
			(yyval.num) = (yyvsp[-1].num);
		}
#line 2478 "ircd_parser.c"
    break;

  case 40: /* sizespec: expr KBYTES  */
#line 310 "ircd_parser.y"
                              {
			(yyval.num) = (yyvsp[-1].num) * 1024;
		}
#line 2486 "ircd_parser.c"
    break;

  case 41: /* sizespec: expr MBYTES  */
#line 313 "ircd_parser.y"
                              {
			(yyval.num) = (yyvsp[-1].num) * 1024 * 1024;
		}
#line 2494 "ircd_parser.c"
    break;

  case 42: /* sizespec: expr GBYTES  */
#line 316 "ircd_parser.y"
                              {
			(yyval.num) = (yyvsp[-1].num) * 1024 * 1024 * 1024;
		}
#line 2502 "ircd_parser.c"
    break;

  case 43: /* sizespec: expr TBYTES  */
#line 319 "ircd_parser.y"
                              {
			(yyval.num) = (yyvsp[-1].num) * 1024 * 1024 * 1024;
		}
#line 2510 "ircd_parser.c"
    break;

  case 44: /* expr: NUMBER  */
#line 326 "ircd_parser.y"
                { 
			(yyval.num) = (yyvsp[0].num);
		}
#line 2518 "ircd_parser.c"
    break;

  case 45: /* expr: expr '+' expr  */
#line 329 "ircd_parser.y"
                                { 
			(yyval.num) = (yyvsp[-2].num) + (yyvsp[0].num);
		}
#line 2526 "ircd_parser.c"
    break;

  case 46: /* expr: expr '-' expr  */
#line 332 "ircd_parser.y"
                                { 
			(yyval.num) = (yyvsp[-2].num) - (yyvsp[0].num);
		}
#line 2534 "ircd_parser.c"
    break;

  case 47: /* expr: expr '*' expr  */
#line 335 "ircd_parser.y"
                                { 
			(yyval.num) = (yyvsp[-2].num) * (yyvsp[0].num);
		}
#line 2542 "ircd_parser.c"
    break;

  case 48: /* expr: expr '/' expr  */
#line 338 "ircd_parser.y"
                                { 
			(yyval.num) = (yyvsp[-2].num) / (yyvsp[0].num);
		}
#line 2550 "ircd_parser.c"
    break;

  case 49: /* expr: '(' expr ')'  */
#line 345 "ircd_parser.y"
                               {
			(yyval.num) = (yyvsp[-1].num);
		}
#line 2558 "ircd_parser.c"
    break;

  case 50: /* $@1: %empty  */
#line 350 "ircd_parser.y"
                {
  if (!permitted(BLOCK_JUPE)) YYERROR;
}
#line 2566 "ircd_parser.c"
    break;

  case 55: /* jupenick: NICK '=' QSTRING ';'  */
#line 356 "ircd_parser.y"
{
  addNickJupes((yyvsp[-1].text));
  MyFree((yyvsp[-1].text));
}
#line 2575 "ircd_parser.c"
    break;

  case 56: /* $@2: %empty  */
#line 362 "ircd_parser.y"
{
  if (!permitted(BLOCK_GENERAL)) YYERROR;
    /* Zero out the vhost addresses, in case they were removed. */
    memset(&VirtualHost_v4.addr, 0, sizeof(VirtualHost_v4.addr));
    memset(&VirtualHost_v6.addr, 0, sizeof(VirtualHost_v6.addr));
}
#line 2586 "ircd_parser.c"
    break;

  case 57: /* generalblock: GENERAL $@2 '{' generalitems '}' ';'  */
#line 367 "ircd_parser.y"
                           {
  if (localConf.name == NULL)
    parse_error("Your General block must contain a name.");
  if (localConf.numeric == 0)
    parse_error("Your General block must contain a numeric (between 1 and 4095).");
  MyFree(ircd_tls_keyfile);
  MyFree(ircd_tls_certfile);
  if (tls_certfile && !tls_keyfile)
  {
    parse_error("General block has tls certfile but no tls keyfile; disabling TLS");
    MyFree(tls_certfile);
  }
  else if (tls_keyfile && !tls_certfile)
  {
    parse_error("General block has tls keyfile but no tls certfile; disabling TLS");
    MyFree(tls_keyfile);
  }
  else if (tls_certfile && tls_keyfile)
  {
    ircd_tls_certfile = tls_certfile;
    ircd_tls_keyfile = tls_keyfile;
    tls_certfile = NULL;
    tls_keyfile = NULL;
  }
}
#line 2616 "ircd_parser.c"
    break;

  case 68: /* generalnumeric: NUMERIC '=' NUMBER ';'  */
#line 398 "ircd_parser.y"
{
  if (localConf.numeric == 0)
    localConf.numeric = (yyvsp[-1].num);
  else if (localConf.numeric != (yyvsp[-1].num))
    parse_error("Redefinition of server numeric %i (%i)", (yyvsp[-1].num),
    		localConf.numeric);
}
#line 2628 "ircd_parser.c"
    break;

  case 69: /* generalname: NAME '=' QSTRING ';'  */
#line 407 "ircd_parser.y"
{
  if (localConf.name == NULL)
    localConf.name = (yyvsp[-1].text);
  else {
    if (strcmp(localConf.name, (yyvsp[-1].text)))
      parse_error("Redefinition of server name %s (%s)", (yyvsp[-1].text),
                  localConf.name);
    MyFree((yyvsp[-1].text));
  }
}
#line 2643 "ircd_parser.c"
    break;

  case 70: /* generaldesc: DESCRIPTION '=' QSTRING ';'  */
#line 419 "ircd_parser.y"
{
  MyFree(localConf.description);
  localConf.description = (yyvsp[-1].text);
  ircd_strncpy(cli_info(&me), (yyvsp[-1].text), REALLEN);
}
#line 2653 "ircd_parser.c"
    break;

  case 71: /* generalvhost: VHOST '=' QSTRING ';'  */
#line 426 "ircd_parser.y"
{
  struct irc_in_addr addr;
  char *vhost = (yyvsp[-1].text);

  if (!strcmp(vhost, "*")) {
    /* This traditionally meant bind to all interfaces and connect
     * from the default. */
  } else if (!ircd_aton(&addr, vhost))
    parse_error("Invalid virtual host '%s'.", vhost);
  else if (irc_in_addr_is_ipv4(&addr))
    memcpy(&VirtualHost_v4.addr, &addr, sizeof(addr));
  else
    memcpy(&VirtualHost_v6.addr, &addr, sizeof(addr));
  MyFree(vhost);
}
#line 2673 "ircd_parser.c"
    break;

  case 72: /* generaldnsvhost: DNS VHOST '=' address_family QSTRING ';'  */
#line 443 "ircd_parser.y"
{
  struct irc_in_addr addr;
  int families = (yyvsp[-2].num);
  char *vhost = (yyvsp[-1].text);

  if (!strcmp(vhost, "*")) {
    /* Let the operating system assign the default. */
  } else if (!ircd_aton(&addr, vhost))
    parse_error("Invalid DNS virtual host '%s'.", vhost);
  else
  {
    if ((families & USE_IPV4)
        || (!families && irc_in_addr_is_ipv4(&addr)))
      memcpy(&VirtualHost_dns_v4.addr, &addr, sizeof(addr));
    if ((families & USE_IPV6)
        || (!families && !irc_in_addr_is_ipv4(&addr)))
      memcpy(&VirtualHost_dns_v6.addr, &addr, sizeof(addr));
  }
  MyFree(vhost);
}
#line 2698 "ircd_parser.c"
    break;

  case 73: /* generaldnsserver: DNS SERVER '=' QSTRING ';'  */
#line 465 "ircd_parser.y"
{
  char *server = (yyvsp[-1].text);

  add_nameserver(server);
  MyFree(server);
}
#line 2709 "ircd_parser.c"
    break;

  case 74: /* generaltlscertfile: TLS CERTFILE '=' QSTRING ';'  */
#line 473 "ircd_parser.y"
{
  tls_certfile = (yyvsp[-1].text);
}
#line 2717 "ircd_parser.c"
    break;

  case 75: /* generaltlskeyfile: TLS KEYFILE '=' QSTRING ';'  */
#line 478 "ircd_parser.y"
{
  tls_keyfile = (yyvsp[-1].text);
}
#line 2725 "ircd_parser.c"
    break;

  case 76: /* $@3: %empty  */
#line 483 "ircd_parser.y"
{
  if (!permitted(BLOCK_ADMIN)) YYERROR;
  MyFree(localConf.location1);
  MyFree(localConf.location2);
  MyFree(localConf.contact);
  localConf.location1 = localConf.location2 = localConf.contact = NULL;
}
#line 2737 "ircd_parser.c"
    break;

  case 77: /* adminblock: ADMIN $@3 '{' adminitems '}' ';'  */
#line 491 "ircd_parser.y"
{
  if (localConf.location1 == NULL)
    DupString(localConf.location1, "");
  if (localConf.location2 == NULL)
    DupString(localConf.location2, "");
  if (localConf.contact == NULL)
    DupString(localConf.contact, "");
}
#line 2750 "ircd_parser.c"
    break;

  case 82: /* adminlocation: LOCATION '=' QSTRING ';'  */
#line 502 "ircd_parser.y"
{
  if (localConf.location1 == NULL)
    localConf.location1 = (yyvsp[-1].text);
  else if (localConf.location2 == NULL)
    localConf.location2 = (yyvsp[-1].text);
  else /* Otherwise just drop it. -A1kmm */
    MyFree((yyvsp[-1].text));
}
#line 2763 "ircd_parser.c"
    break;

  case 83: /* admincontact: CONTACT '=' QSTRING ';'  */
#line 511 "ircd_parser.y"
{
 MyFree(localConf.contact);
 localConf.contact = (yyvsp[-1].text);
}
#line 2772 "ircd_parser.c"
    break;

  case 84: /* $@4: %empty  */
#line 516 "ircd_parser.y"
                  {
  if (!permitted(BLOCK_CLASS)) YYERROR;
  tping = 90;
}
#line 2781 "ircd_parser.c"
    break;

  case 85: /* classblock: CLASS $@4 '{' classitems '}' ';'  */
#line 520 "ircd_parser.y"
{
  if (name != NULL)
  {
    struct ConnectionClass *c_class;
    add_class(name, tping, tconn, maxflood, maxlinks, sendq);
    c_class = find_class(name);
    MyFree(c_class->default_umode);
    c_class->default_umode = pass;
    memcpy(&c_class->privs, &privs, sizeof(c_class->privs));
    memcpy(&c_class->privs_dirty, &privs_dirty, sizeof(c_class->privs_dirty));
  }
  else {
   if (pass) MyFree(pass);
   parse_error("Missing name in class block");
  }
  name = NULL;
  pass = NULL;
  tconn = 0;
  maxflood = 0;
  maxlinks = 0;
  sendq = 0;
  memset(&privs, 0, sizeof(privs));
  memset(&privs_dirty, 0, sizeof(privs_dirty));
}
#line 2810 "ircd_parser.c"
    break;

  case 96: /* classname: NAME '=' QSTRING ';'  */
#line 548 "ircd_parser.y"
{
  MyFree(name);
  name = (yyvsp[-1].text);
}
#line 2819 "ircd_parser.c"
    break;

  case 97: /* classpingfreq: PINGFREQ '=' timespec ';'  */
#line 553 "ircd_parser.y"
{
  tping = (yyvsp[-1].num);
}
#line 2827 "ircd_parser.c"
    break;

  case 98: /* classconnfreq: CONNECTFREQ '=' timespec ';'  */
#line 557 "ircd_parser.y"
{
  tconn = (yyvsp[-1].num);
}
#line 2835 "ircd_parser.c"
    break;

  case 99: /* classmaxflood: MAXFLOOD '=' sizespec ';'  */
#line 561 "ircd_parser.y"
{
  maxflood = (yyvsp[-1].num);
}
#line 2843 "ircd_parser.c"
    break;

  case 100: /* classmaxlinks: MAXLINKS '=' expr ';'  */
#line 565 "ircd_parser.y"
{
  maxlinks = (yyvsp[-1].num);
}
#line 2851 "ircd_parser.c"
    break;

  case 101: /* classsendq: SENDQ '=' sizespec ';'  */
#line 569 "ircd_parser.y"
{
  sendq = (yyvsp[-1].num);
}
#line 2859 "ircd_parser.c"
    break;

  case 102: /* classusermode: USERMODE '=' QSTRING ';'  */
#line 573 "ircd_parser.y"
{
  MyFree(pass);
  pass = (yyvsp[-1].text);
}
#line 2868 "ircd_parser.c"
    break;

  case 103: /* $@5: %empty  */
#line 579 "ircd_parser.y"
{
 if (!permitted(BLOCK_CONNECT)) YYERROR;
 flags = CONF_AUTOCONNECT;
 tls_verifypeer = 0;
 tls_systemca = LISTENER_TLS_SYSTEMCA_DEFAULT;
 MyFree(tls_cacertfile);
 tls_cacertfile = NULL;
 MyFree(tls_cacertdir);
 tls_cacertdir = NULL;
}
#line 2883 "ircd_parser.c"
    break;

  case 104: /* connectblock: CONNECT $@5 '{' connectitems '}' ';'  */
#line 589 "ircd_parser.y"
{
 struct ConfItem *aconf = NULL;
 if (name == NULL)
  parse_error("Missing name in connect block");
 else if (pass == NULL)
  parse_error("Missing password in connect block");
 else if (strlen(pass) > PASSWDLEN)
  parse_error("Password too long in connect block");
 else if (host == NULL)
  parse_error("Missing host in connect block");
 else if (strchr(host, '*') || strchr(host, '?'))
  parse_error("Invalid host '%s' in connect block", host);
 else if (c_class == NULL)
  parse_error("Missing or non-existent class in connect block");
 else {
   aconf = make_conf(CONF_SERVER);
   aconf->name = name;
   aconf->origin_name = origin;
   aconf->passwd = pass;
   aconf->conn_class = c_class;
   aconf->address.port = port;
   aconf->host = host;
   aconf->tls_ciphers = tls_ciphers;
   aconf->tls_fingerprint = tls_fingerprint;
   aconf->tls_cacertfile = tls_cacertfile;
   aconf->tls_cacertdir = tls_cacertdir;
   aconf->tls_verifypeer = tls_verifypeer;
   aconf->tls_systemca = tls_systemca;
   tls_cacertfile = tls_cacertdir = NULL;
   /* If the user specified a hub allowance, but not maximum links,
    * allow an effectively unlimited number of hops.
    */
   aconf->maximum = (hub_limit != NULL && maxlinks == 0) ? 65535 : maxlinks;
   aconf->hub_limit = hub_limit;
   aconf->flags = flags;
   lookup_confhost(aconf);
 }
 if (!aconf) {
   MyFree(name);
   MyFree(pass);
   MyFree(host);
   MyFree(origin);
   MyFree(hub_limit);
   MyFree(tls_ciphers);
   MyFree(tls_fingerprint);
   MyFree(tls_cacertfile);
   MyFree(tls_cacertdir);
 }
 name = pass = host = origin = hub_limit = NULL;
 tls_ciphers = tls_fingerprint = NULL;
 tls_cacertfile = tls_cacertdir = NULL;
 tls_verifypeer = 0;
 tls_systemca = LISTENER_TLS_SYSTEMCA_DEFAULT;
 c_class = NULL;
 port = flags = maxlinks = 0;
}
#line 2944 "ircd_parser.c"
    break;

  case 125: /* connectname: NAME '=' QSTRING ';'  */
#line 652 "ircd_parser.y"
{
 MyFree(name);
 name = (yyvsp[-1].text);
}
#line 2953 "ircd_parser.c"
    break;

  case 126: /* connectpass: PASS '=' QSTRING ';'  */
#line 657 "ircd_parser.y"
{
 MyFree(pass);
 pass = (yyvsp[-1].text);
}
#line 2962 "ircd_parser.c"
    break;

  case 127: /* connectclass: CLASS '=' QSTRING ';'  */
#line 662 "ircd_parser.y"
{
 c_class = find_class((yyvsp[-1].text));
 if (!c_class)
  parse_error("No such connection class '%s' for Connect block", (yyvsp[-1].text));
 MyFree((yyvsp[-1].text));
}
#line 2973 "ircd_parser.c"
    break;

  case 128: /* connecthost: HOST '=' QSTRING ';'  */
#line 669 "ircd_parser.y"
{
 MyFree(host);
 host = (yyvsp[-1].text);
}
#line 2982 "ircd_parser.c"
    break;

  case 129: /* connectport: PORT '=' NUMBER ';'  */
#line 674 "ircd_parser.y"
{
 port = (yyvsp[-1].num);
}
#line 2990 "ircd_parser.c"
    break;

  case 130: /* connectvhost: VHOST '=' QSTRING ';'  */
#line 678 "ircd_parser.y"
{
 MyFree(origin);
 origin = (yyvsp[-1].text);
}
#line 2999 "ircd_parser.c"
    break;

  case 131: /* connectleaf: LEAF ';'  */
#line 683 "ircd_parser.y"
{
 maxlinks = 0;
}
#line 3007 "ircd_parser.c"
    break;

  case 132: /* connecthub: HUB ';'  */
#line 687 "ircd_parser.y"
{
 MyFree(hub_limit);
 DupString(hub_limit, "*");
}
#line 3016 "ircd_parser.c"
    break;

  case 133: /* connecthublimit: HUB '=' QSTRING ';'  */
#line 692 "ircd_parser.y"
{
 MyFree(hub_limit);
 hub_limit = (yyvsp[-1].text);
}
#line 3025 "ircd_parser.c"
    break;

  case 134: /* connectmaxhops: MAXHOPS '=' expr ';'  */
#line 697 "ircd_parser.y"
{
  maxlinks = (yyvsp[-1].num);
}
#line 3033 "ircd_parser.c"
    break;

  case 135: /* connectauto: AUTOCONNECT '=' YES ';'  */
#line 700 "ircd_parser.y"
                                     { flags |= CONF_AUTOCONNECT; }
#line 3039 "ircd_parser.c"
    break;

  case 136: /* connectauto: AUTOCONNECT '=' NO ';'  */
#line 701 "ircd_parser.y"
                          { flags &= ~CONF_AUTOCONNECT; }
#line 3045 "ircd_parser.c"
    break;

  case 137: /* connecttls: TLS '=' YES ';'  */
#line 703 "ircd_parser.y"
{
  flags |= CONF_CONNECT_TLS;
}
#line 3053 "ircd_parser.c"
    break;

  case 138: /* connecttls: TLS '=' NO ';'  */
#line 707 "ircd_parser.y"
{
  flags &= ~CONF_CONNECT_TLS;
}
#line 3061 "ircd_parser.c"
    break;

  case 139: /* $@6: %empty  */
#line 711 "ircd_parser.y"
                    {
  if (!permitted(BLOCK_UWORLD)) YYERROR;
}
#line 3069 "ircd_parser.c"
    break;

  case 145: /* uworldname: NAME '=' QSTRING ';'  */
#line 717 "ircd_parser.y"
{
  make_conf(CONF_UWORLD)->host = (yyvsp[-1].text);
}
#line 3077 "ircd_parser.c"
    break;

  case 146: /* uworldoper: OPER '=' QSTRING ';'  */
#line 721 "ircd_parser.y"
{
  struct ConfItem *conf = make_conf(CONF_UWORLD);
  conf->host = (yyvsp[-1].text);
  conf->flags = CONF_UWORLD_OPER;
}
#line 3087 "ircd_parser.c"
    break;

  case 147: /* $@7: %empty  */
#line 727 "ircd_parser.y"
                {
  if (!permitted(BLOCK_OPER)) YYERROR;
}
#line 3095 "ircd_parser.c"
    break;

  case 148: /* operblock: OPER $@7 '{' operitems '}' ';'  */
#line 729 "ircd_parser.y"
                        {
  struct ConfItem *aconf = NULL;
  struct SLink *link;

  if (name == NULL)
    parse_error("Missing name in operator block");
  else if (pass == NULL)
    parse_error("Missing password in operator block");
  /* Do not check password length because it may be crypted. */
  else if (hosts == NULL)
    parse_error("Missing host(s) in operator block");
  else if (c_class == NULL)
    parse_error("Invalid or missing class in operator block");
  else if (!FlagHas(&privs_dirty, PRIV_PROPAGATE)
           && !FlagHas(&c_class->privs_dirty, PRIV_PROPAGATE))
    parse_error("Operator block for %s and class %s have no LOCAL setting", name, c_class->cc_name);
  else for (link = hosts; link != NULL; link = link->next) {
    aconf = make_conf(CONF_OPERATOR);
    DupString(aconf->name, name);
    DupString(aconf->passwd, pass);
    conf_parse_userhost(aconf, link->value.cp);
    aconf->conn_class = c_class;
    memcpy(&aconf->privs, &privs, sizeof(aconf->privs));
    memcpy(&aconf->privs_dirty, &privs_dirty, sizeof(aconf->privs_dirty));
    if (tls_fingerprint)
    {
      aconf->tls_fingerprint = tls_fingerprint;
      tls_fingerprint = NULL;
    }
  }
  MyFree(name);
  MyFree(pass);
  MyFree(tls_fingerprint);
  free_slist(&hosts);
  name = pass = NULL;
  c_class = NULL;
  memset(&privs, 0, sizeof(privs));
  memset(&privs_dirty, 0, sizeof(privs_dirty));
}
#line 3139 "ircd_parser.c"
    break;

  case 157: /* opername: NAME '=' QSTRING ';'  */
#line 772 "ircd_parser.y"
{
  MyFree(name);
  name = (yyvsp[-1].text);
}
#line 3148 "ircd_parser.c"
    break;

  case 158: /* operpass: PASS '=' QSTRING ';'  */
#line 777 "ircd_parser.y"
{
  MyFree(pass);
  pass = (yyvsp[-1].text);
}
#line 3157 "ircd_parser.c"
    break;

  case 159: /* operhost: HOST '=' QSTRING ';'  */
#line 782 "ircd_parser.y"
{
 struct SLink *link;
 link = make_link();
 link->value.cp = (yyvsp[-1].text);
 link->next = hosts;
 hosts = link;
}
#line 3169 "ircd_parser.c"
    break;

  case 160: /* operclass: CLASS '=' QSTRING ';'  */
#line 790 "ircd_parser.y"
{
 c_class = find_class((yyvsp[-1].text));
 if (!c_class)
  parse_error("No such connection class '%s' for Operator block", (yyvsp[-1].text));
 MyFree((yyvsp[-1].text));
}
#line 3180 "ircd_parser.c"
    break;

  case 161: /* priv: privtype '=' yesorno ';'  */
#line 798 "ircd_parser.y"
{
  FlagSet(&privs_dirty, (yyvsp[-3].num));
  if (((yyvsp[-1].num) == 1) ^ invert)
    FlagSet(&privs, (yyvsp[-3].num));
  else
    FlagClr(&privs, (yyvsp[-3].num));
  invert = 0;
}
#line 3193 "ircd_parser.c"
    break;

  case 162: /* privtype: TPRIV_CHAN_LIMIT  */
#line 807 "ircd_parser.y"
                           { (yyval.num) = PRIV_CHAN_LIMIT; }
#line 3199 "ircd_parser.c"
    break;

  case 163: /* privtype: TPRIV_MODE_LCHAN  */
#line 808 "ircd_parser.y"
                           { (yyval.num) = PRIV_MODE_LCHAN; }
#line 3205 "ircd_parser.c"
    break;

  case 164: /* privtype: TPRIV_DEOP_LCHAN  */
#line 809 "ircd_parser.y"
                           { (yyval.num) = PRIV_DEOP_LCHAN; }
#line 3211 "ircd_parser.c"
    break;

  case 165: /* privtype: TPRIV_WALK_LCHAN  */
#line 810 "ircd_parser.y"
                           { (yyval.num) = PRIV_WALK_LCHAN; }
#line 3217 "ircd_parser.c"
    break;

  case 166: /* privtype: KILL  */
#line 811 "ircd_parser.y"
               { (yyval.num) = PRIV_KILL; }
#line 3223 "ircd_parser.c"
    break;

  case 167: /* privtype: TPRIV_LOCAL_KILL  */
#line 812 "ircd_parser.y"
                           { (yyval.num) = PRIV_LOCAL_KILL; }
#line 3229 "ircd_parser.c"
    break;

  case 168: /* privtype: TPRIV_REHASH  */
#line 813 "ircd_parser.y"
                       { (yyval.num) = PRIV_REHASH; }
#line 3235 "ircd_parser.c"
    break;

  case 169: /* privtype: TPRIV_RESTART  */
#line 814 "ircd_parser.y"
                        { (yyval.num) = PRIV_RESTART; }
#line 3241 "ircd_parser.c"
    break;

  case 170: /* privtype: TPRIV_DIE  */
#line 815 "ircd_parser.y"
                    { (yyval.num) = PRIV_DIE; }
#line 3247 "ircd_parser.c"
    break;

  case 171: /* privtype: TPRIV_GLINE  */
#line 816 "ircd_parser.y"
                      { (yyval.num) = PRIV_GLINE; }
#line 3253 "ircd_parser.c"
    break;

  case 172: /* privtype: TPRIV_LOCAL_GLINE  */
#line 817 "ircd_parser.y"
                            { (yyval.num) = PRIV_LOCAL_GLINE; }
#line 3259 "ircd_parser.c"
    break;

  case 173: /* privtype: JUPE  */
#line 818 "ircd_parser.y"
               { (yyval.num) = PRIV_JUPE; }
#line 3265 "ircd_parser.c"
    break;

  case 174: /* privtype: TPRIV_LOCAL_JUPE  */
#line 819 "ircd_parser.y"
                           { (yyval.num) = PRIV_LOCAL_JUPE; }
#line 3271 "ircd_parser.c"
    break;

  case 175: /* privtype: TPRIV_LOCAL_OPMODE  */
#line 820 "ircd_parser.y"
                             { (yyval.num) = PRIV_LOCAL_OPMODE; }
#line 3277 "ircd_parser.c"
    break;

  case 176: /* privtype: TPRIV_OPMODE  */
#line 821 "ircd_parser.y"
                       { (yyval.num) = PRIV_OPMODE; }
#line 3283 "ircd_parser.c"
    break;

  case 177: /* privtype: TPRIV_SET  */
#line 822 "ircd_parser.y"
                    { (yyval.num) = PRIV_SET; }
#line 3289 "ircd_parser.c"
    break;

  case 178: /* privtype: TPRIV_WHOX  */
#line 823 "ircd_parser.y"
                     { (yyval.num) = PRIV_WHOX; }
#line 3295 "ircd_parser.c"
    break;

  case 179: /* privtype: TPRIV_BADCHAN  */
#line 824 "ircd_parser.y"
                        { (yyval.num) = PRIV_BADCHAN; }
#line 3301 "ircd_parser.c"
    break;

  case 180: /* privtype: TPRIV_LOCAL_BADCHAN  */
#line 825 "ircd_parser.y"
                              { (yyval.num) = PRIV_LOCAL_BADCHAN; }
#line 3307 "ircd_parser.c"
    break;

  case 181: /* privtype: TPRIV_SEE_CHAN  */
#line 826 "ircd_parser.y"
                         { (yyval.num) = PRIV_SEE_CHAN; }
#line 3313 "ircd_parser.c"
    break;

  case 182: /* privtype: TPRIV_SHOW_INVIS  */
#line 827 "ircd_parser.y"
                           { (yyval.num) = PRIV_SHOW_INVIS; }
#line 3319 "ircd_parser.c"
    break;

  case 183: /* privtype: TPRIV_SHOW_ALL_INVIS  */
#line 828 "ircd_parser.y"
                               { (yyval.num) = PRIV_SHOW_ALL_INVIS; }
#line 3325 "ircd_parser.c"
    break;

  case 184: /* privtype: TPRIV_PROPAGATE  */
#line 829 "ircd_parser.y"
                          { (yyval.num) = PRIV_PROPAGATE; }
#line 3331 "ircd_parser.c"
    break;

  case 185: /* privtype: TPRIV_UNLIMIT_QUERY  */
#line 830 "ircd_parser.y"
                              { (yyval.num) = PRIV_UNLIMIT_QUERY; }
#line 3337 "ircd_parser.c"
    break;

  case 186: /* privtype: TPRIV_DISPLAY  */
#line 831 "ircd_parser.y"
                        { (yyval.num) = PRIV_DISPLAY; }
#line 3343 "ircd_parser.c"
    break;

  case 187: /* privtype: TPRIV_SEE_OPERS  */
#line 832 "ircd_parser.y"
                          { (yyval.num) = PRIV_SEE_OPERS; }
#line 3349 "ircd_parser.c"
    break;

  case 188: /* privtype: TPRIV_WIDE_GLINE  */
#line 833 "ircd_parser.y"
                           { (yyval.num) = PRIV_WIDE_GLINE; }
#line 3355 "ircd_parser.c"
    break;

  case 189: /* privtype: TPRIV_LIST_CHAN  */
#line 834 "ircd_parser.y"
                          { (yyval.num) = PRIV_LIST_CHAN; }
#line 3361 "ircd_parser.c"
    break;

  case 190: /* privtype: LOCAL  */
#line 835 "ircd_parser.y"
                { (yyval.num) = PRIV_PROPAGATE; invert = 1; }
#line 3367 "ircd_parser.c"
    break;

  case 191: /* privtype: TPRIV_FORCE_OPMODE  */
#line 836 "ircd_parser.y"
                             { (yyval.num) = PRIV_FORCE_OPMODE; }
#line 3373 "ircd_parser.c"
    break;

  case 192: /* privtype: TPRIV_FORCE_LOCAL_OPMODE  */
#line 837 "ircd_parser.y"
                                   { (yyval.num) = PRIV_FORCE_LOCAL_OPMODE; }
#line 3379 "ircd_parser.c"
    break;

  case 193: /* privtype: TPRIV_APASS_OPMODE  */
#line 838 "ircd_parser.y"
                              { (yyval.num) = PRIV_APASS_OPMODE; }
#line 3385 "ircd_parser.c"
    break;

  case 194: /* privtype: TPRIV_CHECK  */
#line 839 "ircd_parser.y"
                       { (yyval.num) = PRIV_CHECK; }
#line 3391 "ircd_parser.c"
    break;

  case 195: /* privtype: TPRIV_XTRA_OPER  */
#line 840 "ircd_parser.y"
                           { (yyval.num) = PRIV_XTRA_OPER; }
#line 3397 "ircd_parser.c"
    break;

  case 196: /* privtype: TPRIV_PARANOID  */
#line 841 "ircd_parser.y"
                          { (yyval.num) = PRIV_PARANOID; }
#line 3403 "ircd_parser.c"
    break;

  case 197: /* yesorno: YES  */
#line 843 "ircd_parser.y"
             { (yyval.num) = 1; }
#line 3409 "ircd_parser.c"
    break;

  case 198: /* yesorno: NO  */
#line 843 "ircd_parser.y"
                              { (yyval.num) = 0; }
#line 3415 "ircd_parser.c"
    break;

  case 199: /* tlsfingerprint: TLS FINGERPRINT '=' QSTRING ';'  */
#line 846 "ircd_parser.y"
{
  MyFree(tls_fingerprint);
  tls_fingerprint = (yyvsp[-1].text);
}
#line 3424 "ircd_parser.c"
    break;

  case 200: /* tlsciphers: TLS CIPHERS '=' QSTRING ';'  */
#line 851 "ircd_parser.y"
{
  MyFree(tls_ciphers);
  tls_ciphers = (yyvsp[-1].text);
}
#line 3433 "ircd_parser.c"
    break;

  case 201: /* tlscertfile: TLS CACERTFILE '=' QSTRING ';'  */
#line 856 "ircd_parser.y"
{
  MyFree(tls_cacertfile);
  tls_cacertfile = (yyvsp[-1].text);
}
#line 3442 "ircd_parser.c"
    break;

  case 202: /* tlscertdir: TLS CACERTDIR '=' QSTRING ';'  */
#line 861 "ircd_parser.y"
{
  MyFree(tls_cacertdir);
  tls_cacertdir = (yyvsp[-1].text);
}
#line 3451 "ircd_parser.c"
    break;

  case 203: /* tlsverifypeer: TLS VERIFYPEER '=' YES ';'  */
#line 865 "ircd_parser.y"
                                          { tls_verifypeer = 1; }
#line 3457 "ircd_parser.c"
    break;

  case 204: /* tlsverifypeer: TLS VERIFYPEER '=' NO ';'  */
#line 866 "ircd_parser.y"
                            { tls_verifypeer = 0; }
#line 3463 "ircd_parser.c"
    break;

  case 205: /* tlssystemca: TLS SYSTEMCA '=' YES ';'  */
#line 867 "ircd_parser.y"
                                      { tls_systemca = 1; }
#line 3469 "ircd_parser.c"
    break;

  case 206: /* tlssystemca: TLS SYSTEMCA '=' NO ';'  */
#line 868 "ircd_parser.y"
                          { tls_systemca = 0; }
#line 3475 "ircd_parser.c"
    break;

  case 207: /* address_family: %empty  */
#line 874 "ircd_parser.y"
               { (yyval.num) = 0; }
#line 3481 "ircd_parser.c"
    break;

  case 208: /* address_family: TOK_IPV4  */
#line 875 "ircd_parser.y"
               { (yyval.num) = USE_IPV4; }
#line 3487 "ircd_parser.c"
    break;

  case 209: /* address_family: TOK_IPV6  */
#line 876 "ircd_parser.y"
               { (yyval.num) = USE_IPV6; }
#line 3493 "ircd_parser.c"
    break;

  case 210: /* address_family: TOK_IPV4 TOK_IPV6  */
#line 877 "ircd_parser.y"
                        { (yyval.num) = USE_IPV4 | USE_IPV6; }
#line 3499 "ircd_parser.c"
    break;

  case 211: /* address_family: TOK_IPV6 TOK_IPV4  */
#line 878 "ircd_parser.y"
                        { (yyval.num) = USE_IPV6 | USE_IPV4; }
#line 3505 "ircd_parser.c"
    break;

  case 212: /* $@8: %empty  */
#line 882 "ircd_parser.y"
                {
  if (!permitted(BLOCK_PORT)) YYERROR;
  tls_verifypeer = 0;
  tls_systemca = LISTENER_TLS_SYSTEMCA_DEFAULT;
  MyFree(tls_cacertfile);
  tls_cacertfile = NULL;
  MyFree(tls_cacertdir);
  tls_cacertdir = NULL;
}
#line 3519 "ircd_parser.c"
    break;

  case 213: /* portblock: PORT $@8 '{' portitems '}' ';'  */
#line 890 "ircd_parser.y"
                        {
  struct ListenerFlags flags_here;
  struct SLink *link;
  if (hosts == NULL) {
    struct SLink *link;
    link = make_link();
    DupString(link->value.cp, "*");
    link->flags = 0;
    link->next = hosts;
    hosts = link;
  }
  if (!FlagHas(&listen_flags, LISTEN_TLS)) {
    MyFree(tls_ciphers);
    MyFree(tls_cacertfile);
    MyFree(tls_cacertdir);
  }
  for (link = hosts; link != NULL; link = link->next) {
    memcpy(&flags_here, &listen_flags, sizeof(flags_here));
    if (FlagHas(&flags_here, LISTEN_CLOUDFLARE)
        && !FlagHas(&flags_here, LISTEN_WEBSOCKET)) {
      parse_error("Port %d has cloudflare = yes but is not a websocket port", port);
      break;
    }
    switch (link->flags & (USE_IPV4 | USE_IPV6)) {
    case USE_IPV4:
      FlagSet(&flags_here, LISTEN_IPV4);
      break;
    case USE_IPV6:
      FlagSet(&flags_here, LISTEN_IPV6);
      break;
    default: /* 0 or USE_IPV4|USE_IPV6 */
      FlagSet(&flags_here, LISTEN_IPV4);
      FlagSet(&flags_here, LISTEN_IPV6);
      break;
    }
    if (link->flags & 65535)
      port = link->flags & 65535;
    add_listener(port, link->value.cp, pass, tls_ciphers,
                 tls_cacertfile, tls_cacertdir, tls_verifypeer, tls_systemca,
                 &flags_here);
  }
  free_slist(&hosts);
  MyFree(pass);
  MyFree(tls_ciphers);
  MyFree(tls_cacertfile);
  MyFree(tls_cacertdir);
  tls_ciphers = NULL;
  tls_cacertfile = tls_cacertdir = NULL;
  tls_verifypeer = 0;
  tls_systemca = LISTENER_TLS_SYSTEMCA_DEFAULT;
  memset(&listen_flags, 0, sizeof(listen_flags));
  pass = NULL;
  port = 0;
}
#line 3578 "ircd_parser.c"
    break;

  case 232: /* portnumber: PORT '=' address_family NUMBER ';'  */
#line 949 "ircd_parser.y"
{
  if ((yyvsp[-1].num) < 1 || (yyvsp[-1].num) > 65535) {
    parse_error("Port %d is out of range", port);
  } else if (FlagHas(&listen_flags, LISTEN_WEBIRC)
             && FlagHas(&listen_flags, LISTEN_SERVER)) {
    parse_error("Port %d cannot be both WEBIRC and SERVER", port);
  } else {
    port = (yyvsp[-2].num) | (yyvsp[-1].num);
    if (hosts && (0 == (hosts->flags & 65535)))
      hosts->flags = (hosts->flags & ~65535) | port;
  }
}
#line 3595 "ircd_parser.c"
    break;

  case 233: /* portvhost: VHOST '=' address_family QSTRING ';'  */
#line 963 "ircd_parser.y"
{
  struct SLink *link;
  link = make_link();
  link->value.cp = (yyvsp[-1].text);
  link->flags = (yyvsp[-2].num) | port;
  link->next = hosts;
  hosts = link;
}
#line 3608 "ircd_parser.c"
    break;

  case 234: /* portvhostnumber: VHOST '=' address_family QSTRING NUMBER ';'  */
#line 973 "ircd_parser.y"
{
  if ((yyvsp[-1].num) < 1 || (yyvsp[-1].num) > 65535) {
    parse_error("Port %d is out of range", port);
  } else {
    struct SLink *link;
    link = make_link();
    link->value.cp = (yyvsp[-2].text);
    link->flags = (yyvsp[-3].num) | (yyvsp[-1].num);
    link->next = hosts;
    hosts = link;
  }
}
#line 3625 "ircd_parser.c"
    break;

  case 235: /* portmask: MASK '=' QSTRING ';'  */
#line 987 "ircd_parser.y"
{
  MyFree(pass);
  pass = (yyvsp[-1].text);
}
#line 3634 "ircd_parser.c"
    break;

  case 236: /* portserver: SERVER '=' YES ';'  */
#line 993 "ircd_parser.y"
{
  FlagSet(&listen_flags, LISTEN_SERVER);
}
#line 3642 "ircd_parser.c"
    break;

  case 237: /* portserver: SERVER '=' NO ';'  */
#line 996 "ircd_parser.y"
{
  FlagClr(&listen_flags, LISTEN_SERVER);
}
#line 3650 "ircd_parser.c"
    break;

  case 238: /* portwebsocket: WEBSOCKET '=' YES ';'  */
#line 1001 "ircd_parser.y"
{
  FlagSet(&listen_flags, LISTEN_WEBSOCKET);
}
#line 3658 "ircd_parser.c"
    break;

  case 239: /* portwebsocket: WEBSOCKET '=' NO ';'  */
#line 1004 "ircd_parser.y"
{
  FlagClr(&listen_flags, LISTEN_WEBSOCKET);
}
#line 3666 "ircd_parser.c"
    break;

  case 240: /* porthidden: HIDDEN '=' YES ';'  */
#line 1009 "ircd_parser.y"
{
  FlagSet(&listen_flags, LISTEN_HIDDEN);
}
#line 3674 "ircd_parser.c"
    break;

  case 241: /* porthidden: HIDDEN '=' NO ';'  */
#line 1012 "ircd_parser.y"
{
  FlagClr(&listen_flags, LISTEN_HIDDEN);
}
#line 3682 "ircd_parser.c"
    break;

  case 242: /* portwebirc: WEBIRC '=' YES ';'  */
#line 1017 "ircd_parser.y"
{
  FlagSet(&listen_flags, LISTEN_WEBIRC);
}
#line 3690 "ircd_parser.c"
    break;

  case 243: /* portwebirc: WEBIRC '=' NO ';'  */
#line 1020 "ircd_parser.y"
{
  FlagClr(&listen_flags, LISTEN_WEBIRC);
}
#line 3698 "ircd_parser.c"
    break;

  case 244: /* porttls: TLS '=' YES ';'  */
#line 1025 "ircd_parser.y"
{
  FlagSet(&listen_flags, LISTEN_TLS);
}
#line 3706 "ircd_parser.c"
    break;

  case 245: /* porttls: TLS '=' NO ';'  */
#line 1028 "ircd_parser.y"
{
  FlagClr(&listen_flags, LISTEN_TLS);
}
#line 3714 "ircd_parser.c"
    break;

  case 246: /* portcloudflare: CLOUDFLARE '=' YES ';'  */
#line 1033 "ircd_parser.y"
{
  FlagSet(&listen_flags, LISTEN_CLOUDFLARE);
}
#line 3722 "ircd_parser.c"
    break;

  case 247: /* portcloudflare: CLOUDFLARE '=' NO ';'  */
#line 1036 "ircd_parser.y"
{
  FlagClr(&listen_flags, LISTEN_CLOUDFLARE);
}
#line 3730 "ircd_parser.c"
    break;

  case 248: /* portcloak: CLOAK '=' YES ';'  */
#line 1041 "ircd_parser.y"
{
  FlagSet(&listen_flags, LISTEN_CLOAK);
}
#line 3738 "ircd_parser.c"
    break;

  case 249: /* portcloak: CLOAK '=' NO ';'  */
#line 1044 "ircd_parser.y"
{
  FlagClr(&listen_flags, LISTEN_CLOAK);
}
#line 3746 "ircd_parser.c"
    break;

  case 250: /* $@9: %empty  */
#line 1049 "ircd_parser.y"
{
  if (!permitted(BLOCK_CLIENT)) YYERROR;
  maxlinks = 65535;
  port = 0;
}
#line 3756 "ircd_parser.c"
    break;

  case 251: /* clientblock: CLIENT $@9 '{' clientitems '}' ';'  */
#line 1055 "ircd_parser.y"
{
  struct ConfItem *aconf = 0;
  struct irc_in_addr addr;
  unsigned char addrbits = 0;

  if (!c_class)
    parse_error("Invalid or missing class in Client block");
  else if (pass && strlen(pass) > PASSWDLEN)
    parse_error("Password too long in connect block");
  else if (ip && !ipmask_parse(ip, &addr, &addrbits))
    parse_error("Invalid IP address %s in Client block", ip);
  else {
    aconf = make_conf(CONF_CLIENT);
    aconf->username = username;
    aconf->host = host;
    if (ip)
      memcpy(&aconf->address.addr, &addr, sizeof(aconf->address.addr));
    else
      memset(&aconf->address.addr, 0, sizeof(aconf->address.addr));
    aconf->address.port = port;
    aconf->addrbits = addrbits;
    aconf->name = ip;
    aconf->conn_class = c_class;
    aconf->maximum = maxlinks;
    aconf->passwd = pass;
  }
  if (!aconf) {
    MyFree(username);
    MyFree(host);
    MyFree(ip);
    MyFree(pass);
  }
  if (username)
    DoIdentLookups = 1;
  host = NULL;
  username = NULL;
  c_class = NULL;
  maxlinks = 0;
  ip = NULL;
  pass = NULL;
  port = 0;
}
#line 3803 "ircd_parser.c"
    break;

  case 261: /* clienthost: HOST '=' QSTRING ';'  */
#line 1100 "ircd_parser.y"
{
  char *sep = strchr((yyvsp[-1].text), '@');
  MyFree(host);
  if (sep) {
    *sep++ = '\0';
    MyFree(username);
    DupString(host, sep);
    username = (yyvsp[-1].text);
  } else {
    host = (yyvsp[-1].text);
  }
}
#line 3820 "ircd_parser.c"
    break;

  case 262: /* clientip: IP '=' QSTRING ';'  */
#line 1113 "ircd_parser.y"
{
  char *sep;
  sep = strchr((yyvsp[-1].text), '@');
  MyFree(ip);
  if (sep) {
    *sep++ = '\0';
    MyFree(username);
    DupString(ip, sep);
    username = (yyvsp[-1].text);
  } else {
    ip = (yyvsp[-1].text);
  }
}
#line 3838 "ircd_parser.c"
    break;

  case 263: /* clientusername: USERNAME '=' QSTRING ';'  */
#line 1127 "ircd_parser.y"
{
  MyFree(username);
  username = (yyvsp[-1].text);
}
#line 3847 "ircd_parser.c"
    break;

  case 264: /* clientclass: CLASS '=' QSTRING ';'  */
#line 1132 "ircd_parser.y"
{
  c_class = find_class((yyvsp[-1].text));
  if (!c_class)
    parse_error("No such connection class '%s' for Client block", (yyvsp[-1].text));
  MyFree((yyvsp[-1].text));
}
#line 3858 "ircd_parser.c"
    break;

  case 265: /* clientpass: PASS '=' QSTRING ';'  */
#line 1139 "ircd_parser.y"
{
  MyFree(pass);
  pass = (yyvsp[-1].text);
}
#line 3867 "ircd_parser.c"
    break;

  case 266: /* clientmaxlinks: MAXLINKS '=' expr ';'  */
#line 1144 "ircd_parser.y"
{
  maxlinks = (yyvsp[-1].num);
}
#line 3875 "ircd_parser.c"
    break;

  case 267: /* clientport: PORT '=' expr ';'  */
#line 1148 "ircd_parser.y"
{
  port = (yyvsp[-1].num);
}
#line 3883 "ircd_parser.c"
    break;

  case 268: /* $@10: %empty  */
#line 1153 "ircd_parser.y"
{
  if (!permitted(BLOCK_KILL)) YYERROR;
  dconf = (struct DenyConf*) MyCalloc(1, sizeof(*dconf));
}
#line 3892 "ircd_parser.c"
    break;

  case 269: /* killblock: KILL $@10 '{' killitems '}' ';'  */
#line 1157 "ircd_parser.y"
{
  if (dconf->usermask || dconf->hostmask ||dconf->realmask) {
    dconf->next = denyConfList;
    denyConfList = dconf;
  }
  else
  {
    MyFree(dconf->usermask);
    MyFree(dconf->hostmask);
    MyFree(dconf->realmask);
    MyFree(dconf->message);
    MyFree(dconf);
    parse_error("Kill block must match on at least one of username, host or realname");
  }
  dconf = NULL;
}
#line 3913 "ircd_parser.c"
    break;

  case 277: /* killuhost: HOST '=' QSTRING ';'  */
#line 1176 "ircd_parser.y"
{
  char *h;
  MyFree(dconf->hostmask);
  MyFree(dconf->usermask);
  if ((h = strchr((yyvsp[-1].text), '@')) == NULL)
  {
    DupString(dconf->usermask, "*");
    dconf->hostmask = (yyvsp[-1].text);
  }
  else
  {
    *h++ = '\0';
    DupString(dconf->hostmask, h);
    dconf->usermask = (yyvsp[-1].text);
  }
  ipmask_parse(dconf->hostmask, &dconf->address, &dconf->bits);
}
#line 3935 "ircd_parser.c"
    break;

  case 278: /* killusername: USERNAME '=' QSTRING ';'  */
#line 1195 "ircd_parser.y"
{
  MyFree(dconf->usermask);
  dconf->usermask = (yyvsp[-1].text);
}
#line 3944 "ircd_parser.c"
    break;

  case 279: /* killreal: REAL '=' QSTRING ';'  */
#line 1201 "ircd_parser.y"
{
 MyFree(dconf->realmask);
 dconf->realmask = (yyvsp[-1].text);
}
#line 3953 "ircd_parser.c"
    break;

  case 280: /* killreason: REASON '=' QSTRING ';'  */
#line 1207 "ircd_parser.y"
{
 dconf->flags &= ~DENY_FLAGS_FILE;
 MyFree(dconf->message);
 dconf->message = (yyvsp[-1].text);
}
#line 3963 "ircd_parser.c"
    break;

  case 281: /* killreasonfile: TFILE '=' QSTRING ';'  */
#line 1214 "ircd_parser.y"
{
 dconf->flags |= DENY_FLAGS_FILE;
 MyFree(dconf->message);
 dconf->message = (yyvsp[-1].text);
}
#line 3973 "ircd_parser.c"
    break;

  case 282: /* $@11: %empty  */
#line 1221 "ircd_parser.y"
{
  if (!permitted(BLOCK_CRULE)) YYERROR;
  tconn = CRULE_AUTO;
}
#line 3982 "ircd_parser.c"
    break;

  case 283: /* cruleblock: CRULE $@11 '{' cruleitems '}' ';'  */
#line 1225 "ircd_parser.y"
{
  struct CRuleNode *node = NULL;
  struct SLink *link;

  if (hosts == NULL)
    parse_error("Missing server(s) in crule block");
  else if (pass == NULL)
    parse_error("Missing rule in crule block");
  else if ((node = crule_parse(pass)) == NULL)
    parse_error("Invalid rule '%s' in crule block", pass);
  else for (link = hosts; link != NULL; link = link->next)
  {
    struct CRuleConf *p = (struct CRuleConf*) MyMalloc(sizeof(*p));
    if (node == NULL)
      node = crule_parse(pass);
    DupString(p->hostmask, link->value.cp);
    DupString(p->rule, pass);
    p->type = tconn;
    p->node = node;
    node = NULL;
    p->next = cruleConfList;
    cruleConfList = p;
  }
  free_slist(&hosts);
  MyFree(pass);
  pass = NULL;
  tconn = 0;
}
#line 4015 "ircd_parser.c"
    break;

  case 289: /* cruleserver: SERVER '=' QSTRING ';'  */
#line 1258 "ircd_parser.y"
{
  struct SLink *link;
  link = make_link();
  link->value.cp = (yyvsp[-1].text);
  link->next = hosts;
  hosts = link;
}
#line 4027 "ircd_parser.c"
    break;

  case 290: /* crulerule: RULE '=' QSTRING ';'  */
#line 1267 "ircd_parser.y"
{
 MyFree(pass);
 pass = (yyvsp[-1].text);
}
#line 4036 "ircd_parser.c"
    break;

  case 291: /* cruleall: ALL '=' YES ';'  */
#line 1273 "ircd_parser.y"
{
 tconn = CRULE_ALL;
}
#line 4044 "ircd_parser.c"
    break;

  case 292: /* cruleall: ALL '=' NO ';'  */
#line 1276 "ircd_parser.y"
{
 tconn = CRULE_AUTO;
}
#line 4052 "ircd_parser.c"
    break;

  case 293: /* $@12: %empty  */
#line 1280 "ircd_parser.y"
                {
  if (!permitted(BLOCK_MOTD)) YYERROR;
}
#line 4060 "ircd_parser.c"
    break;

  case 294: /* motdblock: MOTD $@12 '{' motditems '}' ';'  */
#line 1282 "ircd_parser.y"
                        {
  struct SLink *link;
  if (pass != NULL)
    for (link = hosts; link != NULL; link = link->next)
      motd_add(link->value.cp, pass);
  free_slist(&hosts);
  MyFree(pass);
  pass = NULL;
}
#line 4074 "ircd_parser.c"
    break;

  case 299: /* motdhost: HOST '=' QSTRING ';'  */
#line 1295 "ircd_parser.y"
{
  struct SLink *link;
  link = make_link();
  link->value.cp = (yyvsp[-1].text);
  link->next = hosts;
  hosts = link;
}
#line 4086 "ircd_parser.c"
    break;

  case 300: /* motdfile: TFILE '=' QSTRING ';'  */
#line 1304 "ircd_parser.y"
{
  MyFree(pass);
  pass = (yyvsp[-1].text);
}
#line 4095 "ircd_parser.c"
    break;

  case 301: /* $@13: %empty  */
#line 1309 "ircd_parser.y"
                        {
  if (!permitted(BLOCK_FEATURES)) YYERROR;
}
#line 4103 "ircd_parser.c"
    break;

  case 305: /* $@14: %empty  */
#line 1315 "ircd_parser.y"
{
  stringlist[0] = (yyvsp[0].text);
  stringno = 1;
}
#line 4112 "ircd_parser.c"
    break;

  case 306: /* featureitem: QSTRING $@14 '=' stringlist ';'  */
#line 1318 "ircd_parser.y"
                     {
  unsigned int ii;
  feature_set(NULL, (const char * const *)stringlist, stringno);
  for (ii = 0; ii < stringno; ++ii)
    MyFree(stringlist[ii]);
}
#line 4123 "ircd_parser.c"
    break;

  case 309: /* extrastring: QSTRING  */
#line 1327 "ircd_parser.y"
{
  if (stringno < MAX_STRINGS)
    stringlist[stringno++] = (yyvsp[0].text);
  else
    MyFree((yyvsp[0].text));
}
#line 4134 "ircd_parser.c"
    break;

  case 310: /* $@15: %empty  */
#line 1334 "ircd_parser.y"
                            {
  if (!permitted(BLOCK_QUARANTINE)) YYERROR;
}
#line 4142 "ircd_parser.c"
    break;

  case 314: /* quarantineitem: QSTRING '=' QSTRING ';'  */
#line 1339 "ircd_parser.y"
{
  struct qline *qconf = MyCalloc(1, sizeof(*qconf));
  qconf->chname = (yyvsp[-3].text);
  qconf->reason = (yyvsp[-1].text);
  qconf->next = GlobalQuarantineList;
  GlobalQuarantineList = qconf;
}
#line 4154 "ircd_parser.c"
    break;

  case 315: /* $@16: %empty  */
#line 1347 "ircd_parser.y"
                    {
  if (!permitted(BLOCK_PSEUDO)) YYERROR;
}
#line 4162 "ircd_parser.c"
    break;

  case 316: /* $@17: %empty  */
#line 1349 "ircd_parser.y"
              {
  smap = MyCalloc(1, sizeof(struct s_map));
  smap->command = (yyvsp[-1].text);
}
#line 4171 "ircd_parser.c"
    break;

  case 317: /* pseudoblock: PSEUDO $@16 QSTRING '{' $@17 pseudoitems '}' ';'  */
#line 1354 "ircd_parser.y"
{
  int valid = 0;

  if (!smap->name)
    parse_error("Missing name in pseudo %s block", smap->command);
  else if (!smap->services)
    parse_error("Missing nick in pseudo %s block", smap->command);
  else if (!strIsAlpha(smap->command))
    parse_error("Pseudo command %s invalid: must all be letters", smap->command);
  else
    valid = 1;
  if (valid && register_mapping(smap))
  {
    smap->next = GlobalServiceMapList;
    GlobalServiceMapList = smap;
  }
  else
  {
    free_mapping(smap);
  }
  smap = NULL;
}
#line 4198 "ircd_parser.c"
    break;

  case 324: /* pseudoname: NAME '=' QSTRING ';'  */
#line 1380 "ircd_parser.y"
{
  MyFree(smap->name);
  smap->name = (yyvsp[-1].text);
}
#line 4207 "ircd_parser.c"
    break;

  case 325: /* pseudoprepend: PREPEND '=' QSTRING ';'  */
#line 1385 "ircd_parser.y"
{
  MyFree(smap->prepend);
  smap->prepend = (yyvsp[-1].text);
}
#line 4216 "ircd_parser.c"
    break;

  case 326: /* pseudonick: NICK '=' QSTRING ';'  */
#line 1390 "ircd_parser.y"
{
  char *sep = strchr((yyvsp[-1].text), '@');

  if (sep != NULL) {
    size_t slen = strlen((yyvsp[-1].text));
    struct nick_host *nh = MyMalloc(sizeof(*nh) + slen);
    memcpy(nh->nick, (yyvsp[-1].text), slen + 1);
    nh->nicklen = sep - (yyvsp[-1].text);
    nh->next = smap->services;
    smap->services = nh;
  }
  MyFree((yyvsp[-1].text));
}
#line 4234 "ircd_parser.c"
    break;

  case 327: /* pseudoflags: FAST ';'  */
#line 1404 "ircd_parser.y"
{
  smap->flags |= SMAP_FAST;
}
#line 4242 "ircd_parser.c"
    break;

  case 328: /* $@18: %empty  */
#line 1408 "ircd_parser.y"
                  {
  if (!permitted(BLOCK_IAUTH)) YYERROR;
}
#line 4250 "ircd_parser.c"
    break;

  case 329: /* iauthblock: IAUTH $@18 '{' iauthitems '}' ';'  */
#line 1410 "ircd_parser.y"
                         {
  auth_spawn(stringno, stringlist);
  while (stringno > 0)
  {
    --stringno;
    MyFree(stringlist[stringno]);
  }
}
#line 4263 "ircd_parser.c"
    break;

  case 333: /* $@19: %empty  */
#line 1422 "ircd_parser.y"
{
  while (stringno > 0)
  {
    --stringno;
    MyFree(stringlist[stringno]);
  }
}
#line 4275 "ircd_parser.c"
    break;

  case 335: /* $@20: %empty  */
#line 1431 "ircd_parser.y"
{
  if (!permitted(BLOCK_WEBIRC)) YYERROR;
  flags = 0;
}
#line 4284 "ircd_parser.c"
    break;

  case 336: /* webircblock: WEBIRC $@20 '{' webircitems '}' ';'  */
#line 1436 "ircd_parser.y"
{
  struct wline *wline;
  struct irc_in_addr peer;
  unsigned char bits;

  if (!ip)
    parse_error("Missing IP address in WebIRC block");
  else if (!pass)
    parse_error("Missing password in WebIRC block");
  else if (!ipmask_parse(ip, &peer, &bits))
    parse_error("Invalid IP address in WebIRC block");
  else {
    /* Search for a wline with the same IP (mask) and password. */
    for (wline = GlobalWebircList; wline; wline = wline->next) {
      if ((bits == wline->bits)
          && ipmask_check(&peer, &wline->ip, bits)
          && (0 == strcmp(pass, wline->passwd)))
        break;
    }

    /* Update it, or create a new structure. */
    if (wline) {
      MyFree(wline->description);
    } else {
      wline = (struct wline *) MyMalloc(sizeof(*wline));
      memcpy(&wline->ip, &peer, sizeof(wline->ip));
      wline->bits = bits;
      wline->passwd = pass;
      wline->next = GlobalWebircList;
      GlobalWebircList = wline;
    }
    wline->stale = 0;
    wline->hidden = (flags & 1) != 0;
    wline->description = name;

    MyFree(ip);
    ip = NULL;
    pass = NULL;
    name = NULL;
  }
}
#line 4330 "ircd_parser.c"
    break;

  case 343: /* webircip: IP '=' QSTRING ';'  */
#line 1480 "ircd_parser.y"
                             { MyFree(ip); ip = (yyvsp[-1].text); }
#line 4336 "ircd_parser.c"
    break;

  case 344: /* webircpass: PASS '=' QSTRING ';'  */
#line 1481 "ircd_parser.y"
                                 { MyFree(pass); pass = (yyvsp[-1].text); }
#line 4342 "ircd_parser.c"
    break;

  case 345: /* webircdesc: DESCRIPTION '=' QSTRING ';'  */
#line 1482 "ircd_parser.y"
                                        { MyFree(name); name = (yyvsp[-1].text); }
#line 4348 "ircd_parser.c"
    break;

  case 346: /* webirchidden: HIDDEN '=' YES ';'  */
#line 1483 "ircd_parser.y"
                                 { flags = flags | 1; }
#line 4354 "ircd_parser.c"
    break;

  case 347: /* $@21: %empty  */
#line 1486 "ircd_parser.y"
{
  if (!permitted(BLOCK_IPCHECK)) YYERROR;
  IPcheck_clear_config();
}
#line 4363 "ircd_parser.c"
    break;

  case 355: /* ipcheck_except_ip_mask: QSTRING  */
#line 1498 "ircd_parser.y"
{
  if (IPcheck_except((yyvsp[0].text))) {
    parse_error("IPCheck except: Unable to parse '%s' as an IP mask.",
      (yyvsp[0].text));
  }
  MyFree((yyvsp[0].text));
}
#line 4375 "ircd_parser.c"
    break;

  case 356: /* $@22: %empty  */
#line 1506 "ircd_parser.y"
                      {
  if (!permitted(BLOCK_INCLUDE)) YYERROR;
  flags = 0;
}
#line 4384 "ircd_parser.c"
    break;

  case 357: /* $@23: %empty  */
#line 1509 "ircd_parser.y"
                {
  lexer_include((yyvsp[-1].text), flags);
  yychar = YYEMPTY;
}
#line 4393 "ircd_parser.c"
    break;

  case 359: /* $@24: %empty  */
#line 1514 "ircd_parser.y"
                      {
  if (!permitted(BLOCK_SPOOFHOST)) YYERROR;
}
#line 4401 "ircd_parser.c"
    break;

  case 360: /* $@25: %empty  */
#line 1517 "ircd_parser.y"
{
  spoof = MyCalloc(1, sizeof(struct sline));
  spoof->spoofhost = (yyvsp[-1].text);
  spoof->passwd = NULL;
  spoof->realhost = NULL;
  spoof->username = NULL;
}
#line 4413 "ircd_parser.c"
    break;

  case 361: /* spoofblock: SPOOFHOST $@24 QSTRING '{' $@25 spoofitems '}' ';'  */
#line 1525 "ircd_parser.y"
{
  struct irc_in_addr ip;
  unsigned char bits;
  int valid = 0;

  if (spoof->username == NULL && spoof->realhost) {
    parse_error("Username missing in spoofhost.");
  } else if (spoof->realhost == NULL && spoof->username) {
    parse_error("Realhost missing in spoofhost.");
  } else 
    valid = 1;

  if (valid) {
    if (spoof->realhost) {
      if (!string_has_wildcards(spoof->realhost)) {
        if (ipmask_parse(spoof->realhost, &ip, &bits) != 0) {
          spoof->address = ip;
          spoof->bits = bits;
          spoof->flags = SLINE_FLAGS_IP;
        } else {
          Debug((DEBUG_DEBUG, "S-Line: \"%s\" appears not to be a valid IP address, might be wildcarded.", spoof->realhost));
          spoof->flags = SLINE_FLAGS_HOSTNAME;
        }
      } else
        spoof->flags = SLINE_FLAGS_HOSTNAME;
    } else
      spoof->flags = 0;

    spoof->next = GlobalSList;
    GlobalSList = spoof;
  } else {
    MyFree(spoof->spoofhost);
    MyFree(spoof->passwd);
    MyFree(spoof->realhost);
    MyFree(spoof->username);
    MyFree(spoof);
  }
  spoof = NULL;
}
#line 4457 "ircd_parser.c"
    break;

  case 367: /* spoofpassword: PASS '=' QSTRING ';'  */
#line 1568 "ircd_parser.y"
{
  MyFree(spoof->passwd);
  spoof->passwd = (yyvsp[-1].text);
}
#line 4466 "ircd_parser.c"
    break;

  case 368: /* spoofrealhost: HOST '=' QSTRING ';'  */
#line 1573 "ircd_parser.y"
{
  MyFree(spoof->realhost);
  spoof->realhost = (yyvsp[-1].text);
}
#line 4475 "ircd_parser.c"
    break;

  case 369: /* spoofrealident: USERNAME '=' QSTRING ';'  */
#line 1578 "ircd_parser.y"
{
  MyFree(spoof->username);
  spoof->username = (yyvsp[-1].text);
}
#line 4484 "ircd_parser.c"
    break;

  case 370: /* blockspec: QSTRING  */
#line 1583 "ircd_parser.y"
                   { flags = ~0; }
#line 4490 "ircd_parser.c"
    break;

  case 371: /* blockspec: blocktypes FROM QSTRING  */
#line 1584 "ircd_parser.y"
                            { flags = (yyvsp[-2].num); (yyval.text) = (yyvsp[0].text); }
#line 4496 "ircd_parser.c"
    break;

  case 372: /* blocktypes: blocktypes ',' blocktype  */
#line 1585 "ircd_parser.y"
                                     { (yyval.num) = (yyvsp[-2].num) | (yyvsp[0].num); }
#line 4502 "ircd_parser.c"
    break;

  case 374: /* blocktype: ALL  */
#line 1587 "ircd_parser.y"
               { (yyval.num) = ~0; }
#line 4508 "ircd_parser.c"
    break;

  case 375: /* blocktype: ADMIN  */
#line 1588 "ircd_parser.y"
          { (yyval.num) = 1 << BLOCK_ADMIN; }
#line 4514 "ircd_parser.c"
    break;

  case 376: /* blocktype: CLASS  */
#line 1589 "ircd_parser.y"
          { (yyval.num) = 1 << BLOCK_CLASS; }
#line 4520 "ircd_parser.c"
    break;

  case 377: /* blocktype: CLIENT  */
#line 1590 "ircd_parser.y"
           { (yyval.num) = 1 << BLOCK_CLIENT; }
#line 4526 "ircd_parser.c"
    break;

  case 378: /* blocktype: CONNECT  */
#line 1591 "ircd_parser.y"
            { (yyval.num) = 1 << BLOCK_CONNECT; }
#line 4532 "ircd_parser.c"
    break;

  case 379: /* blocktype: CRULE  */
#line 1592 "ircd_parser.y"
          { (yyval.num) = 1 << BLOCK_CRULE; }
#line 4538 "ircd_parser.c"
    break;

  case 380: /* blocktype: FEATURES  */
#line 1593 "ircd_parser.y"
             { (yyval.num) = 1 << BLOCK_FEATURES; }
#line 4544 "ircd_parser.c"
    break;

  case 381: /* blocktype: GENERAL  */
#line 1594 "ircd_parser.y"
            { (yyval.num) = 1 << BLOCK_GENERAL; }
#line 4550 "ircd_parser.c"
    break;

  case 382: /* blocktype: IAUTH  */
#line 1595 "ircd_parser.y"
          { (yyval.num) = 1 << BLOCK_IAUTH; }
#line 4556 "ircd_parser.c"
    break;

  case 383: /* blocktype: INCLUDE  */
#line 1596 "ircd_parser.y"
            { (yyval.num) = 1 << BLOCK_INCLUDE; }
#line 4562 "ircd_parser.c"
    break;

  case 384: /* blocktype: JUPE  */
#line 1597 "ircd_parser.y"
         { (yyval.num) = 1 << BLOCK_JUPE; }
#line 4568 "ircd_parser.c"
    break;

  case 385: /* blocktype: KILL  */
#line 1598 "ircd_parser.y"
         { (yyval.num) = 1 << BLOCK_KILL; }
#line 4574 "ircd_parser.c"
    break;

  case 386: /* blocktype: MOTD  */
#line 1599 "ircd_parser.y"
         { (yyval.num) = 1 << BLOCK_MOTD; }
#line 4580 "ircd_parser.c"
    break;

  case 387: /* blocktype: OPER  */
#line 1600 "ircd_parser.y"
         { (yyval.num) = 1 << BLOCK_OPER; }
#line 4586 "ircd_parser.c"
    break;

  case 388: /* blocktype: PORT  */
#line 1601 "ircd_parser.y"
         { (yyval.num) = 1 << BLOCK_PORT; }
#line 4592 "ircd_parser.c"
    break;

  case 389: /* blocktype: PSEUDO  */
#line 1602 "ircd_parser.y"
           { (yyval.num) = 1 << BLOCK_PSEUDO; }
#line 4598 "ircd_parser.c"
    break;

  case 390: /* blocktype: QUARANTINE  */
#line 1603 "ircd_parser.y"
               { (yyval.num) = 1 << BLOCK_QUARANTINE; }
#line 4604 "ircd_parser.c"
    break;

  case 391: /* blocktype: UWORLD  */
#line 1604 "ircd_parser.y"
           { (yyval.num) = 1 << BLOCK_UWORLD; }
#line 4610 "ircd_parser.c"
    break;

  case 392: /* blocktype: WEBIRC  */
#line 1605 "ircd_parser.y"
           { (yyval.num) = 1 << BLOCK_WEBIRC; }
#line 4616 "ircd_parser.c"
    break;

  case 393: /* blocktype: IPCHECK  */
#line 1606 "ircd_parser.y"
            { (yyval.num) = 1 << BLOCK_IPCHECK; }
#line 4622 "ircd_parser.c"
    break;

  case 394: /* blocktype: SPOOFHOST  */
#line 1607 "ircd_parser.y"
              { (yyval.num) = 1 << BLOCK_SPOOFHOST; }
#line 4628 "ircd_parser.c"
    break;


#line 4632 "ircd_parser.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

