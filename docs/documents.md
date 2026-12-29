# Documents: notes that are worked out

A document is an ordinary note: a `.md` file in **Database > My files** (docs/cudb.md has what Markdown looks like there). A line that starts
with `= ` is a formula. CG100+ shows it as maths and works it out; change a number and every line that needs it follows.

A note whose `= ` lines all stand right under a line with an = in it (`y = (x+1)^2`, then `= x^2+2x+1`) is somebody's own working: it opens as a
note, and TOOLS, Edit makes it a document.

Answers are not in the file. A line nobody changed stays byte for byte as it was, so a file can go to a computer, be edited there in any
text editor, and come back. Without the part `CGDOCS.CGP` My files shows the same file as text.

## On the calculator

- **Make one:** My files, TOOLS, New Document: blank, one of three examples, a CAS page, or Check My Working. Or in Calculate: TOOLS, Copy to Document.
- **UP, DOWN** go from line to line. **EXE** changes the line. Typing puts a new line of maths under it; on a plain number it changes the number.
- **LEFT, RIGHT** move a slider, else a page. **OK** opens a graph over the whole screen, or follows a link. **DEL** deletes the line.
- **TOOLS:** Insert, Answer (decimal, figures, places), From, To, Step, Edit as Text, Move Line, Delete Line, Headings, Find, Angle, Page (what kind it is), Undo.
- It is saved by itself: when the page is left, when the calculator goes off, when HOME is pressed. If the storage is full it says so and asks.

## The lines

| line | what it is |
|---|---|
| `= 2*3 + 1` | a sum and its answer |
| `= v = u + a*t` | v has this value from here on |
| `= u = 5 from 0 to 20 step 1` | a number with a slider |
| `= f(x) = x^2 - 3` | a function |
| `= solve x^2 = 2x + 3` | an equation; `for t` names the letter, `from 0 to 10` keeps the answers between the two |
| `= graph f(x), 2x+1 from -5 to 5` | a graph, at most four functions |
| `= table f(x) from 0 to 5 step 1` | a table of values |
| `= if p < 0.05: Reject H0. \| Do not reject H0.` | one of two texts |
| `= degrees`, `= radians` | the angle unit of the document; degrees if no line says |
| `= letters` | a CAS page (below) |
| `= check` | a page that checks your working (below) |
| `![Set-up](Photo.png)` | a picture of My files |
| `[Forces](Forces.md)`, `[Results](#Results)` | a link to another document, to a heading of this one |

Behind a sum, a value or an equation: `to 3 sf`, `to 2 dp`, `as decimal`. Only what is shown is rounded; other lines go on with the full number.

**Names** are a letter, or a letter with a number (`V1`, `x2`). A capital is the same as a small letter; e and i are the numbers.
A name means the nearest line above that gives it a value, and if there is none the first one below. **Ans** is the answer of the nearest line above.

**Formulas:** `+ - * / ^`, brackets, `sqrt( )`, `abs( )`, `sin( )` ... `ln( )`, `log( )`, `log(2,8)`, `root(3,8)`, `frac(1,2)`, `mixed(1,2,3)`,
`int(f,0,1)`, `diff(f,2)` (the slope at 2), `diffat(f,A)` (at a letter), `sum(f,K,1,10)`, `pi`, `theta`, `nCr`, and the Catalog's functions by name, such as `BinomialCD(3,10,0.5)`.
A character with no name here is written as its number, `{E647}`.

**What it says when it can't:** `x has no value here`, `Circular: p needs q needs p`, `x has more than one value`, `g( isn't defined above`.
Nothing is ever worked out with an old or a guessed value.

**How much:** 64 KB a document, 1000 characters a line, 100 rows a table, 8 answers of an equation on the page (more: it says so).
An equation with sin, cos or tan has answers in every turn: without from and to it looks at one turn and says which.

## A CAS page: letters stay letters

With the line `= letters` (TOOLS, Page) the page is exact. A letter without a value stays a letter: `= (a+b)^2 - a^2` gives `2ab + b^2`.

- The page is read downwards: a name has the value given above it, and nothing below changes a line above.
- An equation is solved for x, or for the letter after `for`; the other letters stay in the answer. It doesn't give x a value.
- An inequality is solved. `diff(f,x)`, `integrate(f,x)`, `factor( )`, `expand( )` and Calculate's other commands work, in radians.
- A graph, a table and an if need numbers: every letter but x has to have a value.

## The CAS app: Calculate's screen, where letters stay letters

HOME's CAS icon (off by default, Experimental) is not a page. It is Calculate's own screen (`calc.c`, `cas_on`): its line, cursor, history, AC, UP, Ans, FORMAT, TOOLS and errors.
`calc_cas()` puts Calculate's lines, letters and Ans aside, runs the same loop, and puts them back. What is different is in one block of `calc.c`, "the CAS app", and in `cw_calc.c`:

- Plain sums of numbers go to Calculate's own evaluator, at once, without giac. Everything else goes to `cwd_line`.
- `A=5`, `5→A`, `A:=5` give a letter a value, `f(x)=x^2` makes a function. VARIABLE shows them, and clears them. A bare equation is solved for x, or for its one letter.
- After `x=2 or x=3` Ans is both: `Ans+1` is worked out for each.
- A command typed letter by letter becomes the command at its bracket: `integrate(` is ∫. In a sign's box "," is the next box and ")" is past it.
- CATALOG has the sums by task, SHIFT CATALOG all commands. Always radians; 30° is typed as such. There are no tabs, and no Angle in SETTINGS.
- What was typed is kept with Calculate's variables (`vars.c`, T_CAS). The CAS pages people have from before are in TOOLS, CAS Pages.

How a command is drawn: `math2d.h` has the signs (`IT_LIM`, `M2_INT` ...); `casnames.c` has the names of all others as one item each, upright. **Files hold these numbers: a new name goes at the end.**
`v210castest.py` looks at every menu row and every command: its sign, or one word.

## The engine of a CAS page (for whoever works on it)

`cgos/src/doc_cas.h` is all of it. The page has the lines, names, functions, their order, circles, Ans, history, undo and saving.
The engine gets **one finished formula at a time**: values and functions are put in already, the letters left have no value. It keeps nothing
between two calls except what is assumed.

| function | |
|---|---|
| `dcas_begin` | before a page is worked out: nothing is assumed; or why there is no engine |
| `dcas_assume` | a line `= assume x > 0`: it holds for the lines below. When one changes, everything below is worked out again |
| `dcas_work` | one formula, or an equation and its letter: up to 8 answers in 2D maths, a line under them, or why there is none |
| `dcas_call` | where a command's name starts in a formula, and whether its second argument names a letter (then a value isn't put in for it) |

Three more came with the part `CGCAS.CGP`: `dcas_working` (Show Working), `dcas_decimal` (FORMAT) and `dcas_name` (a command's name in the file's text).

**Who answers.** `doc_cas.c` picks:

1. With `CGCAS.CGP` and `CGGIAC.CGP`: giac, by way of `cw_*.c`.
2. With `CGCAS.CGP` alone: CG100+'s own symbolic maths for a sum or an equation, the part's own answers for a command, then the other of the two. What
   nobody can do says `Needs giac: CGGIAC.CGP isn't here`.
3. With neither: CG100+'s own symbolic maths, as it was. A matrix is refused.

**The part** (`casapp.h` is what it offers): `cw_tree.c` reads a formula into a tree, writes it for giac, reads giac's answer back, and shows it as 2D maths. `cw_run.c`
asks giac and **checks every answer with numbers of its own**: a root is put into its equation, an integral is differentiated, a transform is compared with a
quick quadrature, an ODE's solution is put into the ODE. An answer that fails is not shown: the line says why there is none. `cw_names.c` has the commands, their arguments
and examples and the menus' rows; `cw_menu.c` the menus and the list; `cw_steps.c` Working for matrices and Laplace; `cw_doc.c` HOME's icon and the page's calls.

- A new command: a row in `cw_cmds` (with an example) and, if it belongs in a menu, one in `cw_items`; flags: `CM_VAR`, `CM_EQ`, `CM_FORM`, `CM_OWN` (`cw.h`). Then a sum of it in `v210castest.py`
  whose answer comes from SymPy.
- A new Working: in `cw_steps.c`, and only shown when its last line is the answer the page has. The test works each line out again.

**giac's memory of assumptions.** giac keeps what is assumed of a letter by the address of its name, so an old assumption can come back for another letter. A question that this could lead
astray starts giac afresh (4 ms) and tells it what is assumed; when a page is done giac is closed, so Calculate starts clean.

**Stopping.** AC ends any sum. giac also ends at 8 seconds for making an answer look nicer (the plain one is shown), at a minute for the sum itself, and when it goes too deep.

## A page that checks your working

With the line `= check` (TOOLS, Page) nothing is worked out: each formula is compared with the one above it, and the page says **Follows**, **Doesn't follow** or
**Can't tell**. The first wrong line has a red box and the reason under it: a value that shows it, the answer that was lost, the slip if it has a name
(a forgotten ±, no +c, a sign, an inequality not turned round). Found by the words "check working" too, as Check Many Lines.

| line | what it is |
|---|---|
| `= 2x = 8` | the next line of the working |
| `= x = 0, x = 5` or `= x = 0 or x = 5` | answers |
| `= derivative: 2x` | line above differentiated |
| `= integral: x^2 + C` | line above integrated |
| `= 2sin(x) = 1 from 0 to 360` | the question's range: for this line and those under it |
| `# Question 2` | a heading: a new question starts. Other words are only words |

- A letter is a letter, whatever stands on the page: `x = 3` gives x no value. Angles are in degrees unless a line says `= radians`.
- After a wrong line the next ones are still compared with the line above each: "Follows, from a wrong line".
- Squaring can add an answer: that follows, and the page says which was added. Leaving it out later is right; if it is still there at the end, the page says to try each answer.
- An answer left out because the story rules it out (a negative time) is lost as far as the equation goes, and the page says so. Write why beside it.

**For whoever works on it:** `check_page()` in `doc_calc.c` is the page; `chk.c` (`chk.h`, in `CGMATHS.CGP`) compares two lines, for Calculate's Check My Working as well.
It reads the lines by itself, not with the symbolic maths, which simplifies while it reads and would lose what is to be found. "Doesn't follow" is only said with a number that shows it, "Follows" only when nothing is left open.
`tests/v210check_pairs.txt` has pairs with their verdicts, `v210check_truth.py` works those out by another way.

A page of a further kind is made the same way: a line that switches it, like `= letters`, and its own function in `doc_calc.c`.
