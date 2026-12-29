# Git rules

> **Changed since 24 December.** Work is pushed now. Branch from `casio-latest`. PRs inside Kin's forks may be merged by Claude; upstream PRs wait for Kin's go. On the Mac `origin` is upstream and `kin` is the fork. See [32](32%20Updating%20to%20upstream.md) and [33](33%20Pull%20requests.md). The safety rules (no force, no reset, no bare stash, nothing private) still hold.

## The rules

1. **Pushes and small PRs inside Kin's own forks are fine.** A PR to upstream (`PointOfPressure`) waits for Kin's go, and nothing touches the calculator without Kin.
2. **Each change goes into `casio-latest` and into `main`** ([33](33%20Pull%20requests.md)). No force push.
3. **One branch for one job**, made from `casio-latest`.
4. **Commit small and often.** Each commit should build.
5. **Never use** `git reset --hard`, `git push --force`, `git clean`, or a bare `git stash` or `git stash pop`. The stash is shared by every worktree, so you could take someone else's work. Make a commit called `WIP: ...` instead.
6. **Look before you commit:** `git status`, then `git diff --staged`.
7. **Never commit** Casio's OS, fonts or dumps, build output, passwords, keys, or a real email address.
8. **Two people or tools never edit the same folder at once.** Give each its own worktree.

## A normal day, step by step

Make a new branch in its own folder. Change `my-fix` to your own short name:

```bash
git -C /Volumes/Code/cg100-plus worktree add .work/my-fix -b my-fix casio-latest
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

When the tests pass, push it and open the PRs as in [33](33%20Pull%20requests.md).

## Commit messages

Say what changed for the person using the calculator, starting with the place.

- Good: `Equation: the Any list says Not Found when there is no answer`
- Bad: `fix stuff`, `update popup.c`

If an AI tool helped, keep its "Co-Authored-By" line, so the credit is honest.

## Getting upstream's newest changes

Follow [32 Updating to upstream](32%20Updating%20to%20upstream.md).

## Pull requests

Follow [33 Pull requests](33%20Pull%20requests.md). Pull request 149 and the branches named in older notes are history.
