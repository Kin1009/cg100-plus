#include "cas.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
/* Host harness for cas_any.c (simanytest.py): a line "[deg ]E;E;..." gives "STATUS all ms numbers-only text", tabs between */
int main(void)
{
    static char in[4096], out[60000];
    static char const *const nm[] = { "FOUND", "NONE", "INFINITE", "NOTFOUND", "LETTERS", "MEMORY", "STOPPED" };
    while(fgets(in, sizeof in, stdin)) {
        in[strcspn(in, "\r\n")] = 0;
        char *p = in, *q; cx e[8], r = 0; bool all = false; int st = ANY_MEMORY, n = 0;
        cas_angle_unit = 0;
        if(!strncmp(p, "deg ", 4)) { p += 4; cas_angle_unit = 1; }
        static char keep[4096]; strcpy(keep, p);
        clock_t t0 = clock();
        int used = 0;
        for(int num = 0; num < 2 && st == ANY_MEMORY; num++) {
            char *s; strcpy(in, keep); p = in; n = 0; used = num;
            cas_init(0, 0, 0); cas_reset(); cas_work_reset();
            for(s = p; s && n < 7; ) { q = strchr(s, ';'); if(q) *q = 0; e[n++] = cas_parse(s); s = q ? q + 1 : NULL; }
            if(cas_error) { st = -1; break; }
            st = cas_any(e, n, num, &r, &all);
        }
        out[0] = 0;
        if(st == ANY_FOUND) cas_text(r, out, sizeof out);
        printf("%s\t%d\t%.1f\t%d\t%s\n", st < 0 ? "PARSE" : nm[st], all, (clock() - t0) * 1000.0 / CLOCKS_PER_SEC, used, out); fflush(stdout);
    }
}
