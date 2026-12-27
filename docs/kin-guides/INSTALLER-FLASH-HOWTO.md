> **Dropped, 26 December 2026.** CG100+ is now always `CGOS.g3a` plus its files (Kin's decision). Nothing new is built for flash. This page is kept as a record and for the recovery facts. Newest state: [13 Porting to the newest upstream](13%20Porting%20to%20the%20newest%20upstream.md).

# How to code the installer for CG100+ in flash

24 December 2026. For a programmer who has never seen this code. Setup worked once on one real calculator (875, OS 02.00) with it.
Offsets are from the start of the chip; the calculator's address is offset + 0xA0000000. State and warnings: [FLASH-CONTINUE-HERE.md](FLASH-CONTINUE-HERE.md).
Logs, patch bytes, commands: [FLASH-GUIDE.md](FLASH-GUIDE.md). Installer source: `/Volumes/Code/casio-builds/installer-flash5` (Rust, branch `flash5-setup`).
CG100+ side: `/Volumes/Code/casio-builds/flash-update` (branch `flash-update`).

## 1. The USB sequence that worked

### Packets (`src/proto.rs`: `packet`, `parse`, `data_packet`, `escape`, `checksum`, `sum16`)

    type (1 raw byte) | subtype (2 hex) | "0"                                   | check (2 hex)     no data
    type              | subtype         | "1" | length (4 hex) | data           | check             with data

- Hex is upper-case ASCII. `check` = (0 - sum of every byte after the type) & 0xFF. The upload, write and sum commands (01 56, 01 57, 01 58) end with one extra 00 byte.
- Types: 05 check, 01 command, 02 data, 03 change of direction, 06 yes, 15 no, 18 end.
- Data packets: data = total (4 hex) + number from 1 (4 hex) + escaped bytes. Escape: `\` becomes `\\`; a byte under 0x20 becomes `\` and byte + 0x20. `length` counts escaped bytes.
- `sum16` = (0 - sum of the bytes) & 0xFFFF, over the raw bytes.

| Name | Bytes |
|---|---|
| check | `\x05` `00070` |
| yes / yes, reconnect | `\x06` `00070` / `\x06` `0306D` |
| no | `\x15` `0406C` |
| change of direction | `\x03` `00070` |
| end, good / after an error | `\x18` `00070` / `\x18` `0406C` |

### USB (`src/mac.rs`; Linux `src/sg.rs`, Windows `src/spt.rs`)

- Vendor 07cf, product 6101 or 6102 (`update_identity`, `MacTransport::open`). The 24 December log shows 6102 all the way, also before the flasher. Don't rely on the number.
- If interface 0 is vendor class (FF): packets go straight over bulk. 6102 with a vendor class is an open add-in: refused.
- Otherwise mass storage: USB Bulk-Only wrappers ("USBC" 31 bytes, data, "USBS" 13 bytes; `bot`) with a 16-byte command, length at bytes 4-7 big-endian:
  C0 = status, 16 bytes back (bytes 4-7 waiting to be read, 8-11 room to write); C1 = read; C2 = write. At most 4,096 bytes in one (`CHUNK`).
  Write: ask C0 until there is room, C2, wait 5 ms. Read: ask C0 until something waits (20 ms apart), C1. Endpoints on the 875: in 82, out 01.
- macOS: administrator rights, CASIO's software and fxASPIDriver2 closed. `Uninterrupted::start` keeps the Mac awake.
- `reconnect`: close; wait for a new USB bus address, not a new product number; wait 1 s; open again. Limits: 120 s, or 300 s for the storage erase.

### Steps (`src/flash5.rs`: `on_calc` -> `run` -> `session`). Reads time out after 10 s, sums after 60 s

| # | Function | Send | Expect |
|---|---|---|---|
| 0 | `on_calc` | nothing: the .CGU's SHA-256, both OS images' SHA-256, administrator, typed ERASE EVERY FILE | |
| 1 | `stage_info` | check | yes. "no", or our own packet back: OS ERROR, stop |
| 2 | | `\x01` `07069` | yes or no |
| 3 | | `\x01` `0A05F` | yes, or `\x06` `07069`. **"no": the flasher is already running, skip 4-6** |
| 4 | | `\x01` `061001C000000000000040000000000001050` | yes. "no" (from OS ERROR): no version, go to 6 |
| 5 | | `\x01` `0106F` | 198 bytes: type 06, subtype 02, 188 data bytes, OS version at data +0x60, 10 characters |
| 6 | `stage_upload` | 01 56, data = size `0001077F`, load `8C0D2800`, start `8C0D2800`; then 02 56 packets of 4,096 bytes | yes each time; after the last one **yes, reconnect** |
| 7 | | reconnect | yes (nothing sent) |
| 8 | `stage_readback` | `\x01` `0A05F` | 6 bytes, ignored |
| 9 | | `\x01` `4F056` | yes |
| 10 | | change of direction | 01 50 with data `008000010000000000000400fls0` |
| 11 | | yes, then yes after each packet | 256 packets 02 50 of 256 bytes: **the first 64 KB of the chip**. Then change of direction |
| 12 | `gate`, `layout::probe`, `check_before_write`, `exam_off` | 01 58 questions, section 2 | yes / no |
| 13 | `write_region`, storage | 01 57, data = `01380000` `A0C80000` | reconnect answer; it erases first: 35 s on 24 December. Then yes |
| 14 | | 4,992 packets 02 57 of 4,096 bytes | yes each time |
| 15 | | 01 58, data = size, address (8 hex each), sum16 (4 hex) | yes. "no": the whole range again, at most 3 times |
| 16 | `write_region`, OS | the same with `00B40000` `A0020000`, 2,880 packets; erase 19 s | the same |
| 17 | `session` | 01 58 for every 64 KB of both ranges | yes. "no": stop and say so |
| 18 | | end, good | nothing |

Written out, the two write commands are `\x01` `571001001380000A0C800006A` `\x00` and `\x01` `571001000B40000A002000079` `\x00`.

**What the storage range holds** (`regions`, `app_region`): FF from 0xC80000 to 0x1B00000; at 0x1B00000 the record: "CGB1", 0x00001000, size, 32-bit sum of the .g3a's bytes, all
big-endian; FF to +0x1000; the .g3a; FF to the end. **What the OS range holds:** image bytes 0x20000-0xB60000, with the calculator's own 6-byte ID (chip 0x300) copied to 0xB5FE80.

**Why this order:** storage first, because a cut there leaves the old OS able to start. The storage's size is in the OS, so both must change in one session. CASIO's flasher writes the
OS marker CASIOWIN last. These two ranges also worked on 22 December. The whole job took 8 min 23 s.

## 2. Checks, cuts and rescue

Before the first write, all in `session`, all refusing with nothing written:

1. File: `read_cgu` (section 3), and its SHA-256 is in `LIVE_CGU`.
2. `gate`: ID "875" at 0x300; the 64 KB read back equal the image's, byte for byte; the sum question says yes to right sums and no to wrong ones (`holds`); the same data does **not** show at
   0xA1000000 (that would be a 16 MB chip, where storage addresses come round to the start-up code).
3. OS 02.00: said by the calculator, or read at 0x20020 with one-byte sum questions (`is`).
4. Setup only (live builds): storage is the 15 MB kind, or there is no complete OS, or this layout is already there.
5. `exam_off`: Exam Mode's log at 0xB20000 says off. Only skipped if CASIOWIN is missing.
6. `Fence`: every packet goes through it. A 01 57 passes only with a range in `Op::allowed`. `write_region` also refuses anything under 0x20000, past the chip, or not in 128 KB blocks.

A yes to 01 58 means the bytes on the chip add up. 16 bits can miss errors, so CG100+ has its own 32-bit sum, checked at every TOOLS.

| Cut | The calculator has | Way on |
|---|---|---|
| before 13 | everything as before | start again |
| 13-15 | old OS, storage partly erased | RESTART, OS Update, the job again. Never "Tout initialiser" |
| 16, cable and batteries still in | no OS, flasher perhaps still in memory | the job again, no RESTART: step 3 finds the flasher |
| 16, then restarted | OS ERROR | rescue, below |
| after 15 of the OS | complete | nothing to do |

**Rescue** (`proto::unstick`): in OS ERROR both USB directions can share one buffer, because two old pointers at 8C04A59C and 8C04A5A0 are freed twice.

1. As the very first bytes, with no status question and no read (`write_blind`): check. Wait 400 ms.
2. In one transfer: 01 56 with size `00000010`, load and start `8C0D2800`, **without** the extra 00; then 02 56, 1 of 1, with
   `D1 02 E0 00 21 02 11 01 AF FE 00 09 AC 04 A5 9C`. It writes 0 to both pointers and loops: the screen freezes.
3. RESTART, back to OS ERROR, then the write job at once.

- First, because any question's answer lands in the shared buffer (try 1 failed so). No normal start in between, because the OS very likely uses that memory again (try 2 failed so).
- Try 3 passed: the flasher loaded from OS ERROR and read flash. **Writing from there is untested.** The full steps are `RECOVERY.txt` in `flash5-setup-875`.

## 3. Building the pieces

### A new CG100+ version (the usual case: no OS image change)

1. `source /Volumes/Code/cg100-plus/.work/env.sh; cd /Volumes/Code/casio-builds/flash-update; ./build.sh cgos` (at most 3,633,152 bytes).
2. `python3.13 flash5/tools/mkupdate.py make cgos/CGOS.g3a NEW.CGU --version "1.1.0 name"`; `mkupdate.py show NEW.CGU`.
3. `shasum -a 256 NEW.CGU`: put it in `LIVE_CGU` in `src/flash5.rs`, and change the commit number in the "file: CG100+" line of `on_calc`.
4. Self-test, build with `--features flash5-setup`, copy the program and .CGU, renew `SHA256SUMS` (START.command refuses to open otherwise).

The self-update on the calculator doesn't look at `LIVE_CGU`. It takes any .CGU that passes its own checks.

**.CGU**, big-endian: 0 "CGU2"; 4 CRC-32 of bytes 8-63; 8 "875",0; 12 "02.00.0000",0,0; 24 0x01B00000; 28 0x00500000; 32 size; 36 CRC-32 of the .g3a; 40 version (24); 64 the .g3a.
"CG100+" must be at .g3a +0x40. Size 0x7002 to 5,238,784.

### Updater, launcher, TOOLS add-on

- `CG_TOOLCHAIN=... sh flash5/upd/build.sh` -> `upd.bin`. Runs at 0x8C780000, at most 0x4000 bytes.
- `CU_LOADER=<cu-loader at 3be15fe> CG_TOOLCHAIN=... sh flash5/launcher/build.sh` -> `mpm.bin` (at most 64 KB) and `blob-builtin-02.00.bin`. It must end below 0x8C7F4000 in memory; the script checks.

### The OS image

    python3.13 tools/make-flash5-patch.py STORAGE_IMAGE upd.bin mpm.bin blob-builtin-02.00.bin assets/flash5/flash5.patch

STORAGE_IMAGE is `os-2.00-cu-875-storage.bin`, unpacked by `payload::get`. It has CASIO's OS: never in git. The script puts in:

| Offset | What |
|---|---|
| 0xAC0000 | "CGUR", size, sum, 0, updater |
| 0xAE0000 / 0xAF0000 | "CGL1", 0xA0AF0000, size, sum / launcher |
| 0xB00000 | TOOLS add-on, its launcher pointer set to 0xA0AE0000 |
| 0x19B7F8, 0x19B802, 0x27ED86, 0x349EAB, 0x34A050, 0x34A276, 0x6C168A | storage size: 116 blocks, 94 for files, and the number of blocks "Tout initialiser" erases |
| 0xB5FFF8 | the OS checksum |

**Checksum** = (sum of bytes 0x20000-0xB20000 + sum of bytes 0xB5FEF0-0xB5FFF8 + 0x2FD0) mod 2^32, big-endian. The script first proves the formula on the old image. A wrong one stops the OS at its
own update screen. Then put the printed SHA-256 in `IMAGE_SHA` (`src/flash5.rs`) and run the emulator again (`scripts/queue10.sh`).

`flash5 image FILE.CGU OUT.bin` makes the 32 MB for the emulator. Features: `flash5` = tests only, `flash5-live` = check, dump, rescue, `flash5-setup` = everything.

## 4. Updating the updater

**NOT BUILT. Today's code can't do it.** Three things stop it:

- `Op::allowed` has no range for it, and the self-updater refuses everything outside 0x1B00000-0x2000000 (`inside()` in `upd.c`). That limit should stay.
- The updater (block 0xAC0000-0xAE0000) is inside the OS checksum. The checksum is in another block, 0xB40000-0xB60000, so both have to change.
- `has_os` compares the whole OS with the one built-in image. After a new updater, an old installer says "doesn't have the 5 MB layout", and `Update` with a new installer refuses an old updater.

Only Setup with a new image can do it now, and that erases every file.

### Build this first: write the OS only, keep the files

A new job, `Op::Os`: only A0020000 + B40000. That range has worked twice on the real 875, and the storage size stays the same, so files and CG100+ stay. It also brings a new launcher and TOOLS add-on.

1. `Op::Os => &[OS]` in `allowed`; `wipes()` false; its own arm in `regions`. In `session` use `BACK_WITHIN` and part 1 of 1 (`on_calc` and `advice` count parts as storage first: fix both).
2. Before it: the OS on the calculator must be a **known 5 MB layout image**. Replace `IMAGE_SHA` by a list `LAYOUTS: [(version, patch, sha)]`, `has_os` by `which_layout() -> Option<version>`. Never on
   another storage size: that is what broke the 875 on 21 December.
3. `Update` accepts any image in the list.
4. Exam Mode must be off: writing the OS blanks its log.
5. A cut: OS ERROR, then rescue. Same risk as Setup's part 2, about 3 minutes.

### Later, and only after emulator work: two blocks

Write 0xAC0000 (128 KB), then 0xB40000 (128 KB, checksum). Seconds instead of minutes, but:

- CASIO's flasher has never been seen here taking a one-block range.
- A cut between them, or in the first: wrong checksum. In the emulator the OS then waits in its update screen, where the cable works. With 0xAC0000 blank it looked like a normal start for 300 million
  steps; the end wasn't seen. A cut in 0xB40000: that block blank crashed. **So this isn't safe as it is.**
- 0xB40000 also holds the calculator's ID (0xB5FE80), so its own bytes go back in. 0xB20000 (Exam Mode's log) is not touched.
- Better: reserve 32 KB of 0x80 bytes in 0xAC0000 in the next full image. Later updaters change those bytes so that the block's sum stays the same. Then the checksum doesn't change, and one block is enough.
  Today's block is almost all FF, so its sum can't be raised, only lowered: there is no such room yet.

Don't let the calculator write this block itself: a cut would take away the updater and the start in one go.

### Version and compatibility

- The header "CGUR", size, sum, **0**: use the 0 as the updater's version. `updater()` in `launcher/update.c` ignores it, so old launchers keep working.
- Must stay the same between CG100+, launcher and updater (`upd/upd.h`): note at 0xAC7FFE40 ("CGUP"), file at 0x8C200000, updater at 0x8C780000, stack 0x8C7DF000, "CGU2", "CGB1", and
  `upd_main(header, bytes, bar)`: bar NULL only checks. Size 256 to 0x4000. If one has to change, change the magic too, so an old part refuses instead of misreading.
- A new CG100+ must run with the old updater, because people update CG100+ first. A new updater must take old .CGU files.
- `cgu_here()` (`cgos/src/cgupdate.c`) only looks for "CGUR". Show the version on the CG100+ Update page.

### Order and tests

Order: write the updater; emulator (`region.sh updates`, `cuts`, `refuse`); new image and SHA; emulator start, TOOLS, update, cut; mock; `Op::Os` on Kin's 875 only after Kin's yes.

Tests to add to `selftest`: Op::Os on each known layout, exact, storage and CG100+ byte for byte unchanged; refused on stock, 15 MB, 876, Exam Mode on; cut at 5 places, OS ERROR, rescue, again; every other range refused; old
CG100+ with new updater and the other way round (emulator); updater header damaged: TOOLS says "The updater is missing" and nothing is written.

## 5. Another model or OS

**The 876 needs its own study. Don't send any of this to one.** To find again, for each model and OS:

| What | Now | How to find it |
|---|---|---|
| start-up code, ID | 0-0x20000, 0x300 | step 11 gives the first 64 KB; compare with a known image |
| chip size | 32 MB | the 0xA1000000 question in `gate` |
| OS range, version, ID copy | 0x20000-0xB60000, 0x20020, 0xB5FE80 | the official update file |
| checksum | 0xB5FFF8, formula above | make it for the untouched image first; it must match |
| free blocks | 0xAC0000, 0xAE0000, 0xB00000 | all FF in the official image, **and** never written by the OS in the emulator |
| Exam Mode log | 0xB20000 | the code that writes 0FFF records; compare before and after in the emulator |
| storage size | 7 places | follow the storage's start-up and erase code; `tools/make-storage-875.py` shows the 875's |
| "Tout initialiser" count | 0x19B802 | the loop that erases all blocks. The easiest one to miss |
| OS functions | `launcher/build.sh` (TARGET_X, OPEN, READ...), cu-loader's OS table | cu-loader knows 02.00 and 02.20; others by comparing code |
| rescue pointers | 8C04A59C, 8C04A5A0 | the start-up code's USB start; the 876 has the same two |
| hidden service menu | AC + key + BACK | read the start-up code before giving anyone key steps |
| flash commands | unlock at 0xAAA / 0x554, 32 bytes | the OS's own erase and write code |
| flasher | loads at 8C0D2800 | CASIO's update program for that model |

Then: new patch, new SHA, model and OS in `upd.c`'s `check`, `mkupdate.py` and `read_cgu`, the mock, the emulator, then `check` on the calculator before any write.

## 6. What is proven, and traps

| | Real 875 | Emulator | Pretend calculator |
|---|---|---|---|
| check, flasher upload, read-back of 64 KB | yes | - | yes |
| setup: both writes, both read-backs | yes, once | the finished image only | yes |
| the new OS starts, TOOLS opens CG100+ | yes | yes | - |
| rescue, then reading from OS ERROR | yes | keys and screen only | yes |
| rescue, then writing | **no** | no | yes |
| self-update, cut and reinstall | **no** | yes | - |
| update by cable (5 MB range alone) | **no** | no | yes |
| back to CASIO's OS with this program | **no** (22 December: another program, same ranges) | no | yes |
| dump of 32 MB | **no** | its changed code, in an interpreter | yes |
| add-ins from CG100+'s HOME in this layout | **no** | no run found | - |
| Exam Mode refusal | **no** | TOOLS only | yes |
| "Tout initialiser", updating the updater, 876 | **no** | no | no |

**Traps**

- **Exam Mode:** `0FFF95FF` at 0xB20000 is Exam Mode **on**, not a factory value. Leave FF in images. Writing the OS blanks the log, so refuse while it's on. Never clear or hide it for anyone.
- **Old checksum:** any changed byte in 0x20000-0xB20000 needs a new checksum, or the OS stops at its update screen.
- **Storage size without a wipe:** this broke the 875 on 21 December. Size and full erase go together, in one session.
- **The 61-block erase:** the OS's "Tout initialiser" has its own count. If it stays at 61, the end of a bigger storage keeps old data and the storage breaks.
- **32-byte writes:** the updater writes at most 32 bytes, inside a 32-byte line. 512 at once fails on some chips.
- **Questions before the rescue** spoil it. So does a normal start after it.
- **An old program:** after a build, copy it and check its SHA-256. An old one was tested by mistake twice.
- **The normal installer** must not run on a calculator with this layout.

## Extra: add-ins in this layout (read from the code, not tested)

- HOME lists `*.g3a` in storage (`home_addins_load`, `cgos/src/home.c:199`, + on, at most 24) and ends with code 0x40 + its place (`cgos/src/main.c:78`).
- The launcher's `launch()` starts that one and then `home`, the place CG100+ had (cu-loader `launch.c`). That is the copy in flash: `builtin_add()` in `builtin.patch` puts it in `CGOS.g3a`'s place or last.
- Memory as before: small add-ins are copied to RAM, bigger ones run from storage.
- The list itself: hold BACK while pressing TOOLS (`menu_run`, `launcher/menu.c`): update list, then BACK.
- eActivity is still `EACT.g3a`. Missing: "EACT.g3a is not in storage", with Open My Files (`home_eact`, `home.c:595`).
  A build from the same source but for icon colours: `/Volumes/Code/casio-builds/iceman-20261224/EACT.g3a`, 2,985,652 bytes, SHA-256 2829485b786468215e8e24806d1835cea80dbc4845f0f8720f65b2e79db9020c.
  To build it: `./build.sh eactivity` in `flash-update` (command from `build.sh`'s form for `cgos`; not run here).
