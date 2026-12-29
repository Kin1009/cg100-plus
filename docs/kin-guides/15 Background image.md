# Background image (PNG, BMP and JPEG)

By Claude, 27 December 2026. **Built. It has only run in the simulator, never on a calculator.** It is part of CG100+ now (`casio-latest` and `main`). The room figures below are history: after upstream's update there is plenty, and a picture chosen before that update has to be chosen again.

Kin chose "faint pic on every screen", then "let user choose" for how strong it is.

Pictures: `pictures/background image/levels.png` (Soft, Medium, Strong) and `settings.png` (the two rows).

## How to use it

1. Put a .png, .bmp or .jpg in My files.
2. System > Display Settings > **Background** (last rows of the page): pick it, or Off.
3. **Picture Level**, the row under it, is there while a picture is on: Soft, Medium (the start) or Strong.

The Light theme never shows a picture: Light is Casio's own look and is never changed. The program says so when you pick one there. With the + off there is no picture either.

It can't read interlaced PNG or compressed (RLE) BMP.

## How it works

1. **Picking** (`cgos/src/backpic.c`). The file is opened once with the decoder CG100+ already had, cut to fill 396 x 224, and saved in its own colours as `CG100P.BGP` (177,472 bytes) with a checksum. After that only this file is read, so a start is quick and the original can be deleted.
2. **Fitting to the theme** (`theme_back` in `theme.c`). The picture's black to white is squeezed into the shades next to the page colour where text can still be read. A dark or pale photo is spread out first, or it would be nearly invisible.
3. **Drawing** (`theme_row` in `theme.c`). Every screen passes here on its way to the display. Where the page is plain white in Casio's colours, the picture's pixel is used. No app had to change.

Bars, tabs, the selected row, menus and popups stay solid. Photos, documents and 3D graphs draw themselves and are not touched.

## The three levels

The number is the least contrast kept on the brightest part of the picture (the darkest in a light theme).

| Level | Text | Red | Graph and icon colours |
| --- | --- | --- | --- |
| Soft | 4.5 | 4 | 3 |
| Medium | 3 | 2.5 | 2 |
| Strong | 2 | 1.6 | 1.3 |

High Contrast and High Contrast Dark keep 7 for text at every level. The numbers are in `back_keep` (`theme.c`) and again in `theme_check` (`sim/sim.c`): change both. `theme.c` has them a tenth higher, because its contrast table is rounded.

## Things learned

- **Kin couldn't see the first version.** Keeping text at 4.5 leaves almost no room for a picture. That is why there are levels.
- **The settings file was full.** Notes and the picture together needed one place more than `CG100P.CFG` had. It now has a third part (bytes 128 to 143), written only once it is used. On/off and the level share one number: bit 0 is on, the rest is the level.
- **The core was full too.** With Notes it was 648 bytes too big for the calculator. The two lists moved to the Documents part (`CGDOCS.CGP`), and with the new CAS app in too there are 1,192 bytes free. The next feature needs to go in a part. Without that part a picture you chose before still shows, but you can't pick another.
- **A file in a part needs its name in three places** of `cgos/CMakeLists.txt`: the `LATE` line and the two lists of names under "(LATE, above)". If one is missing, the build stops with "redefining symbols does not work on LTO-compiled object files".
- **Code in a part must not call file functions.** On the calculator Casio's file calls can't see a part's memory, so a file name written there is unreadable. The simulator doesn't show this. `latetest.py` finds it. The core writes the picture's file now (`back_file_write` in `backpic.c`).
- **Tests that count rows from the bottom** of Display Settings needed one more UP.
- **New rows go at the end of Display Settings.** Put in the middle they broke other tests, which count key presses.
- **A row's name must leave room for its value.** "Picture Strength" was too long, so only the arrow showed. "Picture Level" fits.
- Pale pixels that smooth an icon's edge can match the picture behind them. That is not text, so the check leaves them out.

## Exam Mode

CG100+ doesn't draw its own Exam Mode, so nothing turns the picture off there. A picture can hold notes, so switch it off yourself before an exam.

## Tests

`cgos/tests/backpictest.py` (add `1/3`, `2/3`, `3/3` to run it in parts): 4993 of 4993 in all, in the simulator. It covers picking, Off, damaged files, Light, + off, the levels, and every theme with the hardest pictures.

For the other results see `docs/reports/REPORT-background.md` in the project.
- **On `main` it needed room too** (27 December): Prob Sim moved out of the core into `CGPROB.CGP`. Copy that file to the calculator with the others, or Prob Sim says that it isn't installed. The steps are in [cloud-build-and-queue](cloud-build-and-queue.md), "Room in the core".
