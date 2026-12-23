/* EACT3: cards: a round box for one thing (a graph, an app, a page), its number, and a bar of keys at the bottom
   that says what they do now. Shared by the apps that use the look (eActivity first). All in frame coordinates and
   Casio's own colours, so every theme maps them; only rows c0..c1 are drawn (a page that scrolls). */
#ifndef CARDS_H
#define CARDS_H
#include "os.h"
#include "osfont.h"
#include <stdbool.h>
#include <stdint.h>

#define CARD_FILL 0x967f            /* a selected card's fill (Casio's light blue: black text on it) */
#define CARD_EDGE 0x8410            /* another card's edge */
#define CARD_BAR  at_bottom(193)    /* the bar's first row */

void card_fill(int x0, int y0, int x1, int y1, uint16_t c, int c0, int c1);
/* round corners; on: selected (filled, a thick black edge) */
void card_frame(int x0, int y0, int x1, int y1, bool on, int c0, int c1);
/* text in the menu font that is not translated, cut with "..." at width w (0: whole), bold: drawn twice; its end */
int card_text(int x, int y, int w, uint16_t c, bool bold, char const *s, int c0, int c1);
/* choice i's number (0 up: 1 to 9, 0, A to E) in a 15 px disc of ink, the digit in bg, left of its name; what it
   takes in width (0: none, Settings > Show Option Numbers is off). card_key: the choice of n a key opens, or -1 */
int card_number(int x, int y, int i, uint16_t ink, uint16_t bg, int c0, int c1);
int card_key(int k, int n);
/* a key's cap ("EXE"; "~" the next-tab key, "<>" LEFT and RIGHT) at x, y in ink on bg; its width */
int card_cap(int x, int y, char const *key, uint16_t ink, uint16_t bg);
/* the bar: { key, what it does, ..., NULL }; pairs that do not fit are left out */
void card_hints(char const *const *h);
void card_chevron(int x, int y, uint16_t c, bool back);
#endif
