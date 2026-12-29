# 13 Porting to the newest upstream

> **29 December:** to update from upstream, follow [32](32%20Updating%20to%20upstream.md). `casio-latest` is pushed now. The traps and test tips below still help.

Written 26 December 2026, from doing it. "Upstream" is the owner's `main`, `PointOfPressure/cg100-plus`. "Ours" is Kin's version.

## The short answer

- **The port is the branch `casio-latest`**, checked out in `/Volumes/Code/cg100-plus`. It is on this Mac only: nothing is pushed.
- **CG100+ is always a `.g3a` plus files.** The version that lived in flash and updated itself (`.CGU`) is dropped. Its branches (`flash-update`, `flash5-setup`) are kept but not used.
- `casio-combined`, `casio-main4` and the `.work/combo` folder are finished with. Don't continue from them.

## Why the first port broke

1. **It started from the wrong base.** `395e60ec` lacks the 42 newest commits of pull request 173, so the password page and more were missing. The clean end of our work is **`bde72818`** (branch `backup-20261226-ours`).
2. **It used `git merge -X ours`.** At every clash that throws the owner's change away without a word. New features then have half their code: CATALOG, Question and System broke that way.
3. **Then single files were copied back**, so files that belong together came from different versions.
4. `casio-combined` already held merges that had silently deleted things of the owner's.

## How to do it

1. Look: `git fetch origin`, then `git log --oneline casio-latest..origin/main`.
2. Make a safety branch: `git branch backup-DATE casio-latest`.
3. `git config merge.conflictStyle diff3`, then `git merge origin/main`. Diff3 also shows what the lines were **before** either side changed them. Compare each side with that, not with each other.
4. Settle each clash by meaning. Order of preference, in Kin's words: "Their NEW features FIRST, then OUR existing features, then their existing features."
5. **Look at the files git deleted or merged by itself too**: `git diff --stat HEAD^1` and `HEAD^2` afterwards. A merge can remove a file of ours without a clash.
6. Build the simulator **and** the calculator file. On a Mac the linker may hide a missing function: `nm -um cgos/sim/build/sim` should list no function of ours except the weak ones (`_econ_run`, `_exam_run`).
7. Run the suites, look at the screens, commit. Merge often: 13 commits at a time is easy, 150 is not.

## Who owns what

| Keep the owner's | Keep ours |
| --- | --- |
| System, with our Password/Username row added | Password lock and its recovery |
| Geometry toolbox, Financial cards, menu numbers (they took ours from pull request 173 and tidied it) | eActivity (`EACT.g3a`) and its HOME icon |
| Very large whole numbers, MicroPython 1.29, Memory's tools | Simultaneous > Any |
| Link and Screen Receiver (sending), cable and OFF fixes | Science and Periodic Table as apps on HOME |
| Self-test, `.CGP` parts | Search and constants in CATALOG, our logos, Femboy (Gay) details |
| | The mpm menu in our style (`mpm-menu/`) |

## How upstream is built now

- `CGOS.g3a` is the core and must stay **under 2 MiB (2,097,152 bytes)**. The old 3.6 MB limit in page 03 is no longer true.
- Big subjects are **parts**, files next to it: `CGMATHS`, `CGPYTHON`, `CGFURTH`, `CGBIO`, `CGCHEM`, `CGPHYS`, `CGGCSE`, `CGCS`, `CGDISC`, `CGAPPS`, `CGGIAC`, `CGTEST`, and since 26 December `CGCAS`, `CGDOCS`, `CGFONT` and one `CGLANG..` for each language, all `.CGP`. Copy the ones that belong to the same build together.
- A part may be missing on the calculator. Code that opens one asks first (`PART_THERE`), and its first line is `LATE(name);`.
- Code that runs at every key, on every frame or from an interrupt can't be in a part.
- `docs/ARCHITECTURE.md` has "how to add one".
- **`eactivity/CMakeLists.txt` has its own copy of the `LATE` and `PARTS` lists.** When upstream adds a part to `cgos/CMakeLists.txt`, add it there too, or eActivity stops linking with `undefined reference to late_...`.

## Traps we fell into

- **eActivity went back to HOME** after OFF: the number that says which app to go back to was read as a school subject. Subjects take the numbers after `APP_COUNT`. Check that range when an app is added.
- A new full-screen menu should use `menu_list()`, so its numbers, touch rows and Full Screen come for free. Menu Numbers is a setting and is **off** at first.
- `mpy129` has its own `formatfloat.c`. Two files with the same name in different folders overwrite each other's object file if the build puts both in one folder.
- **`mpm.bin`**: build with `./build.sh` in `mpm-menu/`. The same file, byte for byte, needs `SOURCE_DATE_EPOCH` set to 21 December 2026 and the pinned version of `cu-loader`.
- CATALOG's labels come from the calculator's own OS. On OS 02.00 the table is at other addresses, and `os_rom()` in `osfont.c` turns one into the other. 844 labels were compared, 0 wrong.

- **A feature that upstream replaced with its own version can lose a piece of ours.** Prime Factorization could not be reached at all for a while: our menu row was gone, and theirs is only there with the + off. Try each of our features by hand after a merge.
- **Compiler warnings show bad merges.** "Unused function" or "defined but not used" in a file both sides changed usually means that its caller was lost. Compare the warnings with those of upstream's own code.
- **AC stops long work since version 2.** Loops call `work_begin`, `work_stop` and `work_end`. An app that calls `work_leave` also needs `work_left()` in its own key loop, or the next long sum stops at once.
- **Two sides can pick the same name.** `CAS_CELL` and `live_t` each meant one thing in our code and another in theirs. The compiler catches most of these, but not two `#define`s with the same value.
- **Themes: large gradients look dirty on this screen**, because it has few shades of each colour. The LGBTQ+ themes now use flat colours with thin stripes. After any change to `palettes[]`, look at HOME, a list and a popup at real size.

## Testing on a Mac

- `cgos/tests/run.sh` needs Linux tools the Mac lacks (`flock`, `nproc`, `timeout`, `prctl`). Use this instead, from `cgos/tests`, after `source /Volumes/Code/cg100-plus/.work/env.sh`:

```bash
python3 public.py run searchtest cqtest --in-place --out /Volumes/Code/cg100-plus/.work/result.json
```

- **Compare with the owner's untouched code on the same Mac** before blaming a change. Many suites can't reach their full number here (no pictures of the real OS, no emulator, no Linux).
- Run one lot at a time. With several, suites hit their time limit and look broken. An empty result is a time limit, not a failure.
- Some suites write pictures into tracked folders (`pfix1_frames` to `pfix4_frames`, `ux7_frames`). Restore those with `git checkout --` before a commit.
- A suite that ends with code 9 after `SIM_CUTAT` is right: that is the pretend power cut.
- Stopping a run can leave its simulators behind. Stop those by the folder they run from, not all of them.

## When a suite falls short after a merge

Ask these in order. Most shortfalls were the test's route, not a bug.

1. **Compare with `cgos/tests/public.txt`, not `baseline.txt`.** The first is what a run without Casio's OS pictures can reach. Its columns are suite, passed, failed, seconds, needs.
2. **Is it the stand-in OS image?** Public runs use `cgos/sim/build/standin.bin`. It has no element data and no other languages, and its letters are wider, so some labels are cut or lose their first half. Run the same keys with the real image (`CG100_OS`) and with the owner's simulator before you blame a change.
3. **Is it our HOME?** With the + on, our cells are in another order. By default Link is one LEFT from the start, Question two, E-CON5 three, Exam Mode four. HOME scrolls as little as it can, and its first page looks the same with Question on or off, so a test that checks Question must press UP first.
4. **Is it our System list?** From the bottom: CG100+, then Password/Username, then Capture Format.
5. **Is it Calculate's TOOLS?** We have no Prime Factorization row there (it is in FORMAT), so rows below it are one DOWN nearer.
6. **Is it a graph picture in two themes?** Smooth graph lines mix colours at the edges. Set `SIM_LINES=1` when a test compares them.
7. **Is it the search?** On HOME, a space is the DOT key.
8. **Is it My Files?** We have no Database > My files. Without `EACT.g3a` there is no eActivity cell on HOME either, so `ALPHA 9` is Science there (letters leave no gap). Tests open My Files by searching HOME for MY FILES.
9. **Is it a list that both sides changed?** `EACT.g3a` had silently lost its protection in the Memory app, because the owner's shorter list of protected files won. Compare such lists name by name with `bde72818`.
10. **Is it CATALOG?** With the + on, our categories are in another order, so a letter key lands on another one. Count from the end: UP is All, UP UP is Calculus, UP UP UP is Algebra.
11. **Is the page black in Casio's own colours?** Periodic Table is. Tests that check how a page is dimmed behind a popup need a light page, such as one element's page.
12. **Does the total differ too?** We have no Database app, so a suite that counts icons in every theme has fewer checks. Then compare the failures, not the passes.
13. **Is it Formulae?** The owner opens it from the Database menu, which we don't have. Ours is CATALOG > Formulae, the B key from Calculate.
14. **Is it Question?** Ours opens on big pictures, three to a page. It opens on 29 topics, then the types of one topic. A test that wants one type types a letter first, which searches them all; one that wants every type opens each topic in turn.
15. **Does the test expect Biology, Chemistry or Physics on HOME?** We have one Science icon for the three, with a list of those that are taken. Comp Science is therefore one LEFT from the start of HOME, not two. Science is on HOME even when no science is ticked.
16. **Does a test need a key route?** `cgos/tests/catpick.py` has the CATALOG ones and `questpick.py` the ones to each question type. Use them, don't count rows again.
17. **Does a test read HOME's texts from the log?** The name "Periodic Table" is written letter by letter there, so a test that takes the first text gets one letter. Look at all the texts.
18. **Is it a list in Full Screen?** The top of the next row must show at the bottom, picture and all. A picture that refuses to be cut off leaves a gap there.
19. **Is it a recorded hash of a screen?** Run the same keys on the owner's simulator too. If theirs gives the recorded one, compare the two pictures: one of our own looks (the lit row's square corner, for example) is a new record, anything else is a fault.
20. **Is the result file old?** `out-public` keeps the files of earlier runs, so counting them says more suites ran than did. Count from the run's own json file.

One real bug was found this way: a Femboy sparkle from HOME stayed on the next app's page, because the app now opens straight from its tile. If a decoration remembers where it was drawn, check that the thing it decorates is still there.

After a merge that touches `palettes[]`, run `python3 cgos/tools/iconpal.py` again.

## A merge can lose our lines without a conflict

The "Any" row of Simultaneous could be selected but was never drawn, because an earlier merge quietly took the owner's loop limit. Git said nothing. So after every merge:

1. List the lines that are in `backup-20261226-ours` but neither in its base nor in today's files, and judge each one. Most were replaced on purpose. The rest are losses.
2. Run our own suites: `anytest`, `locktest`, `eacttest.py`, `questtopictest`, `cntrytest`, `theme3test`, `menunumtest`. The owner's suites can't notice that something of ours is gone.
3. When one of our tests fails, look at the screen before changing the test. Two `locktest` failures were only old expectations: the connection box now opens on HOME after unlocking, as Casio's does, and `CUSTART.BIN` gives the password message.

## Every new text needs five translations

- CG100+ has French, Spanish, Portuguese, Italian and Dutch files in `cgos/lang/`. A new text needs a line in all five, or one in `same.txt`. `python3 cgos/tools/langpack.py --check` lists what is missing (it needs the real OS image).
- Look at the pages with `SIM_LANG=fr` and the others. Translations are longer, so they can run off the edge. "name (list)" in the same file is a short form for a narrow row.
- A single plain word can come out in Casio's sense of it: "On" became the French for "for", and "Motion" became "Type". Use a longer text when that happens.
- Never join a sentence out of translated words. Write whole sentences.

## The emulator check, step by step

The PC simulator is our own C code built for the Mac. The emulator runs the real calculator file on Casio's OS, so it finds what the simulator can't. It showed us that Science was missing from HOME after a skipped tour.

1. The driver is `flowx.test` (test `TestFlow`) in `/Volumes/Code/casio-builds/brick-study-20261223/reserved-region/end5mb`. Leave it and its images as they are. Never share or commit the images: they contain Casio's OS.
2. Use the image `EMULATOR-ONLY-x-kin15.bin`. It has 15 MB of storage, the launcher's hook and no Exam Mode. The others are in Exam Mode or start a CG100+ that is built into them, so you would be testing the wrong program.
3. Put `CGOS.g3a`, every `CG*.CGP` **and `mpm-menu/build/mpm.bin`** in the storage. Without `mpm.bin`, TOOLS on Casio's HOME does nothing. Casio's own HOME can't open add-ins.
4. TOOLS opens ADD-INS, EXE opens CG100+, BACK skips the tour, HOME goes to its HOME.
5. `cgos/tests/ouremutest.py -v --keep FOLDER` does all of this and compares each screen with the simulator. It needs `CG100_EMU` (the driver) and `CG100_EMU_IMG` (the image). `CG100_EMU_STATE` goes on from a snapshot and saves about 20 minutes.
6. The driver knows only some key names. The others go by row and column, from the codes in `lib/cg.h`.
7. The image is OS 02.00, so run the simulator with `SIM_OSVER=02.00`. E-CON5 is not on HOME there.

It does not show speed, power, the real keyboard, a cable or real flash. Only a calculator does.

## Two more traps

- **Look at HOME after a skipped tour**, not only with the simulator's own settings, which have more subjects ticked: `SIM_ONBOARD=1` and the keys `BACK HOME UP`. A new user sees that HOME.
- **The self-test presses keys by itself.** Its list is `cgos/src/selftest_checks.inc`. Each change to HOME or a menu can send it to the wrong screen while it still says all is well. Run it with `SIM_STDIR=FOLDER` and look at the pictures.

## Building on a Mac

- To build the owner's untouched simulator, copy the Mac parts of our `cgos/sim` (`build.sh`, `cg.h`, `simhost.h`) and our `cgos/src/elog.c` into a separate copy of their code. Without `elog.c` it builds but stops at once with "symbol not found ... data_start".
- Clang stops at a call to a function with no prototype, gcc on Linux doesn't. A test that compiles our files itself needs `-Wno-error=implicit-function-declaration -include simhost.h`.
- `tools/build-giac.sh` now works without `flock` (it uses perl's). Set `CG_GIAC` to our ready-made `giaccore` folder so that it doesn't build giac again.
- After merging, build the simulator from scratch. Relinking an old build folder can leave out a file upstream just added. The Mac linker accepts that when the call is marked weak, and the simulator then crashes on that call (exit code 139, address 0).
- Theme contrast checked on the calculator uses a quick estimate, which can be 0.6 too high on a dark bar. Ask it for 5.6 when you need 4.5.
- `mkpacked.py` and `mklogos.py` take more than two minutes. `cbpalette.py` is quick with `--only NAME`.
- **Don't run a build and two full test runs at once.** The link step starts hundreds of small programs, and at a load of 200 it took over 15 minutes.
- **`env.sh` changes HOME** to `.work/home`. Write `~/...` in full in any command after it, not `~`.
- **giac on this Mac**: clone branch `v1giac` of `PointOfPressure/khicas-cg100` into `.work/giac`, and link its `toolchain` folder to ours. It also needs `libsupc++.a`. We used the one from the fxSDK in `~/.local/share/fxsdk`, which is from an older compiler (14.1, ours is 16.2). It links, but say so in the pull request, and try giac on a calculator.
- **eActivity is now two files**: `./build.sh eactivity` gives `EACT.g3a` and `CGEACT.CGP`. Both go on the calculator, and both must come from the same build.
- **Build a new simulator beside the one the tests are using**: `SIM_OUT=/some/folder ./build.sh` in `cgos/sim`, then move the finished `sim` into `build/`. Rebuilding in place breaks every suite that is running.
- **Suites that use Python's process pools** crash on a Mac, which starts pools another way. Pass `mp_context=multiprocessing.get_context("fork")`.
- **Choosing a simulator for the tests**: set `SIM`, `COST_SIM`, `SIM_BIN`, `CG_SIM` and `THEME_SIM`. The suites don't agree on one name. The animation suite reads only `THEME_SIM`, and without it you are testing the old build without knowing.
- **"0 warnings" from a build that only recompiled a few files says nothing.** Count them in a build of every file, and compare with upstream's own.

## The power-off helper is a second program

`cgos/hook/offhook.c` is compiled into `cgos/src/offhook_bin.c`, which is in git. A merge keeps one side's bytes, so the helper can be the owner's while the source is ours. After every merge that touches `cgos/hook/` or `cgos/src/boot.c`, run `cgos/hook/build.sh` and look at whether `offhook_bin.c` changed.

## Two animation faults the port had

- `theme_sel_rect` draws the lit box **and** tells the animation where it is. For a round button such as Execute use `theme_sel_pill`, which only draws. Otherwise the page scrolls when the selector should turn into the button.
- `os_cur_app` is -1 for a page opened over HOME by its search. "Is HOME on the screen?" has to ask what was drawn (`at_home`), or our full-page Question list doesn't scroll.

## Joining upstream 2.0.1 (27 December)

- **HOME's letters**: upstream gives the later cells a letter by place. Ours has other cells there, so ours go on after Science: Q, R, S and so on. M, N, O and P always belong to Question, Link, eActivity and Science.
- **Reference pictures**: `gcseboard_frames` and `v110polish_ref` are pictures of upstream's screens. Where ours looks different on purpose, look at the old and new picture side by side, then record them again with the suite's `--update`. Afterwards, put back every file whose pixels are the same, because saving again changes the file but not the picture.
- **Source `.work/env.sh` in every shell.** Without `CG100_OS` the simulator gives no picture and the error doesn't say why.
- **Science reopens where it was left**, also when it is opened with its letter. A test that then presses DOWN EXE goes to another form. That is the test's mistake, not a fault.

## Joining upstream's Notes (27 December)

- **Two numbers above the subjects**: CAS and Notes have a "subject" number that no subject has, and eActivity has 100 and 101. When CG100+ starts again after an off, `main.c` and `cgos/sim/sim.c` must accept every number up to `OS_AT_EACT`. Our check stopped at the last subject, so an off in CAS or Notes came back to HOME. `ourstest.py` checks this now.
- **Pictures loaded on demand are counted by hand**: `NONE` in `cgos/src/packed_assets.c` is 10 in ours and 11 upstream. A merge takes theirs without a conflict. Run `cgos/tools/mkpacked.py` and compare.
- **The core has a limit of 2 MiB and ours is nearly full.** Data that only one app draws can move to a part: Question's pictures went from the core to `CGMATHS.CGP`, and nothing on the screen changed.
- **`latetest` reads the object files of the default simulator** (`cgos/sim/build/obj`). Build that one again after a merge, even if you test another.
- **Look at the load first** (`uptime`). At 300, a test that needs one minute needs twenty, and timing checks fail for no reason.

## Joining upstream's new CAS app (27 December)

- **The CAS app is Calculate now, in another mode** (`cas_on` in `calc.c`). A change to Calculate changes the CAS app too, so look at both. A line in the history has three more fields (`ans`, `filled`, `noans`): any code of ours that fills in a history line by hand must clear them, as `fn_store()` does.
- **It needed 12 KB of the core and 8 KB were free.** The solver behind Simultaneous (Curves), `cas_any.c`, moved to `CGMATHS.CGP`. To move a file: name it in the `solve` list of `cgos/CMakeLists.txt`, in the two lists of compile flags there, and in the same list of `eactivity/CMakeLists.txt`. It only works for a file that nothing outside its part calls directly. 4,500 bytes are free after it, so new features have to go into parts.
- **Without giac** the CAS app solves equations (`x²=9`), does numbers and shows Working. An expression with a letter (`2x+x`) says "Needs giac". That is upstream's own behaviour, not a fault of the merge. `CG_WITH_GIAC=1` builds the 3.1 MB file it asks for.
- **`v210castest` can't run on this Mac**: it needs a simulator with giac inside.
- **Don't run every suite before checking upstream again.** We had to stop a full run halfway because a new version came in. Fetch first, merge, then run once.
