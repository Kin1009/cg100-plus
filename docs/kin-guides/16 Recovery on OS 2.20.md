# Recovery on OS 2.20 (875)

> Written for the installer `casio-unlocked-220`. The rescue rules hold for every installer. Step 5 of "Installing" is only for that old one: it copies only `CGOS.g3a` and doesn't know the dotted part names, so don't use it for CG100+ any more.

Written by Claude for Kin, 27 December 2026. The installer for 2.20 is finished and its self-test passes, with a pretend calculator. **Kin installed the 15 MB with it on the real 875 on 27 December, and it works.** Recovery with 2.20 has not been needed or tried on a real calculator. Only Kin runs anything against the calculator.

Read this before the first write. The whole write takes about 8 minutes: first the storage is blanked (every file goes), then the OS is written. The start-up code (below 0x20000) is never written.

## Before you start

- Copy every file off the calculator.
- Fresh batteries, Mac on its charger, sleep off, no hub if you can.
- CASIO's driver OFF. It has to be off for our tools, and on for CASIO's own.
- Calculator in OS Update, with no green border or R on the screen (that is Exam Mode).

## Installing

The installer is `/Volumes/Code/casio-builds/os220-875/casio-unlocked-220`. It contains CASIO's OS: never share it. If it offers an update of itself, press **Not now**: the public one doesn't know 2.20 on an 875.

First a trial that writes nothing. Calculator in OS Update, then in Terminal:

```bash
sudo /Volumes/Code/casio-builds/os220-875/casio-unlocked-220 dryrun storage
```

It should name model 875, 02.20 and `os-2.20-cu-875-storage.bin`. (Kin ran it on 27 December: it passed.) If it stops with an error, don't install. Afterwards: cable out, RESTART.

Then the real one:

1. Open the installer and press Get permission. Leave "Legacy storage" unticked for 15 MB. Calculator in OS Update, press Jailbreak. It writes nothing yet.
2. It asks for USB Flash, to copy the files off the calculator. It keeps them on the Mac and puts them back at the end.
3. It asks for OS Update: press Jailbreak again. This is the write, about 8 minutes. Don't touch the cable, calculator or Mac.
4. It asks for USB Flash again, puts the files back, and copies the add-in menu (`mpm.bin`). Add-ins work from here, without CG100+.
5. For CG100+: tick it there, then copy everything in `/Volumes/Code/casio-builds/os220-875/for-calculator` onto the drive too. The installer copies only `CGOS.g3a`, and CG100+ always needs `CGMATHS.CGP`. All the files there are from the same build.
6. Check: HOME, then TOOLS opens the add-ins, and the storage shows about 15 MB.

## If it stops

First: don't unplug, don't press RESTART. Read what the installer says.

| What you see | What the calculator has | What to do |
|---|---|---|
| It says nothing was written | everything as before | Unplug, RESTART |
| It stopped while blanking the storage | the OS is there, the files are gone | Plug in and do the same job again. After a RESTART: OS Update first. Never "Tout initialiser" |
| It stopped while writing the OS, still in update mode | no complete OS | Leave the batteries in. Plug the cable back in if it came out, and do the same job again, **without** RESTART |
| It shows OS ERROR | no complete OS, and it was restarted | Rescue, below |
| Done, but it says File System ERROR | the OS works, the storage doesn't fit it | RESTART, OS Update, then Erase and restore |

After a cut write the calculator can't say which OS it had. The new installer then writes 2.20 on an 875.

## Rescue, from OS ERROR

1. Cable out, press RESTART. It goes to OS ERROR by itself.
2. Plug in, and press Rescue **first**, before anything else. The screen freezes. That's right. If the installer only shows the Rescue button after a try, that try has used the USB once: cable out, RESTART, then plug in and press Rescue.
3. Cable out, press RESTART. OS ERROR again.
4. Plug in within a minute and start the write.

If the calculator doesn't start but doesn't show OS ERROR either: cable out, hold HOME, 4 and AC, press RESTART, let go after 2 seconds, hold 9 for 2 seconds, then x for 2 seconds. **Only those keys. Never AC and BACK together:** a hidden menu can erase the chip.

## What is proven, and what isn't

| | On Kin's 875 | Elsewhere |
|---|---|---|
| Erase and restore with 02.00, from update mode | yes, 22 and 25 December | |
| The same with 2.20 | **no** | see page 14 for the emulator tests |
| The 15 MB jailbreak with 2.20 | **yes, 27 December** | Kin's 875 |
| Rescue, then reading from OS ERROR | yes, 24 December | |
| Rescue, then **writing** from OS ERROR | **no** | pretend calculator only |

So the one bad case is a cut during the OS part followed by a RESTART or empty batteries. If Rescue doesn't work there, no other way back is known.
