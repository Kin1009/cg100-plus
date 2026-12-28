# 19 Memory that runs short

"Can't open Further Maths / Not enough memory", "Memory ERROR". Fixed on 28 December 2026 (`docs/reports/REPORT-memkeep.md` and `REPORT-v210parterr.md` on casio-latest). Not run on a calculator yet.

## How the memory works

- The parts (`CG*.CGP`), giac, Python, the pictures and everything from `malloc` share one heap of about 4 MB, called `_ld1`.
- A part stays open after its app closes, so that it opens fast the next time. A form of Further Maths needs three parts at once, 2.1 MB.
- When a request fails, `shut_one` in `cgos/src/parts.c` gives memory back, one thing at a time: idle parts, the screen kept behind popups, the animations' pictures, the Background picture, and last a
  finished script's memory. Then the request is tried again. This is the "garbage collector": C can't find unused memory by itself.

## When you add something that keeps memory

- More than about 20 KB, and only nice to have? Write `x_held()` (its bytes, 0 when it is in use now) and `x_give()` (free it, true when something was freed), and put them in `shut_one` and `parts_idle`.
- `x_give` can be called inside any `malloc`, also while your own code reads a file. Say "in use" while it does (`reading` in `backpic.c`).
- Take it back at HOME with `parts_spare_room`. A plain `malloc` there could throw a person's Python variables away.
- A line of maths that is kept for long: `m2_fit` it. Lines grow by doubling, so much of a kept one is empty.
- Data a person made is never given back.

## How to look for a leak

- `cgos/tests/memkeeptest.py` runs the same keys 1, 35 and 70 times over and counts what is held. Add your app's keys to it.
- For blocks that nobody points to: `SIM_OUT=build-asan cgos/sim/build.sh -fsanitize=address`, then run that simulator with `ASAN_OPTIONS=detect_leaks=1`.
- The simulator has no 4 MB limit. Only `partstest.py` (CASIO's OS in the emulator, so on the Mac) fills the real heap. Run it after any change to `parts.c`, `py_run.c`, `theme.c` or `menuanim.c`.

## Two traps met on the way

- Upstream made some changes only in its merge commits. After a cherry-pick, compare the file with upstream's too: here the line that took 246 KB for the variables of all parts would have stayed.
- Don't start `./build.sh` while test sets run in the same machine: both wait for the same CPU places. `CI=1 CG_SLOT=1 CG_CPU=1 CG_JOBS=1 ./build.sh cgos` doesn't wait.

## Version number

casio-latest is 2.0.2.1 (`cgos/parts-info.json`). The installer takes the online CG100+ when its version is the same or later, so ours has to stay above upstream's newest release: raise it when upstream releases.
