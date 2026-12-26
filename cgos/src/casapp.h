/* V210CAS: CAS. The page is a document whose letters stay letters (doc.c, docs/documents.md); what works it out with giac, the menus by
   task and the list of commands are the part CGCAS.CGP (cw_*.c). doc_cas.c asks these; without the part CG100+'s own maths answers */
#ifndef CASAPP_H
#define CASAPP_H
#include <stdbool.h>
#include <stdint.h>
#include "subject.h"
#include "settings.h"
#include "math2d.h"
#include "doc_cas.h"

/* the number it has where the subjects have theirs (os_cur_subject, the app to open again after an off): behind all there can be */
#define CAS_PLACE NSJ_MAX
/* home.c */
bool cas_app_open(void) __attribute__((weak));      /* the app over HOME or its search: true: HOME was pressed (weak: tests link src/ without home.c) */
void cas_app_here(bool on) __attribute__((weak));   /* what asks which app is open is told */

/*--- the part's (cw_doc.c). as: what is assumed of each letter, CWD_LETTERS bytes, kept by who asks: the part may be closed between two calls ---*/
#define CWD_LETTERS 29
bool cas_app_run(void (*behind)(void));             /* HOME's icon: a new page, or one of those there are. true: HOME was pressed */
bool cwd_assume(expr_t const *e, uint8_t *as, char *why);
bool cwd_work(expr_t const *e, int letter, uint8_t const *as, dcas_out_t *o);
bool cwd_working(expr_t const *e, int letter, uint8_t const *as);       /* CG100+'s own lines for the same sum, in cas_work_rows; false: it has none */
bool cwd_decimal(expr_t const *e, expr_t *out);     /* false: it is the same */
bool cwd_name(char const *t, int n);                /* a command's name, as it is spelled */
int cwd_call(expr_t const *e, int i, int *letters); /* dcas_call */

/*--- cw_menu.c ---*/
enum { CASM_NONE, CASM_TYPED, CASM_ASSUME };        /* ASSUME: what was typed belongs on a line "assume" */
int cas_menu(cursor_t *c, bool all, void (*behind)(void));          /* the menus by task, or (all) the list of commands; what is chosen is typed at c */
bool cas_hint(cursor_t const *c, int y0);           /* the command c is in, its arguments and an example: CAS_HINT_H rows from y0 of the frame; y0 < 0: is there one? */
#define CAS_HINT_H 42
#endif
