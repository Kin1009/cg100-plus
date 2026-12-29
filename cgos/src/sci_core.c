/* CG100+: what the core has of the science forms (sci.h) while their engine, sci.c, is closed: that one is a part of its own (CGFORMS.CGP,
   docs/ARCHITECTURE.md), read when a form or a list of them is opened. Here is only what HOME's search, a subject's own search, its icon and
   Practise's list ask while no form is open: which subjects there are, the numbers of their forms, their names and key words.
   Nothing here calls the engine: a search would open its file at the first letter. */
#include "sci.h"
#include "formio.h"
#include "notes.h"
#include "practise.h"

/* The subjects, the late pack that has each one's constants (CMakeLists.txt; a new subject's file goes under LATE and
   PARTS there) and what the core keeps of it (parts.h): its forms' names and key words. Only the addresses of a subject's tables are used here */
#if defined CG_COLD || defined CG_LATE_TEST
extern late_t const late_chem, late_bio, late_phys, late_gcse;
#endif
sci_place_t const sci_subj[NSUBJ] = {
    { &sci_chem, LATE_PACK(chem) }, { &sci_bio, LATE_PACK(bio) }, { &sci_phys, LATE_PACK(phys) },
    { &sci_gcse, LATE_PACK(gcse) } };
/* (a subject's or a form's number is the same whatever is taken or installed: what was kept of a form, a row of a search. Which of them somebody
   takes is subject.h's) */
part_kept_t const *sci_forms_of(int s)
{
    return s == 0 ? PART_KEPT(sci_chem_forms) : s == 1 ? PART_KEPT(sci_bio_forms) : s == 2 ? PART_KEPT(sci_phys_forms) : PART_KEPT(sci_gcse_forms);
}
static sci_subject_t const *head_of(int s)
{
    return (s == 0 ? PART_KEPT(sci_chem) : s == 1 ? PART_KEPT(sci_bio) : s == 2 ? PART_KEPT(sci_phys) : PART_KEPT(sci_gcse))->raw;
}
/* (not installed, or without the engine's file: no icon on HOME, no search finds it) */
bool sci_there(int s) { return (s == 0 ? PART_THERE(chem) : s == 1 ? PART_THERE(bio) : s == 2 ? PART_THERE(phys) : PART_THERE(gcse) && PART_THERE(cas)) && PART_THERE(sci); }

int sci_subject_of(sci_subject_t const *s) { int i = 0; while(i < NSUBJ && sci_subj[i].s != s) i++; return i; }     /* (its address only: its part may be closed) */
int sci_first_id(int s)                 /* the number of its first form (counted once: a search asks for each form) */
{
    static short at[NSUBJ + 1];
    if(!at[NSUBJ]) for(int i = 0; i < NSUBJ; i++) at[i + 1] = (short)(at[i] + sci_forms_of(i)->n);
    return at[s];
}
int sci_count(void) { return sci_first_id(NSUBJ); }
int sci_first(sci_subject_t const *s) { return sci_first_id(sci_subject_of(s)); }
sci_row_t const *sci_form(int k, sci_subject_t const **s)
{
    static sci_row_t const none = { "", "" };           /* (of a subject that isn't installed: nothing finds it) */
    for(int i = 0; i < NSUBJ; i++) if(k < sci_first_id(i + 1)) {
        if(s) *s = head_of(i);
        return sci_there(i) ? (sci_row_t const *)sci_forms_of(i)->text + k - sci_first_id(i) : &none;
    }
    return NULL;
}

/* From here and not from sci.c: a part that calls another keeps all that one calls from being closed (parts.c, busy), and Practise calls Solve
   a Question. Called by the core it is in use only while it runs */
bool sci_practise(int id) { return practise_form(FIO_ID(FIO_SCI, id)); }
bool sci_notes_run(int subject) { return notes_run(subject); }
bool sci_notes_open(int subject, int topic, int section) { return notes_open(subject, topic, section); }

/* A formula as it is written; Practise writes one too, and is not to hold the engine for it.
   The small numbers below the line are \xe5\xd0.., above \xe5\xc0.. */
static bool up(char c) { return c >= 'A' && c <= 'Z'; }
static bool low(char c) { return c >= 'a' && c <= 'z'; }
static bool dig(char c) { return c >= '0' && c <= '9'; }
void sci_pretty(char const *s, char *out, int size)
{
    int o = 0;
    char last = 0;
    bool sup = false;
    for(; *s && o < size - 3; s++) {
        if(*s == '^') { sup = true; continue; }
        if(sup && (dig(*s) || *s == '+' || *s == '-')) {
            out[o++] = '\xe5';
            out[o++] = (char)(*s == '+' ? 0xcb : *s == '-' ? 0xcc : 0xc0 + *s - '0');
        }
        else if(dig(*s) && (up(last) || low(last) || last == ')' || last == ']' || (uint8_t)last == 0xd0)) {
            out[o++] = '\xe5';
            out[o++] = (char)(0xd0 + *s - '0');
            last = '\xd0';
            continue;
        }
        else out[o++] = *s;
        last = *s;
    }
    out[o] = 0;
}
