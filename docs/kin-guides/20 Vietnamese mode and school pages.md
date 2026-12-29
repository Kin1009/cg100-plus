# Vietnamese mode and the school pages

Written by Claude, 29 December 2026. Built and tested in the simulator only; nothing here has run on a calculator.

## What it is

- Vietnamese mode is the language Tiếng Việt (System > Language) with the + on. There is no setting of its own, so there is one place to turn it back.
- In it, Science and Maths (GCSE Maths, renamed Toán) open Vietnam's school pages for grades 9 to 12. The old English pages are still there, at the end of each list.
- The Periodic Table shows school masses (whole numbers, chlorine 35.5) and each element's valency ("Hóa trị").
- The pages are in their own part, `.CGVN.CGP`, which CG100+ opens itself. There is no separate Science add-in; an old `.CGVNSCI.g3a` on the calculator can be deleted.

## Changing the pages

1. Edit `cgos/vn/science.txt` or `cgos/vn/maths.txt`. `@ Lớp 9` starts a grade, `% Vật lí` a subject, `= Name` a page, then one sentence a line.
2. Keep a page's name to 18 letters. A longer one is drawn tiny, on two lines, in the list.
3. Run `python3 cgos/tools/mkvn.py`, which writes `cgos/src/vnsch_data.h` and says which letter Casio's code cannot write (`±`, `′`, `ε`, `⇒` cannot).
4. Run `python3 cgos/tests/vnschtest.py` with a real OS image in `CG100_OS`. The stand-in image has no Vietnamese, so it skips the screens.

The pages were written fresh from the headings of the Ministry's 2018 programme (Toán, Vật lí, Hoá học, Sinh học, Khoa học tự nhiên). Kin has not read them through yet.

## Traps met on the way

- A file shared with eActivity that says `PART_FORGET(x)` or `PART_OPEN(x)` needs the pack `x` in eActivity too, or the link fails on `late_x`. Where eActivity
  has no such part, `#pragma weak late_x` in that file does it. Build `eactivity` as well as `cgos` before saying something builds.
- `sci_note_page` divides sentences with `\037`, because `|` is maths in these pages.
