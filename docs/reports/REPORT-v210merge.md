# REPORT v210merge: the finished 2.1 branches together

All nine are in, in the order asked: v210forms, v210simany, v210show, v210work, v210find (with v210doc and v210cas), v210de, v210units, v210check, v210numpy.
`main` is in too, up to 94db37298: the 2.0.1 crash fix and Notes. No branch was left out. **Nothing of this has run on a real calculator**: simulator and emulator only.

## A better path

**Everything together no longer fits a calculator without the 15 MB unlock.** Its storage holds 4,718,592 bytes (emulated OS 02.00). The core and all parts, without giac, languages
and the unfinished notes part, are 4,896,704. When it is nearly full, Calculate can't save its history any more. So 2.1 needs a choice before it is released:

- **Recommended:** the installer adds up the sizes and ticks by default only what fits: the core, A-level Maths and the subjects the owner takes. CGCAS.CGP and CGDOCS.CGP (140 KB) start unticked,
  because CAS is off by default anyway.
- The core has 19,772 bytes left of its 2 MiB, and these branches and Notes took 77 KB. The next bigger thing has to go in a part.

## What each branch adds

| branch | for someone who uses the calculator |
|---|---|
| v210forms | Nothing to see: one way for other code to fill in any form ([FORMS.md](../FORMS.md)) |
| v210simany | Equation > Simultaneous (Any): 2 to 6 equations of any kind, with every solution it finds |
| v210show | Show Me: the calculator presses the keys of an example itself, then it is your turn. In HOME's search and a question's TOOLS |
| v210work | Show Working has a line for each step, and OK on a line says why it is allowed |
| v210find | Calculate's TOOLS begins with what fits the line typed (Factorise, Solve = 0, Draw ...). One entry for each job where there were two |
| v210de | Slope Field and Phase Plane: differential equations drawn |
| v210units | Units in Calculate: 5[km/h] × 20[min]. Conversions, and a plain word when two units don't go together |
| v210check | Check My Working: does line 2 follow from line 1? It says which solution is lost, or which sign is wrong |
| v210numpy | numpy in Python, and scripts made for a NumWorks (kandinsky, ion) |

![What fits the line, and Check My Working: Amber, Femboy Dark, OLED](../shots/v210merge/themes.png)

## To decide

1. **What is ticked by default** (above).
2. **Checking many lines at once** is a document, and documents only show with CAS (Experimental) on. With it off there is Check My Working for two lines and nothing says there is more.
3. **FORMAT in Trig Equation** leaves π/6 as it is and gives no decimal. That is v210find's choice; before, it changed it.

## Mended while merging

- **Notes did nothing on the calculator build.** `parts.c` had room for 24 packs, and together there are 25. The last was taken for a piece of the core and never read. The simulator could not show
  it. Now there is room for 32, and a build with more stops.
- **"Why?" in every language.** It looked for the English sentence, so in French nothing opened. Each line now carries its reason's number.
- **Check My Working in the five languages.** It glued sentences from pieces; they are whole sentences now. On a page, "line 1" is "the line above" in each language.
- **Rows on a document's page** broke after é: the second half of its code was read as a new line.
- **TOOLS redrew the whole list** when the lit row left the rows that fit. Now only its title.
- "Check My Working" came up for "straight line graph" and "continuity correction". It doesn't now.
- **"Check Many Lines" came up in Calculate's search with CAS off**, and would have opened a document. It is only there with CAS on; `v210checktest` looks at every way to type it.

## What is different from the branches

- TOOLS in Calculate: Units, Copy to Document (only with CAS on), Check My Working, R Form, Show That, in this order. **The number keys of the last ones moved.**
- A question's TOOLS: Show Me, then Topic Notes.
- numpy's words in CATALOG have their line in the five languages. **No native speaker has read** any of the new translations. The documents' own words are still English in part.
- Identity Check is gone: Check My Working does it, and still finds the letters of an identity.

## Sizes

| bytes | main | with the nine | |
|---|---|---|---|
| CGOS.g3a (limit 2,097,152) | 2,012,076 | 2,077,380 | +65,304 |
| with its parts, no giac or languages | 4,610,036 | 4,921,744 | +311,708 |

**The installer must also send** CGSHOW.CGP (19 KB), CGDIFF.CGP (34 KB), CGUNITS.CGP (21 KB), CGNUMPY.CGP (45 KB). [PARTS-FORMAT.md](../PARTS-FORMAT.md) has them.

## Tests

- Suites ran after every merge, and `run.sh --touched` after the third and the sixth. The last `--touched` runs on the commit after this report: its result is in the job's last message.
- **Changed because of the size:** the self-test on OS 02.00 runs twice, each time without other parts (Further Maths; then CAS, documents, Slope Field and GCSE). Full, it rightly reports an error.
- **Slower:** the Memory app's second page takes 107 ms in the emulator, 92 on main. It asks for each part's file, about 4 ms each.
- `v200animtest` allows 17 ms between two steps of a list's row, not 16.7. The emulator's log has whole milliseconds, and one step reads 49 where main has 48: the same frame. The first and last
  steps are where main has them. A missed frame would read 33.
- `latetest` took the text "F=ma" for an address. Its addresses begin elsewhere now.
- `v210worksweep` had 33 sums it couldn't read once Check My Working had given ± a typed form. The Working was right; the test reads it now.

## Found, not mended

- **In a theme, the tab bar is the wrong way round in the five languages:** Setup is lit while Result is showing. It is on `main` too, so probably in 2.0.x. In English it is right.
- Old trig and area forms (X_TRIG, X_AREA) are still in the code, and nothing opens them.

## Inbox

One note: the cache crash fix (v201cache). It is in, and every mapped piece of memory goes through `cg_codemap_place()`. numpy's too: it is opened by the same code as every other part.
