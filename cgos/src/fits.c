/* V210FIND: "What can I do with this?" (fits.h). Reads the line as m2_to_ascii writes it, once, and keeps of each piece only what
   the choice needs: its numbers as a polynomial over a polynomial, and which kinds of function its letter is in. What it isn't
   sure of gets no row: a row that then says "can't" is worse than none.

   In the core, not in the symbolic maths' part: TOOLS must open at once, and that part takes 200 ms the first time. */
#include "fits.h"
#include "eval.h"
#include "os.h"
#include <math.h>
#include <string.h>

enum { TRIG = 1, EXPO = 2, LOGS = 4, ROOT = 8,      /* the letter is in one of these */
       INNER = 16,          /* ... whose bracket isn't ax+b */
       BRACK = 32,          /* a product of brackets: something to expand */
       BINOM = 64,          /* (a+bx)^p, p no positive whole number */
       IMAG = 128, SURDB = 256,     /* i; a root of a number under a fraction line */
       HIGH = 512,          /* a polynomial of a degree over MAXD */
       SURD = 1024 };
#define MAXD 6
typedef struct {
    double n[MAXD + 1], d[MAXD + 1];    /* top and bottom, while they are polynomials */
    int8_t nd, dd;
    bool rat, var;                      /* they are; the letter is in it */
    uint16_t is;
    uint8_t terms, logs, onelog;        /* how many are added; log terms among them; one log times a number */
    uint8_t wave;                       /* 1 k sin u, 2 k cos u, 3 their sum: R Form */
    char const *u;                      /* u's text */
    int16_t un;
} shape_t;

static char const *p;
static char letter;
static bool bad;
static int uses;            /* how often the letter is there */
static int depth;

static shape_t number(double v) { shape_t r = { .nd = 0, .dd = 0, .rat = true, .terms = 1 }; r.n[0] = v; r.d[0] = 1; return r; }
static void trim(double const *c, int8_t *n) { while(*n > 0 && c[*n] == 0) --*n; }
static bool poly_mul(double *to, int8_t *n, double const *a, int na, double const *b, int nb)
{
    double r[MAXD + 1] = { 0 };
    if(na + nb > MAXD) return false;
    for(int i = 0; i <= na; i++) for(int j = 0; j <= nb; j++) r[i + j] += a[i] * b[j];
    memcpy(to, r, sizeof r);
    *n = (int8_t)(na + nb);
    trim(to, n);
    return true;
}
static bool plain(shape_t const *a) { return a->rat && !a->dd; }       /* a polynomial */
static bool line_in(shape_t const *a) { return plain(a) && a->nd <= 1; }

static shape_t times(shape_t const *a, shape_t const *b, bool over)
{
    shape_t r = *a;
    bool sums = (a->terms > 1 && a->var) || (b->terms > 1 && b->var);
    r.is |= b->is & (uint16_t)~BINOM;
    if(!(b->terms == 1 && !b->var)) r.is &= (uint16_t)~BINOM;
    r.var |= b->var;
    if(over && !b->var && (b->is & SURD)) r.is |= SURDB;
    if(over && b->rat && b->var && (a->is & (TRIG | EXPO))) r.is |= INNER;        /* e^x over x: no integral to write down */
    if(!over && sums) r.is |= BRACK;
    bool high = ((a->is | b->is) & HIGH) || (!over && plain(a) && plain(b) && a->nd + b->nd > MAXD);
    r.rat = a->rat && b->rat && poly_mul(r.n, &r.nd, a->n, a->nd, over ? b->d : b->n, over ? b->dd : b->nd)
            && poly_mul(r.d, &r.dd, a->d, a->dd, over ? b->n : b->d, over ? b->nd : b->dd);
    if(high) r.is |= HIGH;
    if(r.rat && !r.dd && r.d[0] != 1 && r.d[0] != 0) { for(int i = 0; i <= r.nd; i++) r.n[i] /= r.d[0]; r.d[0] = 1; }
    r.terms = 1;
    /* a number times one sine, cosine or log is still one */
    shape_t const *w = !a->var ? b : !b->var ? a : NULL;
    if(over && w == b) w = NULL;
    r.wave = w && w->terms == 1 ? w->wave : 0;
    r.onelog = w && w->terms == 1 ? w->onelog : 0;
    if(r.wave) { r.u = w->u; r.un = w->un; }
    r.logs = r.onelog;
    return r;
}

static shape_t plus(shape_t const *a, shape_t const *b, double sign)
{
    shape_t r = *a;
    r.is = (a->is | b->is) & (uint16_t)~BINOM;
    r.var |= b->var;
    r.rat = false;
    if(a->rat && b->rat) {
        double x[MAXD + 1], y[MAXD + 1];
        int8_t nx, ny, nd;
        bool same = a->dd == b->dd && !memcmp(a->d, b->d, sizeof a->d);
        if(same) { memcpy(x, a->n, sizeof x); memcpy(y, b->n, sizeof y); nx = a->nd; ny = b->nd; }
        if(same || (poly_mul(x, &nx, a->n, a->nd, b->d, b->dd) && poly_mul(y, &ny, b->n, b->nd, a->d, a->dd)
                    && poly_mul(r.d, &nd, a->d, a->dd, b->d, b->dd))) {
            r.dd = same ? a->dd : nd;
            r.nd = nx > ny ? nx : ny;
            for(int i = 0; i <= MAXD; i++) r.n[i] = (i <= nx ? x[i] : 0) + sign * (i <= ny ? y[i] : 0);
            trim(r.n, &r.nd);
            r.rat = true;
        }
    }
    r.terms = (uint8_t)(a->terms + b->terms > 9 ? 9 : a->terms + b->terms);
    r.logs = (uint8_t)(a->logs && b->logs ? a->logs + b->logs : 0);
    r.onelog = 0;
    r.wave = a->wave && b->wave && a->wave + b->wave == 3 && a->terms == 1 && b->terms == 1 && a->un == b->un && !strncmp(a->u, b->u, a->un) ? 3 : 0;
    return r;
}

static shape_t sum(void);
static bool word(char const *w) { size_t n = strlen(w); if(strncmp(p, w, n)) return false; p += n; return true; }
static bool minus(void) { return *p == '~' || *p == '-'; }

static shape_t opaque(shape_t const *a, int kind)       /* a function of a */
{
    shape_t r = number(NAN);
    r.is = a->is & (IMAG | SURD | SURDB | (a->var ? TRIG | EXPO | LOGS | ROOT | INNER : 0));
    r.var = a->var;
    if(a->var) { r.rat = false; r.is |= kind; if(!line_in(a)) r.is |= INNER; }
    return r;
}

static shape_t power(shape_t const *a, shape_t const *e)
{
    if(!a->var && !e->var) {
        shape_t r = number(pow(a->n[0], e->n[0]));
        r.is = a->is | e->is;
        return r;
    }
    if(e->var) { shape_t r = opaque(e, EXPO); r.is |= a->is; if(a->var) r.is |= INNER; return r; }
    double k = e->n[0];
    if(k == floor(k) && k >= 1 && k <= 60) {
        shape_t r = *a;
        bool same = true;
        for(int i = 1; i < (int)k && same; i++) { r = times(&r, a, false); same = r.rat; }
        if(!same) { bool pl = plain(a) || (a->is & HIGH); r.is = a->is | (pl ? HIGH : 0); }
        if(k > 10) r.is &= (uint16_t)~BRACK; else if(a->terms > 1) r.is |= BRACK;
        r.rat &= a->rat;
        r.terms = 1; r.wave = r.logs = r.onelog = 0;
        return r;
    }
    shape_t one = number(1), r;
    bool lin = line_in(a) && a->terms > 1;
    if(k == floor(k) && k < 0 && k >= -60) {
        shape_t up = number(-k), b = power(a, &up);
        r = times(&one, &b, true);
        r.is |= a->is;
    }
    else r = opaque(a, ROOT);
    r.is &= (uint16_t)~(BRACK | HIGH);
    if(lin) r.is |= BINOM;
    return r;
}

static shape_t bracket(void)     /* after its "(" */
{
    if(++depth > 9) bad = true;
    shape_t r = bad ? number(0) : sum();
    depth--;
    if(*p == ')') p++; else if(*p) bad = true;       /* (one left open at the end is closed there) */
    return r;
}

static shape_t atom(void)
{
    static struct { char const *w; uint8_t kind; } const fn[] = { { "asin(", TRIG | INNER }, { "acos(", TRIG | INNER }, { "atan(", TRIG | INNER },
        { "sin(", TRIG }, { "cos(", TRIG }, { "tan(", TRIG }, { "ln(", LOGS }, { "log(", LOGS }, { "sqrt(", ROOT }, { "abs(", INNER } };
    shape_t r = number(NAN);
    if((*p >= '0' && *p <= '9') || *p == '.') {
        double v = 0, at = 1;
        bool dot = false;
        for(; (*p >= '0' && *p <= '9') || *p == '.'; p++) {
            if(*p == '.') { if(dot) bad = true; dot = true; continue; }
            if(dot) v += (*p - '0') * (at /= 10); else v = v * 10 + (*p - '0');
        }
        return number(v);
    }
    if(*p == '(') { p++; return bracket(); }
    for(unsigned i = 0; i < sizeof fn / sizeof *fn; i++) {
        if(!word(fn[i].w)) continue;
        char const *u = p;
        shape_t a = bracket();
        int un = (int)(p - u);
        if(fn[i].kind == ROOT && !a.var) {
            r = number(sqrt(a.n[0]));
            r.is = a.is | (r.n[0] == floor(r.n[0]) ? 0 : SURD);
            return r;
        }
        bool lin = line_in(&a);
        r = opaque(&a, fn[i].kind);
        if(!a.var) r.is &= (uint16_t)~INNER;
        if(a.var && fn[i].kind == ROOT && lin && a.terms > 1) r.is |= BINOM;
        if(a.var && i >= 3 && i <= 4 && lin) { r.wave = (uint8_t)(i - 2); r.u = u; r.un = (int16_t)un; }
        if(fn[i].kind == LOGS) r.logs = r.onelog = 1;
        return r;
    }
    if(word("logb(") || word("root(")) {
        bool lg = p[-2] == 'b';
        shape_t a = sum();
        if(*p == ',') p++; else bad = true;
        shape_t b = bracket();
        shape_t const *in = &b;
        if(a.var) { bad = true; return r; }
        r = opaque(in, lg ? LOGS : ROOT);
        if(!in->var && !lg) r.is |= SURD;
        if(lg) r.logs = r.onelog = 1;
        return r;
    }
    if(word("mixed(")) {
        shape_t v[3];
        for(int i = 0; i < 3 && !bad; i++) { v[i] = i < 2 ? sum() : bracket(); if(i < 2) { if(*p == ',') p++; else bad = true; } }
        if(bad || v[0].var || v[1].var || v[2].var) { bad = true; return r; }
        return number(v[0].n[0] + v[1].n[0] / v[2].n[0]);
    }
    if(word("pi")) return number(3.14159265358979323846);
    if(word("theta")) { if(letter != '@') bad = true; goto the_letter; }
    if(*p == 'e') { p++; return number(2.71828182845904523536); }
    if(*p == 'i') { p++; r.is |= IMAG; return r; }
    if(*p == letter && letter) { p++; goto the_letter; }
    bad = true;                     /* another letter, a word or a mark this doesn't know */
    return r;
the_letter:
    uses++;
    r = number(0);
    r.n[1] = 1; r.nd = 1; r.var = true;
    return r;
}

static bool starts(void) { return *p == '(' || *p == '.' || (*p >= '0' && *p <= '9') || (*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z'); }

static shape_t raised(void)
{
    shape_t r = atom();
    while(*p == '^' && !bad) {
        p++;
        bool neg = false;
        shape_t e;
        if(*p == '(') { p++; e = bracket(); }
        else { while(minus()) { p++; neg = !neg; } e = atom(); if(neg) e.n[0] = -e.n[0]; }
        r = power(&r, &e);
    }
    return r;
}
static shape_t signed_(void)
{
    if(minus()) { p++; shape_t m = number(-1), r = signed_(); uint8_t t = r.terms, l = r.logs; r = times(&m, &r, false); if(t == 1) { r.is &= (uint16_t)~BRACK; r.logs = l; } return r; }
    shape_t r = raised();
    while(!bad && starts()) { shape_t b = raised(); r = times(&r, &b, false); }
    return r;
}
static shape_t product(void)
{
    shape_t r = signed_();
    while(!bad && (*p == '*' || *p == '/')) {
        bool over = *p++ == '/';
        shape_t b = signed_();
        r = times(&r, &b, over);
    }
    return r;
}
static shape_t sum(void)
{
    shape_t r = product();
    while(!bad && (*p == '+' || *p == '-')) {
        double s = *p++ == '+' ? 1 : -1;
        shape_t b = product();
        r = plus(&r, &b, s);
    }
    return r;
}

//--- The polynomial's numbers -------------------------------------------------------------

static double at(double const *c, int n, double x) { double v = 0; for(int i = n; i >= 0; i--) v = v * x + c[i]; return v; }
static double gcd(double a, double b) { while(b) { double t = fmod(a, b); a = b; b = t; } return a; }
/* c as whole numbers (its fractions taken away): their common factor, or 0 where they aren't */
static double whole(double const *c, int n, double *w)
{
    for(int k = 1; k <= 60; k++) {
        double g = 0;
        int i = 0;
        for(; i <= n; i++) {
            w[i] = floor(c[i] * k + 0.5);
            if(!(fabs(c[i] * k - w[i]) < 1e-9) || !(fabs(w[i]) < 1e7)) break;
            g = gcd(fabs(w[i]), g);
        }
        if(i > n) { for(i = 0; i <= n; i++) w[i] /= g ? g : 1; return k == 1 ? g : 1; }
    }
    return 0;
}
/* a root p/q of whole numbers w, up to 200: *x (false: none) */
static bool ratio_root(double const *w, int n, double *x)
{
    if(w[0] == 0) { *x = 0; return true; }
    if(n == 2) {
        double q = w[1] * w[1] - 4 * w[0] * w[2], r = q < 0 ? -1 : floor(sqrt(q) + 0.5);
        if(r < 0 || r * r != q) return false;
        *x = (r - w[1]) / (2 * w[2]);
        return true;
    }
    if(n == 1) { *x = -w[0] / w[1]; return true; }
    for(int q = 1; q <= 12; q++) {
        if(fmod(w[n], q)) continue;
        for(int t = 1; t <= 200 && t <= fabs(w[0]); t++) {
            if(fmod(w[0], t)) continue;
            for(int s = -1; s <= 1; s += 2) {
                double v = (double)(s * t) / q;
                if(fabs(at(w, n, v)) < 1e-6) { *x = v; return true; }
            }
        }
    }
    return false;
}
static bool factors(double const *c, int n)
{
    double w[MAXD + 1], x;
    if(n < 1) return false;
    int some = 0;
    for(int i = 0; i <= n; i++) some += c[i] != 0;
    if(some < 2) return false;                          /* 5x² */
    double g = whole(c, n, w);
    if(!g) return false;
    if(g > 1) return true;
    if(n == 1) return false;
    if(ratio_root(w, n, &x)) return true;
    if(n == 4 && !w[1] && !w[3]) { double q[3] = { w[0], w[2], w[4] }; return ratio_root(q, 2, &x); }
    return false;
}
static bool share_root(double const *a, int na, double const *b, int nb)
{
    double w[MAXD + 1], x;
    if(!whole(b, nb, w)) return false;
    if(na >= 1 && nb >= 1 && a[0] == 0 && b[0] == 0) return true;
    while(nb >= 1 && ratio_root(w, nb, &x)) {
        if(fabs(at(a, na, x)) < 1e-9) return true;
        for(int i = nb - 1; i >= 0; i--) w[i] += w[i + 1] * x;       /* divided by (x - its root) */
        for(int i = 0; i < nb; i++) w[i] = w[i + 1];
        nb--;
    }
    return false;
}
/* the bottom comes apart into two different factors at least, or it is (x - a)^n under more than a number: (4x+3)/(x-1)^2 */
static bool splits(double const *c, int n, int top)
{
    double w[MAXD + 1], x, y;
    if(n < 2 || !whole(c, n, w) || !ratio_root(w, n, &x)) return false;
    for(int i = n - 1; i >= 0; i--) w[i] += w[i + 1] * x;
    for(int i = 0; i < n; i++) w[i] = w[i + 1];
    n--;
    if(!ratio_root(w, n, &y)) return true;              /* (x - a)(x² + b) */
    for(int i = 0; i < 5 && n >= 1 && fabs(y - x) < 1e-9; i++) {
        for(int k = n - 1; k >= 0; k--) w[k] += w[k + 1] * y;
        for(int k = 0; k < n; k++) w[k] = w[k + 1];
        if(!--n) return top > 0;                        /* (x - a)^n */
        if(!ratio_root(w, n, &y)) return true;
    }
    return true;
}

/* the top is never 0 for a real x: a number, a quadratic with b^2 < 4ac, x^4+x^2+1 */
static bool never_zero(double const *c, int n)
{
    if(ev_complex) return n == 0;
    if(n == 2) return c[1] * c[1] < 4 * c[2] * c[0];
    for(int i = 0; i <= n; i++) if(i & 1 ? c[i] != 0 : c[i] * c[0] < 0) return false;
    return c[0] != 0;
}

//--- The rows -----------------------------------------------------------------------------

static fits_t *out;
static void row(int fit) { for(int i = 0; i < out->n; i++) if(out->fit[i] == fit) return; if(out->n < FITS_MAX) out->fit[out->n++] = (uint8_t)fit; }

/* The rows of a function of the letter. eq: it is a side of an equation (its Solve is there already) */
static void function_rows(shape_t const *a, bool eq)
{
    int const deg = plain(a) ? a->nd : -1;
    out->n = eq ? out->n : 0;
    if(!a->var) return;
    if(deg >= 0 || (a->is & HIGH)) {
        bool const one = a->terms == 1 && !(a->is & BRACK);                          /* 5x³ */
        if(a->is & BRACK) row(FIT_EXPAND);
        else if(deg > 0 && factors(a->n, deg)) row(FIT_FACTOR);
        if(!eq && !one) {
            if(deg < 0 || !never_zero(a->n, deg)) row(FIT_SOLVE0);
        }
        if(deg == 2 && a->terms > 1 && a->n[1] != 0) row(FIT_COMPSQ);
        if(eq) { row(FIT_DRAW); return; }
        row(FIT_DIFF);
        if(deg >= 3 && uses > 1) {                          /* (not a power of one bracket) */
            double q = 4 * a->n[2] * a->n[2] - 12 * a->n[3] * a->n[1];                /* a cubic's dy/dx has roots */
            if(deg != 3 || q > 0) row(FIT_STATP);
        }
        if(out->n < FITS_MAX - 1) row(FIT_INTEG);
    }
    else {
        bool const ratio = a->rat && a->dd >= 1;
        int parts = 0;                                      /* of the bottom: x² has one, x²+x two */
        for(int i = 0; ratio && i <= a->dd; i++) parts += a->d[i] != 0;
        bool const share = ratio && a->terms == 1 && share_root(a->n, a->nd, a->d, a->dd);
        bool const never0 = share || (ratio && never_zero(a->n, a->nd));
        if(share || (ratio && a->terms > 1 && parts > 1)) row(FIT_SIMPL);
        else if(ratio && a->terms == 1 && splits(a->d, a->dd, a->nd)) row(FIT_PARTF);
        if((a->is & BINOM) && letter == 'x') row(FIT_BINOM);
        if(a->wave == 3) row(FIT_RFORM);
        if(a->logs >= 2 && a->logs == a->terms) row(FIT_LOGS);
        if(eq) { row(FIT_DRAW); return; }
        bool const lone = a->terms == 1 && (a->is & (EXPO | BINOM)) && !(a->is & (TRIG | LOGS));     /* e^x is never 0 */
        bool const integ = !(a->is & INNER);
        if(!never0 && !lone) row(FIT_SOLVE0);
        row(FIT_DIFF);
        if(integ) row(FIT_INTEG);
        if(a->is & (EXPO | LOGS) && !lone && uses > 1 && !(a->logs == a->terms) && out->n < FITS_MAX - 1) row(FIT_STATP);
    }
    if(out->n == FITS_MAX) out->fit[FITS_MAX - 1] = FIT_DRAW;       /* (always the last one) */
    else row(FIT_DRAW);
}

/* a whole number with factors to show: not a prime's one */
bool fits_composite(double v)
{
    if(!(v >= 4 && v <= 999999999.0) || v != floor(v)) return false;
    uint32_t const n = (uint32_t)v;
    if(!(n & 1)) return true;
    for(uint32_t f = 3; f * f <= n; f += 2) if(n % f == 0) return true;
    return false;
}

static void number_rows(expr_t const *e, shape_t const *a, char const *s)
{
    bool digits = true, mark = false;
    int len = 0;
    for(char const *c = s; *c; c++, len++) { if(*c < '0' || *c > '9') digits = false; if(!strchr("0123456789()/", *c)) mark = true; }
    if(digits) { if(len <= 9 && fits_composite(a->n[0])) row(FIT_PRIME); return; }
    if(a->is & IMAG) { row(FIT_MOD); row(FIT_ARG); row(FIT_CONJ); return; }
    if(a->is & SURDB) { row(FIT_RATION); row(FIT_DECIMAL); return; }
    if((a->is & SURD) && a->terms == 1) { row(FIT_DECIMAL); return; }
    if(!mark && e->n == 1 && e->it[0].kind == IT_FRAC) { row(FIT_DECIMAL); if(a->n[0] > 1 && a->n[0] != floor(a->n[0])) row(FIT_MIXED); }
}

/* How many letters: *first the one to work in (x before theta before the first there is), y: it has a Y */
static int letters(char const *s, char *first, bool *y)
{
    uint32_t got = 0;
    bool x = false, th = false;
    for(char const *c = s; *c;) {
        if(!strncmp(c, "theta", 5)) { th = true; c += 5; continue; }
        if(!strncmp(c, "Ans", 3)) return 99;
        if(*c == '`') { c++; while(*c >= 'a' && *c <= 'z') c++; continue; }
        if(*c >= 'A' && *c <= 'Z') got |= 1u << (*c - 'A');
        if(*c == 'x') x = true;
        c++;
    }
    int n = x + th;
    *first = x ? 'x' : th ? '@' : 0;
    for(int i = 0; i < 26; i++) if(got >> i & 1) { n++; if(!*first) *first = (char)('A' + i); }
    *y = got >> ('Y' - 'A') & 1;
    return n;
}

static int relation(expr_t const *e, bool *more)
{
    int r = -1;
    *more = false;
    for(int i = 0; i < e->n; i++) {
        if(e->it[i].kind != IT_CHAR) continue;
        int c = e->it[i].code;
        if(c == '=' || c == '<' || c == '>' || c == 0x10 || c == 0x12 || c == 0x11) { if(r >= 0 || c == 0x11) *more = true; r = i; }
    }
    return r;
}

static shape_t read_side(expr_t const *e, int a, int b, char *s, int size)
{
    expr_t *side = m2_copy_range(e, a, b);
    shape_t r = number(NAN);
    bad = !side;
    depth = uses = 0;
    s[0] = 0;
    if(side) { m2_to_ascii(side, s, size); m2_free(side); }
    if(m2_ascii_cut || !*s) bad = true;
    p = s;
    if(!bad) r = sum();
    if(*p) bad = true;
    return r;
}

static bool is_y(expr_t const *e, int a, int b) { return b == a + 1 && e->it[a].kind == IT_CHAR && e->it[a].code == 'Y'; }

void fits_find(expr_t const *e, fits_t *f)
{
    char s[256];
    bool more, y;
    memset(f, 0, sizeof *f);
    f->rel = -1;
    f->b = (int16_t)e->n;
    out = f;
    if(m2_empty(e)) return;
    m2_to_ascii(e, s, sizeof s);
    if(m2_ascii_cut) return;
    if(s[0] == '{') {                                   /* a list of numbers */
        int n = 1;
        for(char const *c = s + 1; *c; c++) {
            if(*c == ',') n++;
            else if(*c == '}') { if(c[1]) return; }
            else if(!strchr("0123456789.~-+*/()", *c)) return;
        }
        if(n < 2 || s[strlen(s) - 1] != '}') return;
        row(FIT_MEAN); row(FIT_SD); row(FIT_MEDIAN); row(FIT_SUM);
        return;
    }
    if(s[0] == '(') {                                   /* CG100+'s own way to type a vector: (1,2,2) */
        int n = 1, br = 0;
        bool own = true;
        for(char const *c = s; *c && own; c++) {
            br += (*c == '(') - (*c == ')');
            if(!br && c[1]) own = false;
            if(*c == ',') { if(br != 1) own = false; n++; }
            else if(!strchr("0123456789.~-+*/()", *c)) own = false;
        }
        if(own && !br && (n == 2 || n == 3)) { row(FIT_VMAG); return; }
    }
    if(s[0] == '[') {                                   /* a matrix or a vector, typed [[1,2][3,4]] or in a template */
        int rows = 0, cols = 0, depth_of = 0, br = 0, cell = 0, part = 0;
        bool const let = letters(s, &f->letter, &y) > 0, one = s[1] != '[';
        double v[9] = { 0 };
        char t[64];
        int n = 0;
        for(char const *c = s; *c; c++) {
            bool const edge = !br && (*c == ']' || *c == ',') && n;
            if(br || !strchr("[],", *c)) {
                br += (*c == '(') - (*c == ')');
                if(n < (int)sizeof t - 1) t[n++] = *c;
                continue;
            }
            if(edge) {
                if(cell < 9 && !let) {
                    t[n] = 0;
                    p = t; bad = false; depth = uses = 0; letter = 0;
                    v[cell] = sum().n[0];
                    if(bad || *p) v[cell] = NAN;
                }
                cell++; part++; n = 0;
            }
            else if((*c == ',' || *c == ']') && depth_of == (one ? 1 : 2)) return;      /* an empty place */
            if(*c == '[') { depth_of++; if(depth_of == (one ? 1 : 2)) part = 0; }
            if(*c == ']') {
                if(depth_of == (one ? 1 : 2)) { rows++; if(rows > 1 && part != cols) return; cols = part; }
                if(!--depth_of && c[1]) return;                                        /* more than the matrix: a sum of two */
            }
        }
        if(depth_of || br || cell != rows * cols) return;
        if(rows == 1 || cols == 1) {
            if(let || cell < 2 || cell > 3) return;
            if(one) row(FIT_VMAG); else { row(FIT_NORM); row(FIT_UNITV); }         /* Casio's own vectors, its own commands */
            return;
        }
        if(rows == cols) {
            row(FIT_DET);
            double const det = let ? 1 : rows == 2 ? v[0] * v[3] - v[1] * v[2] : rows == 3 ? v[0] * (v[4] * v[8] - v[5] * v[7])
                               - v[1] * (v[3] * v[8] - v[5] * v[6]) + v[2] * (v[3] * v[7] - v[4] * v[6]) : 1;
            if(!(fabs(det) < 1e-9)) row(FIT_INV);       /* no inverse: no row for it */
        }
        if(!let) row(FIT_TRANS);
        return;
    }
    int rel = relation(e, &more), n = letters(s, &letter, &y);
    if(more || n == 99) return;
    f->letter = letter;
    f->rel = (int16_t)rel;
    if(rel < 0) {
        /* an integral's answer: its +C goes with it */
        if(n == 2 && letter == 'x' && e->n > 2 && e->it[e->n - 1].kind == IT_CHAR && e->it[e->n - 1].code == 'C' && e->it[e->n - 2].kind == IT_CHAR && e->it[e->n - 2].code == '+') {
            f->b = (int16_t)(e->n - 2);
            n = letters(s, &letter, &y) - 1;
        }
        if(n > 1) return;
        shape_t a = read_side(e, 0, f->b, s, sizeof s);
        if(bad) return;
        if(n == 1) { if(!(a.is & IMAG)) function_rows(&a, false); }
        else number_rows(e, &a, s);
        return;
    }
    bool const equal = e->it[rel].code == '=';
    if(!rel || rel == e->n - 1) return;
    if(n == 2 && letter == 'x' && y) {
        int const side = is_y(e, 0, rel) ? 1 : is_y(e, rel + 1, e->n) ? 2 : 0;
        if(side) {                                      /* y = f(x) is f(x) */
            f->a = (int16_t)(side == 1 ? rel + 1 : 0);
            f->b = (int16_t)(side == 1 ? e->n : rel);
            shape_t a = read_side(e, f->a, f->b, s, sizeof s);
            if(bad) return;
            if(!equal) { if(side == 1) row(FIT_DRAW); return; }
            if(a.var) function_rows(&a, false); else row(FIT_DRAW);
            return;
        }
        /* x and y mixed: read with y as the numbers 0 to 3, to know every sign in it and whether it is a line or a circle */
        double c[4][3];
        bool quad = true, circle, straight;
        for(int k = 0; k < 4; k++) {
            m2_to_ascii(e, s, sizeof s);
            for(char *t = s; *t; t++) if(*t == 'Y') {          /* 4Y is 4(2) */
                size_t const n = strlen(t);
                if((size_t)(t - s) + n + 3 > sizeof s) return;
                memmove(t + 3, t + 1, n);
                t[0] = '('; t[1] = (char)('0' + k); t[2] = ')';
                t += 2;
            }
            bad = false; depth = 0; p = s;
            shape_t l = sum();
            while(*p && strchr("=<>", *p)) p++;
            shape_t r = sum();
            if(bad || *p || ((l.is | r.is) & IMAG)) return;
            l = plus(&l, &r, -1);
            if(!plain(&l) || l.nd > 2) quad = false;
            for(int i = 0; i < 3; i++) c[k][i] = quad ? l.n[i] : 0;
        }
        for(int k = 1; k < 4; k++) if(c[k][1] != c[0][1] || c[k][2] != c[0][2]) quad = false;
        double const y2 = (c[2][0] - 2 * c[1][0] + c[0][0]) / 2;
        circle = quad && c[0][2] != 0 && y2 == c[0][2] && fabs(c[3][0] - 3 * c[2][0] + 3 * c[1][0] - c[0][0]) < 1e-9;
        straight = quad && c[0][2] == 0 && y2 == 0;
        if(circle) {
            double const A = c[0][2], E = c[1][0] - c[0][0] - A, cx = -c[0][1] / (2 * A), cy = -E / (2 * A), r = sqrt(cx * cx + cy * cy - c[0][0] / A);
            if(!(r > 0)) return;                        /* no point, or one: nothing to draw */
            f->view[0] = cx - r; f->view[1] = cx + r; f->view[2] = cy - r; f->view[3] = cy + r;
        }
        double const by = c[1][0] - c[0][0];
        if(straight && c[0][1] != 0 && by != 0) {       /* where it cuts the axes */
            double const u = -c[0][0] / c[0][1], v = -c[0][0] / by;
            f->view[0] = u < 0 ? u : 0; f->view[1] = u > 0 ? u : 0; f->view[2] = v < 0 ? v : 0; f->view[3] = v > 0 ? v : 0;
        }
        if(!equal) { row(FIT_DRAW); return; }
        if(circle) row(FIT_CIRCLE);
        if(!straight) row(FIT_IMPL);
        if(!circle) row(FIT_SOLVEY);
        row(FIT_DRAW);
        return;
    }
    if(n != 1) return;
    char t[256];
    shape_t l = read_side(e, 0, rel, s, sizeof s);
    if(bad) return;
    shape_t r = read_side(e, rel + 1, e->n, t, sizeof t);
    if(bad || ((l.is | r.is) & IMAG) || !(l.var || r.var)) return;
    row(FIT_SOLVE);
    if(equal && ((l.is | r.is) & TRIG)) row(FIT_TRIG);
    if(equal && r.rat && !r.var && r.n[0] == 0 && l.var) { f->a = 0; f->b = (int16_t)rel; function_rows(&l, true); }
    else row(FIT_DRAW);
}

char const *fits_name(int fit)
{
    static char const *const name[FIT_N] = {
        [FIT_WORK] = "Show Working", [FIT_FACTOR] = "Factorise", [FIT_EXPAND] = "Expand", [FIT_SOLVE0] = "Solve = 0", [FIT_SOLVE] = "Solve",
        [FIT_TRIG] = "Trig Equation: From, To", [FIT_COMPSQ] = "Complete the Square", [FIT_DIFF] = "Differentiate", [FIT_INTEG] = "Integrate",
        [FIT_STATP] = "Stationary Points", [FIT_PARTF] = "Partial Fractions", [FIT_SIMPL] = "Simplify", [FIT_RFORM] = "R Form",
        [FIT_BINOM] = "Binomial Expansion", [FIT_LOGS] = "Combine Logs", [FIT_RATION] = "Rationalise", [FIT_SOLVEY] = "Solve for y",
        [FIT_IMPL] = "dy/dx", [FIT_CIRCLE] = "Centre and Radius", [FIT_DRAW] = "Draw", [FIT_PRIME] = "Prime Factors", [FIT_DECIMAL] = "Decimal", [FIT_EXACT] = "Exact Form",
        [FIT_MIXED] = "Mixed Number", [FIT_STANDARD] = "Standard Form", [FIT_DET] = "Determinant", [FIT_INV] = "Inverse", [FIT_TRANS] = "Transpose",
        [FIT_VMAG] = "Magnitude", [FIT_NORM] = "Magnitude", [FIT_UNITV] = "Unit Vector", [FIT_MEAN] = "Mean", [FIT_SD] = "Standard Deviation", [FIT_MEDIAN] = "Median", [FIT_SUM] = "Sum",
        [FIT_MOD] = "Modulus", [FIT_ARG] = "Argument", [FIT_CONJ] = "Conjugate",
    };
    return name[fit];
}

char const *fits_command(int fit)
{
    static char const *const cmd[FIT_N] = {
        [FIT_FACTOR] = "factor()", [FIT_EXPAND] = "expand()", [FIT_SOLVE0] = "solve()", [FIT_COMPSQ] = "compsq()", [FIT_DIFF] = "diff()",
        [FIT_INTEG] = "integrate()", [FIT_STATP] = "statpts()", [FIT_PARTF] = "partfrac()", [FIT_SIMPL] = "simplify()", [FIT_RFORM] = "rform()",
        [FIT_BINOM] = "binomial()", [FIT_LOGS] = "logcombine()", [FIT_RATION] = "rationalise()", [FIT_SOLVEY] = "solve()", [FIT_IMPL] = "implicit()", [FIT_CIRCLE] = "circle()",
        [FIT_DET] = "mdet()", [FIT_INV] = "minv()", [FIT_TRANS] = "Trn(", [FIT_VMAG] = "vmag()", [FIT_NORM] = "Norm(", [FIT_UNITV] = "UnitV(", [FIT_MEAN] = "Mean(", [FIT_SD] = "StdDev_",
        [FIT_MEDIAN] = "Median(", [FIT_SUM] = "Sum(", [FIT_MOD] = "Abs(", [FIT_ARG] = "Arg(", [FIT_CONJ] = "Conjg(",
    };
    return cmd[fit];
}
