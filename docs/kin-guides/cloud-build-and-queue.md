# Handoff: the queued features (27 December 2026)

`casio-latest` is the full version. Each queued feature is built on it, then gets a small PR of its own into the fork's `main` (base the fork, not upstream). Nothing of this
has run on a calculator. The queue has not been started.

## Build and test in the cloud (Linux)

    tools/get-toolchain.sh                      # ~/.local/share/cg100-toolchain
    apt-get install -y p7zip-full ccache; pip install sympy numpy pillow
    ./build.sh cgos; cgos/sim/build.sh          # also ./build.sh eactivity
    python3 cgos/sim/standin.py cgos/sim/build/standin.bin     # no OS image needed: export CG100_OS=$PWD/cgos/sim/build/standin.bin
    CG_CPUS=12 CG_SUITES=6 python3 cgos/tests/public.py run SUITE... --in-place --out /tmp/x.json

- Without 7z the core comes out 5 to 10 KB bigger and may not fit.
- `--in-place` in a separate git worktree avoids waiting for a build slot. With the defaults most of a 4-CPU machine stands idle.
- New words need lines in `cgos/lang/{fr,es,pt,it,nl}.tsv`.
- A file moved to a part goes in `LATE`/`PARTS` **and** the `n MATCHES` lists of `cgos/CMakeLists.txt` (else objcopy fails on LTO objects); `eactivity/CMakeLists.txt`
  has its own lists. Code in a part may not run at every key or from an interrupt.
- The simulator leaves out `recvproto.c`; so do `recurvalues.py` and `v1smalltest.py`.

## Room in the core

- `casio-latest`: CGOS.g3a 2,041,328 bytes, **55,824 left** of 2,097,152.
- The fork's `main` with Background pictures: 2,055,564 bytes, **41,588 left** (Hide Hidden Files, pull request 5, comes on top).
- Prob Sim left the core for that: `CGPROB.CGP`, 33 KB, copied with the other parts. How it was done, for the next time the core is full:
  - A whole app gives far more than its tables alone: 43 KB for Prob Sim, against 13 KB for its pictures. Recursion, Dyna Graph and Conic Graphs are apps like it, still in the core; not looked at yet.
  - The app's `x_run` stays in `apps.c` as `PART_READY(part, NULL) ? x_main() : GO_HOME`. What others use of it stays in the core: Prob Sim's generator (`probsim_rng.c`), and
    the busy icon's rows, which every app draws (now in `busy.c`).
  - A new part file also needs: `parts-info.json`, its title in `parts.c` (`part_ready_`), `partstest`, `noparttest`, `v200selftest`, the lists in `docs/ARCHITECTURE.md` and
    `docs/PARTS-FORMAT.md`, and the same pack in `eactivity/CMakeLists.txt`. The installer reads `parts.json`, so it finds the file by itself.

## Test sets below their record on casio-latest (not fixed)

Upstream 2.1 passes these; ours does not, so they are ours. Not bisected.

- `femboytest` 420 of 427 (record 421): HOME's splash line is not drawn; a heart sits between a lit Catalog row's name and value.
- `v103themetest` 112 of 118: the search popup (`pt_search_name`) keeps 250 pixels that are not the page in dark themes; "Database keys as the OS" differs.
- `v200langtexttest` 38 of 161 (record 43): names that no longer fit in other languages, first "CxHy from Gas Volumes  Chemistry" in search.

## Notes for the queue items

- **Vietnamese.** Kin wants it built without asking upstream. CG100+ already has its own choice: System > Language (`cgos/src/lang.c`, `lang_choose`, `SI_LANG`:
  1 follows the OS, 2+n is language n). Casio's OS has no Vietnamese, so a seventh language must be stored as 2+n and must not be written to the OS (`os_lang_set`).
  `LANG_COUNT` and `lang_names` are 6; `cgos/tools/langpack.py` `CODES` too. Words: `cgos/lang/*.tsv` and CG100+'s own table. Glyphs: `tools/mkchars.py` explains how CG100+
  draws letters CASIO has not (CASIO's letter plus an accent of ours, codes E8 21 to E8 FF); Vietnamese needs many such, with two marks on one letter, so check the free
  codes first. Kin named h.20142022.xyz (ClassWiz CW, F4 table) as a glyph source: check its licence before taking anything.
- **Installer apps on OS 2.00 / 2.20 for the 875** is in the queue for the installer thread's side, not here.
- A new app or big feature goes in a part of its own (`docs/ARCHITECTURE.md`, "how to add one").

## Not in the five small PRs (only on casio-latest, Kin to decide)

eActivity; flag and Femboy themes and the Nonbinary flag stack; Question's topics and pictures; password lock; Science and Periodic Table apps on HOME; CATALOG
constants and formulae; Memory long names and editor; Prime Factorization in FORMAT; menu order for International; greyed menu items; Python CATALOG on OS 02.00 and Python
1.29 pack; numbered menus, Geometry and Financial pages; add-ins on HOME; macOS build of the simulator and tests; build cache and CPU sharing; the mpm menu.
Simultaneous (every solution) needs no PR: upstream 2.1 has it.

## Learned while adding "Hide Hidden Files" (27 December)

- The simulator does not check file names; `lib/files.c` (`valid_path`) does. A file feature can pass every test in the simulator and be refused on the calculator, so test the name rule itself (memfilestest's `names` case).
- On `main`, CG100P.CFG has no value left for a new setting (the Background PR adds room). Use a spare bit, as `SI_OSSAVE` does, or settle that PR first.
- In Memory's explorer the list is read by `read_names()` in `cgos/src/explorer.c`; Casio's own Storage Memory (the + off) is `smem_tab()` in `memory.c`.

## Learned while adding the Main Memory explorer (28 December)

- `public.py run` with `crashhunt` takes about 25 minutes on a 4-CPU cloud machine: run it in the background, with no `tail` on the end, so nothing is lost at a time limit.
- The stand-in OS image has no glyph for the OS's small ×10 signs or the italic y: they are boxes in cloud pictures, not a bug.
- Main Memory entries open in `cgos/src/memview.c`. Its tests write `CG100P.VAR` themselves (`view()` in `memfilestest.py`), so no keys are needed to make lists or matrices.

## Learned while adding Vietnamese (28 December)

- A new two-byte character page (here E9) is not only the fonts: every place that steps over a two-byte character must know the lead byte, or it cuts a letter in half. Search `cgos/src` for `0xE5` and `0xe8`, and tests too (`cells()` in `v200charstest.py`).
- In the simulator, `lang_start(true)` takes the OS's language and overwrites the one you set. A language the OS has not (`SIM_LANG=vi`) needs `lang_start(false)`.
- The full public run needs `numpy` and `sympy` (`pip install numpy sympy`), or `wa1test` gets no score.
- To know whether a failing suite is yours, run the same suites in a worktree of the branch without your change and compare `results.json`.

## Learned while redoing Vietnamese (28 December)

- One English word is often two Vietnamese ones. `cgos/lang/vi.tsv` can say which: `Degree (@equation)` is the word in that app only, the plain line is for everywhere else. `(element 26)` is an element's name.
- To find what is still English, run any keys with `SIM_LANG=vi SIM_LANGMISS=file`: the file gets every text drawn without a translation. Replaying the science and Question suites that way found what reading the code did not.
- A text has to be looked up whole before it is wrapped. Science notes were cut first, so they were English in all six languages. The same for two-line messages, where one pattern swallowed both lines.
- A word can be right and still not fit: a form's label has 16 cells, a list row 18 letters, a heading 21. `v200langtexttest.py` with `ONLY=vi ROUTES=1` checks all of them in under a minute.
- Suites that draw pictures rewrite tracked files in `cgos/tests/*_frames`. After a run, never `git add -A` or `commit -a`: name the files. Pictures drawn with the real OS image must not go to GitHub.

## Python os and time (28 December 2026)

- The fork's `main` has newer upstream Python code than `casio-latest` (V210NUMPY: `time.monotonic` is already there). A small PR made by cherry-pick can conflict: regenerate `genhdr/` with `cgos/tools/mkmpy129.py`, don't merge it by hand.
- `mp_obj_get_array()` took only real tuples and lists; it now takes `localtime()` and namedtuples too.
- A test script in the Editor stops at 300 lines ("Invalid Data Size").

## Python .mpy files (28 December 2026)

- Make one on a computer: `pip install mpy-cross==1.29.0.post2`, then `mpy-cross mine.py`, no options. Any `mpy-cross` from 1.19 on makes version 6, which loads; native code is refused.
- MicroPython's own `.mpy` loader trusts the file. Ours (`cgos/mpy129/mpyload.c`) checks the bytecode first. After an update of MicroPython, look for new opcodes and tell its `step()`, then run `mpytest.py`.
- A sanitizer build of `pyharness129.c` prints nothing unless `ASAN_OPTIONS=detect_stack_use_after_return=0` is set. A test that only looks for errors then seems to pass, so look at one real output first.
- When testing an `.mpy`, keep the `.py` of that name in another folder: the `.py` goes first, and the `.mpy` is never tried.

## Equations in Graph&Table, and line widths (29 December 2026)

- Before building a feature, try it: upstream's Equation rows already drew any relation in x and y. Forty equations in one contact sheet (each a key list, run in the simulator) showed the real gaps in minutes: the Table, Trace and long texts.
- The y's of an equation at one x: `gt_eq_ys` in `cgos/src/gt_graph.c`. It rules out stretches of y with `ev_box`, so it misses nothing the boxes can read. `ev_box` reads lines up to 255 characters and 96 steps; a longer one is worked out point by point.
- The width of every smooth graph line is one line in `ln_begin` (`cgos/src/lines.c`). `GT_THIN` is also what Geometry and the figures draw with, so leave that one alone.
- After changing a width, `v200eqfasttest` needs its pictures recorded again. Build a second simulator with only the width changed and record from that (`--record`), with Casio's real font (`CG100_OS`), or the test proves nothing about the other changes.
- The first 11,927,552 bytes of the 875's dump work as `CG100_OS`: suites that say "image" pass with it. Keep it, and a simulator's pictures made with it, out of git.
- `public.py update` also tidies other suites' lines in `public.txt`. When a cherry-pick has left a line twice, mend it by hand.

## Hidden part files (29 December 2026)

- The parts are `.CG*.CGP`, hidden files. A shell or Python glob such as `CG*.CGP` skips them: write `.CG*.CGP`. GitHub's upload step also needs `include-hidden-files: true`.
- A test that builds names from `parts-info.json` or the old names fails after a rename, and the emulator suites do not run in the cloud. Search all of `cgos/tests` and `tools` for the old names, then run them on the Mac.
- Python on the calculator cannot open a name that starts with a dot.
- After a merge, look at the pictures under `cgos/tests` that a test run rewrote, and do not commit them.

## Merging a large upstream update (29 December 2026)

- 1,174 commits took one merge, not a rebase: first list what both sides changed, decide per feature which one stays (Kin's choices first), then solve files by that list.
- The fork's `main` after `casio-latest`: `git merge-tree --write-tree --merge-base=<casio-latest before> origin/main <casio-latest after>`. It leaves only what `main` never had as conflicts.
- Building and passing is not enough. Look for lines kept from both sides: `main.c` had the old way out before the new one, so SHIFT HOME ended in the add-in menu, and no test saw it because the simulator prints EXIT for both.
- Run a red suite in three checkouts (ours after, ours before, upstream) with the same image before touching it. That says at once whose it is.
- Without `CG100_OS` a suite run by hand fails almost everywhere. Export it in every shell.
- When everything stands still, look at who holds the places: `/proc/locks` against `~/.cache/.../slots` (`tools/cgcache.py stat` prints the folder). Three suites and a build waited for each other for ever; the build now goes on after 20 seconds.
- A long suite run copies the checkout first, so sources can be edited while it runs. A build beside it is slow; one at a time.
