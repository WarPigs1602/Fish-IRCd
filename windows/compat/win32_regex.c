/*
 * Minimal POSIX extended regular expression engine (see regex.h).
 *
 * The pattern is parsed into a small AST, compiled into a program for a
 * backtracking virtual machine and run with an explicit stack.
 */
#include "regex.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INSTR   20000   /* compiled program size limit */
#define MAX_DUP     255     /* largest {m,n} bound (RE_DUP_MAX) */
#define MAX_STEPS   4000000 /* backtracking bound per regexec() */

enum node_type { N_CHAR, N_ANY, N_CLASS, N_BOL, N_EOL, N_WORDB, N_NWORDB,
                 N_WORDSTART, N_WORDEND, N_GROUP, N_CAT, N_ALT, N_REPEAT,
                 N_EMPTY };

struct node {
  enum node_type type;
  int c;                 /* N_CHAR */
  int cls;               /* N_CLASS: index into class table */
  int group;             /* N_GROUP */
  int min, max;          /* N_REPEAT (max < 0: unbounded) */
  struct node *a, *b;    /* children / list links */
  struct node *next;     /* sibling in N_CAT / N_ALT */
};

enum op { OP_CHAR, OP_ANY, OP_CLASS, OP_SPLIT, OP_JMP, OP_SAVE, OP_BOL, OP_EOL,
          OP_WORDB, OP_NWORDB, OP_WORDSTART, OP_WORDEND, OP_MATCH };

struct instr {
  enum op op;
  int x, y;              /* operands: char/class/target/slot */
};

typedef struct { unsigned char bits[32]; } charset;

struct prog {
  struct instr *code;
  int ncode, cap;
  charset *classes;
  int nclasses, classcap;
  int nsub;
  int icase, newline;
};

struct parser {
  const char *p;
  struct prog *prog;
  int nsub;
  int err;
  int depth;
};

static void cs_set(charset *cs, int c) { cs->bits[(c & 0xff) >> 3] |= (unsigned char)(1u << (c & 7)); }
static int cs_has(const charset *cs, int c) { return (cs->bits[(c & 0xff) >> 3] >> (c & 7)) & 1; }

static int is_word(int c) { return c == '_' || isalnum((unsigned char)c); }

static struct node *mk(enum node_type t)
{
  struct node *n = (struct node *)calloc(1, sizeof(*n));
  if (n)
    n->type = t;
  return n;
}

static void free_node(struct node *n)
{
  while (n) {
    struct node *next = n->next;
    free_node(n->a);
    free_node(n->b);
    free(n);
    n = next;
  }
}

static int new_class(struct parser *ps, const charset *cs)
{
  struct prog *pr = ps->prog;

  if (pr->nclasses == pr->classcap) {
    int ncap = pr->classcap ? pr->classcap * 2 : 8;
    charset *nc = (charset *)realloc(pr->classes, ncap * sizeof(charset));
    if (!nc)
      return -1;
    pr->classes = nc;
    pr->classcap = ncap;
  }
  pr->classes[pr->nclasses] = *cs;
  return pr->nclasses++;
}

static struct node *class_node(struct parser *ps, charset *cs, int negate)
{
  struct node *n;
  int i;

  if (ps->prog->icase) {
    for (i = 0; i < 256; i++)
      if (cs_has(cs, i)) {
        cs_set(cs, tolower(i));
        cs_set(cs, toupper(i));
      }
  }
  if (negate) {
    for (i = 0; i < 32; i++)
      cs->bits[i] = (unsigned char)~cs->bits[i];
    if (ps->prog->newline)
      cs->bits['\n' >> 3] &= (unsigned char)~(1u << ('\n' & 7));
  }
  n = mk(N_CLASS);
  if (!n) {
    ps->err = REG_ESPACE;
    return NULL;
  }
  n->cls = new_class(ps, cs);
  if (n->cls < 0) {
    free(n);
    ps->err = REG_ESPACE;
    return NULL;
  }
  return n;
}

static void add_named_class(charset *cs, const char *name, size_t len, int *err)
{
  int i;
  int (*fn)(int) = NULL;

#define NAME(s, f) if (len == sizeof(s) - 1 && memcmp(name, s, len) == 0) fn = f
  NAME("alpha", isalpha); NAME("digit", isdigit); NAME("alnum", isalnum);
  NAME("upper", isupper); NAME("lower", islower); NAME("space", isspace);
  NAME("blank", NULL);    NAME("punct", ispunct); NAME("print", isprint);
  NAME("graph", isgraph); NAME("cntrl", iscntrl); NAME("xdigit", isxdigit);
#undef NAME
  if (len == 5 && memcmp(name, "blank", 5) == 0) {
    cs_set(cs, ' ');
    cs_set(cs, '\t');
    return;
  }
  if (!fn) {
    *err = REG_ECTYPE;
    return;
  }
  for (i = 0; i < 256; i++)
    if (i < 128 && fn(i))
      cs_set(cs, i);
}

static void add_escape_class(charset *cs, int c)
{
  int i;
  for (i = 0; i < 128; i++) {
    int in = 0;
    switch (c) {
    case 'w': case 'W': in = is_word(i); break;
    case 's': case 'S': in = isspace(i); break;
    case 'd': case 'D': in = isdigit(i); break;
    }
    if (in)
      cs_set(cs, i);
  }
}

static struct node *parse_bracket(struct parser *ps)
{
  charset cs;
  int negate = 0, first = 1, c;
  const char *s = ps->p; /* just after '[' */

  memset(&cs, 0, sizeof(cs));
  if (*s == '^') {
    negate = 1;
    s++;
  }
  for (;; first = 0) {
    int lo;

    if (*s == '\0') {
      ps->err = REG_EBRACK;
      return NULL;
    }
    if (*s == ']' && !first) {
      s++;
      break;
    }
    if (*s == '[' && (s[1] == ':' || s[1] == '.' || s[1] == '=')) {
      char kind = s[1];
      const char *end = strchr(s + 2, kind);
      if (!end || end[1] != ']') {
        ps->err = REG_EBRACK;
        return NULL;
      }
      if (kind == ':') {
        add_named_class(&cs, s + 2, (size_t)(end - (s + 2)), &ps->err);
        if (ps->err)
          return NULL;
        s = end + 2;
        continue;
      }
      if (end - (s + 2) != 1) {
        ps->err = REG_ECOLLATE;
        return NULL;
      }
      lo = (unsigned char)s[2];
      s = end + 2;
    } else {
      lo = (unsigned char)*s++;
    }
    if (*s == '-' && s[1] != ']' && s[1] != '\0') {
      int hi;
      s++;
      if (*s == '[' && (s[1] == '.' || s[1] == '=')) {
        const char *end = strchr(s + 2, s[1]);
        if (!end || end[1] != ']' || end - (s + 2) != 1) {
          ps->err = REG_ECOLLATE;
          return NULL;
        }
        hi = (unsigned char)s[2];
        s = end + 2;
      } else {
        hi = (unsigned char)*s++;
      }
      if (hi < lo) {
        ps->err = REG_ERANGE;
        return NULL;
      }
      for (c = lo; c <= hi; c++)
        cs_set(&cs, c);
    } else {
      cs_set(&cs, lo);
    }
  }
  ps->p = s;
  return class_node(ps, &cs, negate);
}

static struct node *parse_alt(struct parser *ps);

static int parse_bound(struct parser *ps, int *min, int *max)
{
  const char *s = ps->p + 1; /* after '{' */
  char *end;
  long m, n;

  if (!isdigit((unsigned char)*s))
    return 0; /* not a bound: '{' is a literal */
  m = strtol(s, &end, 10);
  s = end;
  n = m;
  if (*s == ',') {
    s++;
    if (*s == '}')
      n = -1;
    else if (isdigit((unsigned char)*s)) {
      n = strtol(s, &end, 10);
      s = end;
    } else
      return 0;
  }
  if (*s != '}')
    return 0;
  if (m > MAX_DUP || n > MAX_DUP || (n >= 0 && n < m)) {
    ps->err = REG_BADBR;
    return -1;
  }
  *min = (int)m;
  *max = (int)n;
  ps->p = s + 1;
  return 1;
}

static struct node *parse_atom(struct parser *ps)
{
  struct node *n;
  int c = (unsigned char)*ps->p;

  switch (c) {
  case '(': {
    int idx = ++ps->nsub;
    struct node *inner;

    ps->p++;
    if (++ps->depth > 200) {
      ps->err = REG_ESPACE;
      return NULL;
    }
    inner = parse_alt(ps);
    ps->depth--;
    if (ps->err) {
      free_node(inner);
      return NULL;
    }
    if (*ps->p != ')') {
      free_node(inner);
      ps->err = REG_EPAREN;
      return NULL;
    }
    ps->p++;
    n = mk(N_GROUP);
    if (!n) {
      free_node(inner);
      ps->err = REG_ESPACE;
      return NULL;
    }
    n->group = idx;
    n->a = inner;
    return n;
  }
  case '[':
    ps->p++;
    return parse_bracket(ps);
  case '.':
    ps->p++;
    return mk(N_ANY);
  case '^':
    ps->p++;
    return mk(N_BOL);
  case '$':
    ps->p++;
    return mk(N_EOL);
  case '*': case '+': case '?':
    ps->err = REG_BADRPT;
    return NULL;
  case '\\': {
    int e = (unsigned char)ps->p[1];
    charset cs;

    if (e == '\0') {
      ps->err = REG_EESCAPE;
      return NULL;
    }
    ps->p += 2;
    switch (e) {
    case 'w': case 's': case 'd':
      memset(&cs, 0, sizeof(cs));
      add_escape_class(&cs, e);
      return class_node(ps, &cs, 0);
    case 'W': case 'S': case 'D':
      memset(&cs, 0, sizeof(cs));
      add_escape_class(&cs, e);
      return class_node(ps, &cs, 1);
    case 'b': return mk(N_WORDB);
    case 'B': return mk(N_NWORDB);
    case '<': return mk(N_WORDSTART);
    case '>': return mk(N_WORDEND);
    default:
      if (e >= '1' && e <= '9') {
        ps->err = REG_ESUBREG;
        return NULL;
      }
      n = mk(N_CHAR);
      if (n)
        n->c = ps->prog->icase ? tolower(e) : e;
      return n;
    }
  }
  default:
    ps->p++;
    n = mk(N_CHAR);
    if (n)
      n->c = ps->prog->icase ? tolower(c) : c;
    return n;
  }
}

static struct node *parse_piece(struct parser *ps)
{
  struct node *atom = parse_atom(ps);

  if (!atom) {
    if (!ps->err)
      ps->err = REG_ESPACE;
    return NULL;
  }
  for (;;) {
    int min, max, r;
    struct node *rep;

    switch (*ps->p) {
    case '*': min = 0; max = -1; ps->p++; break;
    case '+': min = 1; max = -1; ps->p++; break;
    case '?': min = 0; max = 1;  ps->p++; break;
    case '{':
      r = parse_bound(ps, &min, &max);
      if (r < 0) {
        free_node(atom);
        return NULL;
      }
      if (r == 0)
        return atom;
      break;
    default:
      return atom;
    }
    rep = mk(N_REPEAT);
    if (!rep) {
      free_node(atom);
      ps->err = REG_ESPACE;
      return NULL;
    }
    rep->a = atom;
    rep->min = min;
    rep->max = max;
    atom = rep;
  }
}

static struct node *parse_branch(struct parser *ps)
{
  struct node *cat = mk(N_CAT), **tail;

  if (!cat) {
    ps->err = REG_ESPACE;
    return NULL;
  }
  tail = &cat->a;
  while (*ps->p && *ps->p != '|' && *ps->p != ')') {
    struct node *piece = parse_piece(ps);
    if (!piece) {
      free_node(cat);
      return NULL;
    }
    *tail = piece;
    tail = &piece->next;
  }
  return cat;
}

static struct node *parse_alt(struct parser *ps)
{
  struct node *alt = mk(N_ALT), **tail;

  if (!alt) {
    ps->err = REG_ESPACE;
    return NULL;
  }
  tail = &alt->a;
  for (;;) {
    struct node *br = parse_branch(ps);
    if (!br) {
      free_node(alt);
      return NULL;
    }
    *tail = br;
    tail = &br->next;
    if (*ps->p != '|')
      break;
    ps->p++;
  }
  return alt;
}

/* ---- code generation --------------------------------------------------- */

static int emit(struct prog *pr, enum op op, int x, int y)
{
  if (pr->ncode >= MAX_INSTR)
    return -1;
  if (pr->ncode == pr->cap) {
    int ncap = pr->cap ? pr->cap * 2 : 64;
    struct instr *nc = (struct instr *)realloc(pr->code, ncap * sizeof(struct instr));
    if (!nc)
      return -1;
    pr->code = nc;
    pr->cap = ncap;
  }
  pr->code[pr->ncode].op = op;
  pr->code[pr->ncode].x = x;
  pr->code[pr->ncode].y = y;
  return pr->ncode++;
}

static int gen(struct prog *pr, const struct node *n)
{
  int i, j, split, jmp;
  const struct node *k;

  switch (n->type) {
  case N_EMPTY:
    return 0;
  case N_CHAR:
    return emit(pr, OP_CHAR, n->c, 0) < 0 ? -1 : 0;
  case N_ANY:
    return emit(pr, OP_ANY, 0, 0) < 0 ? -1 : 0;
  case N_CLASS:
    return emit(pr, OP_CLASS, n->cls, 0) < 0 ? -1 : 0;
  case N_BOL:       return emit(pr, OP_BOL, 0, 0) < 0 ? -1 : 0;
  case N_EOL:       return emit(pr, OP_EOL, 0, 0) < 0 ? -1 : 0;
  case N_WORDB:     return emit(pr, OP_WORDB, 0, 0) < 0 ? -1 : 0;
  case N_NWORDB:    return emit(pr, OP_NWORDB, 0, 0) < 0 ? -1 : 0;
  case N_WORDSTART: return emit(pr, OP_WORDSTART, 0, 0) < 0 ? -1 : 0;
  case N_WORDEND:   return emit(pr, OP_WORDEND, 0, 0) < 0 ? -1 : 0;
  case N_GROUP:
    if (emit(pr, OP_SAVE, 2 * n->group, 0) < 0 || gen(pr, n->a) < 0 ||
        emit(pr, OP_SAVE, 2 * n->group + 1, 0) < 0)
      return -1;
    return 0;
  case N_CAT:
    for (k = n->a; k; k = k->next)
      if (gen(pr, k) < 0)
        return -1;
    return 0;
  case N_ALT: {
    int jumps[256], njumps = 0;
    int nalts = 0;

    for (k = n->a; k; k = k->next)
      nalts++;
    if (nalts == 1)
      return gen(pr, n->a);
    for (k = n->a; k; k = k->next) {
      if (k->next) {
        split = emit(pr, OP_SPLIT, 0, 0);
        if (split < 0)
          return -1;
        pr->code[split].x = pr->ncode;
        if (gen(pr, k) < 0)
          return -1;
        jmp = emit(pr, OP_JMP, 0, 0);
        if (jmp < 0)
          return -1;
        if (njumps >= 256)
          return -1;
        jumps[njumps++] = jmp;
        pr->code[split].y = pr->ncode;
      } else if (gen(pr, k) < 0) {
        return -1;
      }
    }
    for (i = 0; i < njumps; i++)
      pr->code[jumps[i]].x = pr->ncode;
    return 0;
  }
  case N_REPEAT:
    for (i = 0; i < n->min; i++)
      if (gen(pr, n->a) < 0)
        return -1;
    if (n->max < 0) {
      int loop = pr->ncode;
      split = emit(pr, OP_SPLIT, 0, 0);
      if (split < 0)
        return -1;
      pr->code[split].x = pr->ncode;
      if (gen(pr, n->a) < 0 || emit(pr, OP_JMP, loop, 0) < 0)
        return -1;
      pr->code[split].y = pr->ncode;
    } else {
      int splits[MAX_DUP], ns = 0;
      for (i = n->min; i < n->max; i++) {
        split = emit(pr, OP_SPLIT, 0, 0);
        if (split < 0)
          return -1;
        pr->code[split].x = pr->ncode;
        splits[ns++] = split;
        if (gen(pr, n->a) < 0)
          return -1;
      }
      for (j = 0; j < ns; j++)
        pr->code[splits[j]].y = pr->ncode;
    }
    return 0;
  }
  return -1;
}

static void free_prog(struct prog *pr)
{
  if (pr) {
    free(pr->code);
    free(pr->classes);
    free(pr);
  }
}

int regcomp(regex_t *preg, const char *pattern, int cflags)
{
  struct prog *pr;
  struct parser ps;
  struct node *tree;
  int rc;

  preg->re_prog = NULL;
  preg->re_nsub = 0;
  /* Only extended syntax is implemented. */
  if (!(cflags & REG_EXTENDED))
    return REG_BADPAT;

  pr = (struct prog *)calloc(1, sizeof(*pr));
  if (!pr)
    return REG_ESPACE;
  pr->icase = (cflags & REG_ICASE) != 0;
  pr->newline = (cflags & REG_NEWLINE) != 0;

  memset(&ps, 0, sizeof(ps));
  ps.p = pattern;
  ps.prog = pr;
  tree = parse_alt(&ps);
  if (!tree) {
    rc = ps.err ? ps.err : REG_ESPACE;
    free_prog(pr);
    return rc;
  }
  if (*ps.p != '\0') { /* unmatched ')' */
    free_node(tree);
    free_prog(pr);
    return REG_EPAREN;
  }
  pr->nsub = ps.nsub;

  if (emit(pr, OP_SAVE, 0, 0) < 0 || gen(pr, tree) < 0 ||
      emit(pr, OP_SAVE, 1, 0) < 0 || emit(pr, OP_MATCH, 0, 0) < 0) {
    free_node(tree);
    free_prog(pr);
    return REG_ESPACE;
  }
  free_node(tree);
  preg->re_prog = pr;
  preg->re_nsub = (size_t)pr->nsub;
  return 0;
}

/* ---- matching ---------------------------------------------------------- */

struct frame {
  int pc;               /* >= 0: resume branch at pc / sp; < 0: undo capture */
  const char *sp;       /* branch position, or saved capture value */
  int slot;
};

static int word_at(const char *s, const char *start, const char *end, int before)
{
  if (before)
    return s > start && is_word((unsigned char)s[-1]);
  return s < end && is_word((unsigned char)*s);
}

/* Try to match starting exactly at \a from.  Returns 1 on match. */
static int run(const struct prog *pr, const char *start, const char *end,
               const char *from, const char **caps, int eflags, long *steps,
               struct frame **stackp, int *stackcap)
{
  struct frame *stack = *stackp;
  int sp_top = 0;
  int ncaps = 2 * (pr->nsub + 1), i;

  for (i = 0; i < ncaps; i++)
    caps[i] = NULL;

  stack[sp_top].pc = 0;
  stack[sp_top].sp = from;
  stack[sp_top].slot = 0;
  sp_top++;

  while (sp_top > 0) {
    struct frame f = stack[--sp_top];
    int pc;
    const char *sp;

    if (f.pc < 0) {
      caps[f.slot] = f.sp;
      continue;
    }
    pc = f.pc;
    sp = f.sp;

    for (;;) {
      const struct instr *in = &pr->code[pc];

      if (++*steps > MAX_STEPS)
        return 0;
      switch (in->op) {
      case OP_CHAR:
        if (sp < end && (pr->icase ? tolower((unsigned char)*sp) : (unsigned char)*sp) == in->x) {
          sp++; pc++; continue;
        }
        break;
      case OP_ANY:
        if (sp < end && !(pr->newline && *sp == '\n')) {
          sp++; pc++; continue;
        }
        break;
      case OP_CLASS:
        if (sp < end && cs_has(&pr->classes[in->x], (unsigned char)*sp)) {
          sp++; pc++; continue;
        }
        break;
      case OP_BOL:
        if ((sp == start && !(eflags & REG_NOTBOL)) ||
            (pr->newline && sp > start && sp[-1] == '\n')) {
          pc++; continue;
        }
        break;
      case OP_EOL:
        if ((sp == end && !(eflags & REG_NOTEOL)) ||
            (pr->newline && sp < end && *sp == '\n')) {
          pc++; continue;
        }
        break;
      case OP_WORDB:
        if (word_at(sp, start, end, 1) != word_at(sp, start, end, 0)) {
          pc++; continue;
        }
        break;
      case OP_NWORDB:
        if (word_at(sp, start, end, 1) == word_at(sp, start, end, 0)) {
          pc++; continue;
        }
        break;
      case OP_WORDSTART:
        if (!word_at(sp, start, end, 1) && word_at(sp, start, end, 0)) {
          pc++; continue;
        }
        break;
      case OP_WORDEND:
        if (word_at(sp, start, end, 1) && !word_at(sp, start, end, 0)) {
          pc++; continue;
        }
        break;
      case OP_JMP:
        pc = in->x;
        continue;
      case OP_SPLIT:
      case OP_SAVE: {
        int need = sp_top + 1;
        if (need >= *stackcap) {
          int ncap = *stackcap * 2;
          struct frame *ns = (struct frame *)realloc(stack, ncap * sizeof(struct frame));
          if (!ns)
            return 0;
          stack = *stackp = ns;
          *stackcap = ncap;
        }
        if (in->op == OP_SPLIT) {
          stack[sp_top].pc = in->y;
          stack[sp_top].sp = sp;
          stack[sp_top].slot = 0;
          sp_top++;
          pc = in->x;
        } else {
          stack[sp_top].pc = -1;
          stack[sp_top].sp = caps[in->x];
          stack[sp_top].slot = in->x;
          sp_top++;
          caps[in->x] = sp;
          pc++;
        }
        continue;
      }
      case OP_MATCH:
        return 1;
      }
      break; /* mismatch: backtrack */
    }
  }
  return 0;
}

int regexec(const regex_t *preg, const char *string, size_t nmatch,
            regmatch_t pmatch[], int eflags)
{
  const struct prog *pr = (const struct prog *)preg->re_prog;
  const char *end, *s;
  const char **caps;
  struct frame *stack;
  int stackcap = 256, ncaps, matched = 0;
  long steps = 0;
  size_t i;

  if (!pr)
    return REG_BADPAT;
  end = string + strlen(string);
  ncaps = 2 * (pr->nsub + 1);
  caps = (const char **)malloc(ncaps * sizeof(*caps));
  stack = (struct frame *)malloc(stackcap * sizeof(*stack));
  if (!caps || !stack) {
    free(caps);
    free(stack);
    return REG_ESPACE;
  }

  for (s = string; s <= end; s++) {
    if (run(pr, string, end, s, caps, eflags, &steps, &stack, &stackcap)) {
      matched = 1;
      break;
    }
    if (steps > MAX_STEPS)
      break;
  }

  if (matched && !(preg->re_nsub == 0 && nmatch == 0)) {
    for (i = 0; i < nmatch; i++) {
      if ((int)i < pr->nsub + 1 && caps[2 * i] && caps[2 * i + 1]) {
        pmatch[i].rm_so = (regoff_t)(caps[2 * i] - string);
        pmatch[i].rm_eo = (regoff_t)(caps[2 * i + 1] - string);
      } else {
        pmatch[i].rm_so = -1;
        pmatch[i].rm_eo = -1;
      }
    }
  }
  free(caps);
  free(stack);
  return matched ? 0 : REG_NOMATCH;
}

size_t regerror(int errcode, const regex_t *preg, char *errbuf, size_t errbuf_size)
{
  static const char *const msgs[] = {
    "Success", "No match", "Invalid regular expression",
    "Invalid collation character", "Invalid character class name",
    "Trailing backslash", "Invalid back reference",
    "Unmatched [, [^, [:, [., or [=", "Unmatched ( or \\(",
    "Unmatched \\{", "Invalid content of \\{\\}", "Invalid range end",
    "Memory exhausted", "Invalid preceding regular expression"
  };
  const char *msg = (errcode >= 0 && errcode < (int)(sizeof(msgs) / sizeof(msgs[0])))
                    ? msgs[errcode] : "Unknown error";
  size_t len = strlen(msg) + 1;

  (void)preg;
  if (errbuf_size) {
    size_t n = len < errbuf_size ? len : errbuf_size - 1;
    memcpy(errbuf, msg, n);
    errbuf[n] = '\0';
  }
  return len;
}

void regfree(regex_t *preg)
{
  if (preg) {
    free_prog((struct prog *)preg->re_prog);
    preg->re_prog = NULL;
    preg->re_nsub = 0;
  }
}
