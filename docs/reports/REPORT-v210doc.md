# v210doc: live documents, and the page that CAS works on

For 2.1. Nothing here was run on a real calculator: the simulator and the emulator with CASIO's OS only. What needs one is in the list for the device.

## What there is now

| asked for | what it does | checked |
|---|---|---|
| Lines of text and maths; change a number and what depends on it follows | Sums, values, functions, equations, graphs, tables, if-lines, sliders, pictures, links in one note. Only the lines that need the new number are worked out again | 40 random documents against a separate model in Python; every kind of line by hand-worked answers |
| Circles | `Circular: p needs q needs p` on each line of the circle; the rest goes on | circles of 1, 2 and more lines, through functions, below and above |
| Files in My files, plain format, saved safely | An ordinary `.md`; answers aren't stored; untouched lines stay byte for byte. Written beside the old file first, then renamed | power cut at each of the 8 writes: always the old or the new document. Full storage: said, and asked before leaving. 40 damaged files |
| Search | the title and words search of My files finds documents as it finds notes | its own suite |
| Reading | by line and by page, headings list, find, links between documents and to a heading | v210doctest; page down 12 ms in the emulator |
| Notes and documents are one thing | My files: a note with a live line or a link opens as a document, others as before with TOOLS, Edit. New Document there, Copy to Document in Calculate | v210doctest, noparttest |
| Three examples | motion with sliders, a hypothesis test in steps, a titration | their answers worked out separately in the test |
| 200 lines | opens in 186 ms, a number changed at the top: 71 ms for all 100 that need it, 199 KB on the PC (its addresses are twice as long) | v210docemutest, v210doctest |
| From the inbox, 25 Dec: documents and CAS are one worksheet, a switch "letters stay letters" | `= letters`: exact, a letter without a value stays one, functions and values belong to the page, equations with letters, Ans | 10 answers compared in numbers with ones worked out by hand, 13 checks of names, equations, inequalities, radians, the switch |
| The interface for v210cas, written down | docs/documents.md, last section; `cgos/src/doc_cas.h`, four functions | CG100+'s own symbolic maths runs behind it now, so a CAS page works without giac |

**A wrong answer found and mended on the way:** `solve sin(x)=0.5 from 0 to 720` listed 30 and 150 only, the first turn. It lists every root between the two numbers now.
Without from and to the page says which turn it looked at, and with more than eight answers that there are more.

**Two things the suites showed and that are mended:** TOOLS in an open note had Edit in Find's place, now it is the last row. And an old note with
its own working (`y = (x+1)^2`, under it `= x^2+2x+1`) would have opened as a document full of red lines; it stays a note.

Pictures: [Amber](../shots/v210doc/amber.png), [Femboy Dark](../shots/v210doc/femboy-dark.png), [OLED](../shots/v210doc/oled.png).

## The ways weighed

1. **A document is a Markdown note whose lines beginning with `= ` are worked out** (this one). One kind of file, one place, readable on any computer; without the part it is still a note.
   Costs: the maths has to become text and come back without loss. 20,000 random formulas do.
2. A binary file of strips, as CASIO's eActivity and Kin1009's pages. Drawing is simpler, but it is a second kind of thing beside notes, nothing else can read it, and one wrong byte can lose a page.
3. A spreadsheet with text in it. Dependencies are there already, but nobody writes notes in cells.

For the CAS page: the page puts names in and hands over one finished formula. The other way, telling the engine every definition, means two places that know what a name is, and they can disagree.

A part of its own (`CGDOCS.CGP`, about 40 KB). The core grew by the wrappers for files and the rows in two menus.

## Kin1009's eActivity

I read `eact.c` and `g4e.c` and did not run them. Built new, no code taken: lines there don't depend on each other, the file is binary, and it is an app beside My files.
The ideas are Kin1009's and good: maths templates inside a page, pictures and captures in it, going on after a damaged page, saving when the calculator pauses.

## What other suites had to learn

- Calculate's TOOLS has one row more. The 24 recorded screens of opt1test with that menu open have a shorter scroll bar; without the part they are the same as main's, pixel for pixel.
- My files' TOOLS has New Document as a fourth row: two recorded pictures, one list.
- latetest found that the name box kept a pointer into the part after it had gone. It forgets now (`popup_filename_done`).
- partstest and giacparttest looked up gint's memory table by a name that a text table has too, and read past its end: they take the right one, all of it and no more.
- sizes.txt: 43 KB for the new part, about 2 KB in the core.

## Not done

- **CASIO's `.g3e`** isn't read. The public descriptions cover the older G1E and G2E and list differences for the fx-CG; I found no full one and no file free to test with. My files says it can't open that kind.
- **Folders:** My files has none, so documents have none.
- `= assume x > 0` is read and passed on, but CG100+'s own engine can't assume: the line says so. It waits for v210cas's engine, as do matrices on a CAS page.
- A CAS page shows no Working yet.
- The new texts are in `langlist.txt` for a translator; until then documents are in English in the other languages.
- On a CAS page a function uses the values given above its own line, not later ones: `f(x) = x^2 + a`, then `a = 3`, leaves a in f(2).

## Notes of the inbox

25 Dec 12:15 (own file, clean interface, no second maths input), 12:19 (2.1; stays on its branch), 12:19 (one worksheet, the switch, the interface in docs/): all three done as written.
Branches in other repositories: none.
