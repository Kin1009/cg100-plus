# Screen Receiver, smoother, and the other way round

Branch `screen-receiver`. Nothing here has run on a calculator, and no real USB cable has been used.

## Calculator to PC (CASIO's Screen Receiver)

CASIO's program was the limit: about 6 ms for each 4096 bytes and 12 ms for each packet. Every change used to send the whole picture, 165,888 bytes.
Now only the first picture is whole; then only rectangles go out, and big changes that go on use CASIO's 8 colours until the screen is still.

Measured behind the receive and decode code of CASIO's Mac program 3.03, with a made-up cable that takes 0.5 ms a command. No picture had a wrong pixel.
Not in the numbers: the real cable, the calculator's own work, drawing the window. CASIO's Windows program was not tried.

| on the screen | pictures a second |
|---|---|
| typing | 48 |
| the top fifth moves | 23 |
| a 160 x 90 animation | 13.7 |
| a list scrolls | 12.7 |
| a new screen all the time | 5.0 |
| before: any change, whole and in all colours | 3.9 at most |

## PC to calculator: Link > Screen Receiver (Receive)

New: `cgos/src/recvproto.c`, `cgos/src/screenrecv.c`, `tools/screenrecv_pc.py`. Only changed pixels are sent, at most two pictures are on their way, and the
newest always goes next, so it can drop pictures but not fall behind. How fast it really is depends on the calculator's USB, which is not known:
`tools/screenrecv_pc.py --speed` measures it.

## Checked

On a Mac, not on a calculator:

- Simulator suites: v200screentest 92 of 92, v210recvtest 148 of 148 (new), v110linktest 54, crithomefixtest 231, v200uxtasktest 100, all passed.
  v200kinfixtest 132 of 132: its other 8 need files this Mac doesn't have, so its baseline is left at 140.
- CASIO's Mac app 3.03, its own code for reading and drawing with a made-up cable: 0 wrong pixels. The rates above are from that, so a real cable and the
  calculator's own work come on top.
- The calculator build: 1,942,584 bytes, under the limit.

Not run: a real calculator, either way; CASIO's Windows app; `tools/screenrecv_pc.py`'s screen capture and USB; v200usbtest, v200realtest and v200screenemu
(they need files that are not here; v200screenemu's model of the computer, `usbemu.py`, doesn't know `TYPB1` and `1RC3` yet, so expect it to fail).

`lib/cable.c`, `lib/cable.h`, `lib/remote.c`, `lib/scrproto.c` and `lib/scrproto.h` changed: cg100-sdk needs the same.
