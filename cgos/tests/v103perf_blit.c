/* V103PERF (v103perftest.py blit): blit.c against a loop that takes each pixel, on made-up pictures of every width, stride and place */
#include "../src/blit.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define W 396
#define H 40
static uint16_t a[W * H], b[W * H], pal[256];
static uint32_t src[4096];
static uint32_t rnd(void) { static uint32_t s = 1; s ^= s << 13; s ^= s >> 17; return s ^= s << 5; }
int main(void)
{
    int bad = 0, n = 0;
    for(int round = 0; round < 60000; round++) {
        int w = 1 + rnd() % 200, h = 1 + rnd() % 20, x = rnd() % (W - w), y = rnd() % (H - h), eight = round & 1;
        int stride = (eight ? w : (w + 1) / 2) + rnd() % 5, off = rnd() % 4;
        uint8_t *s = (uint8_t *)src + off;
        for(int i = 0; i < 256; i++) pal[i] = rnd();
        /* (runs of one colour, as the bars have) */
        for(int i = 0, run = 0, v = 0; i < stride * h; i++) { if(run-- <= 0) run = rnd() % 24, v = rnd() & 15, v *= 17; s[i] = rnd() % 9 ? v : rnd(); }
        if(!eight) x &= ~1;
        for(int i = 0; i < W * H; i++) a[i] = b[i] = rnd();
        if(eight) blit_p8(a + W * y + x, s, stride, pal, w, h);
        else blit_p4(a + W * y + x, s, stride, pal, w, h);
        for(int j = 0; j < h; j++) for(int i = 0; i < w; i++)
            b[W * (y + j) + x + i] = eight ? pal[(int8_t)s[j * stride + i] + 128] : pal[s[j * stride + i / 2] >> (i & 1 ? 0 : 4) & 15];
        n++;
        if(memcmp(a, b, sizeof a)) bad++;
    }
    printf("%d pictures, %d wrong\n", n, bad);
    return bad != 0;
}
