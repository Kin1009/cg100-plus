/* CG100+ (V210NUMPY): the screen of NumWorks' scripts (mpy129/modnumworks.c: kandinsky): 320 x 222, in the middle of the panel. What is drawn
   shows at once there; here a few milliseconds later, all that changed in one piece */
#include "python.h"
#include "os.h"
#include "osfont.h"
#include "theme.h"
#include "math2d.h"
#include "../mpy129/mpy129.h"
#include <stdlib.h>
#include <string.h>

#ifdef M2_HOST
extern uint8_t *m2_os;
#define OS_AT(a) (m2_os + ((a) - 0x80000000u))
#else
#define OS_AT(a) ((uint8_t const *)(a))
#endif
#define AT_X ((DWIDTH - NW_W) / 2)
#define AT_Y ((DHEIGHT - NW_H) / 2)
static uint16_t *px;
static int lo, hi;              /* the rows that are not on the display yet */
static uint32_t shown;

uint16_t *mpy_app_nw(void)
{
    if(!px && (px = malloc(NW_W * NW_H * 2))) { memset(px, 0xff, NW_W * NW_H * 2); lo = 0; hi = NW_H - 1; py_drawn = false; }
    return px;
}
void mpy_app_nw_drew(int y0, int y1)
{
    py_did_draw = true;
    if(lo > hi) { lo = y0; hi = y1; }
    if(y0 < lo) lo = y0;
    if(y1 > hi) hi = y1;
}
static void rows(int y0, int y1) { for(int r = y0; r <= y1; r++) memcpy(gint_vram + DWIDTH * (AT_Y + r) + AT_X, px + NW_W * r, NW_W * 2); }
bool py_nw_screen(void)
{
    if(!px) return false;
    m2_blink_drop();            /* (the Editor's cursor is not on it) */
    os_clear();
    drect(0, 0, DWIDTH - 1, DHEIGHT - 1, C_BLACK);
    theme_raw_rect(0, 0, DWIDTH - 1, DHEIGHT - 1);      /* (a game's colours are its own, in a theme too) */
    rows(0, NW_H - 1);
    return true;
}
void py_nw_show(bool now)
{
    if(!px || lo > hi || (!now && cg_ms() - shown < 30)) return;
    if(!py_drawn) { py_drawn = true; py_nw_screen(); dupdate(); }
    else { rows(lo, hi); cg_update_rect(AT_X, AT_Y + lo, AT_X + NW_W - 1, AT_Y + hi); }
    lo = NW_H;
    hi = -1;
    shown = cg_ms();
}
bool py_nw_on(void) { return px != NULL; }
void py_nw_free(void) { free(px); px = NULL; }
/* its letters are 10 by 18, as the Editor's here */
void mpy_app_nw_char(int x, int y, unsigned ch, uint16_t ink, uint16_t paper)
{
    uint8_t const *g = ch > ' ' && ch <= '~' ? OS_AT(os_rom(0x804ae804u + 36 * ch)) : NULL;
    for(int r = 0; r < 18; r++) {
        unsigned bits = g ? g[2 * r] << 8 | g[2 * r + 1] : 0;
        if((unsigned)(y + r) < NW_H) for(int i = 0; i < 10; i++) if((unsigned)(x + i) < NW_W) px[NW_W * (y + r) + x + i] = bits << i & 0x8000 ? ink : paper;
    }
}
