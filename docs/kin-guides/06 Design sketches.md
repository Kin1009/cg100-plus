# Design sketches

A sketch is a picture of a screen that doesn't exist yet. It costs minutes. Coding the wrong screen costs a day. **No new screen gets built before Kin has chosen a sketch.**

Real sheets that worked:

- [Three styles for Financial](examples/sketch%20-%20three%20Financial%20styles.png). Kin picked Cards.
- [Styles for eActivity](examples/sketch%20-%20eActivity%20styles.png)
- [Three eActivity logos](examples/sketch%20-%20three%20eActivity%20logos.png)

## The steps

1. **Write one sentence.** Who is it for, and what do they want? "A student who has never used the calculator wants to work out compound interest."
2. **Write the keys they press now**, from HOME to the answer. That number is what you want to make smaller.
3. **Take a picture of the screen as it is:**

```bash
source /Volumes/Code/cg100-plus/.work/env.sh
```

```bash
python3.13 "~/Desktop/how to do CG100+ by Claude/scripts/screenshot.py" ~/Desktop/now.png "Light" "@fin"
```

4. **Look for a Casio screen that already solves it.** A list, a popup, a form with tabs? Use that pattern. Invent only if none fits.
5. **List what must be on the screen**, most important first. Cross out what isn't needed.
6. **Draw boxes only**, on paper or squared paper: a wide box, 384 by 216. Status bar at the top, tab or key bar at the bottom. No colours and no icons yet.
7. **Make three really different ideas**, not three colours of one idea. For example: a list, a grid of cards, a picture you fill in.
8. **Draw them at real size**, 384 x 216, with real words and real numbers. Never "Lorem ipsum", never "Item 1".
9. **Draw every state**, not only the pretty one:
   - as it opens
   - with something selected
   - while typing, also with a long number and a fraction
   - with the answer
   - empty, or with an error
   - with the longest text it can have
10. **Put them on one sheet:** one row per idea, one column per state, a name on each row. Make one sheet in Light and one in a dark theme.
11. **Send it to Kin with one question:** "Which one, 1, 2 or 3?" Say which you would choose and why, in one line.
12. **Build the chosen one.** Then send the sketch and the real screen side by side.

## Draw a sketch with the script

`scripts/ui_sketch.py` draws at the calculator's real size, with the real bars, list rows, badges, popups and cards. Copy it, change the screens at the bottom, and run it:

```bash
python3.13 "~/Desktop/how to do CG100+ by Claude/scripts/ui_sketch.py" ~/Desktop/sketch.png
```

It uses a Mac font. **Kin's rule (29 December): every picture shown to Kin uses Casio's own font.** So use this script only for your own rough layout, and draw what you send inside the simulator (below, and "Pictures with Casio's font" in [31](31%20Setting%20up.md)). [Example](examples/sketch%20-%20made%20with%20ui_sketch.png).

## The most exact way: sketch inside the simulator

For the last round, draw the mock in C with Casio's own fonts and the theme's own colours. The Financial and Geometry sheets were made like that. Their files are in `/Volumes/Code/casio-builds/geometry-financial-redesign-20261223` (`gfmock.c`, `finmock.inc`). It takes longer, but what you see is exactly what can be built. Never commit a mock.

## Measurements for a sketch

All on the 384 x 216 screen.

| Part | Position |
| --- | --- |
| Status bar | rows 0 to 22 |
| Page | from row 23 |
| Bottom bar (tabs or keys) | rows 193 to 215 |
| Big menu row, with a logo | 48 high |
| Row in System | 24 high |
| Row in a popup | 25 high, five on show |
| HOME cell | 92 x 64 |
| Financial card | about 122 wide, 45 high, 3 across |

## What makes a sketch good

- You know what to do in three seconds, without a hint.
- The selected thing is obvious, also in Mono.
- One thing is clearly the most important.
- It works with only the arrows, OK or EXE, BACK and the number keys. There is no mouse and no touch.
- It fits. If it doesn't, remove something before you make the text smaller.
