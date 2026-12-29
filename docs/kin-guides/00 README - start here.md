# How to do CG100+ (start here)

Written by Claude for Kin, 24 December 2026. It is for Kin, or for any person or AI tool that has never seen the project.

**CG100+** is a program (an "add-in", the file `CGOS.g3a` plus part files next to it) for the Casio fx-CG100 calculator. It redraws Casio's own system, pixel for pixel, and adds A-level maths help, themes, eActivity, Python, science and more inside Casio's own apps.

## Start here

**New to the project, person or AI: read [30 Start to end](30%20Start%20to%20end.md), then [02 Where we are now](02%20Where%20we%20are%20now.md).** They lead to setting up (31), updating to upstream's latest commit (32), pull requests (33), the installer and the calculator (34) and what was built (35). Where an older page says something else, 30 to 35 count.

## The guides

| Read this | For |
| --- | --- |
| [30 Start to end](30%20Start%20to%20end.md) | How a task goes, the standing rules, and where to read next |
| [31 Setting up](31%20Setting%20up.md) | Repos, branches, the Mac, the cloud, building, tests, emulator |
| [32 Updating to upstream](32%20Updating%20to%20upstream.md) | **Updating to upstream's latest commit, step by step** |
| [33 Pull requests](33%20Pull%20requests.md) | PRs in the forks and to upstream, and the text format |
| [34 Installer and calculator](34%20Installer%20and%20calculator.md) | Packing, self-test, flashing, recovery |
| [35 What was built](35%20What%20was%20built.md) | Every feature, what never ran on a calculator, open problems |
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
| [11 Progress and handoff](11%20Progress%20and%20handoff.md) | History up to 24 December. Out of date: use 02 and 35 |
| [12 Screen Receiver both ways](12%20Screen%20Receiver%20both%20ways.md) | Calculator to PC and PC to calculator: how it works, and the speed test |
| [13 Porting to the newest upstream](13%20Porting%20to%20the%20newest%20upstream.md) | Traps and testing from the first port. How to merge now is page 32. Covers merging the owner's changes, testing on a Mac, traps |
| [14 Updating the 875 to OS 2.20](14%20Updating%20the%20875%20to%20OS%202.20.md) | Why CASIO's updater failed, the safe order, and what 2.20 needs from us |
| [15 Background image](15%20Background%20image.md) | Your own PNG, BMP or JPEG behind every screen, with three levels: how it works, what was learned. Simulator only so far |
| [16 Recovery on OS 2.20](16%20Recovery%20on%20OS%202.20.md) | What to do if a write to the 875 stops, and what is proven. Read before the first write |
| [17 The 3-pin port](17%20The%203-pin%20port.md) | Input and output on the 2.5 mm jack: pins, registers, test steps |
| [18 Fast builds](18%20Fast%20builds.md) | Why builds were slow, the shared cache, the limit of 8 busy programs, the quick installer build |
| [cloud-build-and-queue](cloud-build-and-queue.md) | Building and testing in the cloud, room in the core, what each queued feature taught |
| [FLASH-CONTINUE-HERE](FLASH-CONTINUE-HERE.md) | Dropped: CG100+ in flash. Kept as a record, and for what to do if a setup was cut off |
| [19 Memory that runs short](19%20Memory%20that%20runs%20short.md) | What to do when something says Not enough memory |
| [19 Newer add-in menu](19%20Newer%20add-in%20menu%20for%202.20%20on%20the%20875.md) | The flash steps for the current installer build |
| [20 Vietnamese mode](20%20Vietnamese%20mode%20and%20school%20pages.md) | Vietnamese and the school pages |
| [21 Notes as eActivity](21%20Notes%20as%20eActivity%20pages%20and%20LaTeX.md) | `.g4e` pages and LaTeX |
| [22 Pages of notes inside an app](22%20Pages%20of%20notes%20inside%20an%20app.md) | Text pages in an app |
| [23 Apps on the 875](23%20Apps%20on%20the%20875%20and%20testing%20them.md) | The other apps, and the emulator in the cloud |
| [24 E-CON5](24%20E-CON5%20and%20the%20ESP32%20box.md) | Sensors through an ESP32-C3 |
| [25 Merging upstream](25%20Merging%20upstream.md) | Short notes from the large merge |
| [PICTURES-AND-CHOICES](PICTURES-AND-CHOICES.md) | The design pictures, what Kin chose, and what to do with them |
| [FLASH-OVERVIEW](FLASH-OVERVIEW.md) | Dropped: CG100+ in flash, the layout, rules, tests and mistakes not to repeat |
| [FLASH-GUIDE](FLASH-GUIDE.md) | Dropped: CG100+ in flash, commands, logs and changed bytes |

`examples/` has pictures. `scripts/` has small programs you can run.

## The five rules that matter most

1. **Never write anything to the calculator without Kin's yes for that exact step.** It was bricked once, on 21 December 2026.
2. **Small pull requests inside Kin's own forks are fine. A pull request to upstream waits for Kin's go** (page 33). Never force push.
3. **With the + turned off, every screen must be exactly Casio's.** Anything we add is hidden behind `os_extras`.
4. **Show Kin a picture before building a new screen or logo**, and again when it is finished.
5. **Say what was really tested.** "It built", "it works in the simulator" and "it works on the calculator" are three different things.

## If you only have ten minutes

1. Open Terminal.
2. Go to the finished work:

```bash
cd /Volumes/Code/cg100-plus
git fetch kin && git status --short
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

> You are helping me with CG100+, an add-in for the Casio fx-CG100. Read "30 Start to end.md" and "02 Where we are now.md" in this folder, then `AGENTS.md` and `docs/PLAN.md` in the repository. Work on a new branch made from the newest `casio-latest`. Never open a pull request to upstream or write to my calculator unless I say so for that step. Show me a picture before you build a new screen. Explain things step by step in plain words, and tell me what you tested and what you did not.

Do not let it read `/Volumes/Code/API-KEYS.txt`. Give it the `cg100-plus` folder, not the whole `/Volumes/Code` drive.
