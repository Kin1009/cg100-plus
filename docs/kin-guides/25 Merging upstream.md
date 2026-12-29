# Merging a large upstream update (29 December 2026)

- 1,174 commits took one merge, not a rebase: first list what both sides changed, decide per feature which one stays (Kin's choices first), then solve files by that list.
- The fork's `main` after `casio-latest`: `git merge-tree --write-tree --merge-base=<casio-latest before> origin/main <casio-latest after>`. It leaves only what `main` never had as conflicts.
- Building and passing is not enough. Look for lines kept from both sides: `main.c` had the old way out before the new one, so SHIFT HOME ended in the add-in menu, and no test saw it because the simulator prints EXIT for both.
- Run a red suite in three checkouts (ours after, ours before, upstream) with the same image before touching it. That says at once whose it is.
- Without `CG100_OS` a suite run by hand fails almost everywhere. Export it in every shell.
- When everything stands still, look at who holds the places: `/proc/locks` against `~/.cache/.../slots` (`tools/cgcache.py stat` prints the folder). Three suites and a build waited for each other for ever; the build now goes on after 20 seconds.
- A long suite run copies the checkout first, so sources can be edited while it runs. A build beside it is slow; one at a time.
