/* CG100+ (V210NUMPY): numpy in the Python app's CATALOG (python.c): its words are in the interpreter's part (mpy129/npwords.c), each with a
   line that says what it is, on its row, and an example, which TOOLS shows and can type */
#include "python.h"
#include "osfont.h"
#include "parts.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../mpy129/mpy129.h"

bool py_np_there(void) { return os_extras && PART_THERE(numpy); }

static char *pres;                      /* what each types before the cursor */
static short *row;                      /* the word of each row */
void py_np_free(void)
{
    free(pres);
    free(row);
    pres = NULL;
    row = NULL;
}
/* "np.linalg.inv()": inv() */
static char const *label_of(char const *w)
{
    if(*w == '.' || strchr(w, ' ')) return w;
    char const *l = w;
    for(char const *s = w; *s && *s != '('; s++) if(*s == '.') l = s + 1;
    return l;
}
static int before(char const *a, char const *b)
{
    bool x = strchr(a, ' ') != NULL, y = strchr(b, ' ') != NULL;
    if(x || y) return x > y ? -1 : x < y;       /* the import lines first, as they are */
    a = label_of(a);
    b = label_of(b);
    a += *a == '.';
    b += *b == '.';
    for(; ; a++, b++) {
        int c = tolower((unsigned char)*a), d = tolower((unsigned char)*b);
        if(c != d || !c) return c - d;
    }
}
int py_np_words(py_word_t **out)
{
    int n = 0, len = 0;
    char const *w;
    py_np_free();
    for(; (w = mpy129_np_word(n, NULL, NULL)); n++) len += (int)strlen(w) + 1;
    pres = malloc(len + 1);
    row = malloc((n + 1) * sizeof *row);
    *out = malloc((n + 1) * sizeof **out);
    if(!pres || !row || !*out) { free(*out); *out = NULL; py_np_free(); return 0; }
    for(int i = 0; i < n; i++) {
        int j = i;
        w = mpy129_np_word(i, NULL, NULL);
        for(; j > 0 && before(mpy129_np_word(row[j - 1], NULL, NULL), w) > 0; j--) row[j] = row[j - 1];
        row[j] = (short)i;
    }
    char *p = pres;
    for(int i = 0; i < n; i++) {
        w = mpy129_np_word(row[i], NULL, NULL);
        char const *b = strrchr(w, '('), *l = label_of(w);
        int k = b ? (int)(b - w) + 1 : (int)strlen(w);
        memcpy(p, w, k);
        p[k] = 0;
        (*out)[i] = (py_word_t){ p, w + k, l, l, 0 };
        p += k + 1;
    }
    return n;
}
void py_np_line(int i, int y, bool sel)
{
    char const *l = NULL, *w = row ? mpy129_np_word(row[i], &l, NULL) : NULL;
    int const right = OS_X + 338;
    if(l) l = TR(l);
    if(w && OS_X + 76 + os_text_raw_width(OSF_MENU, label_of(w)) + os_text_raw_width(OSF_SMALL, l) < right) os_text_raw(right - os_text_raw_width(OSF_SMALL, l), OS_Y + y + 5, OSF_SMALL, sel ? OS_WHITE : 0x7bef, l);
}
/* TOOLS on a row: its line and its example, and OK on that puts it in the script (the example; NULL: back in the list) */
char const *py_np_example(int i, void (*behind)(void), int *r)
{
    *r = 0;
    char const *l = NULL, *e = NULL, *w = row ? mpy129_np_word(row[i], &l, &e) : NULL;
    if(!w) return NULL;
    char t[48];
    snprintf(t, sizeof t, "Catalog > %s", strchr(w, ' ') ? "numpy" : label_of(w));
    popitem_t const it[2] = { { l, NULL, 0 }, { e, NULL, POP_RAW } };
    *r = popup_list(t, it, 2, 1, behind);
    return *r == 1 ? e : NULL;
}
/* np. goes when a . is there already, or the file has the names without it */
char const *py_np_pre(char const *pre, char const *text, int cur)
{
    if(strncmp(pre, "np.", 3)) return pre;
    if(cur > 2 && !strncmp(text + cur - 3, "np.", 3)) return pre + 3;
    if(cur > 0 && text[cur - 1] == '.') return label_of(pre);
    return strstr(text, "from numpy import *") && !strstr(text, "numpy as np") ? pre + 3 : pre;
}
