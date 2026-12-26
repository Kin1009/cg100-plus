/* V103PERF (v103perftest.py num): eval.c's ev_num_text, taken out of it (num_new.inc), against the plain way it was written: the same text
   for numbers of every size, near the powers of ten, halves in the last place, and 2 to 15 figures */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include "num_new.inc"
static void plain(double v, int sig, char neg, char *out, int size)
{
    char buf[48];
    int n = 0;
    if(isnan(v) || isinf(v)) { snprintf(out, size, "?"); return; }
    if(v == 0) { snprintf(out, size, "0"); return; }
    if(v < 0) { buf[n++] = neg; v = -v; }
    int e = (int)floor(log10(v));
    double scaled = v / pow(10, e - (sig - 1));
    if(neg == '-' && sig < 10) scaled *= 1 + 1e-13;
    long long m = (long long)(scaled + 0.5);
    long long lim = 1; for(int i = 0; i < sig; i++) lim *= 10;
    if(m >= lim) { m /= 10; e++; }
    char d[20];
    for(int i = sig - 1; i >= 0; i--) { d[i] = '0' + m % 10; m /= 10; }
    int last = sig - 1;
    while(last > 0 && d[last] == '0') last--;
    if(e >= sig || e < -4) {
        buf[n++] = d[0];
        if(last > 0) { buf[n++] = '.'; for(int i = 1; i <= last; i++) buf[n++] = d[i]; }
        n += snprintf(buf + n, sizeof buf - n, "E%d", e);
    }
    else if(e >= 0) {
        for(int i = 0; i <= e; i++) buf[n++] = i <= last || i <= e ? d[i] : '0';
        if(last > e) { buf[n++] = '.'; for(int i = e + 1; i <= last; i++) buf[n++] = d[i]; }
    }
    else {
        buf[n++] = '0'; buf[n++] = '.';
        for(int i = 0; i < -e - 1; i++) buf[n++] = '0';
        for(int i = 0; i <= last; i++) buf[n++] = d[i];
    }
    buf[n] = 0;
    snprintf(out, size, "%s", buf);
}
static uint64_t rnd(void) { static uint64_t s = 88172645463325252ull; s ^= s << 13; s ^= s >> 7; return s ^= s << 17; }
int main(int argc, char **argv)
{
    long rounds = argc > 1 ? atol(argv[1]) : 3000000, bad = 0;
    static int const sigs[] = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 13, 14, 15 };
    for(long i = 0; i < rounds; i++) {
        double v;
        uint64_t r = rnd();
        int k = (int)(r % 81) - 40;
        switch(i % 7) {
        case 0: v = (double)(int64_t)(rnd() >> 24) * pow(10, k / 2); break;
        case 1: v = pow(10, k); for(int j = (int)(rnd() % 5); j > 0; j--) v = nextafter(v, r >> 40 & 1 ? 0 : INFINITY); break;
        case 2: v = (double)(rnd() % 200000) / 8; break;
        case 3: v = ((double)(rnd() % 100000) + 0.5) * pow(10, k / 4); break;
        case 4: { uint64_t b = rnd(); memcpy(&v, &b, 8); break; }
        case 5: v = (double)(rnd() % 2000) / 10 - 100; break;
        default: v = (double)(rnd() % 10000000) / 9973; break;
        }
        if(r >> 41 & 1) v = -v;
        int sig = sigs[rnd() % 12], size = rnd() % 8 ? 24 : 2 + (int)(rnd() % 12);
        char neg = r >> 42 & 1 ? '-' : (char)0x87, a[64], b[64];
        plain(v, sig, neg, a, size);
        ev_num_text(v, sig, neg, b, size);
        if(strcmp(a, b) && bad++ < 5) printf("%.17g to %d: %s, was %s\n", v, sig, b, a);
    }
    printf("%ld numbers, %ld wrong\n", rounds, bad);
    return bad != 0;
}
