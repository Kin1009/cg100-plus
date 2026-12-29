# v210land: 2.1 on main

Everything finished for 2.1 is together on one branch, on top of the newest `main`: the nine branches of [v210merge](REPORT-v210merge.md), [v210practise](REPORT-v210practise.md),
and what `main` got meanwhile (the CAS app's last passes, USB Flash in CG100+'s own pages, the notes' search). **Nothing here has run on a real calculator**: simulator and emulator only.

## A better path

**2.1 with everything ticked does not fit a calculator without the 15 MB unlock.** It holds 4,718,592 bytes in all.

| bytes | |
|---|---|
| the core and every part (no giac, languages or subject notes) | 4,965,152 |
| what is ticked by itself | 4,814,880 |
| the core and A-level Maths alone | 3,092,204 |

So the installer ticks only what fits, and CAS and Documents not at all. **[PARTS-FORMAT.md](../PARTS-FORMAT.md) says so; the installer itself still has to do it.** Leaving out GCSE
(229 KB) or Further Maths (472 KB) is enough, so the subjects the owner takes are the natural choice.

**The core has 11,080 bytes left** of its 2,097,152. The next bigger thing should be a part from the beginning. If the core itself needs room, "what fits the line" in Calculate's TOOLS
(`fits.c`, 10 KB) is next to move out. It is still in the core so that the first TOOLS doesn't have to wait for a part.

## 1. v210merge and main

**Why it was not landed:** four pictures of `main` (`cgos/tests/homes4_frames`) were gone without a commit deleting them. They were Identity Check's, which 2.1 replaces with Check My Working, and
nothing reads them. They are deleted in a commit of their own that says why (4ebd091dd). Two more pictures are gone too, each deleted by the commit
that replaced its screen (ded7aa890, d1917494e). Nothing else of `main` is missing.

## 2. The CAS app

It looks and works as on `main`. Where both had changed the same place, both are in.

- **Check My Working is in the CAS app's TOOLS** (row 7), with the last two lines filled in.
- **"Why?" works in its Working**: OK lights a line, OK again says why.
- **Mended:** Check My Working judged in Calculate's angle there. sin(x+π) → -sin x was "Doesn't follow" in degrees; the CAS app works in radians. Calculate's own setting stays as it was.

Units and "what fits the line" are not in its TOOLS: the CAS app has menus of its own for the second, and units are not part of its algebra.

## 3. Practise, and the frame that came 16 ms late

**What decides it:** a key wait reads the keys and then sleeps. A key that went down in the few microseconds between the two was taken for a key that is held, and the wait slept a whole
16 ms on it. In the emulator, a key 6 to 22 µs after the read came 16.2 ms late. Where the linker puts things decides whether a test's key falls there: so one build passed and the next didn't.

**Mended** in `lib/keys.c` and `lib/sys.c`: the wait looks once more before it sleeps. Now the latest key in the same sweep is 0.14 ms late. This was in every build, not only in Practise's. By
these times it is at most one key in a thousand.

**The test is stricter than before.** `v200caretemutest` had been allowed one late frame on `main`; that allowance is out again: 14 of 14. New: 9 checks in `gint1test`, the sweep in `v200catbacktest`.

To make room, the pictures beside Solve a Question's list moved from the core into CGMATHS.CGP: with Practise, the core was 1,336 bytes over its limit.

## 4. The tab bar in themes

![French, before and after](../shots/v210land/tabbar-french.png)

**What was wrong:** a theme sees a tab bar by how much of it is black. "Configuration" is so wide that the bar passed for a lit row, and was turned round: the tab that is *not* open looked open.

**Now** the page that draws the bar says that it is one. The same was wrong in English in Recursion:

![Recursion in English, before and after](../shots/v210land/tabbar-recursion-english.png)

Found beside it: in a lit row, an accent on a capital cut the row in two.

![A lit row with É, before and after](../shots/v210land/litrow-french.png)

New suite `v210landtest`: every tab bar in six languages and three themes, and lit rows with accents. The old build passes 7 of its 22 checks, this one all. The plain look and Casio's screens are untouched.

## 5. The new parts

CGSHOW, CGDIFF, CGUNITS, CGNUMPY and CGPRACT are in `parts-info.json` and in PARTS-FORMAT.md, with sizes.
The Self-test opens each of them now: five new checks (Slope Field, numpy, Check My Working, Practise, CAS). A part without a check in the Self-test fails `v200selftest`.

## What moved

A form's TOOLS now ends with **Show Me, Practise, Topic Notes**, in this order. Number keys of the rows before them are the same.

## Tests

- A first run of all 302 suites found four things, all dealt with:
  - `tpl1test` and `opt1test`, one screen each: Practise's new row in TOOLS. Looked at, and only those two recorded again.
  - `latetest`: a name asked for while a formula is drawn unpacked the catalogue without need. Mended (`catalog.c`).
  - `v103perftest`: holding DEL cost 18 ms a step, not 11. **Not slower:** the test held RIGHT for 2.5 seconds first, and one more repeat fitted in, so DEL began elsewhere in the line. Started from the line's
    end, `main` and this build both take 11.1 ms. The test does that now; its limit is the same.
- `v200teartest` stopped once with "EOF" in the emulator and passed when it ran again.
- As GitHub runs them, without the OS image: 143,778 checks pass, none is worse. `public.txt` had some suites twice after the merges, with old counts; each is there once now. Its count for
  `crithomefixtest` was one too many on `main` already (235; the suite has 234 checks).
- Baselines only went up. `CGOS.g3a`, the giac build, the codemap test and hwbig build with no errors. The last full run is on the commit after this report; its result is in the job's last message.

| bytes | main | this |
|---|---|---|
| CGOS.g3a (limit 2,097,152) | 2,045,664 | 2,086,072 |

## Not done, to know

- **The SDK has the same late key.** Its `lib/` differs from this one already and was not changed.
- **No native speaker has read** the new translations, Practise's among them.
- "Check Many Lines" is hidden while CAS (Experimental) is off, and Trig Equation leaves π/6 as it is: both as decided.
- No branches in other repositories. The `-private` branches and v210web were left alone. The inbox had no notes.

## For Criftal

- In other languages the note under some science answers ("Readings counted: ...") runs off the right edge on the Result page: the line is broken before it is translated. Found by v210practise, not mended.
