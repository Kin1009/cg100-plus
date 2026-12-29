/* CG100+: units, what the core has of them (unit.h): their names, for a line that is drawn or read, and the units of Ans and the
   letters. The arithmetic and the lists are in units.c, a part. */
#include "unit.h"
#include "matrix.h"
#include "vars.h"
#include "parts.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The names, one after another; each half ends with an empty one */
#define U(name, f, over, m, kg, s, A, K, mol, flags, words) name "\0"
#define UNIT_PREFIXED
static char const names_p[] =
#include "unit_table.h"
;
#undef UNIT_PREFIXED
static char const names_o[] =
#include "unit_table.h"
;
#undef U

/* (their order is saved: new ones at the end) */
static char const prefix[][3] = { "f", "p", "n", "\xe6\x4b", "m", "c", "d", "h", "k", "M", "G", "T", "P" };
static int8_t const prefix_ten[] = { -15, -12, -9, -6, -3, -2, -1, 2, 3, 6, 9, 12, 15 };
#define NPRE (int)(sizeof prefix / sizeof *prefix)

static char const *name_at(char const *s, int i)
{
    while(i-- && *s) s += strlen(s) + 1;
    return s;
}
static int name_in(char const *s, char const *name, int len)
{
    for(int i = 0; *s; s += strlen(s) + 1, i++) if((int)strlen(s) == len && !memcmp(s, name, len)) return i;
    return -1;
}

bool unit_text(uint16_t code, char *out, int size)
{
    if(code < UNIT_TOK || code >= UNIT_END) return false;
    int c = code - UNIT_TOK, p = -1;
    char const *n;
    if(c >= 256) { p = (c - 256) >> 6; n = name_at(names_p, c & 63); }
    else n = c < UNIT_P ? name_at(names_p, c) : name_at(names_o, c - UNIT_P);
    snprintf(out, size, "[%s%s]", p >= 0 && p < NPRE ? prefix[p] : "", n);
    return true;
}

uint16_t unit_find(char const *name, int len)
{
    int i = name_in(names_p, name, len);
    if(i >= 0) return UNIT_TOK + i;
    if((i = name_in(names_o, name, len)) >= 0) return UNIT_TOK + UNIT_P + i;
    for(int p = 0; p < NPRE; p++) {
        int l = (int)strlen(prefix[p]);
        if(l < len && !memcmp(name, prefix[p], l) && (i = name_in(names_p, name + l, len - l)) >= 0) return UNIT_TOK + 256 + 64 * p + i;
    }
    return 0;
}

uint16_t unit_split(uint16_t code, int *ten)
{
    int c = code - UNIT_TOK;
    *ten = c >= 256 && (c - 256) >> 6 < NPRE ? prefix_ten[(c - 256) >> 6] : 0;
    return c >= 256 ? c & 63 : c;
}

bool unit_line, unit_busy;

/* In the line's text a unit is a function of its number: uq(12). text: the item's own */
void unit_ascii(uint16_t code, char const *text, char *out, int size)
{
    unit_line = true;
    if(text && text[0] != '[') { snprintf(out, size, "`to"); return; }
    uint16_t u = text ? unit_find(text + 1, (int)strlen(text) - 2) : code;
    if(!u) snprintf(out, size, "?");
    else snprintf(out, size, "uq(%d)", u - UNIT_TOK);
}

bool unit_token(uint16_t code)
{
    char t[32];
    if(code >= UNIT_TOK && code < UNIT_END) return true;
    if(code < 0xD000 || code >= UNIT_TOK) return false;
    snprintf(t, sizeof t, "%s", m2_token_text(code));
    int n = (int)strlen(t);
    return n > 2 && t[0] == '[' && t[n - 1] == ']';
}

/* An answer is a number and then its units: [km], or [kg] [m]^2 [s]^-3 */
bool unit_tail(expr_t const *e, unit_t *u)
{
    if(!e || !e->n) return false;
    int i = e->n;
    unit_t r = { 0 };
    while(i > 0) {
        int k = 1;
        item_t const *it = &e->it[i - 1];
        if(it->kind == IT_POW && i > 1) {
            char t[24];                     /* (it leaves the last 8 bytes free) */
            m2_to_linear(it->a, t, sizeof t);
            bool neg = (uint8_t)t[0] == 0x87 || t[0] == '-';
            k = atoi(t + neg);
            if(neg) k = -k;
            it--;
        }
        if(it->kind != IT_CHAR || it->code < UNIT_TOK || it->code >= UNIT_END || r.n == UNIT_PARTS || !k) break;
        memmove(r.c + 1, r.c, r.n * sizeof *r.c);
        memmove(r.e + 1, r.e, r.n);
        r.c[0] = it->code;
        r.e[0] = (int8_t)k;
        r.n++;
        i = (int)(it - e->it);
    }
    if(u) *u = r;
    return r.n > 0;
}

//--- The units of the letters and of Ans ----------------------------------------

typedef struct { double d; unit_t u; } kept_t;      /* d: the number it belongs to */
static kept_t *kept;
uint32_t unit_kept;
static bool read_;
uint16_t unit_recent[UNIT_RECENT];

void unit_load(void);
static double *number_of(int i) { return i == UNIT_ANS ? &ev_ans.d : &ev_vars[i].d; }

static void pack(void)
{
    vpack_t w;
    vp_begin(&w, 1);
    int n = 0;
    for(int i = 0; i <= UNIT_ANS; i++) if(unit_of(i)) n++;
    vp_u8(&w, n);
    for(int i = 0; i <= UNIT_ANS; i++) {
        unit_t const *u = unit_of(i);
        if(!u) continue;
        vp_u8(&w, i);
        vp_d(&w, kept[i].d);
        vp_u8(&w, u->n);
        for(int k = 0; k < u->n; k++) { vp_u16(&w, u->c[k]); vp_u8(&w, (uint8_t)u->e[k]); }
    }
    for(int i = 0; i < UNIT_RECENT; i++) vp_u16(&w, unit_recent[i]);
    vp_end(&w, VA_APP_UNITS);
}

void unit_load(void)
{
    if(read_) return;
    read_ = true;
    vread_t r;
    if(!vr_begin(&r, VA_APP_UNITS, 1)) return;
    kept_t *t = calloc(UNIT_ANS + 1, sizeof *t);
    uint32_t mask = 0;
    int n = t ? vr_u8(&r) : 0;
    for(int k = 0; k < n && k <= UNIT_ANS && !r.bad; k++) {
        int i = vr_u8(&r);
        double d = vr_d(&r);
        unit_t u = { .n = (uint8_t)vr_u8(&r) };
        if(i < 0 || i > UNIT_ANS || !u.n || u.n > UNIT_PARTS) { r.bad = true; break; }
        for(int j = 0; j < u.n; j++) {
            u.c[j] = (uint16_t)vr_u16(&r);
            u.e[j] = (int8_t)vr_u8(&r);
            if(u.c[j] < UNIT_TOK || u.c[j] >= UNIT_END) r.bad = true;
        }
        t[i] = (kept_t){ d, u };
        mask |= 1u << i;
    }
    uint16_t rc[UNIT_RECENT];
    for(int i = 0; i < UNIT_RECENT; i++) rc[i] = t ? (uint16_t)vr_u16(&r) : 0;
    if(!t || !vr_done(&r)) { free(t); return; }
    for(int i = 0; i < UNIT_RECENT; i++) unit_recent[i] = rc[i] >= UNIT_TOK && rc[i] < UNIT_END ? rc[i] : 0;
    kept = t;
    unit_kept = mask;
}

unit_t const *unit_of(int i)
{
    if(!(unit_kept >> i & 1) || !kept) return NULL;
    value_t const *v = i == UNIT_ANS ? &ev_ans : &ev_vars[i];
    return !v->kind && !v->im && v->d == kept[i].d ? &kept[i].u : NULL;
}

void unit_keep(int i, unit_t const *u)
{
    uint32_t was = unit_kept;
    if(u && !kept) kept = calloc(UNIT_ANS + 1, sizeof *kept);
    if(u && !kept) u = NULL;
    if(u) { kept[i] = (kept_t){ *number_of(i), *u }; unit_kept |= 1u << i; }
    else unit_kept &= ~(1u << i);
    if(unit_kept | was) { pack(); vars_touch(); }
}

void unit_used(uint16_t code)
{
    int i = 0;
    if(!read_) unit_load();
    if(unit_recent[0] == code) return;
    while(i < UNIT_RECENT - 1 && unit_recent[i] != code) i++;
    memmove(unit_recent + 1, unit_recent, i * sizeof *unit_recent);
    unit_recent[0] = code;
    pack();
    vars_touch();
}

void unit_plain(void)
{
    if(!unit_kept) return;
    if(ev_stored >= 0 && unit_kept >> ev_stored & 1) unit_keep(ev_stored, NULL);
    if(unit_kept >> UNIT_ANS & 1) unit_keep(UNIT_ANS, NULL);
}


void unit_ans_of(expr_t const *res)
{
    unit_t u;
    bool has = unit_tail(res, &u);
    if(has || unit_kept >> UNIT_ANS & 1) unit_keep(UNIT_ANS, has ? &u : NULL);
}

/* What the evaluator finds in the text: small functions here, for a part's address must not be kept outside it */
static value_t f_token(value_t const *a, int n) { (void)n; return unit_busy ? uq_token((int)a[0].d) : ev_fail(EV_SYNTAX, "Units are for Calculate"); }
static value_t f_to(value_t a, value_t b) { (void)a; (void)b; return ev_fail(EV_SYNTAX, "\xe6\x9e goes between two units"); }

/* What works its line out many times, or on many numbers, takes none */
bool unit_blocked(char const *s)
{
    static char const no[][8] = { "sigma(", "deriv(", "integ(", "`d2(", "`sn(", "`so(", "`fmin(", "`fmax(", "`sg(", "yfn(", "{", "[", "List", "Mat", "Vct" };
    for(unsigned i = 0; i < sizeof no / sizeof *no; i++) if(strstr(s, no[i])) return true;
    return false;
}

bool unit_wanted(char const *ascii)
{
    static bool named;
    if(!read_) unit_load();
    bool has = unit_line && (strstr(ascii, "uq(") || strstr(ascii, "`to"));
    if(!has && !(os_extras && unit_kept)) return false;
    if(!named) {                        /* (only now: a longer list of names is a slower line, and most people never come here) */
        named = true;
        ev_register("uq(", 1, 1, f_token);
        ev_register_infix("`to", 15, f_to);
    }
    if(has) return true;
    if(unit_blocked(ascii)) return false;           /* (a letter's or Ans's unit only: their numbers, as ever) */
    return (unit_kept & ev_letters_in(ascii)) || (unit_of(UNIT_ANS) && strstr(ascii, "Ans"));
}
