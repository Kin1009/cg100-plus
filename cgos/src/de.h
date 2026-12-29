/* CG100+ (V210DE): Slope Field: differential equations drawn. A part of its own (CGDIFF.CGP), opened from Equation >
   Differential Equation and from HOME's search.
   de_num.c: the equations worked out in numbers (no screen in it), de.c: Setup, the record and the examples,
   de_graph.c: the graph and its tools, de_table.c: the numerical methods. */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "math2d.h"

#define DE_MAX 3                        /* equations at most */

//--- de_num.c -------------------------------------------------------------------------------
/* A right-hand side as a short program for a stack of doubles. Variable 0 is x (first and second order) or the time T,
   1 to 3 what is solved for */
#define DE_OPS 160
#define DE_NUMS 40
typedef struct { uint8_t op[DE_OPS][2]; double num[DE_NUMS]; uint8_t n, k; uint8_t uses; uint32_t letters; } de_prog_t;
enum { DE_FIRST, DE_SECOND, DE_TWO, DE_THREE };         /* what is solved */
extern double de_let[26];               /* the letters' values */

typedef struct {
    int kind, n;                        /* n: how many unknowns (Second Order: y and D) */
    de_prog_t f[DE_MAX];
    de_prog_t jac[4];                   /* two unknowns: the four partial derivatives, for the equilibrium points */
    bool has_jac;
} de_sys_t;
enum { DE_OK, DE_SYNTAX, DE_LONG, DE_MEMORY, DE_LETTER };
/* the typed right-hand sides (m2_to_ascii); Second Order has one. The error, and which one it is in */
int de_compile(de_sys_t *s, int kind, char const *const *ascii, int *bad);
double de_run1(de_prog_t const *p, double t, double const *y);
void de_slope(de_sys_t const *s, double t, double const *y, double *f);
static inline bool de_autonomous(de_sys_t const *s) { for(int i = 0; i < s->n; i++) if(s->f[i].uses & 1) return false; return true; }

/* A solution from its start one way: Dormand and Prince's 5(4) pair, the step chosen for the error */
enum { DE_GOING, DE_END, DE_INF, DE_STEEP, DE_NONE, DE_STIFF, DE_BIG, DE_NOMEM };
typedef struct {
    int n, cap, stop;                   /* points kept, room, why it ended */
    double *p;                          /* each: t, y[], y'[] */
    double end, range;                  /* where it is to end; what the longest step is taken from */
    double t, h, y[DE_MAX], f[DE_MAX], tol[DE_MAX];
    int steps;
    double near, rate;                  /* how large it was when the steps got tiny: at a pole it grows on from there; and y'/y a little
                                           later: at a pole that grows too (where it stays the same it is only a fast exponential) */
    double at;                          /* where it stopped */
} de_path_t;
#define DE_STEPS 6000
void de_start(de_sys_t const *s, de_path_t *p, double t, double const *y, double end, double range);
bool de_go(de_sys_t const *s, de_path_t *p, int steps);         /* some more steps; false: it has ended */
void de_path_free(de_path_t *p);
static inline double *de_node(de_sys_t const *s, de_path_t const *p, int i) { return p->p + i * (1 + 2 * s->n); }
bool de_at(de_sys_t const *s, de_path_t const *p, double t, double *y);        /* the solution at t; false: it doesn't get there */

/* Equilibrium points of two unknowns in a window */
enum { DE_SADDLE, DE_NODE_IN, DE_NODE_OUT, DE_SPIRAL_IN, DE_SPIRAL_OUT, DE_CENTRE, DE_UNSURE };
typedef struct { double x, y, tr, det; int type; } de_point_t;
int de_points(de_sys_t const *s, double const *win, de_point_t *p, int max);
extern char const *const de_point_name[7];

/* The methods of a table (DE_SECDER: Second Order's) */
enum { DE_EULER, DE_HEUN, DE_MID, DE_RK4, DE_SECDER };
void de_table(de_sys_t const *s, int m, double x, double y0, double d0, double h, int n, double *y, double *k);
bool de_compile_tree(de_prog_t *p, int kind, uint16_t tree);        /* a cx */

//--- de.c: what is typed --------------------------------------------------------------------
#define DE_STARTS 8
typedef struct {
    expr_t *eq[DE_MAX], *t0, *end, *st[DE_STARTS][DE_MAX];      /* the equations; where the time starts and ends; the starting points */
    int nst;
} de_in_t;
extern int de_kind;                     /* DE_FIRST ... */
extern de_in_t de_in[4];                /* each kind keeps its own */
static inline int de_width(int kind) { return kind == DE_THREE ? 3 : 2; }        /* the numbers of a starting point */
bool de_text(char const *ascii, expr_t *e);         /* a number or a formula written with the keys' letters */
void de_plain(double v, char *t, int size);          /* never with an exponent: the symbolic maths reads e as a number */
void de_num_text(double v, char *out, int size);    /* six figures: what the curves are good for */
void de_pack(void);                     /* the record (VA_APP_DIFF) */
bool de_ready(void (*behind)(void));    /* read into numbers; false: it has said why not */
void de_draw_setup(void);
extern bool de_home;                    /* HOME was pressed */
bool de_open(int what, void (*behind)(void));       /* what: a line of the search; true: HOME */
enum { DEW_LAST, DEW_FIRST, DEW_PHASE, DEW_EXAMPLES };

//--- de_graph.c -----------------------------------------------------------------------------
extern de_sys_t de_sys;                 /* the equations as they were read */
typedef struct { double t, y[DE_MAX]; de_path_t p[2]; } de_curve_t;     /* a start, and its curve to the right and to the left */
extern de_curve_t de_cv[DE_STARTS];
extern int de_ncv;
extern double de_t0, de_t1;             /* the time the curves of the other kinds cover */
void de_graph_new(bool fit);            /* de_sys and the starts are new; fit: a window that shows them */
void de_graph_free(void);
bool de_letters_moved(void);            /* de_let brought up to date; true: one had another value */
void de_line_up(double a, double b);    /* every curve worked out from a to b (First Order), or its whole time */
void de_graph_tab(void);                /* its keys, until Setup or HOME */
void de_window(int view, double *w, bool set);      /* the View Windows, for the record and the examples */
extern int de_view;                     /* 0: against x or the time, 1: the phase plane */
char const *de_name(int kind, int i);   /* the unknowns: y, dy/dx; x, y, z */

//--- de_exact.c: the exact solution beside a curve --------------------------------------------
extern int de_ex;                       /* the curve it goes with, or -1: none */
void de_ex_drop(void);
bool de_exact(int i, bool show, void (*behind)(void));      /* find curve i's; show: its Working, or that there is none */
bool de_exact_at(double t, double *y);  /* its value (Second Order: and dy/dx); false: only an equation with y in it */
void de_rows_view(char const *title, expr_t *top, expr_t **rows, int n);        /* the Working viewer; frees them */

//--- de_table.c: the numerical methods --------------------------------------------------------
extern int de_method_on;                /* the method and the step: kept in the record */
extern double de_h;
void de_table_run(int i, void (*behind)(void));     /* from curve i's start */
