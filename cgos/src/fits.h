/* V210FIND: "What can I do with this?": what fits the line typed, or an answer, for the rows at the top of Calculate's TOOLS (calc.c) */
#ifndef CG_FITS_H
#define CG_FITS_H
#include "math2d.h"

enum { FIT_NONE, FIT_WORK, FIT_FACTOR, FIT_EXPAND, FIT_SOLVE0, FIT_SOLVE, FIT_TRIG, FIT_COMPSQ, FIT_DIFF, FIT_INTEG, FIT_STATP, FIT_PARTF,
       FIT_SIMPL, FIT_RFORM, FIT_BINOM, FIT_LOGS, FIT_RATION, FIT_SOLVEY, FIT_IMPL, FIT_CIRCLE, FIT_DRAW,
       FIT_PRIME, FIT_DECIMAL, FIT_EXACT, FIT_MIXED, FIT_STANDARD,
       FIT_DET, FIT_INV, FIT_TRANS, FIT_VMAG, FIT_NORM, FIT_UNITV, FIT_MEAN, FIT_SD, FIT_MEDIAN, FIT_SUM, FIT_MOD, FIT_ARG, FIT_CONJ, FIT_N };
#define FITS_MAX 5

/* What the rows work on: items a..b-1 of the line (the side of an equation that is the function: y = x² is x², x²-4 = 0 is x²-4);
   rel: where its =, < or > is, or -1 */
typedef struct {
    uint8_t fit[FITS_MAX], n;
    int16_t a, b, rel;
    double view[4];         /* a circle's or a line's xmin, xmax, ymin, ymax for its graph (all 0: none) */
    char letter;            /* the letter to work in: 'x', 'A' to 'Z', '@' theta, 0: none */
} fits_t;

/* Nothing is worked out but the numbers of a polynomial: no symbolic maths, no part opened */
void fits_find(expr_t const *e, fits_t *f);
bool fits_composite(double v);
char const *fits_name(int fit);
char const *fits_command(int fit);      /* the Catalog's name of what the row runs, or NULL */
#endif
