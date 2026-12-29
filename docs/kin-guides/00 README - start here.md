# How to do CG100+ (start here)

Written by Claude for Kin, 24 December 2026. It is for Kin, or for any person or AI tool that has never seen the project.

**CG100+** is a program (an "add-in", the file `CGOS.g3a` plus part files next to it) for the Casio fx-CG100 calculator. It redraws Casio's own system, pixel for pixel, and adds A-level maths help, themes, eActivity, Python, science and more inside Casio's own apps.

## The guides

| Read this | For |
| --- | --- |
| [01 Where everything is](01%20Where%20everything%20is.md) | Which folder and branch is which, and how to back it up |
| [02 Where we are now](02%20Where%20we%20are%20now.md) | What is finished, what is not, what to do next |
| [03 How to code](03%20How%20to%20code.md) | Build, simulator, tests, size limit, calculator safety |
| [04 Git rules](04%20Git%20rules.md) | Commits, branches, pull requests |
| [05 Logos, icons and UI](05%20Logos,%20icons%20and%20UI.md) | How to draw like Casio: every size, colour and step |
| [06 Design sketches](06%20Design%20sketches.md) | How to design a screen before coding it |
| [07 Styling rules](07%20Styling%20rules.md) | Layout, text, lists, popups, cards, wording |
| [08 Theme rules](08%20Theme%20rules.md) | How themes work, and how to add one |
| [09 Other graphic design](09%20Other%20graphic%20design.md) | Graphs, contrast, motion, pictures for a pull request |
| [10 Objectives](10%20Objectives.md) | What the project is for, and how to choose what to do |
| [11 Progress and handoff](11%20Progress%20and%20handoff.md) | **Read this to carry on the work:** every piece, its branch, what is left and the next step |
| [12 Screen Receiver both ways](12%20Screen%20Receiver%20both%20ways.md) | Calculator to PC and PC to calculator: how it works, and the speed test |
| [13 Porting to the newest upstream](13%20Porting%20to%20the%20newest%20upstream.md) | **The newest page.** The current branch, how to merge the owner's changes, testing on a Mac, traps |
| [14 Updating the 875 to OS 2.20](14%20Updating%20the%20875%20to%20OS%202.20.md) | Why CASIO's updater failed, the safe order, and what 2.20 needs from us |
| [15 Background image](15%20Background%20image.md) | Your own PNG, BMP or JPEG behind every screen, with three levels: how it works, what was learned. Simulator only so far |
| [16 Recovery on OS 2.20](16%20Recovery%20on%20OS%202.20.md) | What to do if a write to the 875 stops, and what is proven. Read before the first write |
| [17 The 3-pin port](17%20The%203-pin%20port.md) | Input and output on the 2.5 mm jack: pins, registers, test steps |
| [18 Fast builds](18%20Fast%20builds.md) | Why builds were slow, the shared cache, the limit of 8 busy programs, the quick installer build |
| [19 Memory that runs short](19%20Memory%20that%20runs%20short.md) | "Not enough memory": what holds memory, how it is given back, how to look for a leak |
| [20 Vietnamese mode and school pages](20%20Vietnamese%20mode%20and%20school%20pages.md) | Science and Maths for Vietnam's grades 9 to 12, how to change a page, and traps |
| [21 Notes as eActivity pages and LaTeX](21%20Notes%20as%20eActivity%20pages%20and%20LaTeX.md) | Making `.g4e` pages from notes, LaTeX in eActivity, how the two repositories stay in step |
| [FLASH-CONTINUE-HERE](FLASH-CONTINUE-HERE.md) | Dropped: CG100+ in flash. Kept as a record, and for what to do if a setup was cut off |
| [PICTURES-AND-CHOICES](PICTURES-AND-CHOICES.md) | The design pictures, what Kin chose, and what to do with them |
| [FLASH-OVERVIEW](FLASH-OVERVIEW.md) | Dropped: CG100+ in flash, the layout, rules, tests and mistakes not to repeat |
| [FLASH-GUIDE](FLASH-GUIDE.md) | Dropped: CG100+ in flash, commands, logs and changed bytes |

`examples/` has pictures. `scripts/` has small programs you can run.

## The five rules that matter most

1. **Never write anything to the calculator without Kin's yes for that exact step.** It was bricked once, on 21 December 2026.
2. **Never push or open a pull request until Kin says so.** Commit on the Mac only.
3. **With the + turned off, every screen must be exactly Casio's.** Anything we add is hidden behind `os_extras`.
4. **Show Kin a picture before building a new screen or logo**, and again when it is finished.
5. **Say what was really tested.** "It built", "it works in the simulator" and "it works on the calculator" are three different things.

## If you only have ten minutes

1. Open Terminal.
2. Go to the finished work:

```bash
cd /Volumes/Code/cg100-plus
```

3. Load the settings. Do this in every new Terminal window:

```bash
source /Volumes/Code/cg100-plus/.work/env.sh
```

4. Take a picture of any screen, without a calculator:

```bash
python3.13 ~/Desktop/"how to do CG100+ by Claude"/scripts/screenshot.py ~/Desktop/home.png Light "HOME"
```

5. Open `home.png` on the Desktop.

## Using another AI tool

Give it this folder and paste this first:

> You are helping me with CG100+, an add-in for the Casio fx-CG100. Start with "13 Porting to the newest upstream.md" in this folder: it says which branch is current and how to work on it. "11 Progress and handoff.md" has the older history. Read the other guides before you change anything, then `AGENTS.md` and `docs/PLAN.md` in the repository. Work in `/Volumes/Code/cg100-plus`, on a new branch made from `casio-latest`. Commit locally only. Never push, open a pull request, or write to my calculator unless I say so for that step. Show me a picture before you build a new screen. Explain things to me step by step in plain words, and tell me what you tested and what you did not.

Do not let it read `/Volumes/Code/API-KEYS.txt`. Give it the `cg100-plus` folder, not the whole `/Volumes/Code` drive.
