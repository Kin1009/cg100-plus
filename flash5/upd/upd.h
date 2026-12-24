/* EMULATOR-ONLY so far. CG100+'s self-updater for the "5 MB at the end of the chip" layout: what the updater,
   the launcher and CG100+ share. The updater never writes outside [REG_BASE, REG_END). */
#pragma once
#include <stdint.h>
#define REG_BASE 0x01B00000u        /* flash, from its start: 40 blocks of 128 KB, the last of the chip */
#define REG_END  0x02000000u
#define REC_SIZE 0x1000u            /* the record's page, then the .g3a */
#define APP_MAX  (REG_END - REG_BASE - REC_SIZE)
#define UPD_ROM  0xA0AC0000u        /* "CGUR", bytes, their sum, 0, then the updater (in the OS image) */
#define UPD_RAM  0x8C780000u
#define UPD_SP   0x8C7DF000u
#define STAGE    0x8C200000u        /* the whole update file, in RAM */
#define UPD_MAGIC  0x43475552u      /* "CGUR" */
#define FILE_MAGIC 0x43475532u      /* "CGU2" */
#define REC_MAGIC  0x43474231u      /* "CGB1" */
/* An update file (.CGU): this, then the .g3a. crc and hcrc: CRC-32 as zlib's; hcrc: of the header from model on */
struct upd_hdr {
    uint32_t magic, hcrc;
    char model[4], osver[12];       /* "875", "02.00.0000" */
    uint32_t base, size, len, crc;
    char ver[24];                   /* the version, as shown */
};
_Static_assert(sizeof(struct upd_hdr) == 64, "header");
/* the bar on the screen the updater fills while it works (panel pixels, 396 x 224) */
struct upd_bar { uint16_t x, y, w, h, colour; };
/* What CG100+ leaves for the launcher as it ends (uncached; the launcher's own data and the mpm.cfg note end below) */
#define UPD_NOTE  0xAC7FFE40u
struct upd_note { uint32_t magic, check; char name[52]; struct upd_bar bar; };
#define NOTE_MAGIC 0x43475550u      /* "CGUP" */
enum { UPD_OK, UPD_NOT_FILE = -1, UPD_HEADER = -2, UPD_MODEL = -3, UPD_OS = -4, UPD_REGION = -5, UPD_LENGTH = -6,
    UPD_SHORT = -7, UPD_DAMAGED = -8, UPD_NOT_CG = -9, UPD_EXAM = -10 };
