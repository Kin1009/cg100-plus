/* Vietnam's school science and maths, grades 9 to 12, as an add-in of its own: CG100+'s pages (cgos/src/vnsch_data.h),
   in Casio's letters. OK or EXE opens a row, the arrows scroll, BACK goes up, BACK at the first list quits. */
#include "cg.h"
#include "lang.h"
#include "osfont.h"
#include <stdint.h>
#include <string.h>

typedef struct { char const *name, *text; } vn_page_t;              /* sentences divided by \037 */
typedef struct { char const *name; vn_page_t const *pages; uint8_t n; } vn_group_t;
typedef struct { char const *name; vn_group_t const *groups; uint8_t n; } vn_grade_t;
#include "vnsch_data.h"

#define BLUE 0x001f
#define TOP 30
#define ROW 24
#define ROWS 8

static bool quit;

/* waits for one of the keys a list or page knows (the arrows repeat) */
static int get_key(void)
{
    static int const keys[] = { K_UP, K_DOWN, K_OK, K_EXE, K_BACK, K_AC, K_HOME };
    while(1) {
        keys_update();
        for(int i = 0; i < (int)(sizeof keys / sizeof *keys); i++)
            if(key_pressed(keys[i]) || (i < 2 && key_repeat(keys[i]))) return keys[i];
        cg_sleep_ms(16);
    }
}

static void title(char const *t)
{
    dclear(0xffff);
    os_text(6, 3, OSF_MATH, BLUE, t);
}

/* a list of n names; -1: back (or quit) */
static int list(char const *head, char const *(*name)(int), int n, int *at)
{
    int top = 0;
    while(!quit) {
        if(*at < top) top = *at;
        if(*at >= top + ROWS) top = *at - ROWS + 1;
        title(head);
        for(int i = top, y = TOP; i < n && i < top + ROWS; i++, y += ROW) {
            bool const lit = i == *at;
            if(lit) drect(0, y, DWIDTH - 1, y + ROW - 1, 0x0000);
            os_text(14, y + 3, OSF_MENU, lit ? 0xffff : 0x0000, name(i));
            os_text(DWIDTH - 22, y + 3, OSF_MENU, lit ? 0xffff : 0x0000, ">");
        }
        dupdate();
        int const k = get_key();
        if(k == K_UP) *at = *at ? *at - 1 : n - 1;
        else if(k == K_DOWN) *at = *at + 1 < n ? *at + 1 : 0;
        else if(k == K_OK || k == K_EXE) return *at;
        else if(k == K_BACK || k == K_AC) return -1;
        else if(k == K_HOME) quit = true;
    }
    return -1;
}

/* the page's lines, wrapped at spaces: starts[] a place in the text, len[], first[] (a sentence begins) */
#define LINES 60
static short start[LINES];
static uint8_t len[LINES], first[LINES];
static int wrap(char const *text)
{
    int n = 0;
    for(char const *p = text; *p && n < LINES; ) {
        char t[120];
        int o = 0, sp = -1;
        first[n] = p == text || p[-1] == '\037';
        while(p[o] && p[o] != '\037' && o < 110) {
            t[o] = p[o]; t[o + 1] = 0;
            if(os_text_width(OSF_MENU, t) > DWIDTH - 30) break;
            if(p[o] == ' ') sp = o;
            o++;
        }
        if(p[o] && p[o] != '\037' && sp > 0) o = sp;
        start[n] = (short)(p - text);
        len[n++] = (uint8_t)o;
        p += o;
        if(*p == ' ' || *p == '\037') p++;
    }
    return n;
}

static void page(vn_page_t const *pg)
{
    int const n = wrap(pg->text), high = 22, fit = (DHEIGHT - TOP) / high;
    int top = 0;
    while(!quit) {
        title(pg->name);
        for(int i = top, y = TOP; i < n && i < top + fit; i++, y += high) {
            char t[120];
            memcpy(t, pg->text + start[i], len[i]);
            t[len[i]] = 0;
            if(first[i]) drect(6, y + 8, 8, y + 10, BLUE);
            os_text(14, y + 1, OSF_MENU, 0x0000, t);
        }
        if(n > fit) drect(DWIDTH - 4, TOP + (DHEIGHT - TOP) * top / n, DWIDTH - 2, TOP + (DHEIGHT - TOP) * (top + fit) / n - 1, 0x0000);
        dupdate();
        int const k = get_key();
        if(k == K_UP && top) top--;
        else if(k == K_DOWN && top + fit < n) top++;
        else if(k == K_HOME) quit = true;
        else if(k == K_BACK || k == K_AC || k == K_OK || k == K_EXE) return;
    }
}

static vn_grade_t const *grades, *grade;
static vn_group_t const *group;
static int ngrades;
static char const *subject_name(int i) { return i ? VN_MATH : VN_SCI; }
static char const *grade_name(int i) { return grades[i].name; }
static char const *group_name(int i) { return grade->groups[i].name; }
static char const *page_name(int i) { return group->pages[i].name; }

static void pages(char const *head)
{
    int at = 0;
    while(list(head, page_name, group->n, &at) >= 0) page(&group->pages[at]);
}

static void run(void)
{
    int s = 0;
    while(list("Khoa h\351\262c, To\346\002n", subject_name, 2, &s) >= 0) {
        grades = s ? vn_math : vn_sci;
        ngrades = s ? (int)(sizeof vn_math / sizeof *vn_math) : (int)(sizeof vn_sci / sizeof *vn_sci);
        int g = 0;
        while(list(subject_name(s), grade_name, ngrades, &g) >= 0) {
            grade = &grades[g];
            if(grade->n == 1) { group = grade->groups; pages(grade->name); continue; }
            int i = 0;
            while(list(grade->name, group_name, grade->n, &i) >= 0) {
                group = &grade->groups[i];
                pages(group->name);
            }
        }
    }
}

int main(void)
{
    if(!cg_init())
        return 1;
    lang_cur = LANG_VI;         /* the marks of the Vietnamese letters are drawn (osfont.c) */
    run();
    cg_quit();
    return 0;
}
