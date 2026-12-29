/* V210CHECK: does line 2 follow from line 1? (chk.h)

   Why it doesn't ask the symbolic maths: that simplifies while it reads. ln(x²) is 2ln(x) and √(x²) is x before anything is compared, so the
   steps that go wrong most are the ones it can't see. Here a line is read as it stands, into a tree that nothing changes, and worked out in
   numbers. Each number has a bound on its rounding with it (num_t: e), and its slope (d, de).

   - "Doesn't follow" needs a witness: a number for the letter where the two lines differ by far more than those bounds, or a solution of one
     that is none of the other.
   - Two expressions are the same if they are at some fifty numbers of every size and sign, on each side of every place where a root, a
     logarithm, a modulus or a fraction changes.
   - For equations and inequalities: every place where one can begin or stop to be true is looked for (sign changes, touching points, ends of
     where there is a value; for polynomials all roots, so that none is missed), and both are tried there and between.
   - Too close to call, not readable, no solution to compare: can't tell. */
#include "chk.h"
#include "math2d.h"
#include "eval.h"
#include "os.h"
#include "parts.h"
#include "txtadd.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#ifndef M_E
#define M_E 2.7182818284590452354
#endif

enum { N_NUM, N_PI, N_E, N_VAR, N_ADD, N_SUB, N_MUL, N_DIV, N_NEG, N_POW, N_ROOT, N_LOGB, N_FACT, N_FN, N_INT, N_INDEF, N_DIFF };
enum { FN_SIN, FN_COS, FN_TAN, FN_SEC, FN_COSEC, FN_COT, FN_ASIN, FN_ACOS, FN_ATAN, FN_SINH, FN_COSH, FN_TANH, FN_ASINH, FN_ACOSH, FN_ATANH,
       FN_LN, FN_LOG, FN_EXP, FN_SQRT, FN_ABS };
typedef struct { uint8_t op, fn, dp; bool dec; int16_t a, b, c; uint16_t at, end; uint32_t has; double v; } node_t;
enum { R_EQ, R_LT, R_GT, R_LE, R_GE };
typedef struct { uint8_t kind; int16_t l, r; } rel_t;
#define MAXREL 16
/* a line: an expression (rel[0].l), or relations: those of one group together (and), the groups one or the other (or) */
typedef struct { bool expr, more; uint8_t n, group[MAXREL]; rel_t rel[MAXREL]; uint32_t has; bool dec, indef, trig, pm; char const *s; } line_t;

typedef struct { double v, e, d, de; bool ok; } num_t;      /* ok: false: it has no value there. v NAN: an integral without limits */
typedef struct { double x, dx; } crit_t;

enum { NODES = 500, CRITS = 160, GRID = 760, DEG_MAX = 12 };
#define U 2.3e-16
#define K 64.
#define FAR 4.5e6                       /* times the bound: 9 figures differ */
#define X 26
#define THETA 27
#define LETTERS 29

typedef struct {
    node_t nd[NODES];
    crit_t crit[CRITS];
    double grid[GRID];
    num_t kept[NODES];                  /* while one letter runs along a line: what has the letter not in it stays (scan) */
    uint8_t is_kept[NODES];
} work_t;
static work_t *w;
#define nd w->nd
static int nn, ncrit;
static bool full;                       /* more places than there is room for: nothing may be called the same */
static double val[LETTERS];
static int dv;                          /* the letter d is for */
static bool rad;
static bool over;                       /* a number too large or too small to hold: this place says nothing */
static line_t A, B;
static chk_t *res;

/*--- reading ------------------------------------------------------------------------------------------------------------------------------*/
static char const *P, *P0;
static bool bad;
static int deep;
static int sum_(void);

static int node(int op, int a, int b, char const *from)
{
    if(nn >= NODES) { bad = true; return 0; }
    node_t *p = &nd[nn];
    memset(p, 0, sizeof *p);
    p->op = (uint8_t)op; p->a = (int16_t)a; p->b = (int16_t)b; p->c = -1;
    p->at = (uint16_t)(from - P0); p->end = (uint16_t)(P - P0);
    if(op != N_NUM && op != N_VAR) {
        if(a >= 0) p->has |= nd[a].has, p->dec |= nd[a].dec;
        if(b >= 0 && op != N_INDEF && op != N_DIFF) p->has |= nd[b].has, p->dec |= nd[b].dec;
    }
    return nn++;
}
static bool eat(char const *t) { size_t n = strlen(t); if(strncmp(P, t, n)) return false; P += n; return true; }
static bool digit(char c) { return c >= '0' && c <= '9'; }
static bool letter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
static void close_(void) { if(*P == ')') P++; }
static int var(int s, char const *from) { int n = node(N_VAR, -1, -1, from); nd[n].fn = (uint8_t)s; nd[n].has = 1u << s; return n; }
static int number(double v, char const *from) { int n = node(N_NUM, -1, -1, from); nd[n].v = v; return n; }
/* the letter an argument names, or -1 */
static int one_letter(void) { int a = sum_(); return !bad && nd[a].op == N_VAR ? nd[a].fn : -1; }

static int atom(void)
{
    static struct { char const *t; uint8_t f; } const fns[] = { { "asinh(", FN_ASINH }, { "acosh(", FN_ACOSH }, { "atanh(", FN_ATANH }, { "asin(", FN_ASIN },
        { "acos(", FN_ACOS }, { "atan(", FN_ATAN }, { "sinh(", FN_SINH }, { "cosh(", FN_COSH }, { "tanh(", FN_TANH }, { "sin(", FN_SIN }, { "cos(", FN_COS },
        { "tan(", FN_TAN }, { "cosec(", FN_COSEC }, { "sec(", FN_SEC }, { "cot(", FN_COT }, { "ln(", FN_LN }, { "log(", FN_LOG }, { "exp(", FN_EXP },
        { "sqrt(", FN_SQRT }, { "abs(", FN_ABS } };
    char const *from = P;
    if(++deep > 60) bad = true;
    if(bad) { deep--; return 0; }
    int r = 0;
    if(digit(*P) || *P == '.') {
        double v = 0, scale = 1;
        int dp = 0, k = 0;
        bool dot = false;
        for(; digit(*P) || *P == '.'; P++) {
            if(*P == '.') { if(dot) bad = true; dot = true; continue; }
            v = v * 10 + (*P - '0'); k++;
            if(dot) { scale *= 10; dp++; }
        }
        if(!k || k > 17) bad = true;
        r = number(v / scale, from);
        nd[r].dp = (uint8_t)dp;
        nd[r].dec = dot;
        goto out;
    }
    if(eat("(")) { r = sum_(); close_(); goto out; }
    for(unsigned i = 0; i < sizeof fns / sizeof *fns; i++) if(eat(fns[i].t)) {
        r = sum_();
        close_();
        r = node(N_FN, r, -1, from);
        nd[r].fn = fns[i].f;
        goto out;
    }
    bool const root = !strncmp(P, "root(", 5);
    if(eat("root(") || eat("logb(")) {
        int a = sum_();
        if(!eat(",")) bad = true;
        int b = sum_();
        close_();
        r = node(root ? N_ROOT : N_LOGB, a, b, from);
        goto out;
    }
    if(eat("mixed(")) {
        int a = sum_(); if(!eat(",")) bad = true;
        int b = sum_(); if(!eat(",")) bad = true;
        int c = sum_(); close_();
        if(!bad) r = node(nd[a].op == N_NEG ? N_SUB : N_ADD, a, node(N_DIV, b, c, from), from);
        goto out;
    }
    if(eat("integ(")) {
        int f = sum_(), lo = -1, hi = -1;
        if(!eat(",")) bad = true;
        if(*P != ',') lo = sum_();
        if(!eat(",")) bad = true;
        if(*P && *P != ')') hi = sum_();
        close_();
        if(bad) goto out;
        if((lo < 0) != (hi < 0)) { bad = true; goto out; }
        if(lo < 0) { r = node(N_INDEF, f, X, from); nd[r].has = nd[f].has | 1u << X; nd[r].dec = nd[f].dec; goto out; }
        r = node(N_INT, lo, hi, from);
        nd[r].c = (int16_t)f;
        nd[r].has |= nd[f].has & ~(1u << X);
        nd[r].fn = X;
        goto out;
    }
    bool const integral = !strncmp(P, "integrate(", 10);
    if(eat("integrate(") || eat("diff(")) {
        int f = sum_(), s = X;
        if(eat(",")) s = one_letter();
        else if(!bad && !(nd[f].has >> X & 1) && nd[f].has) while(!(nd[f].has >> s & 1)) s = (s + 1) % LETTERS;
        if(s < 0 || *P == ',') bad = true;
        close_();
        if(bad) goto out;
        r = node(integral ? N_INDEF : N_DIFF, f, s, from);
        nd[r].has = nd[f].has | 1u << s;
        nd[r].dec = nd[f].dec;
        goto out;
    }
    if(eat("deriv(")) {                             /* d/dx(f) at x= */
        int f = sum_();
        if(!eat(",")) bad = true;
        int at = sum_();
        close_();
        if(bad) goto out;
        r = node(N_DIFF, f, X, from);
        nd[r].c = (int16_t)at;
        nd[r].has = (nd[f].has & ~(1u << X)) | nd[at].has;
        nd[r].dec = nd[f].dec || nd[at].dec;
        goto out;
    }
    if(eat("pi")) { r = node(N_PI, -1, -1, from); goto out; }
    if(eat("theta")) { r = var(THETA, from); goto out; }
    if(letter(*P)) {
        /* a name of several letters that isn't above (Ans, List, GCD( ...): not for this */
        int n = 0;
        while(letter(P[n])) n++;
        char const c = *P;
        if(!strncmp(P, "And", 3) || !strncmp(P, "Or", 2) || !strncmp(P, "Ans", 3) || !strncmp(P, "Xor", 3) || !strncmp(P, "Not", 3) || c == 'i') { bad = true; goto out; }
        if(P[n] == '(' && n > 1) for(int i = 0; i < n; i++) {       /* letters, then a bracket: a product (AB(x+1)), or one with a function (xln(x)) */
            unsigned k = 0;
            while(k < sizeof fns / sizeof *fns && strncmp(P + i, fns[k].t, strlen(fns[k].t))) k++;
            if(k < sizeof fns / sizeof *fns || !strncmp(P + i, "root(", 5) || !strncmp(P + i, "logb(", 5) || !strncmp(P + i, "integ", 5) || !strncmp(P + i, "diff(", 5) || !strncmp(P + i, "deriv(", 6)
                || !strncmp(P + i, "pi", 2) || !strncmp(P + i, "theta", 5) || !strncmp(P + i, "mixed(", 6)) break;
            if(!(P[i] >= 'A' && P[i] <= 'Z') && P[i] != 'x' && P[i] != 'e') { bad = true; goto out; }
        }
        P++;
        if(c == 'e') r = node(N_E, -1, -1, from);
        else r = var(c == 'x' ? X : c == 'r' ? 28 : c >= 'a' ? c - 'a' : c - 'A', from);
        goto out;
    }
    bad = true;
out:
    deep--;
    while(!bad && *P == '!') { P++; r = node(N_FACT, r, -1, from); }
    return bad ? 0 : r;
}
static int unary(void);
static int bracket_or_unary(void)
{
    if(!eat("(")) return unary();
    int e = sum_();
    close_();
    return e;
}
static int power(void)
{
    char const *from = P;
    int b = atom();
    if(!eat("^")) return b;
    int e = bracket_or_unary();
    if(!bad && *P == '^') { char const *f2 = P; P++; int e2 = bracket_or_unary(); e = node(N_POW, e, e2, f2); }      /* a^(b)^(c), as eval.c */
    return node(N_POW, b, e, from);
}
static int unary(void)
{
    char const *from = P;
    if(*P == '-' || *P == '~') {
        P++;
        if(++deep > 60) bad = true;
        int a = bad ? 0 : unary();
        deep--;
        return node(N_NEG, a, -1, from);
    }
    if(*P == '+') { P++; return bad ? 0 : unary(); }
    return power();
}
static int implied(void)
{
    char const *from = P;
    int v = unary();
    while(!bad && (*P == '(' || letter(*P)) && strncmp(P, "And", 3) && strncmp(P, "Or", 2)) { int b = unary(); v = node(N_MUL, v, b, from); }
    if(digit(*P) || *P == '.') bad = true;
    return v;
}
static int term(void)
{
    char const *from = P;
    int v = implied();
    while(!bad && (*P == '*' || *P == '/')) { int op = *P++ == '*' ? N_MUL : N_DIV, b = implied(); v = node(op, v, b, from); }
    return v;
}
static int sum_(void)
{
    char const *from = P;
    int v = term();
    while(!bad && (*P == '+' || *P == '-')) { int op = *P++ == '+' ? N_ADD : N_SUB, b = term(); v = node(op, v, b, from); }
    return v;
}

static int relop(void)
{
    if(eat("<=")) return R_LE;
    if(eat(">=")) return R_GE;
    if(!strncmp(P, "<>", 2)) { bad = true; return -1; }
    if(eat("<")) return R_LT;
    if(eat(">")) return R_GT;
    if(eat("=")) return R_EQ;
    return -1;
}
static bool same_tree(int a, int b)
{
    if(a < 0 || b < 0) return a == b;
    node_t const *p = &nd[a], *q = &nd[b];
    return p->op == q->op && p->fn == q->fn && p->v == q->v && p->has == q->has && (p->op == N_INDEF || p->op == N_DIFF ? p->b == q->b : same_tree(p->b, q->b)) && same_tree(p->a, q->a) && same_tree(p->c, q->c);
}
static int bits(uint32_t m) { int n = 0; for(; m; m &= m - 1) n++; return n; }
static void find_kinds(line_t *l, int from)
{
    for(int i = from; i < nn; i++) {
        if(nd[i].op == N_INDEF) l->indef = true;
        if(nd[i].op == N_FN && nd[i].fn <= FN_COT && nd[i].has) l->trig = true;
    }
}
/* pm: what each ± stands for */
static bool read_one(char const *s, line_t *l)
{
    int first = l->n, from = nn;
    P = P0 = s;
    bad = false;
    deep = 0;
    if(!first) {
        l->s = s;
        if(*P == '=') { P++; l->more = true; }              /* "= x²+1": it goes on from the right side above */
    }
    int group = first ? l->group[first - 1] + 1 : 0;
    bool commas = false, open = true;
    int lhs = -1, kind = R_EQ;
    while(open && !bad) {
        char const *at = P;
        int a = sum_(), k = bad ? -1 : relop();
        if(bad) break;
        if(k < 0) {
            if(!first && l->n == 0 && !*P) { l->expr = true; l->rel[0] = (rel_t){ R_EQ, (int16_t)a, -1 }; l->n = 1; break; }
            if(lhs < 0 || !commas) { bad = true; break; }
            if(l->n >= MAXREL) { bad = true; break; }
            l->group[l->n] = (uint8_t)group; l->rel[l->n++] = (rel_t){ (uint8_t)kind, (int16_t)lhs, (int16_t)a };     /* x=3,-3 */
        }
        else {
            if(l->more) { bad = true; break; }
            if(lhs < 0) { lhs = a; kind = k; }
            int m = 0;
            while(k >= 0 && !bad) {                         /* 1<x<=4: two of them */
                int b = sum_();
                if(l->n >= MAXREL || ++m > 2) { bad = true; break; }
                l->group[l->n] = (uint8_t)group; l->rel[l->n++] = (rel_t){ (uint8_t)k, (int16_t)a, (int16_t)b };
                a = b;
                k = bad ? -1 : relop();
            }
        }
        (void)at;
        if(eat("And")) continue;
        if(eat("Or")) { group++; continue; }
        if(eat(",")) { group++; commas = true; continue; }
        open = false;
    }
    if(*P) bad = true;
    if(bad) return false;
    /* commas: x=2,x=-3 are one or the other; x=2,y=3 and two equations in x and y hold together */
    if(commas && l->n > first + 1) {
        bool same = true;
        uint32_t has = 0;
        for(int i = first; i < l->n; i++) {
            has |= nd[l->rel[i].l].has | nd[l->rel[i].r].has;
            if(!same_tree(l->rel[i].l, l->rel[first].l)) same = false;
        }
        if(!same && bits(has) > 1) for(int i = first; i < l->n; i++) l->group[i] = l->group[first];
    }
    find_kinds(l, from);
    return true;
}
static bool read_typed(char const *s, line_t *l)
{
    static char t[2][2][420];
    char (*u)[420] = t[l == &B];
    memset(l, 0, sizeof *l);
    char const *pm = strstr(s, "`pm");
    if(strlen(s) >= sizeof u[0]) return false;
    l->pm = pm;
    if(!pm) { strcpy(u[0], s); if(!read_one(u[0], l)) return false; }
    else for(int k = 0; k < 2; k++) {                       /* x=1±√2: one with every +, one with every - */
        int n = 0;
        for(char const *p = s; *p; ) { if(!strncmp(p, "`pm", 3)) { u[k][n++] = k ? '-' : '+'; p += 3; } else u[k][n++] = *p++; }
        u[k][n] = 0;
        if(!read_one(u[k], l) || l->expr) return false;
    }
    for(int i = 0; i < l->n; i++) {
        l->has |= nd[l->rel[i].l].has;
        l->dec |= nd[l->rel[i].l].dec;
        if(l->rel[i].r >= 0) { l->has |= nd[l->rel[i].r].has; l->dec |= nd[l->rel[i].r].dec; }
    }
    return true;
}

/*--- numbers ------------------------------------------------------------------------------------------------------------------------------*/
static num_t const none = { 0, 0, 0, 0, false };
static num_t ev(int n);
static bool about0(num_t a) { return fabs(a.v) <= K * a.e; }
static num_t chain(num_t a, double v, double slope, double extra)       /* f(a): its slope there, and what the function itself rounds */
{
    num_t r = { v, fabs(slope) * a.e + fabs(v) * 2 * U + extra, slope * a.d, 0, a.ok };
    r.de = fabs(slope) * a.de + fabs(r.d) * 4 * U;
    return r;
}
/* a constant exponent as a fraction with a small bottom: 1/3, -2/3 (0.5 too) */
static bool fraction(double v, int *p, int *q)
{
    for(int k = 1; k <= 12; k++) if(fabs(v * k - rint(v * k)) < 1e-12 * k && fabs(v * k) < 1e6) { *p = (int)rint(v * k); *q = k; return true; }
    return false;
}
static num_t mul(num_t a, num_t b)
{
    num_t r = { a.v * b.v, fabs(a.v) * b.e + fabs(b.v) * a.e + a.e * b.e, 0, 0, a.ok && b.ok };
    r.e += fabs(r.v) * U;
    double p = a.d == 0 && a.de == 0 ? 0 : a.d * b.v, q = b.d == 0 && b.de == 0 ? 0 : b.d * a.v;     /* (2∫f dx: its v is not known, its slope is) */
    r.d = p + q;
    r.de = (p == 0 && a.de == 0 ? 0 : a.de * fabs(b.v) + b.e * fabs(a.d)) + (q == 0 && b.de == 0 ? 0 : b.de * fabs(a.v) + a.e * fabs(b.d)) + (fabs(p) + fabs(q)) * 2 * U;
    return r;
}
static num_t divide(num_t a, num_t b)
{
    if(!a.ok || !b.ok || about0(b)) return none;
    num_t i = chain(b, 1 / b.v, -1 / (b.v * b.v), 0);
    i.e *= 1.1;
    return mul(a, i);
}
static num_t raise(num_t a, num_t b, bool fixed)            /* fixed: the exponent has no letter */
{
    int p, q;
    if(!a.ok || !b.ok) return none;
    if(fixed && fraction(b.v, &p, &q) && (p || a.v != 0)) {
        if(about0(a)) {
            if(p <= 0) return none;
            num_t r = { 0, a.e > 0 ? pow(K * a.e, b.v) : 0, 0, 0, true };
            if(b.v < 1) r.d = r.de = NAN;
            else if(b.v == 1) { r.d = a.d; r.de = a.de; }
            return r;
        }
        if(a.v < 0 && q % 2 == 0) return none;
        double m = pow(fabs(a.v), b.v), v = a.v < 0 && (p & 1) ? -m : m;
        if(v == 0) over = true;
        num_t r = chain(a, v, b.v * v / a.v, fabs(v) * (fabs(b.v) + 2) * U + fabs(v * log(fabs(a.v))) * b.e);
        return r;
    }
    if(about0(a) || a.v < 0) return none;
    double l = log(a.v), v = pow(a.v, b.v);
    if(v == 0) over = true;
    num_t r = { v, 0, 0, 0, true };
    r.e = v * (fabs(b.v / a.v) * a.e + fabs(l) * b.e + (fabs(b.v * l) + 3) * U);
    r.d = v * ((b.d == 0 ? 0 : b.d * l) + (a.d == 0 ? 0 : b.v * a.d / a.v));
    r.de = v * (fabs(l) * b.de + fabs(b.v / a.v) * a.de) + fabs(r.d) * (r.e / (v > 0 ? v : 1) + 8 * U);
    return r;
}
static num_t func(int f, num_t a)
{
    double const unit = rad ? 1 : ev_angle == ANGLE_DEG ? M_PI / 180 : ev_angle == ANGLE_GRA ? M_PI / 200 : 1;
    if(f <= FN_COT) {
        if(fabs(a.v) > 1e7) return none;
        num_t t = { a.v * unit, a.e * unit + (unit == 1 ? 0 : fabs(a.v * unit) * U), a.d * unit, a.de * unit, true };
        if(unit != 1 && a.e == 0 && fabs(a.v - 90 * rint(a.v / 90)) == 0 && ev_angle == ANGLE_DEG) t.e = fabs(t.v) * 2 * U;
        double s = sin(t.v), c = cos(t.v);
        num_t S = chain(t, s, c, (1 + fabs(t.v)) * U), C = chain(t, c, -s, (1 + fabs(t.v)) * U), one = { 1, 0, 0, 0, true };
        switch(f) {
        case FN_SIN: return S;
        case FN_COS: return C;
        case FN_TAN: return divide(S, C);
        case FN_SEC: return divide(one, C);
        case FN_COSEC: return divide(one, S);
        default: return divide(C, S);
        }
    }
    double v = a.v, r;
    switch(f) {
    case FN_ASIN: case FN_ACOS:
        if(fabs(v) > 1 + K * a.e) return none;
        if(v > 1) v = 1;
        if(v < -1) v = -1;
        r = sqrt(1 - v * v);
        { num_t o = chain(a, (f == FN_ASIN ? asin(v) : acos(v)) / unit, (f == FN_ASIN ? 1 : -1) / (r > 1e-8 ? r : 1e-8) / unit, 4 * U); if(r < 1e-6) { o.d = o.de = NAN; o.e = sqrt(2 * (a.e + U)) / unit + 4 * U; } return o; }
    case FN_ATAN: return chain(a, atan(v) / unit, 1 / (1 + v * v) / unit, U);
    case FN_SINH: return chain(a, sinh(v), cosh(v), fabs(v * sinh(v)) * U);
    case FN_COSH: return chain(a, cosh(v), sinh(v), fabs(v * sinh(v)) * U);
    case FN_TANH: r = tanh(v); return chain(a, r, 1 - r * r, U);
    case FN_ASINH: return chain(a, asinh(v), 1 / sqrt(1 + v * v), 0);
    case FN_ACOSH: if(v < 1 - K * a.e) return none; if(v < 1 + 1e-9) { num_t o = { 0, sqrt(2 * (a.e + fabs(v - 1))) + U, NAN, NAN, true }; return o; } return chain(a, acosh(v), 1 / sqrt(v * v - 1), U);
    case FN_ATANH: if(fabs(v) >= 1 - K * a.e) return none; return chain(a, atanh(v), 1 / (1 - v * v), U);
    case FN_LN: case FN_LOG:
        if(v <= K * a.e) return none;
        r = f == FN_LN ? 1 : 1 / log(10);
        return chain(a, f == FN_LN ? log(v) : log10(v), r / v, U);
    case FN_EXP: r = exp(v); if(r == 0) over = true; return chain(a, r, r, fabs(v * r) * U);
    case FN_SQRT: { num_t h = { 0.5, 0, 0, 0, true }; return raise(a, h, true); }
    case FN_ABS: { num_t o = a; if(about0(a)) { o.v = fabs(o.v); if(a.d != 0) o.d = o.de = NAN; } else if(v < 0) { o.v = -v; o.d = -o.d; } return o; }
    }
    return none;
}
static double const gx[5] = { 0.1488743389816312, 0.4333953941292472, 0.6794095682990244, 0.8650633666889845, 0.9739065285171717 };
static double const gw[5] = { 0.2955242247147529, 0.2692667193099963, 0.2190863625159820, 0.1494513491505806, 0.0666713443086881 };
static num_t integral(int n)
{
    num_t lo = ev(nd[n].a), hi = ev(nd[n].b);
    if(!lo.ok || !hi.ok) return none;
    double const keep = val[X];
    int const d0 = dv;
    double was = 0, now = 0, size = 0;
    dv = -1;
    for(int parts = 1; parts <= 64; parts *= 2) {
        was = now; now = size = 0;
        for(int i = 0; i < parts; i++) {
            double h = (hi.v - lo.v) / parts / 2, m = lo.v + h * (2 * i + 1);
            for(int k = 0; k < 10; k++) {
                val[X] = m + (k & 1 ? h : -h) * gx[k / 2];
                num_t f = ev(nd[n].c);
                if(!f.ok || !isfinite(f.v) || work_stop()) { val[X] = keep; dv = d0; return none; }
                now += gw[k / 2] * h * f.v;
                size += fabs(gw[k / 2] * h) * (fabs(f.v) + f.e / U);
            }
        }
        if(parts > 1 && fabs(now - was) <= 1e-13 * size) break;
    }
    val[X] = keep;
    dv = d0;
    num_t r = { now, fabs(now - was) + size * 8 * U, NAN, NAN, true };
    if(d0 < 0 || !(nd[n].has >> d0 & 1)) r.d = r.de = 0;
    return r;
}
static num_t ev_(int n);
static int fold = -1;                    /* the letter that runs; -1: nothing is kept */
static bool calculus;                   /* an integral or a derivative is in the lines: they have values of their own for letters */
static num_t ev(int n)
{
    bool const still = fold >= 0 && nd[n].op > N_VAR && !(nd[n].has >> fold & 1);
    if(still && w->is_kept[n]) return w->kept[n];
    num_t r = ev_(n);
    if(!r.ok) return r;
    if(fabs(r.v) > 1e280 || fabs(r.d) > 1e280 || r.e > 1e280 || (r.v != 0 && fabs(r.v) < 1e-280)) { over = true; return none; }
    if(still) { w->kept[n] = r; w->is_kept[n] = 1; }
    return r;
}
static num_t ev_(int n)
{
    node_t const *p = &nd[n];
    num_t a, b;
    switch(p->op) {
    case N_NUM: { num_t r = { p->v, p->v == rint(p->v) && fabs(p->v) < 9e15 ? 0 : fabs(p->v) * U, 0, 0, true }; return r; }
    case N_PI: { num_t r = { M_PI, M_PI * U, 0, 0, true }; return r; }
    case N_E: { num_t r = { M_E, M_E * U, 0, 0, true }; return r; }
    case N_VAR: { num_t r = { val[p->fn], 0, p->fn == dv, 0, true }; return r; }
    case N_ADD: case N_SUB: {
        a = ev(p->a); if(!a.ok) return none;
        b = ev(p->b); if(!b.ok) return none;
        if(p->op == N_SUB) { b.v = -b.v; b.d = -b.d; }
        num_t r = { a.v + b.v, a.e + b.e, a.d + b.d, a.de + b.de, true };
        r.e += r.v == rint(r.v) && a.e + b.e == 0 && fabs(r.v) < 9e15 ? 0 : (fabs(a.v) + fabs(b.v)) * U;
        r.de += fabs(r.d) * U;
        return r; }
    case N_MUL: a = ev(p->a); if(!a.ok) return none; b = ev(p->b); if(!b.ok) return none; return mul(a, b);
    case N_DIV: a = ev(p->a); if(!a.ok) return none; b = ev(p->b); if(!b.ok) return none; return divide(a, b);
    case N_NEG: a = ev(p->a); a.v = -a.v; a.d = -a.d; return a;
    case N_POW: {
        b = ev(p->b); if(!b.ok) return none;
        if(nd[p->a].op == N_E) { num_t r = func(FN_EXP, b); if(r.ok) r.e += fabs(r.v * b.v) * U; return r; }
        a = ev(p->a); if(!a.ok) return none;
        return raise(a, b, !nd[p->b].has); }
    case N_ROOT: {
        a = ev(p->a); if(!a.ok) return none;
        b = ev(p->b); if(!b.ok) return none;
        num_t one = { 1, 0, 0, 0, true };
        return raise(b, divide(one, a), !nd[p->a].has); }
    case N_LOGB: a = ev(p->a); if(!a.ok) return none; b = ev(p->b); if(!b.ok) return none; return divide(func(FN_LN, b), func(FN_LN, a));
    case N_FACT: {
        a = ev(p->a);
        if(!a.ok || a.v < 0 || a.v > 170 || a.v != rint(a.v)) return none;
        num_t r = { 1, 0, 0, 0, true };
        for(int i = 2; i <= (int)a.v; i++) r.v *= i;
        r.e = r.v > 9e15 ? r.v * a.v * U : 0;
        if(a.d != 0) r.d = r.de = NAN;
        return r; }
    case N_FN: a = ev(p->a); if(!a.ok) return none; return func(p->fn, a);
    case N_INT: return integral(n);
    case N_INDEF: {
        a = ev(p->a);
        if(!a.ok) return none;
        num_t r = { NAN, 0, p->b == dv ? a.v : NAN, a.e, true };
        return r; }
    case N_DIFF: {
        double const keep = val[p->b];
        int const d0 = dv;
        num_t at = { keep, 0, p->b == d0, 0, true };
        if(p->c >= 0) at = ev(p->c);
        if(!at.ok) return none;
        val[p->b] = at.v;
        dv = p->b;
        a = ev(p->a);
        dv = d0;
        val[p->b] = keep;
        if(!a.ok) return none;
        num_t r = { a.d, a.de + (at.e > 0 ? fabs(a.d) * 1e-9 : 0), NAN, NAN, true };      /* (its own slope would need a second one) */
        if(d0 < 0 || !(p->has >> d0 & 1)) r.d = r.de = 0;
        return r; }
    }
    return none;
}

/*--- texts --------------------------------------------------------------------------------------------------------------------------------*/
static void say(char const *t) { if(res->n < CK_ROWS) snprintf(res->t[res->n++], sizeof res->t[0], "%s", t); }
static void name_of(int s, char *t)
{
    if(s == X) strcpy(t, "x");
    else if(s == THETA) strcpy(t, "\xe6\x47");
    else { t[0] = (char)m2_shown_letter(s == 28 ? 'R' : 'A' + s); t[1] = 0; }
}
/* a value as a student writes it: 7/3, 5π/6, √2, else 6 figures */
static void value_text(double v, char *t, int size)
{
    double const m = fabs(v);
    char const *sg = v < 0 ? "\x87" : "";
    if(m < 1e-13) { snprintf(t, size, "0"); return; }
    if(m < 1e9) for(int q = 1; q <= 60; q++) {
        double p = rint(m * q);
        if(p > 0 && fabs(m * q - p) < 1e-11 * p) {
            if(q == 1) snprintf(t, size, "%s%ld", sg, (long)p);
            else if(q == 2 || q == 4 || q == 5 || q == 8 || q == 10 || q == 20 || q == 25 || q == 40 || q == 50) ev_num_text(v, 8, '\x87', t, size);
            else snprintf(t, size, "%s%ld/%d", sg, (long)p, q);
            return;
        }
    }
    for(int q = 1; q <= 12; q++) {
        double p = rint(m * q / M_PI);
        if(p > 0 && p < 100 && fabs(m * q / M_PI - p) < 1e-11 * p) {
            char n[16] = "";
            if(p != 1) snprintf(n, sizeof n, "%ld", (long)p);
            if(q == 1) snprintf(t, size, "%s%s\xe6\x4f", sg, n);
            else snprintf(t, size, "%s%s\xe6\x4f/%d", sg, n, q);
            return;
        }
    }
    double sq = rint(v * v);
    if(sq < 200 && fabs(v * v - sq) < 1e-12 * sq) { snprintf(t, size, "%s\x86%ld", sg, (long)sq); return; }
    ev_num_text(v, 6, '\x87', t, size);
}
static bool turn_unit(void) { return !rad && ev_angle == ANGLE_DEG && (A.trig || B.trig); }
static void place(int s, double x, char *t, int size)       /* x=2 */
{
    char v[32], nm[4];
    value_text(x, v, sizeof v);
    name_of(s, nm);
    snprintf(t, size, "%s=%s%s", nm, v, turn_unit() ? "\x9c" : "");
}
/* where the letters are now: "x=2, a=3" (those of has) */
static void places(uint32_t has, char *t, int size)
{
    int n = 0;
    t[0] = 0;
    for(int k = 0; k < LETTERS; k++) {
        int s = (k + X) % LETTERS;
        if(!(has >> s & 1)) continue;
        char one[48];
        place(s, val[s], one, sizeof one);
        n = txt_add(t, size, n, "%s%s", n ? ", " : "", one);
    }
}
char const *chk_head(chk_t const *r) { return r->verdict == CK_FOLLOWS ? "Follows" : r->verdict == CK_NOT ? "Doesn't follow" : "Can't tell"; }
static void done(int verdict, int slip) { res->verdict = (uint8_t)verdict; res->slip = (uint8_t)slip; }

/* part from..end of a line as it is shown; false: it has something that isn't a row of characters (a root, a fraction) */
static bool piece(char const *s, int from, int end, char *t, int size)
{
    int n = 0;
    for(int i = from; i < end; ) {
        if(n > size - 8 || n > 24) return false;
        char const *p = s + i;
        if(!strncmp(p, "theta", 5)) { memcpy(t + n, "\xe6\x47", 2); n += 2; i += 5; }
        else if(!strncmp(p, "pi", 2)) { memcpy(t + n, "\xe6\x4f", 2); n += 2; i += 2; }
        else if(!strncmp(p, "^(", 2) && digit(p[2]) && p[3] == ')') { t[n++] = (char)0xe5; t[n++] = (char)(0xc0 + p[2] - '0'); i += 4; }
        else if(p[0] == '^' && digit(p[1]) && !digit(p[2])) { t[n++] = (char)0xe5; t[n++] = (char)(0xc0 + p[1] - '0'); i += 2; }
        else if(*p == '^' || *p == '/' || *p == '`' || !strncmp(p, "((", 2) || !strncmp(p, "sqrt", 4) || !strncmp(p, "root", 4) || !strncmp(p, "abs", 3) || !strncmp(p, "int", 3) || !strncmp(p, "diff", 4) || !strncmp(p, "logb", 4)) return false;
        else if(*p == '*') { t[n++] = '\xa9'; i++; }
        else if(*p == '~' || *p == '-') { t[n++] = '\x87'; i++; }
        else if(*p >= 'A' && *p <= 'Z') { t[n++] = (char)m2_shown_letter(*p); i++; }
        else { t[n++] = *p; i++; }
    }
    t[n] = 0;
    return n > 0;
}

/*--- two expressions ----------------------------------------------------------------------------------------------------------------------*/
enum { C_SAME, C_DIFF, C_CLOSE, C_NOTHING };
static bool by_slope;                   /* the slopes are what is compared: an integral without limits */
static bool deriv1;                     /* line 1's slope with line 2's value (its derivative) */
static bool deriv2;                     /* line 1's value with line 2's slope (its integral) */
typedef struct { double v, e; bool ok; } side_t;
static side_t side(int n, bool slope)
{
    num_t a = ev(n);
    side_t s = { slope ? a.d : a.v, slope ? a.de : a.e, a.ok };
    if(a.ok && (!isfinite(s.v) || !isfinite(s.e))) { s.ok = true; s.v = NAN; }
    return s;
}
static int near_(side_t a, side_t b)
{
    if(!isfinite(a.v) || !isfinite(b.v)) return C_NOTHING;
    double d = fabs(a.v - b.v), e = a.e + b.e, m = fabs(a.v) > fabs(b.v) ? fabs(a.v) : fabs(b.v);
    if(d > FAR * e && d > 1e-9 * m) return C_DIFF;
    if(d <= K * e) return K * e <= 1e-7 * (m > 1e-3 ? m : 1e-3) ? C_SAME : C_NOTHING;
    return C_CLOSE;
}
static double const friendly[] = { 2, 3, 1, -1, -2, 5, 0.5, 4, -3, 0, 10, 0.1, -0.5, 7, 1.5, -5, 20, 0.25, -10, 50, -0.1, 100, 0.01, -50, 1000, -100, 0.9, 1.1, -0.9, -1.1, 6.3, -6.3 };
static double const friendly_deg[] = { 20, 50, 100, 10, 40, -20, 200, 70, 250, 300, -50, 130, 160, 1, 5, -100, 340, 85, 95, -170, 400, 0, 30, 60, 90, 15, -5, 0.5, 171, 260, 350, -350 };
#define NFR ((int)(sizeof friendly / sizeof *friendly))
static unsigned seed;
static double roll(void) { seed = seed * 1103515245u + 12345u; return (seed >> 8 & 0xffff) / 65536.; }
static void put_values(uint32_t has, int i, bool deg)
{
    int k = 0;
    for(int s = 0; s < LETTERS; s++) {
        int q = (s + X) % LETTERS;
        if(!(has >> q & 1)) continue;
        double x = i < NFR ? (deg ? friendly_deg : friendly)[(i + k * 5 + (k ? i * k : 0)) % NFR] : (roll() < 0.4 ? -1 : 1) * (deg ? 400 * roll() : exp(9 * roll() - 4.5));
        if(k && i < 8) x = fabs(x) + (x == 0);
        val[q] = x;
        k++;
    }
}
typedef struct { int how; uint32_t has; double at[LETTERS]; side_t a, b; int good; bool less, more; double less_at[LETTERS]; } pair_t;
static void pair_at(int a, int b, pair_t *r)                /* the two at val[] */
{
    over = false;
    side_t p = side(a, by_slope || deriv1), q = side(b, by_slope || deriv2);
    if(over) return;
    if(p.ok != q.ok) {
        if(isfinite(p.ok ? p.v : q.v)) { if(p.ok) { if(!r->less) memcpy(r->less_at, val, sizeof val); r->less = true; } else r->more = true; }
        return;
    }
    if(!p.ok) return;
    int c = near_(p, q);
    if(c == C_SAME) { r->good++; return; }
    if(c == C_CLOSE && r->how == C_SAME) r->how = C_CLOSE;
    if(c == C_DIFF && r->how != C_DIFF) { r->how = C_DIFF; memcpy(r->at, val, sizeof val); r->a = p; r->b = q; }
}
static void find_switches(int n, int s, void (*f)(int));
static void scan(int l, int r, int s, double lo, double hi, bool trig);
static int scan_s, scan_deg;
static void scan_switch(int n) { scan(n, -1, scan_s, 0, 0, scan_deg); }
static int crit_order(void const *a, void const *b) { double p = ((crit_t const *)a)->x, q = ((crit_t const *)b)->x; return p < q ? -1 : p > q; }
/* are nodes a and b the same for every value of the letters? */
static void compare(int a, int b, pair_t *r)
{
    bool const trig = A.trig || B.trig, deg = trig && !rad && ev_angle != ANGLE_RAD;
    memset(r, 0, sizeof *r);
    r->has = nd[a].has | nd[b].has;
    seed = 7919;
    int const n = r->has ? bits(r->has) == 1 ? 52 : 90 : 1;
    for(int i = 0; i < n && r->how != C_DIFF && !work_stop(); i++) { put_values(r->has, i, deg); pair_at(a, b, r); }
    if(r->how == C_DIFF || bits(r->has) != 1) return;
    /* on each side of where something in it changes */
    int s = 0;
    while(!(r->has >> s & 1)) s++;
    ncrit = 0;
    full = false;
    scan_s = s;
    scan_deg = trig;
    find_switches(a, s, scan_switch);
    find_switches(b, s, scan_switch);
    qsort(w->crit, (size_t)ncrit, sizeof *w->crit, crit_order);
    for(int i = 0; i <= ncrit && ncrit && r->how != C_DIFF; i++) {
        double lo = i ? w->crit[i - 1].x : w->crit[0].x - 3, hi = i < ncrit ? w->crit[i].x : w->crit[ncrit - 1].x + 3;
        if(hi - lo < 1e-9) continue;
        val[s] = lo + (hi - lo) * 0.37; pair_at(a, b, r);
        if(r->how != C_DIFF) { val[s] = lo + (hi - lo) * 0.81; pair_at(a, b, r); }
    }
    if(full && r->how == C_SAME) r->how = C_CLOSE;
}
/* the arguments of roots, logarithms, moduli, and the bottoms of fractions */
static void find_switches(int n, int s, void (*f)(int))
{
    if(n < 0 || !(nd[n].has >> s & 1)) return;
    node_t const *p = &nd[n];
    if(p->op == N_VAR || p->op == N_NUM) return;
    if(p->op == N_FN && (p->fn == FN_LN || p->fn == FN_LOG || p->fn == FN_SQRT || p->fn == FN_ABS)) f(p->a);
    if(p->op == N_DIV && (nd[p->b].has >> s & 1)) f(p->b);
    if(p->op == N_ROOT || p->op == N_LOGB) f(p->b);
    if(p->op == N_POW && (nd[p->a].has >> s & 1) && nd[p->b].op != N_NUM) f(p->a);
    if(p->op == N_INT) { find_switches(p->a, s, f); find_switches(p->b, s, f); return; }
    find_switches(p->a, s, f);
    if(p->op != N_INDEF && p->op != N_DIFF) find_switches(p->b, s, f);
}

/*--- where an equation or inequality can change -------------------------------------------------------------------------------------------*/
static num_t diff_at(int l, int r, double x)
{
    val[scan_s] = x;
    num_t a = ev(l);
    if(!a.ok || r < 0) return a;
    num_t b = ev(r);
    if(!b.ok) return b;
    if(!isfinite(a.v) || !isfinite(b.v)) return none;
    num_t o = { a.v - b.v, a.e + b.e + (a.e + b.e > 0 || a.v - b.v != rint(a.v - b.v) ? (fabs(a.v) + fabs(b.v)) * U : 0), a.d - b.d, a.de + b.de, true };
    return o;
}
static double slack(num_t f, double dx) { return K * f.e + (isfinite(f.d) ? K * fabs(f.d) * dx : 0); }
static int fl, fr;                      /* what is scanned */
static num_t F(double x) { return diff_at(fl, fr, x); }
static void add_crit(double x, double dx)
{
    if(!isfinite(x)) return;
    if(x == 0) x = 0;                   /* (no -0) */
    /* 3, not 2.9999999999: a whole number or a small fraction where the line says 0, or just by an end */
    double best = x, m = fabs(x) > 1 ? fabs(x) : 1;
    for(int q = 1; q <= 12; q++) {
        double c = rint(x * q) / q;
        if(fabs(c - x) > 1e-6 * m) continue;
        num_t f = F(c);
        if((f.ok && fabs(f.v) <= K * f.e) || fabs(c - x) <= 1e-11 * m) { best = c; dx = 0; break; }
    }
    double t = fabs(best) * 4 * U;
    if(best != rint(best) && dx < t) dx = t;
    for(int i = 0; i < ncrit; i++) if(fabs(w->crit[i].x - best) <= 1e-9 * m) { if(dx < w->crit[i].dx) w->crit[i] = (crit_t){ best, dx }; return; }
    if(ncrit >= CRITS) { full = true; return; }
    w->crit[ncrit++] = (crit_t){ best, dx };
}
static void cross(double a, double b, bool up)              /* below 0 at a if up */
{
    for(int i = 0; i < 100; i++) {
        double m = a + (b - a) / 2;
        if(m == a || m == b) break;
        num_t f = F(m);
        if(!f.ok) { b = m; continue; }                      /* (a pole, or a gap: its edge) */
        if(f.v == 0) { a = b = m; break; }
        if((f.v < 0) == up) a = m; else b = m;
    }
    add_crit(a + (b - a) / 2, 0);
}
static void between(double a, num_t p, double b, num_t q)
{
    if(fabs(p.v) <= K * p.e) add_crit(a, 0);
    if(fabs(q.v) <= K * q.e) add_crit(b, 0);
    if(fabs(p.v) <= K * p.e || fabs(q.v) <= K * q.e) return;
    if((p.v < 0) != (q.v < 0)) { cross(a, b, p.v < 0); return; }
    /* towards 0, then away: it may touch it, or cross it twice */
    if(!(p.v * p.d < 0 && q.v * q.d > 0)) return;
    double lo = a, hi = b;
    for(int i = 0; i < 60; i++) {
        double m = lo + (hi - lo) / 2;
        if(m == lo || m == hi) break;
        num_t f = F(m);
        if(!f.ok) { add_crit(m, 0); return; }
        if((f.v < 0) != (p.v < 0) && f.v != 0) { cross(a, m, p.v < 0); cross(m, b, p.v > 0); return; }
        if(!isfinite(f.d) || f.v == 0) { lo = hi = m; break; }
        if(p.v * f.d < 0) lo = m; else hi = m;
    }
    double m = lo + (hi - lo) / 2;
    num_t f = F(m);
    if(f.ok && fabs(f.v) <= K * f.e + 1e-13 * fabs(p.v)) add_crit(m, 1e-9 * (fabs(m) + 1e-3));
}
static void edge(double a, double b, num_t q, bool in_b)    /* it has a value at one of them only */
{
    double out_ = in_b ? a : b, in = in_b ? b : a;
    for(int i = 0; i < 80; i++) {
        double m = out_ + (in - out_) / 2;
        if(m == out_ || m == in) break;
        if(F(m).ok) in = m; else out_ = m;
    }
    add_crit(out_ + (in - out_) / 2, 0);
    /* and what is close to it: ln x = -5 */
    double far = in_b ? b : a, x1 = far;
    num_t f1 = q;
    for(int i = 0; i < 40; i++) {
        double x2 = in + (far - in) * pow(0.5, i + 1);
        if(fabs(x2 - in) < 1e-12 * (fabs(in) + 1e-6)) break;
        num_t f2 = F(x2);
        if(!f2.ok) break;
        if(in_b) between(x2, f2, x1, f1); else between(x1, f1, x2, f2);
        x1 = x2; f1 = f2;
    }
}
/* n as a polynomial over a polynomial in s; false: it is none */
typedef struct { double c[DEG_MAX + 1]; int d; } poly_t;
static void p_trim(poly_t *a) { double m = 0; for(int i = 0; i <= a->d; i++) if(fabs(a->c[i]) > m) m = fabs(a->c[i]); while(a->d > 0 && fabs(a->c[a->d]) <= 1e-13 * m) a->d--; }
static bool p_mul(poly_t const *a, poly_t const *b, poly_t *r)
{
    poly_t t = { { 0 }, a->d + b->d };
    if(t.d > DEG_MAX) return false;
    for(int i = 0; i <= a->d; i++) for(int j = 0; j <= b->d; j++) t.c[i + j] += a->c[i] * b->c[j];
    p_trim(&t);
    *r = t;
    return true;
}
static void p_add(poly_t const *a, poly_t const *b, double k, poly_t *r)
{
    poly_t t = { { 0 }, a->d > b->d ? a->d : b->d };
    for(int i = 0; i <= t.d; i++) t.c[i] = (i <= a->d ? a->c[i] : 0) + k * (i <= b->d ? b->c[i] : 0);
    p_trim(&t);
    *r = t;
}
static bool p_same(poly_t const *a, poly_t const *b) { if(a->d != b->d) return false; for(int i = 0; i <= a->d; i++) if(a->c[i] != b->c[i]) return false; return true; }
static bool rational(int n, int s, poly_t *t, poly_t *b)
{
    node_t const *p = &nd[n];
    poly_t t2, b2;
    *b = (poly_t){ { 1 }, 0 };
    if(!(p->has >> s & 1)) { num_t v = ev(n); if(!v.ok || !isfinite(v.v)) return false; *t = (poly_t){ { v.v }, 0 }; return true; }
    switch(p->op) {
    case N_VAR: *t = (poly_t){ { 0, 1 }, 1 }; return true;
    case N_NEG: if(!rational(p->a, s, t, b)) return false; for(int i = 0; i <= t->d; i++) t->c[i] = -t->c[i]; return true;
    case N_ADD: case N_SUB:
        if(!rational(p->a, s, t, b) || !rational(p->b, s, &t2, &b2)) return false;
        if(!p_same(b, &b2)) { if(!p_mul(t, &b2, t) || !p_mul(&t2, b, &t2) || !p_mul(b, &b2, b)) return false; }
        p_add(t, &t2, p->op == N_ADD ? 1 : -1, t);
        return true;
    case N_MUL: return rational(p->a, s, t, b) && rational(p->b, s, &t2, &b2) && p_mul(t, &t2, t) && p_mul(b, &b2, b);
    case N_DIV: return rational(p->a, s, t, b) && rational(p->b, s, &t2, &b2) && p_mul(t, &b2, t) && p_mul(b, &t2, b);
    case N_POW: {
        if(nd[p->b].has >> s & 1) return false;
        num_t e = ev(p->b);
        if(!e.ok || e.v != rint(e.v) || fabs(e.v) > DEG_MAX || !rational(p->a, s, &t2, &b2)) return false;
        *t = (poly_t){ { 1 }, 0 };
        for(int i = 0; i < (int)fabs(e.v); i++) if(!p_mul(t, &t2, t) || !p_mul(b, &b2, b)) return false;
        if(e.v < 0) { poly_t k = *t; *t = *b; *b = k; }
        return true; }
    }
    return false;
}
/* every root of a, real or not (Durand and Kerner) */
static void p_roots(poly_t const *a, double *re, double *im)
{
    int const n = a->d;
    double big = 0;
    for(int i = 0; i < n; i++) { double q = pow(fabs(a->c[i] / a->c[n]), 1. / (n - i)); if(q > big) big = q; }
    if(big == 0) big = 1;
    for(int i = 0; i < n; i++) { re[i] = big * cos(0.7 + 6.283185307 * i / n); im[i] = big * sin(0.7 + 6.283185307 * i / n); }
    for(int k = 0; k < 200; k++) {
        double moved = 0;
        for(int i = 0; i < n; i++) {
            double pr = a->c[n], pi = 0, qr = a->c[n], qi = 0;
            for(int j = n - 1; j >= 0; j--) { double t = pr * re[i] - pi * im[i] + a->c[j]; pi = pr * im[i] + pi * re[i]; pr = t; }
            for(int j = 0; j < n; j++) if(j != i) { double u = re[i] - re[j], v = im[i] - im[j], t = qr * u - qi * v; qi = qr * v + qi * u; qr = t; }
            double m = qr * qr + qi * qi;
            if(m == 0) { re[i] += big * 1e-3; im[i] += big * 1e-3; moved = 1; continue; }
            double dr = (pr * qr + pi * qi) / m, di = (pi * qr - pr * qi) / m;
            re[i] -= dr; im[i] -= di;
            if(fabs(dr) + fabs(di) > moved) moved = fabs(dr) + fabs(di);
        }
        if(moved < 1e-14 * big) break;
    }
}
static int order(void const *a, void const *b) { double p = *(double const *)a, q = *(double const *)b; return p < q ? -1 : p > q; }
/* places where l-r (r -1: l) is 0, changes sign, or has a value no longer, for the letter s. A range, or lo = hi: everywhere (trig: 0 to two turns) */
static double turn(void) { return rad || ev_angle == ANGLE_RAD ? 2 * M_PI : ev_angle == ANGLE_DEG ? 360 : 400; }
static double fastest(int n, int s)     /* the most x is multiplied by inside a sin, cos ... */
{
    double m = 0;
    if(n < 0 || !(nd[n].has >> s & 1)) return 0;
    node_t const *p = &nd[n];
    if(p->op == N_VAR) return 0;
    if(p->op == N_FN && p->fn <= FN_COT) {
        int const d0 = dv;
        dv = s;
        num_t a = ev(p->a);
        dv = d0;
        m = a.ok && isfinite(a.d) ? fabs(a.d) : 1;
    }
    double a = fastest(p->a, s), b = p->op == N_INDEF || p->op == N_DIFF ? 0 : fastest(p->b, s);
    return a > m ? (a > b ? a : b) : b > m ? b : m;
}
static bool many;                       /* several letters, tried with many values: a coarser look each time */
static void scan(int l, int r, int s, double lo, double hi, bool trig)
{
    int const l0 = fl, r0 = fr, s0 = scan_s, d0 = dv;
    double const keep = val[s];
    fl = l; fr = r; scan_s = s; dv = s;
    int n = 0;
    double *g = w->grid;
    int const fold0 = fold;
    fold = -1;
    if(!calculus) { memset(w->is_kept, 0, sizeof w->is_kept); fold = s; }
    /* a straight line: its one root */
    double const tx[4] = { 0, 1, -3.7, 12.6 };
    num_t f[4];
    bool line = true;
    for(int i = 0; i < 4; i++) { f[i] = F(tx[i]); if(!f[i].ok || !isfinite(f[i].v)) line = false; }
    for(int i = 2; i < 4 && line; i++) if(fabs(f[0].v + (f[1].v - f[0].v) * tx[i] - f[i].v) > K * (13 * (f[0].e + f[1].e) + f[i].e + U * fabs(f[i].v))) line = false;
    if(line && !(nd[l].op == N_FN && trig)) {
        double k = f[1].v - f[0].v;
        if(fabs(k) > K * (f[0].e + f[1].e)) add_crit(-f[0].v / k, 0);
        goto out;
    }
    double seeds[2 * DEG_MAX + 2];
    int ns = 0;
    poly_t t, b, t2, b2;
    bool rat = rational(l, s, &t, &b);
    if(rat && r >= 0) {
        rat = rational(r, s, &t2, &b2);
        if(rat && !p_same(&b, &b2)) rat = p_mul(&t, &b2, &t) && p_mul(&t2, &b, &t2) && p_mul(&b, &b2, &b);
        if(rat) p_add(&t, &t2, -1, &t);
    }
    bool sure = rat;                    /* its roots are known, and none could be real or not: no need to look everywhere */
    if(rat) for(int k = 0; k < 2; k++) {
        poly_t const *p = k ? &b : &t;
        double re[DEG_MAX], im[DEG_MAX];
        if(!p->d) continue;
        p_roots(p, re, im);
        for(int i = 0; i < p->d; i++) {
            if(fabs(im[i]) < 1e-3 * (fabs(re[i]) + 1e-3)) seeds[ns++] = re[i];
            else if(fabs(im[i]) < 0.05 * (fabs(re[i]) + 0.05)) sure = false;
        }
    }
    if(lo < hi || trig) {
        double q = fastest(l, s), q2 = fastest(r, s);
        if(q2 > q) q = q2;
        if(q < 1) q = 1;
        if(lo >= hi) { lo = -turn(); hi = turn(); }
        n = (int)((hi - lo) / turn() * 40 * q) + 40;
        if(n > GRID - 100) { n = GRID - 100; if((hi - lo) / turn() * 12 * q > n) full = true; }
        for(int i = 0; i <= n; i++) g[i] = lo + (hi - lo) * i / n;
        n++;
    }
    else {
        for(int i = -150; i <= 150; i += sure ? 25 : many ? 2 : 1) g[n++] = i ? sinh(0.0815 * i) : 0;
    }
    for(int i = 0; i < ns; i++) {
        double h = 1e-3 * (fabs(seeds[i]) + 1e-2);
        g[n++] = seeds[i] - h; g[n++] = seeds[i] + h;
    }
    qsort(g, (size_t)n, sizeof *g, order);
    num_t p = F(g[0]);
    for(int i = 1; i < n && !work_stop(); i++) {
        if(g[i] == g[i - 1]) continue;
        num_t q = F(g[i]);
        if(p.ok && q.ok && isfinite(p.v) && isfinite(q.v)) between(g[i - 1], p, g[i], q);
        else if(p.ok != q.ok) edge(g[i - 1], g[i], p.ok ? p : q, q.ok);
        p = q;
    }
    /* a polynomial's roots are all known: each has to be among them */
    for(int i = 0; i < ns; i++) {
        bool there = false;
        for(int k = 0; k < ncrit; k++) if(fabs(w->crit[k].x - seeds[i]) <= 2e-3 * (fabs(seeds[i]) + 1e-2)) there = true;
        if(!there && !(lo < hi && (seeds[i] < lo || seeds[i] > hi))) {
            num_t z = F(seeds[i]);
            if(z.ok && fabs(z.v) <= FAR * z.e) full = true;     /* (one with a small part that isn't real can look like it) */
        }
    }
out:
    if(fold0 >= 0) memset(w->is_kept, 0, sizeof w->is_kept);
    fold = fold0;
    fl = l0; fr = r0; scan_s = s0; dv = d0;
    val[s] = keep;
}

/*--- is a line true? ----------------------------------------------------------------------------------------------------------------------*/
enum { T_NO, T_YES, T_CLOSE };
static bool no_value;                   /* it was false for want of a value */
static bool rounds;                     /* an = that holds within the rounding only */
static int rel_true(rel_t const *q, double dx)
{
    num_t f = diff_at(q->l, q->r, val[scan_s]);
    if(!f.ok || !isfinite(f.v)) { no_value = true; return T_NO; }
    double tol = slack(f, dx);
    if(q->kind == R_EQ && fabs(f.v) <= tol && f.e > 0) rounds = true;
    if(q->kind == R_EQ) return fabs(f.v) <= tol ? T_YES : fabs(f.v) > FAR * f.e + (isfinite(f.d) ? 1e3 * fabs(f.d) * dx : 0) ? T_NO : T_CLOSE;
    if(fabs(f.v) <= tol) return q->kind == R_LE || q->kind == R_GE ? T_YES : T_NO;
    return (f.v < 0) == (q->kind == R_LT || q->kind == R_LE) ? T_YES : T_NO;
}
static int is_true(line_t const *l, double dx)
{
    int any = T_NO;
    no_value = false;
    dv = scan_s;
    for(int i = 0; i < l->n; ) {
        int all = T_YES, g = l->group[i];
        for(; i < l->n && l->group[i] == g; i++) {
            int t = rel_true(&l->rel[i], dx);
            if(t == T_NO) all = T_NO;
            else if(t == T_CLOSE && all == T_YES) all = T_CLOSE;
        }
        if(all == T_YES) { any = T_YES; break; }
        if(all == T_CLOSE) any = T_CLOSE;
    }
    if(any == T_YES) no_value = false;
    return any;
}

#define MAXD 8
typedef struct {
    int nlost, nadd, nboth;             /* solutions of line 1 that line 2 hasn't, of line 2 that line 1 hasn't, of both (places looked at) */
    double lost[MAXD], add[MAXD], both[MAXD];
    bool lost_in[MAXD], add_in[MAXD];   /* a stretch of them, not one */
    bool lost_nv;                       /* every one lost for want of a value in line 2 */
    bool open;                          /* something was too close to call, or not all places are known */
} sets_t;
/* kept by size, the ones to name first: 90, -90, 270 */
static bool sooner(double a, double b) { return fabs(a) < fabs(b) * (1 - 1e-9) || (fabs(a) <= fabs(b) * (1 + 1e-9) && a > b); }
static void note(double *t, int *n, bool *in, double x, bool stretch)
{
    int i = *n;
    if(i == MAXD) { if(!sooner(x, t[MAXD - 1])) return; i--; }
    else ++*n;
    for(; i > 0 && sooner(x, t[i - 1]); i--) { t[i] = t[i - 1]; if(in) in[i] = in[i - 1]; }
    t[i] = x;
    if(in) in[i] = stretch;
}
static void look(line_t const *a, line_t const *b, double x, double dx, bool stretch, sets_t *o)
{
    val[scan_s] = x;
    over = false;
    rounds = false;
    int p = is_true(a, dx);
    bool const pr = rounds;
    rounds = false;
    int q = is_true(b, dx);
    bool nv = no_value;
    if(over) return;
    if(!stretch) {                                          /* a real solution is a place: beside it the = holds no longer */
        double h = 1e-3 * (fabs(x) + 1e-2);
        bool all[2] = { p == T_YES && pr, q == T_YES && rounds };
        for(int k = 0; k < 2; k++) for(int i = -1; i <= 1 && all[k]; i += 2) { val[scan_s] = x + i * h; over = false; if(is_true(k ? b : a, 0) != T_YES && !over) all[k] = false; }
        over = false;
        val[scan_s] = x;
        if((all[0] || all[1]) && p != q) { o->open = true; return; }
    }
    if(stretch && p != q && ((p == T_YES && pr) || (q == T_YES && rounds))) { o->open = true; return; }      /* (e^x+1=1 at x=-50: only its rounding makes it so) */
    if(p == T_CLOSE || q == T_CLOSE) { o->open = true; return; }
    if(p == T_YES && q == T_YES) note(o->both, &o->nboth, NULL, x, stretch);
    if(p == T_YES && q == T_NO) { note(o->lost, &o->nlost, o->lost_in, x, stretch); if(!nv) o->lost_nv = false; }
    if(p == T_NO && q == T_YES) note(o->add, &o->nadd, o->add_in, x, stretch);
}
/* for the letter s, the others as they are */
static void sets(line_t const *a, line_t const *b, int s, double lo, double hi, sets_t *o)
{
    bool const trig = a->trig || b->trig;
    memset(o, 0, sizeof *o);
    o->lost_nv = true;
    ncrit = 0;
    full = false;
    scan_s = s;
    scan_deg = trig;
    for(int k = 0; k < 2; k++) {
        line_t const *l = k ? b : a;
        for(int i = 0; i < l->n; i++) {
            scan(l->rel[i].l, l->rel[i].r, s, lo, hi, trig);
            if(l->rel[i].kind != R_EQ) { find_switches(l->rel[i].l, s, scan_switch); find_switches(l->rel[i].r, s, scan_switch); }
        }
    }
    if(lo < hi) { add_crit(lo, 0); add_crit(hi, 0); }
    scan_s = s;
    if(full || work_stop()) o->open = true;
    qsort(w->crit, (size_t)ncrit, sizeof *w->crit, crit_order);
    for(int i = 0; i < ncrit; i++) if(lo >= hi || (w->crit[i].x >= lo - 1e-9 && w->crit[i].x <= hi + 1e-9)) look(a, b, w->crit[i].x, w->crit[i].dx, false, o);
    for(int i = 0; i <= ncrit; i++) {
        double p = i ? w->crit[i - 1].x : (ncrit ? w->crit[0].x : 0) - 10, q = i < ncrit ? w->crit[i].x : (ncrit ? w->crit[ncrit - 1].x : 0) + 10;
        if(lo < hi && (!i || i == ncrit)) continue;
        if(q - p < 1e-9 * (1 + fabs(p))) continue;
        double nice = rint(p + (q - p) / 2);                /* (a whole number to show, if there is one) */
        look(a, b, nice > p && nice < q ? nice : p + (q - p) * 0.5, 0, true, o);
        look(a, b, p + (q - p) * 0.29, 0, true, o);
    }
}

/*--- verdicts -----------------------------------------------------------------------------------------------------------------------------*/
/* line 2 is only answers: x=2,x=-3; x>4 */
static bool solved(line_t const *l, int s)
{
    for(int i = 0; i < l->n; i++) if(nd[l->rel[i].l].op != N_VAR || nd[l->rel[i].l].fn != s || nd[l->rel[i].r].has >> s & 1) return false;
    return l->n > 0 && !l->expr;
}
/* each relation holds at one value of the letter, no sin or cos left: 2x=30,2x=150 */
static bool answers(line_t const *l, int s)
{
    if(l->trig || l->expr) return false;
    for(int i = 0; i < l->n; i++) {
        poly_t t, b, t2, b2;
        if(l->rel[i].kind != R_EQ || !rational(l->rel[i].l, s, &t, &b) || !rational(l->rel[i].r, s, &t2, &b2) || t.d > 1 || b.d || t2.d > 1 || b2.d) return false;
    }
    return true;
}
/* one = in each: is one side less the other the same but for a number in front? 1 a positive one, -1, 0 no */
static int multiple(line_t const *a, line_t const *b)
{
    if(a->n != 1 || b->n != 1) return 0;
    uint32_t has = a->has | b->has;
    double k = 0;
    int good = 0;
    seed = 7919;
    int const s0 = scan_s;
    double keep[LETTERS];
    memcpy(keep, val, sizeof val);
    scan_s = LETTERS - 1;
    for(int i = 0; i < 60; i++) {
        put_values(has, i, (a->trig || b->trig) && ev_angle != ANGLE_RAD && !rad);
        dv = -1;
        num_t p = diff_at(a->rel[0].l, a->rel[0].r, val[scan_s]), q = diff_at(b->rel[0].l, b->rel[0].r, val[scan_s]);
        if(p.ok != q.ok) { good = 0; break; }
        if(!p.ok || about0(p) || fabs(p.v) < 1e6 * p.e) { if(p.ok && about0(p) && !about0(q) && p.v == 0) { good = 0; break; } continue; }
        double r = q.v / p.v, e = (q.e + fabs(r) * p.e) / fabs(p.v) + fabs(r) * U;
        if(k == 0) { if(fabs(q.v) < 1e6 * q.e) { good = 0; break; } k = r; }
        if(fabs(r - k) > K * e + 1e-13 * fabs(k)) { good = 0; break; }
        good++;
    }
    scan_s = s0;
    memcpy(val, keep, sizeof val);
    return good >= 12 ? (k > 0 ? 1 : -1) : 0;
}
static int flipped(int k) { return k == R_LT ? R_GT : k == R_GT ? R_LT : k == R_LE ? R_GE : k == R_GE ? R_LE : k; }
/* a typed decimal b that is a rounded to its places */
static bool rounded_to(double a, double b, int dp) { return dp && fabs(b) > 20 * pow(10, -dp) * 0.999 && fabs(a - b) <= 0.5000001 * pow(10, -dp); }
static int places_of(int n) { while(nd[n].op == N_NEG) n = nd[n].a; return nd[n].op == N_NUM ? nd[n].dp : 0; }

static void two_values(pair_t const *p, char const *lhs)
{
    char at[120], n[32], a[48], b[48], t[112];
    memcpy(val, p->at, sizeof val);
    places(p->has, at, sizeof at);
    value_text(p->a.v, n, sizeof n);
    snprintf(a, sizeof a, "%s%s", lhs, n);
    value_text(p->b.v, n, sizeof n);
    snprintf(b, sizeof b, "%s%s", lhs, n);
    /* (whole sentences: every language has its own order) */
    if(!p->has) snprintf(t, sizeof t, "Line 1 gives %s", a);
    else if(deriv1 || (by_slope && !deriv2)) snprintf(t, sizeof t, "At %s the derivative of line 1 is %s", at, a);
    else snprintf(t, sizeof t, deriv2 ? "At %s line 1 is %s" : "At %s line 1 gives %s", at, a);
    say(t);
    snprintf(t, sizeof t, deriv2 || by_slope ? "and the derivative of line 2 is %s" : "and line 2 gives %s", b);
    say(t);
}
static bool try_expr(int a, int b) { pair_t r; compare(a, b, &r); return r.how == C_SAME && r.good >= (r.has ? 8 : 1); }

/* one wrong sign: the + or - of a line 2 that would be right with the other one. again: is it right now? */
static bool sign_slip(int first, int last, bool (*again)(void))
{
    int tried = 0;
    for(int i = first; i < last && tried < 14; i++) {
        node_t *p = &nd[i];
        int const op = p->op;
        if(op != N_ADD && op != N_SUB && op != N_NEG) continue;
        tried++;
        if(op == N_NEG) { p->op = N_MUL; p->b = (int16_t)number(1, P0); if(bad) return false; }
        else p->op = op == N_ADD ? N_SUB : N_ADD;
        bool ok = again();
        p->op = (uint8_t)op;
        if(op == N_NEG) { p->b = -1; nn--; }
        if(!ok) continue;
        char t[48], to[52], u[112];
        int const k = op == N_NEG ? p->a : p->b;
        char const *was = op == N_ADD ? "+" : "\x87", *right = op == N_ADD ? "\x87" : "+";
        if(piece(B.s, nd[k].at, nd[k].end, t, sizeof t)) {
            snprintf(to, sizeof to, "%s%s", op == N_NEG ? "" : right, t);
            snprintf(u, sizeof u, "A sign: %s%s should be %s", was, t, to);
        }
        else snprintf(u, sizeof u, "One sign is wrong: with the other one it follows");
        say(u);
        res->slip = SLIP_SIGN;
        return true;
    }
    return false;
}
static int ax, bx, b0, b1;              /* what is compared; line 2's nodes */
static bool again_expr(void) { return try_expr(ax, bx); }
static bool whole_sign(int16_t *side, bool (*again)(void))      /* the other sign for all of a side */
{
    int const was = *side, n0 = nn, n = node(N_NEG, was, -1, P0);
    if(bad) return false;
    *side = (int16_t)n;
    bool ok = again();
    *side = (int16_t)was;
    nn = n0;
    if(!ok) return false;
    say("A sign: with the other sign for all of it, it follows");
    res->slip = SLIP_SIGN;
    return true;
}
static int16_t whole;
static bool again_whole(void) { return try_expr(ax, whole); }

static void expressions(int a, int b, char const *lhs)
{
    pair_t p;
    char t[112];
    ax = a; bx = b;
    compare(a, b, &p);
    if(work_stop()) { done(CK_CANT, 0); say("Stopped"); return; }
    if(p.how == C_DIFF) {
        double m = fabs(p.a.v) > fabs(p.b.v) ? fabs(p.a.v) : fabs(p.b.v);
        int dp = places_of(b);
        if(!p.has && rounded_to(p.a.v, p.b.v, dp)) {
            char v[32];
            ev_num_text(p.a.v, 10, '\x87', v, sizeof v);
            snprintf(t, sizeof t, "Rounded: line 1 is %s", v);
            say(t);
            done(CK_FOLLOWS, SLIP_ROUND);
            return;
        }
        if((A.dec || B.dec) && !(dp && !A.dec) && fabs(p.a.v - p.b.v) < 0.01 * m) {
            done(CK_CANT, SLIP_ROUND);
            two_values(&p, lhs);
            say("Close: is a number in it rounded?");
            return;
        }
        done(CK_NOT, 0);
        two_values(&p, lhs);
        whole = (int16_t)b;
        if(!sign_slip(b0, b1, again_expr)) whole_sign(&whole, again_whole);
        return;
    }
    if(p.how != C_SAME || p.good < (p.has ? 8 : 1)) {
        done(CK_CANT, 0);
        say(p.how == C_CLOSE ? "Too close to call" : p.less && !p.good ? "Line 2 has no value where line 1 has one" : "The lines have no value to compare");
        return;
    }
    if(!p.has && fabs(side(a, false).v) > 1e15 && !same_tree(a, b)) { done(CK_CANT, 0); say("The numbers are too large to compare"); return; }
    if((deriv2 || by_slope) && !(deriv1)) {
        /* an integral: is there a + c? A letter line 1 hasn't, or both still have an integral in them */
        if((deriv2 || (A.indef && !B.indef)) && !(nd[b].has & ~nd[a].has) && !B.indef) {
            done(CK_NOT, SLIP_NOC);
            say("No +c: an integral without limits needs one");
            say("The rest of line 2 is right");
            return;
        }
        done(CK_FOLLOWS, 0);
        say(deriv2 ? "Line 2 differentiated is line 1" : "Both have the same derivative");
    }
    else {
        done(CK_FOLLOWS, 0);
        char nm[4] = "x";
        int s = 0;
        while(p.has && !(p.has >> s & 1)) s++;
        if(p.has) name_of(p.has >> X & 1 ? X : s, nm);
        if(!p.has) snprintf(t, sizeof t, "Both lines are the same number");
        else if(bits(p.has) == 1) snprintf(t, sizeof t, deriv1 ? "It is the derivative for every %s" : "The same for every %s", nm);
        else snprintf(t, sizeof t, "The same for all values of the letters");
        say(t);
    }
    if(p.less) {                                            /* ln(x²) and 2ln(x) */
        char at[120];
        memcpy(val, p.less_at, sizeof val);
        places(p.has, at, sizeof at);
        res->n = 0;
        say("The same wherever line 2 has a value");
        snprintf(t, sizeof t, "At %s only line 1 has one", at);
        say(t);
    }
}

static double range_lo, range_hi;       /* the question's range; the same: none given */
static int solve_s;
static double const give[6][4] = { { 3, 2, 5, 7 }, { 5, 4, 3, 2 }, { 0.5, 6, 1.5, 11 }, { -2, 3, -5, 4 }, { 7, -3, 2, -1.5 }, { -4, -0.5, -3, -6 } };
static void give_values(uint32_t rest, int i)               /* the i-th set of values for the letters that aren't to be found */
{
    int n = 0;
    for(int r = 0; r < LETTERS; r++) if(rest >> r & 1) { val[r] = give[i][n % 4] + (n > 3); n++; }
}
static bool again_sets(void)
{
    sets_t o;
    if(multiple(&A, &B) && A.rel[0].kind == R_EQ) return true;
    uint32_t const rest = (A.has | B.has) & ~(1u << solve_s);
    double keep[LETTERS];
    memcpy(keep, val, sizeof val);
    bool ok = true;
    for(int i = 0; i < (rest ? 3 : 1) && ok; i++) {         /* (one set of values fits by chance) */
        if(rest) give_values(rest, i);
        sets(&A, &B, solve_s, range_lo, range_hi, &o);
        ok = !o.open && !o.nlost && !o.nadd && o.nboth;
    }
    memcpy(val, keep, sizeof val);
    return ok;
}
static bool twins(double a, double b, line_t const *l)      /* a and b: the two roots of a square: x²=9, (x-1)²=4 */
{
    if(fabs(a + b) < 1e-9 * (fabs(a) + fabs(b))) return true;
    for(int i = 0; i < l->n; i++) for(int k = 0; k < 2; k++) {
        int n = k ? l->rel[i].r : l->rel[i].l;
        while(n >= 0 && (nd[n].op == N_ADD || nd[n].op == N_SUB || nd[n].op == N_MUL || nd[n].op == N_DIV)) n = nd[nd[n].a].has >> scan_s & 1 ? nd[n].a : nd[n].b;
        if(n < 0 || !((nd[n].op == N_POW && nd[nd[n].b].op == N_NUM && fmod(nd[nd[n].b].v, 2) == 0) || (nd[n].op == N_FN && nd[n].fn == FN_ABS))) continue;
        dv = -1;
        val[scan_s] = a; num_t p = ev(nd[n].a);
        val[scan_s] = b; num_t q = ev(nd[n].a);
        if(p.ok && q.ok && fabs(p.v + q.v) < 1e-9 * (fabs(p.v) + fabs(q.v))) return true;
    }
    return false;
}
static void list_of(double const *x, int n, char *t, int size)
{
    int k = 0;
    t[0] = 0;
    for(int i = 0; i < n && i < 3; i++) { char o[48]; place(scan_s, x[i], o, sizeof o); k = txt_add(t, size, k, "%s%s", !i ? "" : i == n - 1 ? " and " : ", ", o); }
    if(n > 3) txt_add(t, size, k, " ...");
}
/* t for these values of the other letters ("a=1"), or for all of them ("") */
static void say_with(char const *others, bool colon, char const *t)
{
    char u[112];
    if(others[0]) snprintf(u, sizeof u, colon ? "With %s: %s" : "With %s, %s", others, t);
    say(others[0] ? u : t);
}
/* were both sides divided by a part of line 1 that is 0 at every lost solution? Then line 1 is line 2 times that part. its text, or "" */
static bool divided_by(sets_t const *o, char *t, int size)
{
    if(A.n != 1 || B.n != 1) return false;
    double const keep = val[scan_s];
    bool found = false;
    for(int g = 0; g < b0 && !found; g++) {
        if(!(nd[g].has >> scan_s & 1) || nd[g].op == N_INDEF) continue;
        dv = -1;
        bool ok = true;
        for(int i = 0; i < o->nlost && ok; i++) { val[scan_s] = o->lost[i]; num_t z = ev(g); if(!z.ok || fabs(z.v) > 1e-9) ok = false; }
        double k = 0;
        int good = 0;
        for(int i = 0; i < 14 && ok; i++) {
            double const x = friendly[i] * 1.037;
            num_t p = diff_at(A.rel[0].l, A.rel[0].r, x), q = diff_at(B.rel[0].l, B.rel[0].r, x), z = ev(g);
            if(!p.ok || !q.ok || !z.ok || about0(p) || about0(q) || about0(z)) continue;
            double r = p.v / q.v / z.v;
            if(!good++) k = r;
            if(fabs(r - k) > 1e-8 * fabs(k)) ok = false;
        }
        if(!ok || good < 6) continue;
        found = true;
        if(!piece(A.s, nd[g].at, nd[g].end, t, size)) t[0] = 0;
    }
    val[scan_s] = keep;
    return found;
}
/* what sets() found, in words. others: the other letters' values, or "" */
static void tell(sets_t *o, char const *others)
{
    char l[150], t[112];
    int const s = scan_s;
    bool const eq = A.rel[0].kind == R_EQ && B.rel[0].kind == R_EQ;
    bool const ans = solved(&B, s), trig = (A.trig || B.trig) && range_lo >= range_hi;
    /* rounded answers: each lost one has its rounded self among the added */
    if(o->nlost && o->nadd && eq && B.dec) {
        int left = 0;
        for(int i = 0; i < o->nlost; i++) {
            bool found = false;
            for(int k = 0; k < o->nadd && !found; k++) for(int q = 0; q < B.n; q++) {
                num_t v = nd[B.rel[q].r].has ? none : ev(B.rel[q].r);
                if(v.ok && fabs(v.v - o->add[k]) < 1e-12 * (1 + fabs(v.v)) && rounded_to(o->lost[i], o->add[k], places_of(B.rel[q].r))) found = true;
            }
            if(!found) left++;
        }
        if(!left && o->nlost == o->nadd) {
            char v[32], nm[4];
            ev_num_text(o->lost[0], 10, '\x87', v, sizeof v);
            name_of(s, nm);
            snprintf(t, sizeof t, o->nlost > 1 ? "Rounded: the first is %s=%s" : "Rounded: %s=%s", nm, v);
            say(t);
            done(o->open ? CK_CANT : CK_FOLLOWS, SLIP_ROUND);
            return;
        }
        for(int i = 0; i < o->nlost; i++) for(int k = 0; k < o->nadd; k++) if(A.dec && fabs(o->lost[i] - o->add[k]) < 0.01 * fabs(o->lost[i])) {
            done(CK_CANT, SLIP_ROUND);
            list_of(&o->lost[i], 1, l, sizeof l);
            snprintf(t, sizeof t, "Line 1 gives %s", l);
            say(t);
            say("Close: is a number in it rounded?");
            return;
        }
    }
    if(o->nlost && trig && answers(&B, s)) {                /* sin x = 1/2, x = 30: right or not is the range's to say */
        if(o->nadd) goto wrong;
        done(CK_CANT, 0);
        list_of(o->lost, o->nlost, l, sizeof l);
        snprintf(t, sizeof t, "%s fits line 1 too", l);
        say(t);
        say("Give the question's range: From, To");
        return;
    }
    if(!eq) {                                               /* an inequality */
        if(!o->nlost && !o->nadd) return;
        done(CK_NOT, 0);
        bool const lost = o->nlost > 0;
        list_of(lost ? o->lost : o->add, 1, l, sizeof l);
        snprintf(t, sizeof t, lost ? "%s fits only line 1" : "%s fits only line 2", l);
        say_with(others, false, t);
        for(int i = 0; i < B.n; i++) B.rel[i].kind = (uint8_t)flipped(B.rel[i].kind);
        bool turned = again_sets() || (multiple(&A, &B) == 1 && A.rel[0].kind == B.rel[0].kind);
        for(int i = 0; i < B.n; i++) B.rel[i].kind = (uint8_t)flipped(B.rel[i].kind);
        if(turned) { say("Turn the sign round: \xa9 or \xb9 by a negative number does that"); res->slip = SLIP_FLIP; }
        else {
            /* < for <=: only the ends differ */
            bool ends = true;
            for(int i = 0; i < o->nlost; i++) if(o->lost_in[i]) ends = false;
            for(int i = 0; i < o->nadd; i++) if(o->add_in[i]) ends = false;
            if(ends) say("Only the end itself: < or \x10");
        }
        return;
    }
wrong:
    if(o->nlost && !(o->nadd && !o->nboth && ans)) {
        done(CK_NOT, SLIP_LOST);
        list_of(o->lost, o->nlost, l, sizeof l);
        snprintf(t, sizeof t, o->nlost > 1 ? "%s are lost: they fit only line 1" : "%s is lost: it fits only line 1", l);
        say_with(others, true, t);
        if(o->nadd) {
            list_of(o->add, o->nadd, l, sizeof l);
            snprintf(t, sizeof t, "%s fits only line 2", l);
            say(t);
            res->slip = 0;
        }
        bool pm = false;
        for(int i = 0; i < o->nlost; i++) for(int k = 0; k < o->nboth; k++) if(twins(o->lost[i], o->both[k], &A)) pm = true;
        val[s] = o->both[0];
        if(!o->nadd && B.n == 1) {                          /* x²=x+6, x=√(x+6): line 2 has the opposite there */
            bool opp = true;
            dv = -1;
            for(int i = 0; i < o->nlost; i++) {
                val[s] = o->lost[i];
                num_t p = ev(B.rel[0].l), q = ev(B.rel[0].r);
                if(!o->nboth || !p.ok || !q.ok || about0(p) || fabs(p.v + q.v) > 1e-9 * fabs(p.v)) opp = false;
            }
            if(opp) pm = true;
        }
        if(!o->nadd && !o->nboth && !pm) { say("Line 2 has no real solution"); res->slip = 0; if(!sign_slip(b0, b1, again_sets) && B.n == 1) whole_sign(&B.rel[0].r, again_sets); }
        else if(pm && !o->nadd) { say("Both signs are needed: \xe5\xbe"); res->slip = SLIP_PM; }
        else if(!o->nadd && !o->lost_nv && divided_by(o, l, sizeof l)) {
            if(l[0]) snprintf(t, sizeof t, "Divided by %s, but %s can be 0", l, l);
            say(l[0] ? t : "Divided by something that can be 0");
        }
        else if(!o->nadd && o->nboth && o->lost_nv) say("Line 2 has no value there");
        if(o->nadd && !sign_slip(b0, b1, again_sets) && B.n == 1) whole_sign(&B.rel[0].r, again_sets);
        return;
    }
    if(o->nadd) {
        list_of(o->add, o->nadd, l, sizeof l);
        if(ans || !o->nboth || answers(&B, s)) {
            done(CK_NOT, 0);
            snprintf(t, sizeof t, o->nadd > 1 ? "%s don't fit line 1" : "%s doesn't fit line 1", l);
            say_with(others, true, t);
            if(o->nlost && !trig) { list_of(o->lost, o->nlost, l, sizeof l); snprintf(t, sizeof t, "Line 1 has %s", l); say(t); }
            if(!o->nlost && !o->nboth) say("Line 1 has no solution");
            if(!sign_slip(b0, b1, again_sets) && B.n == 1) whole_sign(&B.rel[0].r, again_sets);
            return;
        }
        done(CK_FOLLOWS, SLIP_ADDED);
        snprintf(t, sizeof t, o->nadd > 1 ? "%s are added: they fit only line 2" : "%s is added: it fits only line 2", l);
        say_with(others, true, t);
        say("Try each answer in line 1 at the end");
    }
}

/* line 2 gives every letter a value: x=3,y=2. Do they fit, and are they the only ones? */
static bool points(uint32_t has)
{
    uint32_t got = 0;
    if(B.n < 2 || B.n > 4) return false;
    dv = -1;
    for(int i = 0; i < B.n; i++) {
        node_t const *l = &nd[B.rel[i].l];
        if(B.group[i] != B.group[0] || B.rel[i].kind != R_EQ || l->op != N_VAR || nd[B.rel[i].r].has || (got & l->has)) return false;
        num_t v = ev(B.rel[i].r);
        if(!v.ok) return false;
        val[l->fn] = v.v;
        got |= l->has;
    }
    if(got != has) return false;
    scan_s = LETTERS - 1;
    double at[LETTERS];
    memcpy(at, val, sizeof at);
    char t[112], p[80];
    for(int i = 0; i < A.n; i++) {
        num_t f = diff_at(A.rel[i].l, A.rel[i].r, val[scan_s]);
        if(!f.ok || (A.rel[i].kind == R_EQ && fabs(f.v) > FAR * f.e && fabs(f.v) > 1e-9)) {
            if(A.group[i] != A.group[0] || A.group[A.n - 1] != A.group[0]) return false;
            double size = 0;                                /* (a rounded value misses by a little) */
            num_t l = ev(A.rel[i].l), r = ev(A.rel[i].r);
            if(l.ok) size = fabs(l.v);
            if(r.ok && fabs(r.v) > size) size = fabs(r.v);
            if(B.dec && f.ok && fabs(f.v) < 0.02 * size) { done(CK_CANT, SLIP_ROUND); say("Close: is a number in it rounded?"); return true; }
            done(CK_NOT, 0);
            places(has, p, sizeof p);
            snprintf(t, sizeof t, A.n > 1 ? "%s doesn't fit equation %d of line 1" : "%s doesn't fit line 1", p, i + 1);
            say(t);
            return true;
        }
        if(A.rel[i].kind != R_EQ) return false;
    }
    /* straight lines, as many as letters: one solution, if they aren't parallel */
    int const n = bits(has);
    double m[3][3];
    bool one = n <= 3 && A.n == n && A.group[A.n - 1] == A.group[0];
    for(int i = 0; i < n && one; i++) for(int s = 0, k = 0; s < LETTERS && one; s++) if(has >> s & 1) {
        double d[4];
        for(int q = 0; q < 4 && one; q++) {
            for(int z = 0; z < LETTERS; z++) val[z] = at[z] + (q == 1 ? 2.3 : q == 2 ? -1.7 : q == 3 ? 3.1 * (z % 5 + 1) : 0);
            dv = s;
            num_t f = diff_at(A.rel[i].l, A.rel[i].r, val[scan_s]);
            if(!f.ok || !isfinite(f.d)) one = false;
            d[q] = f.d;
            if(q && fabs(d[q] - d[0]) > 1e-9 * (1 + fabs(d[0]))) one = false;
        }
        m[i][k++] = d[0];
    }
    memcpy(val, at, sizeof val);
    if(one) {
        double det = n == 2 ? m[0][0] * m[1][1] - m[0][1] * m[1][0] : m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
        if(fabs(det) > 1e-9) { done(CK_FOLLOWS, 0); say("It fits, and it is the only solution"); return true; }
    }
    done(CK_CANT, 0);
    say("It fits line 1, but there may be more solutions");
    return true;
}

static bool always(line_t const *l)     /* one =, and it holds whatever the letters are */
{
    pair_t r;
    if(l->n != 1 || l->rel[0].kind != R_EQ) return false;
    if(!l->has) { num_t p = ev(l->rel[0].l), q = ev(l->rel[0].r); return p.ok && q.ok && near_((side_t){ p.v, p.e, true }, (side_t){ q.v, q.e, true }) == C_SAME; }
    compare(l->rel[0].l, l->rel[0].r, &r);
    return r.how == C_SAME && r.good >= 8 && !r.less && !r.more;
}
static void statements(void)
{
    uint32_t const has = A.has | B.has;
    sets_t o;
    if(!has) {                                              /* 2+2=4: true or not */
        done(CK_CANT, 0);
        say("There is no letter in these lines");
        return;
    }
    bool const eq = A.rel[0].kind == R_EQ && B.rel[0].kind == R_EQ;
    bool const every1 = always(&A), every2 = always(&B);
    if(every1 || every2) {                                  /* x+1=1+x, 0=0 */
        done(every2 ? CK_FOLLOWS : CK_NOT, every1 == every2 ? 0 : every2 ? SLIP_ADDED : 0);
        say(every1 == every2 ? "Both lines are always true" : every2 ? "But line 2 is always true: it no longer says which value" : "Line 1 is always true, line 2 isn't");
        return;
    }
    int const k = multiple(&A, &B);
    if(k && (eq ? A.rel[0].kind == B.rel[0].kind : k > 0 ? A.rel[0].kind == B.rel[0].kind : flipped(A.rel[0].kind) == B.rel[0].kind)) {
        done(CK_FOLLOWS, 0);
        say(eq ? "Same solutions" : "The same values fit both");
        return;
    }
    if(bits(has) == 1) {
        int s = 0;
        while(!(has >> s & 1)) s++;
        solve_s = s;
        double lo = range_lo, hi = range_hi;
        bool const none_given = lo >= hi;
        if((A.trig || B.trig) && none_given && answers(&B, s) && !answers(&A, s)) { lo = 0; hi = turn(); }     /* (what the answers are tried against) */
        sets(&A, &B, s, lo, hi, &o);
        if(work_stop()) { res->n = 0; done(CK_CANT, 0); say("Stopped"); return; }
        /* answers outside that turn */
        if(none_given && lo < hi) for(int i = 0; i < B.n; i++) {
            ncrit = 0;
            scan(B.rel[i].l, B.rel[i].r, s, 0, 0, false);
            if(ncrit && (w->crit[0].x < lo || w->crit[0].x > hi)) look(&A, &B, w->crit[0].x, w->crit[0].dx, false, &o);
        }
        scan_s = s;
        if(o.nlost || o.nadd) {
            if(!o.nboth && !o.nlost && !answers(&B, s)) {
                poly_t t, b;
                if(!rational(A.rel[0].l, s, &t, &b) || !rational(A.rel[0].r, s, &t, &b)) { done(CK_CANT, 0); say("Line 1 has no real solution to compare"); return; }
            }
            tell(&o, "");
            return;
        }
        if(o.open) { done(CK_CANT, 0); say(full ? "Too many solutions to compare" : "Too close to call"); return; }
        if(!o.nboth) { done(CK_CANT, 0); say("Neither line has a real solution"); return; }
        done(CK_FOLLOWS, 0);
        if((A.trig || B.trig) && none_given && lo < hi) { char t[112]; snprintf(t, sizeof t, "Same solutions from 0 to %s", ev_angle == ANGLE_RAD || rad ? "2\xe6\x4f" : ev_angle == ANGLE_DEG ? "360\x9c" : "400"); say(t); }
        else say(eq ? "Same solutions" : "The same values fit both");
        return;
    }
    if(points(has)) return;
    /* several letters: each in turn is the one to find, the others are given values */
    many = true;
    int same = 0, letters = 0;
    bool open = false;
    sets_t added = { 0 };
    char added_at[80] = "";
    int added_s = -1;
    double added_val[LETTERS];
    int gone = -1;                                          /* a letter that was divided by and is in line 2 no longer: mgh=mv²/2, gh=v²/2 */
    for(int q = 0; q < LETTERS && letters < 4; q++) {
        int s = (q + X) % LETTERS;
        if(solved(&B, nd[B.rel[0].l].op == N_VAR ? nd[B.rel[0].l].fn : X)) s = (q + nd[B.rel[0].l].fn) % LETTERS;     /* first the letter it was solved for */
        if(!(has >> s & 1)) continue;
        letters++;
        for(int i = 0; i < 6; i++) {
            if(letters > 1 && (i == 2 || i > 3)) continue;       /* (the first letter with all six; the calculator is slow) */
            uint32_t const rest = has & ~(1u << s);
            give_values(rest, i);
            solve_s = s;
            sets(&A, &B, s, 0, 0, &o);
            if(work_stop()) { done(CK_CANT, 0); say("Stopped"); return; }
            scan_s = s;
            if(o.nlost && !o.nadd && !(B.has >> s & 1)) {
                bool zero = true;
                for(int r = 0; r < o.nlost; r++) if(o.lost[r] != 0) zero = false;
                if(zero) { gone = s; continue; }
            }
            if(o.nlost && o.lost_nv && i > 2) continue;     /* (ln a + ln b with a below 0: line 2 has no value, which is no slip) */
            char at[80];
            double const keep = val[s];
            places(rest, at, sizeof at);
            val[s] = keep;
            if(o.nlost) {
                tell(&o, at);
                return;
            }
            if(o.nadd && added_s < 0) {
                if(o.nboth && answers(&B, s) && solved(&B, s)) { tell(&o, at); return; }
                added = o; added_s = s; strcpy(added_at, at); memcpy(added_val, val, sizeof val);
            }
            if(o.open) open = true;
            else if(o.nboth) same++;
        }
    }
    if(added_s >= 0) {
        scan_s = solve_s = added_s;
        memcpy(val, added_val, sizeof val);
        if(same < 3) { done(CK_CANT, 0); say("Too few values to compare"); return; }
        if(added.nboth) { tell(&added, added_at); return; }
        done(CK_FOLLOWS, SLIP_ADDED);
        say("Every value that fits line 1 fits line 2");
        char t[112];
        snprintf(t, sizeof t, "With %s only line 2 can be true", added_at);
        say(t);
        return;
    }
    if(same < 6 || (open && same < 8)) { done(CK_CANT, 0); say(same ? "Too few values to compare" : "No values were found that fit line 1"); return; }
    done(CK_FOLLOWS, 0);
    say("Every value that fits line 1 fits line 2");
    if(gone >= 0) {
        char nm[4], t[60];
        name_of(gone, nm);
        res->n = 0;
        snprintf(t, sizeof t, "Every value fits both, if %s isn't 0", nm);
        say(t);
    }
}

/*--- the two lines ------------------------------------------------------------------------------------------------------------------------*/
static bool reads_as_calculator(int n, char const *s)       /* the evaluator reads the same number in it */
{
    char t[420];
    int len = nd[n].end - nd[n].at;
    memcpy(t, s + nd[n].at, (size_t)len);
    t[len] = 0;
    if(strstr(t, "integ") || strstr(t, "diff") || strstr(t, "deriv")) return true;
    value_t keep[LETTERS];
    memcpy(keep, ev_vars, sizeof keep);
    bool same = true;
    int const c0 = ev_complex;
    ev_complex = 0;
    dv = -1;
    for(int i = 0; i < 3 && same; i++) {
        put_values(nd[n].has, i, false);
        for(int q = 0; q < LETTERS; q++) ev_vars[q] = ev_real(val[q]);
        double v;
        num_t a = ev(n);
        if(a.ok && isfinite(a.v) && ev_value(t, &v) && isfinite(v) && fabs(v - a.v) > 1e-8 * (fabs(v) + 1e4 * a.e + 1e-6)) same = false;
    }
    ev_complex = c0;
    memcpy(ev_vars, keep, sizeof keep);
    return same;
}
static bool readable(line_t const *l)
{
    if(l->pm) return true;
    for(int i = 0; i < l->n; i++) if((l->n == 1 || nd[l->rel[i].l].at < nd[l->rel[i].l].end) && l->n < 4) {
        if(l->s && !strchr(l->s, ',') && !reads_as_calculator(l->rel[i].l, l->s)) return false;
        if(l->rel[i].r >= 0 && !strchr(l->s, ',') && !reads_as_calculator(l->rel[i].r, l->s)) return false;
    }
    return true;
}
static bool is_formula(line_t const *l) { return !l->expr && l->n == 1 && l->rel[0].kind == R_EQ && nd[l->rel[0].l].op == N_VAR && !(nd[l->rel[0].r].has & nd[l->rel[0].l].has); }
static void check(char const *l1, char const *l2, int step, char const *lo, char const *hi)
{
    nn = 0;
    rad = false;
    by_slope = deriv1 = deriv2 = many = false;
    range_lo = range_hi = 0;
    for(int i = 0; i < LETTERS; i++) val[i] = 1;
    dv = -1;
    done(CK_CANT, 0);
    if(!read_typed(l1, &A)) { say("Line 1 can't be read here"); return; }
    b0 = nn;
    if(!read_typed(l2, &B)) { say("Line 2 can't be read here"); return; }
    b1 = nn;
    bool calc = step != CK_STEP;
    for(int i = 0; i < nn; i++) if(nd[i].op == N_INT || nd[i].op == N_INDEF || nd[i].op == N_DIFF) calc = true;
    calculus = calc;
    rad = calc;                                             /* (calculus is in radians, as in Calculate) */
    if(!calc && (!readable(&A) || !readable(&B))) { done(CK_CANT, 0); say("The lines can't be read for sure"); return; }
    if(lo && hi && *lo && *hi) {
        int from = nn;
        P = P0 = lo; bad = false; int p = sum_(); bool ok = !bad && !*P;
        P = P0 = hi; int q = sum_(); ok = ok && !bad && !*P && !nd[p].has && !nd[q].has;
        if(ok) { num_t a = ev(p), b = ev(q); ok = a.ok && b.ok && a.v < b.v; if(ok) { range_lo = a.v; range_hi = b.v; } }
        nn = from;
        if(!ok) { say("From has to be smaller than To"); return; }
    }
    /* what stands on the right: y=x²+1 and then =..., or its derivative */
    int a = A.expr ? A.rel[0].l : -1, b = B.expr ? B.rel[0].l : -1;
    if(calc && step != CK_STEP) {
        if(a < 0 && is_formula(&A)) a = A.rel[0].r;
        if(b < 0 && is_formula(&B)) b = B.rel[0].r;
        if(a < 0 || b < 0) { say(a < 0 ? "Line 1: a function, or y= and one" : "Line 2: a function, or y= and one"); return; }
        if(A.indef) { say("Line 1 is an integral already: choose The next line"); return; }
        deriv1 = step == CK_DERIV;
        deriv2 = !deriv1;
        uint32_t const h = nd[deriv1 ? a : a].has ? nd[a].has : nd[b].has;
        dv = X;
        if(h && !(h >> X & 1)) { if(h >> THETA & 1) dv = THETA; else if(h >> 19 & 1) dv = 19; else { dv = 0; while(!(h >> dv & 1)) dv++; } }
        expressions(a, b, "");
        return;
    }
    if(b >= 0 && a < 0 && B.more && A.n == 1 && A.rel[0].kind == R_EQ) a = A.rel[0].r;
    if(a >= 0 && b >= 0) {
        if(A.indef || B.indef) { by_slope = true; dv = X; for(int i = 0; i < nn; i++) if(nd[i].op == N_INDEF) dv = nd[i].b; }
        expressions(a, b, "");
        return;
    }
    if(a >= 0 || b >= 0) { say(a >= 0 ? "Line 1 is an expression, line 2 has a sign like = in it" : "Line 1 has a sign like = in it, line 2 is an expression"); return; }
    /* y=..., y=...: the two right sides */
    if(is_formula(&A) && is_formula(&B) && nd[A.rel[0].l].fn == nd[B.rel[0].l].fn && (nd[A.rel[0].r].has || A.indef || B.indef || calc)) {
        char lhs[8];
        name_of(nd[A.rel[0].l].fn, lhs);
        strcat(lhs, "=");
        if(A.indef || B.indef) { by_slope = true; dv = X; for(int i = 0; i < nn; i++) if(nd[i].op == N_INDEF) dv = nd[i].b; }
        expressions(A.rel[0].r, B.rel[0].r, by_slope ? "" : lhs);
        return;
    }
    if(A.indef || B.indef) { say("An integral without limits can't stand in this line"); return; }
    statements();
}
void chk_lines(char const *l1, char const *l2, int step, char const *lo, char const *hi, chk_t *r)
{
    memset(r, 0, sizeof *r);
    res = r;
    r->verdict = CK_CANT;
    w = part_malloc(sizeof *w);
    if(!w) { say("Not enough memory"); return; }
    check(l1, l2, step, lo, hi);
    free(w);
    w = NULL;
}
void chk_exprs(expr_t const *l1, expr_t const *l2, int step, expr_t const *lo, expr_t const *hi, chk_t *r)
{
    enum { N = 420 };
    memset(r, 0, sizeof *r);
    r->verdict = CK_CANT;
    char *t = part_malloc(4 * N);
    if(!t) { snprintf(r->t[r->n++], sizeof r->t[0], "Not enough memory"); return; }
    expr_t const *e[4] = { l1, l2, lo, hi };
    bool cut = false;
    for(int i = 0; i < 4; i++) { t[i * N] = 0; if(e[i]) { m2_to_ascii(e[i], t + i * N, N); cut |= m2_ascii_cut; } }
    if(cut) snprintf(r->t[r->n++], sizeof r->t[0], "The lines are too long");
    else chk_lines(t, t + N, step, t + 2 * N, t + 3 * N, r);
    free(t);
}
