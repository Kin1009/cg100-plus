# Where we are now

> **Newer, 26 December 2026:** the work goes on in `/Volumes/Code/cg100-plus`, branch `casio-latest`, on the owner's newest code. CG100+ is `CGOS.g3a` plus files, not in flash. See [13 Porting to the newest upstream](13%20Porting%20to%20the%20newest%20upstream.md). Where this page says otherwise (`.work/combo`, `casio-combined`, sizes), that page is right.

Written on 24 December 2026 (Saigon time). **[11 Progress and handoff](11%20Progress%20and%20handoff.md) is newer.** Use that page to carry on the work.

## The short answer

CG100+ with all our work is **finished on the Mac and works in the simulator**. It is on the branch `casio-combined`, in `/Volumes/Code/cg100-plus/.work/combo`. **This joined version has never run on a real calculator, and nothing newer than pull request 149 is online.**

## Three versions, not to be mixed up

| Version | Where | Tested on |
| --- | --- | --- |
| 1.1.0, 22 December | on Kin's calculator, by the last record | the calculator |
| Pull request 149 | GitHub, open | the simulator |
| `casio-combined` | only on this Mac | the simulator |

## What is in the newest one

- eActivity as its own add-in, with cards and live graphs in the page
- Financial with cards, and Geometry with a toolbox
- A password with a recovery code, and Link for USB
- Science (Chemistry and Biology) and Periodic Table on HOME
- Python with MicroPython 1.29, files and time
- Memory as a file explorer with a text editor
- Simultaneous > Any, and very large whole numbers
- Femboy Dark, our logos, numbers on every menu
- The owner's changes up to pull request 167

Size: `CGOS.g3a` was 3,601,572 bytes. The limit is 3,633,152, so about **31 KB is left**.

## Test scores

In the last run saved in that folder, 144 of the 161 test sets matched the expected score exactly, and 17 did not. Many sets can't pass fully on this Mac, because they need private pictures of Casio's real system or tools that only exist on Linux. The later check found nothing of ours left to fix. When a set falls short, run the same one in `.work/own` (the owner's code) before you blame a change.

## Waiting for Kin

These were not decided when this was written:

1. **Fixed place for CG100+ in the calculator's memory:** add it to the installer next? It works in the emulator only. On the calculator it needs its own yes, and the first setup would wipe the storage.
2. **Pull request 149:** update it once, so it stops clashing with the owner's version?
3. The eActivity, Financial and Geometry redesigns: does Kin like how they look?
4. The new Femboy themes: which ones to keep?

## What to do next, in order

1. **Make a backup.** See the end of [01 Where everything is](01%20Where%20everything%20is.md). It takes a minute.
2. Get Kin's answers to the questions above.
3. **Try the new version on the calculator**, following the safety steps in [03 How to code](03%20How%20to%20code.md), and only with Kin's yes. Try these first:
   - With no cable: open CG100+, plug the cable in, press SHIFT then AC. It should stay off.
   - Before you trust the password: write down the recovery code, plug the cable in, press RESTART. Casio's HOME should open. That is the way back in.
   - Open eActivity, write a page, go HOME, open it again.
   - Open and close CATALOG and TOOLS in a dark theme. Look for old bits left on the screen.
   - Solve a Question, Science and Python: do they open, and how fast?
4. Fix what that shows.
5. When Kin says so, send small pull requests, one topic each.

## Known problems

- **Popup leftovers:** CATALOG and TOOLS popups once showed the wrong frame and old bits on the real calculator. It never happened in the simulator, and the cause was not found.
- **Nearly full.** A big new feature needs something else made smaller.
- **`lib/` changed.** The same changes have to go into the owner's `cg100-sdk` repository.
- **The old 15 MB storage image has a bug** in Casio's "Tout initialiser" (Initialize All): it clears only part of the storage. Don't use that button on a calculator with the old image. It is fixed in a newer installer build, which has not run on a calculator.

- **The changed menu program (`mpm-menu`) and the new CG100+ clash** at power-off. Check `mpm.bin` first: section 10 of [03 How to code](03%20How%20to%20code.md).

## Decided. Don't propose these again

- CG100+ inside the system memory **together with** 13 MB storage, the build option `builtin-875`. That is what came before the brick.
- Storage permissions, a new power-off "C", and a "TOOLS: Working" row.
- Database on HOME.
