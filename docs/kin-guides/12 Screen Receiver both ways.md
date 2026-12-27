# 12 Screen Receiver, both ways

Written 26 December 2026, updated the same evening: **it is built now**, on the local branch `screen-receiver` (folder `/Volumes/Code/cg100-plus/.work/screen`). Not pushed.
The first run on the real calculator is below. "Measured" means run on this Mac. "Read" means seen in the code. "Estimate" means worked out, not tested.

## What it does now

| Link menu | On the computer | How it stays smooth |
|---|---|---|
| **Screen Receiver** > 1 Official software | CASIO's Screen Receiver | only changed rectangles; 8 colours while a lot moves, all colours once it is still |
| **Screen Receiver** > 2 Our software (faster) | `python3 tools/screenview_pc.py` | our own protocol: only what changed, scrolling is moved instead of sent, always all colours, the whole 396 x 224 |
| **Screen Receiver** > 3 Receive PC screen | `python3 tools/screenrecv_pc.py` | only what changed, scrolling is moved, video goes as 4 x 4 blocks of four colours and is put right once it is still |

Both of our own ways keep at most two pictures on the cable and always send the newest one next. They can skip pictures, but not fall behind.

## First run on the real calculator, 27 December 2026

- The cable is fast: 7 to 10 MB a second. The calculator can show 40 to 140 pictures a second, depending on what moves.
- Receive PC screen worked, but at about 6 a second with the Mac's real screen. It is not known yet if the Mac was slow or little moved.
- Our software stayed on "waiting". Likely cause: the calculator dropped a USB request that came right after another. Fixed and tested in a model of the USB chip only, **not yet on the calculator**.

## Second run (done, 27 December, evening)

On the 875 with OS 2.20 and CG100+ 089b921b. **Both directions connect now: the USB fix works on the real calculator.** The Mac was very busy with builds at the time.

- Mac to calculator: 7.9 pictures a second. The limit was the Mac's screenshots, up to 181 ms each, not the cable or the calculator. Without the calculator the Mac managed 14.6 a second.
- Calculator to Mac: 1 to 7 a second while something changed, 0 for long stretches. It only sends when the calculator's screen changes, so 0 is right for a screen that stands still. Not known: how smooth it is while something moves all the time.

New since then: the Mac program lets macOS send the pictures itself (`screengrab_mac`), instead of taking screenshots. **Tested with made-up pictures only, not yet with a real screen**, so its speed is not known. If it can't start, the old way goes on.

## Third run (next)

Nothing has to be copied to the calculator. **CASIO's Mac driver must stay OFF** (System Settings > General > Login Items & Extensions > Driver Extensions > fxASPIDriver2), or both programs get "Access denied". CASIO's own programs need it on. Best when no builds are running on the Mac.

1. Without the calculator, with a video playing. It measures three ways, 5 seconds each:

```bash
cd "~/Desktop/how to do CG100+ by Claude/screen receiver/speed test" && python3 screenrecv_pc.py --capture
```

2. Plug in, then CG100+ > **Link** > **3** > **3** (Receive PC screen), with the video still playing. BACK on the calculator ends it:

```bash
cd "~/Desktop/how to do CG100+ by Claude/screen receiver/speed test" && python3 screenrecv_pc.py
```

3. **Link** > **3** > **2** (Our software). Then open a long list and hold the down key for ten seconds. CTRL + C ends it:

```bash
cd "~/Desktop/how to do CG100+ by Claude/screen receiver/speed test" && python3 screenview_pc.py --count
```

In Link's own list, **2 is Casio's OS Update**: if it opens, AC leaves it.

## The first speed test (done, 27 December; kept for reference)

This tells how fast the calculator's USB really is. It takes about ten minutes. The folder `screen receiver/speed test` has everything. Its `SPEED.G3A` is the owner's version plus Screen Receiver, **without Kin's other changes**. It is one file copied to storage beside what is there: nothing is replaced and nothing is flashed.

**Why not `CGOS.g3a`:** with the old CG100+ in flash (Kin's calculator since 24 December), a file of that name in storage is hidden and the old one opens (seen in the emulator, 27 December). `SPEED.G3A` is listed beside it.

Tried in the emulator only, with the old CG100+ in flash: it opens, Receive PC screen and Our software open and close, OFF and ON work, and after deleting it TOOLS opens the old CG100+ as before. Not yet on a real calculator or a real cable.

1. On the Mac, once (libusb, numpy and pillow are already there):

```bash
python3 -m pip install pyusb mss
```

2. Plug in the calculator, choose **USB Flash**, and look at the disk's name in Finder. If it isn't `NO NAME`, change that in the commands.

```bash
cp -X "~/Desktop/how to do CG100+ by Claude/screen receiver/speed test/SPEED.G3A" "/Volumes/NO NAME/SPEED.G3A"
```

No output from this one means the copy is good:

```bash
cmp "~/Desktop/how to do CG100+ by Claude/screen receiver/speed test/SPEED.G3A" "/Volumes/NO NAME/SPEED.G3A"
```

```bash
diskutil eject "/Volumes/NO NAME"
```

3. **Hold BACK and press TOOLS.** The ADD-INS list shows two CG100+. Press VARS: the right one says `SPEED.G3A (1902 kB)`. If not, BACK, RIGHT, VARS. Then BACK, EXE. BACK skips the welcome.
4. HOME, LEFT goes to **Link**, EXE. Plug in. Press **3** (Screen Receiver), then **3** (Receive PC screen). In Link's own list, **2 is Casio's OS Update**: if it opens, AC leaves it.

```bash
cd "~/Desktop/how to do CG100+ by Claude/screen receiver/speed test" && python3 screenrecv_pc.py --speed
```

It prints a table and saves it as `screenrecv_speed.txt` in that folder. Give Claude that file.

5. The computer's screen on the calculator (BACK ends it). macOS asks once to allow screen recording:

```bash
cd "~/Desktop/how to do CG100+ by Claude/screen receiver/speed test" && python3 screenrecv_pc.py
```

6. The calculator's screen on the computer: in Link, **3**, then **2 Our software (faster)**:

```bash
cd "~/Desktop/how to do CG100+ by Claude/screen receiver/speed test" && python3 screenview_pc.py --count
```

7. Take the test file off: USB Flash again, then:

```bash
rm "/Volumes/NO NAME/SPEED.G3A"
```

```bash
diskutil eject "/Volumes/NO NAME"
```

If the calculator freezes, press RESTART on the back, then do step 7.

## Where the code is

| Part | Where |
|---|---|
| Calculator to PC, CASIO's program | `lib/scrproto.c`, `lib/scrusb.c`, `lib/cable.c` |
| Calculator to PC, our program | `lib/scrfast.c` (`scrfast.h` lists the messages), `tools/screenview_pc.py` |
| PC to calculator | `cgos/src/recvproto.c` (`recvproto.h` lists the messages), `cgos/src/screenrecv.c`, `tools/screenrecv_pc.py` |
| The menu and the choice | `cgos/src/usblink.c` |
| Tests | in `cgos/tests`: `v200screentest.py`, `v210viewtest.py`, `v210recvtest.py`, `v110linktest.py` |
| How it works, for the repository | `docs/ARCHITECTURE.md`; what was measured: `docs/reports/REPORT-screenreceiver-smooth.md` |

`screen receiver/screenrecv.c` in this folder is the lost first version, kept only as a record.

**The rest of this page is the research from before it was built.** Where it says "today", it means the old version.

## Calculator to PC (CASIO's Screen Receiver)

### What limits it
1. **CASIO's app waits a little over 5 ms after each read, and a read is at most 4096 bytes.** A full picture is 165,888 bytes. We can't change this.
2. **Our side is slower still** (read): at least 150 ms between pictures, 400 ms while the screen keeps changing, 500 ms when a program draws without waiting for a key. So about 2 to 6 a second.
3. Our side always sends the whole picture, even when one row changed.

### Measured with CASIO's own receive code
Mac app 3.03, its real reading and decoding code, a made-up calculator instead of the cable. The USB itself takes no time here, so these are the **best possible** rates. The window was not opened; the app's picture in memory was compared pixel by pixel, 0 wrong.

| What is sent | Time each | A second |
|---|---|---|
| Whole picture, full colour (`TYPZ2`, `1RC2`) | 258 ms | 3.9 |
| Whole picture, 8 colours (`TYPZ2`, `1RC3`) | 79 ms | 12.7 |
| Part, 384x108, full colour (`TYPB1`) | 138 ms | 7.2 |
| Part, 384x24, full colour | 42 ms | 24 |
| Part, up to about 4 KB: a cursor, a 60x34 box, 200x40 in 8 colours | 18 ms | 55 |

- Rule: about 6 ms x (2 + the number of 4096-byte blocks). An extra rectangle costs about the same as 8 KB, so join rectangles that are near each other.
- With 0.25 ms added to each USB command the rates were the same.
- `1RC3` is 4 bits a pixel, first pixel in the high half: 8 red, 4 green, 2 blue. A partial picture uses the colour format of the last whole one. Going back to full colour needs a whole full-colour picture (258 ms).
- A whole picture at half size (192x108) is also taken, 12.8 a second, but the app's picture becomes 192x108. What its window does then was not looked at.
- The Windows app is 3.02 on CASIO's site. It was not tested.

### Best way to build it
1. Send one whole picture, then only the changed rectangles (`TYPB1`), joined when that is cheaper.
2. Take out the 150/400/500 ms waits. Send as soon as the last piece is gone.
3. Keep a copy of what the PC has, so the next piece is found and prepared while one goes out.
4. When most of the screen moves, either stay in full colour (about 4 a second) or switch to 8 colours (about 12) and send full colour once it stops. This is Kin's choice.
5. Keep it off the key path: today it only works while waiting for a key.

Expected: typing, cursors and menus look smooth. Full-screen motion in full colour can't, with CASIO's app.

## PC to calculator (our own program)

### What limits it
Both ends are ours, so nothing is fixed except the cable and the calculator.
1. The PC program is set to 10 a second (`--fps 10`).
2. It captures, shrinks, converts and sends one after the other. Shrinking 1920x1080 with LANCZOS took 29 ms, with BOX 6 ms; converting 0.7 ms (measured). The capture was not measured.
3. Every frame is whole, 177,408 bytes, even when nothing changed. 30 a second needs 5.3 MB/s.
4. gint's USB read ignores its DMA option (`src/usb/pipes.c`, "TODO: Smart reads + DMA"). The processor copies each 2 KB block and the PC is held off meanwhile (read).
5. The calculator receives, then shows, never both at once. gint's notes give about 11 ms for a screen on the fx-CG50; not measured on the CG100.
6. It receives straight into the picture being shown, so a lost cable leaves half a frame.
7. Nothing tells the PC that a frame was shown, so late frames pile up and the picture lags.

**The real USB speed of the calculator is not known.** I found no measured figure. It decides whether video can be smooth.

### Size of a frame (measured, made-up desktop frames at 396x224)
| Content | Changed 16x16 tiles | Run lengths of the difference |
|---|---|---|
| Cursor or typing | under 1 KB | 2 KB |
| Scrolling text | 100 KB | 22 KB |
| Video | 175 KB | 163 KB |
| Whole frame today | 173 KB | |

### Best way to build it
1. PC: one thread captures and shrinks (BOX), one sends. Always take the newest frame, drop old ones.
2. Send only what changed, each part as plain pixels or run lengths, whichever is smaller. Runs are cheap to unpack.
3. Calculator: say "ready" after each frame. The PC keeps at most two on the way.
4. Two buffers: receive one while the other goes to the screen by DMA, in step with its refresh (`lib/panel.c`).
5. Then DMA reading in gint, if the measurement shows that copying is the limit.
6. For video, if the cable is too slow: half size, doubled on the calculator (44 KB a frame).

## Run the tests again
`screen receiver/casio-app-test.m` is loaded into a **copy** of CASIO's app, with its USB calls replaced, never the installed one. `screen receiver/frame-sizes.py` gives the sizes. Never put CASIO's app or parts of it online.
