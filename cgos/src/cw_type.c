/* V210CAS: a menu's text or an example typed into a line of a CAS page (cw.h): x is the letter's key, sin( is one key, a power is raised.
   And, in the simulator, sums read from a file (tests/castest.py). */
#include "cw.h"
#include "doc.h"
#include "os.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool low(char c) { return c >= 'a' && c <= 'z'; }
static bool wordc(char c) { return low(c) || (c >= 'A' && c <= 'Z') || c == '_' || (c >= '0' && c <= '9'); }
/* t as far as end (NULL: all of it), the cursor left at '|' */
static bool type_to(cursor_t *c, char const *t, char const *end, cursor_t *mark)
{
    static struct { char const *n; uint16_t tok; } const toks[] = { { "sin(", TOK_SIN }, { "cos(", TOK_COS }, { "tan(", TOK_TAN }, { "asin(", TOK_ASIN }, { "acos(", TOK_ACOS },
        { "atan(", TOK_ATAN }, { "ln(", TOK_LN }, { "log10(", TOK_LOG } };
    bool marked = false;
    while(*t && t != end) {
        if(*t == '|') { *mark = *c; marked = true; t++; continue; }
        if(low(*t) || (*t >= 'A' && *t <= 'Z')) {
            int n = 0;
            while(wordc(t[n])) n++;
            if(t[n] == '(') {
                bool done = false;
                for(int k = 0; k < n && !done; k++) {
                    char const *w = n - k > 1 ? cw_known(t + k, n - k, true) : NULL;
                    if(!w) continue;
                    for(int i = 0; i < k; i++) m2_insert_char(c, t[i] == 'x' ? 0x90 : t[i] == 'i' ? 0x7F50 : low(t[i]) && t[i] != 'e' && t[i] != 'r' ? (uint16_t)(t[i] - 32) : (uint16_t)t[i]);
                    unsigned i = 0;
                    while(i < sizeof toks / sizeof *toks && strncmp(t + k, toks[i].n, strlen(toks[i].n))) i++;
                    if(!strncmp(t + k, "sqrt(", 5) || !strncmp(t + k, "abs(", 4)) {
                        char const *a = t + n + 1, *b = a;
                        for(int d = 1; *b && b != end; b++) { if(*b == '(') d++; if(*b == ')' && !--d) break; }
                        m2_insert_template(c, t[k] == 's' ? IT_SQRT : IT_ABS);
                        marked |= type_to(c, a, b, mark);
                        m2_right(c);
                        t = *b ? b + 1 : b;
                    }
                    else {
                        if(i < sizeof toks / sizeof *toks) m2_insert_char(c, toks[i].tok);
                        else {                          /* (one item where the Catalog has it; x and i as their keys type them: docs/documents.md) */
                            char w[32];
                            uint16_t code = 0;
                            if(n - k < 30) { memcpy(w, t + k, (size_t)(n - k) + 1); w[n - k + 1] = 0; code = dt_cat_code(w); }
                            if(code) m2_insert_char(c, code);
                            else { for(int j = k; j < n; j++) m2_insert_char(c, t[j] == 'x' ? 0x90 : t[j] == 'i' ? 0x7F50 : (uint8_t)t[j]); m2_insert_char(c, '('); }
                        }
                        t += n + 1;
                    }
                    done = true;
                }
                if(done) continue;
            }
            if(!strncmp(t, "integer", 7) || !strncmp(t, "and ", 4) || !strncmp(t, "or ", 3)) { while(low(*t)) m2_insert_char(c, (uint8_t)*t++); continue; }
            char q = *t++;
            m2_insert_char(c, q == 'x' ? 0x90 : q == 'i' ? 0x7F50 : low(q) && q != 'e' && q != 'r' ? (uint16_t)(q - 32) : (uint16_t)q);
            continue;
        }
        if(*t == '^') {
            char const *a = ++t, *b;
            if(*a == '(') { int d = 1; b = ++a; for(; *b; b++) { if(*b == '(') d++; if(*b == ')' && !--d) break; } t = *b ? b + 1 : b; }
            else { b = a; if(*b == '-') b++; if(*b >= '0' && *b <= '9') while(*b >= '0' && *b <= '9') b++; else if(*b) b++; t = b; }
            m2_insert_template(c, IT_POW);
            marked |= type_to(c, a, b, mark);
            m2_right(c);
            continue;
        }
        if(*t == '*') { m2_insert_char(c, 0xA9); t++; continue; }
        uint8_t l = (uint8_t)*t;
        if(l == 0x7F || l == 0xE5 || l == 0xE6) { m2_insert_char(c, (uint16_t)(l << 8 | (uint8_t)t[1])); t += 2; }
        else { m2_insert_char(c, l); t++; }
    }
    return marked;
}
void cw_type(cursor_t *c, char const *t)
{
    cursor_t mark;
    if(type_to(c, t, NULL, &mark)) *c = mark;
}

#ifdef M2_HOST
/* each line of a file as if typed, then what came out: the line, OK or the error, giac's text of the value, the note, the line shown; tabs
   between. A line "#new": everything defined is forgotten. SIM_CASTIDY: worked out again as decimals */
static wx ans_;
static char anst[8000];
static wx batch_ans(void) { return anst[0] ? w_read(anst) : 0; }
int cw_batch(char const *path)
{
    static char l[2000], t[8000], s[8000];
    FILE *f = fopen(path, "r");
    if(!f || !cw_open()) return 1;
    (void)ans_;
    os_extras = true;
    w_ans = batch_ans;
    while(fgets(l, sizeof l, f)) {
        l[strcspn(l, "\n")] = 0;
        if(!l[0]) continue;
        if(!strcmp(l, "#new")) { cw_forget_all(); continue; }
        if(!strcmp(l, "#menus")) {          /* every row of the menus and every example: its place, how it is typed, as the page's file has it */
            for(int i = 0; i < cw_nitems + cw_ncmds; i++) {
                char const *put = i < cw_nitems ? cw_items[i].put : cw_cmds[i - cw_nitems].eg;
                expr_t *e = m2_new(NULL, 0, false);
                cursor_t c = { e, 0 };
                if(*put != '#') cw_type(&c, put);
                int n = dt_text(e, t, sizeof t);
                expr_t *b = n > 0 ? dt_parse(t, n) : NULL;
                printf("%s\t%s\t%s\t%s\t%d %d\n", i < cw_nitems ? cw_menus[cw_items[i].menu] : "Example", i < cw_nitems ? cw_items[i].label : cw_cmds[i - cw_nitems].name, put, n > 0 ? t : "",
                    b && dt_same(e, b), c.e != e || c.pos < c.e->n);
                m2_free(b);
                m2_free(e);
            }
            continue;
        }
        cw_reset();
        expr_t *e = m2_new(NULL, 0, false);
        cursor_t c = { e, 0 }, at = { 0 };
        cw_type(&c, l);
        m2_as_stored(e);
        static cw_out_t r;
        wx a = w_line(e, &at);
        static char const *const errs[] = { "OK", "SYNTAX", "ABSENT", "MEMORY", "STOP", "LONG", "MATH", "SLOW" };
        if(!a) { printf("%s\tSYNTAX\t\t\tat %d\n", l, at.pos); m2_free(e); continue; }
        work_begin();
        cw_work(a, e, &r);
        work_end();
        t[0] = s[0] = 0;
        if(!r.err) {
            w_giac(r.val, t, sizeof t);
            expr_t *o = m2_new(NULL, 0, false);
            w_show(r.show, o);
            m2_to_ascii(o, s, sizeof s);
            /* what is written must be read back as the same */
            wx back = w_line(o, NULL);
            if(!back && wn[r.show].op != W_WORD) strcat(s, " !UNREADABLE");
            m2_free(o);
            snprintf(anst, sizeof anst, "%s", t);
        }
        printf("%s\t%s\t%s\t%s\t%s\n", l, errs[r.err], r.err ? r.why : t, r.note, s);
        fflush(stdout);
        if(getenv("SIM_CASWORK") && !r.err) {
            bool ok = cw_working(a, r.val);
            printf("  working %d\n", ok);
            extern struct expr **cas_work_rows; extern int cas_work_nrows;
            for(int i = 0; i < cas_work_nrows; i++) { if(cas_work_rows[i]) m2_to_linear(cas_work_rows[i], t, sizeof t); else t[0] = 0; printf("   | %s\n", t); m2_free(cas_work_rows[i]); }
            free(cas_work_rows); cas_work_rows = NULL; cas_work_nrows = 0;
        }
        m2_free(e);
    }
    fclose(f);
    return 0;
}
#endif
