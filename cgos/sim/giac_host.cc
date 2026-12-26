// GIAC1: giac_cg.h (khicas-cg100's giaccore) on the host for the simulator, with the system's giac
// (Ubuntu's libgiac-dev) in place of the calculator's KhiCAS giac. build.sh SIM_GIAC=<giaccore dir>
// links it into build/sim-giac (tests/giac1test.py). GPL-3.0-or-later, like giac.
//   SIM_GIAC_FAKE=<text>: every answer is that text (tests: CG100+'s checks must turn a wrong one away)
#include <giac/config.h>
#include <giac/giac.h>
#include <csignal>
#include <cstdlib>
#include <sys/resource.h>
#include <sys/time.h>
#include <cstring>
extern "C" {
#include "giac_cg.h"
}
using namespace giac;

static context *ctx;
static unsigned lim_ms;

extern "C" int giac_cg_init(void)
{
    if (!ctx) {
        ctx = new context;
        struct rlimit r;
        if (!getrlimit(RLIMIT_STACK, &r)) { r.rlim_cur = r.rlim_max == RLIM_INFINITY || r.rlim_max > 100 << 20 ? 100 << 20 : r.rlim_max; setrlimit(RLIMIT_STACK, &r); }
    }
    return 1;
}
// giac as it starts on the calculator, nothing left of what it was asked
extern "C" void giac_host_again(void) { delete ctx; ctx = NULL; }
extern "C" void giac_cg_limit_ms(unsigned ms) { lim_ms = ms; }

// V210CAS: the limit, in time of this process so that a busy PC doesn't change an answer: a sixth of what the calculator is given.
// It has the calculator's own way out: giac's break flags. The stack may grow until then
static bool too_long;
static void time_up(int) { too_long = true; ctrl_c = interrupted = true; }
struct limit_t {
    explicit limit_t(unsigned ms) { set(ms / 6); }
    ~limit_t() { set(0); ctrl_c = interrupted = false; }
    static void set(unsigned ms)
    {
        too_long = false;
        signal(SIGPROF, time_up);
        struct itimerval t = {};
        t.it_value.tv_sec = ms / 1000;
        t.it_value.tv_usec = ms % 1000 * 1000;
        if (ms) t.it_interval.tv_usec = 100000;
        setitimer(ITIMER_PROF, &t, NULL);
    }
};
extern "C" void giac_cg_digits(int n) { giac_cg_init(); decimal_digits(n, ctx); }

extern "C" int giac_cg_eval(char const *in, char *out, int size, unsigned flags)
{
    if (size > 0)
        out[0] = 0;
    giac_cg_init();
    if (getenv("SIM_GIACLOG"))
        fprintf(stderr, "GIAC %s\n", in);
    if (char const *fake = getenv("SIM_GIAC_FAKE")) {
        if ((int)strlen(fake) >= size)
            return GIAC_CG_LONG;
        strcpy(out, fake);
        return GIAC_CG_OK;
    }
    angle_radian(!(flags & GIAC_CG_DEGREES), ctx);
    int code = GIAC_CG_OK;
    std::string s;
    limit_t limit(lim_ms);
    try {
        gen g(in, ctx);
        if (first_error_line(ctx) > 0 || (g.type == _STRNG && g.subtype == -1))
            return GIAC_CG_SYNTAX;
        gen r = eval(g, 1, ctx);
        if (flags & GIAC_CG_DECIMAL)
            r = evalf(r, 1, ctx);
        if (is_undef(r) || (r.type == _STRNG && r.subtype == -1))
            code = GIAC_CG_MATH;
        s = r.type == _STRNG ? *r._STRNGptr : r.print(ctx);
    } catch (std::runtime_error &e) {
        s = e.what();
        code = GIAC_CG_MATH;
    }
    if (too_long)
        return GIAC_CG_LONG;
    if (getenv("SIM_GIACLOG"))
        fprintf(stderr, "GIAC= %d %s\n", code, s.c_str());
    if ((int)s.size() >= size)
        return code == GIAC_CG_OK ? GIAC_CG_LONG : code;
    strcpy(out, s.c_str());
    return code;
}
