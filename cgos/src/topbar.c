/* V220TOPBAR: the see-through top bar (Sayer, 27 Dec) and Hide on Scroll (Kin1009's idea). topbar.h says how a page takes part.

   The bar's black is mixed over what lies under it: the page's colour, or what has scrolled off its top. In a theme the bar's own colour is the
   tint, one even tint all along and nothing else: no patches behind the signs, no blur (Sayer, 28 Dec: "i just want top bar to be tint and thats it").
   Each theme's tint is as strong as it has to be for the bar's text to keep 4.5 : 1 on the page and on its text. */
#include "os.h"
#include "theme.h"
#include "settings.h"
#include "menuanim.h"
#include "topbar.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SLIDE_MS 110
#define STEP_MS 16
#define MOST 29                         /* 32nds of the bar's colour, at most */
#define N (TOP_ROWS * DWIDTH)

static uint16_t *under, *solid;         /* one block: what is under the bar (VRAM's colours); Light: the bar's rows of VRAM while the mix is in them */
static uint16_t *saved;                 /* the rows of VRAM a page draws over while it is open */
static int saved_rows, open_kind;
static bool has, raw, tagged, there, popup, black, live, in_vram;
static uint32_t sum, look_sum, place, frame_place;
static int kind, frame_kind;
static int16_t litr[4][4], pan[4];
static int nlit;
static bool scrolled, fresh;            /* the last key was one that scrolls; no frame since it */
static int at, from, to;                /* how far up it is, on its way from and to */
static bool going;
static uint32_t t0, stepped, title_sum;
static bool retitled;
static int amount;                      /* the tint, 32nds */
static uint16_t base, base_bar, base_page;      /* the bare bar over the bare page, mixed: most of the bar */

static int look(void) { return os_extras && set_v[SI_TOPBAR] < TB_LOOKS ? set_v[SI_TOPBAR] : TB_SOLID; }
static bool hides(void) { return os_extras && set_v[SI_BARHIDE]; }
bool bar_sees(void) { return look() || hides(); }

static bool room(void)
{
    if(!under && (under = malloc(2 * N * sizeof *under))) solid = under + N;
    return under;
}

//--- what is under it ---------------------------------------------------------------

bool bar_open(int y0, uint32_t p, int k)
{
    if(bar_open_to || !bar_sees() || !room()) return false;
    place = p;
    kind = k;
    if(!p) return false;
    saved_rows = FR_Y + y0;
    if(!(saved = malloc((size_t)saved_rows * DWIDTH * 2))) return false;
    memcpy(saved, gint_vram, (size_t)saved_rows * DWIDTH * 2);
    if(k & BAR_MORE && has) memcpy(gint_vram + DWIDTH * FR_Y, under, N * 2);
    else drect(FR_X, FR_Y, FR_X + FR_W - 1, FR_Y + TOP_ROWS - 1, OS_WHITE);
    if(!(k & BAR_MORE)) nlit = 0;
    open_kind = k;
    bar_open_to = y0;
    return true;
}

static uint32_t sum_of(uint16_t const *p, int n)
{
    typedef uint32_t __attribute__((may_alias)) two_t;
    two_t const *q = (two_t const *)p;
    uint32_t h = 2166136261u;
    for(n /= 2; n > 0; n--) h = (h ^ *q++) * 16777619u;
    return h;
}

void bar_close(void)
{
    if(!bar_open_to) return;
    bar_open_to = 0;
    raw = open_kind & BAR_RAW;
    memcpy(under, gint_vram + DWIDTH * FR_Y, N * 2);
    for(int i = 0; theme_cur && !raw && i < nlit; i++)
        for(int y = litr[i][1]; y <= litr[i][3]; y++)
            for(uint16_t *p = under + DWIDTH * y + litr[i][0], *e = p + litr[i][2] - litr[i][0]; p <= e; p++)
                if(*p == 0x0000) *p = TH_T_SEL; else if(*p == 0xffff) *p = TH_T_SEL_INK;
    tagged = nlit > 0;
    sum = sum_of(under, N);
    has = true;
    /* the bar again; the few rows between it and the page's first one keep what was drawn there: a letter is not cut in two */
    int const top = (FR_Y + TOP_ROWS) * DWIDTH;
    memcpy(gint_vram, saved, (size_t)top * 2);
    for(int i = top; i < saved_rows * DWIDTH; i++) if(saved[i] != OS_WHITE) gint_vram[i] = saved[i];
    free(saved);
    saved = NULL;
}

bool bar_rows_get(uint16_t *t) { if(has) memcpy(t, under, N * 2); return has; }
void bar_rows_put(uint16_t const *f, uint32_t p, int k)
{
    if(!bar_sees() || !room()) return;
    place = p; kind = k;
    raw = k & BAR_RAW;
    tagged = false;
    memcpy(under, f, N * 2);
    sum = sum_of(under, N);
    has = true;
}

void bar_clear(void) { has = there = popup = black = tagged = false; nlit = 0; pan[2] = -1; place = 0; kind = 0; }
void bar_status(void) { there = true; }
void bar_black(void) { black = true; }
void bar_popup(void) { popup = true; bar_show(); }
void bar_panel(int x0, int y0, int x1, int y1)
{
    if(y0 >= FR_Y + TOP_ROWS) return;
    pan[0] = (int16_t)x0; pan[1] = (int16_t)y0; pan[2] = (int16_t)x1; pan[3] = (int16_t)y1;
}
/* a lit box while a page is open: its part under the bar is noted here; true: there is more of it, from *y0 on */
bool bar_lit(int x0, int *y0, int x1, int y1)
{
    if(!bar_open_to || *y0 >= FR_Y + TOP_ROWS) return true;
    if(nlit < 4) {
        int const a = *y0 - FR_Y, b = y1 - FR_Y;
        if(b >= 0) {
            litr[nlit][0] = (int16_t)(x0 < 0 ? 0 : x0); litr[nlit][1] = (int16_t)(a < 0 ? 0 : a);
            litr[nlit][2] = (int16_t)(x1 > DWIDTH - 1 ? DWIDTH - 1 : x1); litr[nlit][3] = (int16_t)(b > TOP_ROWS - 1 ? TOP_ROWS - 1 : b);
            nlit++;
        }
    }
    *y0 = FR_Y + TOP_ROWS;
    return y1 >= *y0;
}

//--- the mix ------------------------------------------------------------------------

/* the bar's text reads with that much of the bar's colour, on the bare page and on the page's own text (46: theme_contrast rounds, 4.496 was 45) */
static bool reads(palette_t const *p, int a)
{
    return theme_contrast(p->bar_ink, theme_mix32(p->bar, p->bg, a)) >= 46 && theme_contrast(p->bar_ink, theme_mix32(p->bar, p->ink, a)) >= 46;
}
static int tint(void)
{
    static int theme = -1, of, a;
    static uint16_t bg;
    palette_t const *p = theme_pal(theme_cur);
    if(theme == theme_cur && of == look() && bg == p->bg) return a;
    theme = theme_cur; of = look(); bg = p->bg;
    a = of == TB_DARK ? 24 : 19;                        /* 75 %, 60 % */
    while(a < MOST && !reads(p, a)) a++;
    if(of == TB_DARK) {                                 /* (never the same as Light Tint) */
        int l = 19;
        while(l < MOST && !reads(p, l)) l++;
        if(a < l + 3) a = l + 3 < 31 ? l + 3 : 31;
    }
    return a;
}

static void base_of(void)
{
    amount = tint();
    base_bar = theme_cur ? theme_pal(theme_cur)->bar : OS_BLACK;
    base_page = theme_cur ? theme_map(OS_WHITE, 0) : OS_WHITE;
    base = theme_mix32(base_bar, base_page, amount);
}

static int gone_now(void)
{
    int d = (int)(cg_ms() - t0);
    if(!going || d >= SLIDE_MS) return to;
    int const k = 256 - d * 256 / SLIDE_MS;             /* fast, then slower */
    return to + (from - to) * (k * k >> 8) / 256;
}
static void go(int where)
{
    if(where == to) return;
    from = gone_now();
    to = where;
    going = anim_glides();
    t0 = stepped = cg_ms();
}
void bar_show(void) { to = at = 0; going = false; }

void bar_ready(void)
{
    live = there && bar_sees() && theme_status_bar() && room();
    if(live && hides() && !popup) {
        bool const moved = place != frame_place || kind != frame_kind;
        if(!has || kind & BAR_INPUT || !scrolled) go(0);
        else if(moved && fresh) go(TOP_ROWS);
        else if(kind & BAR_PLOT && fresh) go(0);
    }
    else bar_show();
    fresh = false;
    frame_place = place; frame_kind = kind;
    at = gone_now();
    if(at == to) going = false;
    if(live && !look() && !at && !going) live = false;          /* Solid, and it is there: VRAM's */
    if(live && look()) base_of();
    if(live && anim_glides()) {
        uint32_t h = 0;
        for(int y = FR_Y; y < FR_Y + TOP_ROWS; y++) h = h * 31 + sum_of(gint_vram + DWIDTH * y + FR_X + 40, 270);
        retitled = h != title_sum;
        title_sum = h;
    }
    look_sum = live ? (sum * (has ? 1u : 0u) ^ (uint32_t)(look() << 8 | has << 7 | black << 6 | raw << 5 | at)) * 16777619u | 1 : 0;
}
bool bar_live(void) { return live; }
int bar_off(void) { return live ? at : 0; }
uint32_t bar_context(void) { return look_sum; }

/* menuanim.c: the bar's title is another than in the frame before: asked here, for what has scrolled under it would look like one */
bool bar_retitled(void) { return retitled; }

static bool plain;                      /* bar_row wants the solid bar */
__attribute__((optimize("O2")))
void bar_row(uint16_t *dst, uint16_t const *src, int x0, int n, int y)
{
    int const r = y - FR_Y;
    if(!live || plain || r < 0 || r >= TOP_ROWS) return;
    int a = FR_X - x0, b = FR_X + FR_W - x0;
    if(a < 0) a = 0;
    if(b > n) b = n;
    if(a >= b) return;
    /* what is under it, as the page's rows are shown */
    uint16_t ub[DWIDTH] __attribute__((aligned(4))), up[DWIDTH] __attribute__((aligned(4)));
    uint16_t const *u = ub;
    if(has) {
        uint16_t const *s = under + DWIDTH * r + x0;
        if(theme_cur && !raw) theme_page_row(ub, s, a, b, tagged, x0, y);
        else u = s;
    }
    else {
        uint16_t const c = black ? theme_cur ? theme_map(0x0000, TH_ON_BLACK) : OS_BLACK : theme_cur ? theme_map(OS_WHITE, 0) : OS_WHITE;
        for(int i = a; i < b; i++) ub[i] = c;
        if(theme_cur && !black) {       /* (the background picture) */
            for(int i = a; i < b; i++) up[i] = OS_WHITE;
            theme_page_row(ub, up, a, b, false, x0, y);
        }
    }
    if(at) {                            /* on its way: the bar's row that is here now */
        if(r + at >= TOP_ROWS) { memcpy(dst + a, u + a, (size_t)(b - a) * 2); return; }
        src = (in_vram ? solid : gint_vram + DWIDTH * FR_Y) + DWIDTH * (r + at) + x0;
        if(theme_cur) { plain = true; theme_row(up, src, x0, n, y + at); plain = false; }
        else memcpy(up, src, (size_t)n * 2);
        memcpy(dst + a, up + a, (size_t)(b - a) * 2);
    }
    if(!look() || (theme_cur && theme_flag_row(y + at))) return;       /* (a flag's stripes keep their colours) */
    bool const panel = pan[2] >= 0 && y >= pan[1] && y <= pan[3];
    /* (most of a row is one colour on one colour: a mix is worked out when one of the three is another. A mix a pixel was 15 ms a frame) */
    uint32_t was = 0, now;
    uint16_t m = 0;
    typedef uint32_t __attribute__((may_alias)) two_t;
    bool const pairs = !panel && !(x0 & 1) && !(((uintptr_t)src | (uintptr_t)dst | (uintptr_t)u) & 3);
    uint32_t const bar2 = (uint32_t)base_bar << 16 | base_bar, page2 = (uint32_t)base_page << 16 | base_page,
                   base2 = (uint32_t)base << 16 | base;
    for(int i = a; i < b; i++) {
        if(pairs && !(i & 1)) {
            two_t const *s2 = (two_t const *)(src + i), *u2 = (two_t const *)(u + i);
            two_t *d2 = (two_t *)(dst + i), *e2 = (two_t *)(dst + (b & ~1));
            while(d2 < e2 && !*s2 && *u2 == page2 && *d2 == bar2) { *d2++ = base2; s2++; u2++; }
            i = (int)((uint16_t *)d2 - dst);
            if(i >= b) break;
        }
        uint16_t const s = src[i];
        if(s == OS_WHITE) continue;
        if(panel && x0 + i >= pan[0] && x0 + i <= pan[2]) continue;
        now = (uint32_t)dst[i] << 16 | u[i];
        if(now != was || i == a) { was = now; m = theme_mix32(dst[i], u[i], amount); }
        if(!s) { dst[i] = m; continue; }
        if(theme_cur && (s == TH_T_DIM || s == TH_T_DIM2)) continue;           /* (behind a popup: it is as it was shown) */
        int k = s >> 5 & 63;            /* a sign's soft edge */
        if((s >> 11) * 2 > k) k = (s >> 11) * 2;
        if((s & 31) * 2 > k) k = (s & 31) * 2;
        dst[i] = theme_mix32(dst[i], m, (k + 1) >> 1);
    }
}

bool bar_in(void)
{
    if(!live || theme_cur || in_vram) return false;
    uint16_t line[DWIDTH] __attribute__((aligned(4)));
    memcpy(solid, gint_vram + DWIDTH * FR_Y, N * 2);
    in_vram = true;
    for(int r = 0; r < TOP_ROWS; r++) {
        memcpy(line, solid + DWIDTH * r, sizeof line);
        bar_row(line, solid + DWIDTH * r, 0, DWIDTH, FR_Y + r);
        memcpy(gint_vram + DWIDTH * (FR_Y + r), line, sizeof line);
    }
    return true;
}
bool bar_in_still(void) { return in_vram; }
void bar_out(void)
{
    if(!in_vram) return;
    memcpy(gint_vram + DWIDTH * FR_Y, solid, N * 2);
    in_vram = false;
}

//--- the slide -----------------------------------------------------------------------

static void send(void)
{
    look_sum = (look_sum ^ (uint32_t)at) * 16777619u | 1;
    cg_update_rect(0, FR_Y, DWIDTH - 1, FR_Y + TOP_ROWS - 1);
#ifdef M2_HOST
    if(getenv("SIM_TOPBARLOG")) fprintf(stderr, "BAR %d\n", at);
#endif
}
void bar_key(int k)
{
    scrolled = k == K_UP || k == K_DOWN || k == K_PGUP || k == K_PGDOWN || k == K_LEFT || k == K_RIGHT
               || (frame_kind & BAR_PLOT && (k == K_PLUS || k == K_MINUS));
    fresh = true;
    if(scrolled || !to) return;
    go(0);                              /* SHIFT's and ALPHA's signs are on it */
    if(!going) { at = 0; send(); if(!look()) live = false; }
}
void bar_work(void)
{
    if(!at || frame_kind & BAR_PLOT) return;
    bar_show();
    send();
    if(!look()) live = false;
}
int bar_next(void)
{
    if(!going || !live) return -1;
    int const left = STEP_MS - (int)(cg_ms() - stepped);
    return left > 0 ? left : 0;
}
void bar_step(void)
{
    if(!going || !live || (int)(cg_ms() - stepped) < STEP_MS) return;
    stepped = cg_ms();
    int const was = at;
    at = gone_now();
    if(at == to) going = false;
    if(at != was) send();
    if(!going && !at && !look()) live = false;
}
