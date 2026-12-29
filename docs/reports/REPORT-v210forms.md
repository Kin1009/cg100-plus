# v210forms: one way to talk to a form

For 2.1. Practice, Show Me, Check, Send and own formulas can now use every form in CG100+ through one small interface, `cgos/src/formio.h`:
list the fields, set a value, solve, read the answers, read the Working. How to use it is one page: [FORMS.md](../FORMS.md).

**In short:** all four engines are behind it, and what comes through it is what the screen gives. Nothing a user sees changed, and nothing in CG100+ calls it yet.
The core grows by about 8.7 KB. **Nothing here has run on a real calculator.** **Full run not done, waits for 2.0.0.**

Pictures (Amber, Femboy Dark, OLED; they look as before, which is the point): [a form of each engine, filled](../shots/v210forms/forms.png),
[their results](../shots/v210forms/results.png).

## The ways considered, before building

| way | for | against |
|---|---|---|
| **One interface, an adapter at the end of each engine (chosen)** | uses the engine's own editor check and its own Execute, so its answers and refusals can't differ from the screen's; engines stay as they are, so merges are easy | four adapters to write; each has to put the student's own values back |
| One table of forms that all engines run from | least code in the end | a rewrite of four engines that work; every form could go wrong; collides with all work on forms |
| Press the keys and read the screen | no change to any engine | slow, draws, breaks with each layout, language and exam board; a text on a screen is not a number |

No wrong path was found on the way, so there is no "A better path" here.

## What was done

**1. The subjects' forms** (`sci_io.inc`). Was: only the screen could fill one in. Now: open, fields, set, solve, answers, lines. The adapter is in the core because `sci.c` is.

**2. Solve a Question and the Working tools** (`x_eqx_io.inc`), **the Formula Solver** (`x_formula_io.inc`), **Computer Science and Discrete** (`cs_io.inc`).
The same calls. These adapters are in the parts of their engines. One line in `x_mech.h` keeps the beams' "was ...: changed" memory out of it.

**3. Usual ranges for 60 maths types** (`x_usual.c`). Was: only the subjects' forms had them. Now all 55 A-level types of Solve a Question and five Working tools
have one line each. `fio_fill_usual(seed)` makes a question from it that can be solved; the same seed gives the same question.

**4. The test** `v210formstest`, in the list of suites (7434 checks, all pass), and `FORMIO_LOG`, which compares the form at the end of any simulator run with the same values through the interface.

**5. `latetest`** looked for "asks for its pack first" only in the .c file; it now reads a file's own .inc too.

## How it was checked

- **Every form of every engine** is listed, filled, solved and read, and compared with the screen: answers, lines of Working, the words of a refusal. 7434 of 7434.
- **The usual ranges:** 60 types with 60 seeds each, 3600 questions: all solved.
- **Forms filled in by the older suites**, about 14,200: all but a handful the same. What is left was looked at: a result the student had turned to a decimal with FORMAT (2), the
  same line in another notation (1), and a long sum that the form itself shortens to 8 digits (1; it is in FORMS.md). The others were the comparison's own handling of line ends and of raised digits, mended since.
  In one more log 111 of 2808 comparisons failed with "unseen": those I saw came from suites that run without the hooks that read the screen's text, so there was nothing to compare with. I did not go through all 111.
- **Not slower:** the same keys on main and here, in counted work: +0.05 % over 48 screens of the subjects and maths, +0.09 % over 32 of the others, the worst +0.4 %.
  `costtest` lists 18 keys slower than its baseline, the same 18 on main.
- **Nothing looks different:** 95 screens in three themes, main against this: 0 differ.
- **Suites by name, after the last merge of main:** eqtest, worktest, puttest, scitest, v200cstest, v200disctest, sizetest, v200langtexttest, v210formstest, formtest, latetest, partstest: none below its baseline.
  Before that merge also recurtest, v1solvetest, lettertest, scitabletest, imp2test, the four Further Maths suites, v200aqafmtest, v200paperstest.
- **Builds:** CG100+, with giac, the codemap test and hwbig: no errors, and no new warnings from these files.

## Limits

- **No form there:** Free Body (a drawing), Computer Science's pages of facts, the row in Discrete that only chooses a topic.
- **Transformation, Range, Inverse and Composite** open only when Graph & Table has a graph.
- **`fio_fill_usual` is for the 60 maths types.** The subjects' forms have ranges to read, but nothing makes a whole question for them yet; the Formula Solver, Computer Science and Discrete have no ranges.
- **Don't set `FORMIO_LOG` for suites that count what is unpacked or drawn** (latetest, v200langtexttest).

## Size and merging

| bytes | main | this |
|---|---|---|
| core `CGOS.g3a` | 2,012,076 (its sizes.txt) | 2,020,792 (76,360 left of 2 MiB) |

CGMATHS.CGP grew by about 8 KB, CGCS.CGP by 3 KB, CGDISC.CGP by under 1 KB. When the first feature uses all of it, about 1.4 KB more in the core and 3 KB in CGMATHS.CGP (tried in a throwaway build).
`sizes.txt` is main's, unchanged. Main was merged on 26 Dec (af5cbab78). New code is in files of its own; the engines got an `#include` at their end and a few small hooks. A merge
conflict will most likely be in `cgos/CMakeLists.txt`: keep main's lines and put `x_usual` beside `x_eqx` in all four. A new form added on main needs a line in `tests/v210forms_cases.py`; the test names it.

## Seen on the way, not changed

- **latetest on the newest main hides one failure** behind "better": "every pack was used by some of these". The packs `docs` and `casapp` are new and in none of its runs.
- **Formula Solver:** `draw_letter_rows` counts in the rows of the Working, which can move when "Working with First" adds terms. Found by reading, not reproduced; worth a look.
- **Formula Solver, Impact with a Wall:** the grey "TOOLS: Working" runs over the long title. The same on main.

**For Criftal:** where Edexcel or GCSE has its own rows for a type, there are no usual ranges (`xq_usual_rows` says so), so `fio_fill_usual` is false there. A line in `x_usual.c` would add them.

**North star:** no remarks: this adds no row, no key and no word, so the rule for new things was not tested by it. It counts for the features that use it.

**Inbox:** the note of 26 Dec 16:15 was followed: suites by name only, no full run. No branches in other repositories.
