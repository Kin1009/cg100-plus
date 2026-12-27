# Other graphic design

## The five things that matter in any design

1. **Contrast:** the important thing looks clearly different, not slightly different.
2. **Alignment:** everything lines up with something. Pick one left edge and keep it.
3. **Closeness:** things that belong together sit together, and a gap separates the groups.
4. **Repetition:** the same thing looks the same everywhere.
5. **Empty space:** it isn't wasted. It shows where to look.

To test a design, shrink it, or squint. Can you still tell what comes first? Then turn it grey. Does it still work?

## Pixels on this screen

- The screen is 396 x 224, with 65,536 colours (RGB565). So close colours can turn into the same one, and slow gradients show bands.
- **Straight lines and boxes:** whole pixels, no soft edges.
- **Curves and diagonals in logos:** draw 8 times bigger and shrink, as the kit does.
- **Enlarging for a picture:** only 2x, 3x or 4x, with "nearest neighbour". Never 1.5x, and never smooth.
- Save as PNG. JPEG blurs pixels.
- Never shrink a finished logo to make a small one. Draw the small one again, with fewer parts.
- To balance two shapes, trust your eye over the numbers. A round shape needs to be a little bigger than a square one to look the same size.

## Graphs

- Black axes, coloured curves. The curve is the star.
- The first curve is blue, the next red, then green. Only use more if you must.
- Fill areas with the light version of the curve's colour.
- Label with real numbers, at a few round values. Nothing may overlap the curve.
- Mark a point with a dot and write its value beside it.
- Someone may use Colour-blind Safe or Mono. So also tell curves apart by a label, a dash or their place.

## Showing data

| Question | Picture |
| --- | --- |
| How does it change over time? | Line |
| Which is biggest? | Bars, starting at zero |
| How is it spread? | Histogram |
| Are two things linked? | Dots |
| What share of the whole? | A pie with 5 slices at most, or bars |

Never use 3D bars or a cut-off axis to make a difference look bigger.

## Movement

- Nearly none. The calculator is slow and movement uses battery.
- Good reasons: showing that it is busy, or where something went.
- Short: about 0.2 seconds. It must stop at once when a key is pressed.
- The real calculator shows fewer frames than the Mac.

## Pictures to show other people

For Kin or a pull request:

1. Put **before** on the left and **after** on the right, same size, same keys.
2. Use one column per step and one row per theme.
3. Make them 2x bigger.
4. Name each picture in a few words.
5. Show real content.
6. Use `scripts/screenshot.py`, not a photo. Use a photo only to show a problem on the real calculator.
7. Say "simulator" if it is the simulator.

In the repository, pictures go in `docs/shots/NAME/`, and the report in `docs/reports/REPORT-NAME.md`.

## What you may use

- Don't copy another company's logo, a font you don't have the right to share, or art found online. Draw your own.
- `examples/` here has Casio's icons **for learning**. Don't post them or sell them.
- Python's logo is in Casio's own set. Don't recolour or bend it into something new.

## Getting better at it

1. **Copy to learn.** Redraw five Casio icons from memory at real size, then compare them pixel by pixel. It teaches more than reading.
2. **Make three, keep one.** The first idea is rarely the best.
3. **Leave it overnight**, and look again.
4. **Ask someone who hasn't seen it** "What is this?" and say nothing else. If they guess wrong, change the picture, not the person.
5. **Keep a folder** of screens you like, with one line on why each one works.

Free tools: Piskel (pixel art, in the browser), LibreSprite, GIMP and Inkscape. macOS has Digital Color Meter for reading a colour on the screen, though it can differ a little from the file's own colour.
