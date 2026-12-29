# Pages of notes inside an app

Learnt making Computer Science's C++ pages (29 December 2026).

## Keep the words in a plain file, not in C
`cgos/notes/cpp/*.txt` holds each page. `cgos/tools/cpp_pages.py` writes `cs_cpp.c` from it. To change a page, edit the text file, run the tool,
then `cpp_pages.py --check`: it compiles and runs every example and says which line is too wide.

## What fits on the screen
- Code: 37 characters a line.
- A name in a list or a title: 18 characters, in both languages.

## A page is a tool with no form
Each page is a `cs_tool_t` with `nf` 0, like Facts to Learn. So lists, CATALOG's search, HOME's search and text size work with no new screen.
Only the names and key words go into the core (about 11 KB for 105 pages).

## Vietnamese
The pages carry their own Vietnamese in the part, so `CGLANGVI.CGP` does not grow. Only the names need a line in `vi.tsv`.

## Things that bit
- The simulator had room for 32 kept tables (`part_kept` in parts.c). It stops with "more tables than places". It is 64 now.
- `tests/public.py run --in-place` uses the simulator already built. Run `cgos/sim/build.sh` after every change, or you test the old one.
- HOME's last icon in Vietnamese is Toán, not Computer Science.
- New search key words can push another test's row down. Look at what the test typed before changing the test.
