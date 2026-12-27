/* CGOS: Casio's fonts, read from the OS image in flash (OS 02.20).

   Proportional fonts: a glyph block and an index of 256 entries
   (offset16, width16), big-endian; (0, 0) = no glyph. A glyph is `rows`
   rows of 1 byte (width <= 8) or 2 bytes (wider), leftmost pixel in the
   MSB. The width is also the advance.

   OSF_MATH: fixed cells of 24 rows x 3 bytes (72 bytes) at 0x8049b184 + 72 n,
   drawn with column 0 at the pen and row 0 at the top of the 24 px line;
   advance 18 px. The cell for a Casio code comes from the OS's own lookup
   (0x80076558): one-byte codes 0x00-0xD8 are cells 0-216; two-byte codes
   are first cell + second byte, with E7 -> 218, E6 -> 394, E5 -> 649,
   7F -> 903 (found and checked by the glyph survey, osdata/glyphs/REPORT.md).

   Offsets found in the OS image and checked pixel for pixel against the
   emulator: see ~/dev/cg100/CG100-KNOWLEDGE.md (laptop). */
#include "osfont.h"
#include "lang.h"
#include "cost.h"
#include "chars_own.h"
#include "chars_vi.h"
#include <gint/display.h>
#include <stddef.h>
#include <string.h>

/* V200LANG: here, with nothing in the other language, for the test programs that link the fonts and not lang.c */
uint8_t lang_cur = LANG_EN, lang_page = LANG_APP;
bool lang_last, lang_ours;
__attribute__((weak)) char const *lang_find(char const *s) { return s; }
__attribute__((weak)) char const *lang_words(char const *s) { return s; }
__attribute__((weak)) void lang_picture(int x, int y, bopti_image_t const *img, int left, int top, int w, int h)
{
    (void)x; (void)y; (void)img; (void)left; (void)top; (void)w; (void)h;
}

typedef struct { uint32_t data, index; uint8_t rows; } propfont_t;

static propfont_t const fonts[] = {
    [OSF_MENU]   = { 0x804b4e1c, 0x804b6040, 18 },
    [OSF_BOLD]   = { 0x804baac8, 0x804bb2f0, 18 },
    [OSF_SMALL]  = { 0x804bb718, 0x804bbbb2, 11 },
    [OSF_SERIF]  = { 0x804bccc6, 0x804bd2c0, 11 },
    [OSF_NARROW] = { 0x804bd75c, 0x804bde7c, 16 },
};

/* Two-byte codes in the menu font: lead byte -> the page's own font */
static propfont_t const pages[] = {
    { 0x804b6956, 0x804b8606, 18 },   /* E5 */
    { 0x804b8a06, 0x804ba6c8, 18 },   /* E6 */
    { 0x804baac8, 0x804bb2f0, 18 },   /* E7 */
    { 0x804b6440, 0x804b6506, 18 },   /* 7F */
};

/* V200LANG: the condensed font's accented letters: capitals, small letters (the OS's own choice, 0x801e69a2) */
static propfont_t const narrow_pages[] = {
    { 0x804be27c, 0x804be56c, 16 },   /* E5 */
    { 0x804be96c, 0x804bebec, 16 },   /* E6 */
};

static propfont_t const *page_of(unsigned char lead)
{
    switch(lead) {
    case 0xE5: return &pages[0];
    case 0xE6: return &pages[1];
    case 0xE7: return &pages[2];
    case 0x7F: return &pages[3];
    default:   return NULL;
    }
}

#define MATH_BASE  0x8049b184u
#define MATH_ADV   18

#ifdef M2_HOST
extern uint8_t const *m2_os;      /* simulator: the OS image, file offset = address - 0x80000000 */
#define OS_AT(a) (m2_os + ((a) - 0x80000000u))
#else
#define OS_AT(a) ((uint8_t const *)(a))
#endif

/* OS 02.00 (model 875; Critor's Graph Math+, 6 Dec: big text was garbage).
   Checked byte for byte against os-2.00-cu-875.bin: the font block
   0x8049b184-0x804be27c (math cells, math2d's small cells, the proportional
   fonts; the narrow one's index ends there, its a-z past 0x804be000)
   is 472056 bytes lower, the string block 0x801a1e00-0x801aa880
   (catalog.c, dist.c) 366584 lower. Any other version: as 02.20.
   V200SELFTEST: and the other places the Catalog's names are in (catalog_data.h,
   cat_windows): 288 of its 482 were read from where 02.00 has something else. */
static int rom_ver = -1;          /* 0: 02.20 addresses, 1: 02.00 */
uint32_t os_rom(uint32_t a)
{
    if(rom_ver < 0) rom_ver = !memcmp(OS_AT(0x80020020u), "02.00.0000", 10);
    if(!rom_ver) return a;
    if(a >= 0x8049b184u && a < 0x804bf000u) return a - 472056u;
    if(a >= 0x801a1e00u && a < 0x801aa880u) return a - 366584u;
    if(a >= 0x801af6d0u && a < 0x801afa00u) return a - 365376u;
    if(a >= 0x804e4100u && a < 0x804e7400u) return a - 488904u;
    if(a >= 0x80405b00u && a < 0x80407600u) return a - 417000u;
    if(a >= 0x806f6a44u && a < 0x80708e00u) return a - 489200u;     /* Python's word table and its two modules (py_text.c) */
    return a;
}

static void plot(int x, int y, uint16_t color)
{
    if((unsigned)x < DWIDTH && (unsigned)y < DHEIGHT)
        gint_vram[DWIDTH * y + x] = color;
}

__attribute__((optimize("O2")))
static int prop_char(int x, int y, propfont_t const *f, unsigned c, uint16_t color, int draw)
{
    COST(draw ? COST_GLYPH : COST_MEASURE);
    uint8_t const *e = OS_AT(os_rom(f->index + 4 * (c & 0xff)));     /* (V200HOLD: found once, not for each byte) */
    int off = (e[0] << 8) | e[1];
    int w = (e[2] << 8) | e[3];
    if(!w)
        return 0;
    if(draw) {
        /* OPT1: the glyph's bytes found once (one block of the font: os_rom), each row walked only up
           to its last set bit (bits past the width are never drawn, as before) */
        int bpr = (w <= 8) ? 1 : w <= 16 ? 2 : 3;      /* V110G3D: the ring with a chevron is 17 wide */
        uint8_t const *g = OS_AT(os_rom(f->data + off));
        unsigned top = 1u << (8 * bpr - 1), keep = (1u << (8 * bpr)) - 1;
        unsigned mask = w >= 8 * bpr ? keep : keep & ~((1u << (8 * bpr - w)) - 1);
        bool inside = x >= 0 && y >= 0 && x <= DWIDTH - 8 * bpr && y <= DHEIGHT - f->rows;    /* (x may be near INT_MAX) */
        for(int r = 0; r < f->rows; r++, g += bpr) {
            unsigned bits = bpr == 2 ? (g[0] << 8) | g[1] : bpr == 3 ? (g[0] << 16) | (g[1] << 8) | g[2] : g[0];
            bits &= mask;
            if(inside) {                    /* V200HOLD: the whole glyph is on the screen: no check per pixel */
                for(uint16_t *p = gint_vram + DWIDTH * (y + r) + x; bits; p++, bits = (bits << 1) & keep)
                    if(bits & top) *p = color;
                continue;
            }
            for(int i = 0; bits; i++, bits = (bits << 1) & keep)
                if(bits & top)
                    plot(x + i, y + r, color);
        }
    }
    return w;
}

/* V200CHARS: our own characters (E8 21 on; no Casio character starts with E8): tools/mkchars.py. r[0..17]: the rows of the
   menu font's character code, the leftmost column in bit 23; its width, 0: none */
static int menu_rows(unsigned code, uint32_t r[18])
{
    propfont_t const *f = code > 0xff ? page_of((unsigned char)(code >> 8)) : &fonts[OSF_MENU];
    uint8_t const *e = OS_AT(os_rom(f->index + 4 * (code & 0xff)));
    int w = e[2] << 8 | e[3], bpr = (w + 7) / 8;
    uint8_t const *g = OS_AT(os_rom(f->data + (e[0] << 8 | e[1])));
    if(w > 24) return 0;
    for(int i = 0; i < 18; i++) {
        r[i] = 0;
        for(int k = 0; k < bpr; k++) r[i] |= (uint32_t)*g++ << (16 - 8 * k);
    }
    return w;
}
static int own_rows(unsigned c, uint32_t r[18])
{
    memset(r, 0, 18 * sizeof *r);
    if(c < OWN_FIRST || c >= OWN_FIRST + OWN_ALL) return 0;
    c -= OWN_FIRST;
    if(c < OWN_PICS) {
        uint8_t const *b = own_bits + 3 * own_pic[c].at;
        for(int i = 0; i < own_pic[c].n; i++, b += 3) r[own_pic[c].y + i] = ((uint32_t)b[0] << 16 | b[1] << 8 | b[2]) >> 1;
        return own_pic[c].w + 2;                /* (a column free on each side, as Casio's have) */
    }
    c -= OWN_PICS;
    int w = menu_rows(own_letter[c].base, r), how = own_letter[c].how, x = own_letter[c].x;
    if(!w) return 0;
    if(how & OWN_DOTLESS) for(int i = 0; i < 5; i++) r[i] = 0;
    if(how & OWN_SQUEEZE) for(int t = 0; t < 2; t++) {      /* two rows out of its long strokes, the rest one lower */
        int at = t ? 11 : 4, d = t ? -1 : 1;
        while(at > 2 && at < 13 && (r[at] != r[at - 1] || r[at] != r[at + 1])) at += d;
        if(at <= 2 || at >= 13) at = t ? 10 : 5;
        for(; at > 0; at--) r[at] = r[at - 1];
    }
    if(how & OWN_MIRROR) for(int i = 0; i < 18; i++) {
        uint32_t m = 0;
        for(int k = 0; k < w; k++) if(r[i] >> (23 - k) & 1) m |= 1u << (24 - w + k);
        r[i] = m;
    }
    uint32_t all = 0;
    for(int i = 0; i < 18; i++) all |= r[i];
    int a = 0, b = 23, mk = own_letter[c].mark, mw = own_mark[mk].w;
    while(a < 23 && !(all >> (23 - a) & 1)) a++;
    while(b > 0 && !(all >> (23 - b) & 1)) b--;
    if(x == -1) x = (a + b + 1 - mw) / 2;
    if(x == -2) x = b + 1 - mw;
    if(x < 0) x = 0;
    for(int i = 0; i < own_mark[mk].n; i++) r[own_letter[c].y + i] |= (uint32_t)own_mark[mk].bits[i] << 8 >> x;
    return own_mark[mk].w > 1 && x + mw + 1 > w ? x + mw + 1 : w;
}
/* (not a part of run(), which draws every letter there is: with this in it each took longer) */
static __attribute__((noinline)) int own_char(int x, int y, unsigned c, uint16_t color, int draw)
{
    uint32_t r[18];
    int w = own_rows(c, r);
    if(draw) for(int i = 0; i < 18; i++) for(int k = 0; r[i]; k++, r[i] = (r[i] << 1) & 0xffffff)
        if(r[i] & 0x800000) plot(x + k, y + i, color);
    return w;
}

/* V200VI: Vietnamese (E9 80 on, chars_vi.h): the plain letter of the font in use with its marks drawn on it, a letter squeezed
   shorter where the font's line has no room over it. r[0..23]: a row's columns from bit 31 */
typedef struct { uint8_t w, h; uint16_t bits[4]; } vimark_t;      /* (the leftmost column is bit w - 1) */
static vimark_t const vi_mods[5] = { { 0, 0, { 0 } },
    { 5, 2, { 0x0E, 0x1B } },                   /* circumflex */
    { 5, 2, { 0x11, 0x0E } },                   /* breve */
    { 3, 3, { 0x3, 0x1, 0x2 } },                /* horn */
    { 5, 1, { 0x1F } } };                       /* the bar of d */
static vimark_t const vi_tones[6] = { { 0, 0, { 0 } },
    { 3, 2, { 0x6, 0x3 } },                     /* grave */
    { 3, 2, { 0x3, 0x6 } },                     /* acute */
    { 3, 3, { 0x6, 0x1, 0x2 } },                /* hook */
    { 6, 2, { 0x1A, 0x2C } },                   /* tilde */
    { 2, 2, { 0x3, 0x3 } } };                   /* dot below */
/* (the maths font's strokes are three pixels wide: marks of its own) */
static vimark_t const vi_big_mods[5] = { { 0, 0, { 0 } },
    { 8, 3, { 0x18, 0x7E, 0xC3 } }, { 8, 3, { 0xC3, 0x7E, 0x3C } }, { 4, 4, { 0x3, 0x7, 0x6, 0xC } }, { 8, 2, { 0xFF, 0xFF } } };
static vimark_t const vi_big_tones[6] = { { 0, 0, { 0 } },
    { 5, 3, { 0x18, 0x0E, 0x03 } }, { 5, 3, { 0x03, 0x0E, 0x18 } }, { 5, 4, { 0x1E, 0x03, 0x0E, 0x0C } },
    { 8, 3, { 0x73, 0xFF, 0xCE } }, { 3, 3, { 0x7, 0x7, 0x7 } } };

/* mark m, its top left at (x, y) of r */
static void vi_put(uint32_t r[24], vimark_t const *m, int x, int y)
{
    for(int j = 0; j < m->h; j++) for(int i = 0; i < m->w; i++)
        if(m->bits[j] >> (m->w - 1 - i) & 1 && (unsigned)(y + j) < 24 && (unsigned)(x + i) < 32) r[y + j] |= 0x80000000u >> (x + i);
}

/* the columns in use: *a to *b */
static void vi_ink(uint32_t const r[24], int *a, int *b)
{
    uint32_t all = 0;
    for(int i = 0; i < 24; i++) all |= r[i];
    *a = 0; *b = 31;
    while(*a < 31 && !(all << *a & 0x80000000u)) ++*a;
    while(*b > 0 && !(all >> (31 - *b) & 1)) --*b;
}

/* the letter of E9 n in font: its rows, its width (0: none) */
static int vi_rows(osfont_t font, unsigned n, uint32_t r[24])
{
    memset(r, 0, 24 * sizeof *r);
    if(n < VI_FIRST || n >= VI_FIRST + VI_ALL) return 0;
    n -= VI_FIRST;
    bool math = font == OSF_MATH || font == OSF_LARGE;
    unsigned char base = (unsigned char)vi_letter[n].base;
    int mod = vi_letter[n].mod, tone = vi_letter[n].tone, rows, w;
    vimark_t const *mods = math ? vi_big_mods : vi_mods, *tones = math ? vi_big_tones : vi_tones;
    if(math) {
        uint8_t const *g = OS_AT(os_rom(MATH_BASE + 72 * base));
        for(int i = 0; i < 24; i++, g += 3) r[i] = (uint32_t)g[0] << 24 | (uint32_t)g[1] << 16 | (uint32_t)g[2] << 8;
        rows = 24; w = 18;
    } else {
        propfont_t const *f = &fonts[font];
        uint8_t const *e = OS_AT(os_rom(f->index + 4 * base));
        w = e[2] << 8 | e[3]; rows = f->rows;
        uint8_t const *g = OS_AT(os_rom(f->data + (e[0] << 8 | e[1])));
        int bpr = (w + 7) / 8;
        if(!w || w > 16) return 0;
        for(int i = 0; i < rows; i++) for(int j = 0; j < bpr; j++) r[i] |= (uint32_t)*g++ << (24 - 8 * j);
    }
    int top = 0, bot = rows - 1;
    while(top < rows - 1 && !r[top]) top++;
    while(bot > top && !r[bot]) bot--;
    if(base == 'i' && tone != 5) {          /* (its dot goes, but under a dot below: the blank row under it ends it) */
        while(top < bot && r[top]) r[top++] = 0;
        while(top < bot && !r[top]) top++;
    }
    int a, b;
    vi_ink(r, &a, &b);
    /* a column free on the left and room on the right for what stands over the letter */
    int left = math ? 5 : 3;
    for(int i = 0; i < 24; i++) r[i] >>= left;
    a += left; b += left;

    vimark_t const *over = mod == 1 || mod == 2 ? &mods[mod] : NULL, *t = tone && tone < 5 ? &tones[tone] : NULL;
    int mh = over ? over->h : 0, th = t ? t->h : 0;
    /* one mark over the other where there is room for both, else the tone to the right of the other */
    bool stack = over && t && (top >= mh + th || (math && base >= 'a'));
    int need = stack ? mh + th : mh > th ? mh : th;
    if(need) need += math || top > need || base < 'a' ? 1 : 0;      /* (a row between, where one can be had) */
    if(need > rows - 1) need = rows - 1;
    while(top < need && top < bot) {        /* rows out of its long strokes, the rest one lower */
        int at = (top + bot) / 2, d = 0;
        for(int s = 0; s < bot - top; s++) {
            int c = at + (s & 1 ? (s + 1) / 2 : -(s / 2));
            if(c > top + 1 && c < bot - 1 && r[c] == r[c - 1] && r[c] == r[c + 1]) { d = c; break; }
        }
        if(!d) d = top + 2 < bot ? top + 2 : bot;
        for(; d > top; d--) r[d] = r[d - 1];
        r[top++] = 0;
    }
    int mid = (a + b + 1) / 2;
    int high = over && t ? (stack ? mh + th : mh > th ? mh : th) : mh + th;       /* (the rows the marks take) */
    int my = top - mh - (need > high ? 1 : 0);
    if(my < 0) my = 0;
    if(over) vi_put(r, over, mid - (over->w + 1) / 2, my);
    if(t) {
        int x = mid - t->w / 2, y = top - th - (need > th ? 1 : 0);
        if(over) {
            if(stack) y = my - th;
            else { x = mid + (over->w + 1) / 2 - (math ? 1 : 0); if(x > b + 2 - t->w) x = b + 2 - t->w; y = my + mh - th; }
        }
        vi_put(r, t, x, y < 0 ? 0 : y);
    }
    if(tone == 5) {
        /* two pixels square (three in the maths font), a row clear of the letter where the line has it; y: right of its tail */
        vimark_t const *dot = &tones[5];
        int y = bot + 2, x = mid - dot->w / 2;
        if(y + dot->h > rows + 1) y = rows + 1 - dot->h;      /* (a row past the line, as a tail may be, rather than on the letter) */
        if(base == 'y') x = b;
        vi_put(r, dot, x, y);
    }
    if(mod == 3) vi_put(r, &mods[3], b - (math ? 2 : 1), top > 1 ? top - (math ? 2 : 1) : 0);
    if(mod == 4) {                          /* d: across its stem, on the right; D: on the left */
        if(base == 'd') vi_put(r, &mods[4], b - (math ? 6 : 3), top + (math ? 3 : 2));
        else vi_put(r, &mods[4], a - (math ? 2 : 1), (top + bot) / 2);
    }

    /* from column 0 again, one free */
    int a2, b2;
    vi_ink(r, &a2, &b2);
    int shift = a2 - (math ? 3 : 1);
    if(shift > 0) for(int i = 0; i < 24; i++) r[i] <<= shift; else if(shift < 0) for(int i = 0; i < 24; i++) r[i] >>= -shift;
    b2 -= shift;
    return math || b2 + 1 > w ? b2 + (mod || tone != 5 ? 1 : 2) : w;
}

static void vi_draw(int x, int y, uint32_t const r[24], uint16_t color)
{
    for(int i = 0; i < 24; i++) {
        uint32_t bits = r[i];
        for(int j = 0; bits; j++, bits <<= 1) if(bits & 0x80000000u) plot(x + j, y + i, color);
    }
}

/* a character in one of the proportional fonts: the two smallest (11 rows) have no room for the marks: the plain letter */
static __attribute__((noinline)) int vi_char(int x, int y, osfont_t font, unsigned n, uint16_t color, int draw)
{
    if(font == OSF_SMALL || font == OSF_SERIF) {
        if(n < VI_FIRST || n >= VI_FIRST + VI_ALL) return 0;
        return prop_char(x, y, &fonts[font], (unsigned char)vi_letter[n - VI_FIRST].base, color, draw);
    }
    uint32_t r[24];
    int w = vi_rows(font, n, r);
    if(draw && w) vi_draw(x, y, r, color);
    return w;
}

/* Cell of a Casio character at s; *len gets its byte length. -1 if none. */
int math_cell(unsigned char const *s, int *len)
{
    static struct { uint8_t lead; uint8_t last; int16_t first; } const pages[] = {
        { 0xE7, 0xAF, 218 }, { 0xE6, 0xFE, 394 }, { 0xE5, 0xFD, 649 }, { 0x7F, 0xC7, 903 },
    };
    for(unsigned i = 0; i < sizeof pages / sizeof *pages; i++)
        if(s[0] == pages[i].lead) {
            *len = 2;
            return (s[1] <= pages[i].last) ? pages[i].first + s[1] : -1;
        }
    if(s[0] == 0xE8 && s[1]) { *len = 2; return 0xD8; }     /* (ours: not in this font: the empty box) */
    if(s[0] == VI_LEAD && s[1]) { *len = 2; return -2; }     /* (V200VI: drawn apart, vi_rows) */
    *len = 1;
    return (s[0] <= 0xD8) ? s[0] : -1;
}

static void math_char(int x, int y, int cell, uint16_t color)
{
    COST(COST_GLYPH);
    if(cell < 0)
        return;
    uint8_t const *g = OS_AT(os_rom(MATH_BASE + 72 * cell));      /* OPT1: as prop_char */
    for(int r = 0; r < 24; r++, g += 3) {
        uint32_t bits = (g[0] << 16) | (g[1] << 8) | g[2];
        for(int i = 0; bits; i++, bits = (bits << 1) & 0xffffff)
            if(bits & 0x800000)
                plot(x + i, y + r, color);
    }
}

/* V110FILES: OSF_LARGE: a maths cell's inked columns (lo, the first; the width, 0 for an empty cell) */
static int cell_ink(int cell, int *lo)
{
    if(cell < 0) { *lo = 0; return 0; }
    uint8_t const *g = OS_AT(os_rom(MATH_BASE + 72 * cell));
    uint32_t all = 0;
    for(int r = 0; r < 24; r++, g += 3) all |= (g[0] << 16) | (g[1] << 8) | g[2];
    if(!all) { *lo = 0; return 0; }
    int a = 0, b = 23;
    while(!(all & (0x800000u >> a))) a++;
    while(!(all & (0x800000u >> b))) b--;
    *lo = a;
    return b - a + 1;
}

/* V200LANG: the small, bold and serif fonts have no accented letters (the OS writes its languages in none of them):
   the plain letter, with its accent over it where the letter leaves room, else in the row above */
static int accented(int x, int y, propfont_t const *f, bool capital, int code, uint16_t color, int draw)
{
    static char const base[] = " AAAAAAACEEEEIIIIINOOOOOOUUUU";       /* 01 to 1C; the accent by its place in the five */
    /*                          grave acute circumflex tilde dieresis ring cedilla */
    static uint8_t const mark[] = " 0123456" "6" "0124" "0124" "\0" "3" "012345" "0124";
    static uint8_t const bits[7][2] = { { 4, 2 }, { 1, 2 }, { 2, 5 }, { 5, 10 }, { 0, 5 }, { 2, 2 }, { 2, 4 } };
    int c = code == 0x1F ? 's' : code == 0x20 ? 'Y' : code == 0x25 ? 'O' : code <= 0x1C ? base[code] : ' ';
    if(!capital && c >= 'A' && c <= 'Z') c += 32;
    int w = prop_char(x, y, f, (unsigned)c, color, draw), m = code <= 0x1C ? mark[code] - '0' : -1;
    if(lang_cur == LANG_VI) m = -1;      /* (V200VI: here its own letters have no marks, so none has: not half a word's) */
    if(!draw || m < 0 || m > 6 || w < 3) return w;
    int top = f->rows == 11 ? (capital ? -2 : 1) : (capital ? 1 : 3), at = x + (w - 4) / 2;
    if(m == 6) top = f->rows - (f->rows == 11 ? 1 : 3);
    for(int r = 0; r < 2; r++) for(int i = 0; i < 4; i++)
        if(bits[m][r] >> (m == 3 ? 3 - i : 2 - i < 0 ? 31 : 2 - i) & 1) plot(at + i, y + top + r, color);
    return w;
}

static int run(int x, int y, osfont_t font, uint16_t color, char const *s, int draw)
{
    if(font == OSF_LARGE) {
        while(*s) {
            int len, lo, cell = math_cell((unsigned char const *)s, &len);
            if(cell == -2) {
                uint32_t r[24];
                int a = 0, b = 0, got = vi_rows(font, (unsigned char)s[1], r);
                if(got) vi_ink(r, &a, &b);
                if(got && draw) vi_draw(x - a, y, r, color);
                x += got ? b - a + 3 : 7;
                s += len;
                continue;
            }
            int w = cell_ink(cell, &lo);
            if(draw && w) math_char(x - lo, y, cell, color);
            x += w ? w + 2 : 7;         /* (a space: as wide as the menu font's, scaled) */
            s += len;
        }
        return x - 2;
    }
    if(font == OSF_MATH) {
        while(*s) {
            int len, cell = math_cell((unsigned char const *)s, &len);
            if(cell == -2) {
                uint32_t r[24];
                if(vi_rows(font, (unsigned char)s[1], r) && draw) vi_draw(x, y, r, color);
            } else if(draw)
                math_char(x, y, cell, color);
            x += MATH_ADV;
            s += len;
        }
        return x;
    }
    propfont_t const *f = &fonts[font];
    for(; *s; s++) {
        if((unsigned char)*s < 0x7F) { x += prop_char(x, y, f, (unsigned char)*s, color, draw); continue; }     /* (ASCII, nearly all there is) */
        if((unsigned char)*s == 0xE8 && s[1]) { s++; x += own_char(x, y, (unsigned char)*s, color, draw); continue; }
        if((unsigned char)*s == VI_LEAD && s[1]) { s++; x += vi_char(x, y, font, (unsigned char)*s, color, draw); continue; }
        propfont_t const *pg = (font == OSF_MENU) ? page_of((unsigned char)*s) : NULL;
        if(font != OSF_MENU && ((unsigned char)*s == 0xE5 || (unsigned char)*s == 0xE6) && s[1] >= 1 && s[1] <= 0x25) {
            if(font == OSF_NARROW) pg = &narrow_pages[(unsigned char)*s - 0xE5];
            else { bool upper = (unsigned char)*s++ == 0xE5; x += accented(x, y, f, upper, *s, color, draw); continue; }
        }
        if(pg == &pages[3] && (unsigned char)s[1] == 0x53) {
            /* PFIX2: infinity (7F 53): the menu font's 7F page stops before it; drawn here */
            static uint16_t const inf[6] = { 0x306, 0x489, 0x451, 0x451, 0x489, 0x306 };
            for(int r = 0; draw && r < 6; r++) for(int i = 0; i < 11; i++)
                if((inf[r] >> (10 - i)) & 1) plot(x + i, y + 7 + r, color);
            x += 13;
            s++;
            continue;
        }
        if(pg && s[1]) { s++; x += prop_char(x, y, pg, (unsigned char)*s, color, draw); }
        else x += prop_char(x, y, f, (unsigned char)*s, color, draw);
    }
    return x;
}

#ifdef M2_HOST
__attribute__((weak)) void sim_lang_log(int x, int y, int font, char const *en, char const *t);     /* sim.c: SIM_LANGLOG */
__attribute__((weak)) void sim_raw_log(int x, int y, int font, char const *str);        /* sim.c: SIM_TEXTLOG */
#endif
int os_text(int x, int y, osfont_t font, uint16_t color, char const *str)
{
    char const *t = TR(str);
#ifdef M2_HOST
    if(sim_lang_log) sim_lang_log(x, y, font, str, t);
#endif
    return run(x, y, font, color, t, 1);
}

int os_text_width(osfont_t font, char const *str)
{
    return run(0, 0, font, 0, TR(str), 0);
}

int os_text_raw(int x, int y, osfont_t font, uint16_t color, char const *str)
{
#ifdef M2_HOST
    if(sim_raw_log) sim_raw_log(x, y, font, str);
#endif
    return run(x, y, font, color, str, 1);
}

int os_text_raw_width(osfont_t font, char const *str)
{
    return run(0, 0, font, 0, str, 0);
}

int os_text_height(osfont_t font)
{
    return (font == OSF_MATH || font == OSF_LARGE) ? 24 : fonts[font].rows;
}
