# REPORT v210check: Check my working

Branch v210check, for 2.1 (not 2.0.0). It is built on v210find, v210doc and v210cas, which it contains. No other repo was touched, so there are no v210check branches
elsewhere. Nothing was flashed, copied to a calculator, pushed or published. It was run in the PC simulator, and on the calculator build in the
emulator: **none of this was run on a real calculator**.

## The plain version

1. **Type your own two lines, and CG100+ says if the second follows from the first:** Follows, Doesn't follow, or Can't tell. Never "probably".
   When it doesn't, there is a number that shows it, and the slip by its name if it has one.
2. **A page checks as many lines as you like** and puts a red box on the first wrong one.
3. **443 pairs, 226 of them wrong the ways students go wrong: not one wrong verdict, and "Can't tell" 0 times.** On random pairs it says "Can't tell" about once in 250.

**A better path for next time:** CG100+ has five readers of a typed line now (the evaluator, the symbolic maths, the rows that fit, the CAS part, this one).
Each has its reason: this one may not simplify while it reads, and the CAS part's needn't be installed. One reader that gives the plain tree, with
the others built on it, would be less code and one place to mend.

![Amber](../shots/v210check/amber.png)

The same in [Femboy Dark](../shots/v210check/femboy-dark.png) and [OLED](../shots/v210check/oled.png).

## (a) Two lines

**What was wrong:** Identity Check, inside Show That's list, compared two expressions. It took no equations, and nobody looking for a mistake would have found it.
What it asked underneath (`cas_verify`) can be fooled, because the symbolic maths simplifies while it reads: (x²-4)/(x-2) and x+2 are one thing to it before anything is
compared, a root that was divided away is gone, and two equations are not compared at all.

**What changed**

- **Check My Working** takes Identity Check's place. It is a row of its own in Calculate's TOOLS; Show That opens at once now, without a list of two.
- From TOOLS the last two lines you typed are in it already. By search: "check working", "does this follow", "where is my mistake", "identity".
- Finding letters, as Identity Check did (x²+8x+10=(x+a)²+b), still works.
- `chk.c` reads the lines by itself and compares them with numbers, each with the error it may have by rounding. "Doesn't follow" needs a number that is
  outside that error. "Follows" needs every place looked at to agree, with nothing left open.

| Typed | It says |
|---|---|
| (x+3)², x²+9 | Doesn't follow. At x=2 line 1 gives 25 and line 2 gives 13 |
| x²=5x, x=5 | Doesn't follow. x=0 is lost: it fits only line 1. Divided by x, but x can be 0 |
| x²=9, x=3 | Doesn't follow. x=-3 is lost. Both signs are needed: ± |
| x-2=1, (x-2)²=1 | Follows. x=1 is added: it fits only line 2. Try each answer in line 1 at the end |
| sin x=0.5, x=30 | Can't tell. x=150° fits line 1 too. Give the question's range |

**Two choices to know about.** A line that only adds a solution is said to follow, because it does; the page says which answer was added. When line 2 is the
final answers and one doesn't fit, that is "Doesn't follow". And ln x² = 2 ln x follows "wherever line 2 has a value".

## (b) Several lines

**What changed:** a page of My files, not an app: a document with the line `= check`. Three ways in: the search (Check Many Lines), My files, TOOLS, New Document, and TOOLS, Page
on a document that is there. TOOLS, Letters is that row now: "Letters are numbers", "Letters stay (CAS)", "Check my lines".

- Each line is compared with the one above. The first wrong one has a red box and the reason; the ones after it say "Follows, from a wrong line".
- A heading starts a new question (TOOLS, Insert, New Question). Other words are only words.
- **What the page has to know that two lines can't:** √(x+7)=x-5, squared, gives x=2 and x=9. Leaving out the 2 is right, though from the line above it is a lost
  answer. My first version called that wrong. It now remembers what squaring added: leaving it out is right, leaving out the 9 is not, and if both are
  there at the end the page says to try each.
- **What it can't know:** a negative time left out because the story says so. It says that the answer is lost, which is true of the equation.

## (c) Derivatives, integrals, inequalities

"Line 2 is: The next line, The derivative, The integral"; on a page TOOLS, This Line Is. In the file that is `= derivative: 2x`. Inequalities need no choice.
Calculus is always in radians.

## (d) The slips by name

A lost answer (and what was divided by), a forgotten ±, no +c, a sign (and which number it is), an inequality not turned round, an answer added, a rounded number.
In the 226 wrong pairs none was named wrongly.

## How it was checked

| | |
|---|---|
| `v210check_pairs.txt` | 443 pairs: 206 follow, 11 follow and add a solution, 226 don't. The verdicts were written before the program saw them. Two of mine were wrong and were corrected by working them out again |
| `v210check_truth.py` | works each verdict out another way (numpy, mpmath with 40 figures), nothing shared with chk.c: 443 of 443 the same |
| random pairs | 8,100 made by changing a sign, a number or a letter in those, against the same script: no wrong verdict. Where the two differed the script was the wrong one (x-1=x-1 is always true) |
| `v210checktest.py` | 96 checks: the pairs, odd lines, the screens, the search words, 433 of the pairs again on a page, a page's menus, without A-level Maths installed, the + off |
| `v210checkemutest.py` | the calculator build in the emulator: eleven pages are the simulator's, pixel for pixel |
| memory checkers | the pairs and 4,500 lines of junk on pages: clean |
| the search | 29,055 lists compared with a build without the two new rows: the same but for those rows |

**Speed, in the emulator:** two lines 0.1 to 0.7 seconds, a page of eight questions 1.6. v²=u²+2as with s to find took 12 seconds at first and takes 1 now. A real calculator is about
twice as slow.

**With the + off** nothing of it is there.

**Tests that changed because the screens did:** Calculate's TOOLS has a row more, Show That has no list, Identity Check is gone. homes4test, ux9test, pfix1test,
v110searchtest, gcsealgtest, v210findtest and lettertest follow that. No baseline is lower. costtest: no key is dearer because of this.

## For Criftal

Nothing of the Edexcel, GCSE or science parts was changed. GCSE's "An identity when: a=8, b=6" is the same, under the new name; gcsesearch_words.txt says Check My Working
where it said Identity Check.

**Size:** the checker is 50 KB of A-level Maths' part before packing; the core has the two rows and the hooks. sizes.txt is now what this build has: most of its growth
is from the three branches this one stands on.

## Merging this later

Its own files: chk.c, chk.h, the four v210check files in tests. Small hooks: catalog.c (two rows), calc.c (one row), x_eqx.c (the form), doc.c and doc_calc.c (the page).
Recorded search lists and TOOLS screens will differ again after a merge.

**Full run not done, waits for 2.0.0.** The inbox note of 26 December keeps the test queue for that release. A `run.sh --touched` had been queued before the note was read; it was
stopped before it gave any result. The suites of what changed were run by name and are at baseline. main has moved since the last merge (the languages, the search inside a
subject); that is not merged here, so the branch needs a merge, new builds and the full run when it lands.
