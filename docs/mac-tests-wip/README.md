# Unfinished: running the Linux-only tests on a Mac

Work in progress of 27 December 2026. Nothing here is used by the build or the tests yet.
The paths in the `edit_*.py` and `*_dev.py` files are those of Kin's Mac: change them first.

- `latetest.py`, `lt_dev.py`, `latemac.py`, `edit_late.py`: `cgos/tests/latetest.py` parts 2 and 3 on a Mac.
  `lt_dev.py` has a fix for the double symbol `os_list_end` that has not been run to the end.
- `crashcov.c`, `crashhunt.py`, `edit_crash.py`: `v200crashtest` on a Mac. 70 of 71 passed. The missing one was a real fault
  in `cas_tools.c`, fixed since in casio-latest; the test has not been run again.
- `sim.c`, `edit_sim.py`, `csim.sh`: instruction counts on macOS (`proc_pid_rusage`). `sim.c` is a changed copy of the simulator's.
- `flock.py`: stands in for `flock` in `run.sh`. In `run.sh`: `command -v flock >/dev/null || flock() { python3 flock.py "$@"; }`
- `v200animtest`, near line 599: its compiler call needs `-D_FORTIFY_SOURCE=0` on a Mac.
- About 12 checks of `opt1test` compare last digits that can't be the same on a Mac.

To do: prove that the ported tests can fail, keep the Linux versions working, then move the files into `cgos/`.
