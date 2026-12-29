/* V210CHECK: does line 2 follow from line 1? Two typed lines: expressions, equations, inequalities, answers (x=2,x=-3), or a derivative or an
   integral as the step. Three verdicts only. "Doesn't follow" is only said with a number that shows it, "follows" only when nothing is left open,
   and everything else is "can't tell" (chk.c says how). Part of A-level Maths' file, a pack of its own ("check"). */
#pragma once
#include <stdbool.h>
#include <stdint.h>
struct expr;

enum { CK_FOLLOWS, CK_NOT, CK_CANT };
enum { CK_STEP, CK_DERIV, CK_INTEG };                       /* line 2 is: worked out from line 1, its derivative, its integral */
enum { SLIP_NONE, SLIP_LOST, SLIP_PM, SLIP_NOC, SLIP_SIGN, SLIP_FLIP, SLIP_ADDED, SLIP_ROUND };      /* the slip that has a name */
#define CK_ROWS 5
typedef struct {
    uint8_t verdict, slip, n;
    char t[CK_ROWS][112];               /* why, in Casio's characters: a row or two of the screen each */
} chk_t;

char const *chk_head(chk_t const *r);   /* "Follows", "Doesn't follow", "Can't tell" */
/* lines as m2_to_ascii writes them (chk_text). lo, hi: the question's range for the letter, or NULL. The angle unit is ev_angle */
void chk_lines(char const *l1, char const *l2, int step, char const *lo, char const *hi, chk_t *r);
/* the same for typed ones */
void chk_exprs(struct expr const *l1, struct expr const *l2, int step, struct expr const *lo, struct expr const *hi, chk_t *r);
