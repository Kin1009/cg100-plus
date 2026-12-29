/* CG100+ (V210NUMPY): numpy for the + 's Python (MicroPython 1.29, cgos/mpy129). A part of its own, CGNUMPY.CGP, opened by the
   first import numpy or scipy (np_mod.c). What it has and has not: docs/PYTHON.md.
   np_core.c  the array: its types, making one, indexing, copying     np_ops.c   what goes element by element, and along an axis
   np_print.c an array as numpy prints it                             np_fun.c   the functions that put arrays together, sort, search ...
   np_lin.c   linalg, polyfit, polyval                                np_rand.c  rand, randint
   np_mod.c   the modules' tables, and pyplot with arrays
   A part has no variables with a value at the start: tables are const, the rest begins as 0. */
#ifndef CG_NP_H
#define CG_NP_H
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#ifndef M_PI                            /* (fxlibc has none) */
#define M_PI 3.14159265358979323846
#define M_E 2.7182818284590452354
#define M_SQRT1_2 0.70710678118654752440
#define M_LN2 0.69314718055994530942
#define M_LN10 2.30258509299404568402
#endif
#include <string.h>
#include "py/builtin.h"
#include "py/runtime.h"
#include "py/objint.h"
#include "py/objstr.h"
#include "py/objlist.h"
#include "py/objtuple.h"

typedef long long i64;
typedef struct { double re, im; } cpx;
enum { T_BOOL, T_I8, T_U8, T_I16, T_U16, T_I32, T_U32, T_I64, T_F32, T_F64, T_C128, T_N };
/* what a type is reckoned in: whole numbers as i64, decimals as double, complex. np_load and np_store go between them and an array */
enum { K_I, K_F, K_C };
#define ND 4            /* dimensions at most */
#define CH 64           /* elements at a time through np_load and np_store */

typedef struct {
    mp_obj_base_t base;
    uint8_t dt, nd;
    int n;              /* all its elements */
    int sh[ND], st[ND]; /* the shape, and bytes from one to the next in each */
    char *p;            /* the first element; */
    void *own;          /* the start of the block it lies in, which keeps that alive (a slice shares its array's) */
} arr_t;
typedef struct { mp_obj_base_t base; uint8_t dt, cls; } dtype_t;        /* a.dtype; cls: np.float64, which can be called */

extern mp_obj_type_t const np_arr_type, np_dtype_type, np_fun_type, np_linerr_type;
extern uint8_t const np_size[T_N], np_kind[T_N];
extern dtype_t const np_dtypes[2][T_N];

/* a function of numpy's: its arguments by name, one table row each. As a method of an array too: the first one is the array */
typedef struct {
    mp_obj_base_t base;
    uint16_t name;
    uint8_t kind, op, req, cnt;         /* kind: 0 fn(a), 1 np_unary(op, a), 2 np_binary(op, a, b) */
    uint16_t const *q;
    mp_obj_t (*fn)(mp_obj_t *a);        /* what was not given is MP_OBJ_NULL */
} npfun_t;
#define NPQ(x) MP_QSTR_##x
#define NPF(id, qname, req_, ...) \
    static mp_obj_t npf_##id(mp_obj_t *a); static uint16_t const npq_##id[] = { __VA_ARGS__ }; \
    npfun_t const npo_##id = { { &np_fun_type }, qname, 0, 0, req_, sizeof npq_##id / 2, npq_##id, npf_##id }; \
    static mp_obj_t npf_##id(mp_obj_t *a)
#define NPX(id) extern npfun_t const npo_##id
#define NPARGS 8

#define IS_ARR(o) mp_obj_is_type(o, &np_arr_type)
#define ARR(o) ((arr_t *)MP_OBJ_TO_PTR(o))
#define OBJ(a) MP_OBJ_FROM_PTR(a)
#define GIVEN(o) ((o) != MP_OBJ_NULL && (o) != mp_const_none)
#define DT(o) (GIVEN(o) ? np_dt_of(o) : -1)
#define YES(o, or_) ((o) != MP_OBJ_NULL ? mp_obj_is_true(o) : (or_))

//--- np_core.c
void np_tick(int n);                                    /* n elements were worked on: AC is looked at now and then */
arr_t *np_new(int dt, int nd, int const *sh);           /* not cleared */
arr_t *np_new1(int dt, int n);
arr_t *np_new2(int dt, int r, int c);
arr_t *np_like(arr_t const *a, int dt);
arr_t *np_view(arr_t const *a);
arr_t *np_array(mp_obj_t o, int dt);                    /* any object as an array (itself if it is one of that type); dt -1: its own */
arr_t *np_copy_as(arr_t const *a, int dt);              /* always a new one, in order */
arr_t *np_flat(arr_t *a, int dt);                       /* in order, one block, type dt (-1: its own): itself if it is so */
bool np_ordered(arr_t const *a);
void np_put(arr_t *to, arr_t const *from);              /* from is stretched to to's shape */
arr_t *np_stretch(arr_t const *a, int nd, int const *sh);       /* a view; an error if it doesn't go */
int np_shapes(arr_t const *a, arr_t const *b, int *sh); /* the shape of both together: its dimensions */
void np_load(int dt, char const *p, int st, int n, int k, void *out);
void np_store(int dt, char *p, int st, int n, int k, void const *in);
mp_obj_t np_get(int dt, char const *p);
void np_set(int dt, char *p, mp_obj_t v);
mp_obj_t np_ret(arr_t *a);                              /* the array, or with no dimension left the number in it */
int np_promote(int a, int b);
int np_dt_of(mp_obj_t o);                               /* dtype=... */
int np_scalar_dt(mp_obj_t o);                           /* of a number; -1: it is none */
int np_axis(mp_obj_t o, int nd);
int np_shape_arg(mp_obj_t o, int *sh);
i64 np_i64(mp_obj_t o);
double np_f64(mp_obj_t o);
int np_len(mp_obj_t o);
arr_t *np_reshape(arr_t *a, int nd, int *sh);
arr_t *np_swap(arr_t *a, int x, int y);
arr_t *np_at(arr_t const *a, int axis, int i);          /* a view without that axis */
mp_obj_t np_subscr(mp_obj_t self, mp_obj_t index, mp_obj_t value);
mp_obj_t np_iter(mp_obj_t self, mp_obj_iter_buf_t *buf);
int np_shape_text(char *t, int nd, int const *sh);
mp_obj_t np_list(arr_t const *a);
arr_t *np_nonzero1(arr_t *a);                           /* where a (flat) is not 0 */
NORETURN void np_no(mp_obj_type_t const *type, char const *fmt, ...);
#define VALUE(...) np_no(&mp_type_ValueError, __VA_ARGS__)
#define TYPE(...) np_no(&mp_type_TypeError, __VA_ARGS__)
mp_obj_t np_tuple(int n, ...);

/* one loop over up to 3 arrays of one shape, the longest runs first: for(np_it_t t = np_it(...); t.more; np_next(&t)) t.n elements from t.p[k], t.s[k] apart */
typedef struct { bool more; int nd, na, n, sh[ND], st[3][ND], at[ND], s[3]; char *p[3]; } np_it_t;
np_it_t np_it(int nd, int const *sh, int na, arr_t const *a, arr_t const *b, arr_t const *c);
void np_next(np_it_t *t);

//--- np_ops.c
enum { B_ADD, B_SUB, B_MUL, B_DIV, B_FDIV, B_MOD, B_POW, B_MAX, B_MIN, B_LT, B_GT, B_EQ, B_LE, B_GE, B_NE,
    B_AND, B_OR, B_XOR, B_SHL, B_SHR, B_ATAN2, };
enum { U_NEG, U_POS, U_ABS, U_FLOOR, U_CEIL, U_RINT, U_INVERT, U_LNOT, U_ISNAN, U_ISINF, U_ISFINITE, U_REAL, U_IMAG,
    U_FIRST_F, U_SIN = U_FIRST_F, U_COS, U_TAN, U_ASIN, U_ACOS, U_ATAN, U_SINH, U_COSH, U_TANH, U_ASINH, U_ACOSH, U_ATANH, U_EXP, U_EXPM1, U_LOG, U_LOG2,
    U_LOG10, U_SQRT, U_DEG, U_RAD };
mp_obj_t np_unary(int op, mp_obj_t a);
mp_obj_t np_binary(int op, mp_obj_t a, mp_obj_t b);     /* MP_OBJ_NULL: one is no number and no array */
mp_obj_t np_mp_binary(mp_binary_op_t op, mp_obj_t l, mp_obj_t r);
mp_obj_t np_mp_unary(mp_unary_op_t op, mp_obj_t a);
arr_t *np_un(int op, arr_t *a);
arr_t *np_bin(int op, arr_t *a, arr_t *b);
double np_sum(double const *p, int n);
/* fn for every line along the axis (none: all of it as one): in: n of kind k, one after another; out: nout of outdt's kind; nout -1: one number, the axis goes */
typedef void np_line_t(void *in, int n, void *out, void *ctx);
arr_t *np_lines(arr_t *a, mp_obj_t axis, bool keep, int k, int outdt, int nout, np_line_t *fn, void *ctx);
void np_sort_line(int k, void *v, int n, int *order);   /* order: NULL, or 0 to n-1, moved along */

//--- np_print.c, np_lin.c
void np_print(mp_print_t const *print, mp_obj_t o, mp_print_kind_t kind);
void np_dtype_print(mp_print_t const *print, mp_obj_t o, mp_print_kind_t kind);
mp_obj_t np_matmul(mp_obj_t a, mp_obj_t b);
bool np_lu(double *a, int n, int *perm, int *sign);     /* in place; false: singular */
void np_lu_solve(double const *lu, int n, int const *perm, double *b, int m);
#endif
