/* CGOS: Screen Receiver (PC -> calc screen streaming over USB fxlink).
 *
 * Protocol (fxlink app "cg", also accepts legacy "scrn"):
 *   PC -> calc  srecv/hello (size 0): handshake
 *   calc -> PC  info (8 bytes LE fields): u16 width,u16 height,u16 fmt(0=RGB565 native BE),u16 flags
 *               and/or fxlink text "srecv ok" for cg/srecv
 *   PC -> calc  frame (size DWIDTH*DHEIGHT*2): raw RGB565 BE (native VRAM) full frame
 *   PC -> calc  srecv_stop/bye/end: end session
 *
 * EXIT/AC exits. USB link is managed by the cable manager (remote.c/cable.c). */
#include "os.h"
#include "osfont.h"
#include "theme.h"
#include "screenrecv.h"
#include "cg.h"
#include "cable.h"

#include <gint/display.h>
#include <gint/usb.h>
#include <gint/usb-ff-bulk.h>
#include <gint/defs/timeout.h>
#include <gint/clock.h>

#include <string.h>
#include <stdint.h>
#include <stdbool.h>

extern bopti_image_t img_sys_status;

/* cable.c / sys.c: keep the USB link manager ticking while we own the loop */
void cg_remote_idle(void);

static bool raw_key_down(int code)
{
    volatile uint16_t *sc = (volatile uint16_t *)0xa44b0000;
    int row = code >> 4, col = 7 - (code & 15);
    if(row < 0 || row > 11 || col < 0 || col > 7) return false;
    uint16_t w = sc[row / 2];
    uint8_t r = (row & 1) ? (uint8_t)(w >> 8) : (uint8_t)(w & 0xff);
    return ((r >> col) & 1) != 0;
}

static bool exit_down(void)
{
    return raw_key_down(K_BACK) || raw_key_down(K_AC);
}

/* resync normal key state before returning to Link's key loop */
static void release_keys(void)
{
    key_wait_release();
}

static void wait_release_all(void)
{
    for(;;) {
        bool any = false;
        volatile uint16_t *sc = (volatile uint16_t *)0xa44b0000;
        for(int i = 0; i < 6; i++) if(sc[i]) { any = true; break; }
        if(!any) break;
        sleep_us(10000);
    }
}

static void draw_wait(bool linked)
{
    os_clear();
    os_status(&img_sys_status);
    os_text(FR_X, FR_Y + 24, OSF_MATH, 0x001f, "Link");
    os_text(FR_X + 18, FR_Y + 72, OSF_MENU, OS_BLACK, "Screen Receiver");
    os_text(FR_X + 18, FR_Y + 100, OSF_MENU, 0x8410,
        linked ? "Waiting for PC..." : "Waiting for USB...");
    os_text(FR_X + 18, FR_Y + 128, OSF_MENU, 0x8410, "EXIT: cancel");
    os_text(FR_X + 18, FR_Y + 156, OSF_MENU, 0x8410, "USB: PC screen -> calc");
    dupdate();
}

static void draw_lost(void)
{
    os_clear();
    os_status(&img_sys_status);
    os_text(FR_X, FR_Y + 24, OSF_MATH, 0x001f, "Link");
    os_text(FR_X + 18, FR_Y + 72, OSF_MENU, OS_BLACK, "Screen Receiver");
    os_text(FR_X + 18, FR_Y + 100, OSF_MENU, 0x8410, "USB disconnected.");
    os_text(FR_X + 18, FR_Y + 128, OSF_MENU, 0x8410, "Waiting for USB...");
    os_text(FR_X + 18, FR_Y + 156, OSF_MENU, 0x8410, "EXIT: cancel");
    dupdate();
}

static int read_payload(void *dst, uint32_t size)
{
    uint8_t *p = (uint8_t *)dst;
    uint32_t got = 0;
    while(got < size) {
        timeout_t tm = timeout_make_ms(2000);
        int n = usb_read_sync_timeout(usb_ff_bulk_input(), p + got, size - got, false, &tm);
        if(n <= 0) return -1;
        got += (uint32_t)n;
        /* allow exit between chunks? no: would leave partial payload unread and desync */
    }
    return 0;
}

static int drain_payload(uint32_t size)
{
    uint8_t buf[512];
    uint32_t left = size;
    while(left > 0) {
        uint32_t chunk = left < sizeof buf ? left : sizeof buf;
        if(read_payload(buf, chunk) < 0) return -1;
        left -= chunk;
    }
    return 0;
}

static void send_text(char const *app, char const *type, char const *text)
{
    int n = (int)strlen(text);
    usb_fxlink_header_t h;
    usb_fxlink_fill_header(&h, app, type, n);
    timeout_t tm = timeout_make_ms(2000);
    if(usb_write_sync_timeout(usb_ff_bulk_output(), &h, sizeof h, false, &tm) != 0) return;
    if(n > 0) {
        tm = timeout_make_ms(2000);
        if(usb_write_sync_timeout(usb_ff_bulk_output(), text, n, false, &tm) != 0) return;
    }
    tm = timeout_make_ms(2000);
    usb_commit_sync_timeout(usb_ff_bulk_output(), &tm);
}

static void send_info(char const *app)
{
    struct __attribute__((packed)) {
        uint16_t width;
        uint16_t height;
        uint16_t fmt;
        uint16_t flags;
    } info;
    info.width = (uint16_t)DWIDTH;
    info.height = (uint16_t)DHEIGHT;
    info.fmt = 0;   /* RGB565 native (big-endian on wire, same as VRAM) */
    info.flags = 0;

    usb_fxlink_header_t h;
    usb_fxlink_fill_header(&h, app, "info", (int)sizeof info);

    timeout_t tm = timeout_make_ms(2000);
    if(usb_write_sync_timeout(usb_ff_bulk_output(), &h, sizeof h, false, &tm) != 0) return;
    tm = timeout_make_ms(2000);
    if(usb_write_sync_timeout(usb_ff_bulk_output(), &info, sizeof info, false, &tm) != 0) return;
    tm = timeout_make_ms(2000);
    usb_commit_sync_timeout(usb_ff_bulk_output(), &tm);
}

static int handle_frame(uint32_t size)
{
    uint32_t expect = (uint32_t)DWIDTH * (uint32_t)DHEIGHT * 2u;
    if(size == expect) {
        if(read_payload(gint_vram, size) < 0) return -1;
        dupdate();
        return 0;
    }
    /* unexpected size: drain to keep stream in sync */
    if(drain_payload(size) < 0) return -1;
    return 0;
}

void screen_receiver_run(void (*behind)(void))
{
    (void)behind;

    /* ensure link manager is active; do not take over cable ownership */
    cg_remote_start();
    cg_usb_look_now();

    wait_release_all();
    bool was_linked = false;
    bool shown_wait = false;
    draw_wait(false);

    for(;;) {
        cg_remote_idle();

        if(exit_down()) break;

        bool linked = cg_remote_open();
        if(!linked) {
            if(was_linked) {
                draw_lost();
                shown_wait = false;
            } else if(!shown_wait) {
                draw_wait(false);
                shown_wait = true;
            }
            was_linked = false;
            sleep_us(20000);
            continue;
        }

        if(!was_linked) {
            draw_wait(true);
            shown_wait = true;
        }
        was_linked = true;

        usb_fxlink_header_t h;
        bool got = false;
        while(usb_fxlink_handle_messages(&h)) {
            got = true;
            cg_cable_heard();

            bool cg = !strncmp(h.application, "cg", 16);
            bool scrn = !strncmp(h.application, "scrn", 16);
            bool hello = (cg && !strncmp(h.type, "srecv", 16)) || (scrn && !strncmp(h.type, "hello", 16)) || (cg && !strncmp(h.type, "hello", 16));
            bool frame = (cg || scrn) && !strncmp(h.type, "frame", 16);
            bool bye = ((cg || scrn) && (!strncmp(h.type, "bye", 16) || !strncmp(h.type, "end", 16))) || (cg && !strncmp(h.type, "srecv_stop", 16));

            if(hello) {
                if(h.size > 0) usb_fxlink_drop_transaction();
                send_info(scrn ? "scrn" : "cg");
                continue;
            }
            if(frame) {
                if(handle_frame(h.size) < 0) {
                    /* read error/disconnect: let cable manager recover */
                    cg_cable_lost();
                    was_linked = false;
                    shown_wait = false;
                    draw_lost();
                }
                continue;
            }
            if(bye) {
                if(h.size > 0) usb_fxlink_drop_transaction();
                release_keys();
                return;
            }

            /* not ours (or unknown type): drop payload */
            if(h.size > 0) usb_fxlink_drop_transaction();
        }

        if(!got) sleep_us(4000);
    }

    release_keys();
}
