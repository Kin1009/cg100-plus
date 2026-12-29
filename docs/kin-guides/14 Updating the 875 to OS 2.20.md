# Updating the 875 to OS 2.20

> **Done on 27 December:** the 875 runs OS 2.20 with 15 MB of storage. This page is the record of how. The "safe order" and "will need" parts are not work to do. Current flash steps: [34](34%20Installer%20and%20calculator.md).

Written by Claude for Kin, 27 December 2026. Only Kin runs anything against the calculator.

> **27 December, 07:29:** Kin says 2.20 is working on the calculator, with CASIO's driver on. So the updater does accept this 875. No log of `recover875 full` from today was found, so the old 15 MB storage may still be under 2.20. Don't change files on it until that is known.
>
> **Next, the dump:** driver OFF, calculator in OS Update, then `sudo /Volumes/Code/casio-builds/flash5-setup-875/flash5-setup-875 dump`. It only reads, has no OS version check, and saves to `~/casio-dumps`. It has not finished on a real calculator yet (the only try, 25 December, found no calculator).

> **27 December, 08:20: the dump is done.** `~/casio-dumps/875-20261227-073327.bin`, 32 MB, SHA-256 checked, OS 02.20.0000. It is private: never share or commit it. Everything for 2.20 is in `/Volumes/Code/casio-builds/os220-875` (also private). If a write goes wrong: page 16.

## What the dump showed

- The storage is CASIO's own size, 4,766,208 bytes, so the old 15 MB system is no longer in use.
- The start-up code is the same as on 02.00, except 8 bytes of the calculator's own number.
- The OS is the 876's 2.20, except the model marker at 0xB5FE80 and the checksum.
- Checksum at 0xB5FFF8, same sum as on 02.00, but the constant is 0x0FF0.
- The storage settings are at 0x3AEF02 (0x349EAA on 02.00). The 876's 2.20 patches fit at the same places.
- The storage still holds leftovers of the old 15 MB system from 0x1420000 on, so 15 MB storage has to be installed with a full wipe.
- `0F FF 95 FF` at 0xB20000 means Exam Mode is ON. Normal is all FF.
- File functions in 2.20: open 0x803985FC, close 0x8039877A, read 0x80398AEE, create 0x80398C1C, write 0x80398CCA, delete 0x80398F3E.

**Emulator tests, 27 December (nothing has been on a calculator yet):**

| Test on the 15 MB storage | Result |
|---|---|
| Start and first questions to HOME | works |
| Fill it completely, delete and rewrite files | 52 files, 14.8 MB, all correct |
| Restart with it full | all 52 files correct |
| Initialize All with it full | frees the space; 10.8 MB written afterwards is correct, also after a restart |
| Add-in menu with only `mpm.bin` in storage | opens (TOOLS on HOME), Duet runs |
| CG100+ (commit 089b921b, 2,071,640 bytes) with 4 of its packs | welcome, HOME and Graph&Table work |

The 4.7 MB unlocked version starts, opens the add-in menu and keeps its files after a restart.

- **Add-ins need only the unlocked 2.20 and `mpm.bin`**, not CG100+.
- After Initialize All the emulator stays on the "OS update" screen until a restart. CASIO's unchanged 2.20 does the same there, so our changes don't cause it. What a real calculator shows there is not known.
- Initialize All also erases 0xB80000-0xBDFFFF. That is CASIO's memory backup, and the unchanged 2.20 does it too.
- Not tested: the USB drive, and Exam Mode with our image.

## Why the update said "Update failed"

CASIO's USB driver for the Mac (`com.casio.driver.fxASPIDriver2`) is switched off. The updater can reach the calculator only through it.

- `systemextensionsctl list` shows it as `[activated disabled]`.
- On 27 December, 07:03 to 07:05, the Mac's log says "cannot be launched; it is being unloaded" each time the calculator was plugged in.
- Our own flash guides said to switch it off, and the setting last changed on 23 December. That this is the reason is a guess, but it fits.
- The updater's code gives the same result when it finds no calculator, before it sends anything. So those tries very likely wrote nothing.

**The rule:** driver ON for CASIO's own programs, OFF for our own flash tools.

## Don't only switch the driver on

The last log says the calculator has the **15 MB system**, not CASIO's own one: jailbreak verified 25 December 18:01, drive size 15,028,224 bytes at 18:03 (`/Volumes/Code/casio-unlocked/target/release/casio-unlocked.log`). No newer log was found.

CASIO's updater writes the OS only (0x20000 to 0xB60000). It does not wipe storage. So 15 MB storage would stay behind under an OS that expects 4.7 MB. Changing the size without a wipe is the likely cause of the brick on 21 December.

## The safe order

1. Copy every file off the calculator. The next step erases them.
2. With the driver still off, put CASIO's own 02.00 back with blank storage: `recover875 full`. It did this on this calculator on 22 and 25 December.
3. Check that it starts and shows about 4.7 MB of storage.
4. Switch the driver on: System Settings > General > Login Items & Extensions > Driver Extensions. Restart the Mac if it is still refused.
5. Close Screen Receiver, then run CASIO's updater.
6. Check the version, then make the dump before anything of ours is installed.

## If a write stops partway

- Neither tool writes the start-up code (below 0x20000), so OS ERROR should still appear and a new write should be possible.
- Leave the cable and batteries in and don't press RESTART. Run `recover875 full` again.
- On 25 December a write from another tool was rejected (12:57), and `recover875 full` then completed (13:04). That was with the OS on the calculator being replaced at that moment, still in update mode.
- **Not proven:** a write from the OS ERROR screen after a real cut-off, and going back from 2.20 to 02.00 on this calculator.
- On OS ERROR: only HOME, 4, AC, then 9, then x. Never AC and BACK together. See RECOVERY.txt in `/Volumes/Code/casio-builds/flash5-setup-875`.

## What the 2.20 updater does (read from its code)

- Uploads a flasher to 8C0D2800, reads back the first part of flash, compares the model and the version, then writes 0xA0020000, length 0xB40000, in 4 KB packets with up to 3 tries.
- The image inside carries the ID "875", and version 02.20.0000. So it should accept this calculator. Not tried.
- The last part of the update routine (the final checks) was not read line by line.

## What expanded storage on 2.20 will need

- Kin's dump. **Don't use `/Volumes/Code/casio-tools/temp/agentC_os_2.20.bin`:** it is 12 bytes short, so nearly every address in it is 12 too low. Never flash or patch it.
- The places that set the storage size, found again (the 02.00 ones are in `make-storage-875.py`), the driver's read, write and erase limits, the memory for its block table, and the full-erase count.
- CASIO's checksum at 0xB5FFF8. For 02.00: sum of bytes 0x20000-0xB20000, plus 0xB5FEF0-0xB5FFF8, plus 0x2FD0. Check it on the untouched 2.20 dump first.
- A test in the emulator, then a wipe on the calculator together with the first install.
- CG100+: `os_rom()` in `osfont.c` maps OS addresses between versions. cu-loader's table already knows 02.00 and 02.20.

## After the 15 MB jailbreak (27 December, evening)

- Kin confirmed the 15 MB jailbreak with 2.20 on the real 875.
- eActivity for 2.20 is two files in `os220-875/for-calculator`: `EACT.g3a` and `CGEACT.CGP`. Without `EACT.g3a`, HOME has no O cell. In the emulator it opens from HOME, saves a page and opens it again. Not tried on a real 2.20 calculator yet.
- Don't update CG100+ with the official installer 2.0.2 while eActivity is on the calculator: by its code it takes `CGEACT.CGP` for a broken CG100+ part and deletes it. Our branch `os220-875-v2` fixes that.
