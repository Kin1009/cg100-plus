# REPORT v210nsearch: notes open where the answer is, and are drawn as they are written

**Release: 2.1. Three things about Notes are mended: a search opens a note at the section that has the words, a note with all the words of a question stands over a tool with
only one of them, and formulas and tables are drawn as they are written. Checked in the simulator only: nothing here has run on a real calculator.**

![Search before and after](../shots/v210nsearch/search-before-after.png)

![Formulas and tables before and after](../shots/v210nsearch/drawn-before-after.png)

The pictures show notes written for them. The numbers below come from the 815 subject notes being written on other branches, packed in a throwaway folder; none of them is on this
branch.

## 1. A note opens at its section

**What was wrong.** When a note's own `find:` line or its title had the words, the note opened at its top, even when one of its sections had them as its heading.

**What changed** (`cgos/src/notes.c`). Which section to open is now worked out apart from the note's place in the list. A section's heading and `find:` line win; what only the title or
the note's own `find:` line has still opens the top.

**How it was checked.** 2,400 questions made from the notes themselves, 300 of each kind (a sample, not every heading), with the old and the new build:

| Typed | Opened at the right section: before | after |
|---|---|---|
| the heading | 116 | 206 |
| "how do I" + the heading | 121 | 203 |
| title + heading | 16 | 283 |
| heading "of" title | 20 | 285 |
| words of the section's `find:` line | 147 | 270 |
| the title (should stay at the top) | 300 | 299 |
| "what is" + the title (should stay at the top) | 277 | 277 |

The eighth kind, phrases of the note's own `find:` line, has no one right section: 131 of 300 now open at one, before none did. The order of the notes among themselves changed in none
of the 2,400. About a third of the headings typed alone still don't open their own section.

## 2. A note with all the words stands over a tool with one

**What was wrong.** OSBORNS RULE gave Trapezium Rule and Cosine Rule first, for the word "rule".

**What changed** (`cgos/src/catalog.c`). When a note has all the words, a tool that has only one of them goes under it. A tool that has them all stays on top, and is brought up if it
stood under tools with one word (COULOMBS LAW: Point Charges, then the note). An element is judged by its name, so "law" is no longer Lawrencium. A tool with two or more of the words
keeps its place: SOLVE TRIG EQUATIONS still gives Trig Equation first.

**How it was checked.** With all the notes, OSBORNS RULE, LHOPITALS RULE, ORES THEOREM and WRITE TO A BINARY FILE give the note first. Over the 2,400 questions the note is the first row in
1,356 (before 1,264) and among the first four in 2,061 (before 1,939).

- CORES THEOREM, as the job had it, finds no note with both words: the first letter of a word has to be right. ORES THEOREM works.
- LHOPITALS RULE: the tool "Further: Limit, l'Hôpital" stands last, because its name doesn't have "rule".

## 3. Drawn as written

| Written | Was drawn | Now |
|---|---|---|
| det(M-λI)=0 | without "det" | the word det and its bracket; a matrix still stands between bars |
| ∑(O-E)^2/E | the ∑ inside the fraction's top | the ∑ in front of the fraction; the same for ∫1/x |
| d^2*y/dx^2 | d² beside a fraction | one fraction |
| a table wider than the page | cut off at the right | smaller letters, then broken words: every column is there |
| a page that is only a table | "This note is empty." over it | the table |

- **All of these were faults of the drawing**, so the drawing is mended (`cudb.c`, `nfig.c`) and the notes can stay as they are.
- **The limit's missing ∞ did not come back:** main had already gained a small ∞. `notes.py check` now says WRONG for any sign that has no picture, so another one can't go missing
  unseen.
- **`notes.py check` also says WRONG** for a table that is too wide even in the smallest letters, and for a seventh column, which isn't shown.
- **It does not compare every formula with its text.** The forms above are held by tests; a new kind of formula that is drawn wrong would still have to be seen by a person.
- A table was also measured with the `**` round its bold words, so some were taller than they had to be.

**How it was checked.** All 712 formulas of the notes parse, and the parser change draws none of them differently. All 1,431 signs the notes may use have a picture, in small letters
too. With the ∞ taken out of a copy of the code, the check says WRONG in a formula and in a table. Of all the tables, at the three text sizes, one is still too wide: a six-column table
in the Chemistry notes. It shows all its columns, with broken words, and is better shortened there.

## Tests

- `v210notestest` has 39 new checks, for all three items: 157, before 118. Its line in `baseline.txt` and `public.txt` went up; GitHub can run all 157.
- 17 more suites on search, notes, reading pages, forms, tour and speed were run and are at their baselines. `run.sh --touched` first failed one check
  each in `opt1test` (looking for signs without a picture cost 0.4 % on typing, in the simulator only; now it looks only while a note is checked) and `v200langtest` (the new messages
  of `notes.py check` were not in `lang/same.txt`). Both are mended. It is run again on the finished commit, after this report was written, so that result isn't here.
- All four calculator builds pass. CGOS.g3a is 2,046,712 bytes; the limit is 2,097,152.

## Also found, not changed

`notes.py check` looks up a link to another note in this repository's own notes, not in the folder it is given. Checked from another folder, a good link can be called wrong.

Nothing for Criftal. There were no inbox notes. No other repository was touched.
