# 23 Apps on the 875, and testing them in the cloud

Written 29 December 2026. Emulator only: nothing here was run on a calculator.

## Which app runs where

| App | 875 on 2.00 | 875 on 2.20 | 2.20 with the newer screen chip (as in the 876) |
|---|---|---|---|
| DOOM, Bad Apple, NESizm, Abyss, Pips, eActivity | yes | yes | yes |
| Duet, Maverick Bird, Momento, ProtoMine, Dumb Clicker | yes | yes | yes |
| Prizoop, as it came | crashes (TLB ERROR) | yes | yes |
| Prizoop, fixed | yes | yes | yes |

"Yes" means it starts, reacts to keys and goes back to the menu, seen in the emulator with CASIO's own OS. Saves, USB, speed
and real games were not checked. The last column is the 875's 2.20 image with the newer chip switched on, not a real 876.

## Why nothing has to be translated

- 2.20 is the same OS on the 875 and 876. Only the 6 bytes of the model ID at 0xB5FE80 differ. The screen chip can differ too.
- 2.00 and 2.20 have the OS's functions at different addresses. An app has to pick the right ones when it starts.
- Apps built with gint-cu do that by themselves, and look at the screen chip too.
- NESizm and Prizoop have a table with columns for 2.00, 2.10 and 2.20. NESizm picks the right column. Prizoop always picked 2.20.

So the app is fixed, not mpm.bin. An mpm.bin that translates apps would have to recognise addresses inside someone else's
program, and the source of the newest mpm.bin isn't public.

## The Prizoop fix

`tools/fix-prizoop.py` in casio-unlocked (PR 6). 14 bytes of code, plus the add-in's checksum.

- One file: `python3 -I tools/fix-prizoop.py IN.g3a OUT.g3a`
- A payload folder that is already packed: `python3 -I tools/fix-prizoop.py payload` (needs `zstd`), then build the installer again.

FL74 has another change for Prizoop, against freezes in many games, tried by them on a real 875 with 2.20. It can't go on top of
ours as it is: both scripts want the untouched file.

## A new app from someone else: what to check

1. Does it start on 2.00 and on 2.20? "TLB ERROR" right at the start is nearly always a wrong OS address.
2. Does it react to keys, and does it go back to the menu?

## Testing apps in the emulator, without the Mac

Files: `/mnt/project-files/apps-875/`. The emulator is https://github.com/hexbinoct/casio-cg50 (MIT), Go, folder `emu_go`.

1. Clone it at 20778bf9, `git apply casio-cg50-cg100.patch`, then `go build -o cg100 ./cmd/cg100` in `emu_go`.
2. Make a private flash image: the OS image with the menu hook, with the first 0x20000 bytes and the model ID from the calculator's
   own dump. An 876 image with an 875's first block hangs at "Mise a jour SE".
3. Start it once with `put=mpm.bin` and `save=A.st`. After that every test loads that state and takes about a second.
4. `one.sh A NAME "files" "run=100 shot=@-1.png BACK*30 run=80 shot=@-2.png"` runs one app. `KEY*30` holds a key.
5. `roms.py` makes small NES and Game Boy test programs of our own.

Things that looked like app faults and were the emulator:

- **The clock.** `ips=60` must come before the app starts. Without it time runs far too fast: "CG100+ is not answering", DOOM's
  "No key pressed for 10 minutes", and Momento and ProtoMine not reacting to keys.
- **DOOM's drawing loops** use the processor's repeat instructions (LDRS, LDRE, LDRC). The emulator didn't have them; the patch adds them.

Images, states and apps stay in a private folder: never in git, a PR or the project files.
