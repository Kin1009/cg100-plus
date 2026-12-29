# v210practise: Practise

For 2.1. A question with new numbers, an answer typed in, a verdict, the Working, the next one a little harder. How it is made and how to add a question: [PRACTISE.md](../PRACTISE.md).

**In short:** 552 ways to ask: 482 on 170 science and GCSE Maths forms, 70 on 37 types of A-level Maths and Further Maths. What was wrong comes back after one, three and seven days.
Every answer agrees with a formula or SymPy that sees only the question's words. **Nothing here has run on a real calculator.**

Pictures: [Amber](../shots/v210practise/amber.png), [Femboy Dark](../shots/v210practise/femboydark.png), [OLED](../shots/v210practise/oled.png).
[200 of the questions, written out](../PRACTISE-QUESTIONS.md), with their answers: I read them all.

## Where it is

- **TOOLS > Practise** in each form that has questions: the subjects' forms, and Solve a Question.
- **HOME's search**: practise, practice, quiz, test me, revise, revision, exercises, homework. One page: the subjects that are ticked, then their forms, "Mixed" first.

It replaces nothing: CG100+ had no questions. A person who never opens it sees one more row in the TOOLS of those forms. With the + off, or without the part `CGPRACT.CGP`, it isn't there.

## The ways considered, before building

| way | for | against |
|---|---|---|
| **A line of data for each way to ask, the form works it out (chosen)** | the answer and the Working are the form's own, so they can't disagree; numbers are chosen like a textbook's; a new question is one line | each form needs its line |
| Questions written as code | any question at all | a second place for every formula, and no Working |
| Numbers from the fields' own ranges | no lines to write | cars of 3 g; answers like 13.0769 |

No wrong path was found on the way, so there is no "A better path" here.

## What was done

**1. Sciences.** Was: a form only answers. Now 170 forms ask, the easy way first. Forms that are left out have no numbers that make sense to ask for (tables, choices, drawings).

**2. Maths, 37 types** (thirty were asked for). Stationary points, tangents, areas, integration by substitution and parts, implicit and parametric, trig equations, R sin(x+α), triangles, sectors,
circles, discriminant, factor theorem, partial fractions, binomial, logs, sequences, iteration, Normal, binomial and conditional probability, constant and variable acceleration, projectiles, F=ma;
complex numbers, matrices, eigenvalues, roots, series, Maclaurin, polar, vector product, collisions, Poisson.
The numbers are drawn from the answer backwards where that is needed, so roots are whole and fractions are short.

**3. The verdict.** Any form of the right value is right. Then the form asked for: exact, 3 significant figures, factorised, multiplied out, split, + c.

| typed | said |
|---|---|
| (x²-9)(x-7) for (x-3)(x+3)(x-7) | Nearly. Equal: it factorises further |
| an integral without + c | Nearly. Right, but add + c |
| 8.602325267 for √74 | Nearly. That is rounded: give it exactly |
| 14.5 where there are two angles | Nearly. Right so far: there are 2 answers |
| 3.2 for 3200 m | Nearly. 1000 times too small |

Not Yet never tells the answer; Working does. A letter where a number goes, or a line that can't be read, gets a message and no verdict.

**4. Due Today.** The first row of the page, only when something is due. Wrong, or the Working opened first: tomorrow. Right then: three days, then seven, then gone. The verdict's screen says when.
At most 64 kinds of question are kept, one line each, in CG100P.VAR.

## How it was checked

- **Science:** 40 seeds of all 482 ways, 19,280 questions, against a formula of the test's own for each way; and no value outside what is sensible (a person of 40 to 100 kg, and so on).
- **Maths:** 60 seeds, 2587 different questions, against SymPy or a formula from the question's words alone: none disagrees, neither the answer nor the way it is shown. The suite does 24 seeds each time.
- **The judge:** 70 typed maths answers and 39 numbers written out by hand; every figure of 400 random numbers; every maths question's own answer typed back (right), and with 1 added, x added or the other sign (never right).
- **Screens, by keys from HOME**, and Due Today over days with the simulator's clock: midnight, a week unopened, the clock set back a month, wrong again, learnt.
- **New suite** `v210practest`, 1923 checks; it runs without the OS image, so GitHub runs it too.
- **Builds:** CG100+, with giac, the codemap test and hwbig: no errors.
- **Full run** (`run.sh --touched`, 27 December, 286 suites, main merged): two emulator suites below their baseline, the others at theirs.
  - `v200selftestemu`, 93 of 94: OS 02.00's storage of 4.7 MB has no room for CG100+ with all its parts any more, so the add-in was never on it. The test now runs twice there, each time without some parts (as v210merge has it). Run again: 95 of 95.
  - `v200caretemutest`, 13 of 14, also when run again, **still red**: in Femboy Dark one frame of seven, DOWN out of a fraction, comes one tick (16 ms) later with the gliding cursor; the frames after it are on time. It depends on the moment the keys begin: with that moved by 2 to 15 ms, main's build without this job is late just as often (4 of 8 starts; this build 3 of 6). The test and its limit are as they were.
  - An earlier full run, on 26 December, ran out of disk; the suites that failed for that passed when run again.

## Limits

- **The questions' words are English in every language**, as the exam's are. The verdicts, the rows and the page are translated.
- **Maths types where the exam board has another form** (some of Edexcel's) are not offered there: the lines are written for AQA's forms.
- **Trig equations with few numbers** (tan x = 2 to 9) come round again after a while.
- **A number right to 3 figures by chance** is right: 12.0 for 12.0 m. The judge can't see how it was found.
- **Two questions in one form** aren't asked: no "hence" parts.

## Size and merging

| bytes, before the last merge of main | v210forms | this |
|---|---|---|
| CGOS.g3a | 2,020,792 | 2,023,792 |
| CGPRACT.CGP | | 30,500 |

With main of 27 December (the notes, the forms) CGOS.g3a is 2,041,520 bytes, 55,632 under its limit. `sizes.txt` was raised for v210forms' adapters and this part.

Shared files have small hooks: `x_eqx.c` (the TOOLS row, at the place where v210show adds its own), `sci.c`, `catalog.c`, `vars.h` (`VA_APP_PRACT` is 26: 23 is taken by both v210units and v210de).
No branches in other repositories.

The inbox's notes: no full run before 2.0.0 was out; main merged after it. Practise at a given topic, for the subject notes' links: `practise_form(FIO_ID(engine, n))`, and `practise_has()` says whether there are questions.
Merged with the notes: a form's TOOLS now has Practise and Topic Notes, both.

## Seen on the way

- **`formtest`** has no baseline and gives 318 of 486; it isn't in the list of suites. Not touched.

## For Criftal

- In French and other languages the note under some science answers ("Readings counted: ...") runs off the right edge on the form's Result page: the line is broken before it is translated. Practise's Working shows the same line. Not mended.
- The GCSE questions are only lines of data here; your forms were not changed.
