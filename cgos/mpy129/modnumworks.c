/* CG100+ (V210NUMPY): the two modules of NumWorks' Python that Casio's has not, so that scripts written for it run: kandinsky (its screen,
   320 x 222: src/py_nw.c) and ion (its keys: each is the one here that does or says the same) */
#include "py/runtime.h"
#include "py/objstr.h"
#include "../mpy/mpy.h"
#include "mpy129.h"
#include <stdlib.h>
#include <string.h>

static uint16_t *screen(void)
{
    uint16_t *p = mpy_app_nw();
    if(!p) m_malloc_fail(NW_W * NW_H * 2);
    return p;
}
/* (a part of a colour may; and a place, where theirs says no be a decimal: x += 0.5) */
static int place(mp_obj_t o) { return mp_obj_is_float(o) ? (int)mp_obj_get_float(o) : mp_obj_get_int(o); }
static uint16_t rgb(int r, int g, int b) { return (r & 0xf8) << 8 | (g & 0xfc) << 3 | (b & 0xff) >> 3; }
/* (248, 252, 248), "red", "r", "#ff0000", "0.5" (a grey) */
static uint16_t colour(mp_obj_t o)
{
    static struct { char name[8], letter; uint8_t r, g, b; } const names[] = { { "black", 'k', 0, 0, 0 }, { "white", 'w', 255, 255, 255 }, { "red", 'r', 255, 0, 0 },
        { "green", 'g', 0x50, 0xc1, 0x02 }, { "blue", 'b', 0, 0, 255 }, { "yellow", 'y', 255, 255, 0 }, { "cyan", 0, 0, 255, 255 }, { "magenta", 0, 0xff, 0x05, 0x88 },
        { "orange", 0, 0xfe, 0x87, 0x1f }, { "purple", 0, 0x6e, 0x2d, 0x79 }, { "brown", 0, 0x8d, 0x73, 0x50 }, { "pink", 0, 0xff, 0x99, 0xaa }, { "gray", 0, 0xa7, 0xa7, 0xa7 },
        { "grey", 0, 0xa7, 0xa7, 0xa7 } };      /* (the shades NumWorks has for the names) */
    if(mp_obj_is_int(o)) mp_raise_TypeError(MP_ERROR_TEXT("Int are not colors"));
    if(!mp_obj_is_str(o)) {
        mp_obj_t *v;
        size_t n;
        mp_obj_get_array(o, &n, &v);
        if(n != 3) mp_raise_TypeError(MP_ERROR_TEXT("Color needs 3 components"));
        return rgb(place(v[0]), place(v[1]), place(v[2]));
    }
    char const *s = mp_obj_str_get_str(o);
    char *end;
    for(unsigned i = 0; i < sizeof names / sizeof *names; i++) if(!strcmp(s, names[i].name) || (s[0] && s[0] == names[i].letter && !s[1])) return rgb(names[i].r, names[i].g, names[i].b);
    if(*s == '#' && strlen(s) == 7) { long v = strtol(s + 1, &end, 16); if(!*end) return rgb(v >> 16, v >> 8 & 0xff, v & 0xff); }
    if((*s >= '0' && *s <= '9') || *s == '.') { double g = strtod(s, &end); if(!*end && g <= 1) { int v = (int)(g * 255); return rgb(v, v, v); } }
    mp_raise_ValueError(MP_ERROR_TEXT("Invalid syntax for color"));
}
static mp_obj_t tuple(uint16_t c)
{
    mp_obj_t t[3] = { MP_OBJ_NEW_SMALL_INT(c >> 8 & 0xf8), MP_OBJ_NEW_SMALL_INT(c >> 3 & 0xfc), MP_OBJ_NEW_SMALL_INT(c << 3 & 0xf8) };
    return mp_obj_new_tuple(3, t);
}

static mp_obj_t nw_color(size_t n, mp_obj_t const *a)
{
    if(n == 2) mp_raise_TypeError(MP_ERROR_TEXT("color takes 1 or 3 arguments"));
    return tuple(n == 3 ? rgb(place(a[0]), place(a[1]), place(a[2])) : colour(a[0]));
}
static MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(nw_color_obj, 1, 3, nw_color);
static mp_obj_t nw_get_pixel(mp_obj_t xo, mp_obj_t yo)
{
    int x = place(xo), y = place(yo);
    return tuple((unsigned)x < NW_W && (unsigned)y < NW_H ? screen()[NW_W * y + x] : 0);
}
static MP_DEFINE_CONST_FUN_OBJ_2(nw_get_pixel_obj, nw_get_pixel);
static void fill(int x, int y, int w, int h, uint16_t c)
{
    if(w < 0) { x += w; w = -w; }
    if(h < 0) { y += h; h = -h; }
    int x1 = x + w > NW_W ? NW_W : x + w, y1 = y + h > NW_H ? NW_H : y + h;
    if(x < 0) x = 0;
    if(y < 0) y = 0;
    if(x >= x1 || y >= y1) return;
    uint16_t *p = screen();
    for(int r = y; r < y1; r++) for(int i = x; i < x1; i++) p[NW_W * r + i] = c;
    mpy_app_nw_drew(y, y1 - 1);
    mpy129_work(1 + (x1 - x) * (y1 - y) / 64);
}
static mp_obj_t nw_set_pixel(mp_obj_t x, mp_obj_t y, mp_obj_t c) { fill(place(x), place(y), 1, 1, colour(c)); return mp_const_none; }
static MP_DEFINE_CONST_FUN_OBJ_3(nw_set_pixel_obj, nw_set_pixel);
static mp_obj_t nw_fill_rect(size_t n, mp_obj_t const *a) { (void)n; fill(place(a[0]), place(a[1]), place(a[2]), place(a[3]), colour(a[4])); return mp_const_none; }
static MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(nw_fill_rect_obj, 5, 5, nw_fill_rect);
static mp_obj_t nw_draw_string(size_t n, mp_obj_t const *a)
{
    char const *s = mp_obj_str_get_str(a[0]);
    int x0 = place(a[1]), x = x0, y = place(a[2]);
    uint16_t ink = n > 3 ? colour(a[3]) : 0, paper = n > 4 ? colour(a[4]) : 0xffff;
    screen();
    for(; *s; s++) {
        if(*s == '\n') { x = x0; y += 18; continue; }
        if((*s & 0xc0) == 0x80) continue;           /* (a sign of several bytes is one place) */
        if(x > -10 && x < NW_W && y > -18 && y < NW_H) {
            mpy_app_nw_char(x, y, (uint8_t)*s, ink, paper);
            mpy_app_nw_drew(y < 0 ? 0 : y, y + 17 < NW_H ? y + 17 : NW_H - 1);
        }
        x += 10;
        mpy129_work(4);
    }
    return mp_const_none;
}
static MP_DEFINE_CONST_FUN_OBJ_VAR_BETWEEN(nw_draw_string_obj, 3, 5, nw_draw_string);
static mp_rom_map_elem_t const kandinsky_table[] = {
    { MP_ROM_QSTR(MP_QSTR___name__), MP_ROM_QSTR(MP_QSTR_kandinsky) },
    { MP_ROM_QSTR(MP_QSTR_color), MP_ROM_PTR(&nw_color_obj) },
    { MP_ROM_QSTR(MP_QSTR_get_pixel), MP_ROM_PTR(&nw_get_pixel_obj) },
    { MP_ROM_QSTR(MP_QSTR_set_pixel), MP_ROM_PTR(&nw_set_pixel_obj) },
    { MP_ROM_QSTR(MP_QSTR_fill_rect), MP_ROM_PTR(&nw_fill_rect_obj) },
    { MP_ROM_QSTR(MP_QSTR_draw_string), MP_ROM_PTR(&nw_draw_string_obj) },
};
static MP_DEFINE_CONST_DICT(kandinsky_dict, kandinsky_table);
mp_obj_module_t const mpy129_kandinsky = { .base = { &mp_type_module }, .globals = (mp_obj_dict_t *)&kandinsky_dict };
MP_REGISTER_MODULE(MP_QSTR_kandinsky, mpy129_kandinsky);

/* the numbers are NumWorks'; the keys: cg.h's codes. What has no key here of its name takes one in about its place: ln the fraction's, log TOOLS,
   i SETTINGS, pi PAGE UP, ans FORMAT. On/off is the calculator's own */
#define KEYS(X) X(KEY_LEFT, 0, 0x83) X(KEY_UP, 1, 0x94) X(KEY_DOWN, 2, 0x74) X(KEY_RIGHT, 3, 0x85) X(KEY_OK, 4, 0x84) X(KEY_BACK, 5, 0x82) X(KEY_HOME, 6, 0x92) \
    X(KEY_ONOFF, 8, 0) X(KEY_SHIFT, 12, 0x71) X(KEY_ALPHA, 13, 0x72) X(KEY_XNT, 14, 0x61) X(KEY_VAR, 15, 0x73) X(KEY_TOOLBOX, 16, 0x75) X(KEY_BACKSPACE, 17, 0x44) \
    X(KEY_EXP, 18, 0x66) X(KEY_LN, 19, 0x62) X(KEY_LOG, 20, 0x76) X(KEY_IMAGINARY, 21, 0x81) X(KEY_COMMA, 22, 0x51) X(KEY_POWER, 23, 0x64) X(KEY_SINE, 24, 0x52) \
    X(KEY_COSINE, 25, 0x53) X(KEY_TANGENT, 26, 0x54) X(KEY_PI, 27, 0x96) X(KEY_SQRT, 28, 0x63) X(KEY_SQUARE, 29, 0x65) X(KEY_SEVEN, 30, 0x41) X(KEY_EIGHT, 31, 0x42) \
    X(KEY_NINE, 32, 0x43) X(KEY_LEFTPARENTHESIS, 33, 0x55) X(KEY_RIGHTPARENTHESIS, 34, 0x56) X(KEY_FOUR, 36, 0x31) X(KEY_FIVE, 37, 0x32) X(KEY_SIX, 38, 0x33) \
    X(KEY_MULTIPLICATION, 39, 0x34) X(KEY_DIVISION, 40, 0x35) X(KEY_ONE, 42, 0x21) X(KEY_TWO, 43, 0x22) X(KEY_THREE, 44, 0x23) X(KEY_PLUS, 45, 0x24) X(KEY_MINUS, 46, 0x25) \
    X(KEY_ZERO, 48, 0x11) X(KEY_DOT, 49, 0x12) X(KEY_EE, 50, 0x13) X(KEY_ANS, 51, 0x14) X(KEY_EXE, 52, 0x15)
#define CODE(name, n, k) [n] = k,
#define NAMED(name, n, k) { MP_ROM_QSTR(MP_QSTR_##name), MP_ROM_INT(n) },
static mp_obj_t nw_keydown(mp_obj_t o)
{
    static uint8_t const code[] = { KEYS(CODE) };
    int k = mp_obj_get_int(o);
    return mp_obj_new_bool((unsigned)k < sizeof code && code[k] && mpy_app_key(code[k]));
}
static MP_DEFINE_CONST_FUN_OBJ_1(nw_keydown_obj, nw_keydown);
static mp_rom_map_elem_t const ion_table[] = {
    { MP_ROM_QSTR(MP_QSTR___name__), MP_ROM_QSTR(MP_QSTR_ion) },
    { MP_ROM_QSTR(MP_QSTR_keydown), MP_ROM_PTR(&nw_keydown_obj) },
    KEYS(NAMED)
};
static MP_DEFINE_CONST_DICT(ion_dict, ion_table);
mp_obj_module_t const mpy129_ion = { .base = { &mp_type_module }, .globals = (mp_obj_dict_t *)&ion_dict };
MP_REGISTER_MODULE(MP_QSTR_ion, mpy129_ion);
