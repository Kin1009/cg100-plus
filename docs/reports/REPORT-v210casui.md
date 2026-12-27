# v210casui: the CAS app is Calculate, with letters that stay letters

For 2.1. Nothing here was run on a real calculator: the simulator, and the emulator with CASIO's OS for memory and AC.

## The design, and why

The CAS app was a document page made up to look like an app. It is now **Calculate's own screen in a mode of its own**: the same line, cursor, history, answers on the right, scrolling, popups, AC, UP, Ans and FORMAT,
because it is the same code. Someone who knows Calculate has nothing to learn.

Three ways were weighed:

1. **Calculate's screen in a "letters stay letters" mode** (this one). Every key does what it does in Calculate without being written again, and a later change to Calculate reaches CAS too. The cost is that `calc.c` asks
   which mode it is in about forty places; most are one line. Calculate's lines, letters and Ans are put aside while CAS is open.
2. Dressing up the document page. History, AC, undo, Ans, errors, scrolling and FORMAT would each have been a copy of Calculate's, always a little off. That is how it got the way it was.
3. A copy of `calc.c`. Quick, and two screens to mend from then on.

v210cas had turned the first way down so that Calculate stays exactly CASIO's. That is kept by tests: with the + off, and in Calculate itself, every picture is as it was.

Pictures: [before](../shots/v210casui/before1.png), [before, 2](../shots/v210casui/before2.png); [after](../shots/v210casui/after1.png), [after, 2](../shots/v210casui/after2.png), each beside Calculate;
[the third pass](../shots/v210casui/after3.png); [the signs](../shots/v210casui/signs.png); [themes, large text, French](../shots/v210casui/themes.png).

## What was different from Calculate, and what became of it

| in the CAS app | now |
|---|---|
| Grey paragraphs at the top, "Letters stay letters" on every page | gone; an empty screen and a cursor |
| A blue bar beside the line | gone |
| Answers on the line's own row, lines set in from the edge | Calculate's places, to the pixel |
| Red words under a line that has no answer | Calculate's popup, with the reason: `Math ERROR`, `Undefined`. BACK or OK, and the cursor is where it went wrong |
| AC on an empty line did nothing | "Delete All?", as in Calculate. SHIFT BACK brings a cleared line back |
| `+1` on a new line was 1 | `Ans+1` |
| UP put the cursor in a line without showing it | the line or answer is picked out; OK types it again |
| TOOLS did nothing visible on a line | Calculate's, with Show Working |
| VARIABLE offered Vector, Matrix, List: none of them did anything here | the letters, those with a value first; Type It, Clear, Clear All |
| `limit(`, `integrate(`, `product(` were written out | lim, ∫, Π; see below |
| `x²-5x+6=0` had its answer beside it, cut when long | under it; long answers go over several rows, a wide matrix scrolls |
| A popup asked which page before the first sum | it opens where it was left |
| The status bar was not Calculate's | Calculate's, with CAS at its right end |

Kept different, because it helps: no tabs (Vector and Matrix are Calculate's; there is room for one more line); radians only, and SETTINGS has no Angle; answers of an equation read `x=2 or x=3`; an error says why;
two lines about a command's arguments while the cursor is in its bracket, gone after it.

## Commands

Every command there is, with its example and answer: [1](../shots/v210casui/commands-1.png), [2](../shots/v210casui/commands-2.png), [3](../shots/v210casui/commands-3.png) (144). With a sign of their own: integral, derivative (first to ninth),
limit (also from one side), sum, product, root, n-th root, fraction, power, matrix, log to a base, abs, factorial, nCr, nPr. All others are one upright word. It is the same from the keys, CATALOG, SHIFT CATALOG, a kept file, and typed letter by letter:
`integrate(` becomes ∫ at its bracket.

## Plain sums

9×9 goes to Calculate's evaluator and is 81 at once; giac isn't opened, and it works without CGGIAC.CGP. Fractions, roots and whole powers of numbers too.

## The second pass, as a new owner

Found and mended:

- `solve x²=4` without a bracket was s·o·l·v·e·x². Now: `solve needs its bracket: solve(`, and typing ( there makes it right.
- Limit, Sum and Product from the menu came with 0, 1 and n in their boxes: typing 0 gave 00, 10 gave 10n. The boxes are empty.
- SETTINGS said Degree while the bar said Rad.
- **`[-4,4]+1` was `[-4,5]`**: giac adds a number to the end of a list. A number and a list are refused; Ans of two solutions is worked out for each.
- In Working the d of dx was larger than its x. In LU's answer U was a small u when it began a row.
- "Equations Together" showed the example of a single equation.
- `u(x)=u(x-1)` was taken for a product.
- 6,600 random walks of 70 keys in a build that checks memory: no fault left. By hand, before them: `product(`, and typing into a menu's template, ended the app.

## A third pass, on the finished thing

By someone who had not built it, with first tries of their own, beside Calculate. [Before and after](../shots/v210casui/after3.png). Found and mended:

- **A command being typed was a jumble until its bracket**: `dEsolvE`, `sERIEs`, `IntEgRat` (E, I, R and X are kept capital, being variables). From the fourth letter on it is drawn as the name it spells.
  Only the drawing: `abcde` is still a product of five letters.
- **`ln(` typed as letters was l times n**, and `ln(-1` was answered with -ln. It is ln now.
- A long answer broke after `x=`. A row ends after "or" or a comma first, and a sign stays with what it belongs to.
- x³=2 was answered with 2 to the power 1/3; it is the cube root of 2, as in Calculate. ∛8÷24 stayed as it was typed: 1/12 now; ∛16 is 2∛2.
- **Complex Mode did nothing.** Real: √-4 is a Non-Real ERROR, as in Calculate, and it says which setting to change. a+bi: x²+1=0 has i and -i, in `solve(` too. r∠θ gives a+bi here.
- ln(-1) had "No answer that passed CG100+'s check", whatever the setting: the check took it for -iπ.
- √π Result off did nothing: √8 is 2.828427125 then, and FORMAT gives the root. Solutions keep their roots, as in Calculate.

280 more random walks through the changed code, in the build that checks memory: no fault.

Seen and left:

- x⁴=2 in a+bi writes one of its four solutions as -√(-√2). Right, but not how anybody writes it.
- Fix and Sci don't reach the decimals of a solution (x=2.828427125 in Fix 2). Calculate doesn't do it either.

## What people have saved

CAS pages open as before: TOOLS, CAS Pages, or My files. The app's lines, letters, functions and Ans are kept through HOME, an off, and an off in the middle of a line.

## Tests

- v210castest: 485 to 1350 (273 of them from the third pass: each command's name as it is spelled, roots, the settings, the rows of a long answer). The 93 that walked through the old screen were rewritten for the new one; new are the app line by line, its keys, and how each of the menus' rows and commands is drawn. The sums and their answers from SymPy are unchanged and all pass.
- latetest is 2664 with the CAS app's trips. It had a check that could not pass with documents and CAS off: CAS is off by default and it never switched it on. It does now, and goes through the app too.
- `sizes.txt` is updated: the core grew by 12 KB here (Calculate's CAS mode, the signs, the commands' names) and 17 KB with v210notes. What only CAS needs is in its part.
- v200caretemutest: one frame of seven came a panel refresh (16 ms) later with the typing cursor on. The frames themselves take what they took on main, to 0.1 ms; which one falls just past a refresh
  changes with where the linker puts things. The check leaves out one such frame, never two.
- Three new texts, in all five languages. `groups.txt` knows the language files now (partstest, which packs them): a new text asked for every slow suite.
- The core is 2,042,480 bytes (limit 2,097,152), about 13 KB of it from this job.

- `run.sh --touched` on the merged tree is the last step of this job, after this report was committed; the commit it ran on is the branch's last.

Merged with main of 27 Dec (94db37298, with v210notes: its item kind and the CAS's limit are side by side in `math2d.h`). The other 2.1 jobs that change CAS and documents were not on main then: whoever lands second keeps `cas_on` in `calc.c`, and gives a new CAS command a place at the end of `casnames.c`.

Not run: a real calculator. How long a sum takes there, and how the screen feels, are for the device list.

## Inbox

There were no notes.

## For Criftal

Nothing. No Edexcel, GCSE or science file was touched.
