> **Dropped, 26 December 2026.** CG100+ is now always `CGOS.g3a` plus its files (Kin's decision). Nothing new is built for flash. This page is kept as a record and for the recovery facts. Newest state: [13 Porting to the newest upstream](13%20Porting%20to%20the%20newest%20upstream.md).

# FLASH-GUIDE: CG100+ in flash with updates, everything needed to continue

Written 24 December 2026 for an AI tool or person who has never seen this. **On a real calculator only `check` has run (24 December, passed).**
Everything marked "emulator" or "pretend" is only that. More detail: `README.md` (layout, update file), `STATUS.md` and `RESULTS.md`
(tests, gaps), `FLASH-USE.md` (who writes what in the chip), and `docs/flash5.md` on the installer branch.

## The idea

CG100+ lives in its own 5 MB at the end of the 32 MB chip of an fx-CG100 model 875 on OS 02.00, not as a file in storage. It updates
itself from a `.CGU` file: System > Version > TOOLS > CG100+ Update. If an update is cut off, CASIO's OS still starts, and TOOLS
offers to install the file again.

## Where everything is

| What | Where |
| --- | --- |
| CG100+ side | `/Volumes/Code/casio-builds/flash-update`, branch `flash-update` |
| Installer side | `/Volumes/Code/casio-builds/installer-flash5`, branch `flash5-setup` |
| Emulator, images, logs. **Never in git: CASIO's OS** | `/Volumes/Code/casio-builds/brick-study-20261223/reserved-region/end5mb` |
| Test version for Kin's 875. **Never share: CASIO's OS inside** | `/Volumes/Code/casio-builds/flash5-test-875` |
| Way back that worked on 22 December | `~/casio-probe-backup` (leave unchanged) |

Nothing is pushed. No pull request until Kin says so.

## The chip (add 0xA0000000 for the address)

| Range | What |
| --- | --- |
| 0x0000000-0x0020000 | start-up code and per-calculator data. **Never written** |
| 0x0020000-0x0B60000 | OS. Starts with the marker CASIOWIN; checksum at 0xB5FFF8 |
| 0x0AC0000 | our updater: "CGUR", size, sum, 0, code from 0xAC0010. Runs in RAM at 0x8C780000 |
| 0x0AE0000 / 0x0AF0000 | launcher record "CGL1" / launcher |
| 0x0B00000 | TOOLS add-on |
| 0x0B20000 | CASIO's Exam Mode log. **Never written by us, only read** |
| 0x0C80000-0x1B00000 | storage for files, 116 blocks of 128 KB |
| 0x1B00000-0x2000000 | CG100+: record "CGB1", 0x1000, size, 32-bit sum; the .g3a from +0x1000 |

The image is Kin's 15 MB image plus `assets/flash5/flash5.patch`. Only 8 of its 90 OS blocks differ from the 15 MB image: 0x180000,
0x260000, 0x340000, 0x6C0000, 0xAC0000, 0xAE0000, 0xB00000, 0xB40000.

## State

**Emulator, Exam Mode off, on an emulated chip that takes 32 bytes per write, 24 December:** first start, opening CG100+, OFF and ON,
a full update, power cut at command 700,000, install again from TOOLS, restart: passed. 0 bytes changed outside the 5 MB.
With Exam Mode on, TOOLS refuses and CASIO's border and R stay.

**Pretend calculator (installer):** 64 of 64; the test version itself 63 of 63. It covers wrong model, OS, start-up code, chip size,
Exam Mode, wrong addresses, damaged files, and the cable out at each stage.

**Proven on Kin's real 875 on 22 December, by `recover875`, not by this program:** blanking 0xC80000 for 0x1380000 bytes, then
writing the OS at 0x20000 for 0xB40000 bytes, both verified, from the OS Update screen.

**Never on hardware:** `rescue`, this OS image starting, real data in the 5 MB, writing the 5 MB as a range by
itself (cable update), the launcher and updater here, erase and write times, battery reading, watchdog, power key.

## Why setup is locked

1. The start-up code only checks for CASIOWIN, and CASIO's flasher writes that last. A cut OS write therefore ends in **OS ERROR**, not
   OS Update. The 22 December restore began from OS Update, so it proves nothing about OS ERROR.
2. The way out of OS ERROR is `proto::unstick`: 16 bytes sent to RAM that clear two words (0x8C04A59C, 0x8C04A5A0). It was made for the
   876. The 875's USB, packet and upload code is the same, moved by 1,980 bytes, with the same two words. **Never tried on an 875.**
3. OS ERROR can be opened on purpose with a complete OS: hold HOME, 4 and AC, press RESTART, let go after 2 seconds, then 9 for
   2 seconds, then × for 2 seconds. Checked in the emulator on the 875's real start-up code, not on the calculator.
4. So the rescue can be tried without erasing anything. Until that has passed, `WAY_BACK_SEEN` in `src/flash5.rs` stays false.

Writing only the 8 changed blocks: not settled, see "For the next agent", part B.

## Reading casio-unlocked.log after Kin's `check` and `rescue`

The log is in the test folder, with times. The program prints the same lines on the screen.

| You see | Meaning | Do |
| --- | --- | --- |
| `check: model 875, start-up code same as CASIO's...`, `check: Exam Mode is off`, `CHECK PASSED` | good | go on to the way back |
| `on it now: ...; the 5 MB layout: no` | normal: it still has the old layout | nothing |
| `Exam Mode is on` or `The Exam Mode record can't be read` | refused before any write | leave Exam Mode CASIO's way, check again. Can't be read: stop |
| `start-up code isn't the one this was made for`, `Can't be sure this calculator has a 32 MB chip`, `isn't 02.00` | not the calculator this was made for | **stop for good**, don't loosen the check |
| `calc is in OS ERROR mode (check answered with NAK 04)` | the stuck state the rescue is for | `rescue` |
| `RESCUE SENT` | the 16 bytes left the Mac. **It doesn't prove they worked** | open OS ERROR again, then `check` |
| `CHECK PASSED` on the OS ERROR screen | **the way back answers.** The proof that's needed | next steps, point 3 |
| NAK 04 again after `rescue` | the rescue didn't work on the 875 | RESTART (the OS is complete, so it starts). Setup stays locked |
| `NOT SURE IT GOT THROUGH` after `rescue` | the calculator may have stopped before it answered | open OS ERROR again, then `check` |
| `Put sudo in front` or it can't open the calculator | Mac side | sudo, cable, CASIO's software and fxASPIDriver2 closed |

A CHECK PASSED from the OS Update screen proves nothing about OS ERROR. Ask Kin which screen was showing.

## OS ERROR and OS UPDATE, with addresses (875 start-up code, base 0xA0000000)

- Main is A00006CC. It calls A00004B0: held keys first (A0000340 for the single-press combinations), then the 8 bytes CASIOWIN at A0020000
  against A0000E98. Right: jump to A0020008. Wrong or keys held: 80003550, **OS ERROR** (6102). No checksum of the OS here.
- 80003550 looks for the cable (800066D0) and runs the USB loop (8000936E). It erased nothing in the emulator.
- **OS UPDATE** (6101) is drawn by the OS itself (check at 802300DE), so it needs an OS that mostly runs. With a wrong checksum the OS starts
  and waits in its own update screen.
- Keys that force OS ERROR, all seen in the emulator, as (row, bit): (0,0)+(3,6)+(9,5), then within about 5 seconds (4,4) and (3,3): HOME, 4, AC, then
  9, then ×. The other two, (0,0)+(1,4)+(8,5) and (11,1)+(11,3), open the dangerous menu below.
- 875 (2017.0106.2008) against 876 (2025.0304.1404): from 0x4834 to 0x1F800 the same code, moved by 1,980 bytes. The real differences are in
  0x3550-0x3ED0, the OS ERROR screen's own part. Read for flash writes: see DANGER below.
- Rescue: 05 00, wait 0.4 s, upload 16 bytes (01 56) to 0x8C0D2800. They clear 8C04A59C and 8C04A5A0 and loop. Then RESTART. That it
  worked on a real 876 is the original author's claim.

**DANGER, found 24 December: the start-up code has a hidden service menu that erases flash** (A00035BA, A0003630; the 876 has it too). Its keys erase
0xC00000 to the end, or blocks at 0xB60000, 0xB80000 and 0xBE0000, and one erases and rewrites the chip from 0x1000000 up. It opens when (0,0)+(1,4)+(8,5) is
held, which is AC, the key two right of 0, and BACK, or (11,1)+(11,3). HOME, 4, AC, then 9, × doesn't match either: A0003BD8 then goes to 800085A0, the
normal OS ERROR screen, the same one a cut OS gives. **Only ever give Kin HOME, 4, AC, 9, ×.** The key names match the emulator's key table.

**Can `rescue` write flash? By reading, no.** Its 16 bytes only clear two words in RAM and loop. It sends no write command (01 57). In the start-up code, the
erase and program routines (fd8001de, fd800266) are only referred to by the hidden menu, not by the USB part. Leave with RESTART. Not run on an 875.

**First log from the real 875:** no retries, 14 seconds, every answer as expected. `Runs(Big)` means the OS with the expanded (15 MB) storage. One odd thing: USB
07cf:6102 before the flasher was loaded. The installer's notes call 6101 OS Update and 6102 the flasher or OS ERROR. **Ask Kin which screen was showing.**
If it was OS ERROR, the way back has already answered without a rescue. Don't assume it.

## For the next agent: the rescue that didn't work, and setup without OS ERROR

Log of the real 875, UTC (Saigon is +7). A copy is in `/Volumes/Code/casio-builds/flash5-kin-20261224.log`:

    05:22:56 rescue  USB 07cf:6102, SCSI. Answer "\x0500070": our own question back. Stopped, 16 bytes NOT sent
    05:23:07 check   USB 07cf:6102. Refused as OS ERROR
    05:35:42 rescue  USB 07cf:6102. RESCUE SENT: both transfers were accepted at USB level
    05:37:18 check   USB 07cf:6102. Refused as OS ERROR (NAK 04 or an echo, the old program didn't say which)

**A. Why it was refused**
- From code: the USB start (function at A001AA6A) frees the buffers in 8C04A59C and 8C04A5A0 and takes two new ones (A001AB14-A001AB48). Two stale pointers give
  one buffer twice. The rescue clears exactly these two, so the addresses are right for the 875.
- From code: the start path that was read (A00006CC and what it calls first) has no loop that clears this RAM, so the change probably survives RESTART. Not every call
  was read. 80002600 checks a warm-start word: 8C04CA24 = CAFF skips part of the setup.
- "Accepted at USB level" doesn't prove the 16 bytes ran. **A frozen screen after `rescue` would.** Kin has been asked.
- Not found yet: the exact place that decides on NAK 04 (15 "0406C"), so the condition for accepting commands isn't proven either.
- Guesses, best first: (1) CASIO's OS started between the two commands and filled that RAM again, which can't happen after a real cut; (2) the 16 bytes never ran, because
  the shared buffer spoiled the upload; (3) a second USB start inside OS ERROR (8000936E is called at A00035A6, A0003C00 and A0003C0C) made the pointers stale again.
- A corrected rescue looks possible, but I'm not sure of it. Next: ask Kin the three questions, find the NAK 04 code, then run the start-up code's
  own command handler in the emulator with stale pointers. **Don't give Kin a third version before that.**

**Kin's answers, 24 December 12:42:** the calculator froze after `rescue`; it did start normally before the `check`; the first `check` that passed was run from OS UPDATE.
- So the 16 bytes very probably ran (guess 2 is out), and guess 1 is now the likely cause: the normal start filled that RAM again. Still not proven.
- The second try was therefore not a fair test. Next: the SAME program again, `rescue`, then straight to OS ERROR with no normal start, then `check`. If the OS starts, begin again with `rescue`.
- If that is refused too, look at guess 3 and the NAK 04 code in the emulator before anything else. Setup stays locked either way until a `check` passes from OS ERROR.

**24 December, 12:44: third try, PASSED. The way back answers on the real 875.** `rescue` at 05:44:10 UTC, then keys, then `check` at 05:45:06: CHECK PASSED, nothing written.
- It was OS ERROR, not OS UPDATE: the version question (06) was refused with "\x150406C", while from OS UPDATE the same program got 02.00.2202.
- Proven there: the rescue, loading the flasher from OS ERROR, and reading flash. **Not proven: writing from there, or doing it with a really cut OS.** After a real cut, no normal start can get in between.
- Rule: `rescue`, then straight back to OS ERROR. A normal start in between very likely undoes it (that try failed, this one didn't).
- Setup is open only in the `flash5-setup` build. Kin starts it, and types ERASE EVERY FILE. Idea 1 and 2 below are no longer needed for that, only nicer.

**Setup version and dump, 24 December, 13:10.** (Setup has run on the real 875 since, see above; the dump has not.)
- `/Volumes/Code/casio-builds/flash5-setup-875/START.command`: a menu with Check, Dump, Setup, Rescue, Back to Casio's OS and the recovery page. Feature `flash5-setup`; CG100+ from 465e63b9.
  Setup refuses any 875 that isn't as `check` saw it (bigger storage), has a cut-off OS, or already has the layout. `flash5-test-875` stays locked and has `dump` too.
- Full way back, pretend calculator: OS write cut at 5 places, RESTART, OS ERROR, rescue, then stock or setup again: exact, 15 of 15. Rescue, then straight to the write job:
  a `check` in between probably uses the rescue up. Not known: OS ERROR after the batteries were out (random memory), so they stay in.
- **Damaged-OS recovery test: PASSED, 15 of 15, pretend calculator only.** OS write cut after packet 1, 33, 1439, 2847 and 2879 of 2880; each then OS ERROR, rescue, check, OS ERROR refused
  without a rescue, and a complete OS written: setup cut then stock, setup cut then setup, stock cut then stock. Every byte right, start-up code unchanged. It ran in the delivered program (85 of 85).
- **Address review: PASSED.** Setup may write exactly two ranges, A0C80000+1380000 (storage, CG100+ at A1B00000) and A0020000+B40000 (OS): the same addresses and lengths as the write that worked on
  22 December. 34 other ranges are refused (setup 11, update 12, stock 11), and 5 more by the lowest write function: start-up code, past the chip, half blocks.
- **Not covered:** any write from OS ERROR on a real calculator; the rescue after a really cut OS or after the batteries were out; a cut in the middle of a packet or an erase, or a second cut
  during the recovery; how CASIO's flasher erases inside a range (seen working on 22 December, not reviewed line by line). (The new OS has started on the real 875 since.)
- `dump` (src/dump.rs): CASIO's flasher only sends the first 64 KB (4F, packet code at 8C0DFC66). 54 bytes of the copy sent to RAM are changed: each 4F moves on 64 KB, and command 57
  (erase and write) is never taken; the new code is in its place. Every piece is checked with the calculator's own sum of that address. Checked in the SH-4 interpreter: right addresses, no
  store to flash. **Unproven:** a second 4F in one session, and the time (guess: 20 to 45 minutes). It goes on after a break.
- Setup's ranges are those of 22 December: A0C80000 (4,992 packets), then A0020000 (2,880), 7 min 41 s then.

**24 December, 13:13: SETUP FINISHED on Kin's real 875.** Started by Kin 13:05:06, without a dump first. Storage and CG100+ written 13:05:29 to 13:10:17, OS to 13:13:02,
each on the first try, second read-back right, "DONE" 13:13:29. Log copy: `/Volumes/Code/casio-builds/flash5-kin-setup-20261224.log`.
**It starts, and TOOLS opens CG100+ (Kin, 13:15).** Not tested yet, and what must not be run on it now: FLASH-CONTINUE-HERE.md.

**B. Can setup avoid OS ERROR?**
- Known from code: the start-up code picks OS ERROR only for a wrong CASIOWIN at 0x20000 or for held keys. OS UPDATE is drawn by the OS itself, so a cut only lands there if the OS
  still runs far enough. That is the state that accepted the flasher on 22 December.
- Known: erasing the whole OS range as one, as today, always loses the marker. No order inside that range helps.
- Emulator: with everything right except the checksum, the OS waits in its own update screen. With one of the 8 changed blocks blank, 300 million steps: 0xB00000 and 0xB40000 crash; 0x6C0000,
  0xAC0000 and 0xAE0000 look like a normal start; 0x180000, 0x260000 and 0x340000 were still running without a crash, end not known. (An earlier note here said
  "mostly crashes or hangs". That was too strong.) **Not tested: whether each one ends in a working update screen.**
- Idea 1, a guess: write only the 8 blocks, each as its own range, checksum block first. A cut may then end in OS UPDATE. CASIO's flasher has never taken such small ranges here, and 0xB00000 needs
  an answer. Run each case longer, and half-written blocks too.
- Idea 2, a guess: let a program in the calculator's RAM change the 8 blocks, like our updater does. No cable, and about a second at risk for each block instead of minutes for the whole OS.
  A cut in that second is still a cut, so A still matters.
- Either way the storage has to be wiped before its size changes.

## OS changes, byte by byte (from Kin's 15 MB image to this one)

| Address | Old | New |
| --- | --- | --- |
| 0x19B805 | 3D | 74 |
| 0x27ED86 | 0138 | 00E8 |
| 0x349EAB | 47 | 3A |
| 0x349EAD | 77 | 5E |
| 0x34A050 and 0x34A276 | 7348 | 5B10 |
| 0x6C168B | 9C | 74 |
| 0xAC0000, 0xAE0000, 0xAF0000 | blank | updater, launcher record, launcher |
| 0xB00001-0xB00163 | TOOLS add-on | the one that starts the launcher |
| 0xB5FFF9-0xB5FFFB | 7DED08 | 3FC6D7 (the OS checksum: **changes with every edit**, `make-flash5-patch.py` works it out) |

The rows above the updater set the storage's size: 0x74 is its 116 blocks of 128 KB, 0xE8 the same as 232 of 64 KB. They only make sense
together, and only with wiped storage. The reason for each is in `end5mb/docs/os-patch-bytes.txt` and `end5mb/docs/SETUP-PLAN.md`.

## Formats and the hand-over

`.CGU`, 64 bytes and then the .g3a, big-endian (`flash5/upd/upd.h`): "CGU2"; CRC-32 of the header from the model on; "875" + 0; "02.00.0000" + 2 zeros; flash base
0x01B00000; size 0x500000; .g3a length; .g3a CRC-32; version text, 24 bytes.

Update: CG100+ leaves a note ("CGUP", check, file name, bar) at 0xAC7FFE40 and ends. The launcher loads the file to 0x8C200000, copies the updater from
0xA0AC0010 to 0x8C780000 (stack 0x8C7DF000) and jumps. The updater checks everything again, erases 40 blocks, writes the .g3a, and the record last.
**No valid record means "not complete"**, which is what makes a cut safe. It writes 32 bytes at a time inside a 32-byte line, with the unlock
commands at 0xA0000AAA and 0xA0000554. The launcher adds up the whole .g3a each time before it opens it.

## Exam Mode

Log at 0xA0B20000: 0x800 slots of 64 bytes, filled in order; when full CASIO erases it and starts again. A slot counts if it starts 0FFF. The last one is the state:
95FF on, 9505 off, 0000 chosen but never entered. A blank log is off. We treat anything else, and a full log, as on. Locks: launcher `builtin.patch` (`loader_main`, before
anything is drawn) and `exam_refuse()`; updater `exam_off()`; `cgupdate.c` `exam_on()`; installer `exam_off()` in `flash5.rs`, before every write, because
writing the OS blanks the log and would switch Exam Mode off.

## Next steps, in this order

**24 December, 12:19: Kin ran `check` on the real 875: CHECK PASSED** (version 02.00.2202, 32 MB, Exam Mode off, `Runs(Big)`, 5 MB layout: no).
**24 December, 12:22: `rescue` FAILED on the real 875. The way back was NOT proven then (it was at 12:44, see "For the next agent").** The key combination did open OS ERROR (USB 07cf:6102).
Log: our `05 00` came back as `05 00` (an echo) instead of an answer, and `rescue` stopped there. **The 16 bytes were never sent.** A `check` 9 seconds later
got NAK 04. No flash was written. The echo is the known fault: in OS ERROR both USB directions share one buffer. The log doesn't show the screen, only the ID.
Fixed 24 December, 12:40, commit "flash5: the rescue goes first" on `flash5-setup`: 65 of 65 on the pretend calculator, which now echoes like the real one. **Not tried on the 875 yet.**
Cause, in our program: `rescue` asked questions before sending, and on macOS `write_blind` was missing, so it asked for the status before each send.

**24 December, 12:35: second try on the real 875, also FAILED. The way back was NOT proven then (it was at 12:44, see "For the next agent").** This time the 16 bytes went out ("RESCUE SENT").
The `check` 94 seconds later was refused again (NAK or echo: the program used the same words for both, now the log has the exact answer). No flash was written.
What is known: in the 875's code (A001AB14) the USB start frees the old buffers in 8C04A59C and 8C04A5A0, then takes two new ones, so stale pointers give one buffer
twice. Clearing them should help. **Not known:** whether the 16 bytes ran (does the screen freeze?), or whether the pointers were set again before the `check`:
the OS starting in between would fill that memory again, and so might a second USB start in OS ERROR. Settle this before a third idea is built.

The passed `check` was step 1 of the README. The way back (step 2) is next. Kin has the instructions.

1. **Kin** does steps 1 and 2 of `flash5-test-875/README.txt` (`check`, then the way back). Claude or another agent never runs them.
2. Read `casio-unlocked.log`. If `rescue` was needed and the `check` after it passed, or the calculator answered normally on OS ERROR
   and `check` passed there, the way back answers. Anything else: stop, leave setup locked.
3. Ask Kin for a clear yes to setup, saying it erases every file. Only then set `WAY_BACK_SEEN` to true, run the self-test, build, renew
   `SHA256SUMS` and the README (it says "locked").
4. Kin runs `setup`. Check: it starts, Exam Mode is off, CG100+ opens, OFF and ON.
5. Then an update on the calculator from a `.CGU` file, then `update` by cable (that range is unproven).
6. Merge `flash-update` into the joined branch. Shared files: `cgos/src/main.c`, `cgos/src/sysapp.c`, `cgos/tools/langlist.txt`.

**If the OS or CG100+ changes:** a new CG100+ only needs new `.CGU` files and their SHA-256 in `LIVE_CGU`. A change to the updater, launcher
or TOOLS add-on needs a new `flash5.patch`, a new `IMAGE_SHA` and new emulator runs.

## Commands

CG100+ (limit 3,633,152 bytes, now 3,607,860):

    source /Volumes/Code/cg100-plus/.work/env.sh
    cd /Volumes/Code/casio-builds/flash-update && ./build.sh cgos
    python3.13 flash5/tools/mkupdate.py make cgos/CGOS.g3a OUT.CGU --version "1.1.0 name"

Updater and launcher (`env.sh` changes HOME, so write paths in full; the launcher is built in the emulator folder, then its sources copied here):

    CG_TOOLCHAIN=~/casio-research/cgdoom-cg100/toolchain sh flash5/upd/build.sh
    cd .../end5mb/mpm && CU_LOADER=$PWD/build/cu-loader CG_TOOLCHAIN=~/casio-research/cgdoom-cg100/toolchain bash build.sh

The patch: `tools/make-flash5-patch.py STORAGE-IMAGE upd.bin mpm.bin blob-builtin-02.00.bin assets/flash5/flash5.patch`, in the installer
folder. It prints the new `IMAGE_SHA`. STORAGE-IMAGE is the built-in `os-2.00-cu-875-storage.bin`, unpacked.

Installer (the three settings make the self-test take 1 minute, not 15):

    C=(--config 'profile.dev.package.casio-unlocked.opt-level=2' --config 'profile.dev.package.sha2.opt-level=3' --config 'profile.dev.package.ruzstd.opt-level=3')
    cargo build --features flash5 $C && target/debug/casio-unlocked flash5 selftest
    cargo build --features flash5-live $C        # the test version; never in a release

Emulator, in `end5mb`: `scripts/queue10.sh 0` (makes the images), then `home setup`, `on setup`, `open`, `cut`, `go`. `cut` and `go` need `open`
first. `queue10.sh 0` takes the installer binary, `.CGU` file and images from paths written in it: check them. The
`.CGU` files are in `files/live`. CASIO's start-up code with cut images or held keys: `scripts/bm.sh NAME "row,bit row,bit"`.

## Mistakes already made, so nobody repeats them

- Test images had `0FFF95FF` at 0xB20000: that is Exam Mode **on**, not a factory record. Leave FF there. Every emulator result before
  11:45 on 24 December was seen with it on.
- The updater wrote 512 bytes at once. Some chips take 32. `SMALLCHIP=1` makes the emulator enforce that.
- A run that resumes a saved state without `IMG=` silently gets an old OS image. Look for "newer OS image" in the log.
- Comparing the 875's and 876's start-up code without lining them up made them look different. They aren't in the USB part.
- A changed OS image needs its checksum made again, or the OS waits in its own update screen.
- Between runs of an unfinished self-test, look at which program file is running: an old binary was tested by mistake twice.
- On first start in the emulator, English stays on "Updating..." with Exam Mode off, with CASIO's stock OS too. Use French.

## Open

For the gaps: low battery is `bat:1` and full storage `fill:N:SIZE:LETTER` in `scripts/flow.sh` (examples in `queue8.sh`, `queue5.sh`). Exam refusal of the
update page: the simulator with `SIM_INEXAM=1`. Screen suites: `cgos/tests/run.sh`. Times, battery, watchdog and power key: only on the calculator.


- **Fault in the normal version, not checked:** the shared loader lost its Exam Mode lock on 18 December. See "Open fault" on the
  handoff page. Until it is fixed, CASIO's own OS goes back on before a real exam.
- The updater's and update page's own Exam Mode refusals have not been run, because the launcher refuses first.
- Not run with the newest launcher: low battery, full storage, TOOLS settings, demo window. Never run: Tout initialiser by its keys, ON
  after an hour off, CG100+'s screen suites on the update page.
- Update files have a checksum but no signature: `SIGNATURE-DESIGN.md`. Don't make real keys without Kin.
- Only for the 875 on 02.00. An 876 or 02.20 needs its own addresses, patch and tests.
- No window in the installer for this: command line only.

## Rules that stay

Never write below 0x20000. Never use a 13 MB image or `builtin-875`. Never change the storage size without wiping it. Never touch
CASIO's Exam Mode record or hide its marks. Only Kin runs anything against the calculator, and each erasing step needs Kin's own yes.
