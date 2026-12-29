/* CG100+ (V210NUMPY): numpy.linalg, products of matrices, and the polynomials (np.h) */
#include "np.h"

MP_DEFINE_CONST_OBJ_TYPE(np_linerr_type, MP_QSTR_LinAlgError, MP_TYPE_FLAG_NONE, make_new, mp_obj_exception_make_new, print, mp_obj_exception_print, attr, mp_obj_exception_attr, parent, &mp_type_ValueError);
#define LINERR(s) np_no(&np_linerr_type, s)

/* two dimensions, one block, type dt */
static arr_t *matrix(mp_obj_t o, int dt, bool square)
{
    arr_t *a = np_array(o, -1);
    char t[48];
    if(a->nd != 2) np_no(&np_linerr_type, "%d-dimensional array given. Array must be two-dimensional", a->nd);
    if(square && a->sh[0] != a->sh[1]) LINERR("Last 2 dimensions of the array must be square");
    (void)t;
    return np_flat(a, dt);
}
static arr_t *own_matrix(mp_obj_t o, int dt, bool square) { arr_t *a = matrix(o, dt, square); return IS_ARR(o) && a->own == ARR(o)->own ? np_copy_as(a, -1) : a; }
#define D(a) ((double *)(a)->p)
#define C(a) ((cpx *)(a)->p)
static bool complex_(mp_obj_t *o) { arr_t *a = np_array(*o, -1); *o = OBJ(a); return a->dt == T_C128; }

//--- products ------------------------------------------------------------------------------------------

mp_obj_t np_matmul(mp_obj_t l, mp_obj_t r)
{
    arr_t *a = np_array(l, -1), *b = np_array(r, -1);
    if(!a->nd || !b->nd) return np_binary(B_MUL, l, r);
    int dt = np_promote(a->dt, b->dt), k = np_kind[dt], na = a->nd, nb = b->nd;
    if(na > 2 || nb > 2) VALUE("matmul: arrays of one or two dimensions only");
    int r0 = na == 1 ? 1 : a->sh[0], n = a->sh[na - 1], c0 = nb == 1 ? 1 : b->sh[1];
    if(n != b->sh[0]) {
        char s[48], t[48];
        np_shape_text(s, na, a->sh);
        np_shape_text(t, nb, b->sh);
        VALUE("shapes %s and %s not aligned: %d (dim %d) != %d (dim 0)", s, t, n, na - 1, b->sh[0]);
    }
    int work = k == K_I ? T_I64 : k == K_F ? T_F64 : T_C128;
    a = np_flat(a, work);
    b = np_flat(b, work);
    arr_t *o = np_new2(work, r0, c0);
    /* row by row of b, so that both are gone through in order */
    #define MUL(T, SUM) for(int i = 0; i < r0; i++) { T *q = (T *)o->p + i * c0; memset((void *)q, 0, c0 * sizeof *q); \
        for(int m = 0; m < n; m++) { T x = ((T *)a->p)[i * n + m]; T const *y = (T const *)b->p + m * c0; for(int j = 0; j < c0; j++) { SUM } np_tick(c0 * 4); } }
    if(k == K_I) { MUL(i64, q[j] += x * y[j];) }
    else if(k == K_F) { MUL(double, q[j] += x * y[j];) }
    else { MUL(cpx, q[j].re += x.re * y[j].re - x.im * y[j].im; q[j].im += x.re * y[j].im + x.im * y[j].re;) }
    if(dt == T_BOOL) o = np_copy_as(o, T_BOOL);
    else if(dt != work) o = np_copy_as(o, dt);
    int sh[2], nd = 0;
    if(na == 2) sh[nd++] = r0;
    if(nb == 2) sh[nd++] = c0;
    return np_ret(np_reshape(o, nd, sh));
}
NPF(dot, NPQ(dot), 2, NPQ(a), NPQ(b)) { return np_matmul(a[0], a[1]); }
NPF(matmul, NPQ(matmul), 2, NPQ(a), NPQ(b)) { return np_matmul(a[0], a[1]); }
NPF(cross, NPQ(cross), 2, NPQ(a), NPQ(b))
{
    arr_t *x = np_array(a[0], -1), *y = np_array(a[1], -1);
    if(!x->nd || !y->nd || (x->sh[x->nd - 1] | 1) != 3 || (y->sh[y->nd - 1] | 1) != 3) VALUE("incompatible dimensions for cross product (dimension must be 2 or 3)");
    int dx = x->sh[x->nd - 1], dy = y->sh[y->nd - 1];
    arr_t *u[3], *v[3], *zero = np_copy_as(np_array(MP_OBJ_NEW_SMALL_INT(0), -1), T_I64), *o[3];
    for(int i = 0; i < 3; i++) { u[i] = i < dx ? np_at(x, x->nd - 1, i) : zero; v[i] = i < dy ? np_at(y, y->nd - 1, i) : zero; }
    #define PART(i, j) np_bin(B_SUB, np_bin(B_MUL, u[i], v[j]), np_bin(B_MUL, u[j], v[i]))
    o[2] = PART(0, 1);
    if(dx == 2 && dy == 2) return np_ret(o[2]);
    o[0] = PART(1, 2);
    o[1] = PART(2, 0);
    int sh[ND];
    memcpy(sh, o[0]->sh, sizeof sh);
    sh[o[0]->nd] = 3;
    arr_t *r = np_new(o[0]->dt, o[0]->nd + 1, sh);
    for(int i = 0; i < 3; i++) { arr_t *at = np_at(r, r->nd - 1, i); np_put(at, o[i]); }
    return OBJ(r);
}

//--- systems of equations ----------------------------------------------------------------------------------

bool np_lu(double *a, int n, int *perm, int *sign)
{
    *sign = 1;
    for(int i = 0; i < n; i++) {
        int p = i;
        for(int r = i + 1; r < n; r++) if(fabs(a[r * n + i]) > fabs(a[p * n + i])) p = r;
        perm[i] = p;
        if(a[p * n + i] == 0) return false;
        if(p != i) { *sign = -*sign; for(int c = 0; c < n; c++) { double t = a[i * n + c]; a[i * n + c] = a[p * n + c]; a[p * n + c] = t; } }
        double over = a[i * n + i];
        for(int r = i + 1; r < n; r++) {
            double f = a[r * n + i];
            if(f == 0) continue;
            f = a[r * n + i] = f / over;
            double *x = a + r * n, *y = a + i * n;
            for(int c = i + 1; c < n; c++) x[c] -= f * y[c];
        }
        np_tick((n - i) * (n - i));
    }
    return true;
}
/* b: m columns, the answer in its place */
void np_lu_solve(double const *lu, int n, int const *perm, double *b, int m)
{
    for(int i = 0; i < n; i++) if(perm[i] != i) for(int c = 0; c < m; c++) { double t = b[i * m + c]; b[i * m + c] = b[perm[i] * m + c]; b[perm[i] * m + c] = t; }
    for(int i = 1; i < n; i++) {
        for(int j = 0; j < i; j++) { double f = lu[i * n + j]; if(f != 0) for(int c = 0; c < m; c++) b[i * m + c] -= f * b[j * m + c]; }
        np_tick(i * m);
    }
    for(int i = n - 1; i >= 0; i--) {
        for(int j = i + 1; j < n; j++) { double f = lu[i * n + j]; if(f != 0) for(int c = 0; c < m; c++) b[i * m + c] -= f * b[j * m + c]; }
        for(int c = 0; c < m; c++) b[i * m + c] /= lu[i * n + i];
        np_tick((n - i) * m);
    }
}
/* a complex system of n is a real one of 2 n: [[re, -im], [im, re]] */
static arr_t *twice(arr_t *a)
{
    int n = a->sh[0], m = a->sh[1];
    arr_t *r = np_new2(T_F64, 2 * n, 2 * m);
    for(int i = 0; i < n; i++) for(int j = 0; j < m; j++) {
        cpx c = C(a)[i * m + j];
        D(r)[i * 2 * m + j] = D(r)[(i + n) * 2 * m + j + m] = c.re;
        D(r)[i * 2 * m + j + m] = -c.im;
        D(r)[(i + n) * 2 * m + j] = c.im;
    }
    return r;
}
static arr_t *once(arr_t *r)
{
    int n = r->sh[0] / 2, m = r->sh[1] / 2;
    arr_t *a = np_new2(T_C128, n, m);
    for(int i = 0; i < n; i++) for(int j = 0; j < m; j++) C(a)[i * m + j] = (cpx){ D(r)[i * 2 * m + j], D(r)[(i + n) * 2 * m + j] };
    return a;
}
static void solve(arr_t *a, arr_t *b)       /* both are lost; the answer in b */
{
    int n = a->sh[0], sign, *perm = m_new(int, n + 1);
    if(!np_lu(D(a), n, perm, &sign)) LINERR("Singular matrix");
    np_lu_solve(D(a), n, perm, D(b), b->sh[1]);
}
NPF(solve, NPQ(solve), 2, NPQ(a), NPQ(b))
{
    bool cx = complex_(&a[0]) | complex_(&a[1]);
    int dt = cx ? T_C128 : T_F64;
    arr_t *m = own_matrix(a[0], dt, true), *b = ARR(a[1]);
    bool vec = b->nd == 1;
    if(!b->nd || b->nd > 2 || b->sh[0] != m->sh[0]) VALUE("solve: Input operand 1 has a mismatch in its core dimension 0 (size %d is different from %d)", b->nd ? b->sh[0] : 0, m->sh[0]);
    b = np_copy_as(np_reshape(b, 2, (int[]){ b->sh[0], vec ? 1 : b->sh[1] }), dt);
    if(cx) { b = twice(b); solve(twice(m), b); b = once(b); }
    else solve(m, b);
    return OBJ(vec ? np_reshape(b, 1, (int[]){ b->n }) : b);
}
static arr_t *identity(int n)
{
    arr_t *a = np_new2(T_F64, n, n);
    memset(a->p, 0, (size_t)n * n * 8);
    for(int i = 0; i < n; i++) D(a)[i * n + i] = 1;
    return a;
}
static arr_t *inverse(mp_obj_t o)
{
    bool cx = complex_(&o);
    arr_t *m = own_matrix(o, cx ? T_C128 : T_F64, true), *b = identity(m->sh[0] * (cx ? 2 : 1));
    solve(cx ? twice(m) : m, b);
    return cx ? once(b) : b;
}
NPF(inv, NPQ(inv), 1, NPQ(a)) { return OBJ(inverse(a[0])); }
NPF(det, NPQ(det), 1, NPQ(a))
{
    if(!complex_(&a[0])) {
        arr_t *m = own_matrix(a[0], T_F64, true);
        int n = m->sh[0], sign, *perm = m_new(int, n + 1);
        bool ok = np_lu(D(m), n, perm, &sign);
        double d = ok ? sign : 0;
        for(int i = 0; ok && i < n; i++) d *= D(m)[i * n + i];
        return mp_obj_new_float(d);
    }
    /* complex: the product of its characteristic roots would do; plain elimination is shorter */
    arr_t *m = own_matrix(a[0], T_C128, true);
    int n = m->sh[0];
    cpx *v = C(m), d = { 1, 0 };
    #define TIMES(x, y) ((cpx){ (x).re * (y).re - (x).im * (y).im, (x).re * (y).im + (x).im * (y).re })
    for(int i = 0; i < n; i++) {
        int p = i;
        for(int r = i + 1; r < n; r++) if(hypot(v[r * n + i].re, v[r * n + i].im) > hypot(v[p * n + i].re, v[p * n + i].im)) p = r;
        cpx x = v[p * n + i];
        double q = x.re * x.re + x.im * x.im;
        if(q == 0) return mp_obj_new_complex(0, 0);
        if(p != i) { d.re = -d.re; d.im = -d.im; for(int c = 0; c < n; c++) { cpx t = v[i * n + c]; v[i * n + c] = v[p * n + c]; v[p * n + c] = t; } }
        d = TIMES(d, x);
        cpx inv = { x.re / q, -x.im / q };
        for(int r = i + 1; r < n; r++) {
            cpx f = TIMES(v[r * n + i], inv);
            for(int c = i; c < n; c++) { cpx t = TIMES(f, v[i * n + c]); v[r * n + c].re -= t.re; v[r * n + c].im -= t.im; }
        }
        np_tick((n - i) * (n - i) * 4);
    }
    return mp_obj_new_complex(d.re, d.im);
}

//--- least squares, the length ------------------------------------------------------------------------------

/* Householder, as LAPACK does it: a (m by n) becomes R, with each reflection's vector under it; tau its factor */
static void householder(double *a, int m, int n, double *tau)
{
    for(int i = 0; i < n && i < m; i++) {
        double s = 0, x = a[i * n + i];
        for(int r = i + 1; r < m; r++) s = hypot(s, a[r * n + i]);
        if(s == 0) { tau[i] = 0; continue; }
        double b = -copysign(hypot(x, s), x);
        tau[i] = (b - x) / b;
        for(int r = i + 1; r < m; r++) a[r * n + i] /= x - b;
        a[i * n + i] = b;
        for(int c = i + 1; c < n; c++) {
            double t = a[i * n + c];
            for(int r = i + 1; r < m; r++) t += a[r * n + i] * a[r * n + c];
            t *= tau[i];
            a[i * n + c] -= t;
            for(int r = i + 1; r < m; r++) a[r * n + c] -= t * a[r * n + i];
        }
        np_tick((m - i) * (n - i) * 2);
    }
}
/* the reflections on b (m by k), the last first: Q b; or the first first: Q' b */
static void reflect(double const *a, int m, int n, double const *tau, double *b, int k, bool back)
{
    int q = n < m ? n : m;
    for(int z = 0; z < q; z++) {
        int i = back ? q - 1 - z : z;
        if(tau[i] == 0) continue;
        for(int c = 0; c < k; c++) {
            double t = b[i * k + c];
            for(int r = i + 1; r < m; r++) t += a[r * n + i] * b[r * k + c];
            t *= tau[i];
            b[i * k + c] -= t;
            for(int r = i + 1; r < m; r++) b[r * k + c] -= t * a[r * n + i];
        }
        np_tick((m - i) * k * 2);
    }
}

static void norm_line(void *in, int n, void *out, void *ctx)
{
    double const *a = in, p = *(double *)ctx;
    double s = 0;
    if(p == 2) for(int i = 0; i < n; i++) s = s + a[i] * a[i];
    else if(isinf(p)) for(int i = 0; i < n; i++) { double x = fabs(a[i]); if(!i || (p > 0 ? x > s : x < s)) s = x; }
    else for(int i = 0; i < n; i++) s += p == 0 ? a[i] != 0 : p == 1 ? fabs(a[i]) : pow(fabs(a[i]), p);
    *(double *)out = p == 2 ? sqrt(s) : isinf(p) || p == 0 ? s : pow(s, 1 / p);
}
NPF(norm, NPQ(norm), 1, NPQ(x), NPQ(ord), NPQ(axis), NPQ(keepdims))
{
    arr_t *m = np_array(a[0], -1);
    double p = 2;
    if(m->dt == T_C128) m = np_un(U_ABS, m);
    bool fro = !GIVEN(a[1]) || mp_obj_is_str(a[1]);
    if(!fro) p = np_f64(a[1]);
    if(!fro && m->nd == 2 && !GIVEN(a[2])) {        /* a matrix's: the largest sum of a column, of a row */
        if(p == 2) VALUE("norm(matrix, 2) is not available: without the 2 it is the root of the sum of the squares");
        if(p != 1 && !(isinf(p) && p > 0)) VALUE("Invalid norm order for matrices.");
        double one = 1, inf = INFINITY;
        return np_ret(np_lines(np_lines(m, MP_OBJ_NEW_SMALL_INT(p == 1 ? 0 : 1), false, K_F, T_F64, -1, norm_line, &one), mp_const_none, false, K_F, T_F64, -1, norm_line, &inf));
    }
    return np_ret(np_lines(m, a[2], YES(a[3], false), K_F, T_F64, -1, norm_line, &p));
}

//--- polynomials: the highest power first --------------------------------------------------------------------------

static arr_t *coefs(mp_obj_t o)
{
    arr_t *p = np_array(o, -1);
    if(p->nd > 1) VALUE("a polynomial is one row of numbers");
    if(!p->nd) p = np_reshape(p, 1, (int[]){ 1 });
    return p;
}
static arr_t *value_at(arr_t *p, mp_obj_t x)
{
    arr_t *y = np_new(p->dt == T_BOOL ? T_I64 : p->dt, 0, NULL), *at = np_array(x, -1);
    memset(y->p, 0, np_size[y->dt]);
    y = np_bin(B_MUL, y, at);
    for(int i = 0; i < p->n; i++) y = np_bin(B_ADD, np_bin(B_MUL, y, at), np_at(p, 0, i));
    return y;
}

NPF(polyval, NPQ(polyval), 2, NPQ(p), NPQ(x)) { return np_ret(value_at(coefs(a[0]), a[1])); }
NPF(polyfit, NPQ(polyfit), 3, NPQ(x), NPQ(y), NPQ(deg), NPQ(rcond), NPQ(full), NPQ(w))
{
    arr_t *x = np_flat(np_array(a[0], -1), T_F64), *y = np_copy_as(np_array(a[1], -1), T_F64), *w = GIVEN(a[5]) ? np_flat(np_array(a[5], -1), T_F64) : NULL;
    int n = mp_obj_get_int(a[2]) + 1, m = x->n;
    if(n < 1) VALUE("expected deg >= 0");
    if(x->nd != 1) TYPE("expected 1D vector for x");
    if(!m) TYPE("expected non-empty vector for x");
    if(y->nd != 1) TYPE("expected 1D array for y");
    if(y->n != m || (w && w->n != m)) TYPE("expected x and y to have same length");
    if(m < n) VALUE("polyfit: %d points are too few for degree %d", m, n - 1);
    /* the powers of x, each column scaled to length 1; then least squares by Householder */
    double *v = m_new(double, m * n + 1), *scale = m_new(double, n + 1), *tau = m_new(double, n + 1);
    for(int j = n - 1; j >= 0; j--) {
        double s = 0;
        for(int i = 0; i < m; i++) { double e = v[i * n + j] = j == n - 1 ? (w ? D(w)[i] : 1) : v[i * n + j + 1] * D(x)[i]; s += e * e; }
        scale[j] = sqrt(s);
        np_tick(m * 2);
    }
    for(int j = 0; j < n; j++) for(int i = 0; i < m; i++) v[i * n + j] /= scale[j] == 0 ? 1 : scale[j];
    if(w) for(int i = 0; i < m; i++) D(y)[i] *= D(w)[i];
    householder(v, m, n, tau);
    reflect(v, m, n, tau, D(y), 1, false);
    arr_t *o = np_new1(T_F64, n);
    for(int i = n - 1; i >= 0; i--) {
        double s = D(y)[i], d = v[i * n + i];
        for(int j = i + 1; j < n; j++) s -= v[i * n + j] * D(o)[j];
        if(fabs(d) < 1e-14) VALUE("polyfit: too few different x values for degree %d", n - 1);
        D(o)[i] = s / d;
    }
    for(int i = 0; i < n; i++) D(o)[i] /= scale[i];
    return OBJ(o);
}

