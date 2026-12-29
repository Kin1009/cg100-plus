# How to code CG100+

> **Changed since 24 December (read first).** Branch from `casio-latest`, not `casio-combined`. The size limit is now **2,097,152 bytes** for the core, with big things in part files: copy `CGOS.g3a` with **all** its `.CG*.CGP` parts from one build. The old `mpm.bin` sizes in section 10 are history: see [19 Newer add-in menu](19%20Newer%20add-in%20menu%20for%202.20%20on%20the%20875.md). Current setup and test commands are in [31](31%20Setting%20up.md).

> **Newer, 26 December 2026:** the work goes on in `/Volumes/Code/cg100-plus`, branch `casio-latest`, on the owner's newest code. CG100+ is `CGOS.g3a` plus files, not in flash. See [13 Porting to the newest upstream](13%20Porting%20to%20the%20newest%20upstream.md). Where this page says otherwise (`.work/combo`, `casio-combined`, sizes), that page is right.

CG100+ is written in C. You can write and test nearly everything on the Mac, with no calculator.

## 1. Words you need

- **Add-in:** a program for the calculator, a `.g3a` file.
- **Build:** turn the C code into that file.
- **Simulator:** the same C code running on the Mac. Good for looks and maths. It doesn't prove speed, memory or USB.
- **Emulator:** a pretend calculator running Casio's real system. Closer, but still not proof.
- **Suite:** one file of tests.

## 2. Every time you start

Open a **new** Terminal window and run:

```bash
source /Volumes/Code/cg100-plus/.work/env.sh
```

It says where the compiler and Casio's fonts are. It also changes what `~` means in that window, so write full paths like `~/Desktop` there.

Make your own folder and branch first, as in [04 Git rules](04%20Git%20rules.md), and go into it. All commands below are run from there.

## 3. Build

The simulator:

```bash
cgos/sim/build.sh
```

The calculator file, `cgos/CGOS.g3a`:

```bash
./build.sh cgos
```

eActivity, `eactivity/EACT.g3a`:

```bash
./build.sh eactivity
```

The first calculator build in a new folder can take 15 minutes or more, and the simulator 2 to 5. Later ones are faster. It hasn't frozen: leave it. [18 Fast builds](18%20Fast%20builds.md) has the shared cache and the limits. Always do the calculator build too: the simulator misses some mistakes.

If it says **"Needs the CG100 gint fork"**, you forgot step 2.

## 4. See your change

```bash
CG100_SIM=$PWD/cgos/sim/build/sim python3.13 "~/Desktop/how to do CG100+ by Claude/scripts/screenshot.py" ~/Desktop/shot.png "Light,Dark" "" "@calc 1 PLUS 2 EXE"
```

- `"Light,Dark"` are the themes, one row each.
- Each part in quotes after that is a picture. `""` is HOME. `"DOWN OK"` presses keys on HOME. `"@fin 1"` starts in Financial and presses 1.

Key names: `UP DOWN LEFT RIGHT OK EXE BACK HOME AC ON DEL SHIFT ALPHA TOOLS SETTINGS CATALOG VARIABLE FORMAT PGUP PGDOWN PREVTAB NEXTTAB XTT FRAC SQRT POW SQUARE EXP SIN COS TAN LPAR RPAR COMMA PLUS MINUS MUL DIV DOT EXP10 0` to `9`.

There are no letter keys: a letter is `ALPHA` and the key it is printed on. On HOME, `"ALPHA 7"` types M and opens Question. HOME's letters follow the order of the cells, without gaps: Science is `ALPHA 9` (O), or `ALPHA 4` (P) with eActivity installed; on OS 02.00 everything after K is one letter earlier.

App names after `@`: `calc equation dist stat gt numineq recur conic g3d dyna sheet db python basen fin geom probsim memory sys exam econ`.

Useful settings to put in front of the simulator itself: `SIM_FULL=1` (Full Screen), `SIM_VANILLA=1` (the + off, plain Casio), `SIM_THEME=Dark`, `SIM_STORE=/some/folder` (keep files between runs).

## 5. A change, from start to finish

1. **Make it happen first.** Find the keys that show the problem, and take a picture.
2. **Find the code.** Search for words that are on the screen:

```bash
grep -rn "Delete Line" cgos/src | head
```

3. **Read the function and the comments around it.** Find another screen that already does what you want and copy its way.
4. **Make the smallest change that works.**
5. **Hide it when the + is off:** `if(os_extras) { ... }`.
6. Build the simulator, take the picture again, and compare.
7. Check Light, one dark theme, Full Screen, and with the + off.
8. Add or change a test.
9. Run the tests that touch it, then build the calculator file and look at its size.
10. Commit.

### A tiny example

A popup with two choices:

```c
static void ask(void)
{
    static popitem_t const it[] = { { "Copy Answer", NULL, 0 }, { "More", NULL, POP_CHEVRON } };
    int k = popup_list("Tools", it, 2, 0, draw);    /* draw() draws the screen behind it */
    if(k < 0) return;                               /* BACK */
    if(k == 0) copy_answer();
}
```

The numbers, the theme, Full Screen and the scrolling all come with it.

## 6. Tests

The tests are `cgos/tests/*test.py`. `cgos/tests/baseline.txt` has the expected scores, which **only ever go up**.

Run one or more by name. The `2` is how many run at once:

```bash
python3.13 /Volumes/Code/cg100-plus/.work/suites.py $PWD 2 worktest wk1test
```

The scores go to the end of `cgos/tests/out/SCORES`. A line reads: name, your score, expected score, how it ended, seconds.

```bash
tail -5 cgos/tests/out/SCORES
```

- Don't rebuild the simulator while tests run.
- With no names, it runs every set. That takes a long time.
- A set below its expected score may be this Mac's fault. Run it in `.work/own` too and compare.
- Check maths against something independent, such as SymPy or a mark scheme. Never against our own output.
- **Never change a test or `baseline.txt` just to make it pass.** If a screen changed on purpose, look at both pictures before you record the new one.

## 7. Size limit

`CGOS.g3a` must stay **under 2,097,152 bytes** (2 MiB). Bigger subjects go in `.CGP` part files. Check:

```bash
stat -f '%z bytes' cgos/CGOS.g3a
```

To save space: reuse the shared code, keep pictures packed (section 5 of [the logo guide](05%20Logos,%20icons%20and%20UI.md)), and avoid big tables. How big parts are packed is under "Size" in `docs/DEVELOPING.md`: read it before you touch `LATE`, `SHARE` or `LATE_CODE`.

## 8. Rules that stop the calculator from freezing

1. Leave the add-in only by returning from `main()`, after `cg_quit()`. Never use `gint_osmenu()`, `gint_poweroff()`, `getkey()` or `keydown()`.
2. Big arrays go on the heap with `malloc()`, and check that it worked. Free them again.
3. Never read or write files on every frame. Redraw the whole screen after a file call.
4. Don't read a 16 or 32 bit number from an odd address. Use `memcpy`.
5. Never use `*` in `printf`, as in `"%.*s"`. It prints garbage on the calculator.
6. File names are 8 letters, a dot and 3 letters.
7. The calculator is much slower than the Mac. `cgos/tests/costtest.py` measures the work a screen takes.
8. Never call a function `entry()`. The add-in then never starts.
9. Nothing that shows a screen or opens USB may run before `lock_start()`, or it gets around the password.

## 9. Style of the code

- C, 4 spaces, and `if(x)` with no space after `if`.
- Short comments that say **why**, not what.
- Use the shared parts in `popup.c`, `cards.c` and `os.h`.
- Never edit generated files. Change their source and run the tool:

| Generated | Made by |
| --- | --- |
| `cgos/src/logos_data.h` | `cgos/tools/mklogos.py` |
| `cgos/src/catalog_data.h` | `cgos/tools/mkcatalog.py` |
| `cgos/src/icon_cols.h` | `cgos/tools/iconpal.py` |
| `cgos/src/rawpack.c` | `cgos/tools/mkraw.py` |
| `cgos/src/offhook_bin.c` | `cgos/hook/build.sh` |

- Don't add `Max(` or `Min(` to the function list in `eval.c`: it breaks them for lists.

## 10. Putting it on the calculator

**Only with Kin's yes for this exact copy.** Copying an add-in is the safe way, and the only one described here. **Never flash the system** as part of coding.

1. Plug in the cable and choose **USB Flash** on the calculator. It appears on the Mac as a drive. The name is usually `NO NAME`.
2. Save the old file first:

```bash
cp "/Volumes/NO NAME/CGOS.g3a" ~/Desktop/CGOS-old.g3a
```

3. Copy the new one, from your folder. If you use eActivity, copy `eactivity/EACT.g3a` **from the same build** too:

```bash
cp cgos/CGOS.g3a "/Volumes/NO NAME/CGOS.g3a"
```

4. Check that both are the same. No output means they are:

```bash
cmp cgos/CGOS.g3a "/Volumes/NO NAME/CGOS.g3a"
```

5. Eject it, and only then unplug:

```bash
diskutil eject "/Volumes/NO NAME"
```

**Before the first copy of the new version, check the menu program on the calculator (`mpm.bin`).** It starts CG100+. With the calculator in USB Flash:

```bash
stat -f '%z bytes' "/Volumes/NO NAME/mpm.bin"
```

- **14,176 bytes** is the original one. It does not clash with the new CG100+.
- **About 18,048 bytes** is our older changed one. **Don't copy the new CG100+ next to it:** the emulator study found that turning OFF then crashes, because both use the same bit of memory.
- Any other size, or no such file: stop and ask first.

Also, the new file is over 3 MB. An older menu program can refuse a file above 2 MB, and this has not been tried on Kin's calculator. The old file you saved in step 2 is the way back.

**If an error appears:** stop. Leave the cable in. Write down the exact words. Press nothing, and don't try to fix it by flashing. The tool that repaired it on 22 December is in `~/casio-probe-backup`.

### Never do these

- Build or use anything named `builtin-875`, or a 13 MB storage image.
- Change the storage size without a full wipe first.
- Write to the boot area, the first 128 KB of the flash. Nothing can repair that.

## 11. When you are stuck

1. Read the first error, not the last.
2. Undo your last small step. Does it work again?
3. Try the same thing in `.work/own`. If it is broken there too, it isn't yours.
4. Look in `docs/reports/` for a report on that part.
5. Ask in the owner's repository, or in the Casio Unlocked Discord (the link is at the end of `AGENTS.md`).
