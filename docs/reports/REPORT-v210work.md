# Complete Working, and "Why?" (v210work, for 2.1)

Branch `v210work`. On it since `b4c5ef03b`; it stays there until 2.0.0 is out. Nothing was run on a real calculator: all of this is
the simulator and the builds.

In short: Show Working now has the lines a teacher wants, for the everyday sums too, and OK on a line says in a sentence or two why it is
allowed. No setting, no new screen: it is the page that was there.

## (a) The table first

What was wrong: the Working jumped (3^x=20 went from "take ln" to x ln 3 = ln 20 in one line), or was one word ("Standard integral"), and
2x+3=11, 2x+1>x-3, factor( and expand( had none.

What changed: `cgos/tests/v210working_table.txt`, written before any code: 47 sums from GCSE and A-level with the lines wanted, in order.
Then the Working was made to say that. A linear equation or inequality is done a step a line, and "divide by -2, so the sign turns round".

![2x+3=11 in four themes](../shots/v210work/linear.png)

A quadratic says "One bracket must be 0", or "Square root of both sides" for x^2=4 (it was factorised).

![x^2-5x+6=0](../shots/v210work/quadratic.png)

Checked: `v210workingtest.py`, every sum of the table, 47 of 47.

## (b) Working where there was none

- Equation > Polynomial and Simultaneous: the same lines as solve( and simult( have.
- Casio's Rref(, Ref(, Det( and a matrix's inverse, typed alone on Calculate's line: each row operation with the matrix after it. Casio's
  answer stays the answer. The Working is kept only when its last matrix is that answer.
- factor(: two numbers that multiply and add, the middle term split, the factor theorem, prime factors. expand( and cancelling fractions too.

![Rref( with its row operations](../shots/v210work/rref.png)
![factor(2x^2+7x+3)](../shots/v210work/factor.png)

Also seen in `inverse.png` and `simultaneous.png`. An old fault went with it: "det≠0" was drawn as "det↓0".

Checked: `v210matrixtest.py`, 90 of 90: random matrices, the lines read from the screen, each row operation done again with fractions.

## (c) "Why?"

On a Working page OK lights a line, UP and DOWN light another, OK again says why. BACK puts the light out, BACK again leaves. A grey
"OK: Why?" at the top says so; it isn't there when no line has a reason. A line without a text of its own is passed over.

![Why, on a line of parts](../shots/v210work/parts-why.png)

The texts are one table, `cgos/src/cas_why.c`: the line's first words and the reason, for the most used lines. They are in
`cgos/tools/langlist.txt` for a translator. Until they are translated they are in English in every language.

Checked: `v210whytest.py`, 239 of 239: which reason a line gets, 33 lines that must not get a neighbour's, and that each fits the box.

## (d) Calculus in full

Chain rule with y in u, dy/du and the product put together; product and quotient rule with everything put in; each term of a sum on its
own line; substitution with x and dU/dx; parts with du/dx, and the second round of parts written out; partial fractions with the identity
and the x put in; trig quadratics factorised; logs with "the power comes to the front".

![x^2 e^x, by parts again](../shots/v210work/parts-again.png)

Checked: `v210worksweep.py`: 675 random sums, every line against the one before it, by the calculator's own verify( ) and by SymPy, which
knows nothing of it. Seeds 210 and 77: 675 of 675 both. About 2,150 lines a run, about 960 of them by verify( ), the rest by SymPy.

## Found by

SHIFT CATALOG: "working", "show working", "why", "steps" and "step by step" list one new row, Working TOOLS, which says where it is; it
is listed for those words only. "gauss" and "gaussian elimination" find Rref( (there was No Match). CG100+ Help has a short part, Working.

![Searching for why](../shots/v210work/search-why.png)

## What it replaces

The old lines, in the same place: "uv - ∫v(du/dx)dx, with v(du/dx)=..." is now the line with u and v put in, "Standard integral" is
"Add 1 to the power, divide by the new power" for a power, "Then match coefficients" is the identity. Other pages that show the Working
under an answer (Solve a Question, Area, Show That, the differential equations) have the longer lines too, so what is below them is
further down. With the + off nothing changes.

## Older tests changed

Every changed screen was compared with the build before, side by side, then recorded again. The reason is the same for all: the new lines,
the "OK: Why?" hint, or "TOOLS: Working" under an answer that had no Working. No suite has fewer checks.

- Recorded again: catalogtest, cqtest, homes2test, homes3test, homes4test, lettertest, onbtest, opt1test, pfix1test, pfix3test, pfix4test,
  toktest, tpl1test, ux2test, ux9test, v101indextest, v101worktest, worktest. In opt1test's searches one list changed ("steps" has the new row).
- Wording by hand: as2test, nov1fix3test, nov2fix2test, pfix1test.
- v101indextest reads the new lines of two formulas and has SymPy check both parts.

Two faults of this branch were found that way and mended: Solve a Question said the partial fractions' identity twice, and Show That wrote
fractions as (a)÷(b).

## Size

CGOS.g3a is 1,989,340 bytes with main merged (the limit is 2,097,152). The steps and the reasons are in CGMATHS.CGP, 920,200 bytes. All
files together are 28,468 bytes over `sizes.txt`, inside the 1 % it allows, so it was not written again.

## Merging later

New files: `cas_steps.c/.h`, `cas_why.c` and the four tests. In shared files the changes are small calls into them; the larger ones are in
`calc.c` (the page's light, and the matrix Working) and `cas_cmd.c`. `cas_steps.c` had to be added to the source lists of 13 test scripts
that build the CAS by themselves.

## Not done

- The Working in other languages: the texts are listed, not translated.
- A matrix sum longer than one command (Det(A)×2) has no Working.

No branches in other repositories.

## The last run

Full run not done, waits for 2.0.0.

The run of the touched suites on this tree (main merged, `v200subjsearch` in it) has every suite at its baseline but one: v200animtest, 199 of 204.
Five of its checks, one for each animation style, time a list's next row in the emulator: a step comes 17 ms after the one before, 16.7
are allowed. It repeats. It is where the code lies in the file, not what this branch does:

- this branch on main before `v200subjsearch`: 204 of 204; main with it, without this branch: 204 of 204
- this tree with 4,096 unused bytes added to calc.c: all 38 of the emulator's checks pass, these five too

The baseline was not lowered and no padding is left in. Whatever lands next moves the code again: look at this suite when the branch is
merged.

## Inbox

- 26 Dec 16:15 and 17:45, no `run.sh --touched` until 2.0.0 is out: read too late, at 17:52. Two such runs went on after the first note
  (until 17:07, and 17:17 to 17:52). After that only v200animtest was run, by name.
