/* CG100+ (V210NUMPY): numpy's names, the array's own, and Casio's pyplot with arrays (np.h) */
#include "np.h"
#include "py/objmodule.h"

//--- calling them -------------------------------------------------------------------------------------------

static mp_obj_t np_call(mp_obj_t self, size_t n, size_t nkw, mp_obj_t const *v)
{
    npfun_t const *f = MP_OBJ_TO_PTR(self);
    static uint16_t const ab[] = { MP_QSTR_x1, MP_QSTR_x2 };
    uint16_t const *q = f->kind ? ab : f->q;
    int cnt = f->kind ? f->kind : f->cnt, req = f->kind ? f->kind : f->req;
    mp_obj_t a[NPARGS] = { 0 };
    if((int)n > cnt) mp_raise_msg_varg(&mp_type_TypeError, MP_ERROR_TEXT("%q() takes at most %d arguments (%d given)"), f->name, cnt, (int)n);
    for(size_t i = 0; i < n; i++) a[i] = v[i];
    for(size_t i = 0; i < nkw; i++) {
        qstr k = mp_obj_str_get_qstr(v[n + 2 * i]);
        int j = 0;
        while(j < cnt && q[j] != k) j++;
        if(j == cnt) mp_raise_msg_varg(&mp_type_TypeError, MP_ERROR_TEXT("%q() got an unexpected keyword argument '%q'"), f->name, k);
        if(a[j] != MP_OBJ_NULL) mp_raise_msg_varg(&mp_type_TypeError, MP_ERROR_TEXT("%q() got multiple values for argument '%q'"), f->name, k);
        a[j] = v[n + 2 * i + 1];
    }
    for(int i = 0; i < req; i++) if(a[i] == MP_OBJ_NULL) mp_raise_msg_varg(&mp_type_TypeError, MP_ERROR_TEXT("%q() missing required argument '%q' (pos %d)"), f->name, q[i], i + 1);
    if(!f->kind) return f->fn(a);
    mp_obj_t r = f->kind == 1 ? np_unary(f->op, a[0]) : np_binary(f->op, a[0], a[1]);
    if(r == MP_OBJ_NULL) mp_raise_msg_varg(&mp_type_TypeError, MP_ERROR_TEXT("%q(): numbers and arrays only"), f->name);
    return r;
}
static void np_fun_print(mp_print_t const *print, mp_obj_t self, mp_print_kind_t kind) { (void)self; (void)kind; mp_print_str(print, "<function>"); }
MP_DEFINE_CONST_OBJ_TYPE(np_fun_type, MP_QSTR_function, MP_TYPE_FLAG_BINDS_SELF | MP_TYPE_FLAG_BUILTIN_FUN, call, np_call, print, np_fun_print);

#define UN(id, op_) static npfun_t const u_##id = { { &np_fun_type }, MP_QSTR_##id, 1, op_, 1, 1, NULL, NULL };
#define BI(id, op_) static npfun_t const b_##id = { { &np_fun_type }, MP_QSTR_##id, 2, op_, 2, 2, NULL, NULL };
#define UNS(X) X(absolute, U_ABS) X(abs, U_ABS) X(floor, U_FLOOR) X(ceil, U_CEIL) X(isnan, U_ISNAN) X(isinf, U_ISINF) X(isfinite, U_ISFINITE) \
    X(sin, U_SIN) X(cos, U_COS) X(tan, U_TAN) X(arcsin, U_ASIN) X(arccos, U_ACOS) X(arctan, U_ATAN) X(asin, U_ASIN) X(acos, U_ACOS) X(atan, U_ATAN) X(sinh, U_SINH) \
    X(cosh, U_COSH) X(tanh, U_TANH) X(arcsinh, U_ASINH) X(arccosh, U_ACOSH) X(arctanh, U_ATANH) X(exp, U_EXP) X(expm1, U_EXPM1) X(log, U_LOG) X(log2, U_LOG2) \
    X(log10, U_LOG10) X(sqrt, U_SQRT) X(degrees, U_DEG) X(radians, U_RAD)
#define BIS(X) X(maximum, B_MAX) X(minimum, B_MIN) X(equal, B_EQ) X(not_equal, B_NE) X(arctan2, B_ATAN2) X(atan2, B_ATAN2)
UNS(UN)
BIS(BI)

/* the functions of the other files: the name in the module, and in its file */
#define SAME(X) X(array) X(asarray) X(copy) X(zeros) X(ones) X(full) X(eye) X(arange) X(linspace) X(logspace) X(reshape) X(transpose) X(flip) X(concatenate) X(roll) \
    X(diag) X(trace) X(nonzero) X(where) X(clip) X(round) X(interp) X(trapezoid) X(trapz) X(shape) X(size) X(sum) X(prod) X(mean) X(var) X(std) X(min) X(max) \
    X(argmin) X(argmax) X(any) X(all) X(median) X(diff) X(sort) X(argsort) X(dot) X(matmul) X(cross) X(polyval) X(polyfit)
#define DECL(id) NPX(id);
SAME(DECL)
#define ALSO(X) X(flatten) X(astype) X(tolist) X(item) X(m_sort) X(solve) X(inv) X(det) X(norm) X(r_randint) X(tobytes)
ALSO(DECL)
extern mp_obj_fun_builtin_var_t const np_m_reshape_obj, np_m_transpose_obj, np_rand_obj;
#define ROW(name, ptr) { MP_ROM_QSTR(MP_QSTR_##name), MP_ROM_PTR(ptr) },
#define ROWS(id) ROW(id, &npo_##id)
#define ROWU(id, op) ROW(id, &u_##id)
#define ROWB(id, op) ROW(id, &b_##id)

//--- the array -------------------------------------------------------------------------------------------------

static mp_rom_map_elem_t const arr_table[] = {
    ROWS(sum) ROWS(prod) ROWS(mean) ROWS(var) ROWS(std) ROWS(min) ROWS(max) ROWS(argmin) ROWS(argmax) ROWS(any) ROWS(all) ROWS(argsort)
    ROWS(dot) ROWS(round) ROWS(clip) ROWS(copy) ROWS(flatten) ROWS(trace) ROWS(nonzero)
    ROWS(astype) ROWS(tolist) ROWS(item) ROWS(tobytes)
    ROW(sort, &npo_m_sort) ROW(reshape, &np_m_reshape_obj) ROW(transpose, &np_m_transpose_obj)
};
static MP_DEFINE_CONST_DICT(arr_dict, arr_table);
static void arr_attr(mp_obj_t self, qstr q, mp_obj_t *dest)
{
    arr_t *a = ARR(self);
    if(dest[0] == MP_OBJ_SENTINEL) {
        if(dest[1] == MP_OBJ_NULL) return;
        if(q == MP_QSTR_shape) {
            int sh[ND], nd = np_shape_arg(dest[1], sh);
            if(!np_ordered(a)) np_no(&mp_type_AttributeError, "Incompatible shape for in-place modification. Use .reshape() to make a copy with the desired shape.");
            *a = *np_reshape(a, nd, sh);
            dest[0] = MP_OBJ_NULL;
        }
        else if((q == MP_QSTR_real || q == MP_QSTR_imag) && a->dt == T_C128) {
            arr_t *v = np_view(a);
            v->dt = T_F64;
            v->p += q == MP_QSTR_imag ? 8 : 0;
            np_put(v, np_array(dest[1], T_F64));
            dest[0] = MP_OBJ_NULL;
        }
        return;
    }
    switch(q) {
    case MP_QSTR_shape: { mp_obj_t t[ND]; for(int i = 0; i < a->nd; i++) t[i] = MP_OBJ_NEW_SMALL_INT(a->sh[i]); dest[0] = mp_obj_new_tuple(a->nd, t); return; }
    case MP_QSTR_size: dest[0] = MP_OBJ_NEW_SMALL_INT(a->n); return;
    case MP_QSTR_ndim: dest[0] = MP_OBJ_NEW_SMALL_INT(a->nd); return;
    case MP_QSTR_dtype: dest[0] = MP_OBJ_FROM_PTR(&np_dtypes[0][a->dt]); return;
    case MP_QSTR_itemsize: dest[0] = MP_OBJ_NEW_SMALL_INT(np_size[a->dt]); return;
    case MP_QSTR_nbytes: dest[0] = MP_OBJ_NEW_SMALL_INT(a->n * np_size[a->dt]); return;
    case MP_QSTR_strides: { mp_obj_t t[ND]; for(int i = 0; i < a->nd; i++) t[i] = MP_OBJ_NEW_SMALL_INT(a->st[i]); dest[0] = mp_obj_new_tuple(a->nd, t); return; }
    case MP_QSTR_T: { arr_t *v = np_view(a); for(int i = 0; i < a->nd; i++) { v->sh[i] = a->sh[a->nd - 1 - i]; v->st[i] = a->st[a->nd - 1 - i]; } dest[0] = OBJ(v); return; }
    case MP_QSTR_flat: dest[0] = OBJ(np_reshape(a, 1, (int[]){ a->n })); return;
    case MP_QSTR_real: case MP_QSTR_imag:
        if(a->dt == T_C128) { arr_t *v = np_view(a); v->dt = T_F64; v->p += q == MP_QSTR_imag ? 8 : 0; dest[0] = OBJ(v); }
        else dest[0] = q == MP_QSTR_real ? self : OBJ(np_un(U_IMAG, a));
        return;
    }
    dest[1] = MP_OBJ_SENTINEL;          /* go on in the table */
}
static mp_obj_t arr_make(mp_obj_type_t const *type, size_t n, size_t kw, mp_obj_t const *v)
{
    (void)type; (void)n; (void)kw; (void)v;
    TYPE("use np.array(), np.zeros() or np.empty()");
}
MP_DEFINE_CONST_OBJ_TYPE(np_arr_type, MP_QSTR_numpy_dot_ndarray, MP_TYPE_FLAG_EQ_NOT_REFLEXIVE | MP_TYPE_FLAG_EQ_CHECKS_OTHER_TYPE | MP_TYPE_FLAG_EQ_HAS_NEQ_TEST,
    make_new, arr_make, print, np_print, unary_op, np_mp_unary, binary_op, np_mp_binary, attr, arr_attr, subscr, np_subscr, iter, np_iter, locals_dict, &arr_dict);

//--- numpy.linalg, numpy.random ------------------------------------------------------------------------------------

#define NAME(q) { MP_ROM_QSTR(MP_QSTR___name__), MP_ROM_QSTR(q) },
static mp_rom_map_elem_t const linalg_table[] = {
    NAME(MP_QSTR_numpy_dot_linalg)
    ROWS(solve) ROWS(inv) ROWS(det) ROWS(norm)
    ROW(LinAlgError, &np_linerr_type)
};
static MP_DEFINE_CONST_DICT(linalg_dict, linalg_table);
static mp_obj_module_t const linalg_mod = { { &mp_type_module }, (mp_obj_dict_t *)&linalg_dict };

static mp_rom_map_elem_t const random_table[] = { NAME(MP_QSTR_numpy_dot_random) ROW(rand, &np_rand_obj) ROW(randint, &npo_r_randint) };
static MP_DEFINE_CONST_DICT(random_dict, random_table);
static mp_obj_module_t const random_mod = { { &mp_type_module }, (mp_obj_dict_t *)&random_dict };

//--- numpy ------------------------------------------------------------------------------------------------------------

typedef struct { mp_obj_base_t base; mp_float_t value; } num_t;         /* (as objfloat.c has it) */
static num_t const n_pi = { { &mp_type_float }, M_PI }, n_e = { { &mp_type_float }, M_E }, n_inf = { { &mp_type_float }, INFINITY }, n_nan = { { &mp_type_float }, NAN };
#define TYPE_ROW(name, t) ROW(name, &np_dtypes[1][t])
static mp_rom_map_elem_t const numpy_table[] = {
    NAME(MP_QSTR_numpy)
    ROW(ndarray, &np_arr_type) ROW(dtype, &np_dtype_type)
    ROW(linalg, &linalg_mod) ROW(random, &random_mod)
    ROW(pi, &n_pi) ROW(e, &n_e) ROW(inf, &n_inf) ROW(nan, &n_nan)
    { MP_ROM_QSTR(MP_QSTR_newaxis), MP_ROM_NONE },
    TYPE_ROW(bool_, T_BOOL) TYPE_ROW(bool, T_BOOL) TYPE_ROW(int8, T_I8) TYPE_ROW(uint8, T_U8) TYPE_ROW(int16, T_I16) TYPE_ROW(uint16, T_U16) TYPE_ROW(int32, T_I32) TYPE_ROW(uint32, T_U32)
    TYPE_ROW(int64, T_I64) TYPE_ROW(int_, T_I64) TYPE_ROW(float32, T_F32) TYPE_ROW(float64, T_F64) TYPE_ROW(complex128, T_C128)
    ROW(empty, &npo_zeros) 
    SAME(ROWS) UNS(ROWU) BIS(ROWB)
};
static MP_DEFINE_CONST_DICT(numpy_dict, numpy_table);
static mp_obj_module_t const numpy_mod = { { &mp_type_module }, (mp_obj_dict_t *)&numpy_dict };

//--- pyplot with arrays -----------------------------------------------------------------------------------------------------

/* Casio's pyplot asks for lists. While numpy is there its plot, scatter, bar, hist ... are called through these: arrays become lists. And
   plot and scatter with an array put their lines straight into pyplot's own list: its way looks through all of the list for each new one,
   which takes minutes for 1000 points */
typedef struct { mp_obj_base_t base; mp_obj_t was; mp_obj_dict_t *g; uint16_t name; } plot_t;
static mp_obj_t of(mp_obj_dict_t *g, qstr q) { return mp_obj_dict_get(MP_OBJ_FROM_PTR(g), MP_OBJ_NEW_QSTR(q)); }
static void put(mp_obj_dict_t *g, qstr q, mp_obj_t v) { mp_obj_dict_store(MP_OBJ_FROM_PTR(g), MP_OBJ_NEW_QSTR(q), v); }
static bool among(mp_obj_t l, mp_obj_t x) { return mp_obj_is_true(mp_binary_op(MP_BINARY_OP_IN, x, l)); }
/* [[]] is pyplot's word for none */
static mp_obj_t *emptied(mp_obj_dict_t *g, qstr q, bool *none)
{
    mp_obj_t *v;
    size_t n;
    mp_obj_get_array(of(g, q), &n, &v);
    *none = n == 0 || (n == 1 && mp_obj_is_type(v[0], &mp_type_list) && !mp_obj_is_true(v[0]));
    return v;
}
static bool straight(plot_t *p, size_t n, size_t nkw, mp_obj_t *a)
{
    mp_obj_dict_t *g = p->g;
    mp_obj_t c = mp_const_none, *x = NULL, *y, *pal;
    size_t nx = 0, ny, npal;
    for(size_t i = 0; i < nkw; i++) if(mp_obj_str_get_qstr(a[n + 2 * i]) == MP_QSTR_color) c = a[n + 2 * i + 1];
    bool dots = p->name == MP_QSTR_scatter;
    if(n > 1 && !dots && mp_obj_is_str(a[n - 1])) c = a[--n];
    if(n < 1 || n > 2 || (dots && n < 2)) return false;
    for(size_t i = 0; i < n; i++) if(!mp_obj_is_type(a[i], &mp_type_list) && !mp_obj_is_type(a[i], &mp_type_tuple)) return false;
    mp_obj_get_array(a[n - 1], &ny, &y);
    if(n == 2) { mp_obj_get_array(a[0], &nx, &x); if(nx != ny) return false; }
    for(size_t i = 0; i < ny; i++) if(np_scalar_dt(y[i]) < 0 || (x && np_scalar_dt(x[i]) < 0)) return false;
    if(c != mp_const_none) {
        size_t len;
        char const *s = mp_obj_str_get_data(c, &len);
        if(len == 2 && among(of(g, MP_QSTR_COLOR_DECO_CHAR), mp_obj_new_str(s + 1, 1)) && among(of(g, MP_QSTR_available_colors), mp_obj_new_str(s, 1))) c = mp_obj_new_str(s, 1);
        else if(among(of(g, MP_QSTR_COLOR_DECO_CHAR), c)) c = mp_const_none;
        else if(!among(of(g, MP_QSTR_available_colors), c)) return false;
    }
    if(c == mp_const_none) {
        int k = mp_obj_get_int(of(g, MP_QSTR_color_count));
        mp_obj_get_array(of(g, MP_QSTR_color_auto), &npal, &pal);
        c = pal[k % 7];
        put(g, MP_QSTR_color_count, MP_OBJ_NEW_SMALL_INT(k + 1));
    }
    if(ny < (dots ? 1u : 2u)) return true;
    bool no_lines, no_points;
    emptied(g, MP_QSTR_lines, &no_lines);
    emptied(g, MP_QSTR_points, &no_points);
    /* the edges; numbers that are none (nan) leave a gap */
    mp_obj_t *e, edge[4];
    size_t ne;
    mp_obj_get_array(of(g, MP_QSTR_extrem), &ne, &e);
    memcpy(edge, e, sizeof edge);
    bool any = !(no_lines && no_points);
    double lim[4];
    for(int i = 0; i < 4; i++) lim[i] = mp_obj_get_float(edge[i]);
    mp_obj_t l = (dots ? no_points : no_lines) ? mp_obj_new_list(0, NULL) : of(g, dots ? MP_QSTR_points : MP_QSTR_lines);
    bool was = false;
    for(size_t i = 0; i < ny; i++) {
        mp_obj_t px = x ? x[i] : MP_OBJ_NEW_SMALL_INT(i), py = y[i];
        double u = mp_obj_get_float(px), v = mp_obj_get_float(py);
        bool good = isfinite(u) && isfinite(v);
        if(good) {
            if(!any || u < lim[0]) { lim[0] = u; edge[0] = px; }
            if(!any || u > lim[1]) { lim[1] = u; edge[1] = px; }
            if(!any || v < lim[2]) { lim[2] = v; edge[2] = py; }
            if(!any || v > lim[3]) { lim[3] = v; edge[3] = py; }
            any = true;
            if(dots) { mp_obj_t o[3] = { px, py, c }; mp_obj_list_append(l, mp_obj_new_list(3, o)); }
            else if(was) { mp_obj_t o[5] = { x ? x[i - 1] : MP_OBJ_NEW_SMALL_INT(i - 1), y[i - 1], px, py, c }; mp_obj_list_append(l, mp_obj_new_list(5, o)); }
        }
        was = good;
        mpy129_work(1);
    }
    if(!mp_obj_is_true(l)) return true;
    put(g, dots ? MP_QSTR_points : MP_QSTR_lines, l);
    put(g, MP_QSTR_extrem, mp_obj_new_list(4, edge));
    if(mp_obj_equal(of(g, MP_QSTR_win_scaling), MP_OBJ_NEW_QSTR(MP_QSTR_init))) put(g, MP_QSTR_win_scaling, MP_OBJ_NEW_QSTR(MP_QSTR_auto));
    return true;
}
static mp_obj_t plot_call(mp_obj_t self, size_t n, size_t nkw, mp_obj_t const *v)
{
    plot_t *p = MP_OBJ_TO_PTR(self);
    mp_obj_t *a = m_new(mp_obj_t, n + 2 * nkw + 1);
    bool any = false;
    for(size_t i = 0; i < n + 2 * nkw; i++) {
        a[i] = v[i];
        if(IS_ARR(v[i])) { any = true; a[i] = np_list(ARR(v[i])); }
    }
    if(any && (p->name == MP_QSTR_plot || p->name == MP_QSTR_scatter) && straight(p, n, nkw, a)) return mp_const_none;
    return mp_call_function_n_kw(p->was, n, nkw, a);
}
static MP_DEFINE_CONST_OBJ_TYPE(plot_type, MP_QSTR_function, MP_TYPE_FLAG_BUILTIN_FUN, call, plot_call, print, np_fun_print);
/* pyplot's functions through these, in pyplot and in every script that has them from it already (from matplotlib.pyplot import *) */
void mpnp_pyplot(void)
{
    static uint16_t const names[] = { MP_QSTR_plot, MP_QSTR_scatter, MP_QSTR_bar, MP_QSTR_hist, MP_QSTR_axis, MP_QSTR_text, MP_QSTR_arrow };
    mp_map_t *all = &MP_STATE_VM(mp_loaded_modules_dict).map;
    mp_map_elem_t *m = mp_map_lookup(all, mp_obj_new_str("matplotlib.pyplot", 17), MP_MAP_LOOKUP);
    if(!m) return;
    mp_obj_dict_t *g = mp_obj_module_get_globals(m->value);
    if(g->map.is_fixed || !mp_map_lookup(&g->map, MP_OBJ_NEW_QSTR(MP_QSTR_COLOR_DECO_CHAR), MP_MAP_LOOKUP)) return;      /* (somebody's own pyplot.py) */
    for(unsigned i = 0; i < sizeof names / sizeof *names; i++) {
        mp_map_elem_t *e = mp_map_lookup(&g->map, MP_OBJ_NEW_QSTR(names[i]), MP_MAP_LOOKUP);
        if(!e || mp_obj_is_type(e->value, &plot_type)) continue;
        plot_t *p = mp_obj_malloc(plot_t, &plot_type);
        p->was = e->value;
        p->g = g;
        p->name = names[i];
        for(size_t j = 0; j <= all->alloc; j++) {
            mp_obj_dict_t *d;
            if(j == all->alloc) d = mp_globals_get();
            else if(!mp_map_slot_is_filled(all, j) || !mp_obj_is_type(all->table[j].value, &mp_type_module)) continue;
            else d = mp_obj_module_get_globals(all->table[j].value);
            if(d->map.is_fixed || d == g) continue;
            for(size_t k = 0; k < d->map.alloc; k++) if(mp_map_slot_is_filled(&d->map, k) && d->map.table[k].value == p->was) d->map.table[k].value = MP_OBJ_FROM_PTR(p);
        }
        /* (its own bar and hist go on calling the plain one, with lists) */
        e->value = MP_OBJ_FROM_PTR(p);
    }
}

//--- from the interpreter (port.c) ---------------------------------------------------------------------------------------------

void np_rand_reset(void);
mp_obj_type_t const *mpnp_begin(void)       /* the first import of this run */
{
    np_rand_reset();
    return &np_arr_type;
}
mp_obj_t mpnp_module(void) { return MP_OBJ_FROM_PTR(&numpy_mod); }
/* what numpy's numbers can do and Python's own can't: np.mean(x).round(2), a.sum().item() */
void mpnp_attr(mp_obj_t o, qstr q, mp_obj_t *dest)
{
    if(np_scalar_dt(o) < 0) return;
    o = OBJ(np_array(o, -1));
    arr_attr(o, q, dest);
    if(dest[1] != MP_OBJ_SENTINEL) return;
    dest[1] = MP_OBJ_NULL;
    mp_map_elem_t *e = mp_map_lookup((mp_map_t *)&arr_dict.map, MP_OBJ_NEW_QSTR(q), MP_MAP_LOOKUP);
    if(e) mp_convert_member_lookup(o, &np_arr_type, e->value, dest);
}
mp_obj_t mpnp_round(size_t n, mp_obj_t const *v) { mp_obj_t a[2] = { v[0], n > 1 ? v[1] : MP_OBJ_NULL }; return npo_round.fn(a); }
