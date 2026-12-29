# 35 What was built, what never ran on a calculator, and what is open

State of 29 December 2026. Code paths are in `Kin1009/cg100-plus`, `casio-latest`. Reports are in `docs/reports/`.

## Features

| Feature | Code (`cgos/src/` unless said) | More |
| --- | --- | --- |
| eActivity add-in, notes with LaTeX | `eact.c`, `eact_note.c`, `latex.c`, `g4e.c`, `eactivity/` | [21](21%20Notes%20as%20eActivity%20pages%20and%20LaTeX.md), `REPORT-eactnotes.md` |
| Every page as `.g4e` | `cgos/tools/allnotes.py`; repo eActivity-Reimagined | 21 |
| Password lock | `lock.c`, `lockui.c` | |
| Question by topics | `question.c` | |
| Graph&Table any equation, Table and Trace, thicker lines | `lines.c` | `REPORT-eqtable.md`, test `eqtabletest.py` |
| Vietnamese, school science and maths | `lang.c`, `vnsch.c`, `cgos/vn/`, `cgos/lang/vi.tsv` | [20](20%20Vietnamese%20mode%20and%20school%20pages.md) |
| Computer Science C++ pages | `cgos/notes/cpp/`, `cgos/tools/cpp_pages.py` | [22](22%20Pages%20of%20notes%20inside%20an%20app.md) |
| E-CON5 and the ESP32-C3 box | `econ*.c`, `cgos/econ_esp32/` | [24](24%20E-CON5%20and%20the%20ESP32%20box.md), [17](17%20The%203-pin%20port.md), `docs/ECON5.md` |
| Screen Receiver, both ways | `screenrecv.c`, `recvproto.c`, `tools/screenview_pc.py`, `tools/screenrecv_pc.py` | [12](12%20Screen%20Receiver%20both%20ways.md) |
| Background pictures | `backpic.c`, `backpick.c`, `theme.c` | [15](15%20Background%20image.md) |
| Casio's letters everywhere | `readtext.h`, `osfont.c` | `REPORT-casiofont.md` |
| Memory: hide hidden files, Main Memory view | `explorer.c`, `memview.c`, `lib/files.c` | |
| Python: `json`, `.mpy`, more `os`/`time` | `cgos/mpy129/` | [cloud-build-and-queue](cloud-build-and-queue.md) |
| Hidden part files `.CG*.CGP`, grey rows for missing parts | `parts.c` | `docs/PARTS-FORMAT.md` |
| "Not enough memory" fix | `parts.c` (`x_held`, `x_give`) | [19 Memory](19%20Memory%20that%20runs%20short.md) |
| Flag themes, Femboy themes | `theme.c` | [08](08%20Theme%20rules.md) |
| The add-in menu in our style | `mpm-menu/` | 03 section 10 |
| Installer: macOS, 15 MB for the 875, Erase and restore, eActivity | repo casio-unlocked | [34](34%20Installer%20and%20calculator.md) |
| 12 apps on the 875, Prizoop fix | `tools/fix-prizoop.py` (casio-unlocked) | [23](23%20Apps%20on%20the%20875%20and%20testing%20them.md) |

The top bar (translucent, hide on scroll) is now **upstream's**, not ours.

## On a real calculator

**Has run:** CG100+ 1.1.0 (22 December); the flash setup (24 December, dropped since); the 15 MB jailbreak with OS 2.20 on the 875 (27 December); rescue and reading from OS ERROR; the Screen Receiver cable test, both directions connecting (27 December, about 7 to 10 MB a second).

**Never run on a calculator** (simulator, mock or emulator only): everything built from 26 to 29 December in the table above, the upstream merges, the newer add-in menu image, and Erase and restore inside the app.

## Open

- With the see-through top bar, the battery icon stays full until an off and on. Being fixed on 29 December: don't flash a build from before the fix.
- The upstream PR removes upstream's own fonts (Casio's letters only). Upstream may refuse that part.
- Kin has not decided: flash the newer add-in menu image (it loses Kin's own `mpm` look), and whether to keep that look.
- E-CON5: measure the jack's voltage before connecting anything. Tip = RX and ring = TX by the best sources, which disagree.
- Screen Receiver: Kin's third speed test is not done. Popup leftovers seen once on the real screen were never reproduced.
- The colour glitch on some equations: dropped by Kin until it shows again.
- Vietnamese wording and school pages: not read by Kin or a teacher.
- Graph&Table: time the Table of an equation that isn't a quadratic in y on the calculator.
- Dim screen fix: not tried on the calculator.
- After the newer upstream merge, the sets that need CASIO's OS in the emulator have not run.
- Exam Mode: an old note says the TOOLS menu may open CG100+ in Exam Mode (see 11). Not re-checked in the current installer.
- Prizoop freezes in many games: FL74 has another change for it that can't be stacked on ours as is.
