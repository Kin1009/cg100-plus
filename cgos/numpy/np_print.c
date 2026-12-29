/* CG100+ (V210NUMPY): an array as numpy prints it, to the character: the shortest digits that are still the number, cut at
   8 places, all in one format and in columns, lines of 75, "..." from 1000 elements on */
#include "np.h"

//--- a double's digits, exactly (Steele and White's, "Dragon4"): value = num / den, whole numbers of any length ------

#define WORDS 70
typedef struct { int n; uint32_t w[WORDS]; } big_t;
static void big_mul(big_t *a, uint32_t m)
{
    uint64_t c = 0;
    for(int i = 0; i < a->n; i++) { c += (uint64_t)a->w[i] * m; a->w[i] = (uint32_t)c; c >>= 32; }
    if(c) a->w[a->n++] = (uint32_t)c;
}
static void big_shl(big_t *a, int s)
{
    int q = s >> 5, r = s & 31;
    if(!a->n) return;
    if(r) {
        uint32_t c = 0;
        for(int i = 0; i < a->n; i++) { uint32_t w = a->w[i]; a->w[i] = w << r | c; c = w >> (32 - r); }
        if(c) a->w[a->n++] = c;
    }
    if(q) { memmove(a->w + q, a->w, a->n * 4); memset(a->w, 0, q * 4); a->n += q; }
}
static int big_cmp(big_t const *a, big_t const *b)
{
    if(a->n != b->n) return a->n > b->n ? 1 : -1;
    for(int i = a->n - 1; i >= 0; i--) if(a->w[i] != b->w[i]) return a->w[i] > b->w[i] ? 1 : -1;
    return 0;
}
static void big_sub(big_t *a, big_t const *b)
{
    int64_t c = 0;
    for(int i = 0; i < a->n; i++) { c += (int64_t)a->w[i] - (i < b->n ? b->w[i] : 0); a->w[i] = (uint32_t)c; c >>= 32; }
    while(a->n && !a->w[a->n - 1]) a->n--;
}
static void big_add(big_t *a, big_t const *b)
{
    uint64_t c = 0;
    for(int i = 0; i < b->n || c || i < a->n; i++) {
        if(i >= a->n) { a->w[i] = 0; a->n = i + 1; }
        c += (uint64_t)a->w[i] + (i < b->n ? b->w[i] : 0);
        a->w[i] = (uint32_t)c;
        c >>= 32;
    }
}
static void big_pow10(big_t *a, int e) { for(; e >= 9; e -= 9) big_mul(a, 1000000000u); for(; e > 0; e--) big_mul(a, 10); }

/* v > 0. d: its digits (no 0 at the end), *e: the first one's power of ten. At most prec after the point (sci: after the first digit).
   Returns how many; 0: it rounds to 0 */
static int digits(double v, bool f32, int prec, bool sci, char *d, int *e)
{
    union { double d; uint64_t u; } u = { v };
    uint64_t m = u.u & 0xfffffffffffffULL;
    int x = (int)(u.u >> 52 & 0x7ff), low_edge = 0;
    if(x) { m |= 1ULL << 52; low_edge = !(m & (m - 1)) && x > 1; x -= 1075; }
    else x = -1074;
    int half = 0;           /* a float32's neighbours are further away: 29 bits */
    if(f32) half = 29;
    bool even = !(m >> half & 1);
    big_t *b = m_new(big_t, 4), *num = b, *den = b + 1, *lo = b + 2, *hi = b + 3;
    /* everything times 4 (2 for the half of a step, 2 for the shorter step under a power of two) */
    num->n = 2; num->w[0] = (uint32_t)m; num->w[1] = (uint32_t)(m >> 32);
    if(!num->w[1]) num->n = 1;
    big_shl(num, 2);
    den->n = lo->n = 1; den->w[0] = 4; lo->w[0] = low_edge ? 1 : 2;
    *hi = *lo;
    hi->w[0] = 2;
    if(half) { big_shl(lo, half); big_shl(hi, half); }
    if(x > 0) { big_shl(num, x); big_shl(lo, x); big_shl(hi, x); }
    else big_shl(den, -x);
    int k = (int)floor(log10(v));
    if(k > 0) big_pow10(den, k);
    else if(k < 0) { big_pow10(num, -k); big_pow10(lo, -k); big_pow10(hi, -k); }
    /* the first digit is 1 to 9: log10 may be off by one */
    big_t *t = m_new(big_t, 1);
    *t = *den;
    big_mul(t, 10);
    if(big_cmp(num, t) >= 0) { *den = *t; k++; }
    else if(big_cmp(num, den) < 0) { big_mul(num, 10); big_mul(lo, 10); big_mul(hi, 10); k--; }
    /* 9.99.. may round up to the next power of ten in the shortest form */
    *t = *num;
    big_add(t, hi);
    { big_t *ten = m_new(big_t, 1); *ten = *den; big_mul(ten, 10); int c = big_cmp(t, ten); if(even ? c >= 0 : c > 0) { *den = *ten; k++; } m_del(big_t, ten, 1); }
    *e = k;
    int n = 0, last = sci ? k - prec : -prec;       /* the power of ten of the last digit there may be */
    int digit = 0;
    bool low = false, high = false;
    if(k < last) {                                  /* smaller than the last place: 0, or 1 in it */
        n = 0;
        big_mul(den, 5);
        for(int i = k + 1; i < last; i++) big_mul(den, 10);
        if(big_cmp(num, den) > 0) { d[0] = 1; *e = last; n = 1; }
        goto done;
    }
    for(int at = k; ; at--) {
        digit = 0;
        while(big_cmp(num, den) >= 0) { big_sub(num, den); digit++; }
        int c = big_cmp(num, lo);
        low = even ? c <= 0 : c < 0;
        *t = *num;
        big_add(t, hi);
        c = big_cmp(t, den);
        high = even ? c >= 0 : c > 0;
        if(low || high || at == last) break;
        d[n++] = (char)digit;
        big_mul(num, 10); big_mul(lo, 10); big_mul(hi, 10);
    }
    bool down = low;
    if(low == high) {
        big_shl(num, 1);
        int c = big_cmp(num, den);
        down = c < 0 || (c == 0 && !(digit & 1));
    }
    d[n++] = (char)(digit + !down);
    for(int i = n - 1; d[i] == 10; i--) {           /* carried on */
        d[i] = 0;
        if(i) d[i - 1]++;
        else { d[0] = 1; (*e)++; n = 1; break; }
    }
    while(n && !d[n - 1]) n--;
done:
    m_del(big_t, t, 1);
    m_del(big_t, b, 4);
    return n;
}

/* one number as numpy writes it: "-1.25", "3.", sci: "1.5e-07". plus: a sign always. zeros: this many places (sci: filled with 0) */
#define NUM 340
static int number(char *o, double v, bool f32, int prec, bool sci, bool plus, int zeros, int size_e)
{
    char d[32];
    int n = 0, e = 0, k = 0;
    if(signbit(v)) o[n++] = '-';
    else if(plus) o[n++] = '+';
    v = fabs(v);
    if(v != 0) k = digits(v, f32, prec, sci, d, &e);
    if(!k) { e = 0; d[k++] = 0; }
    if(sci) {
        o[n++] = (char)('0' + d[0]);
        o[n++] = '.';
        for(int i = 1; i < k || i <= zeros; i++) o[n++] = (char)('0' + (i < k ? d[i] : 0));
        return n + sprintf(o + n, size_e > 2 ? "e%c%03d" : "e%c%02d", e < 0 ? '-' : '+', abs(e));
    }
    for(int i = 0; i <= (e > 0 ? e : 0); i++) o[n++] = (char)('0' + (e >= 0 && i < k ? d[i] : 0));
    o[n++] = '.';
    if(e < 0) for(int i = 1; i < -e; i++) o[n++] = '0';
    for(int i = e >= 0 ? e + 1 : 0; i < k; i++) o[n++] = (char)('0' + d[i]);
    return n;
}

enum { PREC = 8, THRESHOLD = 1000, EDGE = 3, WIDTH = 75 };        /* (numpy's own; np.set_printoptions is not there) */

//--- a column's format -----------------------------------------------------------------------------------

typedef struct { bool sci, f32, plus; int left, right, prec, size_e; } ff_t;
typedef struct {
    arr_t const *a;
    int dt, width, edge;        /* width of a whole number or a bool */
    bool some;                  /* only the edges */
    ff_t f[2];                  /* decimals; the second: a complex number's other half */
    char const *sep;            /* " " or ", " */
    vstr_t *out;
} fmt_t;

/* f for every element that will be printed */
static void each(fmt_t *f, int axis, char const *p, void (*g)(fmt_t *f, char const *p, void *c), void *c)
{
    arr_t const *a = f->a;
    if(axis == a->nd) { g(f, p, c); return; }
    int n = a->sh[axis];
    for(int i = 0; i < n; i++) {
        if(f->some && 2 * f->edge < n && i == f->edge) i = n - f->edge;
        if(i < n) each(f, axis + 1, p + (long)i * a->st[axis], g, c);
    }
    np_tick(8);
}
typedef struct { double hi, lo; bool any, nan_, inf, ninf; int part; } range_t;
static double half(fmt_t *f, char const *p, int part)
{
    if(f->dt == T_C128) return ((double const *)p)[part];
    double v;
    np_load(f->dt, p, 0, 1, K_F, &v);
    return v;
}
static void see_range(fmt_t *f, char const *p, void *c)
{
    range_t *r = c;
    double v = half(f, p, r->part);
    if(isnan(v)) r->nan_ = true;
    else if(isinf(v)) { r->inf = true; if(v < 0) r->ninf = true; }
    else {
        v = fabs(v);
        if(v != 0) {
            if(!r->any || v > r->hi) r->hi = v;
            if(!r->any || v < r->lo) r->lo = v;
            r->any = true;
        }
    }
}
static void see_width(fmt_t *f, char const *p, void *c)
{
    int part = *(int *)c;
    ff_t *w = &f->f[part];
    double v = half(f, p, part);
    if(!isfinite(v)) return;
    char t[NUM + 40];
    int n = number(t, v, w->f32, PREC, w->sci, w->plus, 0, 0);
    t[n] = 0;
    char *dot = strchr(t, '.'), *e = strchr(t, 'e');
    int left = (int)(dot - t), frac = (int)((e ? e : t + n) - dot - 1);
    if(left > w->left) w->left = left;
    if(frac > w->prec) w->prec = frac;
    if(e && t + n - e - 2 > w->size_e) w->size_e = (int)(t + n - e - 2);
}
static void see_int(fmt_t *f, char const *p, void *c)
{
    (void)c;
    i64 v;
    char t[24];
    np_load(f->dt, p, 0, 1, K_I, &v);
    int n = snprintf(t, sizeof t, "%lld", v);
    if(n > f->width) f->width = n;
}
static void decimals(fmt_t *f, int part)
{
    ff_t *w = &f->f[part];
    range_t r = { .part = part };
    w->f32 = f->dt == T_F32;
    w->plus = part;
    each(f, 0, f->a->p, see_range, &r);
    double ratio = r.any ? r.hi / r.lo : 0;
    w->sci = r.any && (r.hi >= 1e8 || r.lo < 1e-4 || ratio > 1000);
    each(f, 0, f->a->p, see_width, &part);
    w->right = w->sci ? w->prec + 2 + w->size_e : w->prec;
    /* (nan and inf take the room there is, or more to the left) */
    if(r.nan_ && 3 + w->plus - w->right - 1 > w->left) w->left = 3 + w->plus - w->right - 1;
    if((r.inf || r.ninf) && 3 + (w->plus || r.ninf) - w->right - 1 > w->left) w->left = 3 + (w->plus || r.ninf) - w->right - 1;
}
static int put_decimal(char *o, ff_t const *w, double v)
{
    char t[NUM + 40];
    int n = 0, k;
    if(!isfinite(v)) {
        k = sprintf(t, "%s%s", v < 0 ? "-" : w->plus && !isnan(v) ? "+" : w->plus ? "+" : "", isnan(v) ? "nan" : "inf");
        for(int i = k; i < w->left + w->right + 1; i++) o[n++] = ' ';
        memcpy(o + n, t, k);
        return n + k;
    }
    k = number(t, v, w->f32, w->prec, w->sci, w->plus, w->prec, w->size_e);
    int dot = 0;
    while(t[dot] != '.') dot++;
    for(int i = dot; i < w->left; i++) o[n++] = ' ';
    memcpy(o + n, t, k);
    n += k;
    for(int i = k - dot - 1; i < w->right; i++) o[n++] = ' ';
    return n;
}
static int element(fmt_t *f, char const *p, char *o)
{
    if(np_kind[f->dt] == K_I) {
        char t[24];
        i64 v;
        np_load(f->dt, p, 0, 1, K_I, &v);
        int k = f->dt == T_BOOL ? sprintf(t, v ? "True" : "False") : sprintf(t, "%lld", v), n = 0;
        for(int i = k; i < f->width; i++) o[n++] = ' ';
        memcpy(o + n, t, k);
        return n + k;
    }
    if(f->dt != T_C128) return put_decimal(o, f->f, half(f, p, 0));
    int n = put_decimal(o, f->f, half(f, p, 0)), k = n + put_decimal(o + n, f->f + 1, half(f, p, 1)), j = k;
    while(o[j - 1] == ' ') j--;
    memmove(o + j + 1, o + j, k - j);
    o[j] = 'j';
    return k + 1;
}

/* from: where the line in work began in out; indent: the spaces a new line begins with */
static void put_word(fmt_t *f, int *from, char const *w, int n, int width, int indent)
{
    int len = (int)f->out->len - *from;
    if(len + n > width && len > indent) {
        while(f->out->len > (size_t)*from && f->out->buf[f->out->len - 1] == ' ') f->out->len--;
        vstr_add_char(f->out, '\n');
        *from = (int)f->out->len;
        for(int i = 0; i < indent; i++) vstr_add_char(f->out, ' ');
    }
    vstr_add_strn(f->out, w, n);
}
static void level(fmt_t *f, int axis, char const *p, int indent, int width)
{
    arr_t const *a = f->a;
    int n = a->sh[axis], left = a->nd - axis, sep = (int)strlen(f->sep), bare = sep > 1 ? 1 : 0;
    bool some = f->some && 2 * f->edge < n;
    if(left == 1) {
        /* (the line in work counts from its indent, which is there as brackets and spaces) */
        char t[2 * NUM + 90];
        int from = (int)f->out->len - indent, wide = width - (bare > 1 ? bare : 1);
        vstr_add_char(f->out, '[');
        from = (int)f->out->len - indent;
        for(int i = 0; i < n; i++) {
            if(some && i == f->edge) {
                put_word(f, &from, "...", 3, wide, indent);
                vstr_add_str(f->out, f->sep);
                i = n - f->edge;
                if(i >= n) break;
            }
            int k = element(f, p + (long)i * a->st[axis], t);
            put_word(f, &from, t, k, wide, indent);
            if(i < n - 1) vstr_add_str(f->out, f->sep);
            np_tick(16);
        }
        vstr_add_char(f->out, ']');
        return;
    }
    vstr_add_char(f->out, '[');
    for(int i = 0; i < n; i++) {
        if(i) {
            vstr_add_strn(f->out, f->sep, bare);
            for(int j = 1; j < left; j++) vstr_add_char(f->out, '\n');
            for(int j = 0; j < indent; j++) vstr_add_char(f->out, ' ');
        }
        if(some && i == f->edge) {
            vstr_add_str(f->out, "...");
            i = n - f->edge - 1;
            continue;
        }
        level(f, axis + 1, p + (long)i * a->st[axis], indent + 1, width - 1);
    }
    vstr_add_char(f->out, ']');
}

void np_print(mp_print_t const *print, mp_obj_t o, mp_print_kind_t kind)
{
    arr_t const *a = ARR(o);
    bool repr = kind == PRINT_REPR;
    if(!a->nd && !repr) { mp_obj_print_helper(print, np_get(a->dt, a->p), PRINT_STR); return; }
    vstr_t v;
    vstr_init(&v, 80);
    fmt_t f = { .a = a, .dt = a->dt, .edge = EDGE, .some = a->n > THRESHOLD, .sep = repr ? ", " : " ", .out = &v };
    int indent = 1, width = WIDTH;
    char t[2 * NUM + 90];
    if(repr) { vstr_add_str(&v, "array("); indent = 7; width--; }
    if(!a->n && a->nd) vstr_add_str(&v, "[]");
    else {
        if(a->dt == T_BOOL) { int all = 0; for(int i = 0; i < 1; i++) all = a->nd ? 5 : 0; f.width = all; if(a->nd && np_nonzero1((arr_t *)a)->n == a->n) f.width = 5; }
        else if(np_kind[a->dt] == K_I) each(&f, 0, a->p, see_int, NULL);
        else { decimals(&f, 0); if(a->dt == T_C128) decimals(&f, 1); }
        if(!a->nd) vstr_add_strn(&v, t, element(&f, a->p, t));
        else level(&f, 0, a->p, indent, width);
    }
    if(repr) {
        bool usual = (a->dt == T_BOOL || a->dt == T_I64 || a->dt == T_F64 || a->dt == T_C128) && a->n;
        int n = 0, last = 0;
        t[0] = 0;
        if((!a->n && (a->nd != 1)) || f.some) { n = sprintf(t, "shape=("); for(int i = 0; i < a->nd; i++) n += sprintf(t + n, i ? ", %d" : "%d", a->sh[i]); n += sprintf(t + n, a->nd == 1 ? ",)" : ")"); }
        if(!usual) n += sprintf(t + n, n ? ", dtype=%s" : "dtype=%s", mp_obj_str_get_str(mp_load_attr(MP_OBJ_FROM_PTR(&np_dtypes[0][a->dt]), MP_QSTR_name)));
        if(n) {
            for(int i = (int)v.len - 1; i >= 0 && v.buf[i] != '\n'; i--) last++;
            vstr_add_str(&v, last + n + 3 > WIDTH ? ",\n      " : ", ");
            vstr_add_strn(&v, t, n);
        }
        vstr_add_char(&v, ')');
    }
    mp_print_strn(print, v.buf, v.len, 0, 0, 0);
    vstr_clear(&v);
}
