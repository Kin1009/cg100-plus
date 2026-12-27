> **Dropped, 26 December 2026.** CG100+ is now always `CGOS.g3a` plus its files (Kin's decision). Nothing new is built for flash. This page is kept as a record and for the recovery facts. Newest state: [13 Porting to the newest upstream](13%20Porting%20to%20the%20newest%20upstream.md).

> **27 December 2026:** the flash setup is no longer on the calculator. Stock 02.00 was restored on 25 December 13:04, then the 15 MB system was installed at 18:01. So "Do not run on this calculator now" below is out of date. See [14 Updating the 875 to OS 2.20](14%20Updating%20the%20875%20to%20OS%202.20.md).

# CG100+ in flash: continue here

24 December 2026, after 13:15. Newest state of this work; where an older page says something else, this one counts.
**How to code the installer, and how to update the updater: [INSTALLER-FLASH-HOWTO.md](INSTALLER-FLASH-HOWTO.md).** Details: `FLASH-GUIDE.md`. All other CG100+ work: `11 Progress and handoff.md`.

**24 December: SETUP WORKED on Kin's real 875.** Kin, 13:15: it started, and TOOLS goes straight to CG100+. Kin started it 13:05:06, without a dump first.
The log lines that prove the write (UTC; copy: `casio-unlocked-setup-20261224-1313.log` in the setup folder):

    06:05:29 write storage, attempt 1: 4992 packets at A0C80000
    06:10:17 write OS, attempt 1: 2880 packets at A0020000
    06:13:02 status reading back what was written, 64 KB at a time
    06:13:29 verified
    06:13:29 DONE. Everything was written and read back.

**Not yet tested on the real 875:** OFF and ON, RESTART then TOOLS, self-update, CG100+ update by cable, dump, "Tout initialiser" (reset everything), Exam Mode, back to stock,
any write from OS ERROR.

## DO NOT RUN ON THIS CALCULATOR NOW
- The normal Casio Unlocked installer: its jailbreak and 15 MB storage options expect another layout. Also `casio-probe-backup`'s recover875, unless everything else fails.
- Any older OS image.
- Setup again, unless a full erase is wanted.

The way back is **Back to Casio's OS** in the setup menu (5). It erases every file.

## Done
- Real 875: `check` passed from OS Update. `rescue`, then `check` from OS ERROR, passed (third try). Then setup, see above.
- Pretend calculator: 85 of 85, with 15 of 15 for a cut OS write, OS ERROR, rescue, complete OS. Setup's address review passed.
- Ready: `/Volumes/Code/casio-builds/flash5-setup-875/START.command` (Check, Dump, Setup, Rescue, Back to Casio's OS, recovery page).
  `/Volumes/Code/casio-builds/flash5-test-875` has Check, Dump and Rescue only, and can't write to flash.

## Next, in this order
1. Kin runs the dump (menu 2) and pastes the output. The file goes to `~/casio-dumps`.
   - "the piece at 0010000 isn't what the calculator says is there": the second 4F in one session doesn't move on. Look at `src/dump.rs` and the
     flasher's 4F handler (8C0DF3D2). Nothing was harmed; `dump` can't write.
   - It just stops: RESTART, OS Update, dump again. It goes on where it was.
2. The dump should say "the 5 MB layout: the same". It then holds the new state, not the one before setup.
3. Kin tests: OFF and ON; RESTART, then TOOLS. No Exam Mode and no "Tout initialiser" before the emulator results for both are read again with Kin.
4. Updates: UPDATE1.CGU by cable (`sudo ./flash5-setup-875 update UPDATE1.CGU`; it isn't in the menu), then UPDATE2.CGU on the calculator: System > Version > TOOLS > CG100+ Update.
5. Write every result, good or bad, here and in FLASH-GUIDE.md.
Open: the normal version's TOOLS may open CG100+ in Exam Mode (not checked); joining the branches; a signature for updates; the installer window.

## The chip dump tool (Kin asked for it 24 December, 12:49)
- Copies the whole 32 MB (33,554,432 bytes) to `~/casio-dumps/875-DATE-TIME.bin`, with a `.bin.sha256` next to it. Reads only.
- Run: RESTART, OS Update, plug in, then menu 2, or in `flash5-test-875`: `sudo ./flash5-test-875 dump`. Guess: 20 to 45 minutes.
- Stopped halfway: the `.part` file stays, and the same command goes on from there. It never overwrites a finished dump.
- How: CASIO's flasher only sends the first 64 KB. 54 bytes of the copy sent to the calculator's memory are changed, so each read moves on 64 KB, and its erase and
  write command is gone. Every piece is compared with the calculator's own sum of that address. At the end it says which known OS it matches.
- Tested: pretend calculator (all 32 MB the same, cable out and resumed, a wrong address refused, no write command) and the changed code in an SH-4 interpreter.
  Not on a real calculator yet.
- A dump holds CASIO's OS and Kin's files: never share, upload or commit it.

## If setup is cut off
`RECOVERY.txt` in the setup folder (menu 6) has every step. Short: batteries stay in. Still in part 2 and not restarted: Back to Casio's OS at once.
On OS ERROR: Rescue first, RESTART back to OS ERROR, then Back to Casio's OS within a minute. Writing from there is untested on a real calculator.

## Code (local commits only, nothing pushed)
- `/Volumes/Code/casio-builds/installer-flash5`, branch `flash5-setup`: `src/flash5.rs`, `src/dump.rs`, `src/proto.rs`.
- `/Volumes/Code/casio-builds/flash-update`, branch `flash-update`: `flash5/`, `cgos/src/cgupdate.c`. `flash5/HANDOFF.md` is a copy of FLASH-GUIDE.md.
- Build in installer-flash5: `cargo build --features flash5` (tests: `target/debug/casio-unlocked flash5 selftest`), `flash5-live` (test folder), `flash5-setup`
  (setup folder; tests: `./flash5-setup-875 selftest`). Copy the program over, then renew SHA256SUMS, or the menu refuses to open.

## Rules
- Only Kin runs anything against the calculator. Never type the password or the confirmation for Kin.
- `rescue` is the first command on OS ERROR, then straight back to OS ERROR, then the write job. A normal start in between very likely undoes it.
- On OS ERROR only HOME, 4, AC, then 9, then x. Never AC and BACK together: a hidden menu can erase the chip.
- Never write below 0x20000. Never change the storage size without wiping it. Nothing of ours runs or writes in Exam Mode, or hides its marks.
- No push, PR or upload until Kin says so. The programs, images and dumps contain Casio's OS: never share or commit them.
