/* CG100+: calculations with units, in Calculate: 5[km/h]x20[min].

   How it is put together (docs/reports/REPORT-v210units.md has the ways that were compared):
   - A unit is typed as Casio types it: one item, drawn upright in square brackets (Catalog > Unit Conversions). A letter is never one.
   - A quantity is a value_t of kind EVK_QTY: its number is the value in SI units (exact while it can be), what it is of stands in the
     place of the imaginary part. The evaluator sends every kind but plain numbers to matrix.c, which hands these on: a sum
     without units meets none of this.
   - unit.c is in the core: the units' names (they are drawn with every frame) and the units of Ans and the letters. All the rest is units.c, a
     part of its own (CGUNITS.CGP), opened by the first line with a unit in it.
   - Ans and a letter hold a plain number, as every other app reads them; what unit it was in is kept beside them.
   - With the + off a unit does what it does on the OS: a number, a unit, the arrow, a unit; the answer is a plain number. */
#ifndef UNIT_H
#define UNIT_H
#include "eval.h"
#include "os.h"

/* A unit's item in a line: 0xD800 + its number in unit_table.h, or with a prefix 0xD900 + 64 prefixes + its number (0-63).
   The Catalog's own ones are other items with the same text; unit_find(text) gives ours */
#define UNIT_TOK 0xD800
#define UNIT_END 0xE000
#define UNIT_P 64
bool unit_token(uint16_t code);             /* one of ours or of the Catalog's */
bool unit_text(uint16_t code, char *out, int size);     /* ours: "[km]"; false: not one */
uint16_t unit_find(char const *name, int len);          /* "km" -> its item, 0: there is none */
uint16_t unit_split(uint16_t code, int *prefix);        /* its number in the table; prefix: a power of ten */
void unit_ascii(uint16_t code, char const *text, char *out, int size);

/* A unit made of units: [km]/[h] is km 1, h -1 */
#define UNIT_PARTS 6
typedef struct { uint8_t n; int8_t e[UNIT_PARTS]; uint16_t c[UNIT_PARTS]; } unit_t;

extern bool unit_line;                      /* the line made last into text (m2_to_ascii) has a unit in it (evaluate() clears it) */
extern bool unit_busy;                      /* a line with units is being worked out */
extern uint32_t unit_kept;                  /* the letters (bits as ev_vars) and Ans (bit 29) that have a unit */
#define UNIT_ANS 29
#define UNIT_RECENT 5
bool unit_wanted(char const *ascii);        /* does this line have to do with units? */
bool unit_blocked(char const *ascii);       /* a list, a sum ...: units don't go in one */
void unit_plain(void);                      /* a line without was worked out: what it stored, and Ans, have none */
unit_t const *unit_of(int i);               /* letter i's (UNIT_ANS: Ans's), NULL: none, or its number was changed elsewhere */
void unit_keep(int i, unit_t const *u);     /* NULL: none */
bool unit_tail(expr_t const *res, unit_t *u);           /* the unit an answer ends with; *u may be NULL */
void unit_ans_of(expr_t const *res);        /* Ans is this answer again */
void unit_load(void);       /* the kept units, read once */
extern uint16_t unit_recent[UNIT_RECENT];   /* the ones typed last (kept with the letters' units) */
void unit_used(uint16_t code);

/* The part, units.c. Dispatched by matrix.c and eval.c when a value is a quantity */
enum { UQ_ADD, UQ_MUL, UQ_DIV, UQ_POW, UQ_NEG, UQ_SQRT, UQ_ABS, UQ_BAD };
value_t uq_op(int op, value_t a, value_t b);
value_t uq_token(int code);                 /* the function uq( of a line's text: 1 of the unit */
value_t uq_to(value_t a, value_t b);        /* a, the arrow, b */
void uq_finish(value_t v, expr_t *out);     /* the answer: written, and Ans */
int units_eval(char const *ascii, expr_t *out);   /* as ev_line */
char const *units_note(void);               /* a line to go under the answer, or "" */
int units_work(expr_t const *res, expr_t ***rows);    /* the Working: how many rows */
/* FORMAT on an answer with a unit: the other units it can be in. line: what was typed (for its significant figures) */
void units_format(expr_t const *line, expr_t *res, value_t *val, bool *decimal, void (*behind)(void));
bool units_pick(cursor_t *c, bool ans, void (*behind)(void));       /* the list of units (ans: "Convert to" on an empty line is about Ans); true: HOME was pressed */
#endif
