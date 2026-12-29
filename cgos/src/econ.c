/* E-CON5 (CG100+, the + only; Casio's measures with its CLAB box): an ESP32 on the 3-pin port measures what is asked for
   (econ_esp32/econ_esp32.ino, docs/ECON5.md), this app asks it for the values. Three at a time, each any channel
   number of the box's, with a sensor file <name>.g4c (f(x) from the box's value to the shown one, and its unit); n samples in y seconds, or one at each EXE; into lists,
   a graph, a table and CSV. In a part of its own (.CGECON.CGP): opened from HOME's E-CON5 cell. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "apps.h"
#include "csvio.h"
#include "econ_fs.h"
#include "econ_link.h"
#include "eval.h"
#include "lang.h"
#include "lines.h"
#include "math2d.h"
#include "memview.h"
#include "os.h"
#include "osfont.h"
#include "theme.h"
#include "vars.h"
#include "gt.h"
#include "../econ_esp32/econ_core.h"

void mem_status_line(char const *text);             /* memory.c */

#define ROWS     7                  /* of 24 px from y 48 */
#define NAME_MAX_ (FILE_NAME_MAX - 4)
#define LIVE_MS  500                /* the values on the first page */
#define QUIET_MS 120000             /* no key for so long: no more asking, so that Auto Power Off comes */

enum { CH_OFF, CH_VOLT, CH_FILE };
typedef struct { uint8_t kind; uint16_t num; char name[NAME_MAX_ + 1]; } chan_t;       /* num: the box's channel */
typedef struct {
    char unit[10];                  /* Casio's codes, at most 8 bytes: a list's SUB name */
    char f[120];                    /* for the evaluator, x in volts; "": the voltage itself */
    uint8_t ex[160];                /* ... and as typed, to be edited again (vars_pack_expr); exn 0: from a PC */
    int exn;
} sensor_t;

static struct {
    chan_t ch[EC_COLS];
    int n;                          /* samples */
    double secs;
    int trig;                       /* 0: at once, 1-3: that channel */
    bool trig_up;
    double trig_level;
    int list;                       /* the first of the lists, 1 up */
} S;
static sensor_t sen[EC_COLS];
static double zero[EC_COLS];    /* taken off the value (Zero Channel), until the channel changes */

/* the samples of the last capture */
static float *t_data, *v_data[EC_COLS];
static int have;
static uint8_t data_on;             /* the channels in it, as bits */

static bool box_on;                 /* the sensor box answered */
static uint32_t box_min;
static double live[EC_COLS];        /* what the box read last; NAN: nothing */
static bool inited, go_home;

static char const *const units[] = { "\x9c" "C", "K", "V", "mV", "A", "mA", "Pa", "kPa", "N", "m", "cm", "m/s", "lux", "%", "pH", "Hz", "dB", "ppm", "\x9c" "F" };
#define UNITS (int)(sizeof units / sizeof *units)

//--- the sensor box --------------------------------------------------------------------------------------------

/* one question, its answer in r; the port is open */
static bool ask(char const *q, char *r, int size)
{
    for(int attempt = 0; attempt < 2; attempt++) {
        link_send(q);
        int n = link_recv(r, size, 80);
        if(n > 0 && strcmp(r, "ERR sum")) return true;
        if(!n) return false;            /* nothing at all: not plugged in, no second wait */
    }
    return false;
}

/* the box's channel of each column, -1: the column is off */
static int wire_ch(int c) { return S.ch[c].kind == CH_OFF ? -1 : S.ch[c].num; }

static double unpack_value(int32_t v) { return v == EC_NONE ? NAN : v / 1000.0; }

/* "R", its answer into live; the port is open */
static bool read_now(void)
{
    char q[40], r[EC_LINE];
    int32_t v[EC_COLS];
    snprintf(q, sizeof q, "R %d %d %d", wire_ch(0), wire_ch(1), wire_ch(2));
    if(!ask(q, r, sizeof r) || r[0] != 'V' || ec_nums(r + 1, v, EC_COLS) != EC_COLS) return false;
    for(int c = 0; c < EC_COLS; c++) live[c] = unpack_value(v[c]);
    return true;
}

/* is it there, and what does it read now */
static bool box_read(void)
{
    char r[EC_LINE];
    int32_t v[2];
    bool ok = link_begin();
    if(ok && !box_on) {
        ok = ask("?", r, sizeof r) && !strncmp(r, "ECON 2 ", 7) && ec_nums(r + 7, v, 1) == 1;
        if(ok) box_min = (uint32_t)v[0];
    }
    if(ok) ok = read_now();
    link_end();
    box_on = ok;
    if(!ok) for(int c = 0; c < EC_COLS; c++) live[c] = NAN;
    return ok;
}

//--- sensors ---------------------------------------------------------------------------------------------------

/* f(x); false: it has no value there */
static bool apply(sensor_t const *s, double x, double *out)
{
    if(!s->f[0]) { *out = x; return true; }
    value_t was = ev_vars[26];
    ev_vars[26] = ev_real(x);
    bool ok = ev_value(s->f, out);
    ev_vars[26] = was;
    return ok;
}

static bool channel_value(int c, double x, double *out)
{
    if(isnan(x) || S.ch[c].kind == CH_OFF || !apply(&sen[c], x, out)) return false;
    *out -= zero[c];
    return true;
}

static char const *channel_name(int c)
{
    return S.ch[c].kind == CH_FILE ? S.ch[c].name : TR(S.ch[c].kind == CH_VOLT ? "Voltage" : "Off");
}

static void number_text(double v, char *out, int size) { ev_num_text(v, 4, '-', out, size); }

/* in the file a unit is UTF-8, on the screen Casio's codes: the degree sign and a squared */
static void unit_convert(char const *in, char *out, int size, bool to_casio)
{
    static char const *const map[][2] = { { "\xc2\xb0", "\x9c" }, { "\xc2\xb2", "\xe5\xc2" }, { "\xc2\xb3", "\xe5\xc3" } };
    int n = 0;
    while(*in && n < size - 3) {
        int k;
        for(k = 0; k < 3; k++) if(!strncmp(in, map[k][!to_casio ? 1 : 0], strlen(map[k][!to_casio ? 1 : 0]))) break;
        if(k < 3) {
            char const *to = map[k][to_casio ? 1 : 0];
            in += strlen(map[k][to_casio ? 0 : 1]);
            while(*to) out[n++] = *to++;
        }
        else out[n++] = *in++;
    }
    out[n] = 0;
}

static void file_of(char const *name, char *path) { snprintf(path, FILE_NAME_MAX + 1, "%s.g4c", name); }

static bool sensor_load(char const *name, sensor_t *s)
{
    char path[FILE_NAME_MAX + 1], b[600];
    file_of(name, path);
    int n = econ_read(path, b, sizeof b - 1);
    if(n < 4) return false;
    b[n] = 0;
    memset(s, 0, sizeof *s);
    if(strncmp(b, "G4C1", 4)) return false;
    for(char *p = b; p && *p; ) {
        char *end = strchr(p, '\n');
        if(end) *end = 0;
        int len = strlen(p);
        if(len && p[len - 1] == '\r') p[len - 1] = 0;
        if(!strncmp(p, "unit=", 5)) unit_convert(p + 5, s->unit, sizeof s->unit, true);
        else if(!strncmp(p, "f=", 2)) snprintf(s->f, sizeof s->f, "%s", p + 2);
        else if(!strncmp(p, "e=", 2)) {
            for(char const *h = p + 2; h[0] && h[1] && s->exn < (int)sizeof s->ex; h += 2) {
                int hi = ec_hex(h[0]), lo = ec_hex(h[1]);
                if(hi < 0 || lo < 0) break;
                s->ex[s->exn++] = (uint8_t)(hi << 4 | lo);
            }
        }
        p = end ? end + 1 : NULL;
    }
    return s->f[0] != 0;
}

static bool sensor_save(char const *name, sensor_t const *s)
{
    char path[FILE_NAME_MAX + 1], b[600], unit[24];
    file_of(name, path);
    unit_convert(s->unit, unit, sizeof unit, false);
    int n = snprintf(b, sizeof b, "G4C1\nunit=%s\nf=%s\ne=", unit, s->f);
    for(int i = 0; i < s->exn && n < (int)sizeof b - 4; i++) n += snprintf(b + n, sizeof b - n, "%02X", s->ex[i]);
    b[n++] = '\n';
    return econ_write(path, b, n) == 0;
}

/* a channel's sensor as its setting says (a file that has gone: the voltage) */
static void channel_load(int c)
{
    zero[c] = 0;
    memset(&sen[c], 0, sizeof sen[c]);
    strcpy(sen[c].unit, "V");
    if(S.ch[c].kind == CH_FILE && !sensor_load(S.ch[c].name, &sen[c])) {
        S.ch[c].kind = CH_VOLT;
        memset(&sen[c], 0, sizeof sen[c]);
        strcpy(sen[c].unit, "V");
    }
}

//--- kept settings ---------------------------------------------------------------------------------------------

static void pack(void)
{
    vpack_t w;
    vp_begin(&w, 1);
    for(int c = 0; c < EC_COLS; c++) { vp_u8(&w, S.ch[c].kind); vp_u16(&w, S.ch[c].num); vp_text(&w, S.ch[c].name); }
    vp_u16(&w, S.n);
    vp_d(&w, S.secs);
    vp_u8(&w, S.trig); vp_u8(&w, S.trig_up); vp_d(&w, S.trig_level);
    vp_u8(&w, S.list);
    vp_end(&w, VA_APP_ECON);
}

static void unpack(void)
{
    S.ch[0].kind = CH_VOLT;
    for(int c = 0; c < EC_COLS; c++) S.ch[c].num = c + 1;
    S.n = 100; S.secs = 10; S.trig_up = true; S.trig_level = 1; S.list = 1;
    vread_t r;
    if(vr_begin(&r, VA_APP_ECON, 1)) {
        chan_t ch[EC_COLS];
        for(int c = 0; c < EC_COLS; c++) { ch[c].kind = vr_u8(&r); ch[c].num = vr_u16(&r); vr_text(&r, ch[c].name, sizeof ch[c].name); }
        int n = vr_u16(&r);
        double secs = vr_d(&r);
        int trig = vr_u8(&r), up = vr_u8(&r);
        double volts = vr_d(&r);
        int list = vr_u8(&r);
        if(vr_done(&r) && n >= 1 && n <= EC_MAX && trig <= 3 && list >= 1 && list <= VARS_LISTS - EC_COLS) {
            memcpy(S.ch, ch, sizeof ch);
            S.n = n; S.secs = secs; S.trig = trig; S.trig_up = up; S.trig_level = volts; S.list = list;
        }
    }
    for(int c = 0; c < EC_COLS; c++) channel_load(c);
}

//--- drawing ---------------------------------------------------------------------------------------------------

static void status(void)
{
    char s[40];
    snprintf(s, sizeof s, "%s", TR(box_on ? "Connected" : "Not connected"));
    mem_status_line(s);
}

static void title(char const *t) { os_text_raw(FR_X, FR_Y + 24, OSF_MATH, 0x001f, t); }

/* a list's row: a name at the left, a value at the right, the lit one white on black as Memory's */
static void row(int y, char const *l, char const *r, bool lit, bool sb)
{
    uint16_t fg = lit ? OS_WHITE : OS_BLACK;
    if(lit) {
        drect(FR_X, FR_Y + y, FR_X + list_end(sb), FR_Y + y + 23, OS_BLACK);
        theme_sel_rect(FR_X, FR_Y + y, FR_X + list_end(sb), FR_Y + y + 23);
    }
    osfont_t f = os_text_raw_width(OSF_MATH, l) + os_text_raw_width(OSF_MATH, r) + 24 > at_right(366) ? OSF_MENU : OSF_MATH;
    int dy = f == OSF_MATH ? 0 : 3;
    os_text_raw(FR_X + 4, FR_Y + y + dy, f, fg, l);
    os_text_raw(FR_X + at_right(372) - os_text_raw_width(f, r), FR_Y + y + dy, f, fg, r);
}

static void scrollbar(int n, int top)
{
    if(n <= ROWS) return;
    int t = 48 + 167 * top / n, e = 48 + 167 * (top + ROWS) / n - 1, x = FR_X + LIST_SB_X;
    drect(x, FR_Y + t, x, FR_Y + e, OS_BLACK);
    drect(x - 1, FR_Y + t + 1, x + 1, FR_Y + e - 1, OS_BLACK);
}

/* the lit row and the first on show, after UP, DOWN and the page keys */
static void list_keys(int k, int n, int *sel, int *top)
{
    if(k == K_UP || k == K_DOWN) *sel = list_step(k, *sel, n);
    if(k == K_PGUP) { *sel -= ROWS; page_on(k, *sel, n); }
    if(k == K_PGDOWN) { *sel += ROWS; page_on(k, *sel, n); }
    if(*sel >= n) *sel = n - 1;
    if(*sel < 0) *sel = 0;
    if(*sel < *top) *top = *sel;
    if(*sel >= *top + ROWS) *top = *sel - ROWS + 1;
}

//--- asking for things ------------------------------------------------------------------------------------------

static void (*ask_behind)(void);
static int digit_of(int k);

/* a line typed in a panel over the screen: label, what it holds now (or first, a key that began it). false: BACK */
static bool ask_expr(char const *label, expr_t *e, int first, bool replace)
{
    cursor_t c = { e, e->n };
    if(first >= 0) keypad_type(&c, first);
    key_wait_release();
    bool once = true, taken = false;
    while(1) {
        popup_under(ask_behind, &once);
        popup_frame(53, 132);
        os_text(OS_X + 40, OS_Y + 67, OSF_MENU, OS_BLACK, label);
        for(int x = 32; x <= 344; x += 2) gint_vram[DWIDTH * (OS_Y + 108) + OS_X + x] = OS_BLACK;
        int w, up, down;
        m2_measure(e, &w, &up, &down);
        m2_clip_x(OS_X + 36, OS_X + 344);
        int x = w > 296 ? OS_X + 340 - w : OS_X + 40;           /* (a long one: its end) */
        m2_draw(e, x, OS_Y + 144, &c);
        m2_clip_x(0, DWIDTH - 1);
        dupdate();
        int k = key_wait();
        if(k == K_HOME) { go_home = true; break; }
        if(k == K_BACK) break;
        if(k == K_EXE || k == K_OK) { taken = !m2_empty(e); break; }
        if(k == K_AC || (replace && (digit_of(k) >= 0 || k == K_DOT || k == K_MINUS))) { m2_clear(e); c = (cursor_t){ e, 0 }; }
        if(k != K_SHIFT && k != K_ALPHA) replace = false;   /* a number typed over the one there, as the OS's */
        if(k != K_AC) keypad_type(&c, k);
    }
    keypad_mod_clear();
    return taken;
}

static bool ask_number(char const *label, double *v, double lo, double hi, int first)
{
    expr_t *e = m2_new(NULL, 0, false);
    if(!e) return false;
    cursor_t c = { e, 0 };
    char t[24];
    if(first < 0) { number_text(*v, t, sizeof t); for(char const *p = t; *p; p++) m2_insert_char(&c, *p == '-' ? 0x87 : *p); }
    bool ok = false;
    while(ask_expr(label, e, first, first < 0)) {
        char a[64];
        double x;
        m2_to_ascii(e, a, sizeof a);
        if(!ev_value(a, &x)) popup_message("Syntax ERROR", NULL, ask_behind);
        else if(x < lo || x > hi) popup_message("Out of Domain", NULL, ask_behind);
        else { *v = x; ok = true; break; }
        first = -1;
    }
    m2_free(e);
    return ok;
}

static int digit_of(int k)
{
    static int const keys[10] = { K_0, K_1, K_2, K_3, K_4, K_5, K_6, K_7, K_8, K_9 };
    for(int d = 0; d < 10; d++) if(k == keys[d]) return d;
    return -1;
}

static bool yes_no(char const *q)
{
    static char const *const ask_ok[2] = { "Yes", "No" };
    return popup_ask(q, ask_ok, 2, ask_behind) == 0;
}

//--- sensor files -----------------------------------------------------------------------------------------------

#define FILES_MAX 64
/* the .g4c files' names without the ending; how many */
static int sensor_names(char (*names)[NAME_MAX_ + 1])
{
    file_find_t *f = calloc(FILES_MAX, sizeof *f);
    if(!f) return 0;
    int got = econ_find("*.g4c", f, FILES_MAX), n = 0;
    for(int i = 0; i < got; i++) {
        int len = strlen(f[i].name) - 4;
        if(f[i].folder || f[i].cut || len < 1 || f[i].name[0] == '.') continue;
        memcpy(names[n], f[i].name, len);
        names[n++][len] = 0;
    }
    free(f);
    return n;
}

/* one of the sensor files; -1: none taken. lead: rows before them in the list */
static int pick_sensor(char const *head, char const *const *lead, int nlead, char (*names)[NAME_MAX_ + 1], int n, int sel)
{
    static popitem_t it[4 + FILES_MAX];         /* (not on the heap: it points into this part, which can go) */
    memset(it, 0, sizeof it);
    for(int i = 0; i < nlead; i++) it[i].label = lead[i];
    for(int i = 0; i < n; i++) it[nlead + i] = (popitem_t){ names[i], NULL, POP_RAW };
    return popup_list(head, it, nlead + n, sel, ask_behind);
}

/* the sensor's page: its name, unit and f(x), and two readings instead of a formula. true: saved, name set */
static char edit_name[NAME_MAX_ + 1];
static sensor_t edit;
static int edit_ch;                 /* the channel whose voltage is shown beside it */
static bool edit_new;
static double cal_x[2], cal_value[2];
static int ed_sel;

static void editor_draw(void)
{
    char r[64], t[24];
    os_clear();
    status();
    title(TR(edit_new ? "New Sensor" : "Sensor"));
    for(int i = 0, y = 48; i < 5; i++, y += 24) {
        r[0] = 0;
        if(i == 1) snprintf(r, sizeof r, "%s", edit.unit);
        row(y, TR((char const *[]){ "Name", "Unit", "f(x)=", "2-Point Calibration", "Save" }[i]), i ? r : edit_name, i == ed_sel, false);
    }
    if(edit.f[0]) {             /* the formula as typed, under the rows (a fraction is taller than one) */
        expr_t *e = edit.exn ? vars_unpack_expr(edit.ex, edit.exn) : NULL;
        os_text(FR_X + 4, FR_Y + 171, OSF_MENU, 0x001f, "f(x)=");
        if(e) {
            int w, up, down;
            m2_measure(e, &w, &up, &down);
            m2_draw_color(e, FR_X + 56, FR_Y + 168 + (up > 4 ? up - 4 : 0), OS_BLACK);
            m2_free(e);
        }
        else os_text_raw(FR_X + 56, FR_Y + 171, OSF_MENU, OS_BLACK, edit.f);
    }
    /* what it makes of the channel's value now, or of 1 */
    double x = box_on && !isnan(live[edit_ch]) ? live[edit_ch] : 1, v;
    if(edit.f[0] && apply(&edit, x, &v)) {
        char vt[24];
        number_text(x, t, sizeof t);
        number_text(v, vt, sizeof vt);
        snprintf(r, sizeof r, TR("x=%s gives %s %s"), t, vt, edit.unit);
        os_text_raw(FR_X + 4, FR_Y + at_bottom(196), OSF_MENU, OS_BLACK, r);
    }
}

static bool edit_formula(int first)
{
    expr_t *e = edit.exn ? vars_unpack_expr(edit.ex, edit.exn) : NULL;
    if(!e) {                    /* none yet, or written on a computer: its characters */
        if(!(e = m2_new(NULL, 0, false))) return false;
        cursor_t c = { e, 0 };
        for(char const *p = edit.f; *p; p++) m2_insert_char(&c, *p == 'x' ? 0x90 : *p == '*' ? 0xA9 : *p == '/' ? 0xB9 : *p == '~' ? 0x87 : (uint8_t)*p);
    }
    bool ok = false;
    while(ask_expr("f(x)=   (x: the value read)", e, first, false)) {
        char a[sizeof edit.f + 8];
        double v;
        first = -1;
        m2_to_ascii(e, a, sizeof a);
        sensor_t was = edit;
        snprintf(edit.f, sizeof edit.f, "%s", a);
        if(strlen(a) >= sizeof edit.f - 1) popup_message("Too long", NULL, ask_behind);
        else if(ev_letters_in(a) & ~(1u << 26)) popup_message("Use x only", NULL, ask_behind);
        else if(!apply(&edit, 1, &v) && !apply(&edit, 2, &v)) popup_message("Syntax ERROR", NULL, ask_behind);
        else {
            int n = vars_pack_expr(e, edit.ex, sizeof edit.ex);
            edit.exn = n > 0 ? n : 0;
            ok = true;
            break;
        }
        edit = was;
    }
    m2_free(e);
    return ok;
}

/* f from two readings: the straight line through them */
static void calibrate(void)
{
    for(int i = 0; i < 2; i++) {
        double x = box_on && !isnan(live[edit_ch]) ? live[edit_ch] : cal_x[i];
        if(!ask_number(i ? "Point 2: x read" : "Point 1: x read", &x, -1e6, 1e6, -1)) return;
        double value = cal_value[i];
        if(!ask_number(i ? "Point 2: value there" : "Point 1: value there", &value, -1e12, 1e12, -1)) return;
        cal_x[i] = x;
        cal_value[i] = value;
        if(box_on) box_read();
    }
    if(cal_x[0] == cal_x[1]) { popup_message("The two readings", "must differ", ask_behind); return; }
    double a = (cal_value[1] - cal_value[0]) / (cal_x[1] - cal_x[0]), b = cal_value[0] - a * cal_x[0];
    char sa[24], sb[24];
    ev_num_text(a, 8, '~', sa, sizeof sa);
    ev_num_text(fabs(b), 8, '~', sb, sizeof sb);
    if(strchr(sa, 'E') || strchr(sb, 'E')) { popup_message("Out of Domain", NULL, ask_behind); return; }
    snprintf(edit.f, sizeof edit.f, "%s*x%c%s", sa, b < 0 ? '-' : '+', sb);
    edit.exn = 0;
}

static bool sensor_editor(char const *name, int c)
{
    snprintf(edit_name, sizeof edit_name, "%s", name);
    memset(&edit, 0, sizeof edit);
    strcpy(edit.unit, "V");
    if(name[0] && !sensor_load(name, &edit)) strcpy(edit.unit, "V");
    edit_ch = c;
    edit_new = !name[0];
    ed_sel = 0;
    void (*behind)(void) = ask_behind;
    ask_behind = editor_draw;
    bool saved = false;
    while(!go_home) {
        editor_draw();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) { go_home = true; break; }
        if(k == K_BACK) break;
        if(k == K_UP || k == K_DOWN) ed_sel = list_step(k, ed_sel, 5);
        bool typed = digit_of(k) >= 0 || k == K_XTT;
        if(k != K_EXE && k != K_OK && !(ed_sel == 2 && typed)) continue;
        if(ed_sel == 0) {
            char t[NAME_MAX_ + 1];
            strcpy(t, edit_name);
            popup_filename_space = popup_filename_end = true;
            if(popup_filename("Name", t, NAME_MAX_, editor_draw)) strcpy(edit_name, t);
            popup_filename_space = popup_filename_end = false;
        }
        else if(ed_sel == 1) {
            popitem_t it[UNITS + 1];
            for(int i = 0; i < UNITS; i++) it[i] = (popitem_t){ units[i], NULL, POP_RAW };
            it[UNITS] = (popitem_t){ "Other", NULL, 0 };
            int r = popup_list("Unit", it, UNITS + 1, 0, editor_draw);
            if(r >= 0 && r < UNITS) snprintf(edit.unit, sizeof edit.unit, "%s", units[r]);
            else if(r == UNITS) {
                char t[9] = "";
                if(popup_filename("Unit", t, 8, editor_draw)) snprintf(edit.unit, sizeof edit.unit, "%s", t);
            }
        }
        else if(ed_sel == 2) edit_formula(typed ? k : -1);
        else if(ed_sel == 3) calibrate();
        else {
            if(!edit_name[0]) popup_message("Type a name first", NULL, editor_draw);
            else if(!edit.f[0]) popup_message("Type f(x) first", NULL, editor_draw);
            else {
                char path[FILE_NAME_MAX + 1];
                file_of(edit_name, path);
                if(strcmp(edit_name, name) && econ_size(path) >= 0 && !yes_no("Overwrite?")) continue;
                if(sensor_save(edit_name, &edit)) { saved = true; break; }
                popup_message("Can't save", "Check the name and storage", editor_draw);
            }
        }
    }
    ask_behind = behind;
    return saved;
}

//--- the results ------------------------------------------------------------------------------------------------

static int columns(int *col)
{
    int n = 0;
    for(int c = 0; c < EC_COLS; c++) if(data_on >> c & 1) col[n++] = c;
    return n;
}

static void free_data(void)
{
    free(t_data);
    t_data = NULL;
    for(int c = 0; c < EC_COLS; c++) { free(v_data[c]); v_data[c] = NULL; }
    have = 0;
    data_on = 0;
}

static bool alloc_data(int n)
{
    free_data();
    bool ok = (t_data = malloc(n * sizeof *t_data)) != NULL;
    for(int c = 0; c < EC_COLS; c++) {
        if(S.ch[c].kind == CH_OFF) continue;
        data_on |= 1 << c;
        ok = ok && (v_data[c] = malloc(n * sizeof **v_data)) != NULL;
    }
    if(!ok) free_data();
    return ok;
}

static void add_sample(double t, double const *x)
{
    t_data[have] = (float)t;
    for(int c = 0; c < EC_COLS; c++) {
        double v;
        if(v_data[c]) v_data[c][have] = channel_value(c, x[c], &v) ? (float)v : NAN;
    }
    have++;
}

/* the time and each channel into the lists from S.list on, their SUB names the units */
static double tidy(float x);
static void to_lists(void)
{
    int col[EC_COLS], nc = columns(col);
    double *d = malloc(have * sizeof *d);
    if(!d || !have) { free(d); return; }
    for(int k = 0; k <= nc; k++) {
        for(int i = 0; i < have; i++) {
            float x = k ? v_data[col[k - 1]][i] : t_data[i];
            d[i] = isnan(x) ? 0 : tidy(x);
        }
        if(!vars_list_store(S.list - 1 + k, d, have)) { popup_message("Memory ERROR", NULL, ask_behind); break; }
        vars_set_list_sub(S.list - 1 + k, k ? sen[col[k - 1]].unit : "t(s)");
    }
    free(d);
}

/* a stored float without its binary tail (0.4, not 0.4000000059) */
static double tidy(float x)
{
    if(x == 0 || isnan(x)) return x;
    double m = pow(10, 6 - floor(log10(fabs((double)x))));
    return round(x * m) / m;
}

static bool csv_cell(int r, int k, double *v)
{
    int col[EC_COLS];
    columns(col);
    float x = k ? v_data[col[k - 1]][r] : t_data[r];
    *v = tidy(x);
    return !isnan(x);
}

static void save_csv(void)
{
    int col[EC_COLS], nc = columns(col);
    char const *sub[EC_COLS + 1] = { "t(s)" };
    for(int k = 0; k < nc; k++) sub[k + 1] = sen[col[k]].unit;
    csv_save("ECON", have, nc + 1, csv_cell, sub, ask_behind);
}

static int g_ch, g_at, g_top;       /* the graph's channel (of those in the data), its trace, the table's first row */
static bool g_table;

static void results_draw(void)
{
    int col[EC_COLS];
    columns(col);
    os_clear();
    status();
    char s[80], a[24], b[24], m[24];
    if(g_table) {
        int nc = columns(col), w = 372 / (nc + 1);
        for(int k = 0; k <= nc; k++) {
            if(k) snprintf(s, sizeof s, "CH%d %s", S.ch[col[k - 1]].num, sen[col[k - 1]].unit);
            else strcpy(s, "t(s)");
            os_text_raw(FR_X + (k + 1) * w - os_text_raw_width(OSF_MENU, s), FR_Y + 28, OSF_MENU, 0x001f, s);
        }
        drect(FR_X, FR_Y + 47, FR_X + FR_W - 1, FR_Y + 47, OS_BLACK);
        for(int i = g_top, y = 48; i < have && i < g_top + ROWS; i++, y += 24) {
            uint16_t fg = i == g_at ? OS_WHITE : OS_BLACK;
            if(i == g_at) {
                drect(FR_X, FR_Y + y, FR_X + list_end(have > ROWS), FR_Y + y + 23, OS_BLACK);
                theme_sel_rect(FR_X, FR_Y + y, FR_X + list_end(have > ROWS), FR_Y + y + 23);
            }
            for(int k = 0; k <= nc; k++) {
                float x = k ? v_data[col[k - 1]][i] : t_data[i];
                if(isnan(x)) strcpy(s, "-");
                else number_text(x, s, sizeof s);
                os_text_raw(FR_X + (k + 1) * w - os_text_raw_width(OSF_MENU, s), FR_Y + y + 3, OSF_MENU, fg, s);
            }
        }
        scrollbar(have, g_top);
        return;
    }
    int c = col[g_ch];
    float const *y = v_data[c];
    double lo = 0, hi = 0, sum = 0;
    int count = 0;
    for(int i = 0; i < have; i++) {
        if(isnan(y[i])) continue;
        if(!count || y[i] < lo) lo = y[i];
        if(!count || y[i] > hi) hi = y[i];
        sum += y[i];
        count++;
    }
    snprintf(s, sizeof s, "CH%d %s (%s)", S.ch[c].num, channel_name(c), sen[c].unit);
    os_text_raw(FR_X + 4, FR_Y + 25, OSF_MENU, 0x001f, s);
    int x0 = 58, x1 = at_right(378), y0 = 46, y1 = at_bottom(164);
    double top = hi, bottom = lo;
    if(top - bottom < 1e-9) { top += 1; bottom -= 1; }
    double tmax = have > 1 ? t_data[have - 1] - t_data[0] : 1;
    if(tmax <= 0) tmax = 1;
    number_text(top, a, sizeof a);
    number_text(bottom, b, sizeof b);
    os_text_raw(FR_X + x0 - 3 - os_text_raw_width(OSF_SMALL, a), FR_Y + y0, OSF_SMALL, OS_BLACK, a);
    os_text_raw(FR_X + x0 - 3 - os_text_raw_width(OSF_SMALL, b), FR_Y + y1 - 11, OSF_SMALL, OS_BLACK, b);
    drect(FR_X + x0, FR_Y + y0, FR_X + x0, FR_Y + y1, OS_BLACK);
    drect(FR_X + x0, FR_Y + y1, FR_X + x1, FR_Y + y1, OS_BLACK);
    bool drawn = ln_begin_own(x0, y0, x1, y1, 0x001f, 384, 0);
    bool up = true;                     /* the pen: up over a sample without a value */
    int cx = -1, cy = 0;
    for(int i = 0; i < have; i++) {
        if(isnan(y[i])) { up = true; continue; }
        double x = x0 + 2 + (t_data[i] - t_data[0]) / tmax * (x1 - x0 - 4);
        double yy = y1 - 2 - (y[i] - bottom) / (top - bottom) * (y1 - y0 - 4);
        if(i == g_at) { cx = (int)x; cy = (int)yy; }
        if(!drawn) dpixel(FR_X + (int)x, FR_Y + (int)yy, 0x001f);
        else if(up) ln_move(x, yy);
        else ln_to(x, yy);
        up = false;
    }
    if(drawn) ln_end();
    if(cx >= 0) {                       /* the trace */
        drect(FR_X + cx, FR_Y + y0, FR_X + cx, FR_Y + y1 - 1, 0x8410);
        drect(FR_X + cx - 3, FR_Y + cy - 3, FR_X + cx + 3, FR_Y + cy + 3, 0xf800);
    }
    number_text(t_data[g_at], a, sizeof a);
    if(isnan(y[g_at])) strcpy(b, "-");
    else number_text(y[g_at], b, sizeof b);
    snprintf(s, sizeof s, "t=%ss   y=%s %s   (%d/%d)", a, b, sen[c].unit, g_at + 1, have);
    os_text_raw(FR_X + 4, FR_Y + at_bottom(170), OSF_MENU, OS_BLACK, s);
    if(count) {
        number_text(lo, a, sizeof a);
        number_text(hi, b, sizeof b);
        number_text(sum / count, m, sizeof m);
        snprintf(s, sizeof s, TR("Min %s   Max %s   Mean %s"), a, b, m);
        os_text_raw(FR_X + 4, FR_Y + at_bottom(192), OSF_MENU, OS_BLACK, s);
    }
}

static void results(void)
{
    if(!have) { popup_message("No Data", NULL, ask_behind); return; }
    int col[EC_COLS], nc = columns(col);
    g_ch = g_at = g_top = 0;
    g_table = false;
    void (*behind)(void) = ask_behind;
    ask_behind = results_draw;
    while(!go_home) {
        results_draw();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) { go_home = true; break; }
        if(k == K_BACK) break;
        if(k == K_EXE || k == K_OK) g_table = !g_table;
        if(g_table) {
            list_keys(k, have, &g_at, &g_top);
        }
        else {
            if((k == K_UP || k == K_DOWN) && nc) g_ch = (g_ch + (k == K_UP ? nc - 1 : 1)) % nc;
            int step = have > 100 ? have / 100 : 1;
            if(k == K_LEFT) g_at = g_at > step ? g_at - step : 0;
            if(k == K_RIGHT) g_at = g_at + step < have - 1 ? g_at + step : have - 1;
            if(k == K_PGUP) g_at = 0;
            if(k == K_PGDOWN) g_at = have - 1;
            if(g_at >= g_top + ROWS || g_at < g_top) g_top = g_at;
        }
        if(k == K_TOOLS) {
            static popitem_t const it[2] = { { "Save CSV", NULL, 0 }, { "Store in Lists", NULL, 0 } };
            int r = popup_list("Tools", it, 2, 0, results_draw);
            if(r == 0) save_csv();
            if(r == 1) { to_lists(); popup_message("Complete!", NULL, results_draw); }
        }
    }
    ask_behind = behind;
}

//--- capturing --------------------------------------------------------------------------------------------------

/* the values now, a line each from y; returns the y under them */
static int live_lines(int y)
{
    for(int c = 0; c < EC_COLS; c++) {
        if(!(data_on >> c & 1)) continue;
        char s[80], t[24];
        double v;
        if(channel_value(c, live[c], &v)) number_text(v, t, sizeof t);
        else strcpy(t, "-");
        snprintf(s, sizeof s, "CH%d  %s %s", S.ch[c].num, t, sen[c].unit);
        os_text_raw(FR_X + 12, FR_Y + y, OSF_MATH, OS_BLACK, s);
        y += 24;
    }
    return y;
}

static void capture_draw(char const *what)
{
    os_clear();
    status();
    title(TR("Capturing"));
    os_text_raw(FR_X + 4, FR_Y + 52, OSF_MENU, OS_BLACK, what);
    drect(FR_X + 4, FR_Y + 74, FR_X + at_right(378), FR_Y + 83, OS_BLACK);
    drect(FR_X + 5, FR_Y + 75, FR_X + at_right(377), FR_Y + 82, OS_WHITE);
    if(have) drect(FR_X + 6, FR_Y + 76, FR_X + 6 + (at_right(370) * have) / S.n, FR_Y + 81, 0x001f);
    live_lines(96);
    os_text(FR_X + 4, FR_Y + at_bottom(192), OSF_MENU, OS_BLACK, "[AC] Stop");
}

static void timed(void)
{
    if(!box_read()) { popup_message("Not connected", "See TOOLS: Wiring", ask_behind); return; }
    double period = S.secs * 1e6 / S.n;
    if(period < box_min) { popup_message("Too fast for the box", "Use a longer time", ask_behind); return; }
    if(S.trig && S.ch[S.trig - 1].kind == CH_OFF) { popup_message("The trigger's channel", "is off", ask_behind); return; }
    if(!alloc_data(S.n)) { popup_message("Memory ERROR", NULL, ask_behind); return; }
    char q[96], r[EC_LINE], what[64];
    snprintf(q, sizeof q, "S %d %ld %d %d %d %d %ld %d", S.n, (long)(period + 0.5), wire_ch(0), wire_ch(1), wire_ch(2),
             S.trig - 1, (long)ec_pack((float)S.trig_level), S.trig_up);
    link_begin();
    if(!ask(q, r, sizeof r) || strcmp(r, "OK")) {
        link_end();
        popup_message("The box said no", NULL, ask_behind);
        return;
    }
    uint32_t heard = cg_ms();
    char state = S.trig ? 'W' : 'R';
    bool stop = false, lost = false;
    int32_t v[1 + EC_COLS];
    while(1) {
        snprintf(q, sizeof q, "G %d", have);
        link_send(q);
        for(int lines = 0; lines <= EC_BATCH + 1; lines++) {
            int n = link_recv(r, sizeof r, 100);
            if(!n) break;
            if(n < 0) continue;                 /* damaged: asked for again */
            heard = cg_ms();
            if(r[0] == 'D' && ec_nums(r + 1, v, 1 + EC_COLS) == 1 + EC_COLS && v[0] == have && have < S.n) {
                for(int c = 0; c < EC_COLS; c++) live[c] = unpack_value(v[1 + c]);
                add_sample(have * period / 1e6, live);
            }
            if(r[0] == 'N') {
                if(r[strlen(r) - 1] != ' ') state = r[strlen(r) - 1];
                break;
            }
        }
        if(have >= S.n) break;
        if(state == 'W') {                      /* (the values meanwhile) */
            if(read_now()) heard = cg_ms();
            char t[24];
            number_text(S.trig_level, t, sizeof t);
            snprintf(what, sizeof what, TR(S.trig_up ? "Waiting for CH%d to rise to %s" : "Waiting for CH%d to fall to %s"),
                     S.ch[S.trig - 1].num, t);
        }
        else snprintf(what, sizeof what, TR("Sample %d of %d"), have, S.n);
        capture_draw(what);
        dupdate();
        int k = key_wait_timeout(50);
        if(k == K_HOME) { go_home = true; stop = true; }
        if(k == K_BACK || k == K_AC) stop = true;
        if(!stop && cg_ms() - heard > 3000) lost = stop = true;
        if(stop) break;
    }
    if(stop) ask("X", r, sizeof r);
    link_end();
    if(lost) { box_on = false; popup_message("Connection lost", NULL, ask_behind); }
    if(go_home || !have) return;
    to_lists();
    results();
}

static void manual(void)
{
    if(!box_read()) { popup_message("Not connected", "See TOOLS: Wiring", ask_behind); return; }
    if(!alloc_data(EC_MAX)) { popup_message("Memory ERROR", NULL, ask_behind); return; }
    uint32_t start = 0;
    while(!go_home) {
        bool ok = box_read();
        os_clear();
        status();
        title(TR("Manual Capture"));
        char s[64];
        snprintf(s, sizeof s, TR("Samples taken: %d"), have);
        os_text_raw(FR_X + 4, FR_Y + 52, OSF_MENU, OS_BLACK, s);
        live_lines(96);
        os_text(FR_X + 4, FR_Y + at_bottom(192), OSF_MENU, OS_BLACK, "[EXE] Take one   [BACK] Done");
        dupdate();
        int k = key_wait_timeout(LIVE_MS);
        if(k == K_HOME) { go_home = true; return; }
        if(k == K_BACK || k == K_AC) break;
        if((k == K_EXE || k == K_OK) && ok && have < EC_MAX) {
            if(!have) start = cg_ms();
            add_sample((cg_ms() - start) / 1000.0, live);
        }
    }
    if(have) { to_lists(); results(); }
}

//--- the first page ---------------------------------------------------------------------------------------------

enum { R_START, R_CH1, R_CH2, R_CH3, R_SAMPLES, R_TIME, R_TRIG, R_LISTS, R_MANUAL, R_VIEW, R_ROWS };
static int m_sel, m_top;

static void main_draw(void)
{
    os_clear();
    status();
    title("E-CON5");
    for(int i = m_top, y = 48; i < R_ROWS && i < m_top + ROWS; i++, y += 24) {
        char l[64], r[64], t[24];
        r[0] = 0;
        switch(i) {
        case R_START: snprintf(l, sizeof l, "%s", TR("Start Capture")); break;
        case R_CH1: case R_CH2: case R_CH3: {
            int c = i - R_CH1;
            double v;
            snprintf(l, sizeof l, "CH%d %s", S.ch[c].num, channel_name(c));
            if(channel_value(c, live[c], &v)) {
                number_text(v, t, sizeof t);
                snprintf(r, sizeof r, "%s %s", t, sen[c].unit);
            }
            else if(box_on && isnan(live[c]) && S.ch[c].kind != CH_OFF) snprintf(r, sizeof r, "%s", TR("not on the box"));
            break;
        }
        case R_SAMPLES:
            snprintf(l, sizeof l, "%s", TR("Samples"));
            snprintf(r, sizeof r, "%d", S.n);
            break;
        case R_TIME:
            snprintf(l, sizeof l, "%s", TR("Time (s)"));
            number_text(S.secs, r, sizeof r);
            break;
        case R_TRIG:
            snprintf(l, sizeof l, "%s", TR("Trigger"));
            if(!S.trig) snprintf(r, sizeof r, "%s", TR("Off"));
            else {
                number_text(S.trig_level, t, sizeof t);
                snprintf(r, sizeof r, TR(S.trig_up ? "CH%d rises to %s" : "CH%d falls to %s"), S.ch[S.trig - 1].num, t);
            }
            break;
        case R_LISTS: {
            int n = 1;
            for(int c = 0; c < EC_COLS; c++) n += S.ch[c].kind != CH_OFF;
            snprintf(l, sizeof l, "%s", TR("Store in Lists"));
            snprintf(r, sizeof r, "%d~%d", S.list, S.list + n - 1);
            break;
        }
        case R_MANUAL: snprintf(l, sizeof l, "%s", TR("Manual Capture")); break;
        default: snprintf(l, sizeof l, "%s", TR("Graph and Table")); break;
        }
        row(y, l, r, i == m_sel, true);
    }
    scrollbar(R_ROWS, m_top);
}

static void channel_menu(int c)
{
    static char names[FILES_MAX][NAME_MAX_ + 1];
    int n = sensor_names(names);
    static char const *const lead[4] = { "Channel Number", "Off", "Voltage (V)", "New Sensor" };
    char head[12];
    snprintf(head, sizeof head, "CH%d", S.ch[c].num);
    int sel = S.ch[c].kind == CH_VOLT ? 2 : 1;
    for(int i = 0; i < n; i++) if(S.ch[c].kind == CH_FILE && !strcmp(names[i], S.ch[c].name)) sel = 4 + i;
    int r = pick_sensor(head, lead, 4, names, n, sel);
    if(r < 0) return;
    if(r == 0) {
        double v = S.ch[c].num;
        if(ask_number("Box channel [0~9999]", &v, 0, EC_CH_MAX, -1)) {
            S.ch[c].num = (uint16_t)v;
            if(S.ch[c].kind == CH_OFF) S.ch[c].kind = CH_VOLT;
        }
    }
    else if(r == 3) {
        if(!sensor_editor("", c)) return;
        S.ch[c].kind = CH_FILE;
        strcpy(S.ch[c].name, edit_name);
    }
    else if(r < 3) S.ch[c].kind = r == 2 ? CH_VOLT : CH_OFF;
    else { S.ch[c].kind = CH_FILE; strcpy(S.ch[c].name, names[r - 4]); }
    channel_load(c);
    if(box_on) box_read();
}

static void wiring_help(void)
{
    static char const *const lines[] = {
        "Measure the calculator's", "TX first: 3.3 V at most.",
        "2.5 mm plug:", "Sleeve: GND",
        "Ring: calculator sends,", "  1k to the box's RX",
        "Tip: calculator listens,", "  1k to the box's TX",
        "Pins: 0 to 3.3 V only",
    };
    char const *line(int i) { return TR(lines[i]); }
    popup_lines(line, sizeof lines / sizeof *lines, 0, main_draw);
}

static void tools(void)
{
    static popitem_t const it[] = { { "New Sensor", NULL, 0 }, { "Edit Sensor", NULL, 0 }, { "Delete Sensor", NULL, 0 },
                                    { "Zero Channel", NULL, 0 }, { "Wiring", NULL, 0 } };
    static char names[FILES_MAX][NAME_MAX_ + 1];
    int r = popup_list("Tools", it, 5, 0, main_draw);
    int c = m_sel >= R_CH1 && m_sel <= R_CH3 ? m_sel - R_CH1 : 0;
    if(r == 0) sensor_editor("", c);
    else if(r == 1 || r == 2) {
        int n = sensor_names(names);
        if(!n) { popup_message("No sensors yet", NULL, main_draw); return; }
        int f = pick_sensor(r == 1 ? "Edit Sensor" : "Delete Sensor", NULL, 0, names, n, 0);
        if(f < 0) return;
        if(r == 1) sensor_editor(names[f], c);
        else {
            if(!yes_no("Delete?")) return;
            char path[FILE_NAME_MAX + 1];
            file_of(names[f], path);
            econ_remove(path);
        }
        for(int i = 0; i < EC_COLS; i++) channel_load(i);
    }
    else if(r == 3) {
        double v;
        zero[c] = 0;
        if(channel_value(c, live[c], &v)) zero[c] = v;
        else popup_message("No value to zero", NULL, main_draw);
    }
    else if(r == 4) wiring_help();
}

static void open_row(int k)
{
    double v;
    int first = digit_of(k) >= 0 || k == K_DOT ? k : -1;
    if(m_sel == R_START) timed();
    else if(m_sel <= R_CH3) channel_menu(m_sel - R_CH1);
    else if(m_sel == R_SAMPLES) {
        v = S.n;
        if(ask_number("Samples [1~999]", &v, 1, EC_MAX, first)) S.n = (int)v;
    }
    else if(m_sel == R_TIME) {
        v = S.secs;
        if(ask_number("Time in seconds [0.001~3600]", &v, 0.001, 3600, first)) S.secs = v;
    }
    else if(m_sel == R_TRIG) {
        char names[2 * EC_COLS][24];
        popitem_t it[1 + 2 * EC_COLS] = { { "Off", NULL, 0 } };
        for(int i = 0; i < 2 * EC_COLS; i++) {
            snprintf(names[i], sizeof names[i], TR(i & 1 ? "CH%d falls" : "CH%d rises"), S.ch[i / 2].num);
            it[1 + i] = (popitem_t){ names[i], NULL, POP_RAW };
        }
        int r = popup_list("Trigger", it, 1 + 2 * EC_COLS, S.trig ? S.trig * 2 - S.trig_up : 0, main_draw);
        if(r == 0) S.trig = 0;
        else if(r > 0) {
            v = S.trig_level;
            if(!ask_number("Level (value read)", &v, -1e6, 1e6, -1)) return;
            S.trig = (r + 1) / 2;
            S.trig_up = r & 1;
            S.trig_level = v;
        }
    }
    else if(m_sel == R_LISTS) {
        v = S.list;
        if(ask_number("First list [1~23]", &v, 1, VARS_LISTS - EC_COLS, first)) S.list = (int)v;
    }
    else if(m_sel == R_MANUAL) manual();
    else results();
}

os_next_t econ_main(void)
{
    key_wait_release();
    if(!inited) { inited = true; unpack(); }
    else for(int c = 0; c < EC_COLS; c++) if(S.ch[c].kind == CH_FILE) { double z = zero[c]; channel_load(c); zero[c] = z; }
    vars_app_hook(pack);
    ask_behind = main_draw;
    go_home = false;
    m_sel = m_top = 0;
    uint32_t key_at = cg_ms(), read_at = 0;
    box_on = false;
    box_read();
    read_at = cg_ms();
    while(!go_home) {
        main_draw();
        dupdate();
        int k = cg_ms() - key_at < QUIET_MS ? key_wait_timeout(LIVE_MS) : key_wait();
        if(k < 0) {
            if(cg_ms() - read_at >= (box_on ? LIVE_MS : 3 * LIVE_MS)) { box_read(); read_at = cg_ms(); }
            continue;
        }
        key_at = cg_ms();
        if(k == K_HOME || k == K_BACK) break;
        list_keys(k, R_ROWS, &m_sel, &m_top);
        if(k == K_EXE || k == K_OK || ((digit_of(k) >= 0 || k == K_DOT) && m_sel >= R_SAMPLES && m_sel != R_TRIG && m_sel <= R_LISTS)) open_row(k);
        if(k == K_TOOLS) tools();
    }
    return GO_HOME;
}
