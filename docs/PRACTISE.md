# Practise

TOOLS in a form, or PRACTISE in HOME's search: a question with new numbers, an answer typed in, a verdict (Correct, Nearly, Not Yet), the Working, the next one.
It is a part of its own, `CGPRACT.CGP` (`src/practise.c`). The form works out the answer and writes the Working (docs/FORMS.md): no answer is kept in Practise.

## A question on a science form

One line in `src/practise_sci.inc`: the form's name, then its ways to ask with `|` between them, the easy ones first.

    { "Kinetic Energy", "m=[900..1500:100];v=[8..30];?E|m=[900..1500:100];E~1=[100..400:50];?v" },

- `m=[900..1500:100]`: the field whose letter in the form's equations is `m`: 900 to 1500 in steps of 100. `[2,5,7]` one of these; `[&2,5,7]` the
  one at the same place as the last pick; `{@1*2}` worked out of the first draw; `<[2..9]>` at the start draws a number for that and shows nothing.
- `E~1=`: in the field's unit number 1 (the order of its list, from 0). `X=#1` a choice, shown; `X.=#1` not shown. `g` alone: the value the field starts with.
- `?v` find that field, `?v~1` in that unit, `?'Name'` find the answer with that name.
- `*` at the end: the answer takes a constant that the question doesn't show (the speed of light), or counts animals: 0.5 % away is right too.

Choose numbers as in a textbook: a car has 900 kg or more, a resistor's answer isn't 13.0769 if it can be 13. Then:

1. a formula for it in `cgos/tests/v210pract_sci.py`, from the textbook and not from the form;
2. `cgos/tests/run.sh v210practest`;
3. read what it asks: `SIM_APP=practise SIM_SEEDS=5 cgos/sim/build/sim`.

## A question on a maths type

One or more lines in `src/practise_maths.inc` (its head says what each mark does), the easy one first, and the type (XS_...) in `PRACTISE_TYPES`, src/practise.h:

    { XS_DISC, "x^(2)+[2..12:2]x+K=0;#1", "$%0$ has equal roots. Find k.", "e:{@1*@1/4}", "k =", "" },

- the fields of the type's form in their order, `;` between; the draws are those of the science lines;
- the words, maths between dollar signs, `%0` what went into the first field. Our own words: never a paper's;
- the answer: a letter for how it is judged, then the answer from the draws, or `#Name`, the form's own answer with this name. `n` 3 significant figures,
  `e` exact, `o` exact and in order, `z` complex, `f` a function in any form, `p` multiplied out, `k` factorised, `s` split into fractions, `+` with + c.

Then its words as a pattern, with SymPy or a formula, in `cgos/tests/v210pract_maths.py`, and `cgos/tests/run.sh v210practest`.
`tools/practisesheet.py` writes [200 questions](PRACTISE-QUESTIONS.md) out for a person to read.

## The verdict

`practise_judge()` compares values, so any way of writing the number is right: 3000, 3E3, 1200×2.5.

- **Correct**: equal, or the answer rounded to 2 figures or more.
- **Nearly**: 1 figure, a rounded number where all of it is asked for, a power of ten or 60, 3600, 3.6 or 273 away (units), less than 2 % away.
- **Not Yet**: the rest. It never tells the answer; Working does.

`judge_maths()` does the same for maths: several answers in any order, functions by their value at eight places, and then the form asked: "Equal: it factorises further",
"Right, but add + c", "That is rounded: give it exactly" are Nearly.

## Due today

A question that was answered wrong, or whose Working was opened before the answer, comes back with new numbers the next day; right then, after three
days; right again, after seven; right a third time, it is gone. Wrong again starts from one day. Nearly changes nothing. They are the first row of the
Practise page, "Due Today (3)", only while there are any. What is kept is one line per kind of question (at most 64), in the file CG100P.VAR (record
`VA_APP_PRACT`): which question, its date and how often it was right. Dates come from the clock, which runs while the calculator is off; if the clock was
set back, everything is due. Reset > Main Memory forgets them.
