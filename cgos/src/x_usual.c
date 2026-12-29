/* V210FORMS: what is usual in a question, for the 60 maths question types of A-level (docs/FORMS.md): all 55 of Solve a Question and five of
   the Working tools. One string for each, its fields in the form's order with ; between them, ways to ask it with | between them:
     [2..9]    a whole number from 2 to 9; [0.1..0.5:0.05] in steps of 0.05. A field that is only this has these as its usual range (lo, hi)
     {@1*@2}   worked out from the numbers drawn before it, the first one drawn is @1
     @1        that number again
     <[1..4]>  at the start of a way: drawn, and not written
     #2        a choice, as fio_set has it. Nothing: the field is left as it is
   They are for AQA's rows: a type that has a form of its own on another board (x_eqx.c's eforms) has no usual values there.
   A draw that would write 0x or +0, or that its form can't solve, is drawn again. The ranges are those of AQA's papers and textbooks' questions:
   small whole numbers, times of a few seconds, levels of 1 and 5%. tests/v210formstest.py solves each way with many seeds. */
#include "formio.h"
#include "coldstr.h"
#include "eval.h"
#include "x_solve.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { uint16_t n; char const *t; } usual_t;
static usual_t const usual[] = {
    { XS_STAT, "<[-3..-1][4..6]>2x^(3)-{3*(@1+@2)}x^(2)+{6*@1*@2}x+[1..9]|x^(2)+[2..12:2]x+[1..9]" },
    { XS_TANGENT, "x^(3)+[-5..5]x^(2)+[1..9];[1..4]|x^(2)+[2..6]x;;[8..20:2]" },
    { XS_AREA, "x^(2)+[1..6];;;[0..2];[3..5]|[2..6]x-x^(2)|x^(2);#1;[2..6]x" },
    { XS_TRIG, "[3..5]sin(x)=[1..2]|[2..5]cos(2x)=1|2(sin(x))^(2)+sin(x)-1=0|tan(x)=[2..5]" },
    { XS_PFRAC, "([2..9]x+[1..9])/((x-[1..3])(x+[1..4]))|([2..9]x+[1..9])/((x-[1..3])(x+[1..4]));#1;[4..5];[6..8]" },
    { XS_BINOM, "(1+[2..5]x)^([3..8]);[3..4];0.01|(1+[2..4]x)^(1/2);3|(1-[2..5]x)^(-[1..3]);[3..4]" },
    { XS_COEF, "([2..3]+[2..5]x)^([5..9]);;[2..4]|(1-[2..5]x)^([5..8]);[2..3]+[2..5]x;[2..3]" },
    { XS_PARTS, "x*sin([2..4]x)|x*e^([2..4]x);;0;1|x^([2..4])*ln(x);;1;2" },
    { XS_SUBST, "[2..6]x(x^(2)+[1..5])^([2..5]);x^(2)+@2;0;1" },
    { XS_ROOT, "x^(3)-[2..4]x-[5..9];2;3;;;;2;[3..4]|;;;#1;([2..4]x+[5..9])^(1/3);;[2..3];[3..4]" },
    { XS_VECT, "[-4..3];[-4..3];[-4..3];[4..8];[4..8];[4..8]|[-4..3];[-4..3];;[4..8];[4..8]" },
    { XS_IMPLICIT, "<[1..5][1..5]>x^(2)+y^(2)={@1*@1+@2*@2};@1;@2|<[1..4][1..4]>x^(2)+xy+y^(2)={@1*@1+@1*@2+@2*@2};@1;@2" },
    { XS_PARAM, "T^(2)+[1..5];[2..6]T;[1..4]|T^(3);T^(2)+[1..5];[1..3]" },
    { XS_RFORM, "[2..9]sin(x)+[2..9]cos(x);#0|[2..9]cos(x)+[2..9]sin(x);#3" },
    { XS_TRIANGLE, "[5..9];[5..9];;;;[30..120:5]|[6..9];[6..9];[6..9]|;;[5..12];[35..70:5];[40..80:5]" },
    { XS_SECTOR, "[3..12];[0.4..2.4:0.2]|[3..12];;[4..15]|[6..12];;;[10..60:5]" },
    { XS_DE, ";;xy;0;[1..5]|;;[2..5]x/y;0;[1..5]|;;[2..6]y;0;[2..9]" },
    { XS_RATES, "x^(3);;[2..9];[1..5]|x^(2)+[2..6]x;;[2..9];[1..5]" },
    { XS_MODEL, ";;;[0..2];[5..20];[4..7];[30..90:5];;;[8..12]|;#1;;;;;;[0.1..0.9:0.1];[0.5..2.5:0.5];[1..5]" },
    { XS_OPT, "#0;[5..20]|#3;[100..600:50]|#2;[20..80:4]" },
    { XS_CIRCLE, ";([-5..5],[-5..5]);[2..9]|x^(2)+y^(2)+[-8..8:2]x+[-8..8:2]y=[10..40]" },
    { XS_CHORD, "[2..5]x^(2)+[-6..6]x;[1..5]|x^(3);[1..5]" },
    { XS_PERR, "[2.1..2.5:0.1];[2.6..3.2:0.01]" },
    { XS_SEQ, "#0;[2..4];[-5..5];[1..9]|#1;;;;;;;[1..4]N^(2)+[1..9]N" },
    { XS_BTEST, "[20..50:5];[0.2..0.4:0.05];#1;[1..5:4];[12..20]|[20..30:5];[0.2..0.4:0.05];#0;[1..5:4];[1..4]" },
    { XS_NTEST, "<[0.5..3:0.5]>[40..60];[3..9];#1;[1..5:4];[10..50:5];{@1+@2}" },
    { XS_COND, "[0.4..0.6:0.05];[0.3..0.5:0.05];[0.1..0.25:0.05]|[0.4..0.6:0.05];[0.3..0.5:0.05];;[0.65..0.7:0.05]" },
    { XS_NORMAL, "[40..60:5];[3..8];[35..45];[60..70]|[40..60:5];[3..8];;;;[0.05..0.2:0.05]|[40..60:5];;;;;;[65..70];#0;[0.8..0.95:0.05]" },
    { XS_BDIST, "[10..30];[0.1..0.5:0.05];[2..6]|[10..30];[0.1..0.5:0.05];;[3..7]|[10..20];[0.1..0.5:0.05];;;;;;[1..3];[5..9]" },
    { XS_CORR, "[0.4..0.9:0.05];[8..30];#1;[1..5:4]|[0.4..0.9:0.05];;#1;[1..5:4];[0.3..0.6:0.01]" },
    { XS_SUVAT, ";[0..10];;[1..5];[2..10]|;[0..8];[10..20];[1..4]|[40..120:10];[0..5];;;[5..12]" },
    { XS_SLOPE, "[20..40:5];[2..10];;[0.1..0.3:0.05]" },
    { XS_MOMENTS, ";[4..8];[10..30:5];[0..1:0.5];[0..1:0.5];[2..10];[2..3]" },
    { XS_PROJ, "[15..40];[20..60:5]|[15..40];[20..60:5];;;[1..3]" },
    { XS_VARACC, ";T^(3)-[3..9]T^(2)+[2..20]T;;;;;;;[1..5]|#1;[3..9]T^(2)-[2..8]T;;;;;0;;[2..5]" },
    { XS_FMA, ";[-8..8];[-8..8];[1..8];[1..8];;;[2..5]" },
    { XS_CONNECT, "#0;[5..9];[1..4]|#1;[2..6];[2..6]" },
    { XS_VTGRAPH, "0,[2..5],[8..15],[18..25];0,[6..15],@4,0" },
    { XS_FUNC, "[2..5]x+[1..9];;;x^(2)|x^(2)+[2..8:2]x+[1..9]" },
    { XS_DISC, "x^(2)+K*x+[4..25]=0|x^(2)+K*x+[4..25]=0;#1|x^(2)+[2..8:2]x+K=0;#2" },
    { XS_PROOF, "[2..8:2]N^(2)+[2..8:2]N;#0|[2..8:2]N^(2)+[1..9:2];#1" },
    { XS_INTGIVEN, "0;[3..5];[4..20];;;;0;@1;[2..5];[1..4]" },
    { XS_ASSUME, "#[0..18]" },
    { XS_FACTOR, "<[1..4][-5..-1][5..7]>x^(3)-{@1+@2+@3}x^(2)+{@1*@2+@2*@3+@1*@3}x+{-@1*@2*@3};x-@1" },
    { XS_VMOVE, "([-5..5],[-5..5]);([1..5],[-5..5]);;[2..6]|;([1..5],[-5..5]);([1..3],[-3..3]);[2..6]" },
    { XS_STRINGS, ";[30..60:5];[30..60:5];;[2..10]" },
    { XS_LOGS, "[2..5]^(x)=[10..90]|e^([2..5]x)=[3..20]|ln(x)+ln(x+[1..5])=ln([6..30])" },
    { XS_SHAPE, "([-5..0],[-5..0]);([1..6],[1..3]);([1..6],[4..9])" },
    { XS_TRANS, "x^(2);[2..4];;[1..5];[1..6]|x^(2);;[2..4];[1..5]" },
    { XS_P3TABLE, "[5..30],[5..30];[5..30],[5..30]" },
    { XS_P3PICK, "[3..8],[2..6];2|[3..8],[2..6];2;#1" },
    { XS_P3VENN, ";;[20..30];[20..30];[20..30];[6..9];[6..9];[6..9];[2..4];[5..20]" },
    { XS_P3DATA, "[2..9],[10..15],[12..18],[16..25],[20..30]|<[1..9]>;;[10..20:10];[100..300:20];{@3*@3/@2+@1*@2}" },
    { XS_P3MODEL, "Y=[15..25]+[50..80:5]*e^(-K*T);[2..5];[40..60];;;[6..12]" },
    { XS_P3LDS, "#[0..4]" },
    { FIO_X_TRIG, "[3..5]sin(x)=[1..2]|[2..5]cos(2x)=1|tan(x)=[2..5]" },
    { FIO_X_SIGN, "x^(3)-[2..4]x-[5..9];2;3" },
    { FIO_X_NEWTON, "x^(3)-[2..4]x-[5..9];;[2..3];[2..4]" },
    { FIO_X_FIXED, "([2..4]x+[5..9])^(1/3);;[2..3];[2..5]" },
    { FIO_X_TRAP, "x^(2)+[1..5];;[0..1];[2..4];;[4..6]|e^([1..2]x);;[0..1];[2..4];;[4..6]" },
};
static char const *usual_of(int id)
{
    if(FIO_ENGINE(id) == FIO_EQX) for(unsigned k = 0; k < sizeof usual / sizeof *usual; k++) if(usual[k].n == FIO_N(id)) return xq_usual_rows(FIO_N(id)) ? usual[k].t : NULL;
    return NULL;
}

#include "draw.inc"

bool fio_usual_range(int id, int i, double *lo, double *hi)
{
    LATE(solve);
    char const *s = usual_of(id);
    double step, a = 0, b = 0;
    bool any = false;
    while(s && *s) {                                    /* each way to ask it: together they are the range */
        if(*s == '<') s = strchr(s, '>') + 1;
        for(int k = 0; k < i && *s && *s != '|'; k += *s == ';', s += *s == ';') s += strcspn(s, ";|");
        if(*s && *s != '|') {
            char const *e = range_at(s, &a, &b, &step);
            if(e && (!*e || *e == ';' || *e == '|')) {
                if(!any || a < *lo) *lo = a;
                if(!any || b > *hi) *hi = b;
                any = true;
            }
        }
        s += strcspn(s, "|");
        s += *s == '|';
    }
    return any;
}

bool fio_fill_usual(uint32_t seed)
{
    LATE(solve);
    char const *s = usual_of(fio_id());
    draw_t d = { .seed = seed + 40503u };
    int ways = 1;
    for(int k = 0; k < 3; k++) d.seed = (d.seed ^ d.seed >> 15) * 2654435761u;      /* (1 and 2 have to give different first numbers) */
    if(!s) return false;
    for(char const *p = s; *p; p++) ways += *p == '|';
    for(int w = (int)(seed % (uint32_t)ways); w; w--) s = strchr(s, '|') + 1;       /* (the seeds one after the other take the ways in turn) */
    for(int tries = 0; tries < 12; tries++) {
        char t[160];
        char const *p = s;
        bool ok = true;
        d.n = 0;
        if(*p == '<') { char const *e = strchr(p, '>'); ok = fill_text(&d, p + 1, e, t, sizeof t); p = e + 1; }
        for(int i = 0; ok; i++) {
            char const *e = p + strcspn(p, ";|");
            ok = fill_text(&d, p, e, t, sizeof t) && (!t[0] || fio_set(i, t));
            if(*e != ';') break;
            p = e + 1;
        }
        if(ok && fio_solve()) return true;
    }
    return false;
}
