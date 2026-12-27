# casio: eActivity, a password, and more maths

## In short

- **eActivity**: a new add-in (`EACT.g3a` with its part `CGEACT.CGP`) for pages with text, calculations, live graphs, pictures and strips that open other apps.
- **A password** for CG100+, asked at the start and after `ON`, with a recovery code.
- **Simultaneous (Curves)**: 2 to 6 equations of any kind, and every solution (the first ten when there is no end of them).
- **Question** in categories, with a picture for every type, and `TOOLS` and `SETTINGS` while typing.
- **Prime Factorization in FORMAT** with the + on, for long whole numbers too.
- **Science** on HOME: Biology, Chemistry and Physics from `main`, in one app. It lists the ones that are ticked, or all three while
  none is, so a skipped tour doesn't hide it. **Periodic Table** is an app of its own.
- **The LGBTQ+ themes** have flat flag stripes in place of the gradients.
- **Everything on `main` up to af5cbab7 is kept**: the parts, the CAS app, live documents, Link, Screen Receiver, the languages,
  MicroPython 1.29, Memory, Geometry, Financial, the self-test. A few screens look different or sit somewhere else. The table
  below lists each one.
- **This merged version has not run on a real calculator.** It was checked in the PC simulator, and in part in an emulator with Casio's OS.

How to use each part, with pictures: [docs/casio](../casio/README.md).

## What this replaces

These are choices, not fixes, and each is separate. If you prefer the screen on `main`, say which and it can go back.

| On `main` | Here | Where |
|---|---|---|
| System > User Name | Password/Username, on the same row; the rest of System is as on `main` | `sysapp.c`, `lockui.c` |
| Database on HOME | gone from HOME with the + on. Periodic Table is an app, Biology, Chemistry and Physics are in Science, the constants are in CATALOG > Sci Constants, Formulae is a CATALOG row, My files is in eActivity | `home.c`, `catalog.c`, `database.c` |
| Question on HOME, off until chosen | on until switched off | `settings.c` |
| Question's list and small pictures | categories, and larger pictures, one for each type | `question.c`, `logos.c` |
| Prime Factorization in TOOLS | in FORMAT with the + on; in TOOLS as the OS has it with the + off | `calc.c` |
| The grey "TOOLS: Working" row | no row. `TOOLS` still opens on Show Working | `calc.c`, `solver.c` |
| CATALOG search: words centred in the title | "Search:" with a line to type on | `catalog.c` |
| Long messages in popups | they wrap, the box grows, then it scrolls | `popup.c` |
| The LGBTQ+ themes' gradients | flat stripes in each flag's colours | `theme.c` |

## Things to decide

1. **The Exam Mode record.** The lock and the power-on hook read the OS's own record of Exam Mode (`cgos/src/exam.h`), so
   that they do nothing during an exam. They only read it. `main` took its Exam Mode check out, and `noexamtest` guards that.
   The test passes, but this is a new use. If you don't want it, the lock has to ask in Exam Mode too, or come out.
2. **Size.** This is one large pull request, against the "small and about one thing" rule. The parts share HOME, System and
   the popups, so they were merged together. The commits are split by part, and it can become several pull requests.
3. **The core is nearly full**: 12,876 bytes are left under its 2 MiB, against about 85,000 on `main`. The password, HOME and
   the popups have to be in the core; more could go into a part.
4. **CI** builds `CGOS.g3a` and the simulator only. `EACT.g3a` needs `./build.sh eactivity`, which CI does not run yet.

## Changes outside `cgos/src`

| File | Change |
|---|---|
| `lib/files.c` | one line; cg100-sdk needs the same |
| `cgos/hook/offhook.c` | it runs inside the OS: Start in CG100+ after an off in a Casio app, and nothing of it in Exam Mode |
| `cgos/sim/` | what eActivity needs to run in the simulator, and a build with clang on macOS |
| `tools/build-giac.sh` | builds on macOS |

## Sizes

Built on a Mac with the same compiler version as the toolchain's. The giac part is the light build of khicas-cg100's `v1giac`,
linked with a `libsupc++.a` from GCC 14.1 (the compiler is 16.2), so please build that part again with your own toolchain.

| | bytes | the limit |
|---|---|---|
| `CGOS.g3a`, here (`main`: 2,012,076) | 2,084,276 | 2,097,152 |
| the core and its parts, without giac and the languages (`main`: 4,610,036) | 4,682,676 | |
| `EACT.g3a`, new | 1,802,180 | 2,097,152 |
| `CGEACT.CGP`, new, needed beside it | 2,355,992 | |

@@TESTS@@

## Not tested, or known gaps

- **A real calculator**: nothing in this version. Please look first at: the password at power-on with a dark theme, sleep with a
  real cable, and eActivity's saves on real storage.
- **Speed**: `costtest` needs instruction counts that macOS doesn't give, so it was not run. Simultaneous (Curves) and long whole numbers can
  take a while; `AC` stops them.
- **Off, idle and starting at power-on** were not run in the emulator.
- **A popup glitch** seen earlier (a box drawn over an old one) was never reproduced in the simulator, so whether it is gone is not known.
- **Languages**: our words in CG100+ are translated; eActivity's own words, like the CAS app and documents, are in English in every language.
- **OS 02.00**: the simulator can only pretend to be it.
- **The password** asks before CG100+ opens. It does not encrypt files.
