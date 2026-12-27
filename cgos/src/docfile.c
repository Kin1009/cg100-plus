/* V210DOC: a document's file calls (doc.c). They are the core's: from flash Casio's calls can't see what is in a part (tests/latetest.py), so
   the names are copied here; what is read and written is on the heap. */
#include "os.h"
#include "cudb_img.h"
#include "explorer.h"
#include "doc.h"
#include <stdio.h>

#define NAME(to, from) char to[FX_PATH + 4]; snprintf(to, sizeof to, "%s", from)

int df_size(char const *path) { NAME(p, path); return file_size(p); }
int df_read(char const *path, char *b, int n) { NAME(p, path); return file_read(p, b, n); }
int df_save(char const *path, char const *b, int n) { NAME(p, path); return fx_save(p, b, n); }
int df_find(char const *pattern, file_find_t *f, int max) { NAME(p, pattern); return file_find_all(p, f, max); }
void df_mkdir(char const *path) { NAME(p, path); file_mkdir(p); }

static int pic_read(void *ctx, uint32_t at, uint8_t *buf, int n) { return file_read_part(ctx, (int)at, buf, n); }
static bool pic_tick(void *ctx) { (void)ctx; return work_stop(); }
/* the picture at path, fitted into w x h; CI_OK or why not */
int df_picture(char const *path, int w, int h, cimg_t *img)
{
    NAME(p, path);
    int size = file_size(p);
    char why[48];
    if(size <= 0) return -1;
    cimg_src_t src = { pic_read, pic_tick, p, (uint32_t)size };
    work_begin();
    int rc = cimg_decode(&src, w, h, img, why, sizeof why);
    work_end();
    return rc;
}

/* TRIAL (background picture): the file as the background; the picture first fitted to the screen's width, then, if that
   leaves it too low, to its height */
bool theme_bgpic(uint16_t const *px, int w, int h, int tint);
bool df_background(char const *path, int tint)
{
    cimg_t im = { 0 };
    int rc = df_picture(path, 396, 4096, &im);
    if(rc == CI_OK && im.h < 224 && im.fh > im.h) { free(im.px); im.px = NULL; rc = df_picture(path, 4096, 224, &im); }
    if(rc != CI_OK) return false;
    bool ok = theme_bgpic(im.px, im.w, im.h, tint);
    free(im.px);
    return ok;
}
