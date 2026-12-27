# Hand-over, 27 December 2026, 19:50 (UTC+7)

`casio-latest` (fada0d9e) is the branch to continue from. It holds upstream's `main` up to `6d75c747`, all of our features,
and the branches background-image, build-cache and screen-receiver. This branch adds only this file and `docs/mac-tests-wip/`.
Delete this file before the pull request to upstream.

## 1. First: the core is too big

`./build.sh cgos` on fada0d9e fails: "region `rom' overflowed by 5188 bytes" (limit of `CGOS.g3a`: 2,097,152). Nothing has been changed for it yet.

1. Move `src/question.c` (about 3.8 KB) into the late group `solve`. `question_pick()` is called only from `x_eqx.c`, which is in `solve`
   already. Add `src/question.c.obj` to `solve=` in `cgos/CMakeLists.txt` and `*cgos/src/question.c.obj` in `eactivity/CMakeLists.txt`, and `question`
   to the file-name regexes below the LATE list, wherever `x_eqx` is named. Mark functions reached from outside with `LATE(solve);`.
2. At least 1.4 KB more is needed. Candidates, compiled sizes: `recvproto.c` 2.4 KB with `screenrecv.c` 1.5 KB (reached from `usblink.c`'s
   `screen_recv_run`); `g4e.c` 6.9 KB, if the core really uses it (the map file names it); `x_statnotes.c` (28.8 KB unpacked, now packed in the
   core as `notes`) into the part CGMATHS. `logos.c`, `lock.c` and `lockui.c` must stay in the core.
3. Build both `./build.sh cgos` and `./build.sh eactivity`; then `cgos/tests/sizes.txt`, `sizetest`, `noparttest`, `latetest`.

## 2. Tests

The full run (260 suites, stand-in OS image, compared with `public.txt`) finished. Below their record, still to check:
v101worktest 272 (273), v101mergetest 240 (241), v103powertest 18 (19), py129safetest 63 of 69, v200uxtasktest 96 of 100 (its key path is fixed, not run
again), opt1test 175 (178), v200readingtest 1208 (1209), v103themetest 112 (118 with the real image), femboytest 420 (427 with the real image),
groupstest 91 of 96 (needs `flock`, so run it on Linux).
Only on Linux: v200crashtest, v200animtest, latetest parts 2 and 3 (part 1: 481 of 481). Run these in the cloud.

Changed for the new HOME letters but not run since: critsubjectsfixtest, gcseboardtest, menunumtest, sciplay/scitest, v200hometiletest, v200subjtest,
v200holdtest, v200keyreptest, v200kin173test, ouremutest (emulator). They may use HOME letters too: homes3test, homes4test, edxfix3test, questtopictest,
v110searchtest, v200cstest, v103perfemu, v200stoptest, v103themetest, eacttest. Run again: cqtest, v101pythontest, v200langtexttest.
v201homekeystest gives 24 of 24 where the old baseline was 25: find out why.

Rules: at most 5 busy processes (`CG_CPUS=5`), smallest suites first. Don't lower a baseline because a private picture is missing.
Runs rewrite tracked pictures: from `cgos/tests`, `git checkout -- pfix1_frames pfix2_frames pfix3_frames pfix4_frames ux7_frames`.

## 3. Then

1. The dim-screen fix: branch `dim-wake`. Merge it when its own thread says it is ready.
2. The Mac tests: `docs/mac-tests-wip/README.md`.
3. `docs/reports/REPORT-casio.md`: add the full run, the letters, the USB screens merge, the `cas_tools.c` range check (upstream's fault, fixed),
   background picture, build cache, Screen Receiver. The sizes in it are of an older build.
4. Fetch upstream and merge anything newer than `6d75c747` with a real merge, never `-X ours`. Look for lines of ours lost without a conflict (`ourstest`).
5. Before the pull request, follow what Kin last said about being asked first. Its text: title, then the main features added, changed and removed,
   then details. Include the computer programs for Screen Receiver. Say that nothing of this version was run on a real calculator.

HOME letters: they start at L on the first place after the numbered apps and run without gaps, by place. On 2.20 Question is M, Link N, Science O;
with eActivity installed, eActivity is O and Science P. On 02.00 (no E-CON5) all are one letter earlier.

## 4. After the pull request, one at a time, each on its own branch

1. Memory: hide files and folders that start with `.`
2. Memory: a data explorer for Main Memory, details and values of every entry
3. Vietnamese: letters in all fonts but the smallest, and the language files
4. Python: more of `os` and `time`
5. Python: `json`
6. Python: `.mpy` files
7. Graph & Table: graph any equation, such as x²+y²=1
8. Science in its own g3a, a Vietnam choice beside AQA and Edexcel, all biology, physics and chemistry of grades 9 to 12
9. A version of Notes where each note is a `.g4e` for eActivity, with more math symbols, LaTeX and general figures in eActivity.
   Anyone must be able to rebuild a note from a blank `.g4e`.

## 5. A clean Linux computer

    tools/get-toolchain.sh          # Linux x86_64, compiler and gint
    python3 tools/get-os-image.py "fx-CG100 OS Ver.2.20 Update.exe"      # CASIO's own updater; never commit what it makes
    ./build.sh cgos && ./build.sh eactivity
    cgos/sim/build.sh
    cd cgos/tests && CG_CPUS=5 python3 public.py run SUITE --in-place --out FILE.json

Read `AGENTS.md` and `docs/DEVELOPING.md` first. These steps are from their text; they were not tried from a clean clone.

## 6. Only on Kin's Mac

- The OS 02.00 image and the emulator with its images. So no 02.00 checks and no `ouremutest` in the cloud.
- The giac build. Without it, `v210castest` (1,350 checks) and `v210casemutest` (20) can't run.
- Finished builds, the guides folder, the calculator and its backups. Nothing in the cloud can test a real calculator.
