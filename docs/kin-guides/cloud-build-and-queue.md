# Cloud builds, and what each feature taught

The first part is a copy of `docs/HANDOFF-queue.md` on `casio-latest` (29 December). The repository's copy is the newer one if they differ.

`casio-latest` is the full version. Each queued feature is built on it, then gets a small PR of its own into the fork's `main` (base the fork, not upstream). Nothing of this
has run on a calculator.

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

- `casio-latest`: CGOS.g3a 1,264,568 bytes, **832,584 left** of 2,097,152; the fork's `main`: 1,233,392 (29 December, upstream's packed core).
- Since PR 42 `main` holds the same files as `casio-latest`, so its figure and the two-branch notes below are older than that.
- CASIO's own apps are a part, `.CGCASIO.CGP` (required). Prob Sim is in it, `.CGPROB.CGP` is gone. A new part also needs: `parts-info.json`, its title in `parts.c` (`part_ready_`),
  `partstest`, `noparttest`, `v200selftest`, the lists in `docs/ARCHITECTURE.md` and `docs/PARTS-FORMAT.md`, and the same pack in `eactivity/CMakeLists.txt`.

## Merging upstream again

- Last merged: 7bc82ce1e (29 December). What was kept of which side and why: `docs/reports/REPORT-upstream-dec29.md`.
- Keep out: every font of upstream's (`namefont.c`, `rfont*`, `readfont*`, `tex.c`, `texfont*`, `txfont*`, their tests and licences). Letters are CASIO's.
- For `main`, don't merge by hand a second time: `git merge-tree --write-tree --merge-base=<casio-latest before> origin/main <casio-latest after>` gives main plus upstream, with only
  the features that `main` lacks as conflicts (lock, eActivity, LaTeX, Question's categories, logos, themes).
- After a merge look for: a line kept from both sides (main.c had the old exit before the new one, so the new one never ran), a function twice in calc.c, a suite twice in
  `public.txt`/`baseline.txt`, a text twice in `cgos/lang/*.tsv`.
- Upstream's tests that go through HOME > Database > My files need `CATALOG 7 MINUS OK` here; part names have the dot; `{` `}` are SHIFT 6 and SHIFT multiply.
- eActivity-Reimagined's committed .g4e notes are from before the merge: `cgos/tools/allnotes.py` makes them again (1,806 pages now).

## Test sets below their record on casio-latest (not fixed)

With the OS image: `ux2test`, `ux9test` 44 of 55, `v101filestest` 107 of 112, `gcseboardtest` 283 of 285 (two frames of HOME).
All but the last were the same before the merge. What needs CASIO's OS in the emulator has not run since the merge.

## Notes for the queue items

- **Hide hidden files: done** (Storage Memory > Tools > Hide Hidden Files, on by default). `lib/files.c` now takes names that start with "." (the SDK's copy of
  `lib/` needs the same line). The choice is bit 8 of `SI_OSSAVE`: `main`'s CG100P.CFG has no value left for a new setting. The simulator does not check names as `lib/files.c` does, so test such things against `valid_path` (memfilestest's `names`).

- **Main Memory explorer: done** (`cgos/src/memview.c`; OK on a Main Memory entry, with the + on, read only). The stand-in image has no glyph for the OS's small "x10" signs or italic y, so they are boxes in cloud screenshots. Only Calculate's history, functions, variables, lists, matrices and setup are words; app state and Geometry drawings are hex.
- **Vietnamese: done, then redone on 28 December** (System > Language > Tiếng Việt; `CGLANGVI.CGP`; "Languages" in docs/ARCHITECTURE.md). Every text a
  user sees is translated now, by where it is used (`(@app)` lines); marks redrawn in every font. English on purpose: function and command names,
  Norm/Fix/Sci, statistics symbols, pseudocode, element names, sample documents, the exam sheets, the Periodic Table's legend (a picture of CASIO's),
  key names. To look for leftovers, replay a suite with `SIM_LANG=vi SIM_LANGMISS=file`. Not run on a calculator; The words have not been reviewed yet.
- **CASIO's letters everywhere: done** (`docs/reports/REPORT-casiofont.md`). Notes, results in lines, Help and the power-off name were in Inter (Smooth Text); that font, its
  setting and `CGFONT.CGP` are gone. New screens use `os_text` or `readtext.h`, never a font of their own. When upstream is merged, keep its Inter files out. Not run on a calculator.
- **Installer apps on OS 2.00 / 2.20 for the 875** is in the queue for the installer thread's side, not here.
- **More Python os and time: done** (`cgos/mpy129/modfiles.c`, `modtime_cg.h`; the + only, so OS 02.00 has it through the Python 1.29 pack and 1.29 has it too). os: chdir (open and os follow it, import does not), a real getcwd, replace, makedirs, walk, sync, stat by name, path.abspath and path.split. time: strftime, asctime, ctime, monotonic(_ns), perf_counter(_ns), localtime() by name (tm_year...). Not possible: file times (the storage keeps none), time zones, free space (no call for it). Not run on a calculator.
- **Python json: done** (`cgos/mpy129/pylib/json.py`, `cgos/mpy129/modjson.c`; the + only, so OS 02.00 and Python 1.29 have it too). MicroPython's own module was already on but took `[1 2]`, wrote `{1: 2}` and had no `indent` or `sort_keys`; it is replaced, at 12 bytes of core. Different from CPython: a str is bytes (`\uXXXX` above 255 reads as its UTF-8), dict order is not kept, decimals print to 16 figures, no `cls` / `JSONEncoder` / `JSONDecoder` / `parse_float` / `parse_int` / `parse_constant`. MicroPython's `dict` being unordered is why tests use `sort_keys`. The PC's Python words a trailing comma differently from 3.13 on, so no test has one. A new module of `pylib/` needs `tools/mkpylib.py` with 7z installed (else every module comes out bigger); in the cloud `apt-get update` comes before installing it. Not run on a calculator.
- **Python .mpy files: done** (`cgos/mpy129/mpyload.c`, in the `pyplus` part; the + only). MicroPython's own loader trusts the file, so ours checks every function's bytecode (a kind for each place of the stack, along every path) before it runs; with the check off, damaged files crash it at once. Run `mpytest.py` after any change to `py/vm.c`, `py/bc.h` or an update of MicroPython: a new opcode or a changed stack effect has to be told to `step()` too. Refused though valid: `async with` / `async for` files, which don't run from a .py either, and a class whose body sets `__class__` (MicroPython's compiler gives it a place of the stack that isn't its own). A sanitizer build of `pyharness129.c` needs `ASAN_OPTIONS=detect_stack_use_after_return=0`, or the interpreter prints nothing and every test seems to pass. File > Open runs an .mpy. Not run on a calculator.
- **"Not enough memory": done** (`docs/reports/REPORT-memkeep.md`; `memkeeptest`). Something new that keeps more than 20 KB when its app closes needs `x_held`/`x_give` in `shut_one`, `cgos/src/parts.c`.
  `partstest` passed in the emulator, 401 of 402 (the busy ring on HOME, which that emulator shows on CASIO's own HOME too).
- **Small menu fixes: done** (29 December). Python's CATALOG ends Symbol, All (so a suite that pressed `CATALOG 8` / `9` / `0` for All / os / time with the + on needs `7` / `8` for os / time and `CATALOG UP` for All). `{` `}` on SHIFT 6 and SHIFT x (the + only). Sci Constants and Formulae follow Unit Conversions in every country's Catalog. Main Memory entries are drawn as Memory's lists (`docs/shots/menufix/`). The "colour glitch" report was dropped on 29 December without a change. Full run without the OS image (29 December): the suites below their record are the ones listed above as red before, `femboytest` and `v103themetest`; `ourstest` catalog/python and three `cntrytest` checks fail only on the stand-in (59/59 and 13/13 with the image). The run needs SymPy and NumPy (`pip install sympy numpy`), or five suites stop early. Not run on a calculator.
- **Vietnamese mode and school pages: done** (29 December; `.CGVN.CGP`; "Vietnamese mode" in docs/ARCHITECTURE.md, test `vnschtest.py`). It is the language Tiếng Việt with the + on. Science and Toán show grades 9 to 12; the
  Periodic Table shows school masses and valencies. There is no separate Science add-in: there is one Science, the part that CG100+ opens (the installer ships `.CGVN.CGP` and takes an old `.CGVNSCI.g3a` off the calculator). Comp Sci's content for HSG Tin học is a later item.
  eActivity had stopped building after the Casio-letters and memory work (fixed: its part list, and `#pragma weak late_pyplus` in `py_run.c`). The pages have not been proofread. Not run on a calculator.
- **Version:** this branch is 2.0.2.1 (`cgos/parts-info.json`). The installer prefers the online CG100+ when that is the same or later, so raise ours when upstream releases something newer.
- **Graph&Table, any equation: done** (`docs/reports/REPORT-eqtable.md`). Upstream's engine (Equation rows) already drew them; it is the only one. New: the Table has a column for each y, Trace starts and jumps anywhere on the curve, equations up to about 500 characters. Graph lines are thicker (Normal 2.75 dots, `cgos/src/lines.c`), for every app that draws with them. `v200eqfasttest`'s pictures hold the line widths: after changing a width, record them from a build with only that change, with the real OS image. Not run on a calculator; the Table of an equation that isn't a quadratic in y is the one to time.
- **Notes as eActivity pages, LaTeX in eActivity: done** (`docs/reports/REPORT-eactnotes.md`; `cgos/tools/notes.py pages DIR`; `eactnotetest.py`). A note line is chunk 8 of `.g4e`, drawn by the Notes app's code. `latex.c`,
  `eact_note.c` and `eact.c` are only in `EACT.g3a` (the linker drops them from CGOS). Every other page to read is made into a `.g4e` too: `cgos/tools/allnotes.py OUT` (448 pages in folders;
  `allnotestest.py`); eActivity's list has folders. Not run on a calculator.
- **Missing parts and hidden names: done** (29 December; PR 19 brings it to main). Parts are `.CG*.CGP`; `part_path` (`cgos/src/parts.c`) opens whichever name carries this build's mark, so old names still work. What needs a part that isn't there is grey (`PART_THERE`, `OS_OFF_INK`, `POP_OFF`); HOME search and the Catalog leave a missing app's rows out. A shell or Python glob such as `CG*.CGP` skips the hidden files: write `.CG*.CGP` (GitHub's workflow needs `include-hidden-files` too). Python cannot open dot names, so the parts stay out of a script's reach. **Still to do:** the installer must write the new names and remove the old copies; run `cgos/tests/partstest.py` and the other emulator suites on the Mac. Not run on a calculator.
- **E-CON5: done** (29 December; `docs/ECON5.md`, `docs/reports/REPORT-econ5.md`, `econtest.py`; part `.CGECON.CGP`; PRs 27 and 29 on the fork's main). HOME DOWN x5 OK. A measurement keeps the screen on (`os_awake`). Not run on a calculator or an ESP32.
- A new app or big feature goes in a part of its own (`docs/ARCHITECTURE.md`, "how to add one").

## Not in the five small PRs (only on casio-latest, not decided yet)

eActivity; flag and Femboy themes and the Nonbinary flag stack; Question's topics and pictures; password lock; Science and Periodic Table apps on HOME; CATALOG
constants and formulae; Memory long names and editor; Prime Factorization in FORMAT; menu order for International; greyed menu items; Python CATALOG on OS 02.00 and Python
1.29 pack; numbered menus, Geometry and Financial pages; add-ins on HOME; macOS build of the simulator and tests; build cache and CPU sharing; the mpm menu.
Simultaneous (every solution) needs no PR: upstream 2.1 has it.
- **Computer Science C++ pages: done** (29 December; `cgos/notes/cpp/`, `cgos/tools/cpp_pages.py`, guide 22 on cg100-guides). 105 pages, pull request 20 on the fork's main. Vietnamese opens on them; other languages have a C++ Programming row. Search matches names and key words, not page text. The grade 12 / national topic choice follows the Ministry's 2025 specialised informatics draft; no teacher has checked the Vietnamese. Core room on casio-latest about 35 KB. Not run on a calculator.

# Lessons from each feature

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
