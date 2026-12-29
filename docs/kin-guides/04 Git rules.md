# Git rules

> **Changed since 24 December.** Work is pushed now. Branch from `casio-latest`. PRs inside Kin's forks may be merged by Claude; upstream PRs wait for Kin's go. On the Mac `origin` is upstream and `kin` is the fork. See [32](32%20Updating%20to%20upstream.md) and [33](33%20Pull%20requests.md). The safety rules (no force, no reset, no bare stash, nothing private) still hold.

> **Newer, 26 December 2026:** the work goes on in `/Volumes/Code/cg100-plus`, branch `casio-latest`, on the owner's newest code. CG100+ is `CGOS.g3a` plus files, not in flash. See [13 Porting to the newest upstream](13%20Porting%20to%20the%20newest%20upstream.md). Where this page says otherwise (`.work/combo`, `casio-combined`, sizes), that page is right.

## The rules

1. **No push and no pull request until Kin says so.** A yes covers only what it names.
2. **Leave pull request 149 as it is.** Later work goes in small new ones, one topic each.
3. **One branch for one job**, made from `casio-combined`.
4. **Commit small and often.** Each commit should build.
5. **Never use** `git reset --hard`, `git push --force`, `git clean`, or a bare `git stash` or `git stash pop`. The stash is shared by every worktree, so you could take someone else's work. Make a commit called `WIP: ...` instead.
6. **Look before you commit:** `git status`, then `git diff --staged`.
7. **Never commit** Casio's OS, fonts or dumps, build output, passwords, keys, or a real email address.
8. **Two people or tools never edit the same folder at once.** Give each its own worktree.

## A normal day, step by step

Make a new branch in its own folder. Change `my-fix` to your own short name:

```bash
git -C /Volumes/Code/cg100-plus worktree add .work/my-fix -b my-fix casio-combined
```

```bash
cd /Volumes/Code/cg100-plus/.work/my-fix
```

Check that commits use the private GitHub address and not a real email. It must end in `users.noreply.github.com`:

```bash
git config user.email
```

If it doesn't, copy the noreply address from GitHub > Settings > Emails and set it with `git config user.email "..."`.

Make the change, then look at it:

```bash
git status --short
```

Add only the files you meant to change, by name:

```bash
git add cgos/src/popup.c
```

```bash
git commit -m "Popups: the lit row reaches the right edge again"
```

Join finished work into the main line, after the tests pass:

```bash
git -C /Volumes/Code/cg100-plus/.work/combo merge --no-ff my-fix
```

## Commit messages

Say what changed for the person using the calculator, starting with the place.

- Good: `Equation: the Any list says Not Found when there is no answer`
- Bad: `fix stuff`, `update popup.c`

If an AI tool helped, keep its "Co-Authored-By" line, so the credit is honest.

## Getting the owner's newest changes

Fetching only downloads. It changes none of your files:

```bash
git -C /Volumes/Code/cg100-plus fetch origin main
```

See what is new:

```bash
git -C /Volumes/Code/cg100-plus log --oneline casio-combined..origin/main
```

Then merge it on a **new** branch, never straight into `casio-combined`:

1. Make a worktree as above, called for example `merge-jan`.
2. In it, run `git merge origin/main`.
3. For each conflict: **our style first, the owner's new features and fixes kept.** If you can't tell what a piece is for, stop and ask.
4. If it goes wrong, `git merge --abort` puts everything back.
5. Build, then run the tests, then merge the branch into `casio-combined`.

Settled already, so don't undo it in a merge:

- System is the owner's version, with our password page as its last row.
- There is no Database on HOME. Constants are in CATALOG, Periodic Table is an app, My Files is in eActivity.
- There is no grey "TOOLS: Working" row. Show Working itself stays.

## Pull requests (only after Kin's yes)

1. Check the owner's open pull requests first, so you don't repeat or clash with one: `gh pr list -R PointOfPressure/cg100-plus`.
2. Start from the owner's newest `main` and bring over only the one topic.
3. **Never push these branches as they are**, because Kin's real email is in their commits: `memory-files`, `python-129...`, `financial-cards`, `geometry-toolbox`, and the ones starting with `x-`. Check any branch before pushing:

```bash
git log --format='%ae %ce' origin/main..HEAD | tr ' ' '\n' | sort -u
```

Every address shown must be a noreply one.

4. Push the branch to **Kin's** copy: `git push -u kin my-fix`.
5. Write it in Kin's order: **the title first, then all the big changes, then the details.** Leave out any "Requested by" line. Fill in the headings of `.github/pull_request_template.md`.
6. Say what ran on a real calculator and what did not.
7. If `lib/` changed, say so: the same change has to go to the `cg100-sdk` repository too.
8. Add pictures of every screen that changed.
