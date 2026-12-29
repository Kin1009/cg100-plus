# v220topbar-private: a see-through top bar, and one that leaves while you scroll

Asked for: the page goes on under the status bar, dimmed, as on a phone; two strengths; and a bar that slides away while a page scrolls. For the
release after 2.1: it waits on its branch.

![Hide on Scroll: off, on](../shots/v220topbar-private/hide.png)

## What it does

System > Display Settings has two new rows (with the + on only):

- **Top Bar**: Solid (Casio), Light Tint, Dark Tint. Solid is the default and Casio's to the pixel.
- **Hide on Scroll**: Off (the default), On. It works with each of the three.

![the rows](../shots/v220topbar-private/settings.png)

In each picture: Light Tint, Dark Tint; the light theme above, the dark one below.

| Calculate | A working |
|---|---|
| ![](../shots/v220topbar-private/calculate.png) | ![](../shots/v220topbar-private/working.png) |
| Notes | HOME |
| ![](../shots/v220topbar-private/notes.png) | ![](../shots/v220topbar-private/home.png) |
| A graph | A 3D graph |
| ![](../shots/v220topbar-private/graph.png) | ![](../shots/v220topbar-private/graph3d.png) |

**Which reads better: Hide on Scroll.** It gives a whole line more to read and nothing lies on anything. The tints look good over graphs, HOME
and gaps between lines; over full lines of text what is behind the signs is only a hint that the page goes on, and has to be, or the signs don't
read. My advice: keep both tints for the look, and recommend Hide on Scroll.

**Blur is left out**, as agreed, until there is a background picture. What it will need: the strip of the picture under the bar (23 rows), blurred
once when the picture is chosen and kept, then used as what is under the bar on a page's start and mixed with the tint. `bar_row()` has the place for it
(the line where a bare page's one colour is filled in). Blurring what scrolls, each frame, is too slow for this calculator.

## Text behind text

The bar's signs stand at the left, where lines of text begin. Three things were tried with full lines: the tint alone (Rad Norm1 over 4567÷7 is
unreadable), a dimmed box round each sign (stripes), and one nearly solid patch behind all the signs that softens out over 16 pixels. The last is
in. It is only there when the page has scrolled: at a page's start the bar is one even colour. The tints are 60 % and 75 % of the bar's colour;
in a theme where the signs would have less than 4.5 to 1 on that, it is raised until they do (the test measures it in six themes).

## Where a page goes on under the bar

Calculate's history; results and workings of Solve a Question; the Working pages of Calculate, Computer Science, Practise and the sciences; Notes and
My files (text, documents); Must Know and the formula booklet; CG100+ Help; Python's editor and shell; the text editor; HOME; and the plots:
Graph&Table, Conic, Dyna, Recursion, 3D, Geometry, the statistics plots.

These scroll too and stay as they are, with a bar of plain page colour under the tint, for a title or a table's heading stands still right below the
bar: System's lists, the forms of Solve a Question, Spreadsheet, tables, the lists of statistics, the lists of Database and My files. Pop-ups never reach it.

A plot's scale, centre, View Window, trace, G-Solve and sketches are the same with every choice: the rows over the plot are drawn as a band
of their own, with the same window, and nothing in the plot asks how high it is. A read-out at the top of a plot stays below the bar. What differs from
Solid: rows 23 to 26, a white gap between Casio's bar and the plot, now have the plot in them; and in Geometry a point's letter that the gap cut
is whole.

## Hide on Scroll

Gone at the key that scrolls a page or moves a plot (the arrows, PGUP, PGDOWN; + and - on a plot). Back at any other key, at a menu or a pop-up, at a
page's start, on Calculate's input line, and while a sum runs. Never gone where nothing scrolls. The page doesn't jump: only the bar's 23 rows
change. It goes and comes back at once.

**The bottom tabs stay solid.** The pages end above them, so there is nothing to show through them, and the lit tab has the page's own colour: it
is the page's lower edge. I didn't draw a see-through one.

## How

`src/topbar.c`. Memory (VRAM) always has Casio's solid bar. A page that has scrolled draws its rows from a little further up between `bar_open()` and
`bar_close()`; what lands above the page is kept apart, and the two are mixed row by row on the way to the panel. So no screen knows of the looks, a
screenshot is as it was, and every suite that compares screens still does.

Ways that were looked at:

1. Each screen draws its own see-through bar. Some twenty places to get right, and to forget in the next one.
2. Draw the page under the bar in VRAM and dim it there. Every reader of the bar in VRAM (the themes find it by its black, the pop-ups put it back, the
   clock and the battery draw on it) would have had to learn of it.
3. This one: one file mixes; a page needs one or two lines.

The two settings are in the third part of CG100P.CFG that the shortcut keys brought; an older CG100+ reads the parts it knows.

## What it costs

CGOS.g3a: 2,053,348 bytes, 12,820 more than main's 2,040,528; 43,804 are free. 36 KB of the heap, only once one of the two is on.

Solid without Hide on Scroll costs nothing: the same milliseconds as before on every page measured. In the emulator, between two steps of a held key
(in brackets: the work in it), in ms:

| Held key | Light: Solid | Light Tint | Hide on Scroll | OLED: Solid | OLED: Light Tint |
|---|---|---|---|---|---|
| Calculate, UP | 44 (24) | 44 (32) | 44 (28) | 45 (38) | 50 (48) |
| Notes, DOWN | 44 (13) | 44 (23) | 44 (18) | 44 (19) | 44 (24) |
| Must Know, UP | 44 (10) | 44 (17) | 44 (14) | 45 (32) | 46 (37) |
| Formula booklet, DOWN | 44 (10) | 44 (18) | 44 (15) | 44 (31) | 45 (38) |
| My files, a text, DOWN | 44 (22) | 44 (33) | 44 (27) | 49 (48) | 63 (63) |
| HOME, RIGHT | 44 (4) | 44 (12) | 44 (6) | 44 (18) | 44 (21) |
| Graph, RIGHT | 49 (40) | 60 (59) | 55 (54) | 60 (58) | 78 (84) |

In Light a held key goes as fast as before with each choice, but for a graph moved by an arrow. In a dark theme with a tint, Calculate, a long text of My
files and a graph are slower too: the bar's rows are drawn each time, which were skipped when they hadn't changed.

## How it was checked

- `v200dimtest`, two new parts and more in a third: *bar*: under the bar the screen is Solid's to the pixel (Calculate, a result, a working, a graph, a
  3D graph, in six themes); the signs are whole and at least 4.5 to 1; the page shows; at its start one colour; the dark tint shows less than the
  light one; a pop-up or SHIFT leaves nothing; with the + off Casio's bar whatever is chosen. *hide*: gone, no jump, back at SHIFT, ALPHA, a menu, a digit,
  the page's start; never on HOME's first page, a page that fits, a list; the slide goes one way. *setting*: the rows, kept after the end, files
  from before, a damaged part.
- The keys of the graph, page and form suites were played again with a tint and Hide on Scroll on, and VRAM compared with Solid's: the same but for the four
  rows above. The same once more with the address checker: no error.
- `run.sh --touched` (310 suites) on the merged branch: all at their baseline but `opt1test`. There 18 of its recorded screens differed: a search
  after three letters (TRA, STA) finds one more row far down, so its scroll bar is a little shorter, the rows in view are main's; and Display
  Settings' own page. Those 18 lines are recorded again.
- Not run on a real calculator. Four lines are in the list of checks for it: how the tints look on the panel, the slide, a graph held.

## Also changed

- `v1imptest` looks at Display Settings' middle rows too; `boot2test`, `v110audituitest`, `v200dimtest`: the page has two more rows.
- The two settings are not in the welcome tour: its page Look has its five rows (`v200onbtest` has the reason).

"Solid (Casio)": in the other languages "Solid" alone is the solid of geometry.

## 28 Dec: only a tint (Sayer)

The first look had a darker patch behind each sign that faded out beside it; a blurred page instead was tried the same day. Sayer wanted neither: "i just
want top bar to be tint and thats it". Now it is one even tint and the page shows through as it is. A theme's tint is strong enough for the bar's text to
read (4.5 : 1) on the page and on the page's own text: Dark, Midnight and Ocean got a little stronger for it.

Emulator, a held key, ms between two steps (the middle one, the slowest): Light, Calculate UP: Solid 48, 51; tint 47, 51. Notes DOWN: 46, 53; 45, 59.
OLED, Calculate UP: 47, 57; 47, 63. Notes DOWN: 45, 54; 52, 63.

`v200dimtest`: 2064 of 2064; "something of the page shows" looks along the whole bar now (before: right of the signs only, for the patches hid the rest).

## 29 December, after the first day on a calculator

- **No slide.** The bar goes and comes back at once, whatever Selector Animation says.
- **HOME has nothing under the bar.** It scrolls a whole row at a time, so the names there only jumped. The bar is the plain tint and stays.
- **3D Graph, a key held:** only the rows below the bar were sent, so a blank strip and a line stayed where the bar had been. All of them are sent now
  when the bar can be seen through or hides. The simulator always shows the whole screen, so it could not show this; the check is in the emulator
  (`v200g3dhwtest.py bar`).
- **3D Graph, past 0 degrees:** the bar came back while the key was still held: a negative angle became 0 on the calculator.
