/* CG100+ (V210DE): Slope Field: the exact solution through a starting point, where the symbolic maths has one (cas_ode.c, by the
   commands the Equation app's forms use), with its Working. What it gives is only drawn, or put in a table, after it has been
   held against the curve worked out in numbers: a root of the wrong sign or another branch is no answer to this start. */
#include "de.h"
#include "cas.h"
#include "eval.h"
#include "gt.h"
#include "os.h"
#include "settings.h"
#include "vars.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int de_ex = -1;
static de_prog_t ex[2], left;           /* the solution (Second Order: and its slope; Two Equations: x and y); left: H(y) of H(y) = G(x) */
static bool explicit;

void de_ex_drop(void) { if(de_ex >= 0) gt_data_key++; de_ex = -1; }

void de_plain(double v, char *t, int size)
{
    snprintf(t, size, "%.12f", v);
    int n = strlen(t);
    while(n && t[n - 1] == '0') t[--n] = 0;
    if(n && t[n - 1] == '.') t[--n] = 0;
}
/* a formula with its letters' values in their places; false: too long */
static bool filled(expr_t const *e, uint32_t letters, char *out, int size)
{
    char a[300], v[40];
    m2_to_ascii(e, a, sizeof a);
    int n = 0;
    for(int i = 0; a[i]; i++) {
        int k = a[i] - 'A', len;
        if(k >= 0 && k < 26 && letters >> k & 1 && strncmp(a + i, "Ans", 3) && strncmp(a + i, "Abs(", 4)) { v[0] = '('; de_plain(vars_alpha_d(k), v + 1, 32); strcat(v, ")"); }
        else { v[0] = a[i]; v[1] = 0; }
        len = strlen(v);
        if(n + len + 1 > size) return false;
        memcpy(out + n, v, len + 1);
        n += len;
    }
    return n > 0;
}
static bool tree_text(cx v, char *out, int size)
{
    expr_t *e = v && !cas_error ? m2_new(NULL, 0, false) : NULL;
    if(!e) return false;
    cas_show(v, e);
    m2_to_ascii(e, out, size);
    m2_free(e);
    return true;
}
/* the numbers in front of the unknowns in a linear right-hand side, and what is left; false: it isn't linear with fixed numbers */
static bool linear(char const *f, int s1, int s2, char co[3][160])
{
    cas_reset();
    cx e = cas_parse(f);
    if(!e || cas_error) return false;
    cx p = cas_simplify(cas_diff(e, s1)), q = cas_simplify(cas_diff(e, s2));
    if(!p || !q || cas_error) return false;
    cx rest = cas_simplify(cas_expand(c_sub(e, c_add(c_mul(p, c_sym(s1)), c_mul(q, c_sym(s2))))));
    double z = cas_eval(c_add(p, q), NULL);     /* (NAN with any letter in them) */
    return rest && !cas_error && isfinite(z) && c_free_of(rest, s1) && c_free_of(rest, s2)
        && tree_text(p, co[0], 160) && tree_text(q, co[1], 160) && tree_text(rest, co[2], 160);
}

/* the command that solves curve i, or false: there is no method for one like it */
static bool command(int i, char *cmd, int size)
{
    de_in_t const *d = &de_in[de_sys.kind];
    char f[2][400], co[2][3][160], a[2][120];
    uint32_t let = 0;
    for(int k = 0; k < de_sys.n; k++) let |= de_sys.f[k].letters;
    if(!filled(d->eq[0], let, f[0], sizeof f[0])) return false;
    /* the start as it was typed: 1/3 stays 1/3 */
    if(i >= d->nst) return false;
    for(int j = 0; j < 2; j++) if(!d->st[i][j] || !filled(d->st[i][j], ~0u, a[j], sizeof a[j])) return false;
    if(de_sys.kind == DE_FIRST) return snprintf(cmd, size, "dsolve(%s,%s,%s)", f[0], a[0], a[1]) < size;
    if(de_t0) return false;                 /* (these are from x=0 or T=0) */
    if(de_sys.kind == DE_SECOND) {
        if(!linear(f[0], 'D' - 'A', 'Y' - 'A', co[0])) return false;
        return snprintf(cmd, size, "dsolve2(1,-(%s),-(%s),%s,%s,%s)", co[0][0], co[0][1], co[0][2], a[0], a[1]) < size;
    }
    if(de_sys.kind != DE_TWO || !filled(d->eq[1], let, f[1], sizeof f[1])) return false;
    for(int k = 0; k < 2; k++) if(!linear(f[k], S_X, 'Y' - 'A', co[k]) || strcmp(co[k][2], "0")) return false;
    return snprintf(cmd, size, "dsolvesys(%s,%s,%s,%s,%s,%s)", co[0][0], co[0][1], co[1][0], co[1][1], a[0], a[1]) < size;
}

/* the answer's tree into programs */
static bool take(cx r)
{
    if(!r) return false;
    int kind = de_sys.kind;
    if(c_type(r) == C_LIST || kind == DE_TWO) {
        if(kind != DE_TWO || c_type(r) != C_LIST) return false;
        bool have[2] = { false, false };
        for(int i = 0; i < c_n(r); i++) {
            cx e = c_arg(r, i);
            if(c_type(e) != C_REL || c_type(c_arg(e, 0)) != C_SYM) continue;
            int k = c_kind(c_arg(e, 0)) - S_F0;     /* x=, y= (cas_dsolvesys names them so) */
            if(k == 0 || k == 1) have[k] = de_compile_tree(&ex[k], kind, c_arg(e, 1)) && !(ex[k].uses & 6);
        }
        explicit = true;
        return have[0] && have[1];
    }
    if(c_type(r) != C_REL || c_kind(r) != R_EQ) return false;
    cx l = c_arg(r, 0), g = c_arg(r, 1);
    if(!de_compile_tree(&ex[0], kind, g)) return false;
    explicit = c_type(l) == C_SYM && c_kind(l) == 'Y' - 'A' && !(ex[0].uses & 2);
    if(!explicit) return kind == DE_FIRST && de_compile_tree(&left, kind, l);
    if(kind == DE_SECOND) {
        cx dg = cas_diff(g, S_X);
        return dg && !cas_error && de_compile_tree(&ex[1], kind, dg);
    }
    return true;
}
/* does it go through the curve worked out in numbers, all along it? */
static bool agrees(int i)
{
    de_curve_t const *c = &de_cv[i];
    int looked = 0;
    for(int k = 0; k < 2; k++) {
        de_path_t const *p = &c->p[k];
        for(int q = 0; q < p->n; q += p->n / 10 + 1) {
            double const *d = de_node(&de_sys, p, q);
            /* (at the end of one that went to infinity the last digits of x are all that counts) */
            if(p->stop > DE_END && fabs(d[0] - p->at) < 0.01 * p->range) break;
            for(int j = 0; j < de_sys.n; j++) {
                double want = d[1 + j], v = de_run1(&ex[explicit ? j : 0], d[0], d + 1);
                if(!explicit) want = de_run1(&left, d[0], d + 1);
                double big = 1 + fabs(want);
                for(int m = 0; m < de_sys.n; m++) big = fmax(big, fabs(d[1 + m]));
                if(!(fabs(v - want) <= 2e-5 * big)) return false;
            }
            looked++;
        }
    }
    return looked > 0;
}

void de_rows_view(char const *title, expr_t *top, expr_t **rows, int n)
{
    extern void working_view(expr_t const *q, expr_t *const *work, int nwork);
    extern char working_title[48];
    snprintf(working_title, 48, "Working: %s", title);
    int was = ev_angle;
    ev_angle = ANGLE_RAD;               /* (the status bar says so: that is how it was worked out) */
    if(top) working_view(top, rows, n);
    ev_angle = was;
    working_title[0] = 0;
    m2_free(top);
    for(int i = 0; i < n; i++) m2_free(rows[i]);
}

bool de_exact(int i, bool show, void (*behind)(void))
{
    char cmd[900];
    if(i >= de_ncv) return false;
    de_ex_drop();
    bool ok = command(i, cmd, sizeof cmd);
    expr_t *out = ok ? m2_new(NULL, 0, false) : NULL, **rows = NULL;
    int n = 0, code = EV_SYNTAX, was = ev_angle;
    if(out) {
        cas_keep_ans = true;
        ev_angle = ANGLE_RAD;
        cas_show_lower = !(set_v[SI_LOWER] == 0);
        ok = cas_line(cmd, out, &code) && code == EV_OK;
        cas_show_lower = false;
        ev_angle = was;
        cas_keep_ans = false;
        rows = cas_work_rows; n = cas_work_nrows;
        cas_work_rows = NULL; cas_work_nrows = 0;
        ok = ok && take(cas_last) && agrees(i);
        cas_reset();
    }
    if(ok && explicit) { de_ex = i; gt_data_key++; }
    if(ok && show) { de_rows_view("Exact Solution", out, rows, n); free(rows); return true; }
    m2_free(out);
    for(int k = 0; k < n; k++) m2_free(rows[k]);
    free(rows);
    if(show) popup_message("No exact solution", "found for this one", behind);
    return ok && explicit;
}

bool de_exact_at(double t, double *y)
{
    if(de_ex < 0) return false;
    for(int j = 0; j < de_sys.n; j++) y[j] = de_run1(&ex[j], t, y);
    return isfinite(y[0]);
}
