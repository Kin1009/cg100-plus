# One way to talk to a form

CG100+ has four kinds of form, each with an engine of its own:

| engine | what | file |
|---|---|---|
| `FIO_SCI` | the subjects' forms (Chemistry, Physics, Biology, GCSE Maths) | `sci.c`, adapter `sci_io.inc` |
| `FIO_EQX` | Solve a Question's types and the Working tools | `x_eqx.c` + `x_solve.c`, adapter `x_eqx_io.inc` |
| `FIO_FORMULA` | the Formula Solver | `x_formula.c`, adapter `x_formula_io.inc` |
| `FIO_CS` | Computer Science's and Discrete's tools | `cs.c`, `dm.c`, adapter `cs_io.inc` |

What works with forms (practice, showing, checking, sending) uses `src/formio.h` and needs to know none of them.

    char t[64];
    fio_field_t f;
    fio_answer_t a;
    fio_line_t l;
    if(fio_open(FIO_ID(FIO_EQX, XS_SUVAT), FIO_FRESH)) {
        for(int i = 0; fio_field(i, &f); i++) ...               /* name, unit, kind, shown, needed, usual range lo to hi, its letter (sciences) */
        if(fio_set(1, "4") && fio_set(3, "2") && fio_set(4, "5") && fio_solve()) {
            for(int i = 0; fio_answer(i, &a); i++) ...          /* a.name, a.text, a.unit, a.v (NAN: no number), a.e to draw */
            for(int i = 0; fio_line(i, &l); i++) ...            /* the Working, l.kind: a line, a heading, a note, a table row */
        }
        else ...                                                /* fio_err: the words the screen would say; fio_err_field */
        fio_close();
    }

**What it promises.** A value goes through the form's own editor and `fio_solve` through its own Execute: what the screen refuses is refused in
the same words, and an answer is the one the screen shows. Nothing is drawn and no key is waited for. With `FIO_FRESH` the student's own values,
and the result under it if one is on the screen, are there again after `fio_close`.

**Three ways to open.** `FIO_FRESH`: an empty form, to work something out. `FIO_MINE`: the student's own values, to read them or to put a question
there and then `fio_show(id)`. `FIO_HERE`: the form that is on the screen now with its result, only to be read; `fio_id()` says which it is.

**Rules**

- Open, use and close in one go: no key wait and no drawing of the form below in between. One form is open at a time.
- Choices first: they say which rows are shown (`f.shown`). A choice is set by its words or as `#0`, `#1`; numbers are safer, words are translated.
- Values are the evaluator's text: `2x^(2)-3x`, `(x+1)/(2)`, `sqrt(3)`, `1.5E-3`. `e` is the number, `E` the power of ten; other letters become
  capitals, `x` stays. A table has tabs between cells and new lines between rows. `""` empties a field.
- `a.e` and `l.e` are good until the next call. An answer whose `v` is NAN is a text, a point, an expression or a binary number: compare its text.
- A form may have no answers, only lines (Sign Change), and an answer may carry `set` (Solution 1, 2).
- Field numbers of a type can differ between exam boards. Find a field by asking, or stay with one board.
- A long sum typed into a field can come back shortened to 8 digits by `fio_get`, as the form itself does it: keep your own text if you need all of them.
- Some calls take as long as the key would: `fio_solve` as Execute, `fio_lines` as opening the Working.

**Usual values.** `f.lo`, `f.hi` is what is usual in a question, in the unit picked; NAN: not known. The subjects' forms have theirs in `sci.c`; the 60 most
used maths types (all 55 A-level types of Solve a Question and five Working tools) in `x_usual.c`, one line each. `fio_fill_usual(seed)` puts such
values into a fresh form of these 60 and solves it, up to 12 draws; the same seed gives the same question. It is false where nothing is known: the
other forms, and a type that has other rows on Edexcel's board.

**Not covered.** Free Body (a drawing, not a form), Computer Science's pages of facts, and the row in Discrete that only chooses a topic. Transformation, Range,
Inverse and Composite choose among Graph & Table's graphs, so they open only when there is one.

**A new form** in one of the engines needs nothing but a line in `tests/v210forms_cases.py` (the test names the forms without one). **A new engine**
is one function like `cs_io` (the calls are the `FIO_..._` list in `formio.h`) and its row in `call()` in `formio.c`.

**Trying it.** The simulator takes the calls from a script, one a line, tabs between the words:

    printf 'open\t1\t30\t0\nfill\t7\nfields\nsolve\ndump\n' | SIM_APP=forms cgos/sim/build/sim

`FORMIO_LOG=file` on any simulator run compares the form its keys end on with the same values through the interface;
`tests/v210formstest.py --log file` reads that, so every suite that fills in forms also checks this page's promise.
Not for suites that count what is unpacked or drawn (`latetest`, `v200langtexttest`): the comparison opens every part, and they fail.
