# 34 The installer and the calculator

The installer is Casio Unlocked, a Rust app. **Its `payload/` folder holds CASIO's OS images, the flasher, the menu and the apps. It exists only on the Mac. Never commit, upload or share it, or a build made with it.**

## Where

| What | Where |
| --- | --- |
| The newest installer source | `main` of `Kin1009/casio-unlocked` (it has all of `upstream-2.0.4`) |
| Its folder on the Mac | `/Volumes/Code/casio-builds/os220-875/installer-204` (its repository is `casio-builds/casio-unlocked-pr`, remotes `fork` and `origin`) |
| Helper scripts | `casio-builds/os220-875/*.sh`, private, paths written for that folder. Read a script before running it |
| Logs | `casio-builds/os220-875/logs/` |

## Building without Casio's files (cloud)

```bash
python3 tools/stub-payload.py          # on main it is tools/stub-payload.sh
cargo build --release && cargo clippy --release
target/release/casio-unlocked selftest
```

A made-up payload says nothing about the real files. The build refuses to open a real calculator. `tools/drive-test.py` and `tools/fake-calc.py` test the drive code and the window (see the top of each file).

## Packing CG100+ into the installer (Mac)

1. Build the version to ship. `build-next.sh` builds CG100+ and eActivity in `os220-875/cg100-plus` (check out the commit there first) and copies them to `os220-875/next/`.
2. `pack-next.sh /Volumes/Code/casio-builds/os220-875/next` fills `installer-204/payload/`. The "what's new" lines and the date are written inside the script: change them first. It runs:
   - `tools/pack-payload.sh cgplus BUILD/cgos DATE "news" ...` with `CG_NO_GIAC=1` (our build has no giac; without the variable the list tool refuses it),
   - adds `EACT.g3a` and `.CGEACT.CGP` of one build,
   - `python3 -I tools/fix-prizoop.py payload`.
3. The version in `cgos/parts-info.json` must be above upstream's release, or the installer downloads upstream's CG100+ instead.
4. A new or removed part: the installer reads `parts.json`, but `src/selftest.rs` and the lists name parts by hand. Check them.

## The notes for eActivity (Games and apps)

Since 29 December 2026 the payload has a file more, `NOTES.BIN.zst`: all pages of [21](21%20Notes%20as%20eActivity%20pages%20and%20LaTeX.md). **Without it the app doesn't compile.** To add it, or to renew it after a text has changed:

```bash
python3 cgos/tools/allnotes.py /tmp/notes     # in cg100-plus, simulator built first
tools/pack-payload.sh notes /tmp/notes        # in casio-unlocked, changes only this file in payload/
target/release/casio-unlocked selftest --only-notes
```

- The drive counts in pieces of 4 KB, and most pages are smaller. So 3.4 MB of pages take about 8 MB. Everything fits only with the 15 MB storage; that is why each subject has a tick.
- `CGNOTES.INF` on the drive holds a mark of each page the app copied. A page that doesn't match its mark was changed by the person: it stays, and the Done screen names it. Delete the page on the calculator to get the original back.
- The code is `src/notes.rs`. `ONLY=notes HANDS=1 CG_NO_GIAC=1 tools/fake-calc.py` walks through the window with a pretend calculator.

## The Mac app on GitHub's Macs

`.github/workflows/mac.yml` builds and starts the app on Intel and Apple silicon, with the made-up payload. A Mac job that is **cancelled after 15 minutes with no steps got no Mac**. That says nothing about the code: start it again later. `docs/BUILD-MAC.md` has the steps and what was tried where.

## Self-test (Mac, real payload)

```bash
cd /Volumes/Code/casio-builds/os220-875/installer-204
cargo build --profile quick && target/quick/casio-unlocked selftest
cargo build --release          # the one that is used
```

- Don't load `.work/env.sh` in that Terminal (it hides the Rust cache settings).
- It must end in passed, **except one case that fails on purpose**: the model 875 image with 15 MB storage, until that exact image has been run on a calculator. Never loosen a check.
- A build that has not passed must not touch a calculator.

## Flashing: only Kin

An agent builds, tests and explains. **Kin presses, types and plugs in.** The 875 has had the newer add-in menu since 29 December, so a new CG100+ **needs no OS write**: see the end of [19 Newer add-in menu](19%20Newer%20add-in%20menu%20for%202.20%20on%20the%20875.md). The steps below are only for a time the OS must be written again:

1. CASIO's Mac driver (`fxASPIDriver2`) **off**, batteries good, files copied to the Mac, Exam Mode off.
2. A trial that writes nothing: calculator in OS Update, then `sudo <installer> dryrun storage`. It must name model 875, 02.20 and the storage image, and say `(files stay)`. Anything else: stop.
3. Open the installer, Get permission, Jailbreak. About 8 minutes. Touch nothing.

Never offer "update itself" from an old installer: it doesn't know an 875 on 2.20.

Copying only CG100+ (no OS write) is in [03](03%20How%20to%20code.md), section 10: copy `CGOS.g3a` and **all** its parts from one build, compare, eject.

## Recovery

Read [16 Recovery on OS 2.20](16%20Recovery%20on%20OS%202.20.md) **before** any write. In short:

- Write stopped but still in update mode: leave batteries and cable, run the same job again, no RESTART.
- OS ERROR: cable out, RESTART, plug in, press **Rescue first**, then RESTART and write within a minute.
- If it shows neither: only HOME, 4 and AC with RESTART, then 9, then ×. **Never AC and BACK together.**
- The boot area (below 0x20000) is never written.

| Proven on Kin's 875 | Not proven |
| --- | --- |
| 15 MB jailbreak with 2.20 (27 December) | Writing from OS ERROR after a real cut |
| Erase and restore to 02.00 with the older tool | Erase and restore inside this app |
| Rescue, then reading from OS ERROR | USB and Exam Mode under the newer menu |
| The newer add-in menu image (29 December) | |

`casio-unlocked-220` in the same folder wrote the older system. Keep it: it is the way back (page 19).
