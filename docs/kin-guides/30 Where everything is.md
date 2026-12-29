# 30 Where everything is

> **Out of date (29 December).** Parts of the lower half are old: for branches and folders use [31 Setting up](31%20Setting%20up.md). `casio-combined` and `.work/combo` are finished with.

## The short answer

- **The project is in** `/Volumes/Code/cg100-plus`.
- **The full version is the branch** `casio-latest`. Start new work from there.
- **Online:** upstream is `https://github.com/PointOfPressure/cg100-plus` (called `origin` on the Mac). Kin's fork is `https://github.com/Kin1009/cg100-plus` (called `kin`).

Older notes that say the code is in `casio-unlocked` are out of date.

## What a "worktree" is

One git repository can have several folders open at once, each on its own branch. Those folders are worktrees. All of ours share the same history, so a commit in one can be used from another. Deleting a worktree folder by hand confuses git, so leave them alone unless you know what they are.

List them:

```bash
git -C /Volumes/Code/cg100-plus worktree list
```

Each job has its own folder under `.work/`; `git worktree list` says which branch each holds. `.work/combo`, `.work/next` and the others named in older notes are finished with.

**Never push the branch `casio-features`** (old, local only): its history has a private path in it. Branches called `backup-...` are safety copies. Leave them.

## Inside the code

| Path | What it is |
| --- | --- |
| `cgos/src/` | All the C code of CG100+ |
| `cgos/assets/` | Pictures. `cgos/assets/logos/` has our own logos |
| `cgos/tools/` | Small Python programs that turn pictures and tables into C |
| `cgos/sim/` | The simulator, which runs CG100+ on the Mac |
| `cgos/tests/` | The tests, and `baseline.txt` with the expected scores |
| `eactivity/` | eActivity, a second add-in (`EACT.g3a`) that uses the same code |
| `lib/` | The shared base for every add-in. `lib/cg.h` is its manual |
| `docs/` | `PLAN.md`, `DEVELOPING.md`, `THEMES.md`, `g4e.md`, and `reports/` |
| `AGENTS.md` | The owner's rules. Read it |

Where to look for a thing in `cgos/src/`:

| Thing | File |
| --- | --- |
| HOME | `home.c` |
| Popups and lists | `popup.c` |
| Colours and themes | `theme.c`, `theme.h` |
| Our logos | `logos.c`, `logos.h` |
| Screen sizes and shared functions | `os.h` |
| Cards | `cards.c`, `cards.h` |
| Calculate | `calc.c` |
| CATALOG | `catalog.c` (its table is made by `tools/mkcatalog.py`) |
| Solve a Question | `question.c`, `x_solve.c` |
| System | `sysapp.c`, `settings.c` |
| Password lock | `lock.c`, `lockui.c` |

## Other folders on the drive

| Folder | What it is |
| --- | --- |
| `/Volumes/Code/casio-builds` | Separate builds and studies, with their logs |
| `/Volumes/Code/casio-backups` | Older safety copies |
| `/Volumes/Code/casio-unlocked` | The Casio Unlocked installer. A different project |
| `/Volumes/Code/cg100-restore` | Kin's private program that restores an 875. A different project |
| `~/casio-probe-backup` | What repaired the calculator on 22 December. **Never change or delete it** |

## What must never be put online

- Casio's OS images, dumps and fonts, and the installer's `payload/` folder.
- `/Volumes/Code/API-KEYS.txt`, passwords, or a real email address.
- Build output: `*.g3a`, `build/`, `build-cg/`.

## Back it up

`casio-latest` and `main` are on GitHub. Old local branches and worktrees are only on this Mac. **A full backup is on the Desktop: `CG100+ backup 2026-12-24 (2).zip`**, with `HOW TO RESTORE.txt` inside. It was made on 24 December and doesn't have anything newer.

To make a quick new one, this command puts every branch of the main project in one file of about 80 MB, in under a minute. It does not hold the separate copies in `/Volumes/Code/casio-builds` (`financial-cards`, `geometry-toolbox`, `femboy-gay-themes`, the eActivity redesign) until their work is joined into `casio-latest`:

```bash
git -C /Volumes/Code/cg100-plus bundle create ~/Desktop/cg100-plus-backup.bundle --branches --tags
```

Check it:

```bash
git -C /Volumes/Code/cg100-plus bundle verify ~/Desktop/cg100-plus-backup.bundle
```

Keep the file somewhere private, such as a USB stick. Don't post it: it includes the local-only branches. It holds only committed work. To get everything back from it: `git clone -b casio-combined cg100-plus-backup.bundle cg100-plus`.
