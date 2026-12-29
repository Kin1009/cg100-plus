/* CG100+ (V110EDEXCEL): the exam boards (board.h) */
#include "board.h"
#include "os.h"
#include "settings.h"
#include "parts.h"
#include "subject.h"

#define OPENS ", a unit circle and the exact values. OK on a row with an arrow opens the screen that works it out. My Subjects in System > CG100+ changes the board."
#define GCSEH "GCSE Maths on HOME has the exam's question types. My Subjects in System > CG100+ changes the board."
board_t const boards[NBOARDS] = {
    [BOARD_AQA] = { "AQA", "Formulae", { 0 }, { SH_AQA_BOOK, SH_KNOW, SH_GCSE }, 5, { 0, 1, 2, 3, 4 }, false, false, false,
        "Formulae: AQA's formulae booklet, what you must learn by heart, the GCSE sheet" OPENS },
    /* (what must be known and the GCSE sheet have the same content in both boards' documents: one text) */
    [BOARD_EDEXCEL] = { "Edexcel", "Formulae: Edexcel", { "Edexcel: Booklet", "Edexcel: Must Know", "Edexcel: GCSE" },
        { SH_EDX_BOOK, SH_KNOW, SH_GCSE }, 7, { 0, 1, 2, 3, 4, 5, 6 }, true, false, true,
        "Formulae: Edexcel's formulae booklet and its statistical tables, what you must learn by heart, the GCSE sheet" OPENS, .sf3 = true, .other_data = true },
    /* the sheet is one text for both boards: AQA's insert (2027) and Pearson's Exam Aid (2026) print the same formulae.
       (its first page is the A-level booklet's place: not listed) */
    [BOARD_GCSE] = { "GCSE", "Formulae: GCSE", { "Formulae Sheet", "Must Know", "Formulae Sheet" },
        { SH_GCSE, SH_GCSE_KNOW, SH_GCSE }, 3, { 2, 1, 4 }, false, true, false,
        "Formulae: the sheet you get in the GCSE exam, what is not on it, and the exact values of sin, cos and tan. OK on a row with an arrow opens the screen that works it out. " GCSEH },
    /* (Pearson's own name for it) */
    [BOARD_GCSE_EDX] = { "GCSE", "Formulae: GCSE", { "Exam Aid", "Must Know", "Exam Aid" },
        { SH_GCSE, SH_GCSE_KNOW, SH_GCSE }, 3, { 2, 1, 4 }, false, true, false,
        "Formulae: the Exam Aid you get in the GCSE exam, what is not on it, and the exact values of sin, cos and tan. OK on a row with an arrow opens the screen that works it out. " GCSEH },
    /* The formulae are on pages 2 and 3 of every paper, and in 5d of the specification (version 3.1), which has the list to know too: the same
       formulae as AQA's. OCR A's papers ask for 3 significant figures. MEI's ask for "a degree of accuracy that is appropriate to the
       context", and its mark schemes take what agrees to 2 or more: 3 is always right there. MEI's standard deviation is the sample's */
    [BOARD_OCR] = { "OCR", "Formulae: OCR", { "OCR: Booklet" }, { SH_OCR_BOOK, SH_KNOW, SH_GCSE }, 5, { 0, 1, 2, 3, 4 }, false, false, false,
        "Formulae: the formulae on pages 2 and 3 of every OCR paper, what you must learn by heart, the GCSE sheet" OPENS, .sf3 = true, .other_data = true },
    [BOARD_MEI] = { "OCR MEI", "Formulae: OCR MEI", { "MEI: Booklet" }, { SH_MEI_BOOK, SH_KNOW, SH_GCSE }, 5, { 0, 1, 2, 3, 4 }, false, false, false,
        "Formulae: the formulae on pages 2 and 3 of every OCR MEI paper, what you must learn by heart, the GCSE sheet" OPENS, .sf3 = true, .other_data = true, .sample_sd = true },
};

/* the row of an A-level subject's board (All boards: AQA's) */
static board_t const *a_level_row(int subject)
{
    int b = subject_board(subject);
    return &boards[b == BD_EDEXCEL ? BOARD_EDEXCEL : b == BD_OCR ? BOARD_OCR : b == BD_MEI ? BOARD_MEI : BOARD_AQA];
}
/* The maths somebody takes, by its highest level: with A-level Maths (or Further Maths) taken too, GCSE Maths is its own icon and forms, and
   the calculator is an A-level student's */
board_t const *maths_board(void)
{
    if(!os_extras) return &boards[BOARD_AQA];
    if(subject_taken(SJ_MATHS)) return a_level_row(SJ_MATHS);
    if(subject_taken(SJ_FURTHER)) return a_level_row(SJ_FURTHER);
    if(subject_on(SJ_GCSE)) return &boards[subject_board(SJ_GCSE) == BD_EDEXCEL ? BOARD_GCSE_EDX : BOARD_GCSE];
    return &boards[BOARD_AQA];
}
board_t const *further_board(void)
{
    return subject_taken(SJ_FURTHER) && subject_board(SJ_FURTHER) != BD_ALL ? a_level_row(SJ_FURTHER) : maths_board();
}
board_t const *board(void) { return subject_in_use() == SJ_FURTHER ? further_board() : maths_board(); }
bool board_gcse(void) { return maths_board()->gcse; }
bool board_fixes(void) { return board()->edx || board_gcse(); }
