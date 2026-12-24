/* CG100+'s own update. CG100+ is not a file on this layout: it is in the last 5 MB of the flash, and only the updater
   in the OS image can write there. Here: choose the .CGU file, check all of it, ask, then leave CG100+ with a note for
   the launcher, which reads the file into RAM and starts the updater. The bar drawn here is filled by the updater. */
#include "cgupdate.h"
#include "settings.h"
#include "theme.h"
#include "sys_assets.h"
#include "batt.h"
#include "exam.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../flash5/upd/upd.h"
#ifndef CG_VERSION
#define CG_VERSION "1.1.0"
#endif
bool cgu_go;
static struct upd_note note;

#ifdef M2_HOST
#define BE(x) __builtin_bswap32(x)      /* (the file is big-endian, as the calculator) */
bool cgu_here(void) { return getenv("SIM_CGU") != NULL; }
static int battery(void) { char const *b = getenv("SIM_CGUBATT"); return b ? atoi(b) : 3; }
static bool exam_on(void) { return getenv("SIM_INEXAM") != NULL; }
static bool for_us(struct upd_hdr const *h) { return !memcmp(h->model, "875", 4) && !memcmp(h->osver, "02.00.0000", 11); }
#else
#define BE(x) (x)
bool cgu_here(void) { return *(uint32_t const *)UPD_ROM == UPD_MAGIC; }      /* the updater is in the OS image */
static int battery(void) { return batt_level; }
static bool exam_on(void) { return exam_log_on((uint8_t const *)EXAM_LOG); }
/* TODO(flash5): verify model/os on real hardware once 876/02.20 layout is studied. */
static bool for_us(struct upd_hdr const *h) { return !memcmp(h->model, "875", 4) && !memcmp(h->osver, "02.00.0000", 11); }
#endif

#define FILES 48
static file_entry_t *files;
static int nfiles, sel, top;
#define VIEW 6
static char ver[24];

static uint32_t crc_more(uint32_t c, void const *p, size_t n)     /* as zlib's crc32: the one the .CGU carries */
{
    c = ~c;
    for(size_t i = 0; i < n; i++) {
        c ^= ((uint8_t const *)p)[i];
        for(int b = 0; b < 8; b++) c = (c >> 1) ^ (0xEDB88320u & -(c & 1));
    }
    return ~c;
}

static void draw_list(void)
{
    os_clear();
    os_text(FR_X + 8, FR_Y + 6, OSF_MATH, 0x001F, "CG100+ Update");
    if(!nfiles) {
        os_text(FR_X + 18, FR_Y + 70, OSF_MENU, OS_BLACK, "Put a .CGU file in");
        os_text(FR_X + 18, FR_Y + 92, OSF_MENU, OS_BLACK, "@MainMem/CG100P");
        os_text(FR_X + 18, FR_Y + 130, OSF_SMALL, 0x7BEF, "from github.com/PointOfPressure/cg100-plus");
        os_text(FR_X + 18, FR_Y + 148, OSF_SMALL, 0x7BEF, "Releases page.");
        return;
    }
    for(int i = top; i < nfiles && i < top + VIEW; i++) {
        int y = FR_Y + 34 + 26 * (i - top);
        bool on = i == sel;
        if(on) drect(FR_X + 10, y - 2, FR_X + FR_W - 10, y + 20, 0x001F);
        os_text(FR_X + 16, y, OSF_MENU, on ? OS_WHITE : OS_BLACK, files[i].name);
        char sz[16]; snprintf(sz, sizeof sz, "%u KB", (unsigned)((files[i].size + 1023) / 1024));
        int sw = os_text_width(OSF_SMALL, sz);
        os_text(FR_X + FR_W - 16 - sw, y + 4, OSF_SMALL, on ? OS_WHITE : 0x7BEF, sz);
    }
    if(top > 0) os_text(FR_X + FR_W - 14, FR_Y + 34, OSF_MENU, 0x7BEF, "^");
    if(top + VIEW < nfiles) os_text(FR_X + FR_W - 14, FR_Y + 34 + 26 * (VIEW - 1), OSF_MENU, 0x7BEF, "v");
    os_text(FR_X + 18, FR_Y + 192, OSF_SMALL, 0x7BEF, "Your files and settings stay.");
}

static char const *check(char const *name, uint32_t sz)
{
    char const *damaged = "The update file is damaged";
    if(sz < (uint32_t)sizeof(struct upd_hdr) + 128) return damaged;
    struct upd_hdr h;
    if(file_read_part(name, 0, &h, sizeof h) != (int)sizeof h) return "Cannot open the file";
    if(BE(h.magic) != FILE_MAGIC) return "Not an update file";
    uint32_t hc = crc_more(0, h.model, sizeof h - 8);
    if(~hc != BE(h.hcrc)) return damaged;
    if(!for_us(&h)) return "Not for this calculator";
    if(BE(h.base) != REG_BASE || BE(h.size) != REG_END - REG_BASE || BE(h.len) > APP_MAX) return damaged;
    if((uint32_t)sizeof h + BE(h.len) > sz) return "The file is not complete";
    uint8_t *b = malloc(4096);
    if(!b) return "No memory";
    uint32_t c = 0, len = BE(h.len);
    bool cg = false, ok = true;
    for(uint32_t at = 0; at < len; ) {
        uint32_t k = len - at < 4096 ? len - at : 4096;
        if(file_read_part(name, (int)(sizeof h + at), b, (int)k) != (int)k) { ok = false; break; }
        if(!at) cg = !memcmp(b + 0x40, "CG100+", 6);
        c = crc_more(c, b, k);
        at += k;
    }
    free(b);
    if(!ok || ~c != BE(h.crc)) return damaged;
    if(!cg) return "Not an update file";
    memcpy(ver, h.ver, sizeof ver);
    ver[sizeof ver - 1] = 0;
    return NULL;
}

static char const *chosen;
static void draw_new(void)
{
    os_clear();
    os_text(FR_X + 8, FR_Y + 6, OSF_MATH, 0x001F, "CG100+ Update");
    os_text(FR_X + 18, FR_Y + 46, OSF_MENU, OS_BLACK, "Installed");
    os_text(FR_X + 150, FR_Y + 46, OSF_MENU, 0x7BEF, CG_VERSION);
    os_text(FR_X + 18, FR_Y + 72, OSF_MENU, OS_BLACK, "New");
    os_text(FR_X + 150, FR_Y + 72, OSF_MENU, 0x7BEF, ver);
    os_text(FR_X + 18, FR_Y + 98, OSF_MENU, OS_BLACK, "File");
    os_text(FR_X + 150, FR_Y + 98, OSF_MENU, 0x7BEF, chosen);
    os_text(FR_X + 18, FR_Y + 140, OSF_MATH, OS_BLACK, "Press OK to install");
    os_text(FR_X + 18, FR_Y + 172, OSF_SMALL, 0x7BEF, "Your files and settings stay.");
}

/* the last screen of CG100+: it stays on the display while the updater works */
enum { BAR_X = 18, BAR_Y = 110, BAR_W = 348, BAR_H = 14 };
static void draw_working(void)
{
    os_clear();
    os_text(FR_X + 8, FR_Y + 6, OSF_MATH, 0x001F, "CG100+ Update");
    char s[48];
    snprintf(s, sizeof s, "Installing %s", ver);
    os_text(FR_X + 18, FR_Y + 72, OSF_MENU, OS_BLACK, s);
    drect(FR_X + BAR_X, FR_Y + BAR_Y, FR_X + BAR_X + BAR_W - 1, FR_Y + BAR_Y + BAR_H - 1, OS_BLACK);
    drect(FR_X + BAR_X + 1, FR_Y + BAR_Y + 1, FR_X + BAR_X + BAR_W - 2, FR_Y + BAR_Y + BAR_H - 2, OS_WHITE);
    os_text(FR_X + 18, FR_Y + 144, OSF_MATH, OS_BLACK, "Do not turn off");
    os_text(FR_X + 18, FR_Y + 174, OSF_MENU, OS_BLACK, "Leave the batteries in. CASIO's HOME");
    os_text(FR_X + 18, FR_Y + 194, OSF_MENU, OS_BLACK, "comes back by itself.");
}

os_next_t cgu_page(void)
{
    sel = top = nfiles = 0;
    files = malloc(FILES * sizeof *files);
    if(files) {
        nfiles = file_list("*.cgu", files, FILES);
        if(nfiles < 0) nfiles = 0;
    }

    os_next_t out = GO_QUIT;
    while(1) {
        draw_list();
        dupdate();
        int k = key_wait();
        if(k == K_HOME) { out = GO_HOME; break; }
        if(k == K_BACK || k == K_LEFT) break;
        if(!nfiles) continue;
        if(k == K_UP) sel = (sel + nfiles - 1) % nfiles;
        if(k == K_DOWN) sel = (sel + 1) % nfiles;
        if(sel < top) top = sel;
        if(sel >= top + VIEW) top = sel - VIEW + 1;
        if(k != K_OK && k != K_EXE && k != K_RIGHT) continue;
        /* (the launcher opens nothing in Exam Mode, so this is a second lock) */
        if(exam_on()) { popup_message("Exam Mode is on", "No update now", draw_list); continue; }
        chosen = files[sel].name;
        char const *bad = strlen(chosen) >= sizeof note.name ? "The name is too long" : check(chosen, files[sel].size);
        if(bad) { popup_message(bad, NULL, draw_list); continue; }
        do {
            draw_new();
            dupdate();
            k = key_wait();
        } while(k != K_OK && k != K_EXE && k != K_RIGHT && k != K_BACK && k != K_LEFT && k != K_HOME);
        if(k == K_HOME) { out = GO_HOME; break; }
        if(k == K_BACK || k == K_LEFT) continue;
        static char const *const yn[2] = { "OK", "Cancel" };
        char ask[48];
        snprintf(ask, sizeof ask, "Update CG100+?\n%s", ver);
        if(popup_ask(ask, yn, 2, draw_new) != 0) continue;
        int b = battery();
        if(b != 2 && b != 3) {      /* 1: low; 0: not known (cable/link or not read) */
            popup_message(b ? "The batteries are low" : "Unplug the USB cable", b ? "Put new ones in first" : "and try again", draw_new);
            continue;
        }
        draw_working();
        dupdate();
        note = (struct upd_note){ .magic = NOTE_MAGIC, .check = ~NOTE_MAGIC, .bar = { FR_X + BAR_X + 2, FR_Y + BAR_Y + 2,
            BAR_W - 4, BAR_H - 4, theme_map(0x001f, 0) } };
        strcpy(note.name, chosen);
        cgu_go = true;
#ifdef M2_HOST
        key_wait();             /* (the simulator has no updater: the screen stays for a picture) */
#endif
        out = GO_HOME;
        break;
    }
    free(files);
    files = NULL;
    return out;
}

void cgu_leave(void)
{
#ifndef M2_HOST
    if(!cgu_go) return;
    for(unsigned i = 0; i < sizeof note / 4; i++)
        ((uint32_t volatile *)UPD_NOTE)[i] = ((uint32_t const *)&note)[i];
#endif
}
