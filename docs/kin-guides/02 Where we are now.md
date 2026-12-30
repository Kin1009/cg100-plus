# Where we are now

**This is the only status page. Update it, don't add another.** Last updated 30 December 2026, 08:30 (Vietnam).

## Upstream PRs: both open, waiting for pressure

- [CG100+ PR 203](https://github.com/PointOfPressure/cg100-plus/pull/203)
- [Casio Unlocked PR 5](https://github.com/PointOfPressure/casio-unlocked/pull/5)

## Commits

| What | Commit |
| --- | --- |
| cg100-plus `main` | `880fc508` |
| cg100-plus `casio-latest` | `be720090` |
| Upstream cg100-plus, merged up to | `b096f465` |
| casio-unlocked `main` (PR 5 is from this) | `44151a1` |
| Version in `cgos/parts-info.json` | 2.0.2.2 |

## Fixes of 30 December (in both branches)

The see-through top bar no longer slows every key, the busy ring no longer stays on HOME, Geometry sends less while idle, and a new text size in a long file takes half the time. Causes and test scores: `docs/reports/REPORT-fixes-dec30.md`. Not run on a real calculator.

Left: keys are still somewhat slower than pressure's version (what is drawn under the bar, the Question list's pictures), and some test pictures of screens we changed on purpose need recording again.

## Kin's 875

- The newer add-in menu was flashed on 29 December and CG100+ runs (page 19).
- A newer build is **ready and not yet installed**: `/Volumes/Code/casio-builds/os220-875/for-kin-613831424`. It needs only a CG100+ **Update** in USB Flash, **no OS write**. It is older than the last upstream merge and than the fixes of 30 December. Steps are at the end of page 19.

## Later

- `cu.bin` is the menu loader's new name for pressure's coming Casio Unlocked 2.1. Nothing changes until 2.1 is public; then the installer writes the same file as both `cu.bin` and `mpm.bin`, never puts an older menu over a newer one, and never lists a 2.1 file under "replaces" in `cgplus.json`.
- The third Screen Receiver speed test (12).
