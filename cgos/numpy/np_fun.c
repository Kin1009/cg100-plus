/* CG100+ (V210NUMPY): numpy's functions that make arrays, put them together, take them apart, sort and search (np.h) */
#include "np.h"

#define D(a) ((double *)(a)->p)
#define I(a) ((i64 *)(a)->p)
#define A0 np_array(a[0], -1)
#define INT(o, or_) (GIVEN(o) ? (int)np_i64(o) : (or_))

//--- made from nothing -----------------------------------------------------------------------------------

NPF(array, NPQ(array), 1, NPQ(object), NPQ(dtype), NPQ(copy), NPQ(ndmin))
{
    arr_t *r = np_array(a[0], DT(a[1]));
    if(IS_ARR(a[0]) && r == ARR(a[0]) && YES(a[2], true)) r = np_copy_as(r, -1);
    int d = INT(a[3], 0), sh[ND];
    if(d > ND) VALUE("arrays have at most %d dimensions here", ND);
    if(r->nd < d) { for(int i = 0; i < d; i++) sh[i] = i < d - r->nd ? 1 : r->sh[i - d + r->nd]; r = np_reshape(r, d, sh); }
    return OBJ(r);
}
NPF(asarray, NPQ(asarray), 1, NPQ(a), NPQ(dtype)) { return OBJ(np_array(a[0], DT(a[1]))); }
NPF(copy, NPQ(copy), 1, NPQ(a)) { return OBJ(np_copy_as(A0, -1)); }
static arr_t *full(mp_obj_t shape, int dt, mp_obj_t v)
{
    int sh[ND], nd = np_shape_arg(shape, sh);
    for(int i = 0; i < nd; i++) if(sh[i] < 0) VALUE("negative dimensions are not allowed");
    arr_t *r = np_new(dt, nd, sh);
    if(v == MP_OBJ_NULL) memset(r->p, 0, (size_t)r->n * np_size[dt]);
    else np_put(r, np_array(v, np_scalar_dt(v) < 0 ? -1 : dt));
    np_tick(r->n);
    return r;
}
#define ONE MP_OBJ_NEW_SMALL_INT(1)
#define OR(o, dt_) (GIVEN(o) ? np_dt_of(o) : (dt_))
NPF(zeros, NPQ(zeros), 1, NPQ(shape), NPQ(dtype)) { return OBJ(full(a[0], OR(a[1], T_F64), MP_OBJ_NULL)); }
NPF(ones, NPQ(ones), 1, NPQ(shape), NPQ(dtype)) { return OBJ(full(a[0], OR(a[1], T_F64), ONE)); }
NPF(full, NPQ(full), 2, NPQ(shape), NPQ(fill_value), NPQ(dtype)) { arr_t *v = np_array(a[1], -1); return OBJ(full(a[0], OR(a[2], v->dt), a[1])); }
NPF(eye, NPQ(eye), 1, NPQ(N), NPQ(M), NPQ(k), NPQ(dtype))
{
    int n = np_len(a[0]), m = GIVEN(a[1]) ? np_len(a[1]) : n, k = INT(a[2], 0);
    arr_t *r = np_new2(OR(a[3], T_F64), n, m);
    memset(r->p, 0, (size_t)r->n * np_size[r->dt]);
    for(int i = 0; i < n; i++) if(i + k >= 0 && i + k < m) np_set(r->dt, r->p + i * r->st[0] + (i + k) * r->st[1], ONE);
    return OBJ(r);
}
NPF(arange, NPQ(arange), 1, NPQ(start), NPQ(stop), NPQ(step), NPQ(dtype))
{
    if(!GIVEN(a[1])) { a[1] = a[0]; a[0] = MP_OBJ_NEW_SMALL_INT(0); }
    if(!GIVEN(a[2])) a[2] = ONE;
    int kind = 0;
    for(int i = 0; i < 3; i++) if(np_kind[np_array(a[i], -1)->dt] == K_F) kind = 1;
    int dt = OR(a[3], kind ? T_F64 : T_I64);
    double from = np_f64(a[0]), to = np_f64(a[1]), step = np_f64(a[2]), len = ceil((to - from) / step);
    if(step == 0) np_no(&mp_type_ZeroDivisionError, "division by zero");
    if(!(len < 1e9)) VALUE("Maximum allowed size exceeded");
    int n = len > 0 ? (int)len : 0;
    arr_t *r = np_new1(kind ? T_F64 : T_I64, n);
    if(kind) { double d = (from + step) - from; for(int i = 0; i < n; i++) D(r)[i] = from + i * d; }
    else { i64 f = np_i64(a[0]), s = np_i64(a[2]); for(int i = 0; i < n; i++) I(r)[i] = f + i * s; }
    np_tick(n);
    return OBJ(np_array(OBJ(r), dt));
}
static arr_t *spaced(double from, double to, int n, bool end)
{
    arr_t *r = np_new1(T_F64, n);
    int div = end ? n - 1 : n;
    double d = to - from, step = div > 0 ? d / div : NAN;
    for(int i = 0; i < n; i++) D(r)[i] = div > 0 && step == 0 ? i / (double)div * d + from : i * (div > 0 ? step : d) + from;
    if(end && n > 1) D(r)[n - 1] = to;
    np_tick(n);
    return r;
}
NPF(linspace, NPQ(linspace), 2, NPQ(start), NPQ(stop), NPQ(num), NPQ(endpoint), NPQ(retstep), NPQ(dtype))
{
    int n = GIVEN(a[2]) ? mp_obj_get_int(a[2]) : 50;
    if(n < 0) VALUE("Number of samples, %d, must be non-negative.", n);
    bool end = YES(a[3], true);
    double x = np_f64(a[0]), y = np_f64(a[1]);
    arr_t *r = spaced(x, y, n, end);
    if(GIVEN(a[5])) { int dt = np_dt_of(a[5]); r = np_copy_as(np_kind[dt] == K_I ? np_un(U_FLOOR, r) : r, dt); }
    return YES(a[4], false) ? np_tuple(2, OBJ(r), mp_obj_new_float((y - x) / (end ? n - 1 : n))) : OBJ(r);
}
NPF(logspace, NPQ(logspace), 2, NPQ(start), NPQ(stop), NPQ(num), NPQ(endpoint), NPQ(base))
{
    arr_t *r = spaced(np_f64(a[0]), np_f64(a[1]), GIVEN(a[2]) ? np_len(a[2]) : 50, YES(a[3], true));
    double b = GIVEN(a[4]) ? np_f64(a[4]) : 10;
    for(int i = 0; i < r->n; i++) D(r)[i] = pow(b, D(r)[i]);
    np_tick(r->n * 8);
    return OBJ(r);
}

//--- the shape ----------------------------------------------------------------------------------------------

NPF(reshape, NPQ(reshape), 2, NPQ(a), NPQ(shape)) { int sh[ND], nd = np_shape_arg(a[1], sh); return OBJ(np_reshape(A0, nd, sh)); }
/* a.reshape(2, 3) or a.reshape((2, 3)); a.transpose(1, 0) */
static mp_obj_t m_reshape(size_t n, mp_obj_t const *v)
{
    mp_obj_t a[2] = { v[0], n == 2 ? v[1] : mp_obj_new_tuple(n - 1, v + 1) };
    return npf_reshape(a);
}
MP_DEFINE_CONST_FUN_OBJ_VAR(np_m_reshape_obj, 2, m_reshape);
static arr_t *transposed(arr_t *x, mp_obj_t axes)
{
    arr_t *r = np_view(x);
    int p[ND], nd = x->nd, seen = 0;
    if(GIVEN(axes)) {
        if(np_shape_arg(axes, p) != nd) VALUE("axes don't match array");
        for(int i = 0; i < nd; i++) { if(p[i] < 0) p[i] += nd; if(p[i] < 0 || p[i] >= nd || seen >> p[i] & 1) VALUE("axes don't match array"); seen |= 1 << p[i]; }
    }
    else for(int i = 0; i < nd; i++) p[i] = nd - 1 - i;
    for(int i = 0; i < nd; i++) { r->sh[i] = x->sh[p[i]]; r->st[i] = x->st[p[i]]; }
    return r;
}
NPF(transpose, NPQ(transpose), 1, NPQ(a), NPQ(axes)) { return OBJ(transposed(A0, a[1])); }
static mp_obj_t m_transpose(size_t n, mp_obj_t const *v) { return OBJ(transposed(ARR(v[0]), n == 1 ? MP_OBJ_NULL : n == 2 && !mp_obj_is_int(v[1]) ? v[1] : mp_obj_new_tuple(n - 1, v + 1))); }
MP_DEFINE_CONST_FUN_OBJ_VAR(np_m_transpose_obj, 1, m_transpose);
NPF(flatten, NPQ(flatten), 1, NPQ(a)) { arr_t *x = np_copy_as(A0, -1); return OBJ(np_reshape(x, 1, (int[]){ x->n })); }
static arr_t *flipped(arr_t *x, int ax)
{
    arr_t *r = np_view(x);
    if(r->sh[ax]) r->p += (r->sh[ax] - 1) * r->st[ax];
    r->st[ax] = -r->st[ax];
    return r;
}
NPF(flip, NPQ(flip), 1, NPQ(m), NPQ(axis))
{
    arr_t *x = A0;
    if(GIVEN(a[1])) return OBJ(flipped(x, np_axis(a[1], x->nd)));
    for(int i = 0; i < x->nd; i++) x = flipped(x, i);
    return OBJ(x);
}
static arr_t *need2(arr_t *x) { if(x->nd < 2) VALUE("Input must be >= 2-d."); return x; }

//--- together and apart ------------------------------------------------------------------------------------------

static mp_obj_t *listed(mp_obj_t o, int *n)
{
    size_t m;
    mp_obj_t *v;
    if(IS_ARR(o)) {
        arr_t *x = ARR(o);
        if(!x->nd) TYPE("a list of arrays is needed");
        v = m_new(mp_obj_t, x->sh[0] + 1);
        for(int i = 0; i < x->sh[0]; i++) v[i] = OBJ(np_at(x, 0, i));
        *n = x->sh[0];
        return v;
    }
    if(np_scalar_dt(o) >= 0) TYPE("a list of arrays is needed: put them in [ ]");
    if(!mp_obj_is_type(o, &mp_type_list) && !mp_obj_is_type(o, &mp_type_tuple)) o = mp_call_function_1(MP_OBJ_FROM_PTR(&mp_type_list), o);
    mp_obj_get_array(o, &m, &v);
    mp_obj_t *c = m_new(mp_obj_t, m + 1);
    for(size_t i = 0; i < m; i++) c[i] = OBJ(np_array(v[i], -1));
    *n = (int)m;
    return c;
}
static arr_t *join(mp_obj_t *v, int n, int ax)
{
    if(!n) VALUE("need at least one array to concatenate");
    arr_t *f = ARR(v[0]);
    if(!f->nd) VALUE("zero-dimensional arrays cannot be concatenated");
    if(ax < 0) ax += f->nd;
    if(ax < 0 || ax >= f->nd) VALUE("axis %d is out of bounds for array of dimension %d", ax, f->nd);
    int sh[ND], dt = f->dt;
    memcpy(sh, f->sh, sizeof sh);
    for(int i = 1; i < n; i++) {
        arr_t *x = ARR(v[i]);
        if(x->nd != f->nd) VALUE("all the input arrays must have same number of dimensions, but the array at index 0 has %d dimension(s) and the array at index %d has %d dimension(s)", f->nd, i, x->nd);
        for(int d = 0; d < f->nd; d++) if(d != ax && x->sh[d] != sh[d])
            VALUE("all the input array dimensions except for the concatenation axis must match exactly, but along dimension %d, the array at index 0 has size %d and the array at index %d has size %d", d, sh[d], i, x->sh[d]);
        sh[ax] += x->sh[ax];
        dt = np_promote(dt, x->dt);
    }
    arr_t *r = np_new(dt, f->nd, sh), *part = np_view(r);
    for(int i = 0; i < n; i++) {
        arr_t *x = ARR(v[i]);
        part->sh[ax] = x->sh[ax];
        part->n = x->n;
        if(x->n) np_put(part, x);
        part->p += x->sh[ax] * r->st[ax];
    }
    return r;
}
NPF(concatenate, NPQ(concatenate), 1, NPQ(arrays), NPQ(axis))
{
    int n;
    mp_obj_t *v = listed(a[0], &n);
    if(a[1] == mp_const_none) for(int i = 0; i < n; i++) v[i] = OBJ(np_reshape(ARR(v[i]), 1, (int[]){ ARR(v[i])->n }));
    return OBJ(join(v, n, INT(a[1], 0)));
}
/* v: a without the lines from i on, n of them, as a view */
static arr_t *lines_of(arr_t *x, int ax, int i, int n) { arr_t *v = np_view(x); v->p += i * x->st[ax]; v->sh[ax] = n; v->n = 1; for(int d = 0; d < v->nd; d++) v->n *= v->sh[d]; return v; }
static arr_t *flat_or(arr_t *x, mp_obj_t axis, int *ax)
{
    if(!GIVEN(axis)) { *ax = 0; return np_reshape(x, 1, (int[]){ x->n }); }
    *ax = np_axis(axis, x->nd);
    return x;
}
NPF(roll, NPQ(roll), 2, NPQ(a), NPQ(shift), NPQ(axis))
{
    int ax;
    arr_t *y = A0, *x = flat_or(y, a[2], &ax), *r = np_like(x, x->dt);
    int n = x->sh[ax], s = n ? mp_obj_get_int(a[1]) % n : 0;
    if(s < 0) s += n;
    if(n - s) np_put(lines_of(r, ax, s, n - s), lines_of(x, ax, 0, n - s));
    if(s) np_put(lines_of(r, ax, 0, s), lines_of(x, ax, n - s, s));
    return OBJ(np_reshape(r, y->nd, y->sh));
}
static arr_t *diagonal(arr_t *x, int k)
{
    if(need2(x)->nd > 2) VALUE("diagonal: two dimensions only");
    arr_t *v = np_view(x);
    int r = k < 0 ? -k : 0, c = k > 0 ? k : 0, n = x->sh[0] - r < x->sh[1] - c ? x->sh[0] - r : x->sh[1] - c;
    v->nd = 1;
    v->n = v->sh[0] = n > 0 ? n : 0;
    if(n > 0) v->p += r * x->st[0] + c * x->st[1];
    v->st[0] = x->st[0] + x->st[1];
    return v;
}
NPF(diag, NPQ(diag), 1, NPQ(v), NPQ(k))
{
    arr_t *x = A0;
    int k = INT(a[1], 0);
    if(x->nd != 1) return OBJ(np_copy_as(diagonal(x, k), -1));
    int n = x->n + abs(k);
    arr_t *r = np_new2(x->dt, n, n);
    memset(r->p, 0, (size_t)r->n * np_size[r->dt]);
    np_put(diagonal(r, k), x);
    return OBJ(r);
}
NPF(trace, NPQ(trace), 1, NPQ(a), NPQ(offset)) { NPX(sum); mp_obj_t q[4] = { OBJ(diagonal(A0, INT(a[1], 0))) }; return npo_sum.fn(q); }

//--- choosing and searching -----------------------------------------------------------------------------------------

static mp_obj_t nonzero(arr_t *x)
{
    mp_obj_t o[ND];
    arr_t *at = np_nonzero1(x);
    if(!x->nd) VALUE("Calling nonzero on 0d arrays is not allowed.");
    for(int d = 0, after = x->n; d < x->nd; d++) {
        after = x->sh[d] ? after / x->sh[d] : 0;
        arr_t *r = np_new1(T_I64, at->n);
        for(int i = 0; i < at->n; i++) I(r)[i] = I(at)[i] / after % x->sh[d];
        o[d] = OBJ(r);
    }
    return mp_obj_new_tuple(x->nd, o);
}
NPF(nonzero, NPQ(nonzero), 1, NPQ(a)) { return nonzero(A0); }
static arr_t *where(arr_t *c, mp_obj_t x, mp_obj_t y)
{
    arr_t *u = np_array(x, -1), *v = np_array(y, -1), t;
    int su = np_scalar_dt(x), sv = np_scalar_dt(y), dt = np_promote(u->dt, v->dt), sh[ND];
    if(su >= 0 && sv < 0 && np_kind[su] <= np_kind[v->dt] && v->dt != T_BOOL) dt = v->dt;
    if(sv >= 0 && su < 0 && np_kind[sv] <= np_kind[u->dt] && u->dt != T_BOOL) dt = u->dt;
    t.nd = np_shapes(u, v, t.sh);
    int nd = np_shapes(c, &t, sh);
    arr_t *r = np_copy_as(np_stretch(v, nd, sh), dt);
    u = np_flat(np_stretch(u, nd, sh), dt);
    c = np_flat(np_stretch(np_array(OBJ(c), T_BOOL), nd, sh), T_BOOL);
    int size = np_size[dt];
    for(int i = 0; i < r->n; i++) if(c->p[i]) memcpy(r->p + (long)i * size, u->p + (long)i * size, size);
    np_tick(r->n);
    return r;
}
NPF(where, NPQ(where), 1, NPQ(condition), NPQ(x), NPQ(y))
{
    if(a[1] == MP_OBJ_NULL && a[2] == MP_OBJ_NULL) return nonzero(A0);
    if(a[1] == MP_OBJ_NULL || a[2] == MP_OBJ_NULL) VALUE("either both or neither of x and y should be given");
    return OBJ(where(A0, a[1], a[2]));
}
NPF(clip, NPQ(clip), 1, NPQ(a), NPQ(a_min), NPQ(a_max), NPQ(min), NPQ(max))
{
    mp_obj_t lo = GIVEN(a[1]) ? a[1] : a[3], hi = GIVEN(a[2]) ? a[2] : a[4], r = OBJ(np_copy_as(A0, -1));
    if(GIVEN(lo)) r = np_binary(B_MAX, r, lo);
    if(GIVEN(hi)) r = np_binary(B_MIN, r, hi);
    return r;
}
NPF(round, NPQ(round), 1, NPQ(a), NPQ(decimals))
{
    int d = INT(a[1], 0);
    arr_t *x = A0;
    if(np_kind[x->dt] == K_I && d >= 0) return np_ret(np_copy_as(x, x->dt));
    if(!d) return np_unary(U_RINT, OBJ(x));
    mp_obj_t p = mp_obj_new_float(pow(10, abs(d)));
    int over = d > 0 ? B_MUL : B_DIV, back = d > 0 ? B_DIV : B_MUL;
    if(np_kind[x->dt] == K_I) return np_ret(np_copy_as(np_array(np_binary(back, np_unary(U_RINT, np_binary(over, OBJ(x), p)), p), -1), x->dt));
    return np_binary(back, np_unary(U_RINT, np_binary(over, OBJ(x), p)), p);
}

/* the first place v may go to, in s (n of kind k, sorted): right: the last one */
static bool less(int k, char const *a, char const *b)
{
    if(k == K_I) return *(i64 *)a < *(i64 *)b;
    double x = *(double *)a, y = *(double *)b;
    return x < y || (isnan(y) && !isnan(x));
}
static int place(int k, char const *s, int n, char const *v, bool right)
{
    int lo = 0, hi = n;
    while(lo < hi) { int m = (lo + hi) / 2; if(right ? !less(k, v, s + m * 8) : less(k, s + m * 8, v)) lo = m + 1; else hi = m; }
    return lo;
}

//--- data ------------------------------------------------------------------------------------------------------------------

NPF(interp, NPQ(interp), 3, NPQ(x), NPQ(xp), NPQ(fp), NPQ(left), NPQ(right))
{
    arr_t *x = np_array(a[0], -1), *u = np_flat(np_array(a[1], -1), T_F64), *v = np_flat(np_array(a[2], -1), T_F64), *f = np_flat(x, T_F64), *r = np_like(x, T_F64);
    int n = u->n;
    if(!n) VALUE("array of sample points is empty");
    if(v->n != n) VALUE("fp and xp are not of the same length.");
    for(int i = 0; i < f->n; i++) {
        double t = D(f)[i];
        int k = place(K_F, u->p, n, (char *)&t, true) - 1;
        D(r)[i] = isnan(t) ? t : k < 0 ? (GIVEN(a[3]) ? np_f64(a[3]) : D(v)[0]) : t > D(u)[n - 1] ? (GIVEN(a[4]) ? np_f64(a[4]) : D(v)[n - 1])
            : k >= n - 1 || t == D(u)[k] ? D(v)[k] : (D(v)[k + 1] - D(v)[k]) / (D(u)[k + 1] - D(u)[k]) * (t - D(u)[k]) + D(v)[k];
    }
    np_tick(f->n * 16);
    return np_ret(r);
}
typedef struct { double dx; double const *x; } step_t;
static void trap_line(void *in, int n, void *out, void *ctx)
{
    step_t *s = ctx;
    double const *y = in;
    double *t = m_new(double, n + 1);
    for(int i = 0; i + 1 < n; i++) t[i] = (s->x ? s->x[i + 1] - s->x[i] : s->dx) * (y[i + 1] + y[i]) / 2.0;
    *(double *)out = np_sum(t, n > 0 ? n - 1 : 0);
    m_del(double, t, n + 1);
}
static mp_obj_t trap(mp_obj_t *a)
{
    arr_t *y = A0, *x = GIVEN(a[1]) ? np_flat(np_array(a[1], -1), T_F64) : NULL;
    step_t s = { GIVEN(a[2]) ? np_f64(a[2]) : 1, x ? D(x) : NULL };
    mp_obj_t ax = GIVEN(a[3]) ? a[3] : MP_OBJ_NEW_SMALL_INT(-1);
    if(!y->nd) VALUE("trapezoid: a list of heights is needed");
    if(x && x->n != y->sh[np_axis(ax, y->nd)]) VALUE("operands could not be broadcast together with shapes (%d,) (%d,) ", x->n - 1, y->sh[np_axis(ax, y->nd)] - 1);
    return np_ret(np_lines(y, ax, false, K_F, T_F64, -1, trap_line, &s));
}
NPF(trapezoid, NPQ(trapezoid), 1, NPQ(y), NPQ(x), NPQ(dx), NPQ(axis)) { return trap(a); }
NPF(trapz, NPQ(trapz), 1, NPQ(y), NPQ(x), NPQ(dx), NPQ(axis)) { return trap(a); }

//--- a function on every element ------------------------------------------------------------------------------------------------


//--- the array's own ---------------------------------------------------------------------------------------------------------------

NPF(astype, NPQ(astype), 2, NPQ(a), NPQ(dtype)) { return OBJ(np_copy_as(ARR(a[0]), np_dt_of(a[1]))); }
NPF(tolist, NPQ(tolist), 1, NPQ(a)) { return np_list(ARR(a[0])); }
NPF(item, NPQ(item), 1, NPQ(a), NPQ(i))
{
    arr_t *x = ARR(a[0]);
    if(!GIVEN(a[1])) { if(x->n != 1) VALUE("can only convert an array of size 1 to a Python scalar"); return np_get(x->dt, x->p); }
    return np_subscr(OBJ(np_reshape(x, 1, (int[]){ x->n })), a[1], MP_OBJ_SENTINEL);
}
NPF(shape, NPQ(shape), 1, NPQ(a)) { return mp_load_attr(OBJ(A0), MP_QSTR_shape); }
NPF(size, NPQ(size), 1, NPQ(a), NPQ(axis)) { arr_t *x = A0; return MP_OBJ_NEW_SMALL_INT(GIVEN(a[1]) ? x->sh[np_axis(a[1], x->nd)] : x->n); }

/* (the calculator has the high byte first, a PC the low one: here as on a PC) */
NPF(tobytes, NPQ(tobytes), 1, NPQ(a))
{
    arr_t *x = np_flat(np_array(a[0], -1), -1);
    int size = np_size[x->dt], one = x->dt == T_C128 ? 8 : size;
    vstr_t v;
    vstr_init_len(&v, (size_t)x->n * size);
    for(int i = 0; i < x->n * size; i++) v.buf[i] = x->p[MP_ENDIANNESS_LITTLE ? i : i / one * one + one - 1 - i % one];
    return mp_obj_new_bytes_from_vstr(&v);
}
