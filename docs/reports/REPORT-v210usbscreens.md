# v210usbscreens: USB Flash and OS Update in CG100+'s own pages

For 2.1. From the choice of USB Flash or OS Update until your screen is back, every page is CG100+'s: in your theme, full screen when that is on, in your language.
No page of Casio's shows in between. **One stays Casio's on purpose:** the page that comes when a computer really starts writing the OS.

**Not run on a real calculator.** All of it was checked in the emulator with Casio's OS 02.20 and 02.00. What only a calculator can show is listed below.

Dark, Full Screen: before (top) and now. Left to right: the choice, connected, the end, OS Update.

![](../shots/v210usbscreens/before-after.png)

All pages in Light, Dark and Full Screen; then French, Spanish, Portuguese; then Italian, Dutch:

![](../shots/v210usbscreens/pages.png)
![](../shots/v210usbscreens/languages1.png)
![](../shots/v210usbscreens/languages2.png)

## What Casio draws, and what is there now

Addresses are those of OS 02.20 and 02.00.

| When | Casio's page | By | Now |
|---|---|---|---|
| USB Flash chosen | "Tips", MainMemory Update, Save file to @MainMem folder. | 0x802A2404 / 0x8023E740 | "Getting the drive ready. This takes a few seconds" |
| the next 1.7 s | a box with a bar, "Preparing USB", 12 steps | 0x802FEBD8 / 0x8029A534 | the same page of ours |
| connected | Tips and "Caution: Before unplugging..." in turn, every 6 s; after AC "On the computer, terminate the USB connection." | 0x802A2644 / 0x8023E980 | "It is a drive on the computer now. Eject it there when you are done" |
| ejected, or the cable out | "Updating Main Memory" with a bar | 0x802C65F2 / 0x802627D2, the same bar | "Updating the memory. Keep the calculator on" |
| the end | "Complete!", waits for a key | 0x801B50EC / 0x8015BB04 | CG100+'s own box, the same word |
| something went wrong | "Terminated!"; Memory, Com, Transmit, Receive, Data, USB Connect ERROR; Memory Full, Storage Memory Full | 0x80304546, 0x801B4FD6 / 0x8029FDA6, 0x8015B9EE | our box, the same words |
| the main memory could not be read back | "Data conversion failed." | 0x802C9B64 / 0x80265D44 | our box, the same words |
| OS Update chosen | "Receiving...", "AC :Cancel", the OS's version | 0x800E9674 / 0x800E7CA0 | "Waiting for the computer. Start the update there", the version, "AC: cancel" |
| AC there | "Terminated!" | as above | our box |
| **the computer writes the OS** | Casio's page | 0x802EEA7C on 02.20 | **Casio's**. Our colours stay in the 6 columns at each side and the last 8 rows |

Casio's busy dots in the status bar are off during a session.

## How it is done, and why so

Three ways were looked at:

1. **Stop the panel's transfers while Casio draws.** Small, but it would hide a box that waits for a key, and leans on hardware nobody has tried like that. No.
2. **Let Casio draw and paint over it.** Its pages would flash up each time. No.
3. **Run Casio's code from checked copies in memory, with only the addresses of its drawing calls changed.** Done. The way in did this for one function already; now it is four blocks for
   USB Flash and two for OS Update. What talks to the computer or writes the storage is not copied away from anything: it is called where it is, as ever.

The pages are drawn and packed before the session, so no code of CG100+ has to run while a computer may be writing the storage. The memory is given back after it.

## Safety

- **Every copied byte is checked first**, by a sum over each block. One byte other than expected, no memory, an unknown OS: Casio's own pages, exactly as in 2.0.
- **A computer sees no difference.** A computer on the cable is told the same in USB Flash as from Casio's HOME. In OS Update the first five questions of an updating program were asked
  from Casio's HOME, from the box and from System > Version: the same answers, byte for byte.
  - In the emulator Casio's page leaves those questions open as long as its busy dots are on (REPORT-v200casiolink said so already). The test switches the dots off on Casio's side too. That also
    makes it a better test: before, it compared three times no answer.
- **Tried in the emulator:** the cable out at 12 moments from 40 ms to 5 s, and twice in OS Update; EXE held for 6 s; AC while it gets ready (stops, as Casio's) and while it is a drive (stays one,
  as Casio's); the battery empty, low and half, with the same end as from Casio's HOME; the storage full.
- The guard for an add-in whose own file is changed during a session is as it was.
- No cu-loader change. Exam Mode was not touched.

## What only a real calculator can show

1. USB Flash with a real computer: copy a file over and back, eject, look at it in My files. The page should change to "Updating the memory", then the box.
2. The same with a file in @MainMem changed, so that the main memory really is updated.
3. Pulling the cable without ejecting.
4. OS Update up to "Waiting for the computer", then AC. After that, with a computer that really updates: that Casio's own page takes over is read from its code, not seen.
5. That the copies run from the calculator's memory as they do in the emulator, which does not model its caches.

## Also changed

- **The title "OS Update" in Portuguese** is longer than the page; it is in the narrower letters there.
- **"Échecconversion données."** in French, without the space, is Casio's own text and was left.

## Tests

- `v210usbscreenstest` (54, simulator): each look, six languages, the box at the end, + off, the table of addresses.
- `v210usbscreensemutest` (77, emulator, both OSs): every picture on the panel is one of ours to the pixel, none of Casio's drawing functions is called, and all of "Safety".
- `v200usbtest` (163): holds CG100+ on Casio's pages, by one byte in a gap of Casio's code that nothing runs, so the way out stays tested.
- `v200screenemu` (37): the comparison above asks for real answers now.

### A lost key, found on the way and mended

`v200catbacktest`, "slow the first letter, then BACK", fell below its baseline on this branch: with a storage 20 times slower than the emulator's, BACK tapped while
HOME's search first reads the storage was lost at 6 moments; 3 are allowed. It hung on where CGOS.g3a lies in the storage, not on the USB pages: `main` with 6,200 idle bytes more did it too.

Why: opening a folder took 84 ms and closing it 73, in one call of the OS. A tap is shorter than the two together, and no key is seen inside a call. Now the listing is in steps
(`lib/files.c`, `find_step`): when the keys are not as they were at its start, it leaves the OS, the keys are looked at as after every call, and it goes on from there. None is lost at the 24
moments tried now, and the check passes with 600, 2,500, 5,000 and 6,200 idle bytes added as well. A single step that is longer than the tap would still hide it.

A call of its own for every step came first, and was wrong: a call costs about 3 ms, and Database and My files opened in 42 ms, not 31 (`v103perftest`). With no key touched it is one call, as before.
The look at the keys inside the call only decides whether to leave it, so it can't make a press that wasn't there. It reads the key scanner while Casio's OS has it; that too is only tried in the emulator.

`v200selftestemu`, which was one below as well, was `main`'s own and is mended there (`mend4`).

## Size

The core is 3,212 bytes bigger: 2,045,684 with `main` of 27 Dec, 51,468 left. During a session about 35 KB of memory for USB Flash, less for OS Update.

## For the SDK

`lib/usbflash.c`, `lib/usbflash.h`, the new `lib/usbpages.S` and the change in `lib/files.c` belong there too. An add-in that has no `cg_usb_page()` keeps Casio's pages.

## Inbox, other repositories, For Criftal

Nothing in any of them.
