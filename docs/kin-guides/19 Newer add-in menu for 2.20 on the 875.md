# Newer add-in menu for 2.20 on the 875

Written by Claude for Kin, 29 December 2026. **UNTESTED on a calculator. You decide whether to flash it.** Everything below ran only in the emulator and with a pretend calculator.

## Why

CG100+ since 2.0.0 wants a newer add-in menu (`mpm.bin`) and the OS that belongs to it. The installer that wrote your 15 MB (`casio-unlocked-220`) has the older menu, from 1.0.2. A new installer with the older menu would ask for an OS write again and again. Your calculator works as it is: nothing is broken, and there's no hurry.

What you get: ON can open CG100+ straight away, and the installer can update CG100+ and eActivity normally.

What you don't get: your own mpm changes (icon grid, themes, add-in info, settings). They are a separate build, `cg100-plus/mpm-menu`, made from the 1.0.2 loader source. Upstream hasn't published the source of the newer loader.

## What changes in the flash

624 bytes of the OS part, compared with the image you flashed on 27 December: the jailbreak's own code and the checksum. The 15 MB storage part and the Initialize All fix are the same. Nothing below 0x20000 is written.

## What's in this build

CG100+ 2.0.2.1 from casio-latest 28884437, without Giac: Vietnamese and its school pages, hidden part files, Tables and Trace for equations in x and y. eActivity and Science (`.CGVNSCI.g3a`) of the same version. Prizoop also starts on OS 2.00 now.

## Steps, only if you decide to

CASIO's driver off, batteries good, and copy the calculator's files to the Mac first (USB Flash).

1. A trial that writes nothing. Calculator in OS Update, then:

   ```bash
   sudo /Volumes/Code/casio-builds/os220-875/casio-unlocked-204-UNTESTED dryrun storage
   ```

   It should name model 875, 02.20, `os-2.20-cu-875-storage.bin`, and say `(files stay)`. If it says `storage blanked` instead, or stops, don't go on: send me the text. Afterwards: cable out, RESTART.
2. Open `casio-unlocked-204-UNTESTED`, press Get permission. "Legacy storage" stays unticked. If it offers an update of itself, press **Not now**.
3. Calculator in OS Update, press Jailbreak. About 8 minutes. Don't touch the cable, calculator or Mac. The storage has the same size, so it isn't blanked and the files stay.
4. It asks for USB Flash and copies the newer `mpm.bin`. Then update CG100+ there: it says 2.0.2.1. For eActivity and Science, tick them in Games and apps.
   - The part files now have a dot in front (`.CGMATHS.CGP`), so Memory hides them. The installer takes the old ones without a dot off by itself: after the new ones are read back, or first when 15 MB can't hold both. An old `Science.g3a` goes too.
   - With every language, CG100+ takes 8.6 MB, eActivity 4.2 MB and Science 0.2 MB. If it says there isn't enough space, untick languages you don't use.
5. Check: HOME, TOOLS opens the add-ins, CG100+ opens, your files are there, the storage shows about 15 MB.

## The way back

The same steps with `/Volumes/Code/casio-builds/os220-875/casio-unlocked-220`: it writes the image that works on your 875. The storage has the same size, so the files stay. The newer `mpm.bin` also starts add-ins under that OS, and the older one too (both tried in the emulator). Don't press anything about CG100+, eActivity or repair in that old installer: it has an older CG100+ and doesn't know the names with a dot.

Not tried: this newest CG100+ under the old image. If CG100+ doesn't start after going back, use the add-in menu's other apps as usual and tell me.

If the write stops or OS ERROR shows: page 16, "If it stops" and "Rescue, from OS ERROR". The same rules hold. Either installer can finish a write that was cut off.

## What was checked

| | Result |
|---|---|
| Upstream's 2.0.4 download | SHA-256 matches the one upstream publishes; unpacked, never run |
| Self-test with a pretend calculator | 581 checks pass, 1 fails: "this is the 875 image that was tested". That one is right until you have run it |
| Emulator, this build's files over the old 15 MB setup | menu shows CG100+, eActivity and Science; CG100+ opens; restarts fine |
| Emulator, this build's eActivity and Science on an empty calculator | both open |
| Emulator, back to the old image (with this morning's files, before the names got a dot) | files stay, menu and CG100+ open |
| USB, Exam Mode, opening CG100+ with ON | not tested |
| A real calculator | **not tested** |
