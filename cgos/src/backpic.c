/* BACKPIC: a picture of one's own behind every screen (Kin, 27 Dec: "faint pic on every screen"). Display Settings > Background lists the
   pictures in My files (.png, .bmp, .jpg). The one picked is decoded once, cut to the panel's 396 x 224 and written, in its own colours, to
   CG100P.BGP; from then on only that is read, at the start and after another theme was chosen, and theme_back (theme.c) fits it to the
   theme, as strong as Picture Level says. So a start costs one read, and the picture itself may be deleted from My files.
   Not in Light, which is Casio's own look (nothing is mapped there), and not with the + off. No memory, or a file that isn't whole: no
   picture, nothing else. */
#include "os.h"
#include "backpic.h"
#include "cudb.h"
#include "doc.h"
#include "explorer.h"
#include "settings.h"
#include "theme.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BP_FILE  "CG100P.BGP"
#define BP_MAGIC 0x43474250u            /* "CGBP" */
#define BP_BYTES (DWIDTH * DHEIGHT * 2)
#define BP_PART  16384
#define BP_LIST  60
#define PIC_ON   (set_v[SI_BACKPIC] & 1)

/* the file: this, then the picture. 64 bytes; the picture's name and size in My files, to know it again */
typedef struct { uint32_t magic, sum, size; char name[52]; } bphead_t;
_Static_assert(sizeof(bphead_t) == 64, "");

static uint16_t *shown;                 /* what theme.c has, or NULL */
static bphead_t head;                   /* the file's; magic 0: there is none */
static bool head_read;

static uint32_t sum_of(uint16_t const *px)
{
    uint32_t a = 1, b = 0;
    for(int i = 0; i < DWIDTH * DHEIGHT; i++) { a += px[i]; b += a; }
    return a ^ b << 7;
}

static void head_get(void)
{
    if(head_read) return;
    head_read = true;
    if(file_size(BP_FILE) != (int)sizeof head + BP_BYTES || file_read_part(BP_FILE, 0, &head, sizeof head) != sizeof head
        || head.magic != BP_MAGIC) head.magic = 0;
    head.name[sizeof head.name - 1] = 0;
}

static void back_none(void)
{
    theme_back(NULL, 0);
    free(shown);
    shown = NULL;
}

void back_load(void)
{
    if(PIC_ON && os_extras) head_get();
    if(!PIC_ON || !os_extras || !theme_cur || !head.magic) { if(shown) back_none(); return; }
    uint16_t *px = shown ? shown : malloc(BP_BYTES);
    if(!px) return;
    shown = px;
    bool ok = true;
    for(int at = 0; at < BP_BYTES && ok; at += BP_PART) {
        int n = BP_BYTES - at < BP_PART ? BP_BYTES - at : BP_PART;
        ok = file_read_part(BP_FILE, (int)sizeof head + at, (uint8_t *)px + at, n) == n;
    }
    if(ok && sum_of(px) == head.sum) theme_back(px, set_v[SI_BACKPIC] >> 1);
    else back_none();
}

char const *back_name(void)
{
    static char s[2 * FILE_NAME_MAX + 2];
    if(!PIC_ON) return "Off";
    head_get();
    if(!head.magic) return "Off";
    fx_shown(head.name, s, sizeof s);
    return s;
}

bool back_on(void) { head_get(); return PIC_ON && head.magic; }
static void pic_set(bool on) { set_v[SI_BACKPIC] = (uint8_t)((set_v[SI_BACKPIC] & ~1) | on); }       /* (the strength stays) */

/* the list's order; the setting's own is BACK_* */
static uint8_t const strengths[BACK_STRENGTHS] = { BACK_SOFT, BACK_MEDIUM, BACK_STRONG };
static char const *const strength_names[BACK_STRENGTHS] = { "Soft", "Medium", "Strong" };

static int strength_now(void)
{
    int i = 0;
    while(i < BACK_STRENGTHS - 1 && strengths[i] != set_v[SI_BACKPIC] >> 1) i++;
    return i;
}
char const *back_strength(void) { return strength_names[strength_now()]; }

void back_choose_strength(void (*behind)(void))
{
    char const *names[BACK_STRENGTHS];
    memcpy(names, strength_names, sizeof names);
    int const now = strength_now(), p = popup_choose_at("Picture Level:", names, BACK_STRENGTHS, now, behind);
    if(p < 0 || p == now) return;
    set_v[SI_BACKPIC] = (uint8_t)(strengths[p] << 1 | PIC_ON);
    calc_save_settings();
    back_load();
}

static void (*under)(void);

/* the picture f of My files made ready and written: 0, or a line that says why not is on show already */
static bool back_make(file_find_t const *f)
{
    char path[FX_PATH + 1];
    snprintf(path, sizeof path, "My files\\%s", f->name);
    /* as wide as the panel; a picture that is then too low, as high as it */
    cimg_t im = { 0 };
    int rc = df_picture(path, DWIDTH, 4096, &im);
    if(rc == CI_OK && im.h < DHEIGHT && im.fh > im.h) {
        free(im.px);
        im.px = NULL;
        rc = df_picture(path, 4096, DHEIGHT, &im);
    }
    uint16_t *px = rc == CI_OK ? malloc(BP_BYTES) : NULL;
    if(rc == CI_OK && !px) { free(im.px); rc = CI_MEMORY; }
    if(rc != CI_OK) {
        if(rc != CI_STOPPED)
            popup_message(rc == CI_MEMORY ? "Not enough memory" : rc == CI_DAMAGED ? "This picture is damaged" : "Can't open this picture", NULL, under);
        return false;
    }
    /* its middle, to fill the panel (a small one is made larger) */
    int sw = im.w, sh = im.h;
    if(sw * DHEIGHT > sh * DWIDTH) sw = sh * DWIDTH / DHEIGHT;
    else sh = sw * DHEIGHT / DWIDTH;
    if(sw < 1) sw = 1;
    if(sh < 1) sh = 1;
    int const ox = (im.w - sw) / 2, oy = (im.h - sh) / 2;
    for(int y = 0; y < DHEIGHT; y++) {
        uint16_t const *row = im.px + (oy + y * sh / DHEIGHT) * im.w + ox;
        for(int x = 0; x < DWIDTH; x++) px[DWIDTH * y + x] = row[x * sw / DWIDTH];
    }
    free(im.px);
    bphead_t h = { BP_MAGIC, sum_of(px), f->size, "" };
    snprintf(h.name, sizeof h.name, "%s", f->name);
    char s[2 * FILE_NAME_MAX + 2];
    fx_shown(f->name, s, sizeof s);
    /* (the power may go while it is written: then the sum is wrong, and there is no picture) */
    int const total = (int)sizeof h + BP_BYTES;
    file_delete(BP_FILE);
    int r = file_write_part(BP_FILE, 0, &h, sizeof h, total);
    for(int at = 0; at < BP_BYTES && r >= 0; at += BP_PART) {
        int n = BP_BYTES - at < BP_PART ? BP_BYTES - at : BP_PART;
        under();
        popup_progress(s, (int)(1000LL * at / BP_BYTES));
        dupdate();
        r = file_write_part(BP_FILE, (int)sizeof h + at, (uint8_t *)px + at, n, total);
    }
    free(px);
    head_read = false;
    if(r >= 0) return true;
    file_delete(BP_FILE);
    popup_message("Not enough storage", NULL, under);
    return false;
}

void back_choose(void (*behind)(void))
{
    under = behind;
    head_get();
    file_find_t *f = malloc(200 * sizeof *f);
    popitem_t *it = calloc(BP_LIST + 2, sizeof *it);
    char (*t)[2 * FILE_NAME_MAX + 2] = malloc((BP_LIST + 1) * sizeof *t);
    int found = f && it && t ? df_find("My files\\*", f, 200) : -1, k = 0, first = 1;
    bool const on = back_on();
    if(found < 0 && !(f && it && t)) {
        free(f); free(it); free(t);
        popup_message("Not enough memory", NULL, behind);
        return;
    }
    it[0] = (popitem_t){ "Off", NULL, on ? 0 : POP_CHECK };
    if(head.magic) {                    /* the one that is ready, there or not in My files */
        fx_shown(head.name, t[BP_LIST], sizeof *t);
        it[first++] = (popitem_t){ t[BP_LIST], NULL, POP_RAW | (on ? POP_CHECK : 0) };
    }
    for(int i = 0; i < found && k < BP_LIST; i++) {
        int raw;
        if(f[i].folder || f[i].cut || cudb_kind_of(f[i].name, true, &raw) < 0 || raw != RAW_PIC) continue;
        if(head.magic && !strcmp(f[i].name, head.name) && f[i].size == head.size) continue;
        fx_shown(f[i].name, t[k], sizeof *t);
        it[first + k] = (popitem_t){ t[k], NULL, POP_RAW };
        f[k++] = f[i];
    }
    if(!k && !head.magic) popup_message("No pictures in My files", "(.png, .jpg or .bmp).", behind);
    else {
        int r = popup_list("Background", it, first + k, on ? 1 : 0, behind);
        bool ok = r >= 0;
        if(r >= first) {
            back_none();                /* (its memory is wanted for the new one) */
            ok = back_make(&f[r - first]);
            head_get();
        }
        if(ok) pic_set(r > 0);
        if(r >= first && !head.magic) pic_set(false);    /* (the old one is gone too) */
        if(r >= 0) {
            calc_save_settings();
            back_load();
        }
        if(ok && r > 0 && !theme_cur) popup_message("Light has no background.", "Choose another Theme to see it.", behind);
    }
    free(f); free(it); free(t);
}
