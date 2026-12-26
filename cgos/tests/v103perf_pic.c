/* V103PERF (v103perftest.py picture): My files' picture viewer (cudb.c draw_page, taken from there) against a loop that works out each pixel:
   pictures of made-up sizes at every scale and place, those smaller than the screen too */
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DWIDTH 396
#define DHEIGHT 224
#define FR_X 6
#define FR_Y 4
#define VIEW_W 384
#define CUDB_PAGE_W 1024
typedef struct { uint16_t w, h; uint16_t const *raw; } cudb_page_t;
static uint16_t gint_vram[DWIDTH * DHEIGHT], b[DWIDTH * DHEIGHT], px[1100 * 700];
static void cudb_row(cudb_page_t const *p, int y, int x0, int w, uint16_t *out) { }
#include "pic_new.inc"
static uint32_t rnd(void) { static uint32_t s = 1; s ^= s << 13; s ^= s >> 17; return s ^= s << 5; }
int main(void)
{
    int bad = 0, n = 0;
    for(unsigned i = 0; i < sizeof px / 2; i++) px[i] = rnd();
    for(; n < 6000; n++) {
        cudb_page_t const pg = { 1 + rnd() % (n & 1 ? 1100 : 60), 1 + rnd() % (n & 2 ? 700 : 40), px };
        int const s = n % 3 ? 1 + rnd() % 64 : 16 * (1 + rnd() % 4), pw = pg.w * s / 16, ph = pg.h * s / 16, h = 193, y0 = 26;
        int const sx = pw < VIEW_W ? -(VIEW_W - pw) / 2 : rnd() % (pw - VIEW_W + 1), sy = ph < h ? -(h - ph) / 2 : rnd() % (ph - h + 1);
        memset(gint_vram, 0x55, sizeof b); memset(b, 0x55, sizeof b);
        draw_page(&pg, s, sx, sy, y0, h);
        for(int y = 0; y < h; y++) for(int x = 0; x < VIEW_W; x++) {
            int const X = (sx + x) * 16 / s, Y = (sy + y) * 16 / s;
            b[DWIDTH * (FR_Y + y0 + y) + FR_X + x] = X >= 0 && X < pg.w && Y >= 0 && Y < pg.h ? px[Y * pg.w + X] : 0xc618;
        }
        bad += memcmp(gint_vram, b, sizeof b) != 0;
    }
    printf("%d pictures, %d wrong\n", n, bad);
    return bad != 0;
}
