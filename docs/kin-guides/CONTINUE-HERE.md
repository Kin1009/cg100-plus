> **Dropped, 26 December 2026.** CG100+ is now always `CGOS.g3a` plus its files (Kin's decision). Nothing new is built for flash. This page is kept as a record and for the recovery facts. Newest state: [13 Porting to the newest upstream](13%20Porting%20to%20the%20newest%20upstream.md).

Out of date. Use FLASH-CONTINUE-HERE.md instead.

# CG100+ in flash: continue here

**Newer: [FLASH-CONTINUE-HERE.md](FLASH-CONTINUE-HERE.md), after 13:10. Steps 1 to 5 below are finished.**

Written 24 December 2026, 12:48 (Saigon), with about 2% of usage left.
Background: [FLASH-OVERVIEW.md](FLASH-OVERVIEW.md). Technical details: [FLASH-GUIDE.md](FLASH-GUIDE.md). Pictures and what Kin chose: [PICTURES-AND-CHOICES.md](PICTURES-AND-CHOICES.md). All are in this folder.

## Proven on Kin's real 875 today
- `check` from OS Update passed.
- `rescue`, then `check` from OS ERROR, passed on the third try. The calculator starts normally afterwards.
- Nothing has been written to flash today. The calculator still has its 15 MB system with CGOS.g3a as a file.

## Being done when this was written (not confirmed finished)
1. Testing recovery with a **damaged** OS on the pretend calculator: OS write cut at several blocks, then OS ERROR, `rescue`, then writing a complete OS.
2. Reviewing every address and erase range that setup sends.
3. Only if 1 and 2 pass: a separate version with setup unlocked, in `/Volumes/Code/casio-builds/flash5-setup-875/`, with the modded CG100+ (branch `flash-update`) and the OS image inside, and a `START.command` menu (Check, Setup, Rescue, Back to Casio's OS, recovery page).
4. Opening that menu on Kin's Mac and sending Kin the path. Kin asked for this at 12:46.

5. Added 12:50 at Kin's request: a read-only `dump` command that copies the whole 32 MB chip to a file on the Mac. Kin should run it **before** setup. Dumps hold Casio's OS and Kin's files: never share or upload them.

## How to tell how far it got
- No `flash5-setup-875` folder, or no `START.command` in it: steps 1-3 are not finished.
- Read the top of `FLASH-GUIDE.md`, page 11 and `flash5/STATUS.md` in `casio-builds/installer-flash5` for the last saved state. Check `git log` and `git status` there (branch `flash5-setup`).
- If a folder exists but the notes don't say that steps 1 and 2 passed, treat it as **not ready** and don't let Kin run setup.

## What to do next
1. Finish steps 1-4 above, in that order. Run the pretend-calculator tests with the commands in `FLASH-GUIDE.md`.
2. Kin runs the menu. Before setup: files copied to the Mac, fresh batteries, Exam Mode off, Casio's fxASPIDriver2 off, ChatGPT and Chrome closed, Mac on power and kept awake, recovery page read.
3. After setup, Kin checks: the calculator starts, CG100+ opens from TOOLS, OFF and ON, RESTART. Then one CG100+ update by cable, then one self-update from System > Version > TOOLS > CG100+ Update.
4. Record every result, good or bad, on page 11.

## If setup is cut off
1. Don't take the batteries out. Unplug the cable.
2. If OS Update shows, run Setup or Back to Casio's OS again from there.
3. If OS ERROR shows, plug in and run `rescue` as the **first** command. The screen should freeze.
4. Unplug and go straight back to OS ERROR: hold only HOME, 4 and AC, press RESTART, let go after 2 seconds, hold 9 for 2 seconds, then x for 2 seconds. A normal start in between undoes the rescue.
5. Plug in within a minute and write a complete OS (Back to Casio's OS, or Setup again).

Step 5 has never been done on a real calculator. Step 1's advice about batteries is a precaution, not something tested.

## Rules
- Only Kin runs anything against the calculator. The agent never types the password or the confirmation.
- On OS ERROR, never hold AC and BACK together: a hidden service menu can erase files.
- Never write below 0x20000. Never change storage size without a full wipe.
- Nothing starts or writes in Exam Mode, and Casio's Exam Mode marks are never hidden.
- Never share, upload or commit the test folders or images: they contain Casio's OS. No push or PR for this work until Kin says so.
- Open fault for the normal version: its TOOLS menu may open CG100+ in Exam Mode. Not checked yet.

## The chip dump tool (Kin asked 12:49, being built, not confirmed finished)
- Kin's words: "develop a small tool that dumps the entirety 32MB of the chip".
- A read-only `dump` command in the same test program. It reuses the read-back that `check` already did on the real 875 (first 64 KiB). It must not be able to send an erase or write command.
- Reads 0x0000000-0x2000000 (33,554,432 bytes), with retries, progress and resume. Output: a new dated file such as `~/casio-dumps/875-YYYYMMDD-HHMM.bin` plus its SHA-256, never inside a git repository.
- Checks afterwards: size, boot code against the known stock one, OS area against the known images, and a second read of the first and last MB.
- Tests: pretend calculator only (identical dump, cable pulled and resumed, no write command sent).
- Order: finish this first, then the damaged-OS recovery test, then the unlocked setup. Kin runs the dump before setup.
- Reading more than the first 64 KiB, and reading outside setup's own read-back, has not been tried with this program on a real calculator.
