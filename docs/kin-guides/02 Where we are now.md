# Where we are now

**This is the only status page. Update it, don't add another.** Last updated 29 December 2026, 19:25 (Vietnam).

## Commits

| What | Commit |
| --- | --- |
| cg100-plus `casio-latest` | `55c0ae86` (PR 41, upstream merged) |
| cg100-plus `main` | `45987a0f` (PR 42, the same files as casio-latest) |
| Upstream cg100-plus, merged up to | `2552702d` |
| casio-unlocked `main` | `0cb7e1f` |
| casio-unlocked `upstream-2.0.4` | `8590d6d`, not yet in `main` |
| Version in `cgos/parts-info.json` | 2.0.2.2 |

The Mac's `/Volumes/Code/cg100-plus` was at `682800c0`: fast-forward it first (31).

## Still moving

- The installer is being built and self-tested on the Mac from casio-latest `af67fcac` (older than the upstream merge).
- The port thread is testing two small fixes: a strip of the top bar left in Notes, and the battery read twice at a start. No PR yet.
- The two upstream PRs are **drafted, not opened** (project files, `upstream-pr/`). Test results still to be filled in. Links: none yet.
- `docs/HANDOFF-queue.md` is a working note and is now on `main`: decide whether to leave it out of the upstream PR.

## Waiting for Kin

- Flash the newer add-in menu image or not, and whether to keep Kin's own `mpm` look (19). Best with a build made after the upstream merge.
- The third Screen Receiver speed test (12).

## Next

1. The two small fixes, into `casio-latest` then `main`.
2. Installer self-test passes, then `upstream-2.0.4` into casio-unlocked `main`.
3. Check upstream once more, fill in the test results, open the two PRs.
4. On the Mac: the emulator sets on the merged build, then a new installer build.
