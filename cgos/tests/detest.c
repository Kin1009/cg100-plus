/* Host harness for de_num.c (Slope Field's numbers): one command a line on stdin, fields split by '|'.
     solve KIND|f;g;h|t0|y0;z0|end|range|t;t;...    the curve: why it stopped, where, and its value at each t
     points KIND|f;g|x0;x1;y0;y1                    the equilibrium points
     table METHOD|f|x|y|h|n                         n steps of a method */
#include "de.h"
#include "cas.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
bool work_on;
bool work_look(void) { return false; }
static int split(char *s, char sep, char **v, int max)
{
    int n = 0;
    while(n < max) { v[n++] = s; s = strchr(s, sep); if(!s) break; *s++ = 0; }
    return n;
}
int main(void)
{
    static char in[4096];
    static de_sys_t s;
    for(int i = 0; i < 26; i++) de_let[i] = i + 1;          /* A = 1, B = 2 ... */
    while(fgets(in, sizeof in, stdin)) {
        in[strcspn(in, "\r\n")] = 0;
        char *arg = strchr(in, ' '), *v[8], *f[3], *w[40];
        if(!arg) continue;
        *arg++ = 0;
        int n = split(arg, '|', v, 8), bad;
        bool table = !strcmp(in, "table");
        split(v[1], ';', f, 3);
        int why = de_compile(&s, table ? (atoi(v[0]) == DE_SECDER ? DE_SECOND : DE_FIRST) : atoi(v[0]), (char const *const *)f, &bad);
        if(why) { printf("ERR %d %d\n", why, bad); fflush(stdout); continue; }
        if(!strcmp(in, "solve") && n == 7) {
            double y[3] = { 0 };
            int m = split(v[3], ';', w, 3);
            for(int i = 0; i < m; i++) y[i] = atof(w[i]);
            de_path_t p;
            memset(&p, 0, sizeof p);
            de_start(&s, &p, atof(v[2]), y, atof(v[4]), atof(v[5]));
            while(de_go(&s, &p, 50)) ;
            printf("%d %.12g %d %d", p.stop, p.at, p.steps, p.n);
            m = split(v[6], ';', w, 40);
            for(int i = 0; i < m; i++) {
                if(!de_at(&s, &p, atof(w[i]), y)) { printf(" | none"); continue; }
                printf(" |");
                for(int k = 0; k < s.n; k++) printf(" %.12g", y[k]);
            }
            puts("");
            de_path_free(&p);
        }
        else if(!strcmp(in, "points")) {
            double win[4];
            split(v[2], ';', w, 4);
            for(int i = 0; i < 4; i++) win[i] = atof(w[i]);
            de_point_t p[12];
            int m = de_points(&s, win, p, 12);
            printf("%d", m);
            for(int i = 0; i < m; i++) printf(" | %.10g %.10g %s", p[i].x, p[i].y, de_point_name[p[i].type]);
            puts("");
        }
        else if(table) {
            double y[40], k[4], d = 0;                      /* (y;y' for the second derivative's) */
            if(split(v[3], ';', w, 2) > 1) d = atof(w[1]);
            de_table(&s, atoi(v[0]), atof(v[2]), atof(w[0]), d, atof(v[4]), atoi(v[5]), y, k);
            for(int i = 1; i <= atoi(v[5]); i++) printf("%s%.12g", i > 1 ? " " : "", y[i]);
            puts("");
        }
        fflush(stdout);
    }
    return 0;
}
