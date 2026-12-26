/* Screen Receiver (Receive): the messages (recvproto.h) */
#include "recvproto.h"
#include <string.h>

enum { P_PIXELS, P_SAME, P_KEEP, P_NOTHING };

void recv_begin(recv_t *r, uint16_t *pic)
{
    memset(r, 0, sizeof *r);
    r->pic = pic;
}

static void touch(recv_t *r, int at, int n)
{
    for(int b = at / (4 * RECV_W); b <= (at + n - 1) / (4 * RECV_W); b++) r->band[b] = true;
}

/* Pixels are the picture's own bytes on both sides: copied, never read as numbers */
__attribute__((optimize("O2")))
void recv_feed(recv_t *r, uint8_t const *p, int bytes)
{
    uint8_t const *end = p + (bytes & ~1);
    if(bytes & 1) r->bad = true;
    while(p < end && !r->bad) {
        if(!r->left) {
            int w = p[0] << 8 | p[1];
            p += 2;
            r->what = w >> 14;
            if(r->what == P_NOTHING) continue;
            r->left = (w & 0x3fff) + 1;
            if(r->left > RECV_PIXELS - r->at) { r->bad = true; return; }
            if(r->what == P_KEEP) { r->at += r->left; r->left = 0; }
            continue;
        }
        int n = r->left;
        uint16_t *d = r->pic + r->at;
        if(r->what == P_SAME) {
            uint16_t c;
            memcpy(&c, p, 2);
            p += 2;
            for(int i = 0; i < n; i++) d[i] = c;
        }
        else {
            if(n > (end - p) / 2) n = (int)(end - p) / 2;
            memcpy(d, p, 2 * n);
            p += 2 * n;
        }
        touch(r, r->at, n);
        r->at += n;
        r->left -= n;
    }
}

bool recv_end(recv_t *r) { return !r->bad && !r->left; }

bool recv_bands(recv_t *r, int *y, int *rows)
{
    int b = 0;
    while(b < RECV_BANDS && !r->band[b]) b++;
    if(b == RECV_BANDS) return false;
    *y = 4 * b;
    while(b < RECV_BANDS && r->band[b]) r->band[b++] = false;
    *rows = 4 * b - *y;
    return true;
}

//--- Messages --------------------------------------------------------------------------

static bool need_whole = true;

void recv_again(void) { need_whole = true; }
void recv_hello(void)
{
    static uint8_t const info[8] = { RECV_W & 255, RECV_W >> 8, RECV_H & 255, RECV_H >> 8, 0, 0, RECV_INFO, 0 };
    need_whole = true;
    recv_send("info", info, sizeof info);
}

static void put32(uint8_t *p, uint32_t v)
{
    for(int i = 0; i < 4; i++) p[i] = (uint8_t)(v >> (24 - 8 * i));
}

/* Read and dropped */
static int drop(uint32_t size, uint8_t *buf)
{
    while(size) {
        uint32_t n = size < RECV_CHUNK ? size : RECV_CHUNK;
        if(recv_read(buf, n) < 0) return -1;
        recv_tick();
        size -= n;
    }
    return 0;
}

static int area(uint32_t size, uint16_t *pic, uint8_t *buf)
{
    uint32_t t0 = recv_us(), reading = 0;
    uint8_t head[4], out[12];
    if(size < sizeof head) return drop(size, buf) < 0 ? RECV_LOST : RECV_PICTURE;
    if(recv_read(head, sizeof head) < 0) return RECV_LOST;
    size -= sizeof head;
    bool whole = head[3] & RECV_WHOLE, fine = pic && (whole || !need_whole);
    recv_t r;
    recv_begin(&r, pic);
    if(fine) recv_shown();
    while(size) {
        uint32_t n = size < RECV_CHUNK ? size : RECV_CHUNK, t = recv_us();
        if(recv_read(buf, n) < 0) { need_whole = true; return RECV_LOST; }
        reading += recv_us() - t;
        if(fine) recv_feed(&r, buf, (int)n);
        recv_tick();
        size -= n;
    }
    if(fine) {
        fine = recv_end(&r) && (!whole || r.at == RECV_PIXELS);
        need_whole = !fine;
        int y, rows;
        if(fine) while(recv_bands(&r, &y, &rows)) recv_show(pic, y, rows);
    }
    memcpy(out, head, 2);
    out[2] = 0;
    out[3] = fine ? RECV_FINE : RECV_AGAIN;
    put32(out + 4, reading);
    put32(out + 8, recv_us() - t0 - reading);
    recv_send("ready", out, sizeof out);
    return RECV_PICTURE;
}

static int frame(uint32_t size, uint16_t *pic, uint8_t *buf)
{
    if(size != 2 * RECV_PIXELS || !pic) return drop(size, buf) < 0 ? RECV_LOST : RECV_PICTURE;
    recv_shown();
    for(uint32_t at = 0; at < size; at += RECV_CHUNK) {
        uint32_t n = size - at < RECV_CHUNK ? size - at : RECV_CHUNK;
        if(recv_read((uint8_t *)pic + at, n) < 0) { need_whole = true; return RECV_LOST; }
        recv_tick();
    }
    need_whole = false;
    recv_show(pic, 0, RECV_H);
    return RECV_PICTURE;
}

static int speed(uint32_t size, uint8_t *buf)
{
    uint32_t t = recv_us();
    uint8_t out[8];
    if(drop(size, buf) < 0) return RECV_LOST;
    put32(out, size);
    put32(out + 4, recv_us() - t);
    recv_send("speedr", out, sizeof out);
    return RECV_SPEED;
}

int recv_message(char const *app, char const *type, uint32_t size, uint16_t *pic, uint8_t *buf)
{
    if(strncmp(app, "cg", 16) && strncmp(app, "scrn", 16)) return RECV_NOT_OURS;
#define IS(t) !strncmp(type, t, 16)
    if(IS("area")) return area(size, pic, buf);
    if(IS("frame")) return frame(size, pic, buf);
    if(IS("speed")) return speed(size, buf);
    int what = IS("srecv") || IS("hello") ? RECV_HELLO : IS("srecv_stop") || IS("bye") || IS("end") ? RECV_BYE : RECV_NOT_OURS;
#undef IS
    if(what != RECV_NOT_OURS && drop(size, buf) < 0) return RECV_LOST;
    return what;
}
