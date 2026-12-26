# v210cas: CAS, exact maths with letters by task

For 2.1, on its branch until 2.0.0 is out. Nothing here was run on a real calculator: the simulator and the emulator with CASIO's OS only. What needs one is in the list for the device.

## What there is now

| asked for | what it does | checked |
|---|---|---|
| A HOME icon "CAS", off by default | System > CG100+ > CAS on HOME, found by the search of Settings. HOME's search finds CAS by "cas", "algebra", "laplace" and opens it with the icon off too. With the + off, or the setting off, HOME and every other screen are as they were | v210castest: HOME pixel for pixel; the lists for eigenvalues, matrix, integral and five more words have no CAS in them |
| The page | v210doc's: opening CAS makes a CAS page, or offers those there are. Exact, letters stay letters, FORMAT shows a line's decimal and back | key by key in v210castest; kept after an off in the middle of a line |
| Menus by task | CATALOG: Algebra, Solve, Calculus, Differential Equations, Transforms, Matrices and Vectors, Whole Numbers, Define and Assume. Each puts in a template with the cursor where the first number goes, and its arguments and an example below the page | every row typed, read back and answered |
| Everything giac knows | All Commands, or SHIFT CATALOG: a list searched by letters, each with its arguments and a one-line example; OK types the command, FORMAT the example | every example answered |
| Assume | `a>0`, `a<0`, `a≥0`, whole numbers, on a line of its own, for the lines below it | with and without: `sqrt(a^2)` is a or abs(a) |
| Show Working | CG100+'s own lines when it does the same sum with the same answer. New: row reduction, determinants, inverses, Laplace from the table | 86 Workings: each row step, each table line worked out again by SymPy |
| A graph, Calculate and back | a graph line on the page; TOOLS, Copy Answer, then SHIFT . in Calculate; Copy to Document in Calculate puts a line on the page | v210castest |
| AC, memory, time | AC ends a sum within half a second and the page is as it was. Out of memory, too long, too deep: one plain line under the sum | v210casemutest, in the emulator |
| Without CGGIAC.CGP | `Needs giac: CGGIAC.CGP isn't here` under what needs it; sums, equations, derivatives, factors and simple integrals still work | the same sums without the file |

Pictures: [Amber](../shots/v210cas/amber.png), [Femboy Dark](../shots/v210cas/femboy-dark.png), [OLED](../shots/v210cas/oled.png), [Light](../shots/v210cas/light.png).

## How a wrong answer is kept out

giac is asked, and then **CG100+ checks the answer with numbers of its own**: a root goes back into its equation, an integral is differentiated, a solution of a
differential equation is put into it, a transform is compared with a quadrature. What fails is not shown.

The test has 270 sums over all menus. Right answers come from SymPy or mpmath, never from giac: compared at random points, with extra ones where a CAS is commonly wrong (branches of roots and logs, abs,
improper integrals, a parameter whose sign matters, a matrix that can't be diagonalised, functions with no transform). All of them agree or say that there is no answer.

What that test found, all mended:

- **An answer could change with what was asked before.** giac keeps an assumption by the address of a name, so an old "a>0" came back for another letter. Now such a question starts giac afresh (4 ms).
  All questions in 24 different orders: no difference.
- `∫1/(2+cos x)` ended the simulator: giac's own simplify went round without end. There is a limit of time and of depth, and the plain answer is shown when the nicer form takes too long.
- `laplace(exp(t²/9))` was given an answer; it has none.
- Searching "eigenvalues" with GCSE Maths on opened CAS and not the Further Maths screen.
- `desolve(y'=2y,y)` said there was no solution. The one letter named is taken as the function now.

## Times in the emulator

| | seconds |
|---|---|
| x+x | 0.4 |
| a quadratic; an integral | 0.4; 0.6 |
| Laplace | 1.3 |
| a page of 10 lines, opened | 4.1 |
| a trig equation; a differential equation with sin | 6.6; 8.1 |
| Fourier series, 3 terms; 8 terms | 4; 17 |

giac used at most 300 KB in these.

## The ways weighed

1. **A part of its own behind v210doc's page** (this one). `CGCAS.CGP`, 91 KB, opened when a CAS page is; giac through the one function it already has. Without the part, or without giac, the same page still answers what CG100+'s own maths can.
   The core is 4.5 KB larger than main's, documents included; HOME and Calculate run the code they did.
2. CAS as a mode of Calculate. No new screen to learn, but every key there would have to ask which mode it is, and Calculate is what must stay exactly CASIO's.
3. The screens inside giac's program. Simple to call giac, but then our screens belong to its GPL-3 program, nothing works without its 3 MB, and it can't be tested in the simulator alone.

A worksheet of its own was begun and dropped for v210doc's page, as decided on 25 Dec. giac's licence notes are as v200giac left them: its code stays in its own file.

## Not done

- Not solved, and it says so: `sin(x)>0` and other inequalities with every turn in them; `fourier(1/(1+t²))`; `∫xⁿe^-x` with a letter n.
- An unknown small-letter name, `foo(3)`, is read as a product of letters, as Calculate does.
- No Working for: matrices with letters in them, a determinant larger than 3×3, eigenvalues, Laplace of t·sin(t), and for giac's other commands. It says "No Working for this one".
- The new texts are in `langlist.txt` for a translator.

## For other lanes

- Calculate asks giac too (`giac_fb.c`) without the fresh start above. Its answers are checked, so an old assumption can only lose an answer there, not make a wrong one.
- `latetest.py` reads each object file's names once: its first part takes a tenth of the processes.
- `v101settest`, `menunumtest`, `v200carettest` count one row and one value more.

## Inbox

- 25 Dec 12:15 and 12:19: no worksheet of my own; v210doc's page is used, and its branch is merged in here. The branch is not merged to main: 2.1.

## Branches in other repos

None.

## For Criftal

Nothing in Edexcel, GCSE or the sciences was touched. If a tool there wants an exact answer from giac: `giac_run()`, and check the answer with numbers before it is shown.
