# Handoff: the queued features (27 December 2026)

`casio-latest` is the full version. Each queued feature is built on it, then gets a small PR of its own into the fork's `main` (base the fork, not upstream). Nothing of this
has run on a calculator. The queue has not been started.

## Build and test in the cloud (Linux)

    tools/get-toolchain.sh                      # ~/.local/share/cg100-toolchain
    apt-get install -y p7zip-full ccache; pip install sympy numpy pillow
    ./build.sh cgos; cgos/sim/build.sh          # also ./build.sh eactivity
    python3 cgos/sim/standin.py cgos/sim/build/standin.bin     # no OS image needed: export CG100_OS=$PWD/cgos/sim/build/standin.bin
    CG_CPUS=12 CG_SUITES=6 python3 cgos/tests/public.py run SUITE... --in-place --out /tmp/x.json

- Without 7z the core comes out 5 to 10 KB bigger and may not fit.
- `--in-place` in a separate git worktree avoids waiting for a build slot. With the defaults most of a 4-CPU machine stands idle.
- New words need lines in `cgos/lang/{fr,es,pt,it,nl}.tsv`.
- A file moved to a part goes in `LATE`/`PARTS` **and** the `n MATCHES` lists of `cgos/CMakeLists.txt` (else objcopy fails on LTO objects); `eactivity/CMakeLists.txt`
  has its own lists. Code in a part may not run at every key or from an interrupt.
- The simulator leaves out `recvproto.c`; so do `recurvalues.py` and `v1smalltest.py`.

## Room in the core

- `casio-latest`: CGOS.g3a 2,084,408 bytes, **12,744 left** of 2,097,152.
- The fork's `main` (upstream 2.1 + light + Screen Receiver): about **1,500 left**. The Background PR adds about 3,300 more than that: **about 2,560 bytes over**, so it
  is open but not merged. Something has to leave the core first (the core is already `-Os`). Candidates to look at: constants of `namefont.c` (11 KB), `probsim_anim_data.c`
  (13 KB), `stattests.c` (7 KB) into packs (`src/coldstr.h`), then `latetest` must pass.

## Test sets below their record on casio-latest (not fixed)

Upstream 2.1 passes these; ours does not, so they are ours. Not bisected.

- `femboytest` 420 of 427 (record 421): HOME's splash line is not drawn; a heart sits between a lit Catalog row's name and value.
- `v103themetest` 112 of 118: the search popup (`pt_search_name`) keeps 250 pixels that are not the page in dark themes; "Database keys as the OS" differs.
- `v200langtexttest` 38 of 161 (record 43): names that no longer fit in other languages, first "CxHy from Gas Volumes  Chemistry" in search.

## Notes for the queue items

- **Vietnamese.** Kin wants it built without asking upstream. CG100+ already has its own choice: System > Language (`cgos/src/lang.c`, `lang_choose`, `SI_LANG`:
  1 follows the OS, 2+n is language n). Casio's OS has no Vietnamese, so a seventh language must be stored as 2+n and must not be written to the OS (`os_lang_set`).
  `LANG_COUNT` and `lang_names` are 6; `cgos/tools/langpack.py` `CODES` too. Words: `cgos/lang/*.tsv` and CG100+'s own table. Glyphs: `tools/mkchars.py` explains how CG100+
  draws letters CASIO has not (CASIO's letter plus an accent of ours, codes E8 21 to E8 FF); Vietnamese needs many such, with two marks on one letter, so check the free
  codes first. Kin named h.20142022.xyz (ClassWiz CW, F4 table) as a glyph source: check its licence before taking anything.
- **Installer apps on OS 2.00 / 2.20 for the 875** is in the queue for the installer thread's side, not here.
- A new app or big feature goes in a part of its own (`docs/ARCHITECTURE.md`, "how to add one").

## Not in the five small PRs (only on casio-latest, Kin to decide)

eActivity; flag and Femboy themes and the Nonbinary flag stack; Question's topics and pictures; password lock; Science and Periodic Table apps on HOME; CATALOG
constants and formulae; Memory long names and editor; Prime Factorization in FORMAT; menu order for International; greyed menu items; Python CATALOG on OS 02.00 and Python
1.29 pack; numbered menus, Geometry and Financial pages; add-ins on HOME; macOS build of the simulator and tests; build cache and CPU sharing; the mpm menu.
Simultaneous (every solution) needs no PR: upstream 2.1 has it.

## Learned while adding "Hide Hidden Files" (27 December)

- The simulator does not check file names; `lib/files.c` (`valid_path`) does. A file feature can pass every test in the simulator and be refused on the calculator, so test the name rule itself (memfilestest's `names` case).
- On `main`, CG100P.CFG has no value left for a new setting (the Background PR adds room). Use a spare bit, as `SI_OSSAVE` does, or settle that PR first.
- In Memory's explorer the list is read by `read_names()` in `cgos/src/explorer.c`; Casio's own Storage Memory (the + off) is `smem_tab()` in `memory.c`.
