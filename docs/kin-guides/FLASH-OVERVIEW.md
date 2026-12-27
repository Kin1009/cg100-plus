> **Dropped, 26 December 2026.** CG100+ is now always `CGOS.g3a` plus its files (Kin's decision). Nothing new is built for flash. This page is kept as a record and for the recovery facts. Newest state: [13 Porting to the newest upstream](13%20Porting%20to%20the%20newest%20upstream.md).

# CG100+ in flash: overview and handoff

Written 24 December 2026, 12:20 (Saigon). Calculator: Kin's fx-CG100, model 875, OS 02.00.
Technical details (commands, how to read the log, changed bytes) are in `FLASH-GUIDE.md` in "how to do CG100+ by Claude" on Kin's Mac.

## 1. Where things stand

- CG100+ can live in its own 5 MB of flash and update itself from a file. This works **in the emulator only**.
- The installer has setup, CG100+-only update and back to stock. This passed 64 of 64 checks on a **pretend calculator only**.
- **Setup is locked** in the test version. Nothing from this layout has ever been written to a real calculator.
- The branches `flash-update` (CG100+) and `flash5-setup` (installer) are not merged and not pushed.

**Next step:** test recovery with a damaged OS on the pretend calculator, then prepare a version with setup unlocked for Kin.

## 2. Rules

1. Only Kin runs anything against the calculator. Every new kind of write needs Kin's yes.
2. Never write below 0x20000 (the boot code).
3. Never change the storage size without wiping all storage in the same job.
4. Don't unlock setup until the rescue in section 6 has worked on Kin's 875.
5. Nothing may start, or write, while Exam Mode is on. Never hide Casio's green border or the R.
6. Never upload, commit or share images that contain Casio's OS. That includes the test folder.
7. No push and no pull request until Kin says so.

## 3. Why the calculator bricked on 21 December

Very likely cause, reproduced in the emulator:

- Storage had been laid out as 15 MB (142 blocks).
- An image with 13 MB storage (126 blocks) was then written, and no wipe was logged.
- Casio's OS refuses storage that says it is bigger than the OS supports (check at 0x8016C0BE), and shows "Erreur système fichier".
- CG100+ in flash was **not** the cause. The same error appears with Casio's own OS and no CG100+.

**Second bug, still on Kin's 875:** the 15 MB patch left the "Tout initialiser" erase count at 61 blocks (file offset 0x19B804). Never choose that option on the error screen. The rebuilt installer image has the fix.

## 4. The layout

One erase block is 128 KB (0x20000).

| Flash address | What is there |
|---|---|
| 0x0000000-0x0020000 | Boot code. Never written |
| 0x0020000-0x0740000 | Casio's OS, in its original place |
| 0x0740000-0x0AC0000 | Unused |
| 0x0AC0000-0x0AE0000 | Updater (one block), written only by the PC installer |
| 0x0AE0000-0x0B00000 | Launcher that starts CG100+ |
| 0x0B00000-0x0B20000 | Add-on that makes TOOLS open the launcher |
| 0x0B20000-0x0B60000 | Casio's Exam Mode record and the OS checksum (0x0B5FFF8) |
| 0x0B60000-0x0C80000 | Used by Casio, including its memory backup (0x0B80000-0x0BE0000). Not free |
| 0x0C80000-0x1B00000 | Storage: 116 blocks, about 11.8 MB for files |
| 0x1B00000-0x2000000 | CG100+: largest file 5,238,784 bytes |

Picture: `flash-map.png`, third column.

**Layouts not chosen**
- 3.5 MB at 0x740000: loses no storage, but has less room to grow.
- CG100+ directly before storage: storage has to move, and Casio code that covers 65 blocks from 0xC00000 could erase CG100+.

## 5. How an update works

1. Kin copies a `.CGU` file to the calculator over USB. It needs its own size free in storage.
2. In CG100+: System > Version > TOOLS > CG100+ Update. The entry is hidden without this layout.
3. The file is checked before anything is erased: damage, size, model, OS and address. Exam Mode and low batteries are refused.
4. The updater runs from RAM, because flash can't be read while it is being written.
5. It erases only CG100+'s 5 MB, writes 32 bytes at a time (some chips take no more), reads everything back, and writes the "valid" mark last.
6. If it is cut off, the mark is missing. TOOLS then says CG100+ is not complete and offers the file again, without a PC.

The address limit is in software. It is not hardware protection. The checksum finds damage, not a fake file; a signature exists only as a design.

## 6. Testing on the real calculator

Folder: `/Volumes/Code/casio-builds/flash5-test-875` (spelled **casio**). Its `README.txt` has every step.

**Before each step:** fresh batteries, Exam Mode off, Casio's fxASPIDriver2 switched off on the Mac, ChatGPT and Chrome closed.

1. **`check`**: reads only. Open OS Update on the calculator, plug in the cable, then:
   ```
   cd /Volumes/Code/casio-builds/flash5-test-875
   sudo ./flash5-test-875 check
   ```
   It should end with CHECK PASSED. Anything else means stop.
2. **`rescue`**: writes nothing to flash. Open the OS ERROR screen on purpose while the OS is complete, run `rescue`, then `check`. RESTART should bring the calculator back.
3. Read `casio-unlocked.log` in that folder.
4. Only if both worked: build a version with setup unlocked. Copy all files to the Mac first, because setup erases them.
5. After setup: open CG100+, OFF and ON, RESTART, then one CG100+ update by cable, then one self-update.

**The main risk:** if the OS write in setup is cut off, the calculator can end on OS ERROR. The rescue was made for the 876. It will probably fit the 875 because the USB code is the same but moved, but nobody has tried it on one. The 22 December restore tool works only from the OS Update screen. No other way back is known.

**Results on Kin's real 875, 24 December**
1. `check` from the normal start of the test: PASSED (model 875, 32 MB chip, start-up code same as Casio's, Exam Mode off).
2. First `rescue`: stopped. The program asked a question before the rescue, so the rescue was never sent. Fixed.
3. Second `rescue`: sent, but `check` was refused. The calculator had started normally in between, which most likely undid the rescue.
4. Third `rescue`: sent, then `check` from OS ERROR gave **CHECK PASSED**. The way back answers on this 875.

Nothing was written to flash in any of these.

**Still not proven:** the OS was complete in these tests. Recovery with a damaged OS, and writing an OS from the OS ERROR screen, have not been tried on a real calculator.

**Rule:** after `rescue`, go straight back to OS ERROR. A normal start in between undoes it.

On OS ERROR, never hold AC and BACK together: a hidden service menu can erase files.

**Proven on this 875 on 22 December:** erasing the whole storage area to the end of the chip, and writing Casio's OS. Real data has never been written to the last 5 MB, and a write of only that part has never been tried.

## 7. What was tested

| Test | Where | Result |
|---|---|---|
| Open, OFF/ON, full update, cut halfway, reinstall from TOOLS | Emulator, Exam Mode off | Passed |
| Exam Mode refusal in TOOLS | Emulator | Passed |
| 12 cut points, 12 bad files, repeated updates, largest file, filling and refilling storage, restarts | Emulator, earlier builds, Exam Mode **on** | Passed; not all repeated with it off |
| Setup, update, back to stock, cable pulled at each stage | Pretend calculator | 64 of 64 passed |
| "Tout initialiser" with its real keys | - | Not tested; the erase routine passed when called directly |
| Changing TOOLS settings, ON after more than an hour off | - | Not tested |
| CG100+'s screen tests on the update page | - | Not tested |

**Only a real calculator can show:** how long an update takes, the right low-battery limit, the power key and watchdog during an update, the progress bar on both screen types, and updating with USB plugged in.

## 8. Mistakes not to repeat

- **Exam Mode in the emulator:** an old test script wrote 4 bytes at the start of Casio's exam log. They mean "Exam Mode on". If the green border or the R shows, the run doesn't count as a normal run.
- **Stuck on "Mise à jour SE...":** the image's checksum was wrong. After changing OS bytes, correct the checksum. Only a correct OS write from a PC gets out of that screen.
- **OFF crash:** CG100+ keeps a copy of its screen at RAM 0x8C7F4000. The TOOLS menu must end below that. The build now stops if it doesn't. Leave `keepscr.c` alone.
- **Launcher record:** keep it outside CG100+'s 5 MB, or the first erase removes it.
- **Launcher check:** without the valid mark check, a half-written CG100+ crashes.
- **The emulator can't show** flash timing, wear, cache faults or real power loss.

## 9. Still to do

1. Test recovery with a damaged OS on the pretend calculator, then unlock setup in a separate version that Kin runs.
2. **Open fault, not checked yet:** the normal installer's TOOLS menu lost its Exam Mode lock on 18 December. CG100+ or add-ins may open in Exam Mode and hide Casio's marks. Until that is fixed, put Casio's own OS back before a real exam.
3. Repeat the untested rows in section 7.
4. Finish the installer window. Only typed commands work now.
5. Merge the two branches. CG100+ was 3,607,864 bytes, with a limit of 3,633,152 in that tree; this feature added 2,836.
6. Signature check for update files.
7. The 876 needs its own study. These addresses are for the 875 on OS 02.00 only.

## 10. Where everything is

- On the Mac, in `/Volumes/Code/casio-builds/`: `flash5-test-875` (test version), `installer-flash5` (installer source; `flash5/STATUS.md` lists tests and gaps), `brick-study-20261223/reserved-region/end5mb/docs` (results, patch bytes, setup plan, back-to-stock plan, signature design).
- Older notes say `csaio-builds`. That folder no longer exists; read it as `casio-builds`.
- Handoff page: "11 Progress and handoff" in "how to do CG100+ by Claude" on the Desktop.
- Pictures here: `flash-map.png`, `update-screens.png`, `self-update-exam-mode-off.png`. (`self-update-in-emulator.png` is an older run with Exam Mode on.)
