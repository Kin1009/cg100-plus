# Progress and handoff

> **History only, up to 24 December. Don't act on it.** Its branches (`casio-combined`), folders (`.work/combo`), size limit, "Kin's rules" (no push) and "what to do next" are all out of date. Today's state is [02 Where we are now](02%20Where%20we%20are%20now.md), the rules are [30 Start to end](30%20Start%20to%20end.md), and what was built is [35](35%20What%20was%20built.md).

**CG100+ in flash (setup, dump, self-update): start with [FLASH-CONTINUE-HERE.md](FLASH-CONTINUE-HERE.md).** Setup done on the real 875, 24 December 13:13:29, both parts read back; it starts and TOOLS opens CG100+ (Kin, 13:15). Don't run the normal installer on it now.

## Latest, 24 December (evening)

- The flash setup on the real 875 succeeded: CG100+ runs from flash via TOOLS; Kin will do the post-setup checks (OFF/ON, RESTART + TOOLS, open apps, self-update). Real-calculator steps stay Kin-only.
- The flashport work (the flash5 CGU update handoff, its shared header, the CG100+ side of the self-updater: `cgos/src/cgupdate.{c,h}`, `flash5/upd/upd.h`, main.c and sysapp.c wiring) is now in the combo tree too, with the Version > TOOLS > OS Update path removed (the Version screen says "Press TOOLS for the Licence", and for the CG100+ Update where CG100+ is in its own part of the flash).
- eActivity on HOME now shows only when EACT.g3a is installed.
- The Python CATALOG no longer needs the OS 02.20 word table: with Extras on, only the + extras (close(), from os import *, import os, ...) are listed.
- CGOS is now delivered as `.cgu` (the .CGU compiler, copied to `cgos/tools/mkupdate.py`); `CGOS.g3a` is no longer produced.
- Still open: the numbering across all screen menus (only some screens have it), the Geometry y=f(x) icon detail and box icons, and the Financial init screen design (the card grid was left as it was).

## Flash work: live status, 24 Dec 12:47

**For the flash work, read [CONTINUE-HERE.md](CONTINUE-HERE.md) first.** It is newer than this section. Then read [FLASH-OVERVIEW.md](FLASH-OVERVIEW.md) and [FLASH-GUIDE.md](FLASH-GUIDE.md).

This is newer than anything below about the 5 MB layout. It was copied from the flash work's own reports and not checked again.

**Done**

- **Test tool:** `/Volumes/Code/casio-builds/flash5-test-875`. Kin runs it with sudo. It contains Casio's OS, so never share or commit it. The code is on two local branches: `flash-update` (CG100+) and `flash5-setup` (installer).
- **`check` passed on Kin's real 875:** model 875, stock start-up code, 32 MB, Exam Mode off, now on the 15 MB system.
- **`rescue` from OS ERROR works on the real 875**, with the OS still complete.
- **Nothing has been written to the real calculator's flash.** It starts normally.

**How to enter OS ERROR and use `rescue`**

1. Hold only HOME, 4 and AC, and press RESTART. Never hold AC and BACK together.
2. Let go after 2 seconds, hold 9 for 2 seconds, then hold x for 2 seconds.
3. Send `rescue` first, before any other command. The screen freezes.
4. Unplug, and enter OS ERROR again directly. A normal start in between seems to undo the rescue (likely, not proven).
5. Plug in within a minute and run `check`.

**In progress:** testing the full recovery with a damaged OS, on the pretend calculator.

**Next, in order**

1. That test must pass. If it fails, tell Kin and don't unlock setup.
2. Build the installer version with setup unlocked and the modded CG100+ inside. Kin asked for it to be opened on the Mac, with its path, when it is done.
3. Kin copies the files off first, because setup erases everything. Kin runs setup in person and types the confirmation. **An agent never runs it.**
4. Then on the calculator: open CG100+, turn it off and on, and do one self-update.

**Not proven:** writing an OS from OS ERROR after a real cut-off, and the setup itself on a real 875.

**Open fault, not checked:** the normal installer and the shared CG100+ code may open CG100+ in Exam Mode and hide Casio's marks. Details are in `FLASH-GUIDE.md` and `FLASH-OVERVIEW.md`.

Written on 24 December 2026, about 07:30 Saigon time, for whoever continues: Kin, or an AI tool that has never seen this project. All of Claude's work has been stopped. Where this page and [02 Where we are now](02%20Where%20we%20are%20now.md) differ, this page is newer.

## The short answer

- **Continue from the branch `casio-combined`**, in `/Volumes/Code/cg100-plus/.work/combo`, commit `73c00d45`.
- **All of this morning's work is joined there.** What is still untested is at the end of this page.
- Nothing newer than pull request 149 is online. It is all on Kin's Mac.
- The joined version **has not run on a real calculator**. By the last record, Kin's calculator has version 1.1.0 of 22 December.

## Open fault: Exam Mode

**OPEN FAULT, NOT CHECKED YET in the normal installer or shared CG100+ code:** the TOOLS menu lost its Exam Mode lock on 18 December, so CG100+ or add-ins may open in Exam Mode and hide Casio's green border and R (seen in the emulator with the 5 MB version). Check both, fix it, and mention it for installer PR 4 and CG100+ PR 149. The 5 MB version has its own fix on `flash5-setup` and `flash-update`.

- **Where it was dropped:** in `cu-loader`, the loader both use. `NOTES.md` line 61 says "lock removed 18 Dec 2026", and `src/blob/blob.S` line 10 says TOOLS opens the loader "in every mode". Its public history is one commit, `3be15fe`, so there is no separate commit for the removal. `exam_state()` is still in `src/exam.c`, but nothing calls it.
- **How the 5 MB version fixes it:** `loader_main` in `src/calc/os_calc.c` calls `exam_state(exam_log())` before anything is drawn. Unless the answer is `EXAM_OFF`, TOOLS shows a small box on Casio's own screen and opens nothing. The start at power-on just stops. See the last part of `flash5/launcher/builtin.patch` and `exam_refuse()` in `flash5/launcher/menu.c`, on `flash-update`.
- **Careful:** in cu-loader, `check-os.py` and `check-loader.py` fail if that check comes back, so they need changing too.
- **For now:** Casio's own OS should be put back before any real exam.

## Kin's rules, in force now

1. **No push and no pull request until Kin says so.** Kin's words: "until i say u to PR, dont PR. just work and commit".
2. **Nothing is written to the calculator without Kin's yes for that exact step.**
3. Make small commits, one topic each. When a feature is finished, send Kin pictures.
4. Pull request 149 stays as it is until Kin decides. Later work goes in small pull requests, one topic each.
5. Never use the `builtin-875` option or a 13 MB image. Never change the storage size without wiping the storage first. That is what bricked the calculator on 21 December.
6. Never write the calculator's boot area. Leave `~/casio-probe-backup` unchanged, because the way back is in it.
7. Never commit or upload Casio's OS, the installer's `payload` folder, or `/Volumes/Code/API-KEYS.txt`.
8. Never push these branches, because their history holds private details: `casio-features`, `memory-files`, `python-129*`, `financial-cards`, `geometry-toolbox`, `x-*`. Copy their changes into new commits that use Kin's GitHub noreply address.

More detail is in [03 How to code](03%20How%20to%20code.md) and [04 Git rules](04%20Git%20rules.md).

## Is this morning's work joined?

Checked with git.

| Work | Its branch and last commit | In `casio-combined`? |
| --- | --- | --- |
| eActivity: small typing boxes | `eact-roomier`, `c27ee8ad` | Yes |
| Constants only in CATALOG | `casio-main4`, `6a5fe37a` | Yes |
| Numbers on the menus | `casio-menu-numbers`, `b341b52b` | Yes |
| Financial cards and normal-size typing | `financial-cards`, `b8c063fd` | Yes, as copied commits. Its code files are identical |
| Geometry toolbox and normal-size typing | `geometry-toolbox`, `ec9700bb` | Yes, as copied commits. Its code files are identical |
| Femboy (Gay) themes, first two commits | `femboy-gay-themes`, `113ce669` | Yes |
| Femboy (Gay) themes, last two commits | `461a5bf4` and `cacd7ce7` | Yes, in `73c00d45` |

The last build of `casio-combined` gave `CGOS.g3a` 3,605,028 bytes, which is 28,124 below the limit of 3,633,152, and `EACT.g3a` 2,985,648 bytes. An older note says the limit is 3,584,000. That was before the owner raised it.

## What to do next, in order

1. **Finish and join the themes.** The steps are under "Femboy (Gay) themes" below.
2. **Finish checking the joined version.** The scores are under "Tests on the joined version" below. Then start the joined build in the emulator. The build before this morning's changes started there; this one was not tried.
3. **Get Kin's answers** to the questions in the next section.
4. **Try it on the calculator**, only with Kin's yes, following section 10 of [03 How to code](03%20How%20to%20code.md).
5. When Kin says so, make the pull requests.

## Waiting for Kin

1. **Should the 5 MB layout go into the installer?** That work would be on the Mac only. Trying it on the calculator needs a separate yes, and the first setup wipes the storage.
2. **Should pull request 149 be updated?** It clashes with the owner's newer code, 64 files at the last count, and it lacks our fix for the x-th root sign (`661dd7f9`, which is in `casio-combined`).
3. **Does Kin use My Drawer?** That is Casio's list of saved favourite constants. It went away with the old constants menu when the + is on. With the + off it is still there. If Kin uses it, add it to CATALOG.
4. **Are the newest typing boxes and the themes right?** Kin said "ye thats better" about the smaller number typing. The gay men's flag colours were Claude's reading of the request; Kin has not confirmed them.

## Each piece of work

### The joined version

- **Where:** `/Volumes/Code/cg100-plus/.work/combo`, branch `casio-combined`.
- **Done:** the owner's code up to pull request 167 (`f3a9c1a2`) with all of ours: the three redesigns, menu numbers, Python 1.29, Memory explorer, Science, password, Link and the rest.
- **Constants:** searching "Physical Constants" on HOME opens CATALOG > Sci Constants. The search also had a drawing fault, which is fixed.
- **My files:** it opens from eActivity, choice 2, or by searching on HOME. It shows the notes, tables and pictures copied over by USB.
- **Where to put a fix:** if it has nothing to do with the redesigns or the menu numbers, commit it on `casio-main4` (`.work/next`) and merge that into `casio-combined`.
- **Upstream:** the automatic check for the owner's new commits is off. The last one it checked was `0495f8e`; `casio-combined` already has the newer `f3a9c1a2`. Look for new ones by hand.

### Femboy (Gay) themes

- **Where:** `/Volumes/Code/casio-builds/femboy-gay-themes`, branch `femboy-gay-themes`, last commit `cacd7ce7`. Everything is committed.
- **Done:** both themes work in the simulator. The light one is clean. The older pink pair is now the bi one.
- **Unfinished:** in Femboy (Gay) Dark, two shades in the teal icons are too alike. It is a small colour matter, not a text problem. The calculator build of this branch was stopped part way.
- **Next:**
  1. In `cgos/src/theme.c`, set that theme's `ic2` colour to `0x78E8B8`, then run `python3.13 cgos/tools/iconpal.py`.
  2. Build the simulator and look at the Question screen, where two pairs of pixels may remain. The helper `themes-try.py` in the handoff folder compares colours.
  3. Run `v103themetest`, `themetest`, `theme2test`, `femboytest` and `v110polishtest`, then update their numbers in `cgos/tests/baseline.txt`.
  4. Merge into `casio-combined`. If `cgos/tools/langlist.txt` clashes, take either side and run `python3.13 cgos/tools/langlist.py`.
  5. Run `./build.sh cgos`, check the size, and take new pictures.
- **Full note, with every score:** `/Volumes/Code/casio-builds/handoff-20261224/themes.md`

### Financial and Geometry

- **Where:** `/Volumes/Code/casio-builds/financial-cards` and `/Volumes/Code/casio-builds/geometry-toolbox`, each with a branch of the same name. They are joined, so continue in `casio-combined`.
- **Done:** Financial has nine numbered cards, a form in plain words, an answer card and year-by-year bars. Geometry has numbered tool cards in five tabs, hints and measurements in a strip. Typing uses normal-size digits that are not cut off.
- **Unfinished:** some tests were not run again after the typing change, most of all `v110geomtest`, `v101geomtest`, `v101apptest` and `v110mythemetest`. The pictures in `docs/shots/FIN-CARDS` and `docs/shots/GEOM-BOX` show the old typing.
- **Watch out:** both folders show changed files in `cgos/sim` and `cgos/src/elog.c`. Those are only for building on this Mac. Never commit them there.
- **Full note:** `/Volumes/Code/casio-builds/handoff-20261224/geometry-financial.md`

### eActivity

- **Where:** `/Volumes/Code/casio-builds/eactivity-redesign-20261223/src`, branch `eact-roomier`. It is joined, so continue in `casio-combined`.
- **Done:** pages made of cards, with live graphs, tables and charts. TOOLS is one numbered sheet. The typing box is small and grows with what you type, and CATALOG works inside y=. All 358 of its tests pass in the simulator.
- **Unfinished:** nothing known. It has not run on a calculator.
- **Watch out:** pages are saved in our own `.g4e` format. Pages Kin has saved must keep opening.

### The 5 MB layout with its own updater

- **What it is:** CG100+ gets a fixed 5 MB place at the end of the chip, and can update itself without a PC. Storage for files becomes 11.85 MB.
- **Where:** `/Volumes/Code/casio-builds/brick-study-20261223/reserved-region/end5mb`. This is **not in git**. Start with `docs/RESULTS.md`, `docs/SETUP-PLAN.md` and `docs/BACK-TO-STOCK-PLAN.md`. In `RESUME.md`, read the end first, because the beginning is old.
- **Done:** it works in the emulator, including power cuts, bad files, low battery, four updates in a row and restarts.
- **Unfinished:** it is not in the installer. It has never run on a calculator, and it is **not approved for flashing**. It was built on older CG100+ code (`6b510bf8`), so the update screens must be moved to `casio-combined`.
- **Next, only if Kin says yes:** follow `docs/SETUP-PLAN.md`, on the Mac. That plan says the restore program must first have worked on a real calculator.
- **Watch out:** the TOOLS menu program must end below memory address `0x8C7F4000`, or turning off crashes it. The older `mpm-menu` in `casio-unlocked` is too big. After any change to the OS image, its checksum at `0xB5FFF8` must be made again.

### The installer

- **Online:** pull requests [3](https://github.com/PointOfPressure/casio-unlocked/pull/3) and [4](https://github.com/PointOfPressure/casio-unlocked/pull/4) are open on casio-unlocked. Number 4 builds on number 3. Leave them as they are unless Kin asks.
- **Where:** `/Volumes/Code/casio-builds/casio-unlocked-pr`, branch `recover-875`, commit `25180e6`.
- **Done:** erase and restore for the 875, and a fix so that Initialize All clears the whole 15 MB storage. All 362 self-test checks passed on the Mac.
- **Unfinished:** the new parts have not run on a calculator. The real Linux and Windows builds were not run, and neither was the full Mac app build of that exact code. The owner has to approve GitHub's Linux run.
- **Watch out:** the CG100+ inside the installer is from 22 December, older than `casio-combined`. `/Volumes/Code/casio-unlocked` is an older folder with uncommitted work and without the storage fix. Don't build from it, and don't clean it up without asking Kin.
- **Private restore program:** `/Volumes/Code/cg100-restore`. The original tool restored Kin's calculator on 22 December. This newer program has not run on one.

## Saved for later

- **Emulator test of the calculator build:** `cgos/tests/ouremutest.py`, (`.work/emu` is gone since 26 December; page 13 has the new way). It compares the calculator's build with the simulator. It is written but has had no full run.
- **Small pull requests:** `casio-menu-numbers` is on the owner's code by itself and is ready to be the first one, when Kin says so.
- **Main folder:** `/Volumes/Code/cg100-plus` itself is still on the old `casio-features`. Make a backup branch before moving it up.
- **`lib` changes:** the same changes have to go into the owner's `cg100-sdk`.
- **Popup leftovers:** CATALOG and TOOLS once left old bits on the real calculator's screen. It was never reproduced.

## Tests on the joined version

These ran in the simulator this morning on `casio-combined`:

- **Passed in full:** `eacttest` 358, `v110keystest` 1484, `v200geomboxtest` 161, `v110geomtest` 76, `v101geom3test` 25 and `menunumtest` 147.
- **`v110searchtest` got 366 of 368.** The two that are missing were not looked into. Run it in `.work/own` to see if the owner's code gets the same.
- **`v101geomtest`, `v1fintest` and `v101conictest` can't run there.** They need private pictures of Casio's screens (`ref/scrape`), which that folder doesn't have.
- **Not run on the final joined code:** the theme tests, `v101apptest`, `v110mythemetest` and `v110polishtest`, unless newer lines are in the file below.

The newest scores are at the end of `/Volumes/Code/cg100-plus/.work/combo/cgos/tests/out/SCORES`. The first number is the score and the second is the expected one.

## Backups and notes

- **Newest backup:** `CG100+ backup 2026-12-24 (2).zip` on the Desktop, with `HOW TO RESTORE.txt` inside. It has every commit named on this page, these guides, the handoff notes, and the source and plans of the 5 MB layout. The first zip is older and can be kept as a spare.
- **Notes from the last workers:** `/Volumes/Code/casio-builds/handoff-20261224/`
- **Older notes, one per subject:** `~/.claude/projects/-Volumes-Code/memory/`. Start with `MEMORY.md`. Check them against git, because some are older than this page.

## Added at 07:27 on 24 December, by the thread that joins the branches

This is newer than the page above. Job 1's merge is done. The backup zips were made before `73c00d45`; its two commits of the themes are also on `femboy-gay-themes`.

- **`casio-combined` is now at `73c00d45`, not `19a7dc12`.** Nothing is uncommitted, and nothing was pushed. Added since: the last two commits of `femboy-gay-themes` (`461a5bf4`, teal icon shades; `cacd7ce7`, its tests, marked WIP), and the higher test counts for `v110geomtest` (76) and `v200geomboxtest` (161).
- **The builds in `.work/combo` are from `19a7dc12`**, so they lack the last teal shades. `cgos/CGOS.g3a` is 3,605,028 bytes and `eactivity/EACT.g3a` is 2,985,648. This pair has not been started in the emulator.
- **Passed on `19a7dc12`, in the simulator:** eacttest 358, v200geomboxtest 161, v110geomtest 76, v101geom3test 25, menunumtest 147, v110keystest 1484, lettertest 3220. v110searchtest is 366 of 368: the other two need Linux.
- **Not checked:** v1fintest, v101geomtest and v101conictest stop at once in `.work/combo`, because Casio's private frames (`ref/scrape`) aren't there. So Financial's new input has no test result on the joined branch. No theme suite has run since the Femboy (Gay) themes were joined.

What to do next, in order:

1. Run `cgos/sim/build.sh` in `.work/combo` (first `source /Volumes/Code/cg100-plus/.work/env.sh`), then femboytest, theme3test, theme2test, v103theme2test, v103themetest, v110mythemetest and v110polishtest with `.work/suites.py combo 4 NAMES`.
2. Get v1fintest to run without the private frames, and don't count the frame checks it skips as passed.
3. Build the final pair: `zsh /Volumes/Code/cg100-plus/.work/combobuild.sh LOGNAME`. It must stay under 3,633,152 bytes.
4. Start it in the emulator with `cgos/tests/ouremutest.py` (page 13 says how; the old `.work/emu` is gone). That test is unfinished: its newest form has never had a full run.

## CG100+ in flash with updates (Claude, started 24 December, 10:20)

**Start with [FLASH-GUIDE](FLASH-GUIDE.md): the whole story, the next steps, every command and the mistakes to avoid.**

**24 December, 12:19: `check` passed on Kin's real 875.** It is the first real-hardware proof of this program's USB path. It wrote nothing. **At 12:22 `rescue` failed there:** our program stopped before it sent anything. **At 12:44 it passed:** after `rescue`, `check` answered from OS ERROR on the real 875 (reading only; writing from there isn't tried). The setup version and a dump of the whole chip are in `flash5-setup-875` (START.command). Setup has run on the real 875 and it starts; the dump hasn't run yet. Details: "For the next agent" in FLASH-GUIDE.md. **Danger:** the start-up code has a hidden menu that erases files; use only the keys in FLASH-GUIDE.md. Only Kin runs the test version, one step at a time. Nothing is pushed.

**Test version for Kin's 875: `/Volumes/Code/casio-builds/flash5-test-875`.** Start with its `README.txt`. **Not ready for setup:** only `check` and `rescue` are open, and they write nothing to flash. Setup, update and back to stock are locked (`WAY_BACK_SEEN` in `src/flash5.rs`) until Kin has seen the way back from OS ERROR on this calculator. Never commit or share that folder: Casio's OS is in the program.

- **OS ERROR:** a setup cut off in the OS part always ends there. The rescue was made for the 876. The 875's start-up code has the same USB part, so it probably fits, but nobody has tried it on an 875. An earlier note that the two start-up codes differ almost everywhere was wrong.
- **Exam Mode:** the green border and R in the earlier pictures were Exam Mode, switched on by the test scripts, not by CG100+ or the installer. Every emulator result before 11:45 was seen with it on. The main runs were done again with it off. TOOLS, the updater, the update page and the installer now refuse while it is on.
- **Writes:** the updater now writes 32 bytes at a time, not 512, because some chips take no more.

| | Folder | Branch | Starts from |
| --- | --- | --- | --- |
| CG100+ | `/Volumes/Code/casio-builds/flash-update` | `flash-update`, commits `523edcaf` and later | `73c00d45`, fixed: it doesn't follow newer commits |
| Installer | `/Volumes/Code/casio-builds/installer-flash5` | `flash5-setup`, commits `f0c4953` and later | `25180e6` (`recover-875`) |
| Emulator and tests, never in git (Casio's OS is in it) | `/Volumes/Code/casio-builds/brick-study-20261223/reserved-region/end5mb` | none | |

**What it does:** CG100+ gets a fixed 5 MB at the end of the chip. It updates itself from a `.CGU` file: System > Version > TOOLS > CG100+ Update. If an update is cut off, TOOLS installs the file again. Storage for files becomes 11.85 MB. On every other calculator the row isn't there.

**Shared files it changes, for the merge:** in CG100+ `cgos/src/main.c`, `cgos/src/sysapp.c`, `cgos/tools/langlist.txt` (made again by `langlist.py`). In the installer `Cargo.toml`, `src/main.rs`, `src/proto.rs`, `src/payload.rs`, `src/device.rs`. Everything else is new: `cgos/src/cgupdate.c`, `cgos/src/cgupdate.h`, `flash5/`; `src/flash5.rs`, `assets/flash5/`, `docs/flash5.md`, `tools/make-flash5-patch.py`.

**Read first:** `flash5/README.md` (layout, update file, how to make one), `flash5/STATUS.md` (every test, every gap with its command), and `docs/flash5.md` in the installer (setup, update, back to stock).

| Part | State |
| --- | --- |
| Update page in CG100+ | simulator and emulator: passed |
| Setup result from the installer, opening, OFF and ON | emulator: passed |
| Update to the end, cut halfway, install again from TOOLS, Exam Mode off | emulator: passed, nothing changed outside the 5 MB |
| Updater. **DO NOT RUN ON A CALCULATOR** | emulator only |
| Installer: setup, update by cable, back to stock. Locked | pretend calculator only: wrong model, OS, chip or start-up code, Exam Mode, wrong addresses, the cable out at each stage. 64 of 64 passed on the final code, and 63 of 63 in the test version itself |
| Casio's flasher taking the 5 MB as a range by itself | **not proven**, only read in its code |
| Tout initialiser by its keys, TOOLS settings, ON after an hour off, CG100+'s screen suites on the new page | not tested |
| A window for this in the installer | not made: command line only |

**Size:** 3,607,860 bytes. The limit is 3,633,152 (`cgos/CMakeLists.txt:18`, `.github/workflows/build.yml:23`), so 25,292 are left.

**Commands:** `source /Volumes/Code/cg100-plus/.work/env.sh` first, then in the CG100+ folder `cgos/sim/build.sh` and `./build.sh cgos`. In the installer folder (it needs a copy of `payload`, which git ignores) `cargo build --features flash5`, then `target/debug/casio-unlocked flash5 selftest` (15 minutes, or 1 minute when `sha2` and `ruzstd` are built with opt-level 3). In the emulator folder `scripts/queue10.sh 0`, then `home setup`, `on setup`, `open`, `cut`, `go`.

**Next step:** merge `flash-update` into the joined branch, build, run `queue10.sh` again, then the gaps in `flash5/STATUS.md`. For the test version, the next step is Kin's: steps 1 and 2 of its README.
<!-- end of the flash section -->
