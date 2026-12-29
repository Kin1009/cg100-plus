# v210show: Show Me

- **Nothing here has run on a real calculator.** Simulator, calculator build, and that build in the emulator with CASIO's OS 02.20.
- Search for "binomial probability" and choose Show Me: the calculator presses the keys itself, slowly, on the real screens, with a picture of each key. Then "Your Turn": the same with your keys.
- Ten lessons on CASIO's own screens, and an example for each of the 166 question types.
- A lesson is a text file. How to write one: [LESSONS.md](../LESSONS.md). Every build plays all 176 and stops if one doesn't get to its answer.
- For release 2.1. The core is 8 KB larger, and the new part CGSHOW.CGP is 19 KB. **The installer must send that part.**
- **Full run not done, waits for 2.0.0.** The suites of what changed ran by name: the last section.

![](../shots/v210show/amber.png)

Search, the lesson's page, two steps of it, the end; Your Turn after a wrong key; two more lessons. The same in [Femboy Dark](../shots/v210show/femboy-dark.png) and [OLED](../shots/v210show/oled.png).

## A better path

**Show Me with the student's own question.** The forms already know what each row takes, so the same player could type the student's numbers where the example's are now: "this is how you would do *yours*". It needs a reader from the typed question to a row, and that reader must
never guess. The example teaches the way; a student in an exam wants their own answer.

## 1. The player and ten lessons

**Was:** the welcome tour and Help say in words which keys to press. Nothing showed it.

**Now:**

- Lessons: binomial and normal probabilities, table of values, polynomial, simultaneous, regression, matrices, definite integral, maximum and minimum, complex numbers.
- EXE stops it and lets it go on, LEFT and RIGHT are a step back and on, - and + make it slower or faster, AC ends it.
- Your Turn: the right key goes on. Another key does nothing, but the right one is shown. So is waiting 9 seconds.
- Found by the words of the task, as the second row, under what the search found before (with Exam Board: GCSE the fourth, under GCSE's own tools). SHOW ME lists all ten. No other word brings a row, and Help and the tour stay as they were.
- With the + off, or without the part, nothing of it is there.

**The student's own work cannot change.** A lesson is a new CG100+ of its own: what is open is saved as SHIFT AC saves it, the lesson keeps all its files in memory, and the next start opens what was open. This is how the self-test runs its checks, and Show Me uses that player.

Ways I did not take:

| Way | Why not |
|---|---|
| Play in the running CG100+ and put everything back after | every app would need its state saved and restored; one forgotten value is a student's lost work |
| An add-in of its own | a second copy of CG100+, and a second place on Casio's HOME for the same thing |

**HOME's order depends on the country.** "Press 3 for Distribution" is wrong outside the UK. A lesson says `HOME:Distribution`, and the player finds the key. Checked in United Kingdom, International and United States.

**Checked:**

- `v210showtest` (530 checks): all lessons to their answer, the ten also in three countries, French, Full Screen and Amber (in French a question type's answer is compared by its numbers); every word that finds them and ten that must not; pause, steps, speed, AC, BACK, HOME; Your Turn of all ten; the files after a lesson.
- `v210showemu` (56 checks), in the emulator: each of the ten lessons' last screen is the simulator's, pixel for pixel. The storage is byte for byte the same after a lesson, after Your Turn, after AC at 12 places, with the batteries out in the middle, and with the USB cable put in.

## 2. Every question type

**Was:** a form of Solve a Question said what each row takes under TOOLS > Input Descriptions. No example.

**Now:** TOOLS > Show Me, one row more. It shows a question as an exam puts it, types it into the form and solves it. What was typed in the form is there again afterwards.

![](../shots/v210show/question-type.png)

The words beside the key are the row's own description, shortened to fit. So they are in one place only.

- I first thought of writing texts for each type by hand, one for each row: far more to translate than the rest of this job. The descriptions exist already.
- A row without a description gets the words of the row above it (From, To). Not when that row is a choice: "Mass" said "Inside: a bowl or track", which is about another row. Then nothing is said.
- Discrete has its own examples, so no row there. Edexcel's own types have none either: see below.

**Checked:** I worked each answer out before the lesson ran, and wrote it into the lesson. `v210showtest` fails if a type has no example. One type is also played in the emulator.

## 3. A lesson is a text file

[LESSONS.md](../LESSONS.md) has the format, how to try a lesson, and what another player needs. `mklessons.py --json` prints all lessons for the browser version. **Nothing plays them there yet.**

A mistake in a file is said with its line: a key that is none, an app that is none, a text that is too long, no answer at the end.

## 4. Languages

![](../shots/v210show/languages.png)

- The ten lessons and the page are in French, Spanish, Portuguese, Italian and Dutch: 70 texts. Menu names are CASIO's own words. **No native speaker has read them.**
- The questions of the question types stay in English, as the exam is.
- The words that find a lesson are English only.
- A fault found on the way: CASIO's é ends in the byte of a line end, so a French question was cut in two. The page and the rows' words know that now.

The texts are lines in `cgos/lang/`, in the form v200langtext made, which is on main since today. In the question types the words beside the key are in the student's language too: they are the form's own.

## For Criftal

- The question types from `XS_NAPPROX` on (Edexcel's) have no example, so their TOOLS has no Show Me. One is a file of four or five lines in `cgos/lessons/forms/`. The row also needs the form to be one of `sforms`: `x_eqx.c`, "V210SHOW".
- Nothing in the Edexcel, GCSE or science files was changed.

## Tests and notes

- On the last merge of main, by name, all at their baseline: v210showtest 530, v210showemu 56, v200langtest 9798, v200langtexttest 161, latetest 2081, partstest 314, searchtest 692, homesearchtest 48, gcseboardtest 284,
  v200selftest 420, v200selftestemu 94, sizetest 4, noparttest 96, opt1test 406, batlogtest 105, boot1test 63, v103powertest 43, v200subjsearchtest 287, crithomefixtest 233, v110searchtest 368, v200uxtasktest 100, v101crashtest 54,
  v200stoptest 314, partscachetest 53.
- On the merge before it, not again since: themetest, v1solvetest, solveidtest, v200uxsearchtest, groupstest, lettertest, boot2test, pwr1test, clk1test, v110merge2test, v110polishtest, v1smalltest, v200animtest, v200snaptest.
- `boot1test` reads `main.c`'s text for one check. That line now asks "the self-test or a lesson", so the check allows both ways to write it.
- All four builds are made without errors. The other suites have not run on this branch.
- `sizes.txt` was raised: main itself was above it already.
- Inbox note of 26 December, 16:15, no full runs before 2.0.0: done so.
- Real calculator: six lines in the maintainer's list. The first is whether the speed can be followed on the real screen.
- Other repos: no branches.
