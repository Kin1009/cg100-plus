# v210simany: simultaneous equations of any kind, 2 to 6 of them

- **Nothing here has run on a real calculator.** Simulator and emulator only.
- **Full run not done, waits for 2.0.0.** The suites this change touches were run by name, after merging main: all at baseline.
- For 2.1, not 2.0.0.
- Equation has one entry, **Simultaneous (Any)**, where "Simultaneous (Curves)" was. It takes 2 to 6 equations. Casio's own Simultaneous above it is untouched.
- It gives every solution it finds, and says "3 found: there may be others" when it can't prove the list complete.
- A hard numeric system of three letters took 12 s on the emulator. AC stops it in under a tenth of a second.
- The idea and the method are **Kin1009's**, from pull request #149 ("Simultaneous > Any"). They are co-author of the commit.

![](../shots/v210simany/type.png) ![](../shots/v210simany/rows.png)

## One entry

**Was:** "Simultaneous (Curves)" took 2 or 3 equations and gave up when it had no exact way. Kin1009's "Any" took more and used numbers, but found one point. Two entries side by side would leave a student guessing.

**Now:** one entry. It tries the exact way first, with the Working as before. Where that stops, the numeric search takes over and says so. A fourth, fifth and sixth row appear as the last one is filled. HOME's search still finds it by "curves". The names and new messages are translated into the five languages.

**Checked:** from HOME by keys in `simanytest.py`: rows, words, Working.

![](../shots/v210simany/curves.png) ![](../shots/v210simany/numeric.png)

## Every solution, or a plain word that there may be more

**Was:** one point, with nothing about others.

**Now:** `cas_any.c` rearranges and substitutes as Kin1009's code does, until one equation in one letter is left. It searches that one with intervals, which can prove that a stretch of the line has no root, or only one. What can't be rearranged goes to Newton's method from many starts. Every point is put back into the equations before it is shown.

- "No Solution" appears only when that is proved. Otherwise it is "Not Found: There may still be a solution".
- "Infinitely Many Solutions" appears when a whole curve of solutions runs through a point. In a few cases it rests on a dozen starts each ending on a new such point; that is strong evidence, not proof.

**Checked:**

| Check | Result |
|---|---|
| 171 systems against scipy (linear, circles, exp, log, trig, products, degenerate, none, infinitely many) | 0 wrong. 130 found and proved complete, 8 found with "may be others", 25 none, 8 infinitely many |
| 2,400 random systems made round a known point | No false "No Solution", no list called complete that missed the point. 8 lines were flagged, see below |
| 9 linear systems, 2 to 6 unknowns, against Casio's Simultaneous | The same answers |
| Memory checkers (ASan, UBSan) on the 171 and 150 random ones | No reports. One of the 150 lists a point where √T isn't defined, see "What to know" |
| 322 of these systems, kept in `simanytest_cases.txt` | `simanytest` 350 of 350 |

The reference is scipy only; SymPy was not used here. The 8 flagged lines: 5 have a decimal of 17 places, which CG100+'s maths reader refuses (it did before this job). 3 have solutions with huge or tiny numbers, where the checking script's own rounding decides.

![](../shots/v210simany/exp.png) ![](../shots/v210simany/trig.png) ![](../shots/v210simany/three.png)

## Time, and AC

On the emulator, which has no caches and is not a real calculator's speed:

| System | Time to the answer |
|---|---|
| y=x+1, x²+y²=25 | 0.2 s |
| y=ln x, y=x-2 | 0.3 s |
| sin x+sin y=1, cos x+cos y=1 | 3.6 s |
| x²y+y³=5, x³-xy²=2 | 4.1 s |
| ln x+y²+z=4, xy+z²=3, x+sin y-z=1 | 12.1 s |

AC in the last two: Break on the screen 52 to 77 ms later.

## Also fixed

The exact way could give a solution whose other letter isn't real (y=√(-4)). Those are dropped now.

## What to know

- The maths reader simplifies as it reads. x/x becomes 1 and √T-√T becomes 0, so a point where the original isn't defined can be listed. (x²-1)/(x-1)=2 is handled: No Solution.
- Six recorded screens in `tpl1test`, two in `pfix4test` and four rows in `opt1test` were recorded again. Compared with main's, only the entry's name differs.
- Sizes after the merge: CGOS.g3a 1,999,248 bytes (limit 2,097,152), CGMATHS.CGP 916,288. Against the last branch merged into main before this, that is 108 bytes more in the core and 17,272 (1.9 %) more in the maths part.
- The calculator build has 0 errors.

## The rest

- Inbox: one note, on not starting full runs until 2.0.0 is out. Followed.
- Branches in other repositories: none.
- For Criftal: only the entry's new name in two lists the Edexcel search test reads. Nothing found wrong in their parts.
- For a real calculator: three lines in the device checklist.
