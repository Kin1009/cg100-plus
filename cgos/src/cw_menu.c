/* V210CAS: what is typed into a CAS page's line (casapp.h): the menus by task, the list of every command, and the help under the line */
#include "casapp.h"
#include "cw.h"
#include "os.h"
#include "theme.h"
#include "osfont.h"
#include "catalog.h"
#include "matrix_ui.h"
#include "homesearch.h"
#include "parts.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern bopti_image_t img_calc_status;
enum { HINT_H = CAS_HINT_H, FIRST_ROW = 23 };
static cursor_t cur;
static void (*behind)(void);
static bool closes(item_t const *t) { return t->kind == IT_CHAR && (t->code == ')' || t->code == ']' || t->code == '}'); }
static bool opens(item_t const *t) { return t->kind == IT_CHAR && (t->code == '[' || t->code == '{' || m2_opens(t->code)); }

/*--- the help under the line: the command the cursor is in --------------------------------------------------------------------------------------------*/
static cw_cmd_t const *hint_cmd;
static char const *hint_t1, *hint_t2;
static int hint_arg;
static bool letter_item(item_t const *t) { return t->kind == IT_CHAR && ((t->code >= 'a' && t->code <= 'z') || (t->code >= 'A' && t->code <= 'Z') || t->code == 0x90 || t->code == 0x7F50 || t->code == '_' || (t->code >= '0' && t->code <= '9')); }
static void hint_find(void)
{
    hint_cmd = NULL;
    hint_t1 = NULL;
    expr_t const *e = cur.e;
    int at = cur.pos;
    while(e && !hint_cmd && !hint_t1) {
        int d = 0, arg = 0;
        for(int i = at - 1; i >= 0; i--) {
            item_t const *t = &e->it[i];
            if(closes(t)) d++;
            else if(!opens(t)) { if(t->kind == IT_CHAR && t->code == ',' && !d) arg++; }
            else if(d) d--;
            else {
                if(t->code == '(') {
                    char w[34];
                    int n = 0, j = i;
                    while(j > 0 && n < 32 && letter_item(&e->it[j - 1])) { j--; n++; }
                    for(int k = 0; k < n; k++) { uint16_t c = e->it[j + k].code; w[k] = (char)(c == 0x90 ? 'x' : c == 0x7F50 ? 'i' : c); }
                    for(int k = 0; k < n - 1 && !hint_cmd; k++) { char const *kn = cw_known(w + k, n - k, false); if(kn) hint_cmd = cw_cmd(kn); }
                    hint_arg = arg;
                    if(hint_cmd) break;
                }
                arg = 0;                    /* a bracket or a list of its own: what is round it */
            }
        }
        if(hint_cmd || !e->parent) break;
        item_t const *in = &e->parent->it[e->parent_item];
        if(in->kind == IT_INTEG) { hint_t1 = "Limits left empty: the integral itself"; hint_t2 = "Another letter than x: integrate(sum,letter)"; }
        if(in->kind == IT_DERIV) { hint_t1 = "x=x: the derivative. A number there: its value"; hint_t2 = "Another letter than x: diff(sum,letter)"; }
        at = e->parent_item;
        e = e->parent;
    }
}
static int fits_in(char const *t, int w) { return os_text_width(OSF_MENU, t) <= w ? OSF_MENU : OSF_NARROW; }
static void hint_box(int y0)
{
    drect(FR_X, y0, FR_X + FR_W - 1, y0 + HINT_H - 1, OS_WHITE);
    for(int x = 0; x < FR_W; x += 2) gint_vram[DWIDTH * y0 + FR_X + x] = OS_BLACK;
}
/* name(arguments), argument arg blue; under it the example */
static void hint_two(cw_cmd_t const *c, int arg, int y0)
{
    char t[100], u[100];
    hint_box(y0);
    snprintf(t, sizeof t, "%s%s", c->name, c->what);
    int f = fits_in(t, FR_W - 8), x = FR_X + 4;
    char *a = strchr(t, '('), *end = strchr(t, ')'), *b = a ? a + 1 : NULL;
    for(int i = 0; b && i < arg; i++) { char *q = strchr(b, ','); if(!q || (end && q > end)) { b = NULL; break; } b = q + 1; }
    if(b && arg >= 0) {
        char *q = strchr(b, ',');
        if(!q || (end && q > end)) q = end ? end : b + strlen(b);
        char k = *b;
        *b = 0; x = os_text(x, y0 + 3, f, OS_BLACK, t); *b = k;
        k = *q;
        *q = 0; x = os_text(x, y0 + 3, f, 0x001f, b); *q = k;
        os_text(x, y0 + 3, f, OS_BLACK, q);
    }
    else os_text(x, y0 + 3, f, OS_BLACK, t);
    snprintf(u, sizeof u, "Example: %s", c->eg);
    os_text(FR_X + 4, y0 + 22, fits_in(u, FR_W - 8), OS_BLACK, u);
}
bool cas_hint(cursor_t const *c, int y0)
{
    LATE(casapp);
    cur = *c;
    hint_find();
    cur = (cursor_t){ 0 };
    if(!hint_cmd && !hint_t1) return false;
    if(y0 < 0) return true;
    y0 += FR_Y;
    if(hint_cmd) { hint_two(hint_cmd, hint_arg, y0); return true; }
    hint_box(y0);
    os_text(FR_X + 4, y0 + 3, fits_in(hint_t1, FR_W - 8), OS_BLACK, hint_t1);
    os_text(FR_X + 4, y0 + 22, fits_in(hint_t2, FR_W - 8), OS_BLACK, hint_t2);
    return true;
}


/*--- by task, then all commands ----------------------------------------------------------------------------------------------------------------------*/
static int how;                             /* CASM_... */
static void put_item(char const *t)
{
    how = CASM_TYPED;
    if(!strncmp(t, "assume(", 7)) {                 /* the page has a line for it */
        char w[40];
        snprintf(w, sizeof w, "%s", t + 7);
        char *end = strrchr(w, ')');
        if(end) *end = 0;
        how = CASM_ASSUME;
        cw_type(&cur, w);
        return;
    }
    if(*t != '#') { cw_type(&cur, t); return; }
    switch(t[1]) {
    case 'D': case 'E': case 'I': case 'J': case 'K': case 'S': {
        int kind = t[1] == 'S' ? IT_SUM : t[1] == 'D' || t[1] == 'E' ? IT_DERIV : IT_INTEG;
        m2_insert_template(&cur, kind);
        cursor_t in = cur;
        if(!in.e->parent) return;
        item_t *it = &in.e->parent->it[in.e->parent_item];
        if(kind == IT_DERIV) { it->code = t[1] == 'E' ? 2 : it->code; cursor_t b = { it->b, 0 }; m2_insert_char(&b, 0x90); }
        if(t[1] == 'K') { cursor_t b = { it->b, 0 }, c = { it->c, 0 }; m2_insert_char(&b, '0'); m2_insert_char(&c, 0x7F53); }
        if(kind == IT_SUM) { cursor_t b = { it->b, 0 }, c = { it->c, 0 }, d = { it->d, 0 }; m2_insert_char(&b, 'K'); m2_insert_char(&c, '1'); m2_insert_char(&d, 'N'); }
        cur.e = it->a; cur.pos = 0;
        return; }
    case 'M': mat_ui_template(&cur, behind); return;
    }
}
static bool commands(void);
static void menus(void)
{
    int at = 0;
    while(1) {
        popitem_t it[MN_COUNT + 1];
        for(int i = 0; i < MN_COUNT; i++) it[i] = (popitem_t){ cw_menus[i], NULL, POP_CHEVRON };
        it[MN_COUNT] = (popitem_t){ "All Commands", NULL, POP_CHEVRON };
        int m = popup_list("CAS", it, MN_COUNT + 1, at, behind);
        if(m < 0) return;
        at = m;
        if(m == MN_COUNT) { if(commands()) return; continue; }
        popitem_t in[24];
        int id[24], n = 0;
        for(int i = 0; i < cw_nitems && n < 24; i++) if(cw_items[i].menu == m) { id[n] = i; in[n++] = (popitem_t){ cw_items[i].label, NULL, 0 }; }
        int c = popup_list(cw_menus[m], in, n, 0, behind);
        if(c < 0) { if(popup_exit_key == K_AC || popup_exit_key == K_HOME) return; continue; }
        put_item(cw_items[id[c]].put);
        return;
    }
}

/*--- SHIFT CATALOG: every command, found by its letters -------------------------------------------------------------------------------------------------*/
static uint8_t const letter_keys[26] = { K_XTT, K_FRAC, K_SQRT, K_POW, K_SQUARE, K_EXP, K_COMMA, K_SIN, K_COS, K_TAN, K_LPAR, K_RPAR, K_7, K_8, K_9, K_4, K_5, K_6, K_MUL,
    K_DIV, K_1, K_2, K_3, K_PLUS, K_MINUS, K_0 };
static char const *find_in(char const *t, char const *q)       /* q in t, capitals or not */
{
    size_t n = strlen(q);
    for(; *t; t++) if(!strncasecmp(t, q, n)) return t;
    return NULL;
}
static bool same_word(char const *t, char const *q)            /* at the start of one of its words */
{
    size_t n = strlen(q);
    for(char const *p = t; *p; p++) if((p == t || p[-1] == ' ' || p[-1] == '(') && !strncasecmp(p, q, n)) return true;
    return false;
}
/* rows: 0 .. cw_nitems - 1 the menus' (found by their words), then the commands, then giac's others */
static int find_rows(char const *q, uint16_t *f)
{
    int n = 0, more = cw_more(NULL, 0);
    if(!*q) { for(int i = 0; i < cw_ncmds + more; i++) f[n++] = (uint16_t)(cw_nitems + i); return n; }
    char const *also = cw_known(q, (int)strlen(q), false);     /* another spelling: factorise */
    for(int pass = 0; pass < 6; pass++) {
        for(int i = 0; i < cw_nitems + cw_ncmds + more; i++) {
            char w[32];
            char const *t = w;
            int s = 9;
            if(i < cw_nitems) { t = cw_items[i].label; s = same_word(t, q) ? 1 : 9; }
            else if(i < cw_nitems + cw_ncmds) {
                cw_cmd_t const *c = &cw_cmds[i - cw_nitems];
                s = !strcasecmp(c->name, q) || (also && !strcmp(also, c->name)) ? 0 : !strncasecmp(c->name, q, strlen(q)) ? 1 : same_word(c->what, q) ? 3 : find_in(c->name, q) ? 3 : 9;
            }
            else { cw_more(w, i - cw_nitems - cw_ncmds); s = !strncasecmp(w, q, strlen(q)) ? 2 : find_in(w, q) ? 4 : 9; }
            if(s == pass) f[n++] = (uint16_t)i;
        }
    }
    return n;
}
/* the command of row i, its help and its example: a menu's row has the one it types */
static cw_cmd_t const *cmd_of(int i)
{
    if(i < 0 || i >= cw_nitems + cw_ncmds) return NULL;
    if(i >= cw_nitems) return &cw_cmds[i - cw_nitems];
    char const *t = cw_items[i].put, *p = strchr(t, '(');
    char const *n = p && *t != '#' ? cw_known(t, (int)(p - t), false) : NULL;
    return n ? cw_cmd(n) : NULL;
}
enum { LIST_Y = 48 };
static void draw_find(char const *q, uint16_t const *f, int n, int at, int top, int fit)
{
    char t[80], w[32];
    os_clear();
    os_status(&img_calc_status);
    snprintf(t, sizeof t, "Search: %s", q);
    if(!*q) snprintf(t, sizeof t, "Search: type a name or a word");
    os_text(FR_X + 8, FR_Y + 27, OSF_MENU, 0x001f, t);
    for(int x = 0; x < FR_W; x += 2) gint_vram[DWIDTH * (FR_Y + LIST_Y - 2) + FR_X + x] = OS_BLACK;
    if(!n) os_text(FR_X + 18, FR_Y + LIST_Y + 4, OSF_MENU, OS_BLACK, "No Match");
    bool sb = n > fit;
    for(int k = 0; k < fit && top + k < n; k++) {
        int i = f[top + k], y = LIST_Y + 24 * k;
        bool lit = top + k == at;
        if(lit) { drect(FR_X, FR_Y + y, FR_X + list_end(sb), FR_Y + y + 23, OS_BLACK); theme_sel_rect(FR_X, FR_Y + y, FR_X + list_end(sb), FR_Y + y + 23); }
        char const *a = w, *b = "";
        if(i < cw_nitems) { a = cw_items[i].label; b = cw_menus[cw_items[i].menu]; }
        else if(i < cw_nitems + cw_ncmds) { a = cw_cmds[i - cw_nitems].name; b = cw_cmds[i - cw_nitems].what; }
        else { cw_more(w, i - cw_nitems - cw_ncmds); b = "giac's own"; }
        int x = os_text(FR_X + 18, FR_Y + y + 3, OSF_MENU, lit ? OS_WHITE : OS_BLACK, a);
        if(i >= cw_nitems && i < cw_nitems + cw_ncmds) os_text(x, FR_Y + y + 3, x + os_text_width(OSF_MENU, b) < FR_X + FR_W - 8 ? OSF_MENU : OSF_NARROW, lit ? OS_WHITE : OS_BLACK, b);
        else { int bw = os_text_width(OSF_NARROW, b); if(x + bw + 12 < FR_X + FR_W - 10) os_text(FR_X + FR_W - 10 - bw, FR_Y + y + 4, OSF_NARROW, lit ? OS_WHITE : OS_BLACK, b); }
    }
    if(sb) {
        int y0 = LIST_Y, track = 24 * fit, len = track * fit / n, t0 = y0 + track * top / n, x = FR_X + LIST_SB_X;
        if(len < 6) len = 6;
        if(t0 + len > y0 + track) t0 = y0 + track - len;
        drect(x - 1, FR_Y + t0 + 1, x + 1, FR_Y + t0 + len - 2, OS_BLACK);
        drect(x, FR_Y + t0, x, FR_Y + t0 + len - 1, OS_BLACK);
    }
    int y0 = FR_Y + FR_H - HINT_H, i = n ? f[at] : -1;
    cw_cmd_t const *c = cmd_of(i);
    if(c) {
        hint_box(y0);
        snprintf(t, sizeof t, "%s", c->eg);
        int x = os_text(FR_X + 4, y0 + 3, OSF_MENU, 0x001f, "Example: ");
        os_text(x, y0 + 3, x + os_text_width(OSF_MENU, t) < FR_X + FR_W - 4 ? OSF_MENU : OSF_NARROW, OS_BLACK, t);
        os_text(FR_X + 4, y0 + 22, OSF_MENU, OS_BLACK, "OK: type it      FORMAT: type the example");
    }
    else {
        hint_box(y0);
        os_text(FR_X + 4, y0 + 3, OSF_MENU, OS_BLACK, i < 0 ? "" : i < cw_nitems ? "OK: type it" : "One of giac's own commands: its answer");
        if(i >= cw_nitems) os_text(FR_X + 4, y0 + 22, OSF_MENU, OS_BLACK, "is shown, but not checked by CG100+");
    }
}
static bool commands(void)                                      /* true: something was typed */
{
    uint16_t *f = part_malloc((size_t)(cw_nitems + cw_ncmds + cw_more(NULL, 0)) * sizeof *f);
    char q[24] = "";
    int nq = 0, at = 0, top = 0, n;
    bool put = false;
    if(!f) return false;
    n = find_rows(q, f);
    key_wait_release();
    while(!put) {
        int fit = (FR_H - HINT_H - LIST_Y) / 24;
        if(at < top) top = at;
        if(at >= top + fit) top = at - fit + 1;
        if(top > n - fit) top = n > fit ? n - fit : 0;
        draw_find(q, f, n, at, top, fit);
        dupdate();
        int k = key_wait(), l = -1;
        for(int i = 0; i < 26; i++) if(letter_keys[i] == k) l = i;
        if(k == K_BACK || k == K_AC || k == K_HOME || k == K_CATALOG) break;
        if(k == K_UP || k == K_DOWN) at = list_step(k, at, n);
        else if(k == K_PGUP || k == K_PGDOWN) { at = list_page(k, at, top, fit, n); page_on(k, at, n); }
        else if(k == K_DEL && nq) { q[--nq] = 0; n = find_rows(q, f); at = top = 0; }
        else if((k == K_OK || k == K_EXE || k == K_FORMAT) && n) {
            int i = f[at];
            char w[36];
            cw_cmd_t const *c = cmd_of(i);
            if(k == K_FORMAT) { if(!c) continue; put_item(c->eg); }
            else if(i < cw_nitems) put_item(cw_items[i].put);
            else {
                bool cmd = i < cw_nitems + cw_ncmds;
                if(cmd) snprintf(w, sizeof w, "%.30s(|)", cw_cmds[i - cw_nitems].name);
                else { cw_more(w, i - cw_nitems - cw_ncmds); strcat(w, "(|)"); }
                put_item(!strcmp(w, "assume(|)") ? "assume(|a>0)" : w);
            }
            put = true;
        }
        else if(l >= 0 && nq < 20) { q[nq++] = (char)('a' + l); q[nq] = 0; n = find_rows(q, f); at = top = 0; }
    }
    free(f);
    key_wait_release();
    return put;
}


int cas_menu(cursor_t *c, bool all, void (*behind_)(void))
{
    LATE(casapp);
    cur = *c;
    behind = behind_;
    how = CASM_NONE;
    if(all) commands();
    else menus();
    if(how) *c = cur;
    cur = (cursor_t){ 0 };                  /* (nothing of the page's part is kept: it may be another one's memory next) */
    behind = NULL;
    return how;
}
