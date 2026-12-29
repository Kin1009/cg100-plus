# Theme rules

## How themes work

Every screen is drawn in Casio's own colours: white page, black text, Casio blue. On the way to the display, `cgos/src/theme.c` swaps each colour for the theme's. So:

- A screen drawn properly works in every theme with no extra code.
- **Light is Casio's own look.** Nothing is changed in it, ever.
- You never write "if the theme is dark" in a screen.

There are more than 40 themes built in, plus up to 6 that people make on the calculator (System > Display Settings > Theme > New Theme, explained in `docs/THEMES.md`).

## The colours of a theme

One theme is one line in the table `palettes[]` in `theme.c`, in this order:

| Name | What it colours |
| --- | --- |
| `bg`, `ink` | the page and its text |
| `bar`, `bar_ink` | the status bar and tab bar, and their text |
| `sel`, `sel_ink` | the selected row, and its text |
| `accent` | Casio's blue: titles and links |
| `muted` | greys |
| `hi` | the light blue inside, such as a selected card |
| `dim` | the dots over the screen behind a popup |
| `bezel` | the edge around the screen |
| `red green magenta cyan yellow` | the graph colours |
| `ic1 ic2 ic3` | logos: blues become `ic1`, oranges and reds `ic2`, yellows and greens `ic3` |
| `extras` | 0. Femboy, Syrup and the flag themes use another number, for hearts, gradients or a flag |

## Rules for good colours

1. **Text must be readable.** Contrast of at least **4.5** for every text on its background, **7** in the High Contrast themes. Logos and graph lines need at least **3**.
2. **Graph colours keep their names.** Red must still look red, because a menu calls it Red. The accent stays a blue, except where a theme has a strong reason (Ember's is amber).
3. **The three logo colours must look different from each other.**
4. **The selected row must stand out** from the page, and not only by its colour.
5. **A dark theme is not an inverted light one.** Use a very dark page and soft white text. Pure black pages are for OLED, Casio Unlocked and High Contrast Dark.
6. **One mood per theme.** Pick one main colour, then a quiet page, then a bright spot for logos.
7. **No theme without a reason.** It should be clearly unlike the ones there already.

Check any two colours. This prints the contrast:

```bash
python3.13 "~/Desktop/how to do CG100+ by Claude/scripts/contrast.py" E8EAED 121418
```

## Add a theme, step by step

1. Work in your own worktree and load the settings with `source /Volumes/Code/cg100-plus/.work/env.sh`.
2. Open `cgos/src/theme.c` and find `palettes[]`.
3. Copy the last `PAL(...)` line and put yours **after it, at the very end**. Change the name and colours.

   **Never reorder or remove a theme.** The calculator saves the theme's number, so everyone's theme would change.
4. Work out the logo colours. This rewrites `cgos/src/icon_cols.h`, which you never edit by hand:

```bash
python3.13 cgos/tools/iconpal.py
```

5. Build the simulator:

```bash
cgos/sim/build.sh
```

6. Look at it. Use your theme's name, and your own folder's simulator:

```bash
CG100_SIM=$PWD/cgos/sim/build/sim python3.13 "~/Desktop/how to do CG100+ by Claude/scripts/screenshot.py" ~/Desktop/theme.png "My Theme" "" "@calc 1 PLUS 2 EXE TOOLS" "@fin" "@equation"
```

7. Run the four theme tests, `themetest`, `theme2test`, `theme3test` and `v110polishtest`, as [03 How to code](03%20How%20to%20code.md) explains. Compare with the scores before your change.
8. Show Kin HOME, a popup, a list, a graph and a card page.

## Femboy and Femboy Dark

- They have extras: a rose to lavender gradient on the bars (`C03A7C` to `8456C0`), small hearts, and their own cursor.
- Light page `FFF6FA`, dark page `1A1020`, selected row `C8317A` in both.
- The table `fbx[]` in `theme.c` holds the extras. White text must stay readable **all along** a gradient, not only in the middle.
- Femboy, Femboy (Gay) and Syrup are the only themes with a gradient.
- Femboy (Gay) and its dark form are built in.

## The flag themes (Trans, Lesbian, Bi, Nonbinary, Pride, each also Dark)

- **No gradients.** Kin found the owner's blended bars ugly on a calculator's screen (26 December 2026). Neighbouring flag colours mix into mud: orange and pink become brown, yellow and purple become grey.
- Each theme has one plain bar colour from its flag. The lit row is another of the flag's colours.
- The flag itself is two rows of its real colours (a third touches the status bar's icons), unblended, at the bottom of the status bar only. On the tab bar the open tab cut it into bits.
- `v200pridetest.py` checks both. The colours are in `palettes[]`, the flags in `fbx[]`, in `theme.c`.

## Mistakes to avoid

- Drawing with a theme's colour yourself. It gets swapped a second time.
- A black box on a page that isn't a selected row. The theme may take it for one. `theme.h` has functions for these cases.
- Looking only at the simulator in Light.
- Believing the simulator completely. On the calculator, a themed screen sends only the rows that changed. A popup that left old bits behind was seen on the real calculator, and never in the simulator.

## The bar of tabs at the bottom (29 December 2026)

- The theme finds the lit tab by its pixels: the longest white run on the bar's second row (`frame_bars` in `theme.c`). Vietnamese letters with a mark on a mark (ẩ, ế) reach the third row, so it must not look lower.
- A bar with long words can be less than half black. It is then coloured as part of the page and the wrong tab looks lit. Draw bars with `os_tabs`, `os_strip_rows`, `eq_tab_bar` or `conic_tabs`, which call `theme_tabbar()`. Never draw one by hand with white gaps, as E-CON5 did.
- Other words on Casio's bar: `conic_tab_words(lit, "A", "B")`.
- After any change to a bar or its words, run `tabcolourtest.py` and look at the page **in Vietnamese and in a dark theme**. English in Light shows none of these faults.
