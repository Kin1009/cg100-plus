# v210notes: notes for every subject: how they are written, shown, found and packed

For 2.1. A notes page is one text file a topic; this job made the format, the page, the drawings, the search and the files, and wrote one whole topic (Simple Harmonic
Motion). The notes themselves are written by other jobs in this format. **Nothing of it is in a release yet**: no installer is told of the part, no build makes the
subjects' files, and without the files not one row of CG100+ changes.

Pictures: `docs/shots/v210notes/` (light, Amber, Femboy Dark, OLED; the same nine screens each; home.png: the icon). The manual: `docs/NOTES.md`.

## A better path
- **Two rows with nearly the same name** in a form's TOOLS: "Notes" (its short page from 2.0) and "Topic Notes". When a subject's notes are complete the first can go into the second.

## What was made

| What | How | Checked |
|---|---|---|
| The format | Markdown of My files, plus `find:`, boards (`@ edexcel`), "given" and "learn" beside a formula, ticks and crosses, links to forms, questions and notes. A second board adds lines to a note, it has no copy | three jobs have written 150 notes in it |
| Drawings | Lines of text in the note: shapes, molecules' and circuits' lines, graphs, networks, trace tables. Steps with LEFT and RIGHT, sliders, a clock that moves them, the answers covered and brought back one by one | every command is in `cgos/notes/example.md`; every step differs from the one before |
| Maths, tables, code | Matrices, determinants, bars, dots, vectors, limits, subscripts; tables with a formula in a cell; code in letters of one width | `v210notestest` 3 and 4 |
| The check | `cgos/tools/notes.py check`: characters the calculator hasn't got, maths it can't read, what is wider than the page (without Full Screen too), links that lead nowhere, text outside a drawing. It makes a picture of every screen | each kind of mistake, one at a time |
| The files | `notes.py build`: one a subject, packed. 1.1 to 1.6 KB a topic with its index | sums, damaged and cut files: a message, never a stop |
| The lists | "Notes" first in a subject, the groups and topics in the board's own order; only the board that is chosen | two boards, two orders, a topic of one board |
| HOME's icon | "Notes", the last cell, behind the add-ins: no other icon moves. The subjects that are taken and have notes; one alone opens at once. Not there without notes. Off: System > CG100+ > Notes on HOME | `v210notestest` 8, and in the emulator |
| The search | HOME's, the subject's and the notes' own: any words of the question, other forms of them, slips, numbers of the specification. It opens the note at the section that has them | 38 phrases from questions with the notes of three subjects: 35 have the right topic first or second |
| The way back | A form that a note links to has TOOLS > Topic Notes; a link opens a form or a question type, BACK is the note where it was | `v210notestest` 5 and 6 |

## Mended on the way
- **Outlines beside their fills** when Full Screen is off: 6 pixels to the right. The simulator's runs all had it on. The emulator showed it; the check now looks at both widths.
- **A table's first column** was measured in thin letters and drawn in bold: a wrapped row was too low and ran into the next.
- **A stray line** from the page's corner, when a corner of a drawing lay exactly on the edge of what is drawn (`lines.c`, so a graph's line could have it too).
- **x²/2!** was drawn as x²/2, then "!". This was in My files too: `!` now belongs to what stands before it.
- A formula was the search's line for a note that begins with one. It takes the first line of words.

## What it costs
- The core: 12.3 KB more, 67.3 KB left of its 2 MiB. The part CGNOTES.CGP: 25 KB.
- HOME and Calculate: no difference (emulator and `costtest`). A letter in HOME's search with 110 topics: 0 to 10 ms more in the emulator (74 to 128 ms without). A topic opens in 101 ms
  there, a page with a drawing in 64 to 83. A real calculator is slower.

## Tests
- `v210notestest` (118): the only suite that runs when only notes change. `v210notesemutest` (9): the same pages in the emulator, times.
- `latetest` 2362 -> 2473: the notes and every other part take each other's place in memory. `partstest`, `noparttest`, `sizetest`, `costtest`, `v200selftest` at baseline.
- Three checks of other suites changed, because CG100+ has one part more:
  - `v101tlbtest` had 2048 pages as the most a table of the giac build can hold; the parts' addresses end higher now (0xD00 pages).
  - `v200selftestemu` on OS 02.00: all parts and CGNOTES.CGP fill its 4.7 MB of storage, and Calculate can't save its history. It now installs what an installer would, without the
    parts that are listed nowhere yet. **All parts of 2.1 together may not fit on an OS 02.00 calculator with files of its own.**
  - `v103perftest`, Memory, second page: 91.5 ms, was 81.5: its list of files has one more. With CGNOTES.CGP away it is as before.
- 300 random walks of 60 keys through the notes with the address and undefined-behaviour sanitizers: no fault.
- **Not run on a real calculator.** `run.sh --touched` is run last, on the commit that has this report.

## Not done
- **HOME's icons can't be moved, on `main` or on any 2.1 branch.** Notes can be hidden, as Question and CAS can, by its setting. When an order of one's own comes, it is one more kind of cell (`NOTES_CELL`, `home.c`).
- CATALOG does nothing in the short list of subjects behind HOME's icon; in each subject's list it is the search.
- `practise:` and `show:` links, and the numbers after a form's name, wait for the branches that bring Practise, Show Me and the forms' interface. The notes may have them already: they are left out
  when the files are made (`KINDS` and `link()` in `tools/notes.py`, `catalog_open_link` in `catalog.c`).
- Discrete has no "Notes" row of its own; its topics are Further Maths'.
- The self-test has no check for the notes, as there are no files to look at on a calculator yet.

## For the merge
- `catalog.c` (the search's rows), `cudb.c` (the page), `sci.c`, `cs.c`, `x_eqx.c` (TOOLS), `parts.c` (which files are there: up to 48 names) are also changed by other 2.1 branches.
- `lib/partsjson.py` knows `"listed": false` (a part that is built and tested but in no installer's list): the SDK's copy needs the same line.
- To put the notes in a release: take `"listed": false` out of `cgos/parts-info.json`, make the files in the build, and add them to `parts.json` with their subject.

## Notes from the inbox that were followed
The change of plan (format first, one topic, no maps), the format in `docs/NOTES.md` for outside writers, the short answer first, a notes-only change runs one suite; the requests of the three writing
jobs: code lines, bars, matrices, given and learn, wide formulas, links with signs in their names, `|` in text and cells, a stray dashed line, integrals in the manual, "p value", "ln", "show that" and "fully justify" in the search, z*, a colon in a definition's line, a warning for
a matrix under a fraction's line, for a raised capital and for a line of a drawing that is too long. The answer to question 1: an icon on HOME. Refused: a small raised θ (no such letter).
