/* CG100+ (V210NUMPY): the array (np.h): its types, making one, going over it, indexing */
#include "np.h"
#include <stdarg.h>

uint8_t const np_size[T_N] = { 1, 1, 1, 2, 2, 4, 4, 8, 4, 8, 16 };
uint8_t const np_kind[T_N] = { K_I, K_I, K_I, K_I, K_I, K_I, K_I, K_I, K_F, K_F, K_C };
#define DTS(c) { { { &np_dtype_type }, 0, c }, { { &np_dtype_type }, 1, c }, { { &np_dtype_type }, 2, c }, { { &np_dtype_type }, 3, c }, { { &np_dtype_type }, 4, c }, \
    { { &np_dtype_type }, 5, c }, { { &np_dtype_type }, 6, c }, { { &np_dtype_type }, 7, c }, { { &np_dtype_type }, 8, c }, { { &np_dtype_type }, 9, c }, { { &np_dtype_type }, 10, c } }
dtype_t const np_dtypes[2][T_N] = { DTS(0), DTS(1) };

void np_no(mp_obj_type_t const *type, char const *fmt, ...)
{
    char t[260];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(t, sizeof t, fmt, ap);
    va_end(ap);
    nlr_raise(mp_obj_new_exception_arg1(type, mp_obj_new_str(t, strlen(t))));
}
mp_obj_t np_tuple(int n, ...)
{
    mp_obj_t o[4];
    va_list ap;
    va_start(ap, n);
    for(int i = 0; i < n; i++) o[i] = va_arg(ap, mp_obj_t);
    va_end(ap);
    return mp_obj_new_tuple(n, o);
}
void np_tick(int n) { mpy129_work(1 + (n >> 3)); }

//--- numbers in and out ------------------------------------------------------------------------

static i64 d2i(double d) { return d >= -9223372036854775808.0 && d < 9223372036854775808.0 ? (i64)d : (i64)((unsigned long long)1 << 63); }

#define EACH_INT(X) case T_BOOL: X(uint8_t) case T_I8: X(int8_t) case T_U8: X(uint8_t) case T_I16: X(int16_t) case T_U16: X(uint16_t) \
    case T_I32: X(int32_t) case T_U32: X(uint32_t) case T_I64: X(i64)
void np_load(int dt, char const *p, int st, int n, int k, void *out)
{
    if(k == K_C) {
        cpx *o = out;
        if(dt == T_C128) { for(; n > 0; n--, p += st) *o++ = *(cpx const *)p; return; }
        #define X(T) for(; n > 0; n--, p += st) *o++ = (cpx){ (double)*(T const *)p, 0 }; return;
        switch(dt) { EACH_INT(X) case T_F32: X(float) case T_F64: X(double) }
        #undef X
    }
    if(k == K_F) {
        double *o = out;
        #define X(T) for(; n > 0; n--, p += st) *o++ = (double)*(T const *)p; return;
        switch(dt) { EACH_INT(X) case T_F32: X(float) case T_F64: case T_C128: X(double) }
        #undef X
    }
    i64 *o = out;
    #define X(T) for(; n > 0; n--, p += st) *o++ = (i64)*(T const *)p; return;
    switch(dt) {
        EACH_INT(X)
        case T_F32: for(; n > 0; n--, p += st) *o++ = d2i(*(float const *)p); return;
        case T_F64: case T_C128: for(; n > 0; n--, p += st) *o++ = d2i(*(double const *)p); return;
    }
    #undef X
}
void np_store(int dt, char *p, int st, int n, int k, void const *in)
{
    if(dt == T_BOOL) {
        if(k == K_I) { i64 const *i = in; for(; n > 0; n--, p += st) *p = *i++ != 0; }
        else if(k == K_F) { double const *i = in; for(; n > 0; n--, p += st) *p = *i++ != 0; }
        else { cpx const *i = in; for(; n > 0; n--, p += st, i++) *p = i->re != 0 || i->im != 0; }
        return;
    }
    if(k == K_I) {
        i64 const *i = in;
        #define X(T) for(; n > 0; n--, p += st) *(T *)p = (T)*i++; return;
        switch(dt) { EACH_INT(X) case T_F32: X(float) case T_F64: X(double) }
        #undef X
        for(; n > 0; n--, p += st) *(cpx *)p = (cpx){ (double)*i++, 0 };
        return;
    }
    int step = k == K_C ? 2 : 1;
    double const *i = in;
    if(dt == T_C128) { for(; n > 0; n--, p += st, i += step) *(cpx *)p = (cpx){ *i, k == K_C ? i[1] : 0 }; return; }
    #define X(T) for(; n > 0; n--, p += st, i += step) *(T *)p = (T)d2i(*i); return;
    switch(dt) {
        EACH_INT(X)
        case T_F32: for(; n > 0; n--, p += st, i += step) *(float *)p = (float)*i; return;
        case T_F64: for(; n > 0; n--, p += st, i += step) *(double *)p = *i; return;
    }
    #undef X
}

mp_obj_t np_get(int dt, char const *p)
{
    if(np_kind[dt] == K_I) {
        i64 v;
        np_load(dt, p, 0, 1, K_I, &v);
        return dt == T_BOOL ? mp_obj_new_bool(v != 0) : v >= -0x3fffffff && v <= 0x3fffffff ? MP_OBJ_NEW_SMALL_INT((mp_int_t)v) : mp_obj_new_int_from_ll(v);
    }
    if(dt == T_C128) return mp_obj_new_complex(((cpx const *)p)->re, ((cpx const *)p)->im);
    return mp_obj_new_float(dt == T_F32 ? (double)*(float const *)p : *(double const *)p);
}
i64 np_i64(mp_obj_t o)
{
    if(mp_obj_is_small_int(o)) return MP_OBJ_SMALL_INT_VALUE(o);
    if(o == mp_const_true || o == mp_const_false) return o == mp_const_true;
    if(IS_ARR(o) && ARR(o)->n == 1) { i64 v; np_load(ARR(o)->dt, ARR(o)->p, 0, 1, K_I, &v); return v; }
    if(!mp_obj_is_int(o)) return mp_obj_get_int(o);     /* (says why not) */
    /* (a long one: a double shows whether it fits, the low 64 bits are taken in two steps) */
    double d = mp_obj_get_float(o);
    if(!(d >= -9223372036854775808.0 && d < 9223372036854775808.0)) np_no(&mp_type_OverflowError, "Python int too large to convert to C long");
    mp_obj_t hi = mp_binary_op(MP_BINARY_OP_RSHIFT, o, MP_OBJ_NEW_SMALL_INT(32)), lo = mp_binary_op(MP_BINARY_OP_AND, o, mp_obj_new_int_from_ll(0xffffffffLL));
    return (i64)((unsigned long long)(i64)mp_obj_get_int(hi) << 32 | (uint32_t)mp_obj_int_get_truncated(lo));
}
double np_f64(mp_obj_t o)
{
    if(IS_ARR(o) && ARR(o)->n == 1) { double v; np_load(ARR(o)->dt, ARR(o)->p, 0, 1, K_F, &v); return v; }
    return mp_obj_get_float(o);
}
int np_len(mp_obj_t o) { i64 v = np_i64(o); if(v < 0) VALUE("negative dimensions are not allowed"); if(v > 0x3fffffff) m_malloc_fail(0x7fffffff); return (int)v; }

static i64 const lowest[] = { 0, -128, 0, -32768, 0, -2147483648LL, 0 }, highest[] = { 1, 127, 255, 32767, 65535, 2147483647, 4294967295LL };
static char const *const type_name[T_N] = { "bool", "int8", "uint8", "int16", "uint16", "int32", "uint32", "int64", "float32", "float64", "complex128" };
void np_set(int dt, char *p, mp_obj_t o)
{
    if(IS_ARR(o)) {
        if(ARR(o)->n != 1) VALUE("setting an array element with a sequence.");
        o = np_get(ARR(o)->dt, ARR(o)->p);
    }
    if(dt == T_C128 || mp_obj_is_type(o, &mp_type_complex)) {
        cpx c;
        mp_obj_get_complex(o, &c.re, &c.im);
        if(np_kind[dt] != K_C && dt != T_BOOL) TYPE("can't convert complex to %s", np_kind[dt] == K_I ? "int" : "float");
        np_store(dt, p, 0, 1, K_C, &c);
    }
    else if(np_kind[dt] == K_F || mp_obj_is_float(o)) {
        double d = mp_obj_get_float(o);
        if(np_kind[dt] == K_I && dt != T_BOOL && !isfinite(d)) VALUE("cannot convert float %s to integer", isnan(d) ? "NaN" : "infinity");
        np_store(dt, p, 0, 1, K_F, &d);
    }
    else {
        i64 v = np_i64(o);
        if(dt != T_BOOL && dt < T_I64 && (v < lowest[dt] || v > highest[dt])) np_no(&mp_type_OverflowError, "Python integer %ld out of bounds for %s", (long)v, type_name[dt]);
        np_store(dt, p, 0, 1, K_I, &v);
    }
}

//--- types ---------------------------------------------------------------------------------------

int np_promote(int a, int b)
{
    if(a == b) return a;
    if(a > b) { int t = a; a = b; b = t; }
    if(a == T_BOOL || b == T_C128) return b;
    if(b == T_F64) return b;
    if(b == T_F32) return a <= T_U16 ? T_F32 : T_F64;
    /* whole numbers: with and without a sign take the next larger with one */
    bool sa = a & 1, sb = b & 1;
    if(sa == sb) return b;
    int s = sa ? a : b, u = sa ? b : a;
    return s > u ? s : u + 1;
}
int np_scalar_dt(mp_obj_t o)
{
    if(mp_obj_is_small_int(o)) return T_I64;
    if(mp_obj_is_float(o)) return T_F64;
    if(o == mp_const_true || o == mp_const_false) return T_BOOL;
    if(mp_obj_is_int(o)) return T_I64;
    return mp_obj_is_type(o, &mp_type_complex) ? T_C128 : -1;
}
int np_dt_of(mp_obj_t o)
{
    if(mp_obj_is_type(o, &np_dtype_type)) return ((dtype_t *)MP_OBJ_TO_PTR(o))->dt;
    if(o == MP_OBJ_FROM_PTR(&mp_type_float)) return T_F64;
    if(o == MP_OBJ_FROM_PTR(&mp_type_int)) return T_I64;
    if(o == MP_OBJ_FROM_PTR(&mp_type_bool)) return T_BOOL;
    if(o == MP_OBJ_FROM_PTR(&mp_type_complex)) return T_C128;
    if(mp_obj_is_str(o)) {
        char const *s = mp_obj_str_get_str(o);
        static struct { char const *s; uint8_t dt; } const also[] = { { "int", T_I64 }, { "float", T_F64 }, { "complex", T_C128 }, { "?", T_BOOL }, { "i1", T_I8 }, { "u1", T_U8 },
            { "i2", T_I16 }, { "u2", T_U16 }, { "i4", T_I32 }, { "u4", T_U32 }, { "i8", T_I64 }, { "f4", T_F32 }, { "f8", T_F64 }, { "c16", T_C128 }, { "i", T_I32 }, { "f", T_F32 }, { "d", T_F64 }, { "b", T_I8 }, { "B", T_U8 } };
        for(int i = 0; i < T_N; i++) if(!strcmp(s, type_name[i])) return i;
        for(unsigned i = 0; i < sizeof also / sizeof *also; i++) if(!strcmp(s, also[i].s)) return also[i].dt;
        TYPE("data type '%.40s' not understood", s);
    }
    TYPE("this dtype is not available");
}
static mp_obj_t dtype_call(mp_obj_t self, size_t n, size_t kw, mp_obj_t const *a)
{
    dtype_t *d = MP_OBJ_TO_PTR(self);
    mp_arg_check_num(n, kw, 0, 1, false);
    if(!d->cls) TYPE("'numpy.dtype' object is not callable");
    if(!n) return np_get(d->dt, (char const *)&(cpx){ 0, 0 });
    if(mp_obj_is_str(a[0])) return mp_call_function_1(MP_OBJ_FROM_PTR(np_kind[d->dt] == K_F ? &mp_type_float : &mp_type_int), a[0]);
    if(np_scalar_dt(a[0]) >= 0) { cpx v; np_set(d->dt, (char *)&v, a[0]); return np_get(d->dt, (char *)&v); }
    return np_ret(np_copy_as(np_array(a[0], -1), d->dt));
}
static void dtype_attr(mp_obj_t self, qstr q, mp_obj_t *dest)
{
    dtype_t *d = MP_OBJ_TO_PTR(self);
    if(dest[0] != MP_OBJ_NULL) return;
    if(q == MP_QSTR_name || q == MP_QSTR___name__) dest[0] = mp_obj_new_str(type_name[d->dt], strlen(type_name[d->dt]));
    else if(q == MP_QSTR_itemsize) dest[0] = MP_OBJ_NEW_SMALL_INT(np_size[d->dt]);
    else if(q == MP_QSTR_kind) dest[0] = mp_obj_new_str("biuiuiuiffc" + d->dt, 1);
}
static mp_obj_t dtype_binary(mp_binary_op_t op, mp_obj_t l, mp_obj_t r)
{
    if(op != MP_BINARY_OP_EQUAL) return MP_OBJ_NULL;
    bool known = mp_obj_is_type(r, &np_dtype_type) || mp_obj_is_str(r) || mp_obj_is_type(r, &mp_type_type);
    nlr_buf_t nlr;
    int dt = -1;
    if(known && nlr_push(&nlr) == 0) { dt = np_dt_of(r); nlr_pop(); }      /* (a name that is no type is not equal) */
    return mp_obj_new_bool(dt == ((dtype_t *)MP_OBJ_TO_PTR(l))->dt);
}
static mp_obj_t dtype_unary(mp_unary_op_t op, mp_obj_t o) { return op == MP_UNARY_OP_HASH ? MP_OBJ_NEW_SMALL_INT(((dtype_t *)MP_OBJ_TO_PTR(o))->dt + 77) : MP_OBJ_NULL; }
void np_dtype_print(mp_print_t const *print, mp_obj_t o, mp_print_kind_t kind)
{
    dtype_t *d = MP_OBJ_TO_PTR(o);
    mp_printf(print, d->cls ? "<class 'numpy.%s'>" : kind == PRINT_REPR ? "dtype('%s')" : "%s", type_name[d->dt]);
}
static mp_obj_t dtype_new(mp_obj_type_t const *type, size_t n, size_t kw, mp_obj_t const *a)
{
    (void)type;
    mp_arg_check_num(n, kw, 1, 1, false);
    return MP_OBJ_FROM_PTR(&np_dtypes[0][np_dt_of(a[0])]);
}
MP_DEFINE_CONST_OBJ_TYPE(np_dtype_type, MP_QSTR_dtype, MP_TYPE_FLAG_EQ_CHECKS_OTHER_TYPE, make_new, dtype_new, print, np_dtype_print, call, dtype_call, attr, dtype_attr,
    binary_op, dtype_binary, unary_op, dtype_unary);

//--- making one --------------------------------------------------------------------------------------

arr_t *np_new(int dt, int nd, int const *sh)
{
    arr_t *a = mp_obj_malloc(arr_t, &np_arr_type);
    a->dt = dt;
    a->nd = nd;
    i64 n = 1;
    for(int i = 0; i < nd; i++) { a->sh[i] = sh[i]; n *= sh[i]; if(n * np_size[dt] > 0x7ffffff0) m_malloc_fail(0x7fffffff); }
    int st = np_size[dt];
    for(int i = nd - 1; i >= 0; i--) { a->st[i] = st; st *= sh[i]; }
    a->n = (int)n;
    a->own = NULL;
    size_t size = n ? (size_t)n * np_size[dt] : 1;
    a->own = m_malloc_maybe(size);
    if(!a->own) m_malloc_fail(size);
    a->p = a->own;
    return a;
}
arr_t *np_new1(int dt, int n) { return np_new(dt, 1, &n); }
arr_t *np_new2(int dt, int r, int c) { return np_new(dt, 2, (int[]){ r, c }); }
arr_t *np_like(arr_t const *a, int dt) { return np_new(dt, a->nd, a->sh); }
arr_t *np_view(arr_t const *a)
{
    arr_t *v = m_new_obj(arr_t);
    *v = *a;
    return v;
}
mp_obj_t np_ret(arr_t *a) { return a->nd ? OBJ(a) : np_get(a->dt, a->p); }

np_it_t np_it(int nd, int const *sh, int na, arr_t const *a, arr_t const *b, arr_t const *c)
{
    np_it_t t = { .na = na, .more = true };
    arr_t const *r[3] = { a, b, c };
    for(int k = 0; k < na; k++) t.p[k] = r[k]->p;
    for(int i = 0; i < nd; i++) {
        if(!sh[i]) t.more = false;
        if(sh[i] == 1) continue;
        bool one = t.nd > 0;                    /* goes on where the one before it ends, in all of them: one longer run */
        for(int k = 0; one && k < na; k++) one = t.st[k][t.nd - 1] == r[k]->st[i] * sh[i];
        if(!one) { t.sh[t.nd] = 1; t.nd++; }
        for(int k = 0; k < na; k++) t.st[k][t.nd - 1] = r[k]->st[i];
        t.sh[t.nd - 1] *= sh[i];
    }
    if(!t.nd) { t.nd = 1; t.sh[0] = 1; }
    t.n = t.sh[t.nd - 1];
    for(int k = 0; k < na; k++) t.s[k] = t.st[k][t.nd - 1];
    return t;
}
void np_next(np_it_t *t)
{
    np_tick(t->n);
    for(int i = t->nd - 2; i >= 0; i--) {
        for(int k = 0; k < t->na; k++) t->p[k] += t->st[k][i];
        if(++t->at[i] < t->sh[i]) return;
        for(int k = 0; k < t->na; k++) t->p[k] -= t->st[k][i] * t->sh[i];
        t->at[i] = 0;
    }
    t->more = false;
}

int np_shape_text(char *t, int nd, int const *sh)
{
    int n = sprintf(t, "(");
    for(int i = 0; i < nd; i++) n += sprintf(t + n, i ? (nd > 1 ? ",%d" : "%d") : nd == 1 ? "%d," : "%d", sh[i]);
    return n + sprintf(t + n, ")");
}
int np_shapes(arr_t const *a, arr_t const *b, int *sh)
{
    int nd = a->nd > b->nd ? a->nd : b->nd;
    for(int i = 1; i <= nd; i++) {
        int x = i <= a->nd ? a->sh[a->nd - i] : 1, y = i <= b->nd ? b->sh[b->nd - i] : 1;
        if(x != y && x != 1 && y != 1) {
            char s[48], t[48];
            np_shape_text(s, a->nd, a->sh);
            np_shape_text(t, b->nd, b->sh);
            VALUE("operands could not be broadcast together with shapes %s %s ", s, t);
        }
        sh[nd - i] = x == 1 ? y : x;
    }
    return nd;
}
arr_t *np_stretch(arr_t const *a, int nd, int const *sh)
{
    arr_t *v = np_view(a);
    bool ok = a->nd <= nd;
    v->n = 1;
    for(int i = 1; ok && i <= nd; i++) {
        int x = i <= a->nd ? a->sh[a->nd - i] : 1, y = sh[nd - i];
        ok = x == y || x == 1;
        v->st[nd - i] = i > a->nd || (x == 1 && y != 1) ? 0 : a->st[a->nd - i];
        v->n *= y;
    }
    if(!ok) {
        char s[48], t[48];
        np_shape_text(s, a->nd, a->sh);
        np_shape_text(t, nd, sh);
        VALUE("could not broadcast input array from shape %s into shape %s", s, t);
    }
    v->nd = nd;
    memcpy(v->sh, sh, nd * sizeof *sh);
    return v;
}
bool np_ordered(arr_t const *a)
{
    int st = np_size[a->dt];
    if(!a->n) return true;
    for(int i = a->nd - 1; i >= 0; i--) { if(a->sh[i] != 1 && a->st[i] != st) return false; st *= a->sh[i]; }
    return true;
}
/* to and from have one shape */
static void copy(arr_t *to, arr_t const *from)
{
    int size = np_size[to->dt];
    for(np_it_t t = np_it(to->nd, to->sh, 2, to, from, NULL); t.more; np_next(&t)) {
        char *d = t.p[0], *s = t.p[1];
        if(to->dt == from->dt) {
            if(t.s[0] == size && t.s[1] == size) memcpy(d, s, (size_t)t.n * size);
            else if(size == 8) for(int i = 0; i < t.n; i++, d += t.s[0], s += t.s[1]) *(i64 *)d = *(i64 *)s;
            else for(int i = 0; i < t.n; i++, d += t.s[0], s += t.s[1]) memcpy(d, s, size);
            continue;
        }
        cpx b[CH];
        int k = np_kind[from->dt];
        for(int i = 0; i < t.n; i += CH, d += CH * t.s[0], s += CH * t.s[1]) {
            int n = t.n - i < CH ? t.n - i : CH;
            np_load(from->dt, s, t.s[1], n, k, b);
            np_store(to->dt, d, t.s[0], n, k, b);
        }
    }
}
arr_t *np_copy_as(arr_t const *a, int dt)
{
    arr_t *r = np_like(a, dt < 0 ? a->dt : dt);
    copy(r, a);
    return r;
}
void np_put(arr_t *to, arr_t const *from)
{
    /* (more dimensions of length 1 in front are dropped, as numpy does) */
    if(from->nd > to->nd) {
        arr_t *v = np_view(from);
        while(v->nd > to->nd && v->sh[0] == 1) { v->nd--; memmove(v->sh, v->sh + 1, v->nd * sizeof(int)); memmove(v->st, v->st + 1, v->nd * sizeof(int)); }
        from = v;
    }
    if(from->own == to->own && from->nd) from = np_copy_as(from, -1);
    copy(to, np_stretch(from, to->nd, to->sh));
}
arr_t *np_flat(arr_t *a, int dt) { return (dt < 0 || dt == a->dt) && np_ordered(a) ? a : np_copy_as(a, dt); }

/* the shape and the type of lists in lists */
typedef struct { int nd, sh[ND], dt; } look_t;
static NORETURN void uneven(void) { VALUE("setting an array element with a sequence. The requested array has an inhomogeneous shape."); }
static bool items_of(mp_obj_t *o, size_t *n, mp_obj_t **v)
{
    if(mp_obj_is_type(*o, &mp_type_range) || mp_obj_is_type(*o, &mp_type_array)) *o = mp_call_function_1(MP_OBJ_FROM_PTR(&mp_type_list), *o);
    if(!mp_obj_is_type(*o, &mp_type_list) && !mp_obj_is_tuple_compatible(*o)) return false;
    mp_obj_get_array(*o, n, v);
    return true;
}
static void look(look_t *l, mp_obj_t o, int depth, int *dims)
{
    size_t n;
    mp_obj_t *v;
    if(IS_ARR(o)) {
        arr_t *a = ARR(o);
        if(depth + a->nd > ND) VALUE("arrays have at most %d dimensions here", ND);
        for(int i = 0; i < a->nd; i++) {
            if(depth + i >= *dims) { if(l->nd >= 0) uneven(); l->sh[(*dims)++] = a->sh[i]; }
            else if(l->sh[depth + i] != a->sh[i]) uneven();
        }
        if(l->nd >= 0 && l->nd != depth + a->nd) uneven();
        l->nd = depth + a->nd;
        l->dt = l->dt < 0 ? a->dt : np_promote(l->dt, a->dt);
        return;
    }
    if(items_of(&o, &n, &v)) {
        if(depth >= ND) VALUE("arrays have at most %d dimensions here", ND);
        if(depth >= *dims) { if(l->nd >= 0) uneven(); l->sh[(*dims)++] = (int)n; }
        else if(l->sh[depth] != (int)n) uneven();
        if(l->nd >= 0 && depth >= l->nd) uneven();
        for(size_t i = 0; i < n; i++) look(l, v[i], depth + 1, dims);
        if(!n && l->nd < 0) l->nd = depth + 1;
        mpy129_work(1 + (int)n / 8);
        return;
    }
    int dt = np_scalar_dt(o);
    if(dt < 0) TYPE("arrays hold numbers only, not '%s'", mp_obj_get_type_str(o));
    if(l->nd >= 0 && l->nd != depth) uneven();
    if(*dims != depth) uneven();
    l->nd = depth;
    l->dt = l->dt < 0 ? dt : np_promote(l->dt, dt);
}
static void fill(arr_t *a, mp_obj_t o, int depth, char *p)
{
    size_t n;
    mp_obj_t *v;
    if(IS_ARR(o)) {
        arr_t to = *a;
        to.nd = a->nd - depth;
        memmove(to.sh, a->sh + depth, to.nd * sizeof(int));
        memmove(to.st, a->st + depth, to.nd * sizeof(int));
        to.p = p;
        copy(&to, ARR(o));
        return;
    }
    if(items_of(&o, &n, &v)) {
        for(size_t i = 0; i < n; i++) fill(a, v[i], depth + 1, p + i * a->st[depth]);
        mpy129_work(1 + (int)n / 8);
        return;
    }
    np_set(a->dt, p, o);
}
arr_t *np_array(mp_obj_t o, int dt)
{
    if(IS_ARR(o)) return dt < 0 || dt == ARR(o)->dt ? ARR(o) : np_copy_as(ARR(o), dt);
    look_t l = { -1, { 0 }, -1 };
    int dims = 0;
    look(&l, o, 0, &dims);
    arr_t *a = np_new(dt >= 0 ? dt : l.dt < 0 ? T_F64 : l.dt, l.nd, l.sh);
    fill(a, o, 0, a->p);
    return a;
}

int np_axis(mp_obj_t o, int nd)
{
    i64 x = np_i64(o);
    if(x < -nd || x >= nd) VALUE("axis %d is out of bounds for array of dimension %d", (int)x, nd);
    return (int)(x < 0 ? x + nd : x);
}
int np_shape_arg(mp_obj_t o, int *sh)
{
    size_t n;
    mp_obj_t *v;
    if(IS_ARR(o)) o = np_list(ARR(o));
    if(!mp_obj_is_type(o, &mp_type_list) && !mp_obj_is_type(o, &mp_type_tuple)) { sh[0] = (int)np_i64(o); return 1; }
    mp_obj_get_array(o, &n, &v);
    if(n > ND) VALUE("arrays have at most %d dimensions here", ND);
    for(size_t i = 0; i < n; i++) sh[i] = (int)np_i64(v[i]);
    return (int)n;
}
arr_t *np_reshape(arr_t *a, int nd, int *sh)
{
    int free_ = -1;
    i64 n = 1;
    for(int i = 0; i < nd; i++) {
        if(sh[i] == -1) { if(free_ >= 0) VALUE("can only specify one unknown dimension"); free_ = i; }
        else n *= sh[i];
    }
    char t[48];
    np_shape_text(t, nd, sh);
    if(free_ >= 0 && n > 0 && a->n % n == 0) { sh[free_] = (int)(a->n / n); n *= sh[free_]; }
    else if(free_ >= 0) n = -1;
    if(n != a->n) VALUE("cannot reshape array of size %d into shape %s", a->n, t);
    if(!np_ordered(a)) a = np_copy_as(a, -1);
    arr_t *v = np_view(a);
    v->nd = nd;
    int st = np_size[a->dt];
    for(int i = nd - 1; i >= 0; i--) { v->sh[i] = sh[i]; v->st[i] = st; st *= sh[i]; }
    return v;
}
arr_t *np_swap(arr_t *a, int x, int y)
{
    arr_t *v = np_view(a);
    v->sh[x] = a->sh[y]; v->sh[y] = a->sh[x];
    v->st[x] = a->st[y]; v->st[y] = a->st[x];
    return v;
}
arr_t *np_at(arr_t const *a, int axis, int i)
{
    arr_t *v = np_view(a);
    v->p += i * a->st[axis];
    v->nd--;
    v->n = 1;
    for(int k = 0; k < v->nd; k++) { v->sh[k] = a->sh[k + (k >= axis)]; v->st[k] = a->st[k + (k >= axis)]; v->n *= v->sh[k]; }
    return v;
}
mp_obj_t np_list(arr_t const *a)
{
    if(!a->nd) return np_get(a->dt, a->p);
    mp_obj_t l = mp_obj_new_list(0, NULL);
    for(int i = 0; i < a->sh[0]; i++) mp_obj_list_append(l, a->nd == 1 ? np_get(a->dt, a->p + i * a->st[0]) : np_list(np_at(a, 0, i)));
    np_tick(a->sh[0] * 4);
    return l;
}
arr_t *np_nonzero1(arr_t *a)
{
    arr_t *f = np_flat(a, T_BOOL);
    int n = 0;
    for(int i = 0; i < f->n; i++) n += f->p[i];
    arr_t *r = np_new1(T_I64, n);
    i64 *o = (i64 *)r->p;
    for(int i = 0; i < f->n; i++) if(f->p[i]) *o++ = i;
    np_tick(a->n);
    return r;
}

//--- indexing ----------------------------------------------------------------------------------------

static int in_range(i64 i, int n, int axis)
{
    if(i < -n || i >= n) np_no(&mp_type_IndexError, "index %d is out of bounds for axis %d with size %d", (int)i, axis, n);
    return (int)(i < 0 ? i + n : i);
}
static bool whole(mp_obj_t o) { return mp_obj_is_small_int(o) || (mp_obj_is_int(o) && !mp_obj_is_bool(o)); }

/* The arrays among the indices (lists too; with one of them there, whole numbers are arrays with one element). v: a with the
   slices done; of its dimensions those with f[i] are picked by that array, the others stay */
typedef struct { arr_t v; arr_t *f[ND]; int nf, at; } pick_t;       /* at: where the picked ones' shape goes */

static void parse(pick_t *k, arr_t *a, mp_obj_t index)
{
    size_t n = 1;
    mp_obj_t *v = &index;
    if(mp_obj_is_type(index, &mp_type_tuple)) mp_obj_get_array(index, &n, &v);
    if(n > 12) np_no(&mp_type_IndexError, "too many indices for array");
    mp_obj_t w[12];
    int used = 0, dots = 0;
    bool fancy = false;
    for(size_t i = 0; i < n; i++) {
        w[i] = v[i];
        if(v[i] == mp_const_none) continue;
        if(v[i] == MP_OBJ_FROM_PTR(&mp_const_ellipsis_obj)) { dots++; continue; }
        if(!whole(v[i]) && !mp_obj_is_type(v[i], &mp_type_slice)) {
            if(!IS_ARR(v[i]) && !mp_obj_is_type(v[i], &mp_type_list) && !mp_obj_is_type(v[i], &mp_type_tuple) && !mp_obj_is_bool(v[i]))
                np_no(&mp_type_IndexError, "only integers, slices (':'), ellipsis ('...'), numpy.newaxis ('None') and integer or boolean arrays are valid indices");
            arr_t *x = np_array(v[i], -1);
            if(!x->n && !IS_ARR(v[i])) x = np_copy_as(x, T_I64);
            if(np_kind[x->dt] != K_I) np_no(&mp_type_IndexError, "arrays used as indices must be of integer (or boolean) type");
            if(x->nd || x->dt == T_BOOL) fancy = true;
            w[i] = x->nd || x->dt == T_BOOL ? OBJ(x) : np_get(x->dt, x->p);
            used += x->dt == T_BOOL ? (int)x->nd - 1 : 0;
        }
        used++;
    }
    if(dots > 1) np_no(&mp_type_IndexError, "an index can only have a single ellipsis ('...')");
    if(used > a->nd) np_no(&mp_type_IndexError, "too many indices for array: array is %d-dimensional, but %d were indexed", a->nd, used);
    k->v = *a;
    k->nf = 0;
    k->at = -1;
    arr_t *o = &k->v;
    int d = 0, r = 0, last = -2, item = 0;       /* a's dimension, the result's; the last item that was an array */
    bool apart = false;
    int sh[2 * ND + 12], st[2 * ND + 12];
    arr_t *f[2 * ND + 12] = { 0 };
    #define KEEP(n_, s_) do { sh[r] = n_; st[r] = s_; f[r++] = NULL; } while(0)
    #define PICK(x_) do { if(k->nf++ == 0) k->at = r; else if(item != last && item != last + 1) apart = true; last = item; sh[r] = a->sh[d]; st[r] = a->st[d]; f[r++] = x_; d++; } while(0)
    for(size_t i = 0; i <= n; i++, item++) {
        if(i == n || w[i] == MP_OBJ_FROM_PTR(&mp_const_ellipsis_obj)) {
            if(i == n && dots) break;
            for(int left = a->nd - used; left > 0; left--, d++) KEEP(a->sh[d], a->st[d]);
        }
        else if(w[i] == mp_const_none) KEEP(1, 0);
        else if(whole(w[i])) {
            int x = in_range(np_i64(w[i]), a->sh[d], d);
            if(fancy) { arr_t *one = np_new(T_I64, 0, NULL); *(i64 *)one->p = x; PICK(one); }
            else o->p += x * a->st[d++];
        }
        else if(mp_obj_is_type(w[i], &mp_type_slice)) {
            mp_bound_slice_t s;
            mp_obj_slice_indices(w[i], a->sh[d], &s);
            int len = s.step > 0 ? (s.stop > s.start ? (int)((s.stop - s.start - 1) / s.step + 1) : 0) : s.start > s.stop ? (int)((s.start - s.stop - 1) / -s.step + 1) : 0;
            if(len) o->p += s.start * a->st[d];
            KEEP(len, (int)s.step * a->st[d]);
            d++;
        }
        else {
            arr_t *x = ARR(w[i]);
            if(x->dt == T_BOOL) {
                for(int j = 0; j < x->nd; j++) if(x->sh[j] != a->sh[d + j])
                    np_no(&mp_type_IndexError, "boolean index did not match indexed array along axis %d; size of axis is %d but size of corresponding boolean axis is %d", d + j, a->sh[d + j], x->sh[j]);
                arr_t *at = np_nonzero1(x);
                int size[ND], dims = x->nd;
                memcpy(size, x->sh, sizeof size);
                for(int j = 0, after = x->n; j < dims; j++) {
                    after = size[j] ? after / size[j] : 0;
                    arr_t *one = dims == 1 ? at : np_new1(T_I64, at->n);
                    if(dims > 1) for(int q = 0; q < at->n; q++) ((i64 *)one->p)[q] = ((i64 *)at->p)[q] / after % size[j];
                    PICK(one);
                }
            }
            else PICK(np_flat(x, T_I64));
        }
    }
    int fixed = r - k->nf;
    if(r > ND || fixed > ND) np_no(&mp_type_IndexError, "arrays have at most %d dimensions here", ND);
    o->nd = r;
    o->n = 1;
    for(int i = 0; i < r; i++) { o->sh[i] = sh[i]; o->st[i] = st[i]; k->f[i] = f[i]; o->n *= sh[i]; }
    if(apart) k->at = 0;
}

/* the elements that the arrays pick, out to a new array, or in from value */
static arr_t *picked(pick_t *k, mp_obj_t value)
{
    arr_t *x[ND], b;
    int bs[ND], bn = 0, nf = 0, rest[ND], nr = 0, axis[ND];
    for(int i = 0; i < k->v.nd; i++) {
        if(k->f[i]) { axis[nf] = i; x[nf++] = k->f[i]; }
        else rest[nr++] = i;
    }
    b = *x[0];
    memcpy(bs, b.sh, sizeof bs);
    bn = b.nd;
    for(int i = 1; i < nf; i++) { bn = np_shapes(&b, x[i], bs); b.nd = bn; memcpy(b.sh, bs, sizeof bs); }
    for(int i = 0; i < nf; i++) x[i] = np_flat(np_stretch(x[i], bn, bs), T_I64);
    if(bn + nr > ND) np_no(&mp_type_IndexError, "arrays have at most %d dimensions here", ND);
    int sh[ND], d = 0, before = 0, r = 0, bat, rat[ND];
    for(int i = 0; i < k->at; i++) before += !k->f[i];
    for(; r < before; r++) { rat[r] = d; sh[d++] = k->v.sh[rest[r]]; }
    bat = d;
    for(int i = 0; i < bn; i++) sh[d++] = bs[i];
    for(; r < nr; r++) { rat[r] = d; sh[d++] = k->v.sh[rest[r]]; }
    int many = x[0]->n;
    arr_t *out;
    if(value == MP_OBJ_NULL) out = np_new(k->v.dt, d, sh);
    else {
        arr_t *from = np_array(value, IS_ARR(value) ? -1 : np_scalar_dt(value) < 0 ? -1 : k->v.dt);
        if(from->own == k->v.own) from = np_copy_as(from, -1);
        out = np_stretch(from, d, sh);
    }
    /* one picked place: the sub-array of the dimensions that stay */
    arr_t in = k->v, to = *out;
    in.nd = to.nd = nr;
    in.n = 1;
    for(int i = 0; i < nr; i++) { in.sh[i] = to.sh[i] = k->v.sh[rest[i]]; in.st[i] = k->v.st[rest[i]]; to.st[i] = out->st[rat[i]]; in.n *= in.sh[i]; }
    to.n = in.n;
    int at[ND] = { 0 }, size = np_size[k->v.dt];
    bool same = out->dt == k->v.dt;
    for(int i = 0; i < many; i++) {
        char *p = k->v.p, *q = out->p;
        for(int j = 0; j < nf; j++) p += in_range(((i64 *)x[j]->p)[i], k->v.sh[axis[j]], axis[j]) * k->v.st[axis[j]];
        for(int j = 0; j < bn; j++) q += at[j] * out->st[bat + j];
        if(!nr && same) { if(value == MP_OBJ_NULL) memcpy(q, p, size); else memcpy(p, q, size); }
        else { in.p = p; to.p = q; if(value == MP_OBJ_NULL) copy(&to, &in); else copy(&in, &to); }
        for(int j = bn - 1; j >= 0; j--) { if(++at[j] < bs[j]) break; at[j] = 0; }
        if(!(i & 63)) np_tick(64);
    }
    return out;
}

mp_obj_t np_subscr(mp_obj_t self, mp_obj_t index, mp_obj_t value)
{
    arr_t *a = ARR(self);
    if(value == MP_OBJ_NULL) VALUE("cannot delete array elements");
    /* one number: the usual case */
    char *p = NULL;
    if(a->nd == 1 && mp_obj_is_small_int(index)) p = a->p + a->st[0] * in_range(MP_OBJ_SMALL_INT_VALUE(index), a->sh[0], 0);
    else if(a->nd == 2 && mp_obj_is_type(index, &mp_type_tuple)) {
        mp_obj_tuple_t *t = MP_OBJ_TO_PTR(index);
        if(t->len == 2 && mp_obj_is_small_int(t->items[0]) && mp_obj_is_small_int(t->items[1]))
            p = a->p + a->st[0] * in_range(MP_OBJ_SMALL_INT_VALUE(t->items[0]), a->sh[0], 0) + a->st[1] * in_range(MP_OBJ_SMALL_INT_VALUE(t->items[1]), a->sh[1], 1);
    }
    if(p) {
        if(value == MP_OBJ_SENTINEL) return np_get(a->dt, p);
        np_set(a->dt, p, value);
        return mp_const_none;
    }
    pick_t k;
    parse(&k, a, index);
    if(value == MP_OBJ_SENTINEL) return k.nf ? OBJ(picked(&k, MP_OBJ_NULL)) : np_ret(np_view(&k.v));
    if(k.nf) picked(&k, value);
    else np_put(&k.v, np_array(value, np_scalar_dt(value) < 0 ? -1 : a->dt));
    return mp_const_none;
}

typedef struct { mp_obj_base_t base; mp_fun_1_t next; mp_obj_t a; int i; } iter_t;
static mp_obj_t iter_next(mp_obj_t self)
{
    iter_t *t = MP_OBJ_TO_PTR(self);
    arr_t *a = ARR(t->a);
    if(t->i >= a->sh[0]) return MP_OBJ_STOP_ITERATION;
    int i = t->i++;
    return a->nd == 1 ? np_get(a->dt, a->p + i * a->st[0]) : OBJ(np_at(a, 0, i));
}
mp_obj_t np_iter(mp_obj_t self, mp_obj_iter_buf_t *buf)
{
    if(!ARR(self)->nd) TYPE("iteration over a 0-d array");
    iter_t *t = (iter_t *)buf;
    _Static_assert(sizeof(iter_t) <= sizeof(mp_obj_iter_buf_t), "np_iter");
    t->base.type = &mp_type_polymorph_iter;
    t->next = iter_next;
    t->a = self;
    t->i = 0;
    return MP_OBJ_FROM_PTR(t);
}
