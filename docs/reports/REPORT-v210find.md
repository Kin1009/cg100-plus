# REPORT v210find: "What can I do with this?" and one entry for each job

Branch v210find, for 2.1 (not 2.0.0). No other repo was touched, so there are no v210find branches elsewhere. Nothing was flashed, copied to
a calculator, pushed or published. Everything was run in the PC simulator, and the calculator build was made: **none of this was run on a
real calculator**.

## The plain version

1. **Calculate, TOOLS now starts with what fits what you typed.** Type x²-5x+6, press TOOLS: Factorise, Solve = 0, Complete the Square,
   Differentiate, Draw. The usual rows are below, with the number keys they always had.
2. **Two names for one thing are one now.** Trig Solve and Trig Equation, Area and Area Between, two Constant Acceleration, two Triangle, and
   Differential Equation twice in the search.
3. **20 question parts, typed in Calculate as printed: 9 of 49 marks before, 32 now.** How, and what it does not say, is in part 3.

**A better path for next time:** the list stops at one letter. e^(kx) and x³+3px²+q get no rows, and an inverse function has none either: that is
10 of the 17 marks still lost below. "Differentiate by x, k is a number" would be the next thing to build here.

## 1. The rows that fit (Calculate, TOOLS)

**What was wrong:** TOOLS showed the same rows whatever was typed (m×n, Delete Line, ...). A beginner had to know that a tool exists and what it is
called.

**What changed**

| Typed, or the answer on the screen | Rows, at most five |
|---|---|
| x²-5x+6 | Factorise, Solve = 0, Complete the Square, Differentiate, Draw |
| x²=9 | Solve, Draw |
| 9sin²x+sin 2x=8 | Solve, Trig Equation: From, To (the question's range), Draw |
| x²+y²=25 | Centre and Radius, dy/dx, Draw |
| (5x+1)/((x-1)(x+2)) | Partial Fractions, Solve = 0, Differentiate, Integrate, Draw |
| 360 | Prime Factors |
| a matrix | Determinant, Inverse (not when it has none), Transpose |
| a list | Mean, Standard Deviation, Median, Sum |
| a complex number | Modulus, Argument, Conjugate |
| an answer | what can be done with it; Show Working first when it has one |

- The heading is what was typed. On the usual rows it is "Tools" again.
- A row writes the command round the line and runs it, as if it had been typed. Nothing is worked out before a row is chosen.
- Draw puts the line in Graph&Table, switches the other graphs off, uses a row again that has it already, and moves the window so that roots,
  crossings, turning points and whole circles are seen. Zoom Previous goes back. A window that shows it all already stays.
- UP from the first row is the last row, and the number keys still belong to the usual rows.
- With the + off TOOLS is Casio's own.

**Three ways to decide what fits**, and why the third:

1. Ask the symbolic maths. Exact, but it is a part that takes a while to open the first time, on every TOOLS.
2. Look for patterns in the text. Fast, but (x-2)(x-3) and x²-5x+6 look nothing alike.
3. **A small reader of its own** (`fits.c`, in the core): it reads the line as one polynomial over another, with marks for sin, ln, a root and so on. It never
   calculates an answer, and when it is not sure it leaves the row out.

**How it was checked:** `v210findtest.py`, 835 checks.

- 130 typed lines, each with the rows a teacher would expect, written before the program was run on them. After the comparison thirteen of those lists were
  changed because the program's was the better one: (x-2)(x-3), (2+3x)⁵, √1+x, (1-2x)^½, x ln x, √x, x√x, √12 and five equations "= 0". Two lines
  were added later, from the question parts below.
- Every row offered was run. Where it can be, the answer is checked by putting numbers in: the derivative against the slope, the roots in the equation.
- costtest: TOOLS after an answer costs no more than its old baseline. One key got dearer: DOWN from the last fitting row to the first usual
  one, 640,000 instructions where a plain DOWN is 145,000, because the heading changes and the list is drawn again.
- The address and undefined-behaviour checkers were clean on this part's code. They were not run again on part 2.

## 2. One entry for each job

| Two before | One now | What it took over from the one that went |
|---|---|---|
| Trig Solve (Equation), Trig Equation (Solve a Question) | Trig Equation | roots in radians as numbers: 1.107148718, not (π-sin⁻¹(4/5))/2 |
| Area (Equation), Area Between (Solve a Question) | Area Between | the flat line through the curve at From and To, one end left empty, ln 4 kept as typed, 32ln 2 - 33/2 in that form |
| Constant Acceleration, in the Formula Solver and in Solve a Question | Solve a Question's | every given value on the Working's first line |
| Triangle, in the same two places | Solve a Question's | the same |
| Differential Equation, twice in the search | once in the search | |

- The rows in Equation and in the Formula Solver are still there, in their places. They open the same form as the search does.
- **Equation keeps its own First Order, Second Order and Two Equations list.** Solve a Question has rates and separable equations only, so
  sending that row there would have taken second order away. It is no longer in the search from HOME under the same name.
- **What was lost, on purpose:** Trig Solve wrote each root in both units, 60° (π/3 rad), to two places. Trig Equation gives them after each other,
  every digit, in the range's own unit. FORMAT no longer turns π/6 into a decimal there. A stored letter in To is refused, with the reason.
- The order of Area's fields is Curve, Line, From, To now (it was Curve, From, To, Line).
- The two old forms can't be opened any more, but their code is still in `x_eqx.c`: taking it out touches lines that other branches are changing.
  It can go once 2.1's branches are together.

Mistakes found on the way and mended before the commit: EXE stopped on "Line y=" when it is not used, so a beginner's From went in there; "equation of
the tan..." listed the trig form alone; Physics rows sank to the end of the search for "binding energy".

**How it was checked:** every list the search makes for 1,500 typed words was compared with main's. The only difference besides the merged names is that the
one letter T now also finds Area Between, last. All 228 quick suites were run on part 2, and those that differed were mended.

**Tests of the old screens** now check the new way there, with as many cases as before or more. These frames were recorded again, after looking at them:

- tpl1test, pfix3test, perf2test: the trig and area forms themselves
- homes3test, v110polishtest, inp2test: Equation's list has the new names, and its typing field sits in the new form
- opt1test, lettertest, worktest, edxsearchtest's list: the search shows one row where it had two; the Working starts with "(a) Find ..."

## 3. A beginner's route, 20 question parts

- **The parts:** drawn by a fixed random number from the AQA papers' list, out of the 60 parts whose short note begins with something Calculate could be
  asked (solve, factorise, differentiate, ...). Parts with no line to type were passed over, and the next one taken. So this is the kind of question the feature is
  for, not a whole paper.
- **The route, before and now:** type the printed line in Calculate, then EXE, then TOOLS and the row that has the question's word. This is not the route
  of REPORT-v200papers.md, which starts from the search. That search lists a fitting tool for 17 of the 20.
- **The marks** are for what stands on the screen or in its Working, by the paper's mark scheme. One agent played and marked it, with nobody checking.

| Part | Marks | Before | Now | |
|---|---|---|---|---|
| 7357/1 Jun24 Q13b quadratic factor | 2 | 0 | 2 | Factorise |
| 7357/1 Jun18 Q1 differentiate 1/x² | 1 | 0 | 1 | Differentiate |
| 7357/3 Nov20 Q4b(ii) where it meets the axis | 1 | 0 | 0 | x = 6, but the point (6, 0) is asked |
| 7357/1 Jun24 Q15a show it is 4cos θ - sec θ | 4 | 0 | 0 | no row simplifies it |
| 7357/1 Nov20 Q13a(i) inverse of (2x+3)/(x-2) | 3 | 0 | 0 | no row for an inverse |
| 7357/1 Jun18 Q4 inverse of e^(x-4), domain | 3 | 0 | 0 | the same |
| 7357/3 Jun19 Q7a partial fractions | 3 | 0 | 3 | Partial Fractions (the row was missing here: added) |
| 7357/1 Jun23 Q6 log equation, one root | 5 | 5 | 5 | EXE solved it before |
| 7357/1 Nov21 Q8b solve from 0 to 2π | 3 | 1 | 3 | Trig Equation: From, To |
| 7357/1 Jun18 Q12b factorise a cubic | 3 | 0 | 3 | Factorise |
| 7357/1 Nov20 Q8a least hours of darkness | 2 | 0 | 0 | |
| 7357/1 Jun19 Q16a differentiate e^-x(sin x + cos x) | 3 | 0 | 3 | Differentiate |
| 7357/2 Jun23 Q4a differentiate x²/8 + 4√x | 3 | 0 | 3 | Differentiate |
| 7357/2 Jun19 Q7b(i) turning point, letters p and q | 3 | 0 | 0 | a second letter: no rows |
| 7357/3 Jun24 Q4 differentiate x⁴ + 2^x | 2 | 0 | 2 | Differentiate |
| 7357/1 Jun19 Q2 differentiate e^(kx) | 1 | 0 | 0 | a second letter: no rows |
| 7357/3 Nov21 Q2 simplify | 1 | 1 | 1 | before, only because it is -2 for every x |
| 7357/2 Jun24 Q9a(i) expand (1+3x)^-1 | 2 | 0 | 2 | Binomial Expansion |
| 7357/2 Jun25 Q4 solve 5^(x-1) = 20 | 2 | 2 | 2 | EXE solved it before |
| 7357/2 Jun22 Q5c integrate | 2 | 0 | 2 | Integrate |
| **Together** | **49** | **9** | **32** | |

Playing it found two things that were then mended: (4x+3)/(x-1)² had no Partial Fractions row, and "Trig Equation: From, To" opened with the cursor on the
equation, so the first number typed replaced it.

## 4. The line on HOME that says CATALOG searches: not built

As asked, only [a picture of it](../shots/v210find/home-line-NOT-BUILT.png), put together by hand: "CATALOG: Search" at the right of the title bar, there until
the search has been opened three times. It takes no room from the icons. The search mark was taken off HOME on 21 December, so this one is for Sayer to
decide.

## Pictures

Nine screens each: six popups, a graph from Draw, the search with one Area row, the one Trig Equation form.
[Amber](../shots/v210find/rows-amber.png), [Femboy Dark](../shots/v210find/rows-femboy-dark.png), [OLED](../shots/v210find/rows-oled.png).

## For the merge

- Core: 1,956,224 bytes on top of main ce2e876f1, under 2 MiB. Slices 1 and 2 of this job added 19.7 KB to it, 340 bytes over what sizetest allows without a word, so
  `sizes.txt` was raised.
- costtest: 19 keys over its old baseline, 18 of them on main too. The other is the DOWN named in part 1.
- Hooks in shared files: `popup.c` (`popup_lead`, `popup_head`), `calc.c` (TOOLS), `catalog.c` (`SC_ASK`, `ask_rows`), `gt_func.c` and `gt_graph.c` (Draw).
- If frames conflict: take main's, run tpl1test, pfix3test, homes3test, lettertest, v110polishtest and opt1test, and record again only what they name.
- For a calculator: four lines in DEVICE-TODO.
- No inbox notes had arrived.
