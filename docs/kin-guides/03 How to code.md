# How to code CG100+

> Branch from `casio-latest` ([31 Setting up](31%20Setting%20up.md)). Where this page says `.work/own`, use a checkout of the code without your change.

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

The tests are `cgos/tests/*test.py`. `public.txt` has what a run without Casio's files reaches, `baseline.txt` what a full run reaches. Both **only ever go up**.

On the Mac, run sets by name:

```bash
source /Volumes/Code/cg100-plus/.work/env.sh
cd /Volumes/Code/cg100-plus/cgos/tests
python3 public.py run worktest wk1test --in-place --out /Volumes/Code/cg100-plus/.work/result.json
```

- Build the simulator first, and don't rebuild it while tests run.
- On Linux and for the full run, see [31 Setting up](31%20Setting%20up.md).
- A set below its expected score may be the Mac's fault. Run the same set on the code without your change and compare.
- Check maths against something independent, such as SymPy or a mark scheme. Never against our own output.
- **Never change a test or `baseline.txt` just to make it pass.** If a screen changed on purpose, look at both pictures before you record the new one.

## 7. Size limit

The core, `CGOS.g3a`, may be **2,097,152 bytes** at most, and the build stops above it. On 29 December it was about 1.27 MB, so there is room. A new big feature still goes in a part of its own (`docs/ARCHITECTURE.md`). Check:

```bash
stat -f '%z bytes' cgos/CGOS.g3a
```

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

1. Plug in the cable and choose **USB Flash** on the calculator. It appears on the Mac as a drive, usually `NO NAME`.
2. Copy the old `CGOS.g3a` and its hidden `.CG*.CGP` files to a folder on the Mac first.
3. Copy the new `CGOS.g3a` and **all** its parts from the same build. If you use eActivity, copy `eactivity/EACT.g3a` and `.CGEACT.CGP` from that build too:

```bash
cp cgos/CGOS.g3a cgos/.CG*.CGP "/Volumes/NO NAME/"
```

4. Compare each file with `cmp`. No output means they are the same.
5. Eject it, and only then unplug:

```bash
diskutil eject "/Volumes/NO NAME"
```

The current CG100+ wants a newer add-in menu (`mpm.bin`) than the one the working 875 has. **Use the installer for that**, and read [19 Newer add-in menu](19%20Newer%20add-in%20menu%20for%202.20%20on%20the%20875.md) and [34](34%20Installer%20and%20calculator.md) first.

**If an error appears:** stop. Leave the cable in. Write down the exact words. Press nothing, and don't try to fix it by flashing. The tool that repaired it on 22 December is in `~/casio-probe-backup`.

### Never do these

- Build or use anything named `builtin-875`, or a 13 MB storage image.
- Change the storage size without a full wipe first.
- Write to the boot area, the first 128 KB of the flash. Nothing can repair that.

## 11. When you are stuck

1. Read the first error, not the last.
2. Undo your last small step. Does it work again?
3. Try the same thing without your change. If it is broken there too, it isn't yours.
4. Look in `docs/reports/` for a report on that part.
5. Ask in the owner's repository, or in the Casio Unlocked Discord (the link is at the end of `AGENTS.md`).
