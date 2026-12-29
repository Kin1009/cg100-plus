# Where we are now

**This is the only status page. Update it, don't add another.** Last updated 29 December 2026, 19:35 (Vietnam).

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

- **Port thread (Mac):** running the emulator sets on `55c0ae86` and fixing two things: a strip of the top bar in Notes, and the battery icon staying full under the see-through top bar. No PR yet.
- **Installer thread:** testing a build with CG100+ 2.0.2.2 and E-CON5 from `af67fcac`. It tests the installer only and **is not for flashing**. One more repack comes with the battery fix; that one is for Kin, with new steps on page 19.
- **Upstream PRs:** drafted, not opened (project files, `upstream-pr/`). [PR 43](https://github.com/Kin1009/cg100-plus/pull/43) takes the internal handoff note out of `main`. Links to upstream PRs: none yet.

## Waiting for Kin

- Flash the newer add-in menu image or not, and whether to keep Kin's own `mpm` look (19). Best with a build made after the upstream merge.
- The third Screen Receiver speed test (12).

## Next

1. Port thread's fixes into `casio-latest`, then `main`.
2. Installer self-test passes, then `upstream-2.0.4` into casio-unlocked `main`.
3. Check upstream once more, fill in the test results, open the two PRs.
4. Final installer build with the fixed CG100+.
