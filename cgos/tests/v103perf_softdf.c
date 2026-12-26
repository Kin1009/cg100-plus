/* V103PERF (v103perftest.py double): cgos/src/softdf.S against libgcc's x, + and -, bit for bit, on the toolchain's simulator of the processor.
   No C library: ROUNDS and SEED are given to the compiler. Each round's two numbers are one of eight kinds: any bits at all; near each other; a few bits set; the same
   but for the last bits; far apart by about 53 bits; ends of the range; whole numbers; what a screen's coordinates are */
#include <stdint.h>
typedef union { double d; uint64_t u; } num;
double __real___muldf3(double, double), __real___adddf3(double, double), __real___subdf3(double, double);
double __real___divdf3(double, double), __wrap___divdf3(double, double);
double __wrap___muldf3(double, double), __wrap___adddf3(double, double), __wrap___subdf3(double, double);
int __real___eqdf2(double, double), __real___ledf2(double, double), __real___gedf2(double, double);
int __wrap___eqdf2(double, double), __wrap___nedf2(double, double), __wrap___ltdf2(double, double), __wrap___ledf2(double, double),
    __wrap___gtdf2(double, double), __wrap___gedf2(double, double);
static uint32_t s0 = 1, s1 = 0x9e3779b9;
static uint32_t rnd(void) { uint32_t t = s0; s0 = s1; t ^= t << 10; t ^= t >> 13; t ^= s1 ^ s1 >> 10; s1 = t; return t * 0x9e3779b1u; }
static uint64_t r64(void) { uint64_t a = rnd(); return a << 32 | rnd(); }
static uint64_t make(uint32_t sign, uint32_t e, uint64_t m) { return (uint64_t)((sign & 1) << 31 | (e & 0x7ff) << 20) << 32 | (m & 0xfffffffffffffull); }
static uint64_t few(void) { uint64_t m = 0; for(int k = rnd() % 5; k >= 0; k--) m ^= 1ull << rnd() % 53; return rnd() & 1 ? m : 0 - m; }
static uint64_t const edge[] = { 0, 1, 0xfffffffffffffull, 0x10000000000000ull, 0x10000000000001ull, 0x3ff0000000000000ull, 0x7fefffffffffffffull,
    0x7fe0000000000000ull, 0x7ff0000000000000ull, 0x7ff0000000000001ull, 0x7ff8000000000000ull, 0x7ff7ffffffffffffull, 0x7fffffffffffffffull, 0x3fefffffffffffffull,
    0x4340000000000000ull, 0x0370000000000000ull, 0x03c0000000000000ull, 0x03bfffffffffffffull, 0x7fd0000000000000ull, 0x7fdfffffffffffffull };
static uint64_t anedge(void) { return edge[rnd() % (sizeof edge / 8)] ^ (uint64_t)(rnd() & 1) << 63; }
/* (the simulator's own calls: 4 write, 1 leave) */
static int sys(int call, int a, void const *b, int c)
{
    register int r4 __asm__("r4") = call; register int r5 __asm__("r5") = a; register void const *r6 __asm__("r6") = b;
    register int r7 __asm__("r7") = c; register int r0 __asm__("r0");
    __asm__ volatile("trapa #34" : "=r"(r0) : "r"(r4), "r"(r5), "r"(r6), "r"(r7) : "r1", "r2", "r3", "memory");
    return r0;
}
static void say(char const *s) { int n = 0; while(s[n]) n++; sys(4, 1, s, n); }
static void hex(uint64_t v) { char t[18]; for(int i = 0; i < 16; i++) t[i] = "0123456789abcdef"[v >> (60 - 4 * i) & 15]; t[16] = ' '; t[17] = 0; say(t); }
static void dec(unsigned v) { char t[12]; int i = 11; t[i] = 0; do t[--i] = '0' + v % 10; while(v /= 10); say(t + i); }
__asm__(".globl _start\n_start: mov.l 1f,r15\n mov.l 2f,r0\n jsr @r0\n nop\n .align 2\n1: .long 0x7f0000\n2: .long _run");
void run(void)
{
    unsigned n = ROUNDS, bad = 0;
    s0 = SEED;
    for(unsigned i = 0; i < n; i++) {
        num a, b;
        uint32_t e = 1 + rnd() % 2046;
        switch(i & 7) {
        case 0: a.u = r64(); b.u = r64(); break;
        case 1: a.u = make(rnd(), 1000 + rnd() % 48, r64()); b.u = make(rnd(), 1000 + rnd() % 48, r64()); break;
        case 2: a.u = make(rnd(), 900 + rnd() % 250, few()); b.u = make(rnd(), 900 + rnd() % 250, few()); break;
        case 3: a.u = make(rnd(), e, r64()); b.u = (a.u ^ (uint64_t)(rnd() & 1) << 63) + (int64_t)(rnd() >> (rnd() & 31)) - (rnd() >> (rnd() & 31)); break;
        case 4: a.u = make(rnd(), e, rnd() & 1 ? few() : r64()); b.u = make(rnd(), e - 50 - rnd() % 8, rnd() & 1 ? few() : r64()); break;
        case 5: a.u = rnd() & 1 ? anedge() : make(rnd(), rnd() & 1 ? rnd() % 80 : 1970 + rnd() % 78, r64()); b.u = rnd() & 1 ? anedge() : make(rnd(), rnd() % 2048, few()); break;
        case 6: a.d = (int32_t)rnd() >> (rnd() & 31); b.d = (int32_t)rnd() >> (rnd() & 31); break;
        default: a.d = (int32_t)(rnd() % 400) * 0.03125; b.u = make(rnd(), 1010 + rnd() % 24, r64()); break;
        }
        if(rnd() & 1) { num t = a; a = b; b = t; }
        num p[2] = { { __wrap___muldf3(a.d, b.d) }, { __real___muldf3(a.d, b.d) } }, q[2] = { { __wrap___adddf3(a.d, b.d) }, { __real___adddf3(a.d, b.d) } },
            r[2] = { { __wrap___subdf3(a.d, b.d) }, { __real___subdf3(a.d, b.d) } };
        num const c = rnd() & 3 ? b : a;                       /* (and a number with itself) */
        if(__wrap___eqdf2(a.d, c.d) != __real___eqdf2(a.d, c.d) || __wrap___ledf2(a.d, c.d) != __real___ledf2(a.d, c.d) ||
           __wrap___gedf2(a.d, c.d) != __real___gedf2(a.d, c.d)) {
            if(bad++ < 6) { say("compare "); hex(a.u); hex(c.u); say("\n"); }
        }
        num const v[2] = { { __wrap___divdf3(a.d, b.d) }, { __real___divdf3(a.d, b.d) } };
        if(v[0].u != v[1].u && bad++ < 6) { say("/ "); hex(a.u); hex(b.u); hex(v[0].u); hex(v[1].u); say("\n"); }
        if(p[0].u != p[1].u || q[0].u != q[1].u || r[0].u != r[1].u) {
            if(bad++ < 6) {
                hex(a.u); hex(b.u); say("x "); hex(p[0].u); hex(p[1].u); say("+ "); hex(q[0].u); hex(q[1].u); say("- "); hex(r[0].u); hex(r[1].u); say("\n");
            }
        }
    }
    dec(n); say(" pairs, "); dec(bad); say(" wrong\n");
    sys(1, bad != 0, 0, 0);
}
