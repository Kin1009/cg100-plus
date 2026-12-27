# Logos, icons and UI in Casio's style

What is measured here comes from the real pictures in `cgos/assets/`: all 22 HOME cells, Equation's 3, Distribution's 8, Prob Sim's, Memory's and System's, and our own 73 in `cgos/assets/logos/`. Look at them first:

- [All Casio HOME icons](examples/casio%20-%20HOME%20icons.png) (normal above, selected below)
- [Casio's Equation pictures](examples/casio%20-%20Equation%20pictures.png), [Distribution pictures](examples/casio%20-%20Distribution%20pictures.png)
- [All of our logos](examples/ours%20-%20all%20logos.png)

## 1. What makes it look like Casio

1. **One idea.** One or two objects: a bell curve, a folder, a gear. If you need a sentence to explain it, start again.
2. **Flat.** No gradients, shadows, shine or 3D shading.
3. **Thick.** Main lines are 2 pixels or more. No thin 1 pixel lines in a logo.
4. **Few colours.** One dark, one blue, and **one** warm touch. Many Casio icons have no warm colour at all.
5. **Solid shapes beside outlined ones.** The Statistics icon has an outlined pie with one solid slice, next to solid bars.
6. **Simple corners.** Square or cut by a pixel or two.
7. **Maths is written as maths.** Equation, Recursion and Num Ineq are just formulas, with the letters you fill in coloured.
8. **It reads at real size.** The calculator's screen is small. Judge it at 1x, not zoomed in.

## 2. The three kinds of picture

| | HOME icon | Menu logo | Small UI icon |
| --- | --- | --- | --- |
| Where | An app on HOME | The right end of a tall menu row | Inside a row, card or bar |
| Size | Inside a 92 x 64 cell | **84 x 48** (Distribution: 72 x 48) | 24 x 24 in System, about 24 x 20 on cards |
| Outline | **Navy** `082880` | **Black** `000000` | Black |
| Main colour | Blue `006CE8` | Blue `006DEE`, light blue `9CD2FF` | Black, amber `F8A018`, light blue `90CCF8` |
| Warm colour | Orange `F05400` | Orange `F05400`, pale yellow `FFE29C` | Amber or orange, sparingly |

Mixing them up is the usual mistake. Navy belongs on HOME, black axes belong in menus.

### HOME cell, in detail

- The cell is 92 x 64. HOME shows 4 across and 3 down, starting at x 0, y 24 of the 384 x 216 screen.
- Casio's drawings sit between about **x 18 and 68, y 8 and 35**. Keep the middle near x 45.
- The shortcut badge is a 13 x 13 disc at x 71 to 83, y 7 to 19. Don't draw under it.
- The selected box is black with cut corners, x 6 to 85, starting at y 5. Its icon is drawn in white, light blue and amber.
- The name is below the box and stays black on the page, selected or not.
- Our simple HOME icons are 24 x 32, drawn at x 34, y 8 in the cell.

### Menu logo, in detail

- 84 x 48, the full height of a 48 pixel row. In a normal frame it starts at x 295.
- Axes are 2 pixels thick: the bottom one on rows 38 and 39, the left one on columns 14 and 15.
- Curves are about 2.6 pixels wide with round ends. Leave about 6 pixels free at the top.
- Dots have a radius of about 3.

## 3. The colours

Every logo is drawn **twice**: normal, and selected (on the black highlighted row).

| Job | Normal | Selected |
| --- | --- | --- |
| Page | `F8FCF8` | `000000` |
| Axes, outlines, letters | `000000` | `F8FCF8` |
| HOME outline (navy) | `082880` | `F8FCF8` |
| Main line (blue) | `006DEE` | `9CD2FF` |
| Light inside (blue) | `9CD2FF` | `006DEE` |
| Second line (orange) | `F05400` | `FFC39C` |
| Light inside (orange) | `FFC39C` | `F05400` |
| Area (yellow) | `FFE29C` | `F8A418` |
| Small solid dot, arrow or letter | `F05400` or `F8A418` | the same |

**The trick:** when selected, the line and its light inside **swap**, and black becomes white. Don't just invert the picture.

Use these exact colours. The themes look at whether a colour is a blue, an orange or red, or a yellow or green, and swap it for the theme's own. So:

- **Blue, orange and yellow are the only colour families.** Green counts as yellow. Purple counts as blue.
- **Never use pure** `0000FF`, `FF0000`, `00FF00`, `FF00FF`, `00FFFF`, `FFFF00`. Those mean "graph line" and are recoloured differently.
- No orange mark on a yellow area: it fades on the selected row in some themes.
- No thin yellow lines: they vanish on white.
- Don't let colour carry the meaning alone. In Mono, blue and orange are close.

## 4. Make one, step by step

You need Pillow once:

```bash
python3.13 -m pip install Pillow
```

1. **Say the idea in five words.** "Curve with the area shaded."
2. **Look at the neighbours.** It will sit beside other logos in the same menu. Same axes, same thickness.
3. **Sketch three different ideas** on paper or squared paper, in a box twice as wide as it is high.
4. **Draw them with the kit.** Copy `scripts/logo_kit.py` to a new file and change an example at the bottom:

```python
def area_under():
    c = Logo('example-area-under')                       # 84 x 48
    f = lambda x: 38 - 27 * math.sin(math.pi * (x - 16) / 58)
    c.under(f, 28, 60, 38, 'yellow_fill')                # 1. areas first
    c.curve(f, 18, 72, 'blue')                           # 2. then lines
    c.axes()                                             # 3. then the black axes
    return c                                             # 4. dots go last
```

   You name the **job** of each colour, and the selected version is made for you. x goes right, y goes **down**.

5. **Run it:**

```bash
python3.13 ~/Desktop/"how to do CG100+ by Claude"/scripts/logo_kit.py ~/Desktop/my-logos
```

   Each logo gives a real file (normal on top, selected below) and a preview, 4 times bigger, in seven themes. [Example](examples/kit%20-%20preview.png).

6. **Check it:**

```bash
python3.13 ~/Desktop/"how to do CG100+ by Claude"/scripts/logo_kit.py --check ~/Desktop/my-logos/example-area-under.png
```

   It finds wrong sizes and reserved colours. A few pixels of a reserved colour on a soft edge do no visible harm (four shipped logos have some). Whether it *looks* right is for your eyes.

7. **Show Kin the options side by side, at real size, inside the real menu.** [This is the sheet used to choose the eActivity logo](examples/sketch%20-%20three%20eActivity%20logos.png). Three options, normal and selected, then on HOME.
8. **Only then put it in the code.**

You can also draw in any pixel editor. Use the exact colours above, turn anti-aliasing on only for curves, and save a PNG with **no transparency**: normal picture on top, selected one directly below (84 x 96 in total).

## 5. Put it into CG100+

First run `source /Volumes/Code/cg100-plus/.work/env.sh`, and be in your own worktree.

**Replace a logo that exists:**

1. Copy your PNG over the one in `cgos/assets/logos/`, with the same name and size.
2. Pack them all again. This writes `cgos/src/logos_data.h`, which you never edit by hand:

```bash
python3.13 cgos/tools/mklogos.py
```

3. Build the simulator with `cgos/sim/build.sh` and take pictures in Light, Dark and one Femboy theme.

**Add a new logo**, as well as the above:

1. The first letters of the file name decide its place: `q57-...` for Question, `e7-...` Equation, `d2-...` Distribution, `home-...`, `link-...`. They are sorted by name.
2. In `cgos/tools/mklogos.py`, raise the count for that letter in the `assert` line.
3. In `cgos/src/logos.h`, raise `LOGO_COUNT` and every `LOGO_...` number that comes **after** your new one. A `home-` file is sorted by name among the other `home-` files.
4. Draw it with `logo_draw(number, x, y, selected)`.

A packed logo is only about 400 bytes, so size is rarely a reason not to have one.

**Two older ways, for the pictures they already serve:** Question's own HOME cell is a whole 92 x 128 picture, `cgos/assets/home_solve.png`. The other files directly in `cgos/assets/` are cut from Casio's system: don't redraw those.

## 6. Small UI icons and controls

These are drawn by code in the page's own colours, so themes work without extra pictures.

- **Number badge:** a filled disc, the digit cut out of it. White disc and black digit on a selected row. Use `menu_number()` or `card_number()`, never your own.
- **Arrow at the end of a row** (`>`): this opens another page. Don't put it on a row that acts at once.
- **Check mark:** blue, left of the choice in use.
- **Switch:** a pill with a round knob, at the right end.
- **Key cap:** a thin rounded outline with the key's name in it, as in `[EXE] Open`. Use `card_hints()`.
- **Card pictures:** about 24 x 20, black with **one** colour. See the Financial screen in [real screens](examples/screens%20-%20light%20and%20Femboy%20Dark.png).
- **An add-in with no picture** gets a plain tile with its first letter.

For whole screens, read [07 Styling rules](07%20Styling%20rules.md).

## 7. Final checklist

- [ ] One idea, clear at 1x
- [ ] Main lines at least 2 pixels, no gradient, no shadow
- [ ] Right outline: navy on HOME, black in menus
- [ ] Only the colours in section 3
- [ ] Selected version: line and inside swapped, black turned white
- [ ] Same weight as its neighbours
- [ ] Seen in Light, Dark, Mono and a Femboy theme
- [ ] Kin has seen it
