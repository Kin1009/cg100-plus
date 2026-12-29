/* v210work: the lines between the lines of a Working: "Subtract 3 from both sides: 2x = 8". cas_steps.h says what is here.
   A line is built from pieces (b0, bs, bv, bw); one that doesn't fit is not written, and the lines after it neither. */
#include "cas_steps.h"
#include "matrix.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ZERO c_int(0)
#define ONE c_int(1)
#define SQ "\xe5\xc2"
#define TIMES "\xa9"

static struct { char t[100]; int n; cx r[CAS_WORK_REFS]; int k; bool bad; } B;
static void b0(void) { B.n = B.k = 0; B.t[0] = 0; B.bad = false; }
static void bs(char const *s)
{
    int n = (int)strlen(s);
    if(B.n + n >= (int)sizeof B.t - 1) { B.bad = true; return; }
    memcpy(B.t + B.n, s, n + 1);
    B.n += n;
}
static void bv(cx a)
{
    if(!a || B.k >= CAS_WORK_REFS) { B.bad = true; return; }
    char t[3] = { 6, (char)('0' + B.k), 0 };
    B.r[B.k++] = a;
    bs(t);
}
static bool bw(char const *label)
{
    if(B.bad || cas_error) return false;
    cas_work_text(label, B.t, B.r, B.k);
    return true;
}
static bool below0(cx a)
{
    int64_t p, q;
    if(c_type(a) == C_MUL && c_n(a)) return below0(c_arg(a, 0));
    if(c_rational(a, &p, &q)) return p < 0;
    if(c_type(a) == C_FLT) return c_float(a) < 0;
    return false;
}
static void bsigned(cx a) { if(below0(a)) { bs("-"); a = c_neg(a); } bv(a); }           /* -2, not (-2) */
static void bterm(cx a, bool first) { if(below0(a)) { bs("-"); a = c_neg(a); } else if(!first) bs("+"); bv(a); }
static cx S(cx a) { return cas_simplify(a); }
static cx X2(cx a, int v) { return cas_subst(a, v, c_powi(c_sym(v), 2)); }

/* the terms of a, the highest power first */
static int terms(cx a, cx *t, int max)
{
    int n = c_type(a) == C_ADD ? c_n(a) : 1;
    if(n > max) return 0;
    int v = cas_main_symbol(a);
    cx c[9];
    int d = v >= 0 && n > 1 ? cas_poly(a, v, c, 8) : -1, k = 0;
    if(d > 0) {
        int m = 0;
        for(int i = 0; i <= d; i++) m += !c_is(c[i], 0);
        if(m == n) { for(int i = d; i >= 0; i--) if(!c_is(c[i], 0)) t[k++] = c_mul(c[i], c_powi(c_sym(v), i)); return k; }
    }
    cas_error = 0;
    for(int i = n - 1; i >= 0; i--) t[k++] = n > 1 ? c_arg(a, i) : a;
    return k;
}

/* a sum with no brackets round it, whatever stands before it */
static void bsum(cx a)
{
    cx t[8];
    int n = terms(a, t, 8);
    if(!n) bv(a);
    for(int i = 0; i < n; i++) bterm(t[i], !i);
}

//--- Equations of the first degree -------------------------------------------------------

static char const *sign_of(int kind) { return kind == R_LT ? " < " : kind == R_GT ? " > " : kind == R_LE ? " \x10 " : kind == R_GE ? " \x12 " : " = "; }
static int turned(int kind) { return kind == R_LT ? R_GT : kind == R_GT ? R_LT : kind == R_LE ? R_GE : kind == R_GE ? R_LE : kind; }
static bool sq_mode;                    /* the letter stands for its square */
static void brel(cx L, cx R, int kind, int v)
{
    bv(sq_mode ? X2(L, v) : L);
    bs(sign_of(kind));
    bv(sq_mode ? X2(R, v) : R);
}
/* terms typed at the top of the line's two sides: more than the tree has: like terms came together when it was read */
static int typed_terms(char const *s)
{
    int d = 0, n = 0;
    bool in = false;
    for(; *s; s++) {
        if(*s == '(') d++;
        else if(*s == ')') { if(--d < 0) break; }
        else if(!d && (*s == ',')) break;
        if(!d && (*s == '+' || *s == '-' || *s == '=' || *s == '<' || *s == '>')) { in = false; continue; }
        if(!in) { in = true; n++; }
    }
    return n;
}
/* brackets typed with something in front, 3(x+2): how many terms they become more; 0: none (the tree has them multiplied out) */
static int typed_brackets(char const *s)
{
    int more = 0, d = 0;
    for(char const *p = s; *p; p++) {
        if(*p == ')' && --d < 0) break;
        if(!d && *p == ',') break;
        if(*p != '(') continue;
        d++;
        char const b = p > s ? p[-1] : 0;
        if(d > 1 || !b || b == '/' || b == '^' || strchr("=<>+", b)) continue;
        int k = 0, e = 0;
        for(char const *q = p + 1; *q && !(e == 0 && *q == ')'); q++) {
            if(*q == '(') e++; else if(*q == ')') e--;
            else if(!e && (*q == '+' || *q == '-') && q > p + 1) k++;
        }
        more += k;
    }
    return more;
}
static int tree_terms(cx a) { return c_type(a) == C_ADD ? c_n(a) : 1; }
static int64_t den_of(cx t)
{
    int64_t p, q;
    if(c_rational(t, &p, &q)) return q;
    if(c_type(t) == C_MUL && c_n(t) && c_rational(c_arg(t, 0), &p, &q)) return q;
    return 1;
}
static bool has_bracket(cx t)
{
    if(c_type(t) == C_MUL) { for(int i = 0; i < c_n(t); i++) if(c_type(c_arg(t, i)) == C_ADD) return true; }
    return false;
}
static int64_t gcd64(int64_t a, int64_t b) { if(a < 0) a = -a; if(b < 0) b = -b; while(b) { int64_t t = a % b; a = b; b = t; } return a; }
static cx times_each(cx a, int64_t k)
{
    if(c_type(a) != C_ADD) return c_mul(c_int(k), a);
    cx t[16];
    int n = c_n(a);
    if(n > 16) return cas_expand(c_mul(c_int(k), a));
    for(int i = 0; i < n; i++) t[i] = c_mul(c_int(k), c_arg(a, i));
    return c_sum(t, n);
}

static bool linear(cx a, int v, char const *src, cx ans)
{
    if(c_type(a) != C_REL) return false;
    int kind = c_kind(a);
    cx L = c_arg(a, 0), R = c_arg(a, 1), c[2], d[2];
    if(kind == R_NE || c_type(L) == C_REL || cas_poly(cas_expand(c_sub(L, R)), v, c, 1) != 1) return false;
    int dl = cas_poly(cas_expand(L), v, c, 1), dr = cas_poly(cas_expand(R), v, d, 1);
    if(dl < 0 || dr < 0 || cas_error) return false;
    double lead = cas_has_letter(c_sub(c[1], d[1])) ? 1 : cas_eval(c_sub(c[1], d[1]), NULL);
    if(kind != R_EQ && cas_has_letter(c_sub(c[1], d[1]))) return false;
    (void)lead;
    if(src) {
        int const br = typed_brackets(src);
        bool const like = typed_terms(src) + br > tree_terms(L) + tree_terms(R);
        if(br || like) {
            b0(); brel(L, R, kind, v);
            if(!bw(!br ? "Collect like terms:" : like ? "Expand the brackets and collect like terms:" : "Expand the brackets:")) return false;
        }
    }
    /* fractions: those of a bracket, or all when there is more than one term in v */
    int64_t m = 1, nx = 0, nq = 0;
    cx side[2] = { L, R };
    for(int s = 0; s < 2; s++) for(int i = 0; i < tree_terms(side[s]); i++) { cx t = c_type(side[s]) == C_ADD ? c_arg(side[s], i) : side[s]; nx += !c_free_of(t, v); nq += den_of(t) > 1; }
    for(int s = 0; s < 2; s++) for(int i = 0; i < tree_terms(side[s]); i++) {
        cx t = c_type(side[s]) == C_ADD ? c_arg(side[s], i) : side[s];
        int64_t q = has_bracket(t) || nx > 1 || nq > 1 ? den_of(t) : 1;
        m = m / gcd64(m, q) * q;
        if(m > 100000) return false;
    }
    if(m > 1) {
        L = times_each(L, m); R = times_each(R, m);
        b0(); bs("Multiply both sides by "); bv(c_int(m)); bs(": "); brel(L, R, kind, v);
        if(!bw("")) return false;
    }
    cx eL = cas_expand(L), eR = cas_expand(R);
    if(c_cmp(eL, L) || c_cmp(eR, R)) {
        L = eL; R = eR;
        b0(); brel(L, R, kind, v);
        if(!bw("Expand the brackets:")) return false;
    }
    if(cas_poly(L, v, c, 1) < 0 || cas_poly(R, v, d, 1) < 0) return false;
    cx x = c_sym(v);
    bool right = c_is(c[1], 0);                         /* 11 = 2x+3: x stays on the right */
    if(!right && !c_is(d[1], 0)) {
        cx t = c_mul(d[1], x);
        bool neg = below0(t);
        c[1] = S(c_sub(c[1], d[1])); d[1] = ZERO;
        L = c_add(c_mul(c[1], x), c[0]); R = d[0];
        b0(); bs(neg ? "Add " : "Subtract "); bv(sq_mode ? X2(neg ? c_neg(t) : t, v) : neg ? c_neg(t) : t); bs(neg ? " to both sides: " : " from both sides: ");
        brel(L, R, kind, v);
        if(!bw("")) return false;
    }
    cx k = right ? d[1] : c[1], b = right ? d[0] : c[0], n = right ? c[0] : d[0];
    #define ROW(K, N) do { cx kx_ = c_mul(K, x); if(right) brel(N, kx_, kind, v); else brel(kx_, N, kind, v); } while(0)
    if(!c_is(b, 0)) {
        bool neg = below0(b);
        n = S(c_sub(n, b));
        b0(); bs(neg ? "Add " : "Subtract "); bv(neg ? c_neg(b) : b); bs(neg ? " to both sides: " : " from both sides: ");
        ROW(k, n);
        if(!bw("")) return false;
    }
    int64_t p, q;
    if(c_rational(k, &p, &q) && q > 1) {
        k = c_int(p); n = S(c_mul(n, c_int(q)));
        b0(); bs("Multiply both sides by "); bv(c_int(q)); bs(": ");
        ROW(k, n);
        if(!bw("")) return false;
    }
    if(!c_is(k, 1)) {
        bool turn = kind != R_EQ && cas_eval(k, NULL) < 0;
        n = S(c_div(n, k));
        if(turn) kind = turned(kind);
        b0(); bs(turn ? "Divide by " : "Divide both sides by "); bsigned(k); bs(turn ? ", so the sign turns round: " : ": ");
        ROW(ONE, n);
        if(!bw("")) return false;
    }
    #undef ROW
    return !cas_error && (!ans || !c_cmp(n, ans) || c_is(S(c_sub(n, ans)), 0));
}

#define TRY(call) int e0_ = cas_error, w0_ = cas_work_n(); bool ok_ = !e0_ && (call) && !cas_error; if(!ok_) { cas_work_trim(w0_); cas_error = e0_; }

bool cas_steps_linear(cx a, int v, char const *src, cx ans)
{
    TRY(linear(a, v, src, ans))
    return ok_;
}

static void nm_of(int v, char *nm)
{
    if(v >= 0 && v < 26) { nm[0] = cas_letter(v); nm[1] = 0; }
    else strcpy(nm, v == S_THETA ? "\xe6\x47" : "x");
}

static bool square(cx a, int v, char const *src)
{
    if(c_type(a) != C_REL || c_kind(a) != R_EQ) return false;
    cx L = cas_expand(c_arg(a, 0)), R = cas_expand(c_arg(a, 1)), c[3], d[3];
    if(cas_poly(L, v, c, 2) < 0 || cas_poly(R, v, d, 2) < 0) return false;
    for(int i = 1; i < 3; i++) if(cas_has_letter(c[i]) || cas_has_letter(d[i])) return false;
    if(!c_is(c[1], 0) || !c_is(d[1], 0) || c_is(S(c_sub(c[2], d[2])), 0)) return false;
    cx val = S(c_div(c_sub(d[0], c[0]), c_sub(c[2], d[2])));
    if(cas_has_letter(val) || !(cas_eval(val, NULL) > 0)) return false;
    cx x = c_sym(v), l = c_add(c_mul(c[2], x), c[0]), r = c_add(c_mul(d[2], x), d[0]);
    if(!(c_is(c[2], 1) && c_is(c[0], 0) && c_is(d[2], 0))) {
        sq_mode = true;
        bool ok = linear(c_rel(R_EQ, l, r), v, NULL, val);
        sq_mode = false;
        if(!ok) return false;
    }
    (void)src;
    char nm[4];
    nm_of(v, nm);
    b0(); bs(nm); bs(" = \xe5\xbe"); bv(S(c_sqrt(val)));
    return bw("Square root of both sides:");
}
bool cas_steps_square(cx a, int v, char const *src)
{
    TRY(square(a, v, src))
    return ok_;
}

static bool is_root(cx a) { int64_t p, q; return c_type(a) == C_POW && c_rational(c_arg(a, 1), &p, &q) && p == 1 && q == 2; }
static bool root(cx a, int v)
{
    if(c_type(a) != C_REL || c_kind(a) != R_EQ) return false;
    cx L = c_arg(a, 0), R = c_arg(a, 1);
    if(!is_root(L) || !c_free_of(R, v) || cas_has_letter(R) || !(cas_eval(R, NULL) >= 0)) return false;
    cx g = c_arg(L, 0), n = S(c_powi(R, 2)), c[2];
    if(cas_poly(g, v, c, 1) != 1) return false;
    cx e = c_rel(R_EQ, g, n);
    cas_work("Square both sides:", e);
    return (c_is(c[1], 1) && c_is(c[0], 0)) || linear(e, v, NULL, 0);
}
bool cas_steps_root(cx a, int v)
{
    TRY(root(a, v))
    return ok_;
}

static cx over_x;
static bool over(cx a, int v)
{
    if(c_type(a) != C_REL || c_kind(a) != R_EQ) return false;
    cx L = c_arg(a, 0), R = c_arg(a, 1), k = ONE, g = 0, c[2];
    if(!c_free_of(R, v)) { cx t = L; L = R; R = t; }
    if(!c_free_of(R, v) || c_is(R, 0) || cas_has_letter(R)) return false;
    for(int i = 0; i < (c_type(L) == C_MUL ? c_n(L) : 1); i++) {
        cx f = c_type(L) == C_MUL ? c_arg(L, i) : L;
        if(c_free_of(f, v)) k = c_mul(k, f);
        else if(!g && c_type(f) == C_POW && c_is(c_arg(f, 1), -1)) g = c_arg(f, 0);
        else return false;
    }
    if(!g || cas_has_letter(k) || cas_poly(g, v, c, 1) != 1 || cas_has_letter(c[1]) || cas_has_letter(c[0])) return false;
    over_x = S(c_div(c_sub(c_div(k, R), c[0]), c[1]));
    cx e = c_rel(R_EQ, k, c_mul(R, g));
    b0(); bs("Multiply both sides by "); bv(g); bs(": "); brel(k, c_mul(R, g), R_EQ, v);
    return bw("") && linear(e, v, NULL, over_x);
}
cx cas_steps_over(cx a, int v, char const *src)
{
    (void)src;
    TRY(over(a, v))
    return ok_ ? c_list(&over_x, 1) : 0;
}

/* (x-2)(x-3) = 0: "One bracket must be 0: x-2 = 0 or x-3 = 0" */
void cas_steps_brackets(cx fac, int v)
{
    int e0 = cas_error, n = c_type(fac) == C_MUL ? c_n(fac) : 1, k = 0;
    b0();
    for(int i = 0; i < n; i++) {
        cx f = c_type(fac) == C_MUL ? c_arg(fac, i) : fac;
        if(c_free_of(f, v)) continue;
        if(c_type(f) == C_POW) f = c_arg(f, 0);
        if(k++) bs(" or ");
        bsum(f); bs(" = 0");
    }
    if(k) bw(k == 1 ? "So the bracket is 0:" : "One bracket must be 0:");
    cas_error = e0;
}

//--- Brackets ----------------------------------------------------------------------------

/* p times q written out term by term, nothing collected, into the line begun; false: too long */
static bool each_by_each(cx p, cx q, bool *same)
{
    cx a[8], b[8], sum = 0;
    int na = terms(p, a, 8), nb = terms(q, b, 8), k = 0;
    if(!na || !nb || na * nb > 12) return false;
    for(int i = 0; i < na; i++) for(int j = 0; j < nb; j++) { bterm(cas_expand(c_mul(a[i], b[j])), !k); k++; }
    sum = cas_expand(c_mul(p, q));
    *same = tree_terms(sum) == na * nb;                 /* nothing to collect */
    return true;
}
static bool expand(cx a, char const *src, cx r)
{
    if(!c_cmp(a, r)) {                                  /* a number times one bracket is multiplied out as it is read */
        char const *p = src;
        if(!typed_brackets(src)) return false;
        while((*p >= '0' && *p <= '9') || *p == '-') p++;
        int d = 0;
        char const *q = p;
        for(; *q; q++) { if(*q == '(') d++; else if(*q == ')' && !--d) break; }
        b0();
        if(p > src && *p == '(' && *q && (!q[1] || !strcmp(q + 1, ")")) && p - src < 9 && strcmp(p - 1, "-")) {
            char n[12];
            memcpy(n, src, p - src);
            n[p - src] = 0;
            if(!strcmp(n, "-")) strcpy(n, "-1");
            bs("Multiply each term by "); bs(n); bs(": "); bv(r);
            return bw("");
        }
        bv(r);
        return bw("Expand the brackets and collect like terms:");
    }
    cx f[4], k = ONE;
    int nf = 0;
    bool square = false, same;
    if(c_type(a) == C_ADD) {                            /* 3(x+2)+2(x-1): each multiplied out, then collected */
        int n = 0, any = 0;
        b0();
        for(int i = c_n(a) - 1; i >= 0; i--) {
            cx t = c_arg(a, i), e = cas_expand(t), p[12];
            any += c_cmp(e, t) != 0;
            int m = terms(e, p, 12);
            if(!m || n + m > 12) return false;
            for(int j = 0; j < m; j++) bterm(p[j], !n++);
        }
        if(!any) return false;
        if(!bw("Expand the brackets:")) return false;
        if(n > tree_terms(r)) cas_work("Collect like terms:", r);
        return true;
    }
    for(int i = 0; i < (c_type(a) == C_MUL ? c_n(a) : 1); i++) {
        cx t = c_type(a) == C_MUL ? c_arg(a, i) : a;
        int64_t n;
        if(c_type(t) == C_ADD) { if(nf >= 4) return false; f[nf++] = t; }
        else if(c_type(t) == C_POW && c_type(c_arg(t, 0)) == C_ADD && c_integer(c_arg(t, 1), &n) && n > 1 && nf + n <= 4) { square = true; while(n--) f[nf++] = c_arg(t, 0); }
        else k = c_mul(k, t);
    }
    if(!nf) return false;
    if(nf > 1 && !square && c_is(k, 1)) {               /* the brackets in the order they were typed */
        char t[80];
        char const *p = src;
        cx g[4];
        int i = 0;
        for(; i < nf && *p == '('; i++) {
            int d = 0, n = 0;
            for(; *p && n < 78; p++) { t[n++] = *p; if(*p == '(') d++; else if(*p == ')' && !--d) { p++; break; } }
            t[n] = 0;
            g[i] = d ? 0 : cas_parse(t);
            if(!g[i] || cas_error || c_type(g[i]) != C_ADD) break;
        }
        cas_error = 0;
        if(i == nf && !c_cmp(cas_expand(c_prod(g, nf)), r)) memcpy(f, g, sizeof f);
    }
    if(square) { b0(); if(!c_is(k, 1)) bv(k); for(int i = 0; i < nf; i++) { bs("("); bv(f[i]); bs(")"); } if(!bw(nf == 2 ? "Write it twice:" : "Write the brackets out:")) return false; }
    cx p = f[0];
    for(int i = 1; i < nf; i++) {
        b0();
        if(!each_by_each(p, f[i], &same)) return false;
        if(!bw(i > 1 ? "Times the next bracket:" : nf > 2 ? "The first two brackets:" : "Each term times each term:")) return false;
        p = cas_expand(c_mul(p, f[i]));
        if(!same) cas_work("Collect like terms:", p);
    }
    if(!c_is(k, 1)) { b0(); bs("Multiply each term by "); bsigned(k); bs(": "); bv(r); if(!bw("")) return false; p = cas_expand(c_mul(k, p)); }
    return !c_cmp(p, r);
}
void cas_steps_expand(cx a, char const *src, cx r)
{
    TRY(expand(a, src, r))
    (void)ok_;
}

//--- Factorising -------------------------------------------------------------------------

static cx mono(int64_t c, int v, int k) { return c_mul(c_int(c), c_powi(c_sym(v), k)); }
/* two whole numbers with product m and sum s, the smaller first */
static bool two_numbers(int64_t m, int64_t s, int64_t *p, int64_t *q)
{
    int64_t D = s * s - 4 * m, r = 0;
    if(D < 0 || D > 4000000000000LL) return false;
    int64_t lo = 0, hi = 2000001;
    while(lo + 1 < hi) { r = (lo + hi) / 2; if(r * r <= D) lo = r; else hi = r; }
    if(lo * lo != D || (s + lo) % 2) return false;
    *p = (s - lo) / 2; *q = (s + lo) / 2;
    if((*p < 0 ? -*p : *p) > (*q < 0 ? -*q : *q)) { int64_t t = *p; *p = *q; *q = t; }
    return true;
}
/* a x² + b x + c, no number in common: false when it doesn't factorise. alone: nothing in front of it */
static bool quad_rows(int64_t a, int64_t b, int64_t c, int v, bool alone)
{
    int64_t p, q;
    if(!c || a < 1 || !two_numbers(a * c, b, &p, &q)) return false;
    if(!b) {
        int64_t g = 1, h = 1;
        while(g * g < a) g++;
        while(h * h < -c) h++;
        b0(); if(g > 1) { bs("("); bv(mono(g, v, 1)); bs(")"); } else bv(c_sym(v));
        bs(SQ "-"); bv(c_int(h)); bs(SQ);
        return bw("Difference of two squares:");
    }
    b0(); bs("Two numbers that multiply to ");
    if(a > 1) { bv(c_int(a)); bs(TIMES); bv(c_int(c)); bs(" = "); }
    bsigned(c_int(a * c)); bs(" and add to "); bsigned(c_int(b)); bs(": "); bsigned(c_int(p)); bs(" and "); bsigned(c_int(q));
    if(!bw("")) return false;
    if(a == 1) return true;
    b0(); bterm(mono(a, v, 2), true); bterm(mono(p, v, 1), false); bterm(mono(q, v, 1), false); bterm(c_int(c), false);
    if(!bw("Split the middle term:")) return false;
    int64_t g = gcd64(a, p), a1 = a / g, p1 = p / g, h = q / a1;
    if(h * a1 != q || h * p1 != c) return false;
    cx in = c_add(mono(a1, v, 1), c_int(p1));
    b0(); bv(mono(g, v, 1)); bs("("); bv(in); bs(")"); bterm(c_int(h), false); bs("("); bv(in); bs(")");
    if(!bw("Factorise in pairs:")) return false;
    (void)alone;
    return true;
}
static bool factor(cx a, cx r)
{
    int v = cas_main_symbol(a);
    cx c[9], e = cas_expand(a);
    int d = v >= 0 ? cas_poly(e, v, c, 8) : -1;
    int64_t n[9], g = 0;
    if(d < 1 || !c_cmp(r, a)) return false;
    for(int i = 0; i <= d; i++) { if(!c_integer(c[i], &n[i]) || n[i] > 1000000 || n[i] < -1000000) return false; g = gcd64(g, n[i]); }
    if(n[d] < 0) g = -g;
    int low = 0;
    while(!n[low]) low++;
    cx front = mono(g, v, low);
    for(int i = low; i <= d; i++) n[i - low] = n[i] / g;
    d -= low;
    cx t[9], in;
    #define INNER() (in = ({ int k_ = 0; for(int i = d; i >= 0; i--) if(n[i]) t[k_++] = mono(n[i], v, i); c_sum(t, k_); }))
    INNER();
    cx last = in;
    if(!c_is(front, 1)) {
        if(!d) return false;
        b0(); bs("Take out the common factor "); bsigned(front); bs(": "); bsigned(front); bs("("); bv(in); bs(")");
        if(!bw("")) return false;
        last = c_raw(C_MUL, (cx[]){ front, in }, 2);
        if(!c_cmp(c_mul(front, in), r)) return true;
    }
    cx out[8];
    int no = 0;
    bool split = !c_is(front, 1);
    while(d > 2) {                                      /* the factor theorem */
        int64_t P = 0, Q = 0;
        for(int64_t q = 1; q <= 12 && !Q; q++) {
            if(n[d] % q) continue;
            for(int64_t p = 1; p <= 60 && !Q; p++) for(int s = 1; s >= -1; s -= 2) {
                if(n[0] % p || gcd64(p, q) != 1) continue;
                double x = (double)(s * p) / q, y = 0;
                for(int i = d; i >= 0; i--) y = y * x + n[i];
                if(y < 1e-7 && y > -1e-7 && !cas_error) { P = s * p; Q = q; break; }
            }
        }
        if(!Q) break;
        cx f = c_add(mono(Q, v, 1), c_int(-P));
        /* checked with whole numbers: divided, the remainder 0 */
        int64_t w[9], rem = n[d];
        for(int i = d - 1; i >= 0; i--) { if(rem % Q) return false; w[i] = rem / Q; rem = n[i] + w[i] * P; }
        if(rem) return false;
        d--;
        for(int i = 0; i <= d; i++) n[i] = w[i];
        INNER();
        char nm[4];
        nm_of(v, nm);
        b0(); bs("Try "); bs(nm); bs(" = "); bv(c_rat(P, Q)); bs(": it gives 0, so "); 
        cx ft[2]; int nt = terms(f, ft, 2);
        for(int i = 0; i < nt; i++) bterm(ft[i], !i);
        bs(" is a factor");
        if(!bw("")) return false;
        out[no++] = f;
        b0(); if(!c_is(front, 1)) bsigned(front);
        for(int i = 0; i < no; i++) { bs("("); bv(out[i]); bs(")"); }
        bs("("); bv(in); bs(")");
        if(!bw("Divide by it:")) return false;
        split = true;
        last = c_is(front, 1) ? ONE : front;
        for(int i = 0; i < no; i++) last = c_mul(last, out[i]);
        last = c_mul(last, in);
    }
    #undef INNER
    if(d == 2 && quad_rows(n[2], n[1], n[0], v, !split)) { split = true; last = 0; }
    if(!split) return false;
    if(!last || c_cmp(last, r)) { b0(); bs("= "); bv(r); return bw(""); }
    return true;
}
void cas_steps_factor(cx a, cx r)
{
    TRY(factor(a, r))
    (void)ok_;
}
void cas_steps_primes(int64_t n)
{
    int64_t m = n;
    int rows = 0;
    for(int64_t p = 2; p * p <= m; p++)
        while(m % p == 0 && m != p) {
            char t[80];
            snprintf(t, sizeof t, "%lld\xbb%lld = %lld", (long long)m, (long long)p, (long long)(m / p));
            m /= p;
            if(rows++ < 24) cas_work_text("", t, NULL, 0);
        }
    if(rows) { char t[40]; snprintf(t, sizeof t, "%lld is prime", (long long)m); cas_work(t, 0); }
}

/* x²+6x+1: half of 6 is 3 */
static bool compsq(cx f, int v, cx r)
{
    cx c[3];
    if(cas_poly(f, v, c, 2) != 2 || c_is(c[1], 0)) return false;
    cx a = c[2], b = S(c_div(c[1], a)), h = S(c_div(b, c_int(2))), x = c_sym(v), h2 = S(c_mul(h, h));
    bool one = c_is(a, 1);
    if(cas_has_letter(a) || cas_has_letter(b) || cas_has_letter(c[0])) return false;
    cx in = c_add(c_powi(x, 2), c_mul(b, x)), br = c_add(x, h);
    if(!one) {
        b0(); bs("Take out "); bsigned(a); bs(": "); bsigned(a); bs("("); bv(in); bs(")"); if(!c_is(c[0], 0)) bterm(c[0], false);
        if(!bw("")) return false;
    }
    b0(); bs("Half of "); bsigned(b); bs(" is "); bsigned(h); bs(": "); bv(in); bs(" = ("); bv(br); bs(")\x04" "2\x03-"); bv(h2);
    if(!bw("")) return false;
    if(!c_is(c[0], 0)) {
        b0(); bs("= "); if(!one) bsigned(a);
        bs("("); bv(br); bs(")\x04" "2\x03"); bterm(S(c_neg(c_mul(a, h2))), false); bterm(c[0], false);
        if(!bw("")) return false;
    }
    if(!c_is(c[0], 0) || !one) { b0(); bs("= "); bv(r); if(!bw("")) return false; }
    return true;
}
void cas_steps_compsq(cx f, int v, cx r)
{
    TRY(compsq(f, v, r))
    (void)ok_;
}

//--- Fractions ---------------------------------------------------------------------------

static void top_bottom(cx a, cx *n, cx *d)
{
    *n = *d = ONE;
    for(int i = 0; i < (c_type(a) == C_MUL ? c_n(a) : 1); i++) {
        cx f = c_type(a) == C_MUL ? c_arg(a, i) : a;
        int64_t p, q;
        if(c_type(f) == C_POW && c_integer(c_arg(f, 1), &p) && p < 0) *d = c_mul(*d, c_powi(c_arg(f, 0), (int)-p));
        else if(c_rational(f, &p, &q)) { *n = c_mul(*n, c_int(p)); *d = c_mul(*d, c_int(q)); }
        else *n = c_mul(*n, f);
    }
}
static bool cancel(cx a, cx r)
{
    cx n, d, rn, rd;
    int v = cas_main_symbol(a);
    if(v < 0) return false;
    top_bottom(a, &n, &d);
    top_bottom(r, &rn, &rd);
    cx c[9];
    if(c_free_of(d, v) || cas_poly(n, v, c, 8) < 1 || cas_poly(d, v, c, 8) < 1) return false;
    if(cas_poly(rn, v, c, 8) < 0 || cas_poly(rd, v, c, 8) < 0) return false;
    cx g = cas_exact_div(cas_expand(n), cas_expand(rn));
    if(!g || c_free_of(g, v) || !c_is(S(c_sub(c_mul(g, rd), d)), 0)) return false;
    cx fn = cas_factor(cas_expand(n)), fd = cas_factor(cas_expand(d));
    g = cas_factor(g);
    if(cas_error) return false;
    if(c_cmp(fn, n) || c_cmp(fd, d)) { b0(); bs("\x01"); bv(fn); bs("\x02"); bv(fd); bs("\x03"); if(!bw("Factorise:")) return false; }
    b0(); bs("Cancel ");
    cx t[4]; int k = c_type(g) == C_ADD ? terms(g, t, 4) : 0;
    if(k) for(int i = 0; i < k; i++) bterm(t[i], !i); else bv(g);
    bs(": "); bv(r);
    return bw("");
}
void cas_steps_cancel(cx a, cx r)
{
    TRY(cancel(a, r))
    (void)ok_;
}

/* different brackets of the first degree: 1 = A(x+2)+B(x+1), then x = -1 and x = -2 */
static bool partfrac(cx a, int v, cx r)
{
    cx n, d, con, fac[4], c[9];
    int mult[4];
    top_bottom(a, &n, &d);
    if(v < 3) return false;
    int dn = cas_poly(n, v, c, 8), dd = cas_poly(cas_expand(d), v, c, 8), nf = cas_factor_list(cas_expand(d), v, &con, fac, mult, 4);
    if(nf < 2 || nf > 3 || dd != nf || (dn < 0 && !c_free_of(n, v)) || dn >= dd || cas_has_letter(con)) return false;
    (void)r;
    b0();
    bv(n); bs(" = ");
    cx rest[3], val[3], root[3];
    for(int i = 0; i < nf; i++) {
        if(mult[i] != 1 || cas_poly(fac[i], v, c, 1) != 1 || cas_has_letter(c[0]) || cas_has_letter(c[1])) return false;
        root[i] = S(c_neg(c_div(c[0], c[1])));
        rest[i] = con;
        for(int j = 0; j < nf; j++) if(j != i) rest[i] = c_mul(rest[i], fac[j]);
        char A[3] = { (char)('A' + i), 0, 0 };
        if(i) bs("+");
        bs(A);
        if(nf == 2 && c_is(con, 1)) { bs("("); bv(rest[i]); bs(")"); } else bv(rest[i]);
    }
    if(!bw("Multiply by the bottom:")) return false;
    char nm[4];
    nm_of(v, nm);
    for(int i = 0; i < nf; i++) {
        char A[3] = { (char)('A' + i), 0, 0 };
        cx nv = S(cas_subst(n, v, root[i])), k = S(cas_subst(rest[i], v, root[i]));
        val[i] = S(c_div(nv, k));
        b0(); bs("Put "); bs(nm); bs(" = "); bv(root[i]); bs(": "); bv(nv); bs(" = ");
        if(c_is(k, -1)) bs("-"); else if(!c_is(k, 1)) bsigned(k);
        bs(A); bs(", so "); bs(A); bs(" = "); bv(val[i]);
        if(!bw("")) return false;
    }
    return true;
}
bool cas_steps_own_identity;
void cas_steps_partfrac(cx a, int v, cx r)
{
    if(cas_steps_own_identity) return;
    int e0 = cas_error, n = cas_work_n();
    if(n && !strcmp(cas_work_label(n - 1), "Then match coefficients")) cas_work_trim(n - 1); else return;
    if(c_type(r) != C_ADD) return;                      /* (it cancelled: one fraction, nothing to match) */
    if(!partfrac(a, v, r) || cas_error) { cas_work_trim(n - 1); cas_error = e0; cas_work("Then match coefficients", 0); }
}

//--- Differentiating ---------------------------------------------------------------------

void cas_steps_term(cx t, int v)
{
    int e0 = cas_error;
    char nm[4], h[20];
    nm_of(v, nm);
    cx d = cas_diff(t, v);
    snprintf(h, sizeof h, "d/d%s of ", nm);
    b0(); bs(h); bsigned(t); bs(" = "); bv(d);
    bw("");
    cas_error = e0;
}
void cas_steps_power(cx a, int v)
{
    int e0 = cas_error;
    cx k = ONE, n = 0;
    for(int i = 0; i < (c_type(a) == C_MUL ? c_n(a) : 1); i++) {
        cx f = c_type(a) == C_MUL ? c_arg(a, i) : a;
        if(c_free_of(f, v)) k = c_mul(k, f);
        else if(c_type(f) == C_SYM && !n) n = ONE;
        else if(c_type(f) == C_POW && c_type(c_arg(f, 0)) == C_SYM && c_free_of(c_arg(f, 1), v) && !n) n = c_arg(f, 1);
        else return;
    }
    if(!n || c_is(n, 1)) { cas_steps_term(a, v); return; }
    char nm[4];
    int64_t w;
    nm_of(v, nm);
    if(!c_integer(n, &w) || w < 0) {
        b0(); if(!c_is(k, 1)) bsigned(k); bs(nm); bs("\x04"); bv(n); bs("\x03");
        bw("Write as a power:");
        b0(); bsigned(S(c_mul(k, n))); bs(nm); bs("\x04"); bv(S(c_sub(n, ONE))); bs("\x03");
    }
    else { b0(); bv(cas_diff(a, v)); }
    bw("Times the power, then 1 less:");
    cas_error = e0;
}
void cas_steps_chain(cx a, cx u, int v)
{
    int e0 = cas_error;
    int const ul = S_F0 + 14;           /* a letter nobody types, drawn as the u of the label above it */
    cas_slot_name[14] = "u";
    if(!c_free_of(a, ul)) return;
    cx U = c_sym(ul), g = cas_subst_expr(a, u, U), dg = cas_diff(g, ul);
    char nm[4], h[60];
    char const *const un = "u";
    nm_of(v, nm);
    if(!c_free_of(g, v) || cas_error || !dg) { cas_error = e0; return; }
    snprintf(h, sizeof h, ", dy/d%s = ", un);
    b0(); bs("y = "); bv(g); bs(h); bv(dg);
    if(bw("")) {
        snprintf(h, sizeof h, "dy/d%s = dy/d%s " TIMES " d%s/d%s = ", nm, un, un, nm);
        b0(); bs(h); bv(cas_subst(dg, ul, u)); bs(TIMES); bv(cas_diff(u, v));
        bw("");
    }
    cas_error = e0;
}
void cas_steps_product(cx u, cx w, int v, bool quot)
{
    int e0 = cas_error;
    cx du = cas_diff(u, v), dw = cas_diff(w, v);
    b0(); bs("= ");
    if(quot) { bs("\x01"); bv(w); bs(TIMES); bv(du); bs("-"); bv(u); bs(TIMES); bv(dw); bs("\x02"); bv(w); bs("\x04" "2\x03\x03"); }
    else { bv(u); bs(TIMES); bv(dw); bs("+"); bv(w); bs(TIMES); bv(du); }
    bw("");
    cas_error = e0;
}

//--- Matrices ----------------------------------------------------------------------------

void cas_steps_det(cx const *e, int n)
{
    int e0 = cas_error;
    if(n == 2) { b0(); bs("ad-bc = "); bv(e[0]); bs(TIMES); bv(e[3]); bs("-"); bv(e[1]); bs(TIMES); bv(e[2]); bw(""); }
    if(n == 3) {
        for(int j = 0; j < 3; j++) {
            int p = j == 0 ? 1 : 0, q = j == 2 ? 1 : 2;
            b0(); if(!j) bs("= "); else bs(j == 1 ? "-" : "+");
            bv(e[j]); bs("("); bv(e[3 + p]); bs(TIMES); bv(e[6 + q]); bs("-"); bv(e[3 + q]); bs(TIMES); bv(e[6 + p]); bs(")");
            bw(j ? CAS_CONT : "");
        }
    }
    cas_error = e0;
}
void cas_steps_inv(cx const *e, int n)
{
    int e0 = cas_error;
    if(n == 2) {
        cx r[2] = { c_list((cx[]){ e[3], c_neg(e[1]) }, 2), c_list((cx[]){ c_neg(e[2]), e[0] }, 2) };
        cas_work("Swap a and d, change the signs of b and c:", c_list(r, 2));
        cas_work("Inverse = (1/det) \xa9 this", 0);
    }
    if(n == 3) {
        cx m[9], r[3], t[3];
        for(int i = 0; i < 9; i++) {
            int r0 = i / 3 == 0, r1 = i / 3 == 2 ? 1 : 2, c0 = i % 3 == 0, c1 = i % 3 == 2 ? 1 : 2;
            m[i] = cas_expand(c_sub(c_mul(e[r0 * 3 + c0], e[r1 * 3 + c1]), c_mul(e[r0 * 3 + c1], e[r1 * 3 + c0])));
        }
        for(int i = 0; i < 3; i++) r[i] = c_list(m + 3 * i, 3);
        cas_work("Each number's minor (cross out its row and column):", c_list(r, 3));
        for(int i = 1; i < 9; i += 2) m[i] = c_neg(m[i]);
        for(int i = 0; i < 3; i++) r[i] = c_list(m + 3 * i, 3);
        cas_work("Change the signs in a chessboard pattern:", c_list(r, 3));
        for(int i = 0; i < 3; i++) t[i] = c_list((cx[]){ m[i], m[i + 3], m[i + 6] }, 3);
        cas_work("Turn rows into columns:", c_list(t, 3));
        cas_work("Inverse = (1/det) \xa9 this", 0);
    }
    cas_error = e0;
}

//--- Row reduction, and Casio's own matrix functions -----------------------------------------
#define MAXR 4
#define MAXC 6
static cx grid(cx const *m, int rows, int cols)
{
    cx r[MAXR];
    for(int i = 0; i < rows; i++) r[i] = c_list(m + i * cols, cols);
    return c_list(r, rows);
}
static bool same(cx a, cx b) { return a && b && c_is(S(c_sub(a, b)), 0); }
static void brow(int i) { char t[3] = { 'R', (char)('1' + i), 0 }; bs(t); }
/* a factor before R1: 3R1, (1/2)R1, R1 */
static void bfactor(cx f)
{
    int64_t p, q = 1;
    if(c_is(f, 1)) return;
    bool const frac = !c_rational(f, &p, &q) || q != 1;
    if(frac) bs("(");
    bv(f);
    if(frac) bs(")");
}
/* reduced: rref, with the rows a person would take (a 1 to start with if there is one); else Casio's Ref(, which takes the
   largest number of the column. One line for each kind of step, with the matrix after it */
static void reduce(cx *m, int rows, int cols, bool reduced)
{
    int row = 0;
    for(int col = 0; col < cols && row < rows && !cas_error; col++) {
        int best = -1;
        for(int i = row; i < rows; i++) {
            if(c_is(m[i * cols + col], 0)) continue;
            if(best < 0) best = i;
            else if(reduced ? !c_is(m[best * cols + col], 1) && c_is(m[i * cols + col], 1)
                            : fabs(cas_eval(m[i * cols + col], NULL)) > fabs(cas_eval(m[best * cols + col], NULL))) best = i;
        }
        if(best < 0) continue;
        if(best != row) {
            for(int k = 0; k < cols; k++) { cx t = m[row * cols + k]; m[row * cols + k] = m[best * cols + k]; m[best * cols + k] = t; }
            b0(); bs("Swap "); brow(row); bs(" and "); brow(best); bs(": "); bv(grid(m, rows, cols)); bw("");
        }
        cx const p = m[row * cols + col];
        if(!c_is(p, 1)) {
            int64_t a, b = 1;
            for(int k = 0; k < cols; k++) m[row * cols + k] = S(c_div(m[row * cols + k], p));
            b0(); brow(row); bs(" \xb9 ");
            bool const br = below0(p) || !c_rational(p, &a, &b) || b != 1;
            if(br) bs("(");
            bsigned(p);
            if(br) bs(")");
            bs(": "); bv(grid(m, rows, cols)); bw("");
        }
        int n = 0;
        b0();
        for(int i = reduced ? 0 : row + 1; i < rows; i++) {
            cx const f = m[i * cols + col];
            if(i == row || c_is(f, 0)) continue;
            if(n++) bs(", ");
            brow(i); bs(below0(f) ? "+" : "-"); bfactor(below0(f) ? c_neg(f) : f); brow(row);
            for(int k = 0; k < cols; k++) m[i * cols + k] = S(c_sub(m[i * cols + k], c_mul(f, m[row * cols + k])));
        }
        if(n) { bs(": "); bv(grid(m, rows, cols)); bw(""); }
        row++;
    }
}
bool cas_steps_matrix(int op, cx const *e, int rows, int cols, cx const *ans)
{
    if(rows > MAXR || cols > MAXC || rows < 2 || cols < 2) return false;
    cx const m = grid(e, rows, cols);
    cas_work("The matrix:", m);
    if(op == MAT_DET) return rows <= 3 && same(cas_mdet(m), *ans) && !cas_error;
    if(op == MAT_INV) {
        if(rows > 3) return false;
        cx const r = cas_minv(m);
        if(!r || cas_error) return false;
        for(int i = 0; i < rows * cols; i++) if(!same(c_arg(c_arg(r, i / cols), i % cols), ans[i])) return false;
        return true;
    }
    cx t[MAXR * MAXC];
    memcpy(t, e, rows * cols * sizeof *t);
    reduce(t, rows, cols, op == MAT_RREF);
    for(int i = 0; i < rows * cols; i++) if(!same(t[i], ans[i])) return false;
    if(cas_work_n() == 1) cas_work(op == MAT_RREF ? "It is reduced already" : "It is in echelon form already", 0);
    return !cas_error;
}
