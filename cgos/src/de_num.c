/* CG100+ (V210DE): differential equations in numbers: what was typed as a short program, the solution curves, the
   equilibrium points and the steps of the methods. No screen here (de.h).

   Every curve is Dormand and Prince's 5(4) pair with the step chosen for an error of 1e-8 a step, and never longer than a
   hundredth of the range. It never goes over a pole: near one no step is good enough, and the reason it stopped is kept. */
#include "de.h"
#include "cas.h"
#include "os.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

double de_let[26];

enum { O_NUM, O_VAR, O_LET, O_ADD, O_MUL, O_POW, O_POWI, O_ROOT, O_SQRT, O_INV, O_NEG, O_FN = 32 };
#define STACK 24

//--- the program ----------------------------------------------------------------------------

static int bad_why, deep;
static void emit(de_prog_t *p, int op, int a)
{
    if(p->n >= DE_OPS) { bad_why = DE_LONG; return; }
    p->op[p->n][0] = op; p->op[p->n][1] = a;
    p->n++;
}
static void emit_num(de_prog_t *p, double v)
{
    if(p->k >= DE_NUMS) { bad_why = DE_LONG; return; }
    p->num[p->k] = v;
    emit(p, O_NUM, p->k++);
}
/* which variable a symbol is, or -1 */
static int var_of(int kind, int s)
{
    if(s == S_X || s == 'X' - 'A') return kind >= DE_TWO ? 1 : 0;
    if(s == 'Y' - 'A') return kind >= DE_TWO ? 2 : 1;
    if(s == 'T' - 'A' && kind >= DE_TWO) return 0;
    if(s == 'Z' - 'A' && kind == DE_THREE) return 3;
    if(s == 'D' - 'A' && kind == DE_SECOND) return 2;
    return -1;
}
/* the value of a goes on the stack, which holds at values already */
static void comp(de_prog_t *p, int kind, cx a, int at)
{
    if(bad_why) return;
    if(at >= STACK - 1 || deep > 60) { bad_why = DE_LONG; return; }
    deep++;
    int64_t u, v;
    switch(c_type(a)) {
    case C_NUM: case C_FLT: emit_num(p, c_float(a)); break;
    case C_SYM: {
        int s = c_kind(a), w = var_of(kind, s);
        if(w >= 0) { emit(p, O_VAR, w); p->uses |= 1 << w; }
        else if(s < 26) { emit(p, O_LET, s); p->letters |= 1u << s; }
        else if(s == S_PI) emit_num(p, 3.14159265358979323846);
        else if(s == S_E) emit_num(p, 2.71828182845904523536);
        else bad_why = DE_LETTER;
        break; }
    case C_ADD: case C_MUL:
        for(int i = 0; i < c_n(a); i++) {
            if(i == 0 && c_type(a) == C_MUL && c_is(c_arg(a, 0), -1) && c_n(a) > 1) {       /* -(...) */
                comp(p, kind, c_arg(a, 1), at);
                emit(p, O_NEG, 0);
                i = 1;
                continue;
            }
            comp(p, kind, c_arg(a, i), at + (i > 0));
            if(i) emit(p, c_type(a) == C_ADD ? O_ADD : O_MUL, 0);
        }
        break;
    case C_POW: {
        cx e = c_arg(a, 1);
        if(c_type(c_arg(a, 0)) == C_SYM && c_kind(c_arg(a, 0)) == S_E) { comp(p, kind, e, at); emit(p, O_FN + F_COUNT, 0); break; }
        comp(p, kind, c_arg(a, 0), at);
        if(c_rational(e, &u, &v)) {
            if(v == 1 && u == -1) { emit(p, O_INV, 0); break; }
            if(v == 1 && u > -60 && u < 60) { emit(p, O_POWI, (int)u + 64); break; }
            if(v == 2 && u == 1) { emit(p, O_SQRT, 0); break; }
            /* an odd root of a negative number is real (cas_eval) */
            if(v % 2 == 1) { emit_num(p, c_float(e)); emit(p, O_ROOT, u % 2 ? 1 : 0); break; }
        }
        comp(p, kind, e, at + 1);
        emit(p, O_POW, 0);
        break; }
    case C_FN: comp(p, kind, c_arg(a, 0), at); emit(p, O_FN + c_kind(a), 0); break;
    default: bad_why = DE_SYNTAX;
    }
    deep--;
}

int de_compile(de_sys_t *s, int kind, char const *const *ascii, int *bad)
{
    static cx tree[2];
    memset(s, 0, sizeof *s);
    s->kind = kind;
    s->n = kind == DE_FIRST ? 1 : kind == DE_THREE ? 3 : 2;
    int typed = kind == DE_SECOND ? 1 : s->n;
    *bad = 0;
    cas_reset();
    /* sin and cos are of radians in a differential equation, whatever the setting */
    int unit = cas_angle_unit;
    cas_angle_unit = 0;
    int why = DE_OK;
    if(kind == DE_SECOND) { emit(&s->f[0], O_VAR, 2); s->f[0].uses = 4; }
    for(int i = 0; i < typed && !why; i++) {
        *bad = i;
        cx e = cas_parse(ascii[i]);
        bad_why = deep = 0;
        if(!e || cas_error || c_type(e) >= C_REL) { why = cas_error == CAS_MEMORY ? DE_MEMORY : DE_SYNTAX; break; }
        comp(&s->f[kind == DE_SECOND ? 1 : i], kind, e, 0);
        why = bad_why;
        if(i < 2) tree[i] = e;
    }
    if(!why && s->n == 2 && de_autonomous(s)) {
        s->has_jac = true;
        int sym[2] = { kind == DE_SECOND ? 'Y' - 'A' : S_X, kind == DE_SECOND ? 'D' - 'A' : 'Y' - 'A' };
        for(int i = 0; i < 4 && s->has_jac; i++) {
            cx d;
            if(kind == DE_SECOND && i < 2) d = c_int(i);
            else d = cas_diff(tree[kind == DE_SECOND ? 0 : i >> 1], sym[i & 1]);
            bad_why = deep = 0;
            if(!d || cas_error) s->has_jac = false;
            else comp(&s->jac[i], kind, d, 0);
            if(bad_why) s->has_jac = false;
        }
    }
    cas_angle_unit = unit;
    cas_reset();
    return why;
}

static double powi(double b, int n)
{
    int m = n < 0 ? -n : n;
    double r = 1;
    for(; m; m >>= 1, b *= b) if(m & 1) r *= b;
    return n < 0 ? 1 / r : r;
}
static double fn(int f, double x)
{
    switch(f) {
    case F_SIN: return sin(x); case F_COS: return cos(x); case F_TAN: return tan(x);
    case F_ASIN: return asin(x); case F_ACOS: return acos(x); case F_ATAN: return atan(x);
    case F_SINH: return sinh(x); case F_COSH: return cosh(x); case F_TANH: return tanh(x);
    case F_ASINH: return asinh(x); case F_ACOSH: return acosh(x); case F_ATANH: return atanh(x);
    case F_LN: return log(x); case F_ABS: return fabs(x); case F_FACT: return tgamma(x + 1);
    case F_COUNT: return exp(x);
    }
    return NAN;
}

double de_run1(de_prog_t const *p, double t, double const *y)
{
    double st[STACK + 1];
    int n = 0;
    for(int i = 0; i < p->n; i++) {
        int op = p->op[i][0], a = p->op[i][1];
        switch(op) {
        case O_NUM: st[n++] = p->num[a]; break;
        case O_VAR: st[n++] = a ? y[a - 1] : t; break;
        case O_LET: st[n++] = de_let[a]; break;
        case O_ADD: n--; st[n - 1] += st[n]; break;
        case O_MUL: n--; st[n - 1] *= st[n]; break;
        case O_POW: n--; st[n - 1] = pow(st[n - 1], st[n]); break;
        case O_ROOT: { n--; double b = st[n - 1], v = pow(fabs(b), st[n]); st[n - 1] = b < 0 && a ? -v : v; break; }
        case O_POWI: st[n - 1] = powi(st[n - 1], a - 64); break;
        case O_SQRT: st[n - 1] = st[n - 1] < 0 ? NAN : sqrt(st[n - 1]); break;
        case O_INV: st[n - 1] = 1 / st[n - 1]; break;
        case O_NEG: st[n - 1] = -st[n - 1]; break;
        default: st[n - 1] = fn(op - O_FN, st[n - 1]);
        }
    }
    return n ? st[0] : 0;
}

void de_slope(de_sys_t const *s, double t, double const *y, double *f)
{
    for(int i = 0; i < s->n; i++) f[i] = de_run1(&s->f[i], t, y);
}
static bool good(double const *v, int n) { for(int i = 0; i < n; i++) if(!isfinite(v[i])) return false; return true; }

//--- a solution -----------------------------------------------------------------------------

/* One step of h from (t, y), f its slope there: the new point, its slope, and the error over what is allowed; < 0: no value */
static double dopri(de_sys_t const *s, double t, double const *y, double const *f, double h, double const *tol, double *yn, double *fn1)
{
    static double const a[6][6] = {
        { 1 / 5. },
        { 3 / 40., 9 / 40. },
        { 44 / 45., -56 / 15., 32 / 9. },
        { 19372 / 6561., -25360 / 2187., 64448 / 6561., -212 / 729. },
        { 9017 / 3168., -355 / 33., 46732 / 5247., 49 / 176., -5103 / 18656. },
        { 35 / 384., 0, 500 / 1113., 125 / 192., -2187 / 6784., 11 / 84. } };
    static double const c[6] = { 1 / 5., 3 / 10., 4 / 5., 8 / 9., 1, 1 };
    static double const e[7] = { 71 / 57600., 0, -71 / 16695., 71 / 1920., -17253 / 339200., 22 / 525., -1 / 40. };
    double k[7][DE_MAX];
    int n = s->n;
    memcpy(k[0], f, n * sizeof *f);
    for(int j = 0; j < 6; j++) {
        for(int i = 0; i < n; i++) {
            double v = 0;
            for(int m = 0; m <= j; m++) if(a[j][m]) v += a[j][m] * k[m][i];
            yn[i] = y[i] + h * v;
        }
        de_slope(s, t + c[j] * h, yn, k[j + 1]);
        if(!good(k[j + 1], n) || !good(yn, n)) return -1;
    }
    memcpy(fn1, k[6], n * sizeof *f);
    double worst = 0;
    for(int i = 0; i < n; i++) {
        double v = 0;
        for(int m = 0; m < 7; m++) if(e[m]) v += e[m] * k[m][i];
        double big = fmax(fabs(y[i]), fabs(yn[i])), r = fabs(h * v) / (tol[i] + 1e-8 * big);
        if(!(r <= worst)) worst = r;
    }
    return worst;
}

static bool keep(de_sys_t const *s, de_path_t *p)
{
    int w = 1 + 2 * s->n;
    if(p->n == p->cap) {
        int cap = p->cap ? p->cap * 2 : 128;
        double *q = realloc(p->p, cap * w * sizeof *q);
        if(!q) return false;
        p->p = q; p->cap = cap;
    }
    double *d = p->p + p->n++ * w;
    d[0] = p->t;
    memcpy(d + 1, p->y, s->n * sizeof *d);
    memcpy(d + 1 + s->n, p->f, s->n * sizeof *d);
    return true;
}

void de_start(de_sys_t const *s, de_path_t *p, double t, double const *y, double end, double range)
{
    p->n = p->steps = 0;
    p->near = 0;
    p->stop = DE_GOING;
    p->end = end; p->range = range; p->t = p->at = t;
    double big = 0;
    for(int i = 0; i < s->n; i++) { p->y[i] = y[i]; if(fabs(y[i]) > big) big = fabs(y[i]); }
    for(int i = 0; i < s->n; i++) p->tol[i] = 1e-8 * (big > 0 && big < 1 ? big : 1);
    de_slope(s, t, y, p->f);
    if(!good(p->f, s->n)) { p->stop = DE_NONE; return; }
    p->h = range / 1000;
    if(!keep(s, p)) p->stop = DE_NOMEM;
    else if(t == end) p->stop = DE_END;
}

bool de_go(de_sys_t const *s, de_path_t *p, int steps)
{
    double way = p->end < p->t ? -1 : 1, most = p->range / 100;
    double least = 1e-13 * fmax(p->range, fabs(p->t));
    bool nan_last = false;
    while(!p->stop && steps-- > 0) {
        double left = fabs(p->end - p->t), h = p->h;
        bool last = h >= left;
        if(last) h = left;
        double y[DE_MAX], f[DE_MAX], err = dopri(s, p->t, p->y, p->f, way * h, p->tol, y, f);
        p->steps++;
        double big = 0, steep = 0;
        for(int i = 0; i < s->n; i++) { big = fmax(big, fabs(p->y[i]) / (1 + fabs(p->p[1 + i]))); steep = fmax(steep, fabs(p->f[i])); }
        p->at = p->t;
        if(err < 0 || err > 1) {
            nan_last = err < 0;
            p->h = h * (err < 0 ? 0.25 : fmax(0.2, 0.9 * pow(err, -0.2)));
        }
        else {
            double *was = de_node(s, p, p->n - 1);
            p->t = last ? p->end : p->t + way * h;
            memcpy(p->y, y, sizeof y);
            memcpy(p->f, f, sizeof f);
            p->at = p->t;
            p->h = fmin(most, h * (err < 3e-4 ? 4 : 0.9 * pow(err, -0.2)));
            /* (a stiff equation's many small steps are not all kept: 1 in 400 of the range is enough to draw) */
            if(p->n < 600 || last || fabs(p->t - was[0]) >= p->range / 400) if(!keep(s, p)) { p->stop = DE_NOMEM; break; }
            nan_last = false;
            if(last) { p->stop = DE_END; break; }
            if(big > 1e100) { p->stop = DE_BIG; break; }
        }
        /* near a pole the steps shrink and y goes on growing; where only the slope is infinite, y doesn't */
        if(p->h > 1e-5 * p->range) p->near = 0;
        else if(!p->near && p->h < 1e-6 * p->range) p->near = fmax(big, 1e-6);
        double tall = 0;
        for(int i = 0; i < s->n; i++) tall = fmax(tall, fabs(p->y[i]));
        if(!p->near || big < 30 * p->near) p->rate = 0;
        else if(!p->rate) p->rate = steep / tall;
        if(p->near && big > 1000 * p->near && steep > 1.5 * p->rate * tall) p->stop = DE_INF;
        else if(p->h < least) p->stop = p->near && big > 3 * p->near ? DE_INF : nan_last && steep * p->range < 1e6 * (1 + big) ? DE_NONE : DE_STEEP;
        else if(p->steps >= DE_STEPS) p->stop = DE_STIFF;
    }
    if(p->stop > DE_END && p->n && de_node(s, p, p->n - 1)[0] != p->t && p->stop != DE_NOMEM) keep(s, p);
    return !p->stop;
}

void de_path_free(de_path_t *p) { free(p->p); memset(p, 0, sizeof *p); }

/* From the kept point before t, by the same steps: as good as the curve itself (between two kept points a cubic is not) */
bool de_at(de_sys_t const *s, de_path_t const *p, double t, double *y)
{
    if(!p->n) return false;
    double a = de_node(s, p, 0)[0], b = de_node(s, p, p->n - 1)[0], way = b < a ? -1 : 1;
    if((t - a) * way < 0 || (b - t) * way < 0) return false;
    int lo = 0, hi = p->n - 1;
    while(lo < hi) { int m = (lo + hi + 1) / 2; if((t - de_node(s, p, m)[0]) * way >= 0) lo = m; else hi = m - 1; }
    double const *d = de_node(s, p, lo);
    if(t == d[0]) { memcpy(y, d + 1, s->n * sizeof *y); return true; }
    de_path_t q;
    memset(&q, 0, sizeof q);
    de_start(s, &q, d[0], d + 1, t, p->range);
    memcpy(q.tol, p->tol, sizeof q.tol);
    while(de_go(s, &q, 100)) ;
    memcpy(y, q.y, s->n * sizeof *y);
    bool ok = q.stop == DE_END;
    de_path_free(&q);
    return ok;
}

//--- equilibrium points ---------------------------------------------------------------------

char const *const de_point_name[7] = { "Saddle Point", "Stable Node", "Unstable Node", "Stable Spiral", "Unstable Spiral",
    "Centre", "Not Decided" };

static void jacobian(de_sys_t const *s, double const *y, double *j)
{
    if(s->has_jac) { for(int i = 0; i < 4; i++) j[i] = de_run1(&s->jac[i], 0, y); return; }
    for(int k = 0; k < 2; k++) {
        double h = 1e-5 * (1 + fabs(y[k])), a[2] = { y[0], y[1] }, b[2] = { y[0], y[1] }, fa[DE_MAX], fb[DE_MAX];
        a[k] -= h; b[k] += h;
        de_slope(s, 0, a, fa); de_slope(s, 0, b, fb);
        for(int i = 0; i < 2; i++) j[2 * i + k] = (fb[i] - fa[i]) / (2 * h);
    }
}

int de_points(de_sys_t const *s, double const *w, de_point_t *p, int max)
{
    if(s->n != 2 || !de_autonomous(s)) return 0;
    int n = 0;
    double sx = w[1] - w[0], sy = w[3] - w[2];
    for(int g = -1; g < 63 && n < max && !work_stop(); g++) {
        /* from the origin, then from the places of a 9 by 7 grid */
        double y[DE_MAX] = { 0, 0, 0 }, f[DE_MAX], j[4], size = 0;
        if(g >= 0) { y[0] = w[0] + sx * (g % 9 + 0.53) / 9; y[1] = w[2] + sy * (g / 9 + 0.47) / 7; }
        bool ok = false;
        for(int k = 0; k < 60; k++) {
            de_slope(s, 0, y, f);
            jacobian(s, y, j);
            double det = j[0] * j[3] - j[1] * j[2];
            if(!good(f, 2) || !good(j, 4)) break;
            size = fabs(j[0]) + fabs(j[1]) + fabs(j[2]) + fabs(j[3]);
            if(fabs(f[0]) + fabs(f[1]) == 0) { ok = true; break; }
            if(fabs(det) <= 1e-14 * size * size) break;
            double dx = (f[0] * j[3] - f[1] * j[1]) / det, dy = (j[0] * f[1] - j[2] * f[0]) / det;
            y[0] -= dx; y[1] -= dy;
            if(fabs(y[0]) > 1e9 || fabs(y[1]) > 1e9) break;
            if(fabs(dx) <= 1e-13 * (sx + fabs(y[0])) && fabs(dy) <= 1e-13 * (sy + fabs(y[1]))) { ok = true; break; }
        }
        if(!ok) continue;
        /* 0 and whole numbers without the last digits' noise */
        for(int i = 0; i < 2; i++) { double r = round(y[i]); if(fabs(y[i] - r) < 1e-11 * (i ? sy : sx)) y[i] = r + 0.; }       /* (-0 too) */
        if(y[0] < w[0] || y[0] > w[1] || y[1] < w[2] || y[1] > w[3]) continue;
        bool have = false;
        for(int i = 0; i < n; i++) if(fabs(p[i].x - y[0]) < 1e-6 * sx && fabs(p[i].y - y[1]) < 1e-6 * sy) have = true;
        if(have) continue;
        /* a real zero: the slopes at it are nothing beside those a little way off */
        de_slope(s, 0, y, f);
        jacobian(s, y, j);
        if(!good(f, 2) || !good(j, 4)) continue;
        size = fabs(j[0]) + fabs(j[1]) + fabs(j[2]) + fabs(j[3]);
        double tr = j[0] + j[3], det = j[0] * j[3] - j[1] * j[2], dis = tr * tr - 4 * det;
        de_point_t q = { y[0], y[1], tr, det, DE_UNSURE };
        if(fabs(det) <= 1e-9 * size * size) q.type = DE_UNSURE;
        else if(det < 0) q.type = DE_SADDLE;
        else if(fabs(tr) <= 1e-9 * size) q.type = DE_CENTRE;
        else if(dis >= -1e-9 * size * size) q.type = tr < 0 ? DE_NODE_IN : DE_NODE_OUT;
        else q.type = tr < 0 ? DE_SPIRAL_IN : DE_SPIRAL_OUT;
        p[n++] = q;
    }
    return n;
}

//--- the methods of a table -----------------------------------------------------------------

/* As the A-level Further Maths papers have them (AQA 7367, Edexcel's FP1): the midpoint formula goes from the value before
   last, so its first step is Euler's; so does the second derivative's, whose first step is y0 + h y0' + h^2/2 y0''.
   y[0..n]: the values; k: where the last step's own numbers go (k1.. of the improved method and Runge-Kutta, times h) */
void de_table(de_sys_t const *s, int m, double x, double y0, double d0, double h, int n, double *y, double *k)
{
    y[0] = y0;
    for(int i = 0; i < n; i++) {
        double a = x + i * h, b = y[i];
        double const *q = &b;
        for(int j = 0; j < 4; j++) k[j] = 0;
        if(m == DE_SECDER) {
            double v[DE_MAX] = { b, d0, 0 };
            de_prog_t const *f = &s->f[1];
            if(!i) { k[0] = de_run1(f, a, v); y[1] = b + h * d0 + h * h / 2 * k[0]; continue; }
            /* D there is (next - last) / 2h: with D in the equation the next value is on both sides; two tries and the line
               through them solve it when D is only multiplied by something, a few more when not */
            double last = y[i - 1], u0 = 2 * b - last, u1 = 0, g0 = 0, u = u0;
            for(int t = 0; t < 30; t++) {
                v[1] = (u - last) / (2 * h);
                k[0] = de_run1(f, a, v);
                double g = 2 * b - last + h * h * k[0] - u;
                if(!(s->f[1].uses & 4)) { u += g; break; }
                if(!isfinite(g)) { u = NAN; break; }
                if(fabs(g) <= 1e-15 * (1 + fabs(u))) break;
                if(!t) { u1 = u; g0 = g; u = u + g; continue; }
                double d = (g - g0) / (u - u1);
                u1 = u; g0 = g;
                if(!d || !isfinite(d)) break;
                u -= g / d;
                if(fabs(u - u1) <= 1e-15 * (1 + fabs(u))) break;
            }
            y[i + 1] = u;
            continue;
        }
        de_prog_t const *f = &s->f[0];
        double u;
        k[0] = h * de_run1(f, a, q);
        if(m == DE_EULER || (m == DE_MID && !i)) { y[i + 1] = b + k[0]; continue; }
        if(m == DE_MID) { y[i + 1] = y[i - 1] + 2 * k[0]; continue; }
        if(m == DE_HEUN) { u = b + k[0]; k[1] = h * de_run1(f, a + h, &u); y[i + 1] = b + (k[0] + k[1]) / 2; continue; }
        u = b + k[0] / 2; k[1] = h * de_run1(f, a + h / 2, &u);
        u = b + k[1] / 2; k[2] = h * de_run1(f, a + h / 2, &u);
        u = b + k[2]; k[3] = h * de_run1(f, a + h, &u);
        y[i + 1] = b + (k[0] + 2 * k[1] + 2 * k[2] + k[3]) / 6;
    }
}

/* a solution's right-hand side, for the exact curve; false: something in it can't be worked out */
bool de_compile_tree(de_prog_t *p, int kind, uint16_t tree)
{
    memset(p, 0, sizeof *p);
    bad_why = deep = 0;
    comp(p, kind, tree, 0);
    return !bad_why;
}
