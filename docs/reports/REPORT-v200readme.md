# v200readme: the README, its pictures and the release texts for 2.0.0

Not merged: it goes on main at the moment 2.0.0 is released. Nothing was published.

![The first screens, on a computer and on a phone](../shots/v200readme/first-screens.png)

The whole page: [light](../shots/v200readme/page-light.png), [dark](../shots/v200readme/page-dark.png), [on a phone](../shots/v200readme/phone.png).
[The release notes](../shots/v200readme/release-notes.png). These were rendered on a PC in GitHub's colours and widths, not by GitHub itself.

## For Sayer to decide

1. **There is no + to turn off.** The brief asked for what turning it off does, but the calculator has had no such switch for a while. The README
   says so, and how to leave for Casio's own OS instead. Right?
2. **The site says "ON opens CG100+ straight away".** That is only true when Start in CG100+ is On, and it starts Off. README and notes say "can". The site's line needs
   the same change, or the setting has to start On.
3. **The Gay theme** is named in the README and the notes, but has no picture, because you took it off the site's theme picker. Fine, or do you want one?
4. **"Much of 2.0.0 was tested in a simulator and an emulator, and less on a real calculator"** is under Known limits. The site doesn't say it. Keep it?
5. **The descriptions and topics** in [descriptions.txt](../release-2.0.0/descriptions.txt), for all three repositories. None has topics today.
6. **Casio's name** is on the calculators in the first picture, as on the site's and the installer's.

## On release day

1. Merge main into this branch.
2. `CG100_OS=... python3 tools/readme-pictures.py`: all pictures again, about 50 seconds. Look at each one, then commit.
3. Merge it into main **before** the release is made: the notes take their picture and links from main.
4. Paste `docs/release-2.0.0/notes.md` as the release's text, and set the descriptions.

**What depends on jobs that weren't on main (a9b979ce4) yet:**

| job | what to look at again |
|---|---|
| v200pride (new themes) | the list of themes in the README and the notes |
| v200reading (big text) | "Larger text in menus" under Every day; the titration picture |
| v200subjsearch | the results in `solve.gif`; the search line under Every day |
| v200menunum (numbers are a setting) | nothing here shows or names them; HOME's numbers are Casio's |
| v200eqfast (faster graphs, loading bar) | `graph.png`, `graph3d.gif` |
| v200langtext | "What CG100+ adds is in English only", in the README and the notes |

## What changed

- **README.md** is new, with the site's words where the site says the same thing.
- **Pictures**: 14, two of them moving (`solve.gif` 190 KB, `graph3d.gif` 915 KB). The nine old ones are replaced or gone. One script takes them all. They use the theme
  Casio Unlocked, not Light as the first brief said, so that README, site and installer look alike. Four themes have a picture of their own.
- **The first picture** is our 3D model three times: HOME, a working and a 3D graph from this main's simulator on the displays. It is a black card with round corners.
- **docs**: DEVELOPING.md has the picture script and names all of docs/. ARCHITECTURE.md, AGENTS.md and PYTHON.md no longer sound as if the calculator had a + switch.

## Where each claim was checked

| claim | where |
|---|---|
| exact integral, Show Working | `working.png`: differentiated by hand, it gives x² sin x |
| search by the question's words, then the method | `solve.gif`: y = x³-6x²+9x has its maximum at (1, 4) and minimum at (3, 0) |
| subjects and boards | `cgos/parts-info.json`, My Subjects in the simulator |
| exact values on graphs, x²+y²=9, inequalities | `graph.png` (root -√3); REPORT-v110implicit |
| 3D turning while a key is held | REPORT-v200g3d: 12 to 18 pictures a second; the GIF shows 12.5 |
| the other apps | HOME in the simulator, REPORT-v110dyna, -v110conic, -v110geom, -v110fin |
| MicroPython 1.29, Casio's scripts still run | REPORT-v200py129; mean 68 and sd 12.1 in the simulator |
| My files, search inside notes and tables, PDFs by title | REPORT-v101files, -v200notefind, docs/cudb.md |
| booklet, unit circle, exact values | Database > Formulae in the simulator |
| themes, six of your own | `cgos/src/theme.c`, docs/THEMES.md |
| undo, redo, copy, paste | REPORT-v110daily, `cgos/src/help.c` |
| languages; additions in English | REPORT-v200lang |
| larger text, colour-blind colours, animations, Start in CG100+ | `cgos/src/sysapp.c`, System in the simulator |
| leaving and coming back | the welcome tour's text, `cgos/src/onboard.c` |
| parts, giac and 15 MB | docs/ARCHITECTURE.md, REPORT-v200giac |
| model 875, install steps, times, one more OS write | the installer's 2.0.0 branch and its reports |
| what is new since 1.0.2 | the first commits of those features are later than 1.0.2 (19 Dec) |
| what was fixed | REPORT-v200real, -v200tear, -v200catback |
| who did what | git log, co-author lines, the reports of v200py129, v200kinfix, v200kinbig, v200kin173, cgos/src/sysapp.c (Supporters) |
| licences | NOTICE.md, the LICENSE files, docs/licences |

## Checks

- crithomefixtest (229 of 229) and critgraphfixtest (572 of 572), the two suites that read the README.
- Links: files all there; web addresses answered, except git.planet-casio.com (gint, fxSDK), which didn't answer from here in 20 seconds. Those two are the old README's.
- At 390 pixels wide nothing is wider than the page but the build commands, which scroll in their box.
- Nothing was run on a real calculator, and the calculator build wasn't made: no code changed. No inbox notes came.
