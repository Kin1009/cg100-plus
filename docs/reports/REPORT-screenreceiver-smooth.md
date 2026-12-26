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

## PC to calculator: Link > Screen Receiver > 3 Receive PC screen

New: `cgos/src/recvproto.c`, `cgos/src/screenrecv.c`, `tools/screenrecv_pc.py`. Only changed pixels are sent, at most two pictures are on their way, and the
newest always goes next, so it can drop pictures but not fall behind. How fast it really is depends on the calculator's USB, which is not known:
`tools/screenrecv_pc.py --speed` measures it.

Later, for things that move: what scrolled is moved on the calculator, and a lot that changes goes as blocks of 4 x 4 pixels with four colours, put right once it
is still. Average size of a picture while it moves, made-up desktop pictures: text scrolling 6.6 KB (whole: 173 KB), text scrolling in a shrunk
screen 37 KB, full-screen video 58 KB, a window dragged 35 KB.

## Calculator to PC with our own program

Screen Receiver now asks: 1 Official software, 2 Our software (faster). The second is `lib/scrfast.c` and `tools/screenview_pc.py`, a window with the calculator's screen
in all its colours and all 396 x 224. The calculator sends as soon as something was drawn. Bytes for the simulator's screens (whole: 177,408):

| on the screen | bytes |
|---|---|
| a digit typed | 530 to 640 |
| the Home menu, one step | 2,600 to 3,100 |
| the Catalog, one step down | 3,700 to 13,000 |
| another app opened | 6,800 to 9,800 |
| the first picture | 8,200 to 60,000 |

Pictures a second are not known: that takes a calculator.

### Where the ideas come from

Looked at before writing it: DisplayLink's USB displays (Linux `udl_transfer.c`: runs and copies), GUD (changed rectangles, LZ4, RGB565), VNC's Tight and TurboVNC
(CopyRect for scrolling, lossy while it moves and exact when still), Microsoft Video 1 (4 x 4 blocks of few colours), QOI565, Cinepak. LZ4 and
zlib were left out: on the same pictures the blocks are half the size of zlib's, and a table look-up a pixel is what the calculator can do quickly.

## Checked

On a Mac, not on a calculator:

- v210viewtest 108 of 108 (new: our program and `lib/scrfast.c` on one wire, 40 random orders of cable, keys and answers), v200screentest 102 of 102 (with the choice),
  v110linktest 57 of 57, v210recvtest 235 of 235.
- Before the choice was added: crithomefixtest 231, v200uxtasktest 100, v200kinfixtest 132 of 132 (its other 8 need files this Mac doesn't have, so its baseline is left at 140).
- CASIO's Mac app 3.03, its own code for reading and drawing with a made-up cable: 0 wrong pixels. The rates in the first table are from that, so a real cable and the
  calculator's own work come on top.
- The calculator build: 1,947,272 bytes, under the limit.

Not run: a real calculator, either way; CASIO's Windows app; the USB of `tools/screenrecv_pc.py` and `tools/screenview_pc.py`, the first's screen capture; v200usbtest,
v200realtest and v200screenemu (they need files that are not here; v200screenemu's model of the computer, `usbemu.py`, doesn't know `TYPB1` and `1RC3` yet, so expect it to fail).

`lib/scrfast.c`, `lib/scrfast.h`, `lib/scrusb.c`, `lib/scrusb.h`, `lib/usbflash.c`, `lib/usbflash.h`, `lib/cable.c`, `lib/cable.h`, `lib/remote.c`, `lib/scrproto.c` and `lib/scrproto.h` changed: cg100-sdk needs the same.

## Link's list

Four rows alike: USB Flash, OS Update, Screen Receiver, When plugged in, each with its number, what it is for and a picture. The computer's screen on the calculator is
no row of its own any more: it is the third answer of Screen Receiver's question. HOME's box, for a cable that goes in, asks only for the first two.
