# REPORT v210newcore: CG100+ starts again by itself when its own files were replaced

**Release: 2.1. After a USB Flash session CG100+ looks at CGOS.g3a. Another build: "CG100+ was updated. It starts again now.", and the new one runs two seconds later plus its start, without
Casio's HOME. Checked in the emulator with Casio's OS 02.20 and in the simulator. Nothing here has run on a real calculator.**

![The session, the box, the new CG100+, Computer Science](../shots/v210newcore/restart.png)

## What was wrong

CG100+ runs from a copy in RAM. A computer that replaces CGOS.g3a and the parts changes the storage only: the old core went on, and the new parts are not its own.
Seen again in the emulator with the released 2.0.0 and this build's files copied over it: "Can't open Computer Science / It's from another version of CG100+". HOME, [TOOLS], Exit CG100+,
then [EXE] on its icon cured it: Computer Science opens, and the sum typed before is still there.

![2.0.0 with 2.1 copied over it, then left and opened again](../shots/v210newcore/old-2.0.0.png)

## What changed

1. **The look** (`core_look`, cgos/src/usblink.c), after each USB Flash session. It reads the file where it lies in flash. A .g3a has its size and the sum of all its bytes in its header, so a
   cut-off or damaged one is known. Then the set mark and the build's name are compared with those of the one that runs. 0.15 s in the emulator, after a page that is up for about a second.
   - The brief said to compare the set mark. That alone misses updates: it is made from the parts only, so a build that differs just in the core has the same one. Hence the build's name too.
     The other way round, the same source built twice counts as another build and starts again once; that does no harm.
2. **Another build:** the box for two seconds or until a key, then out with code 3. The loader has always taken that as "it has replaced itself" and starts the file anew, so no new loader is needed.
   Settings and variables are saved before the session. After it the old core has no key wait before it is gone, and saving happens only in those: it writes nothing.
3. **Cut off, damaged or gone:** no restart. "CG100+'s file is damaged" (or "is missing"), "Repair it with Casio Unlocked", and the running one goes on.
4. **A part of another build:** "Computer Science is from another version of CG100+", then "Exit CG100+ and open it again. If this comes back, repair it with Casio Unlocked". In five languages too.
   The old first line, "Can't open Computer Science", is gone from this message: with it the text was longer than the box, and the translation took the whole message for the part's name.
5. **Files over CG100+'s own link:** nothing to do. Every upload ends in a restart already (`put_end`, lib/remote.c).

![Damaged, missing, a part of another build](../shots/v210newcore/messages.png)

The words in the six languages: [1](../shots/v210newcore/languages1.png), [2](../shots/v210newcore/languages2.png).

## The ways that were compared

| | why (not) |
|---|---|
| **code 3 to the loader** | there since 1.0, the self-test and Show Me use it at every check; no Casio HOME |
| the OS's own restart (as lib/usbguard.S) | Casio's start-up in between, and HOME only with Start in CG100+ on |
| only say "exit and open it again" | what 2.0 needs; people don't read it |

## 2.0.x with 2.1 copied over it

That core can't be changed: it goes on running after the drive is ejected and says nothing by itself. Parts not opened yet say "It's from another version of CG100+"; what is open goes on. Its settings
and variables are safe. It is right after Exit and opening it again, or after RESTART. So the installer's last page should say it. The words, for whoever does the installer (not changed here):

> **One last step on the calculator**
> If CG100+ was open while you updated: press HOME, then TOOLS, choose "Exit CG100+", and press EXE on the CG100+ icon. Now the new version runs.

It is only needed when the calculator had 2.0.x or older; from 2.1 on it happens by itself.

## How it was checked

- cgos/tests/v210newcoretest.py, new, 64 checks. In the emulator, with the files replaced through the OS while the session's last page is up: a new core with a new part, a new core alone, the same
  build again, nothing copied, a core cut off, one with a byte changed, one deleted, a part alone; and with CG100+'s own session pages. Compared: which build runs, every picture on the panel (Casio's
  HOME is on none), the sum typed before, Computer Science. The words of the four messages in six languages, inside their box.
- The new build in that suite is this one with another mark and name and right sums. The run with the real 2.0.0 release was made once, by hand.
- The emulator has no computer that writes the drive: the files are put there by the OS's own calls. Its flash speed is not the calculator's.
- Suites: see the end of this file.

## For a real calculator (in DEVICE-TODO.md)

A new build copied from inside CG100+; the same one again; the time of the look; CGOS.g3a deleted.

## Notes

- No notes were in the inbox. No other repository was touched, no branch made elsewhere.
- The new code is under 1 KB. CGOS.g3a: 2,084,652 bytes of 2,097,152 (it was 2,089,308: how well it packs moves by more than that).

## Suites

tests/run.sh --touched on the commit before this one (which adds only this text and groupstest's higher number to baseline.txt): 304 of 305 suites at their baseline or better, v210newcoretest 64 of 64.
All four builds without errors.

**One is below, and it is so on main without this job:** v200teartest 234 of 235, "pace: files, OLED full: 43 frames, 45 before" (44 are needed). It is the same on every run. Measured with the panel's
scan started at ten different points, frames in 2.6 s of a held key in a list of files:

| | 0 | .1 | .2 | **.3 (the suite's)** | .4 | .5 | .6 | .7 | .8 | .9 | average |
|---|---|---|---|---|---|---|---|---|---|---|---|
| this branch | 44 | 44 | 44 | **43** | 43 | 44 | 44 | 44 | 44 | 44 | 43.8 |
| main (6a25f58) | 44 | 43 | 44 | **43** | 43 | 43 | 44 | 44 | 44 | 44 | 43.5 |

So this job made nothing slower, but 2.1 has come down from 45 to about 43.5 since that number was recorded on 24 December. Neither the test nor its baseline was changed here: it wants a job that finds
what took the frame and a half.
