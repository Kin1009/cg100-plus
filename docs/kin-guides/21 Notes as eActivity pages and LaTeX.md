# Notes as eActivity pages, and LaTeX

Written 29 December 2026. Everything here was tested in the PC simulator only, not on a calculator.

## What it is

Every note of the Notes app can be an eActivity page (`.g4e`). The Notes app itself is unchanged. eActivity has a tab **TOOLS > Study** with text and LaTeX, formulas, tables, drawings, code, a contents list and covered answers, so the same page can also be made by hand from an empty one.

## Make the pages

    cgos/sim/build.sh
    python3 cgos/tools/notes.py pages FOLDER

Copy the files into the folder `EACT` of the calculator's storage. Do it again when a note changes: nothing does it by itself. There are only two notes so far.

## How it works

- One line of a note is one piece of the file (type 8, `docs/g4e.md`). It holds the text as it is written, not a picture of it.
- The Notes app's own code draws it (`cudb_piece_...` in `cgos/src/cudb.c`). So a new kind of line or drawing goes into the Notes code once, and both apps have it.
- `cgos/src/latex.c` reads LaTeX into Casio's formulas and writes it back. To add a command: a line in its table `signs`, or a case in `command`. Then a line in `READ` of `cgos/tests/eactnotetest.py`.
- `cgos/src/eact_note.c` has the lists: symbols, LaTeX, kinds of line, and the 12 drawings to start from.
- None of this grows CG100+'s own file, except small changes in shared files. It is in `EACT.g3a`.

## The two repositories

Work in cg100-plus. eActivity-Reimagined is a copy: `tools/from-cg100-plus.sh ../cg100-plus` in it brings it in step and writes the commit into `FROM`. A change made only there is lost at the next copy.

## Traps

- `EACT.g3a` and `.CGEACT.CGP` must come from the same build.
- When a part (`.CGP`) is added to or removed from CG100+, `eactivity/CMakeLists.txt` has its own list. eActivity stopped building twice because of that. Build it too: `./build.sh eactivity`.
- An en dash, a minus and a hyphen look alike in Casio's font but are three signs. Keep the text as it was typed.
- One English word can need two translations: "Point" is a dot in Geometry and a bullet here. Take another English word ("Bullet Point") when `vi.tsv` has it already.
- In a merge, look at all the files of `cgos/lang` for `<<<<<<<` before the commit.
- Test by typing: a program that presses the keys for a whole note on an empty page found more mistakes than any other check.
