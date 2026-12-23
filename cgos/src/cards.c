/* EACT3: cards and the bar of keys (cards.h) */
#include "cards.h"
#include "gt.h"
#include "cudb.h"
#include "theme.h"
#include "catalog.h"
#include <stdlib.h>
#include <string.h>

static void dot(int x, int y, uint16_t c, int c0, int c1)
{
    if(x >= 0 && x < FR_W && y >= c0 && y <= c1 && y >= 0 && y < FR_H) gint_vram[DWIDTH * (FR_Y + y) + FR_X + x] = c;
}
void card_fill(int x0, int y0, int x1, int y1, uint16_t c, int c0, int c1)
{
    if(y0 < c0) y0 = c0;
    if(y1 > c1) y1 = c1;
    for(int y = y0; y <= y1; y++) for(int x = x0; x <= x1; x++) dot(x, y, c, c0, c1);
}
/* the first column of row d (from the top or bottom edge) of a corner of radius r */
static int corner(int d, int r)
{
    for(int x = 0; x < r; x++) if((r - x) * (r - x) + (r - d) * (r - d) <= r * r + r / 2) return x;
    return r;
}
void card_frame(int x0, int y0, int x1, int y1, bool on, int c0, int c1)
{
    int const r = 6, w = on ? 2 : 1;
    uint16_t const edge = on ? OS_BLACK : CARD_EDGE, in = on ? CARD_FILL : OS_WHITE;
    for(int y = y0 < c0 ? c0 : y0; y <= y1 && y <= c1; y++) {
        int d = y - y0 < y1 - y ? y - y0 : y1 - y, a = d < r ? corner(d, r) : 0;
        int b = d < w ? 9999 : d - w < r - w ? w + corner(d - w, r - w) : w;     /* (the inside's) */
        for(int x = x0 + a; x <= x1 - a; x++) dot(x, y, x - x0 < b || x1 - x < b ? edge : in, c0, c1);
    }
}

int card_text(int x, int y, int w, uint16_t c, bool bold, char const *s, int c0, int c1)
{
    char t[100];
    snprintf(t, sizeof t, "%s", s);
    if(w > 0 && os_text_raw_width(OSF_MENU, t) + bold > w) {
        int room = w - bold - os_text_raw_width(OSF_MENU, "..."), at = (int)strlen(t);
        while(at > 0 && os_text_raw_width(OSF_MENU, t) > room) {
            int k = 0, last = 0;
            while(k < at) { last = k; k += cudb_char_len(t + k); }
            t[at = last] = 0;
        }
        if(at < (int)sizeof t - 4) strcat(t, "...");
    }
    int tw = os_text_raw_width(OSF_MENU, t) + bold;
    /* (a row cut by the status bar is drawn whole, the bar goes over it) */
    if(y > 0 && y <= c1 && y + 17 >= c0) for(int b = 0; b <= bold; b++) os_text_raw(FR_X + x + b, FR_Y + y, OSF_MENU, c, t);
    return x + tw;
}

/* which choice a key is (0 up), counted from the top of the whole list as Casio's popups do (popup.c pick_key):
   1 to 9, 0 the tenth, then A to E with ALPHA; -1: none */
int card_key(int k, int n)
{
    static uint8_t const keys[15] = { K_1, K_2, K_3, K_4, K_5, K_6, K_7, K_8, K_9, K_0, K_XTT, K_FRAC, K_SQRT, K_POW, K_SQUARE };
    bool const alpha = keypad_mod() == 2 || keypad_mod() == 3;
    if(!os_extras) return -1;
    for(int i = alpha ? 10 : 0; i < (alpha ? 15 : 10) && i < n; i++) if(k == keys[i]) return i;
    return -1;
}
int card_number(int x, int y, int i, uint16_t ink, uint16_t bg, int c0, int c1)
{
    static uint8_t const wide[15] = { 5, 3, 2, 1, 1, 0, 0, 0, 0, 0, 1, 1, 2, 3, 5 };
    if(popup_num_dx() || !os_extras || i > 14) return 0;       /* (Settings > Show Option Numbers off) */
    char const t[2] = { i < 9 ? '1' + i : i == 9 ? '0' : 'A' + i - 10, 0 };
    for(int r = 0; r < 15; r++) for(int c = wide[r]; c < 15 - wide[r]; c++) dot(x + c, y + r, ink, c0, c1);
    if(y + 3 >= c0 && y + 12 <= c1) os_text_raw(FR_X + x + (16 - os_text_raw_width(OSF_SMALL, t)) / 2, FR_Y + y + 3, OSF_SMALL, bg, t);
    return 19;
}

int card_cap(int x, int y, char const *key, uint16_t ink, uint16_t bg)
{
    bool tab = !strcmp(key, "~"), lr = !strcmp(key, "<>");
    int w = tab ? 20 : lr ? 26 : os_text_raw_width(OSF_SMALL, key) + 9;
    #define D(px, py) dot(x + (px), y + (py), ink, 0, FR_H - 1)
    for(int r = 0; r < 16; r++) {
        int a = r == 0 || r == 15 ? 2 : r == 1 || r == 14 ? 1 : 0;
        for(int i = a; i < w - a; i++) dot(x + i, y + r, r == 0 || (r >= 13 && r != 14) || i <= a || i >= w - 1 - a ? ink : bg, 0, FR_H - 1);
    }
    if(tab) {
        for(int i = 4; i <= 11; i++) { D(i, 6); D(i, 7); }
        for(int i = 0; i < 4; i++) for(int j = 3 + i; j <= 10 - i; j++) D(8 + i, j);
        for(int j = 2; j <= 11; j++) { D(14, j); D(15, j); }
    }
    else if(lr) for(int i = 0; i < 4; i++) for(int j = -i; j <= i; j++) { D(5 + i, 7 + j); D(20 - i, 7 + j); }
    else os_text_raw(FR_X + x + 5, FR_Y + y + 2, OSF_SMALL, ink, key);
    #undef D
    return w;
}

void card_hints(char const *const *h)
{
    /* (not drect, and no white in the third row: theme.c finds an open tab by that) */
    card_fill(0, CARD_BAR, FR_W - 1, FR_H - 1, OS_BLACK, 0, FR_H - 1);
    int x = 6, y = CARD_BAR + 4;
    for(; h[0]; h += 2) {
        int tw = os_text_width(OSF_MENU, h[1]), kw = !strcmp(h[0], "~") ? 20 : !strcmp(h[0], "<>") ? 26 : os_text_raw_width(OSF_SMALL, h[0]) + 9;
        if(x + kw + 4 + tw > FR_W - 2) break;
        x += card_cap(x, y, h[0], OS_WHITE, OS_BLACK) + 4;
        os_text(FR_X + x, FR_Y + y - 1, OSF_MENU, OS_WHITE, h[1]);
        x += tw + 10;
    }
}

void card_chevron(int x, int y, uint16_t c, bool back)
{
    for(int i = 0; i < 5; i++) for(int k = 0; k < 2; k++) {
        int a = (back ? 4 - i : i) + k;
        dot(x + a, y + i, c, 0, FR_H - 1);
        dot(x + a, y + 8 - i, c, 0, FR_H - 1);
    }
}

/* (Financial, Geometry) */
void card_box(int x0, int y0, int x1, int y1, int r, int w, uint16_t edge, uint16_t in)
{
    for(int y = y0; y <= y1; y++) {
        int d = y - y0 < y1 - y ? y - y0 : y1 - y, a = d < r ? corner(d, r) : 0;
        drect(FR_X + x0 + a, FR_Y + y, FR_X + x1 - a, FR_Y + y, edge);
        if(d < w) continue;
        int b = w + (d - w < r - w ? corner(d - w, r - w) : 0);
        if(in != edge) drect(FR_X + x0 + b, FR_Y + y, FR_X + x1 - b, FR_Y + y, in);
    }
}
uint16_t card_lit(void) { return theme_cur ? TH_T_SEL : OS_BLACK; }
uint16_t card_lit_ink(void) { return theme_cur ? TH_T_SEL_INK : OS_WHITE; }
int card_say(int x, int y, osfont_t f, uint16_t c, int where, char const *s)
{
    int w = os_text_width(f, s);
    os_text(FR_X + x - (where == 1 ? w / 2 : where ? w : 0), FR_Y + y, f, c, s);
    return w;
}
void card_head(char const *t, char const *right)
{
    drect(FR_X + 24, FR_Y, FR_X + FR_W - 1, FR_Y + 22, OS_BLACK);
    card_say(40, 3, OSF_MENU, OS_WHITE, 0, t);
    if(right) card_say(FR_W - 7, 3, OSF_MENU, OS_WHITE, 2, right);
    keypad_mod_icon(FR_X + 16, FR_Y);
}

//--- something typed -------------------------------------------------------------------------------

/* rows it needs over and under a line of digits */
static void over_under(expr_t const *e, int *w, int *hi, int *lo)
{
    int up = 0, dn = 0;
    *w = *hi = *lo = 0;
    if(m2_empty(e)) return;
    m2_measure(e, w, &up, &dn);
    if(up > 8) *hi = up - 2;
    if(dn > 22) *lo = dn - 20;
}
int card_tall(expr_t const *e)
{
    int w, hi, lo;
    over_under(e, &w, &hi, &lo);
    return hi + lo > 90 ? 114 : 24 + hi + lo;
}
void card_field(int x, int y, int w, int tall, expr_t const *e, cursor_t const *c)
{
    int ew, hi, lo;
    card_fill(x, y, x + w - 1, y + tall - 1, OS_WHITE, 0, FR_H - 1);
    if(m2_empty(e)) { if(c) card_fill(x, y + 1, x + 2, y + 22, OS_BLACK, 0, FR_H - 1); return; }
    over_under(e, &ew, &hi, &lo);
    if(!hi && !lo) { field_flat(e, c, x, x + w - 1, y); return; }
    /* a fraction or a root: the whole of it, and the end of a long one */
    int y0, y1, x0, x1, over = c && ew + 6 > w && (c->e != e || c->pos > e->n / 2) ? ew + 6 - w : 0;
    m2_clip_get(&y0, &y1, &x0, &x1);
    m2_clip(y, y + tall - 1);
    m2_clip_x(x, x + w - 1);
    m2_draw(e, x - over, y + hi, c);
    m2_clip(y0, y1);
    m2_clip_x(x0, x1);
}
int card_strip(char const *name, char const *what, int tall)
{
    int x0 = at_mid_x(4), y1 = at_bottom(190), y0 = y1 - tall - 30;
    card_box(x0, y0, x0 + 375, y1, 7, 2, OS_BLACK, OS_WHITE);
    card_say(x0 + 12, y0 + 4, OSF_MENU, OS_BLACK, 0, name);
    if(what) card_say(x0 + 364, y0 + 4, OSF_MENU, OS_BLACK, 2, what);
    return y0 + 25;
//--- a page for one number --------------------------------------------------------------------------

/* w x 24 pixels at x, y become 2w x 48 there: each pixel four, a stair's corners cut (Scale2x) */
static void twice(int x, int y, int w)
{
    enum { H = 24 };
    uint16_t *b = malloc(sizeof *b * (w + 2) * (H + 2)), *at = gint_vram + DWIDTH * (FR_Y + y) + FR_X + x;
    if(!b) return;
    for(int r = -1; r <= H; r++) for(int c = -1; c <= w; c++)
        b[(r + 1) * (w + 2) + c + 1] = at[DWIDTH * (r < 0 ? 0 : r == H ? H - 1 : r) + (c < 0 ? 0 : c == w ? w - 1 : c)];
    for(int r = 0; r < H; r++) for(int c = 0; c < w; c++) {
        uint16_t const *p = b + (r + 1) * (w + 2) + c + 1;
        uint16_t u = p[-(w + 2)], d = p[w + 2], l = p[-1], n = p[1], *o = at + DWIDTH * 2 * r + 2 * c;
        bool cut = u != d && l != n;
        o[0] = cut && l == u ? l : *p;
        o[1] = cut && u == n ? n : *p;
        o[DWIDTH] = cut && l == d ? l : *p;
        o[DWIDTH + 1] = cut && d == n ? n : *p;
    }
    free(b);
}
void card_big(int x, int y, int w, expr_t const *e, cursor_t const *c)
{
    int ew = 0, up = 0, dn = 0;
    card_fill(x, y, x + w - 1, y + 47, OS_WHITE, 0, FR_H - 1);
    if(m2_empty(e)) { if(c) card_fill(x, y + 2, x + 3, y + 45, OS_BLACK, 0, FR_H - 1); return; }
    m2_measure(e, &ew, &up, &dn);
    /* (the cursor's cell after it) */
    if(up + dn <= 26 && ew + 18 <= w / 2) { field_flat(e, c, x, x + w / 2 - 1, y); twice(x, y, w / 2); return; }
    if(up + dn <= 26) { field_flat(e, c, x, x + w - 1, y + 12); return; }
    /* a fraction or a root: the whole of it, and the end of a long one */
    int y0, y1, x0, x1, over = c && c->e == e && c->pos == e->n && ew + 6 > w ? ew + 6 - w : 0, t = (48 - up - dn) / 2;
    m2_clip_get(&y0, &y1, &x0, &x1);
    m2_clip(y - 4, y + 51);
    m2_clip_x(x, x + w - 1);
    m2_draw(e, x - over, y + (t > 0 ? t : 0) + (up > 8 ? up - 8 : 0), c);
    m2_clip(y0, y1);
    m2_clip_x(x0, x1);
}
void card_big_text(int x, int y, int w, osfont_t f, char const *s, int cur, bool right)
{
    int tw = os_text_width(f, s), dy = f == OSF_MENU || f == OSF_BOLD ? 3 : 0, k = 2 * tw + 6 <= w ? 2 : 1;
    if(right) { int in = w - k * tw - 6; if(in > 0) { x += in; w -= in; } }
    int at = y + (k == 1 ? 12 : 0);
    card_say(x, at + dy, f, OS_BLACK, 0, s);
    if(cur >= 0) card_fill(x + cur, at + 1, x + cur + 1, at + 22, OS_BLACK, 0, FR_H - 1);
    if(k == 2) twice(x, y, w / 2 < tw + 3 ? w / 2 : tw + 3);
}
void card_input(card_input_t const *p, expr_t const *e, cursor_t const *c)
{
    int R = at_right(376), top = 79, uw = p->unit ? os_text_width(OSF_LARGE, p->unit) + 14 : 0;
    card_head(p->head, NULL);
    card_say(12, 28, OSF_LARGE, OS_BLACK, 0, p->name);
    if(p->what) card_say(12, 54, OSF_MENU, OS_BLACK, 0, p->what);
    card_box(7, top, R, top + 59, 9, 2, OS_BLACK, OS_WHITE);
    card_big(16, top + 6, R - 24 - uw, e, c);
    if(p->unit) card_say(R - 10, top + 18, OSF_LARGE, OS_BLACK, 2, p->unit);
    for(int i = 0, half = (R - 7 - 8) / 2; p->pick[0] && i < 2; i++) {
        int x = 7 + i * (half + 8), y = top + 68;
        bool on = i == p->on;
        card_box(x, y, x + half, y + 28, 9, 1, on ? card_lit() : CARD_EDGE, on ? card_lit() : OS_WHITE);
        card_say(x + half / 2, y + 6, OSF_MENU, on ? card_lit_ink() : OS_BLACK, 1, p->pick[i]);
    }
    card_hints(p->keys);
}
