# REPORT v210parterr: "Memory ERROR" at de Moivre was a real shortage, and a damaged part says so once

**Release: 2.1. The person's "Memory ERROR" is most likely not a damaged file: 2.0.1's own release files do the same with a dark theme and Menu Animations on. That is mended, and so is the
second message after a part's own. Checked in the emulator with CASIO's OS and on the PC only: nothing here has run on a real calculator, and the person's settings are not known.**

**For Sayer:** people on 2.0.1 can get round it now: System > Display Settings, Menu Animations off, or the Light theme. It may be worth a 2.0.2.

![2.0.1 and now, OLED with Menu Animations](../shots/v210parterr/memory-before-after.png)

## 1. Not enough memory

**What was wrong.** A form of Further Maths needs three parts open at once (Solve a Question, Further Maths, the symbolic maths), about 2.1 MB, each in one unbroken block of a 4 MB heap.

| 2.0.1's files, de Moivre with sin(5x) | |
|---|---|
| as installed; OLED only; Menu Animations only | the answer |
| OLED + Menu Animations; Femboy Dark, full screen + Menu Animations | "Memory ERROR", after a restart too |

In a dark theme the screen keeps up to three pictures of 177 KB each. The symbolic maths needs a block of 505 KB and the longest was 483 KB. 2.1 before this job had the same, and two more of its kind:

- **After Python, with the settings as installed:** HOME leaves the scripts' 1 MB in place, and a form opened from HOME's search found no room ("Can't open Further Maths").
- **After a few apps:** 1.5 to 1.8 MB free, but no piece of 700 KB.

2.1's parts are larger than 2.0.1's, so after merging the newest main every dark theme with animations failed again until the last two changes below.

**What changed.**

- A part may lie in several blocks (`scatter`, `cgos/src/parts.c`). Only its addresses have to follow one another. Used only when no single block is long enough.
- Before "Not enough memory" is said, these are given back, in this order: idle parts (as before), the darkened screen kept behind popups, the animations' two pictures, the memory of a finished script.
- A part's variables are taken when it is first opened, not those of all parts at once (246 KB).
- When an app or a search opens and nothing runs, the longest unused parts are closed if such a form would not fit (`trim`). While a form runs, a part it could call can't be closed.

**What can be noticed.** After such a shortage screens change without animation until HOME. Python's Shell keeps its lines, says "* SHELL Initialized *" at the next one, and variables set
before are gone; a script waiting at `input()` is left alone.

![After Python: the answer, and the Shell when one comes back](../shots/v210parterr/python-after.png)

**How it was checked.** 20 ways there (nothing before; Python once and twice; every app on HOME; six apps one by one; Calculate; the sciences; GCSE; Computer Science and Discrete; Geometry; Financial;
other forms; Pictures; all of them) with three settings: as installed, OLED + animations, Femboy Dark full screen + animations. All 60 open the three parts, with no message.
Free in the heap, in KB, with all three open and the answer on the screen, on this branch with main merged:

| Before | as installed: free / longest piece | OLED + animations |
|---|---|---|
| nothing | 428 / 428 | 239 / 205 |
| Python | 326 / 298 | 154 / 111 |
| every app on HOME | 116 / 109 | 104 / 96 |
| Calculate, an equation | 412 / 371 | 60 / 32 |
| Chemistry, Biology, Physics | 199 / 144 | 216 / 143 |
| Computer Science, Discrete | 229 / 202 | 185 / 111 |
| Geometry | 160 / 132 | 160 / 111 |
| all of them | 271 / 219 | 77 / 32 |

There is no wallpaper setting, so none was measured. The margin is small where the table says 60 and 77: a part that grows by that much brings the error back, and `partstest` would show it.

## 2. One message

**What was wrong.** A part that can't be opened says so and its functions answer 0. Who called took that 0 for its own trouble and said a second thing: "Memory ERROR".

**What changed.** After a part's message nothing else is said until the next key (`part_told`: `popup_message`, `popup_message3`, Calculate's error box). It is in those three, not in `cas_init`'s
callers, so it covers every caller of every part. Not covered: the lines Notes and Documents write into their own page when a file can't be read; they are the only message there.

## 3. What to do

"A-level Maths is damaged / Repair it with Casio Unlocked" instead of "Can't open A-level Maths / Its file is damaged"; the same for every part, in the five other languages too. A file cut
off before the wanted block now counts as damaged, not as "It isn't installed".

![A damaged part: the message, the form again, Calculate](../shots/v210parterr/damaged.png)

## 4. CG100P.LOG

One line for each part that would not open: `part CGMATHS.CGP, block cas: damaged: sum X, not Y`, or `damaged: cut short, N of M bytes`, `of another version`, `no memory, N bytes`. A part that isn't installed is no error and has none.

## 5. The installer

Branch `v210parterr` of cg100-installer-v1, not pushed. After its first screen has its answer, the app reads the part files and compares the two sums in their headers, those CG100P.LOG
names first. A wrong one turns "up to date" into Repair, which copies that file again.

![The first screen](../shots/v210parterr/installer-repair.png)

The first screen doesn't wait for it, and a copy that starts takes the drive between two pieces. **The time on a real cable was not measured** (no calculator was connected): at the 1 MB/s of earlier
logs it is 3 to 5 seconds for all parts. Checked with the app's own test (7 new checks, a folder as the calculator) and by its pictures. Repair itself was not run against a made-up calculator.

## Tests

- `partstest` 423 to 468: a damaged symbolic maths and one cut in two places, asked from a form, Calculate and another form: one message, the line in the log; a whole file: none. Memory: eight ways there,
  the screens compared with those where there is memory enough. The same checks on the code before this job: 26 fail.
- `partsgiactest` 291 to 336, the same with giac's file there.
- One old check says less now: "two files open at once" wanted Python's part still open after Chemistry was searched for; it may be closed there now. It asks for Solve a Question and Chemistry.

- `v200g3dboxtest`: its step "with nothing left, the message" now has the animations off. With them on, 3D Graph gets their pictures' memory and draws the picture there too.

## Other repositories

- cg100-installer-v1: branch `v210parterr` (REPORT-v210parterr.md there).
- **cg100-sdk needs two changes of `lib/`:** `cg100.cmake` leaves a page of addresses free behind each part, `coldlink.py` writes each block's name into `part_list`. Not done there.

No inbox note came.
