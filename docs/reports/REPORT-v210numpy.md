# v210numpy: numpy in the Python app, and scripts made for a NumWorks

For 2.1, not 2.0.0 (Sayer's note of 25 Dec): this stays on the branch `v210numpy` until 2.0.0 is cut. No branches in other repositories.

A script can `import numpy as np` with the + on. It is numpy as NumWorks has it, with `linalg.solve`, it prints as numpy on a computer does, and
Casio's own `matplotlib.pyplot` takes its arrays. NumWorks' own two modules, `kandinsky` and `ion`, are there too. What is there, with examples: [PYTHON.md](../PYTHON.md).

## Notes acted on

- **"your job is 2.1"**: nothing here is in 2.0.0.
- **"much smaller ... No scipy, no eig, no qr, no random module beyond rand / randint"**: the first version had all of that (138 words, 88 KB; commit e1ce1f853 has it, tested). It was
  cut to the list in the note: 103 functions went, the file is 45 KB. Kept beside the list, since NumWorks has them or masks need them: `logspace` `full` `diag` `trace` `flip` `roll`
  `where` `nonzero` `clip` `median` `var` `prod` `any` `all` `diff` `argsort` `cross` `interp` `trapezoid`.
- **"If time is left: kandinsky and ion"**: done, below.

## numpy

**What was wrong:** `import numpy` was an error, and PYTHON.md said it could never be there.

**What changed:** `cgos/numpy/`: arrays of up to four dimensions (whole numbers, decimals, true and false, complex), slices, masks, broadcasting, sums along an axis, `@`, solve, inverse,
determinant, polyfit. It is a part of its own, `CGNUMPY.CGP`, read when a script imports it. Without the file the import is an error that says so.
CATALOG > numpy lists 86 words. TOOLS on a word shows what it does and an example, OK types the example.

| ways weighed | |
|---|---|
| **our own, written for this interpreter (chosen)** | prints and rounds as numpy does, the error messages are numpy's, AC and memory work as in the rest of the app; 45 KB in a file of its own |
| ulab, which NumWorks uses | about 16,000 lines to keep up with MicroPython 1.29; its arrays print and convert differently from numpy, so a school's script gives other text. Its size here was **not** measured |
| numpy in Python (`pylib/`) | smallest, but 10,000 sines in a Python loop already take 2.1 s against 1.4 s, and a 50 by 50 system would take far longer |

A part that is only used from inside another one is new (`PART_INSIDE`, [ARCHITECTURE.md](../ARCHITECTURE.md)): numpy uses 76 of the interpreter's functions and tables, and a stub for each function would have been in the core.

**How it was checked:**

- 631 expressions and 11 programs, run here and in numpy 2.5.5 on a PC, their printed text compared (`v210numpytest.py`). All agree except 27 expressions listed in
  `tests/v210numpy/known.txt`, each looked at: mostly shorter error messages. Eight differ in the 16th figure only and count as equal.
- The same 631 on the emulated calculator give the text the PC gives (`v210numpyemutest.py`), and a run with the address and undefined-behaviour checkers was clean.
- CATALOG: every word exists, every example runs. pyplot: a plot, scatter, bar and hist of arrays are the same picture as of lists, dot by dot.

| emulated calculator | |
|---|---|
| import | 0.13 s |
| a 50 by 50 system / the inverse | 0.6 s / 2.5 s |
| 10,000 sines | 1.4 s |
| a plot of 1000 points | 3.2 s |

## Scripts made for a NumWorks

**What changed:** `kandinsky` (`mpy129/modnumworks.c`, `src/py_nw.c`) draws on NumWorks' 320 by 222. Casio's drawing screen is only 192 high, so it uses the whole panel, black round it.
`ion.keydown()` has NumWorks' key names and numbers. `time.monotonic()` is new. Both modules have a list in CATALOG.

The shades of the colour names and the numbers of the keys were read from NumWorks' published source; no code was taken (its licence forbids that).

| ways weighed | |
|---|---|
| **the whole panel (chosen)** | everything a script draws is in view |
| Casio's 384 by 192 | the lowest 30 rows, where games have their paddle, would be cut off |
| scaled to fit | letters and one-dot lines would be unreadable |

**How it was checked:** colours, clipping, letters, keys, errors and themes in the simulator; in the emulator 100 moves of a square with a line of text within 2.5 s, a key held and let go, and AC.
**Not checked:** a script somebody else published. The test scripts are our own, and nothing was compared with a real NumWorks.

## Size

Against main built the same way: the core 3,784 bytes more, CGPYTHON.CGP 6,312 more (NumWorks' two modules, numpy's words, the hooks), and CGNUMPY.CGP is 45,152. After the last merge of main (8317e3a4f) the core is 1,951,956. HOME and Calculate run none of it.

## The last run

**Full run not done, waits for 2.0.0** (note of 26 Dec). An earlier `run.sh --touched`, before the last merge of main, had four suites to mend: two printed their score in a form score.py can't read
(v210numpytest, v210numpyemutest), critpythonfixtest counted CATALOG's lists from the end, and v200selftestemu's build with faults had no numpy in it. latetest never opened numpy either: now it does.
After that merge and the four builds, 19 suites run by name are all at baseline: those four, latetest, partstest, noparttest, groupstest, packstest, opt1test, v200selftest, v200langtest,
v200readingtest, critpythonemutest, py129test, py129libtest, py129safetest, pycmptest, v101pythontest. main has moved on since: merge it and build again before landing.

## What to know

- An array dropped by a script (`a = 0`) may keep its memory a little longer, because MicroPython takes an old number on its stack for a reference. It only shows with arrays near the whole
  1 MB (100,000 decimals). All of it is back when the script ends.
- Not on a real calculator yet. Everything above is the simulator and the emulator; what to try is in DEVICE-TODO.md.

## Pictures

CATALOG, its words, an example, the Shell, a best-fit line: [plain](../shots/v210numpy/plain.png), [Amber](../shots/v210numpy/amber.png), [Femboy Dark](../shots/v210numpy/femboy-dark.png),
[OLED](../shots/v210numpy/oled.png). A NumWorks script, plain and in the three themes: [numworks](../shots/v210numpy/numworks.png) (the picture is Casio's frame: the panel shows 3 more rows at the top and 5 at the bottom).
