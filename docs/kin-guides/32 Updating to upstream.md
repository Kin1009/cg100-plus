# 32 Updating to upstream's latest commit

Kin's standing ask (29 December): "make sure to occasionally update project to latest commit", and: after a stable checkpoint, when some tasks are fully done, update to upstream's latest commit. Also check **just before opening any PR upstream**.

Done twice on 29 December (1,174 commits, then 31). This is how.

## 0. Prepare

- Pick a quiet moment. Tell anyone else working on `casio-latest` not to push until you are done.
- Commands below are for a cloud clone (`origin` = Kin's fork). **On the Mac swap them: upstream is `origin`, the fork is `kin`.**

```bash
git remote add upstream https://github.com/PointOfPressure/cg100-plus   # once
git fetch upstream main && git fetch origin casio-latest main
git log --oneline origin/casio-latest..upstream/main      # what is new. Empty: stop, nothing to do
git diff --stat origin/casio-latest...upstream/main       # what it touches
```

Read the new commits' reports in upstream's `docs/reports/`. Where both sides built the same thing, decide which one stays before touching a file. Kin's order: **upstream's new features first, then ours, then their old ones.** Ask Kin when a choice would remove something Kin asked for.

## 1. Merge into casio-latest

```bash
git checkout -B update-upstream origin/casio-latest
git config merge.conflictStyle diff3          # also shows the lines before either side changed them
git merge upstream/main                       # a real merge. NEVER -X ours, never copy single files back
```

`-X ours` once threw away half of several features without a word.

### Conflicts to expect

| File | What happens |
| --- | --- |
| `cgos/src/parts.c`, `theme.c`, `topbar.c`, `py_run.c`, `subject.c` | Conflicted in the last merges |
| `cgos/CMakeLists.txt` | New parts. Copy each into `eactivity/CMakeLists.txt` too, or eActivity stops linking (`undefined reference to late_...`) |
| `cgos/tests/public.txt`, `baseline.txt` | Git keeps a set's line twice and the last one wins. Remove the double |
| `cgos/lang/*.tsv` | A text twice |
| Upstream's fonts | **Keep them out**: `namefont.c`, `rfont*`, `readfont*`, `tex.c`, `texfont*`, `txfont*`, their tests and licences. Letters here are Casio's |

### What is kept of which side

`docs/reports/REPORT-upstream-dec29.md` has the table. In short: upstream's top bar, Curves solver and power-off list; ours for Casio's letters, the lock, eActivity and LaTeX, Question's categories, themes, any equation in Graph&Table, Vietnamese, E-CON5, background pictures.

### Traps a clean merge hides

- A line kept from **both** sides: `main.c` had the old way out before the new one, so SHIFT HOME ended in the add-in menu and no test saw it.
- A function defined twice in `calc.c`.
- Our lines lost with no conflict: compare what was in our branch before the merge and is in neither parent's base nor the result.
- "Unused function" warnings in a file both sides changed usually mean a caller was lost.
- clang (the Mac) refuses a function inside a function, gcc allows it. Build the simulator on the Mac or with clang too.
- Upstream tests that go through HOME > Database > My files need `CATALOG 7 MINUS OK` here. Part names have the dot. `{` `}` are SHIFT 6 and SHIFT ×.
- A new text needs lines in `cgos/lang/{fr,es,pt,it,nl}.tsv` and `vi.tsv` (`python3 cgos/tools/langpack.py --check`, needs the real OS image).

## 2. Build and check

```bash
./build.sh cgos && ./build.sh eactivity && cgos/sim/build.sh
cgos/tests/run.sh --public          # or only the sets the merge touched, the full run on GitHub
```

- Set the version in `cgos/parts-info.json` **above upstream's newest release** (ours was 2.0.2.2 above their 2.0.2). The installer takes the online CG100+ when its version is the same or later, and Kin's version would be replaced by upstream's.
- Fix what got worse. A set that was red before the merge is not yours: see the list in `docs/HANDOFF-queue.md`.
- Try each of our own features by hand in the simulator. Upstream's tests can't notice that something of ours is gone.

## 3. PR into casio-latest

Push the branch and open a PR in the fork with base `casio-latest`. GitHub runs every set. Merge with a merge commit, never squash:

```bash
git push -u origin update-upstream
gh api repos/Kin1009/cg100-plus/pulls -f title="Bring in upstream's newest work" -f head=update-upstream -f base=casio-latest -f body="..."
gh api -X PUT repos/Kin1009/cg100-plus/pulls/NUMBER/merge -f merge_method=merge
```

## 4. Bring main up too

`main` is what goes upstream. Don't solve the same conflicts by hand a second time:

```bash
git fetch origin casio-latest main
git merge-tree --write-tree --merge-base=<casio-latest before the merge> origin/main origin/casio-latest
```

This gives a tree of main plus the upstream work, with conflicts only for what `main` never had. When Kin wants everything upstream (as on 29 December), merge `casio-latest` into a branch from `main`, take `casio-latest`'s side where they differ, then put back what only `main` had (last time: an E9 fix in `doc.c`, about 17 translated lines in each of 5 languages, a few doc and test lines). PR into `main`, wait for the check `result`, merge.

## 5. After

- eActivity's `.g4e` notes: after notes changed, `cgos/sim/build.sh` then `python3 cgos/tools/allnotes.py OUT` (and update eActivity-Reimagined).
- On the Mac: fetch, fast-forward `casio-latest`, run the emulator sets (`partstest.py` and the rest of `groups.txt`), and set `baseline.txt` from real counts.
- Repack the installer with the new build, if parts were added or removed ([34](34%20Installer%20and%20calculator.md)).
- Write the report `docs/reports/REPORT-upstream-DATE.md`: what was kept from which side and why. Update `docs/HANDOFF-queue.md` (on `casio-latest` only, not `main`) with the last merged commit, and page 02 here.

## The installer's upstream

The same shape, smaller:

```bash
cd casio-unlocked
git fetch https://github.com/PointOfPressure/casio-unlocked main
git log --oneline origin/main..FETCH_HEAD          # careful: see below
```

On 29 December `main` showed upstream's 2.0.3 and 2.0.4 as new because they are merged on `upstream-2.0.4`, not yet in `main`. Compare with that branch: `git log --oneline origin/upstream-2.0.4..FETCH_HEAD`. A merge there needs the self-test with the real payload on the Mac before it can be trusted.
