# Styling rules

[Real screens in Light and Dark](examples/screens%20-%20light%20and%20dark.png) and [in Light and Femboy Dark](examples/screens%20-%20light%20and%20Femboy%20Dark.png).

## The three big ones

1. **Casio first.** Copy Casio's words, layout and keys. Don't invent a pattern where Casio has one.
2. **With the + off, nothing of ours shows.** Every screen must match Casio's exactly, pixel for pixel.
3. **Less is better.** If a screen needs a hint, fix the screen.

## The screen

- The panel is 396 x 224. Casio draws in the middle 384 x 216, with a black edge around it.
- With Full Screen on, the drawing grows to the whole panel. So never write a fixed right or bottom edge: use `FR_X`, `FR_Y`, `FR_W`, `FR_H`, `at_right(x)` and `at_bottom(y)` from `os.h`, and look at it with Full Screen on (`SIM_FULL=1`).
- Every new screen starts with `os_clear()`.

## Parts and when to use each

| Part | Use it for | Function |
| --- | --- | --- |
| Status bar | Battery, angle mode, or the page's name | `card_head()` for our own pages |
| Blue title | The name of a Casio-style page, in the big maths font | `os_text(..., OSF_MATH, ...)` |
| Big menu | A few kinds of problem, each with a logo | see `equation.c` |
| Popup list | Choices over the screen you are on | `popup_list()` |
| Small choice popup | One setting with a few values | `popup_choose()` |
| Message | Something the person must know | `popup_message()` |
| Tabs | Steps or views of one task | the tab bar at the bottom |
| Cards | A page of things to open, with a picture each | `cards.h` |
| Key bar | What the keys do now, on a cards page | `card_hints()` |

Don't build your own popup. The shared one already handles themes, wrapping, scrolling, Full Screen, the numbers and the shadow.

## Lists and menus

- **Number every menu** as Casio's popups do, and let the number key open the row at once: 1 to 9, 0 for the tenth, then A to E. Use `menu_number()` and `menu_num_key()`.
- Don't number a list where a digit types a value, lists of files, or System.
- Highlight the **whole row**, up to the scroll bar, with a straight edge.
- Popup rows are split by a dotted line. The panel dims the screen behind it.
- `>` at the end means "opens another page".
- UP on the first row goes to the last, where Casio does that. PGUP and PGDOWN move a page.
- **No page for a single setting.** Settings are one level deep, two at most.

## Cards

- Round corners, a thin grey edge, white inside.
- The selected card has a thick black edge and a light blue inside, with **black** text on it.
- The number is top left, the picture is in the middle, the name is below.
- One line under the cards says in plain words what the selected one does: "Interest on the start amount only".
- `cards.c` is shared by eActivity, Financial and Geometry. Changing how a function is called breaks the others.

## Typing a number or a formula

Kin's rule: **not squeezed, not giant.**

- Type **in the row itself** where you can. Open a popup only when there is no row for the value.
- Use normal-size text, `OSF_MENU` or bigger. Never `OSF_SMALL` for what is being typed.
- Make the frame taller than the tallest thing that can be in it. Digits, the cursor and a fraction must never touch or cross the edge.
- Don't put many things into one small popup. If it needs more than a value and its name, use rows on a page.
- Don't blow one number up to a full page either.
- Always sketch and test four cases: empty, a long number such as `-1234567.89`, a fraction, and the cursor at each end.

## Text

Use Casio's own fonts through `os_text()`:

| Font | Use |
| --- | --- |
| `OSF_MENU` | Menus, lists, tabs. The normal choice |
| `OSF_BOLD` | Badge letters, strong words |
| `OSF_SMALL` | Card names, labels, notes |
| `OSF_NARROW` | Only when a name doesn't fit |
| `OSF_MATH` | Titles, input and answers |

- Never cut a word. Use a shorter word first, then wrap, then scroll.
- Long popup text wraps between words, the box grows, then it scrolls.
- Text the **user** typed goes through `os_text_raw()`, so that it is never translated.
- New English text also needs a line in each file in `cgos/lang/` (`python3 cgos/tools/langpack.py --check` says what is missing).
- Every letter on every screen is Casio's: `os_text`, or `readtext.h` for long reading. Never add a font.

## Words

- Use the exam question's words: "Interest per year", "Point A", "From", "To". Not our own names for things.
- Casio's capitals: `Select Distribution`, `Delete All`.
- A button says what it does: `Delete`, not `OK`, when that's what happens.
- An error says what is wrong and what to do: "Enter a number above 0". Never blame the person.
- No debug text, no version tags, and no grey "TOOLS: Working" row (Kin had it removed).
- Plain English, short lines, no exclamation marks.

## Keys

| Key | Always means |
| --- | --- |
| Arrows | Move |
| OK or EXE | Open or accept |
| BACK | One step back, and nothing is lost |
| HOME | HOME |
| TOOLS | What you can do here |
| SETTINGS | Settings |
| AC | Clear or stop |
| Digits and letters | Open that numbered choice |

Never give a Casio key a new meaning on a Casio screen.

## Colour on a screen

- Draw everything in Casio's own colours. The theme changes them on the way to the display. **Never check which theme is on to pick a colour.**
- Blue (`0000FF`) is for titles and things you can edit. Red is for errors and negative bars.
- Selected means black behind, white text. On cards it means light blue behind, black text.
- Grey is for what can't be used now, such as Exam Mode on HOME.

More in [08 Theme rules](08%20Theme%20rules.md).

## Added 29 December 2026 (small menu fixes)

- A page that only shows things (Main Memory entries, `memview.c`) still looks like Casio's lists: `OSF_MATH` rows 24 px high, the whole row lit (`drect` black, then `theme_sel_rect`), the thin scroll bar. Small `OSF_MENU` text with no lit row looks unfinished; Kin called it ugly.
- A table of numbers (a matrix) is ruled like a sheet, with the column and row numbers in blue.
- A change goes into `casio-latest` and `main` (see [33](33%20Pull%20requests.md)). If the two differ, port by hand rather than cherry-pick.
- Python's CATALOG needs the OS image for its words. To look at the menu's order without it, lift the `py_words()` check for one picture, then put it back.
