# v103perf: CG100+ answers keys sooner (CG100+ 2.0.0)

## In short

- **Every one of 323 measured keys is as quick as before or quicker, none is slower.** In Light, 235 of them are answered within one frame (16.7 ms), 185 before;
  keys that take over 50 ms went from 69 to 44. All of them together take half the time.
- **Dark themes gained most.** A pop-up menu came 144 ms after its key and comes after 69 now. A page of text moves in 45 ms, not 70.
- **Graphs:** drawn in 75 ms, not 166; panned in 74, not 246; Trace starts in 0.3 s, not 1.2, and changes curve in 0.12 s, not 1.1.
- **Photos** in My files move in one frame (21 ms, 178 before). Lists and tables keep up with a held key; what was behind it (Financial, Geometry, the Table) no longer is.
- **Sums are the same to the last bit.** The four operations have new machine code, compared with the old on 60 million pairs of numbers for each.
- **Two faults mended:** the loading bar could stay on a graph after Trace changed curve, and the next key was lost. And HOME's search could write a byte past a line it cuts:
  three letters (B, I, A) were enough. That one came with the search inside subjects, today.
- **Nothing here has run on a real calculator.** All times are the emulator's: 45 million instructions a second, no caches, no waiting for memory. They compare two builds; they are not what a stopwatch would show.
- **Not measured:** what is in the open pull requests 149 and 173.

## 1. Before and after

Main with everything merged by the afternoon of 26 December (before), and this branch on top of it (after). Milliseconds from the key to the last change on the screen.

| Key | Light | dark theme |
|---|---|---|
| a graph drawn (EXE) | 166 -> 75 | 225 -> 108 |
| a graph panned | 246 -> 74 | 319 -> 107 |
| Trace begins, three curves | 1,158 -> 293 | 1,199 -> 385 |
| Trace, to the next curve | 967 -> 126 | 995 -> 147 |
| Trace, one step | 126 -> 9 | 276 -> 23 |
| Graph Solve: root | 381 -> 292 | 422 -> 320 |
| a slider's step | 67 -> 39 | |
| TOOLS in Statistics | 44 -> 14 | 144 -> 69 |
| SETTINGS in Calculate | 41 -> 16 | 138 -> 65 |
| the Table, TOOLS | 55 -> 19 | 154 -> 73 |
| Financial, a card on | 92 -> 17 | 110 -> 28 |
| Geometry, a card on | 80 -> 27 | |
| Periodic Table, zoom | 524 -> 209 | 577 -> 246 |
| Periodic Table, an element closed | 17 -> 14 | 98 -> 64 |
| My files, a photo moved | 178 -> 21 | 188 -> 27 |
| My files, a text of 36 KB opened | 258 -> 197 | 306 -> 223 |
| HOME's search, the third letter | 103 -> 91 | |
| a typical key (median of 323) | 15 -> 13 | 47 -> 33 |

A part opened for the first time, and again: Solve a Question 329 / 77 -> 312 / 60 ms, Calculate's first exact answer 223 / 68 -> 200 / 46, the others as they were (Chemistry 50 / 9, GCSE 122 / 9,
Computer Science 57 / 7). CG100+ starts in the same 729 ms and HOME has as much free memory as before.

## 2. What was slow, and what was done

**Doubles (graphs, Trace, solving, statistics).** The calculator has no floating point unit; the compiler's functions for x, /, + and - were half the time of a graph. *cgos/src/softdf.S* has them for this processor:
82, 163, 77 and 77 instructions instead of 208, 340, 148 and 148. Anything out of the ordinary (zero, infinity, very small or large numbers) still goes to the old ones. Checked on the toolchain's own
simulator of the processor, bit for bit; a fault planted on purpose is found.

**Trace.** A formula at a decimal x went through the exact values' code. It is worked out in plain doubles with the same arithmetic; two graphs asked in turn no longer rewrite each other's text at every column.
508,481 results of 1,590 formulas are the same to the last bit.

**Numbers as text.** An axis, a table and a readout took a logarithm, a power and thirty long divisions for each number. The powers of ten are kept. 3,000,000 numbers give the same text.

**Pop-ups, bars, icons, cards.** They were put down pixel by pixel; now by runs of one colour and two pixels at a time.

**Pop-ups in a theme.** The screen behind one is darkened and kept. Each pair of pixels was darkened anew, each row was looked through for an older pop-up first, and the result was copied one pixel at a time.
Now a pair is reckoned once, a row's state is known from when it was shown, and rows are copied.

**Every frame of a theme.** Each edge of a smooth letter was a colour looked up by itself. Two neighbours are looked up as one now, and the plain page has a loop of its own.

**Photos, notes, the Periodic Table, Conic Graphs.** Divisions for every pixel, and pictures unpacked with two divisions a pixel, are gone.

**Searches.** Whether a character is a letter was up to six comparisons, for every character of every name; it is a table now. The constants' names were each found from the first one on; now one after the other.

**The loading bar.** With no picture drawn after the work, the full bar stayed until the next key, which was then lost. Left: before; right: now.

![A graph with the loading bar left on it, and without](../shots/v103perf/loading-bar.png)

**A pointer before its array** in the quick evaluator, new on this branch, was found by the crash tour and mended.

## 3. Where the rest of the time goes

- **Real work:** exact values (Graph Solve, Trig Solve: 0.3 to 1.2 s), a photo unpacked (1 to 2 s), a letter in a search (71 to 91 ms: every name is looked at).
- **Unpacking a part**, about 140 ms of Solve a Question's 312, and reading it from the flash, about 45. The unpacker is machine code already.
- **A theme** costs about 20 ms a frame: each row is summed to see if it changed, and mapped if it did.

## 4. Battery

Less work for a key is less time awake. No key is answered sooner by staying awake, no wait was shortened, and nothing wakes more often. v200power's test passes in all 181 checks with 14 more screens at rest in it.
While a graph is drawn the keys were read a thousand times; once a millisecond is enough.

## 5. How it was checked

- The panel after each of 361 keys on 42 screens is the same as main's, in Light and in a dark theme, but for: the bar above, main still working when it was looked at (the same once it is done), and the free memory shown in Memory.
- **costtest** (579 keys) is one of the suites now, with today's costs. **v103perftest** is new: 93 checks, among them the times of 45 screens and 22 held lists in the emulator, and pictures, letters, numbers and doubles against the plain way.
  It fails when a key gets over a tenth slower.
- Two suites that time long work were given longer work, because theirs was done too soon.
- **Crash tour** (crashhunt.py) on this branch with main as of 17:00: 14,071 runs in 19 minutes, 103,009 places in the code reached. One finding, the search's line above, mended; its keys are in v200crashtest and in the tour.
  1,081 more runs with other random keys on the mended build: nothing. An earlier tour of 7,000 runs found the pointer in the quick evaluator.
- **After the last merge** (756a38eb3: v200langtext, with main and v200contrib) these ran by name and are at their baselines: v103perftest, costtest, v200crashtest, groupstest, roundhalftest, searchtest, homesearchtest,
  v200subjsearchtest, v200langtexttest, v200uxsearchtest, v110searchtest, ux2test, opt1test, v200notefindtest, v200dimtest, v103themetest, v103theme2test, themetest, theme2test, v200pridetest, sizetest, v200powertest, v200teartest,
  v200selftestemu, v200eqfastemutest. The key times in section 1 and the crash tours are from before that merge.
- **Not run:** all suites together, or `run.sh --touched`, on this branch; the landing does that.
- **Open:** without the toolchain's compiler where v103perftest looks for it (CG_TOOLCHAIN, CG100_TOOLCHAIN or the usual folder), the test stops with a Python error at its doubles instead of a failed check. That happened in the last public run here.
  Its line in public.txt is therefore the earlier one (3 1 17), not measured again.

## 6. Size

This job makes CGOS.g3a 8.7 KB larger: machine code for doubles, loops compiled for speed, tables. The parts are as large as before.
With v200langtext and v200contrib merged it is 2,007,632 bytes; the limit is 2,097,152. sizes.txt is recorded again: 25,060 bytes more than its last entry, the other 16 KB from the jobs merged since.

## For 2.1

- Searches: 71 to 91 ms a letter. An index of the words, made when CG100+ is built, would make it one frame.
- A pop-up in a theme, 69 ms: summing rows only where something was drawn.
- Solve a Question: its pictures are unpacked each time the list opens (28 ms); its part could be unpacked in pieces.
- giac has its own copy of the old functions for doubles.
- A photo is unpacked whole before anything shows.

## For Criftal

- The search inside a subject costs a letter in HOME's search about 17 ms (86 to 103 before this branch's 12 ms back). It looks at every form's and note's words once more.

## Notes for the maintainer

- Two inbox notes came on 26 December and were followed: stop improving, merge v200langtext and run suites by name only; then commit what is left and end.
- 756a38eb3 is in v200cas. The commit after it (this report, public.txt, sizes.txt) has no code and lands later.
- No branch in another repository, and nothing in lib/ changed.
