/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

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

#line 318 "ircd_parser.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_IRCD_PARSER_H_INCLUDED  */
