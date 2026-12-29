# REPORT v210perf: speed, memory and battery before 2.1

2.1 is as quick as 2.0.2 again, and on most screens quicker, in Light and in the dark themes. Answers and pictures are the same. **Everything here was timed in the emulator, nothing on a real calculator**; five things to
time with a stopwatch are in the list for the calculator. The emulator has no caches, so its milliseconds compare builds; they are not the calculator's own.

The inbox note of 28 December (the see-through top bar) was acted on: main with it is merged, it is measured below, and it costs less.

## In short

| milliseconds, all keys added up | 2.0.2 | main | after |
|---|---|---|---|
| Light, 361 keys of 2.0.2's screens | 10,913 | 11,065 | **9,790** |
| Femboy Dark | 19,352 | 20,102 | **18,159** |
| OLED | 18,741 | 19,434 | **17,493** |
| Light, 155 keys of 2.1's screens | – | 8,909 | **7,724** |
| Femboy Dark | – | 17,096 | **11,570** |
| OLED | – | 16,892 | **11,375** |

Every key by itself: [REPORT-v210perf-keys.md](REPORT-v210perf-keys.md). From the key to the last change of the screen, a blinking cursor not counted.

**Still slower than 2.0.2**, all small:

- Trig Solve, back to the first tab: 2 ms in Light, 4 in dark themes. System > CG100+, OK on a setting: 1.5 ms in dark themes.
- HOME's search, the second letter: 10 to 14 ms more work after the list is there. It looks through more notes than 2.0.2 had.
- About 4 ms more work on a few keys, after the picture is there: the battery is read once in 15 s, and that falls on another key than before.

## 1. Speed

### What was slow, and what changed

| what | was | is | how |
|---|---|---|---|
| Opening any part | 1 | ⅔ to ¾ | unpacked in half the instructions: each token has its own place in a table |
| BACK from notes to the search (OLED) | 600–690 ms | 200–280 | the notes' indexes stay until their memory is wanted |
| A sum in the CAS app | 370 ms | 194 | the OS is asked once where giac's file lies, not six times |
| A script with `import numpy` | 487 ms | 218 | the folder is listed once, not seven times |
| Memory > Storage | 128 ms (2.0.2: 88) | 51 | the folder is read once, not four times |
| Dark themes, opening Casio's apps | 60 ms more each | as in 2.0.2 | one was closed at every opening for memory nobody needed |
| Dark themes, a request when memory is short | 20 ms | 0 | every pixel was looked at to count what could be given back |
| Graph Solve, a root / an intersection | 305 / 287 ms | 162 / 74 | a formula's text is made once, not for every one of 400 to 1,000 values. Turning points and ∫dx have it too |
| ... a root of sin(cos(sin(...))) | 1.4 s | 0.48 | the same |
| HOME's search with all notes | slower than 2.0.2 | the list comes as quickly | words are compared by the letters they share |
| Every key | – | 1 to 2 % less | copies and compares go by words of memory (`mem.S`); a dark theme's frame is 1 ms shorter |

### Opening each part, Light

First time / again, in ms:

| | 2.0.2 | main | after |
|---|---|---|---|
| A-level question | 216 / 11 | 227 / 11 | 166 / 11 |
| x²=9 in Calculate | 201 / 47 | 214 / 47 | 168 / 47 |
| Further Maths | 412 / 11 | 416 / 11 | 317 / 11 |
| Biology | 40 / 10 | 56 / 11 | 31 / 10 |
| Chemistry | 51 / 11 | 69 / 11 | 42 / 11 |
| Physics | 59 / 10 | 76 / 11 | 47 / 11 |
| Computer Science | 59 / 8 | 59 / 9 | 45 / 8 |
| Discrete | 100 / 54 | 102 / 11 | 78 / 11 |
| GCSE | 123 / 121 | 140 / 11 | 91 / 10 |
| Slope Field | – | 237 / 60 | 186 / 57 |
| Practise | – | 243 / 10 | 178 / 10 |
| Show Me | – | 32 / 16 | 29 / 16 |
| Units | 13 / 17 | 13 / 17 | 13 / 17 |
| CAS | – | 57 / 7 | 43 / 7 |
| Documents | – | 201 / 13 | 174 / 13 |
| Notes, a list | – | 30 / 11 | 26 / 10 |
| Notes, a page | – | 419 / 15 | 320 / 14 |
| Python, the Editor | 40 / 14 | 42 / 14 | 41 / 14 |
| Python, a script | 217 / 63 | 487 / 11 | 218 / 11 |
| Graph | 11 / 12 | 13 / 12 | 12 / 12 |
| Geometry | 104 / 30 | 103 / 32 | 50 / 30 |
| HOME's search | 95 / 38 | 48 / 38 | 47 / 38 |

From the start of CG100+ to HOME: 735, 704, 703 ms. Turning off takes 792 ms (main: 790): that is the animation.

### The slowest twenty that are left, Light

| | 2.0.2 | main | after |
|---|---|---|---|
| Off | – | 790 | 792, the animation |
| My files, next picture | 740 | 741 | 682 |
| Notes, first page with a moving drawing | – | 420 | 320 |
| Further Maths, first form | – | 416 | 317 |
| Graph, Trace on | 293 | 311 | 255 |
| numpy, a script | – | 487 | 218 |
| Question list, open | 315 | 277 | 212 |
| Notes, first page of twelve formulas | – | 276 | 212 |
| Periodic Table, PLUS | 209 | 209 | 207 |
| My files, picture larger | 232 | 233 | 206 |
| My files, a text | 202 | 207 | 202 |
| CAS, a sum | – | 370 | 194 |
| Physics, BACK to the search | – | 96* | 191 |
| Question solver, next tab | 231 | 250 | 190 |
| My files, text larger | 187 | 194 | 189 |
| Trig Solve, TOOLS | 229 | 229 | 181 |
| Slope Field, open | – | 241 | 181 |
| Practise, open | – | 243 | 178 |
| Documents, open one | – | 201 | 175 |
| Slope Field, EXE | – | 225 | 175 |

\* main shows an empty search after 96 ms and the list half a second later. Now all of it is there after 191.

### The see-through top bar

Milliseconds a step with a key held: Solid / Light Tint / Dark Tint / Hide on Scroll.

| OLED | main | after |
|---|---|---|
| Graph | 63 / 84 / 84 / 75 | the same |
| A text | 49 / 61 / 61 / 56 | 49 / 58 / 58 / 56 |
| Formulae | 47 / 64 / 64 / 57 | 46 / 63 / 63 / 58 |
| Notes | 44 in all four | 44 |
| Calculate | 46 / 49 / 49 / 48 | the same |
| HOME | 44 | 43 |

In Midnight with a tint: a graph 84 to 77, a text 61 to 57, Formulae 64 to 62. In Light a graph 59 to 54, everything else 44. **Solid costs nothing.** What is left on a graph is the second pass under the bar; without it pixels would change.

### Checked

- Pixels: 41,000 random walks through the apps in all themes, with every top bar, on main and this branch: over 1.2 million frames, none different (3,000 of the walks on the final code). About a tenth of the walks start in the two apps that draw nothing in the simulator.
  1,500 searches: the same rows. 14,000 walks through Graph Solve on random formulas: the same screen at the end of each.
- 540 pictures of the emulated calculator's panel: the same as main's.
- costtest: 579 keys take 3 % less work than in 2.0.2. Its baseline is lowered where it went down.

## 2. Memory

- **Nothing is refused, on any screen of 2.0.2 or 2.1**, with every part and all notes installed, in Light and OLED.
- The least there is (free, or in parts that close when it is wanted): **Slope Field, 822 KB in Light and 485 KB in OLED.** Then the question solver (951 / 756), Trig Solve (1,123 / 803), a notes page with a moving drawing (1,202 / 857),
  Further Maths (1,234 / 1,082). All others have over 1.5 MB.
- **No leak**: 22 screens opened 10 times each and a mixed session of 189 openings left the memory as it was.
- **Python did not get its megabyte** after most of 2.1 had been opened once: 736 KB, with 2 MB free but in pieces. Small blocks and parts' variables lay in between. Now what stays lies together, and moves
  when it is in the way (ARCHITECTURE.md, "What lies where"). Checked: the full megabyte in each of three rounds through all screens, in Light, Femboy Dark and OLED.

## 3. Battery

There was nothing to mend. What wakes the processor when nothing moves:

| | wakes a second | work a second |
|---|---|---|
| any screen of 2.1, after the display has dimmed | 1 | 0.12 ms |
| the same before that | 1 | 0.3 to 0.6 ms |
| a text cursor that blinks | 2 | 0.8 to 1.1 ms |
| HOME (it also looks for the cable) | 1 | 0.24 ms dimmed, 0.7 before |
| off | 2 | 0.25 ms, as before |

The battery is read every 15 s, every 60 s when dimmed. No pixel is sent in that time.

## 4. Size

The core is 1,217,644 bytes, 5.5 KB more than main: the unpacker's table and the memory's order. It stays far under 2 MiB. The parts are the same to within 150 bytes, the notes' part is 0.5 KB larger.

## Tests

- **v210perftest** (new, 147 checks, 90 s): times, memory, leaks, wakes and calls into the OS for 2.1's screens. **v210memtest** (new): `mem.S` against the C library's.
- Emulator suites sometimes tested the welcome tour instead of their screen: a file put in too early was not written. They wait a second now.
- v103perftest took a graph drawn once instead of rough first and fine later for slower. It counts the finished picture now.
- The crash tour on the memory-checked simulator (every app, random keys, damaged save files, maths commands): 32,770 runs without a finding, then 13,631 with other keys and one: **Spreadsheet, CellMin( of two numbers instead of a range**, one of them huge, counted past what an
  integer holds. It was there before. It says Syntax ERROR now (v200crashtest has it). After that 12,447 more with the same keys to start from, on the final code: 0 findings.
- **The first full run of the suites found three faults of this branch**, all mended: Graph Solve had become so quick at the start that the loading bar thought it was nearly over and never came; the count of memory blocks fell by one at each visit to 3D Graph (nothing was lost); and
  HwBig's test pictures show the 16 bytes of the new counters, so they are recorded again.

## Left as it is

- Every call into CASIO's OS costs 3 ms in gint's USB driver. So the calls became fewer; the driver is not touched.
- The loading bar of Graph Solve now counts the places it still has to look at closely. Its steps are a little different from main's, its look is not.
- gint's allocator, and strlen and strcmp in assembler: under 1 % for a real risk.
- Dark themes: about 200 KB more stays in open parts than with the stricter rule tried on the way. That rule made six keys 20 to 45 ms slower.

## For whoever lands this

- `lib/cable.c`, `lib/cable.h` and `lib/files.c` have four new lines (counters for calls into the OS). **The SDK's copy is not changed.**
- No branch in another repository. Nothing for Criftal.

## Pictures

Nothing should look different. The owner's name on the power-off picture is painted over.

![HOME after the start, Light and OLED](../shots/v210perf/start-home.png)

![Power-off, Light and OLED](../shots/v210perf/power-off.png)
