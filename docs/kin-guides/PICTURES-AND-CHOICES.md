# Pictures: what Kin chose, and what to do with them

> **History (24 December).** The choices of looks still hold. The flash layout is dropped, the redesigns are built and pushed, and "Still waiting for Kin" at the end is no longer the list of open questions (see [35](35%20What%20was%20built.md)).

Written 24 December 2026, 12:55 (Saigon). All pictures are in the `pictures` folder next to this file.
"Kin chose" means Kin picked or approved it. Anything else says so.

## Flash

### flash-map.png
Four ways to lay out the 32 MB chip.
- **Kin chose (23 Dec 12:06): column 3, "5 MB at the end".** CG100+ at 0x1B00000-0x2000000, storage 0xC80000-0x1B00000 (about 11.8 MB for files), a 128 KB updater at 0xAC0000.
- Kin also wants (23 Dec): CG100+ can update itself from a file, only the PC installer may write the updater, and Casio's OS stays where it is.
- Not chosen: 3.5 MB in the OS area; 5 MB before the files.
- **Do:** build only the chosen layout. Never write the boot code. Never change storage size without a full wipe.
- "Today" in the picture is Kin's 15 MB system. It is still what is on the calculator.

### self-update-exam-mode-off.png
The self-update screens in the emulator, with Exam Mode off.
- Kin said yes (24 Dec 11:12) to a test version for the real 875. Kin has not commented on the look of these screens.
- **Do:** compare the real calculator with these after setup. Follow CONTINUE-HERE.md for the order.
- Kin spotted that older pictures had the green border and the blue R, which mean Exam Mode is ON. Don't use those older pictures. Our screens must never hide or copy those marks.

## App redesigns (built, in branch csaio-combined, never on a calculator)

### eactivity-styles-light.png, eactivity-styles-femboy-dark.png
- **Kin chose: 1 Cards**, with graphs, tables and charts shown live on the page.
- **Do:** use row 1 as the reference. Don't build rows 2 (Notebook) or 3 (Tabs).

### geometry-styles-light.png, geometry-styles-femboy-dark.png
- **Kin chose: 1 Toolbox.**
- **Do:** use row 1 as the reference. Don't build 2 (Side panel) or 3 (Casio+).

### financial-styles-light.png, financial-styles-femboy-dark.png
- **Kin chose: 1 Cards.**
- **Do:** use row 1 as the reference, but with the later typing change below. Don't build 2 (Sentence) or 3 (Casio+).

### normal-size-input-light.png, normal-size-input-femboy-dark.png (Financial and Geometry), typing-small-light.png, typing-small-femboy-dark.png (eActivity)
- Kin's words: first "TOO SMALL. Dont try to squish too much into one small popup", then "not that big bro", "small, but not so small the text clip out of the frame", then **"ye thats better"** (24 Dec 06:59).
- **Do:** keep this size for every place where you type. Check a long number and a fraction: nothing may be cut off.

### All menus
- Kin (23 Dec 22:32): "Try to number everything like financial casio+". Number keys open the choice. With + off, it stays Casio's.

## Themes and logo

### femboy-themes.png
Femboy (Gay) and Femboy (Gay) Dark next to the pink pair.
- Kin asked for the pair. The colours (teal, mint, blue, indigo) are Claude's choice; Kin has not commented on them.
- **Do:** check two teal shades that are too alike in the dark one, rerun the theme tests, and change the colours if Kin wants.

### eactivity-logo-options.png
- **Kin chose (22 Dec): option 1, "Page with thick lines".** Rejected: 2 (looks like just an "e"), 3 (too much like Google Docs).
- **Do:** nothing, it is already built in. Kin's logo style: simple, slim, no 1-pixel lines.

## Still waiting for Kin
- May PR 149 be updated once? Until Kin says so: commit only, no push and no new PR.
- Should "My Drawer" (saved favourite constants) go in CATALOG?
- Is one "Science" app on HOME for Chemistry and Biology fine?
- Are the Femboy (Gay) colours right?
- Setup on the real 875: only Kin runs it, when it is ready.
