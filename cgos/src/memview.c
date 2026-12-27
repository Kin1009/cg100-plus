/* CG100+: a Main Memory entry opened (Memory app, with the + only; the OS shows no more than its size).
   Read only. Values, lists, matrices, functions, Calculate's history and the setup are shown as such;
   what CG100+ has no words for (an app's saved state, a drawing) as its bytes in hex.
   UP/DOWN and PGUP/PGDN scroll, LEFT/RIGHT the columns of a matrix or a row too wide, BACK returns. */
#include "memview.h"
#include "os.h"
#include "osfont.h"
#include "vars.h"
#include "settings.h"
#include "parts.h"
#include "apps.h"
#include "gt.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool calc_mem_line(int i, char *out, int size);     /* calc.c */
void mem_status_line(char const *text);             /* memory.c */

#define ROWS    7           /* of 24 px from y 48 */
#define PER     8           /* bytes on a row of hex */
#define COLS    4           /* a matrix's columns on the page */
#define COL_W   80
#define COL_X   48
#define TEXT    160

typedef struct { uint8_t kind, a, b; int n, left; uint8_t const *bytes; uint32_t len; } view_t;

/* a row: what it is (at the left) and its value (at the right), in the menus' font, which has every
   sign the values are written with (the Variable menu's) */
static void right_text(int y, char const *s)
{
    os_text_raw(FR_X + at_right(372) - os_text_raw_width(OSF_MENU, s), FR_Y + y + 3, OSF_MENU, OS_BLACK, s);
}
static void left_text(int x, int y, char const *s) { os_text_raw(FR_X + x, FR_Y + y + 3, OSF_MENU, OS_BLACK, s); }

static void number(double v, char *out, int size) { (void)size; vars_value_text(v, out, size); }

/* what Settings shows: Calculate's list, then what Graph&Table adds; -1 past the end */
static int setup_item(int i)
{
    int n1, n2;
    uint8_t const *a = settings_items(SA_CALC, &n1), *b = settings_items(SA_GT, &n2);
    char t[24];
    char const *label;
    for(int k = 0; k < n1 + n2; k++) {
        int it = k < n1 ? a[k] : b[k - n1];
        bool twice = false;
        for(int j = 0; k >= n1 && j < n1; j++) twice |= a[j] == it;
        if(!twice && settings_text(it, &label, t, sizeof t) && !i--) return it;
    }
    return -1;
}

/* the nth function memory that holds something, -1 past the end */
static int fn_nth(int i)
{
    for(int f = 0; f < VARS_FUNCS; f++)
        if(!vars_fn_empty(f) && !i--) return f;
    return -1;
}

static int count(view_t const *v)
{
    int n = 0;
    switch(v->kind) {
    case MV_ALPHA: return 29;
    case MV_SETUP: while(setup_item(n) >= 0) n++; return n;
    case MV_LFILE:
        for(int l = 0; l < VARS_LISTS; l++) n += vars_list_len_in(v->a, l) != 0;
        return n;
    case MV_LIST: return vars_list_len_in(v->a, v->b);
    case MV_MAT: case MV_VCT: {
        vars_mat_t const *m = v->kind == MV_MAT ? vars_mat(v->a) : vars_vct(v->a);
        return m ? m->rows + 1 : 0;         /* (the columns' numbers first) */
    }
    case MV_SYSTEM: { char t[2]; while(calc_mem_line(n, t, sizeof t)) n++; return n; }
    case MV_FUNCS: while(fn_nth(n) >= 0) n++; return n;
    default: return (v->len + PER - 1) / PER;
    }
}

/* a row of text too wide for the page starts v->left characters on */
static char const *from(view_t const *v, char const *s)
{
    for(int k = 0; k < v->left && *s; k++) {
        unsigned char c = *s;
        s += (c == 0x7F || (c >= 0xE5 && c <= 0xE9)) && s[1] ? 2 : 1;
    }
    return s;
}

static void draw_row(view_t const *v, int i, int y)
{
    char s[TEXT], t[48];
    switch(v->kind) {
    case MV_ALPHA: {
        if(i < 26) snprintf(s, sizeof s, "%c", 'A' + i);
        else strcpy(s, i == VA_R ? "r" : i == VA_THETA ? "\xE6\x47" : "Ans");
        left_text(4, y, s);
        value_t x = vars_alpha(i);
        number(x.d, s, sizeof s);
        if(x.im) {
            number(x.im, t, sizeof t);
            if(!x.d) s[0] = 0;
            else if(x.im > 0) strcat(s, "+");
            strcat(s, t);
            strcat(s, "\x7F\x50");
        }
        right_text(y, s);
        break;
    }
    case MV_SETUP: {
        char const *label;
        if(!settings_text(setup_item(i), &label, t, sizeof t)) break;
        os_text(FR_X + 4, FR_Y + y + 3, OSF_MENU, OS_BLACK, label);
        os_text(FR_X + at_right(372) - os_text_width(OSF_MENU, t), FR_Y + y + 3, OSF_MENU, OS_BLACK, t);
        break;
    }
    case MV_LFILE:
        for(int l = 0; l < VARS_LISTS; l++) {
            int n = vars_list_len_in(v->a, l);
            if(!n || i--) continue;
            snprintf(s, sizeof s, "LIST %d", l + 1);
            left_text(4, y, s);
            snprintf(s, sizeof s, "%d", n);
            right_text(y, s);
            break;
        }
        break;
    case MV_LIST: {
        double const *d = vars_list_data_in(v->a, v->b);
        if(!d) break;
        snprintf(s, sizeof s, "%d", i + 1);
        left_text(4, y, s);
        number(d[i], s, sizeof s);
        right_text(y, s);
        break;
    }
    case MV_MAT: case MV_VCT: {
        vars_mat_t const *m = v->kind == MV_MAT ? vars_mat(v->a) : vars_vct(v->a);
        if(!m) break;
        if(i) { snprintf(s, sizeof s, "%d", i); left_text(4, y, s); }
        for(int k = 0; k < COLS && v->left + k < m->cols; k++) {
            if(!i) snprintf(s, sizeof s, "%d", v->left + k + 1);
            else vars_element_text(m->v[(i - 1) * m->cols + v->left + k], s, sizeof s);
            os_text_raw(FR_X + COL_X + (k + 1) * COL_W - os_text_raw_width(OSF_MENU, s), FR_Y + y + 3, OSF_MENU,
                        i ? OS_BLACK : 0x001f, s);
        }
        break;
    }
    case MV_SYSTEM:
        calc_mem_line(i, s, sizeof s);
        if(i & 1 && os_text_raw_width(OSF_MENU, s) < at_right(368)) right_text(y, s);      /* (a long one: from the left, to scroll) */
        else left_text(4, y, from(v, s));
        break;
    case MV_FUNCS: {
        int f = fn_nth(i);
        if(f < 0) break;
        static char const *const names[5] = { "\xE6\xF1", "r", "Xt", "X", "Eq" };     /* as varmenu.c's */
        vars_fnattr_t a = vars_fn_attr(f);
        int type = a.type < 5 ? a.type : 0;
        snprintf(s, sizeof s, "%s%d%s", names[type], f + 1,
                 type == VF_EQ || type == VF_PARAM ? ": " : gt_rel_text[a.rel < 5 ? a.rel : 0]);
        int at = strlen(s);
        vars_fn_text(f, 0, s + at, sizeof s - at);
        if(type == VF_PARAM) {
            at = strlen(s);
            snprintf(s + at, sizeof s - at, ", ");
            at = strlen(s);
            vars_fn_text(f, 1, s + at, sizeof s - at);
        }
        left_text(4, y, from(v, s));
        break;
    }
    default: {
        int at = i * PER, n = snprintf(s, sizeof s, "%04X:", (unsigned)at);
        for(int k = 0; k < PER && at + k < (int)v->len; k++)
            n += snprintf(s + n, sizeof s - n, " %02X", v->bytes[at + k]);
        left_text(4, y, s);
    }
    }
}

bool memview_run(char const *title, char const *status, int kind, int a, int b)
{
    view_t v = { .kind = kind, .a = a, .b = b };
    uint8_t *owned = NULL;
    if(kind == MV_APP) v.bytes = vars_app(a, &v.len);
    if(kind == MV_GFILE && PART_QUIET(apps)) v.bytes = owned = geom_file_g4m(a, &v.len);
    if(!v.bytes) v.len = 0;
    v.n = count(&v);
    int top = 0, last = v.n > ROWS ? v.n - ROWS : 0;
    bool stay = true;
    while(1) {
        os_clear();
        mem_status_line(status);
        os_text_raw(FR_X, FR_Y + 24, OSF_MATH, 0x001f, title);
        if(!v.n) os_text(FR_X + 4, FR_Y + 51, OSF_MENU, OS_BLACK, "No Data");
        for(int i = top, y = 48; i < v.n && i < top + ROWS; i++, y += 24) draw_row(&v, i, y);
        if(v.n > ROWS) {
            int t = 48 + 168 * top / v.n, e = 48 + 168 * (top + ROWS) / v.n - 1, x = FR_X + LIST_SB_X;
            drect(x - 1, FR_Y + t, x + 1, FR_Y + e, OS_BLACK);
        }
        dupdate();
        int k = key_wait();
        if(k == K_HOME) { stay = false; break; }
        if(k == K_BACK) break;
        if(k == K_UP) top--;
        if(k == K_DOWN) top++;
        if(k == K_PGUP) top -= ROWS;
        if(k == K_PGDOWN) top += ROWS;
        if(top > last) top = last;
        if(top < 0) top = 0;
        if(k == K_LEFT && v.left) v.left--;
        if(k == K_RIGHT) {
            if(kind == MV_MAT || kind == MV_VCT) {
                vars_mat_t const *m = kind == MV_MAT ? vars_mat(a) : vars_vct(a);
                if(m && v.left + COLS < m->cols) v.left++;
            }
            else if((kind == MV_SYSTEM || kind == MV_FUNCS) && v.left < TEXT / 2) v.left++;
        }
    }
    free(owned);
    return stay;
}
