# DIMWAKE: the screen stays dim after a key (27 December 2026)

Work in progress. Handoff note.

## Seen

On a real fx-CG 875 with OS 02.20: the screen dims by itself, a key does not bring the light back, and with the screen
dim, off (SHIFT AC) and ON leave it dim too.

## Found

`backlight_init()` (lib/backlight.c) took the light as it was as the normal level. Read while dimmed (or dark), every
later "back on" went to dim. `power_off()` (cgos/src/keywait.c) also dropped its `dimmed` mark without touching the light.
In an emulator this happened after SHIFT AC and ON, but only at an unusually low speed. At normal speeds every path tried
came back. So it is a real fault, but **not shown to be the one seen on the calculator**.

## Changed

- `backlight_init()`: a light that is dimmed or off comes back on, at the level before it, else the OS's own.
- `backlight_set()`: its level is the one to come back to.
- `power_off()`: wakes the light if the tick dimmed it since ON.
- `cgos/tests/bat1test.py`, `bat1light.c`: lib/backlight.c on the host, both kinds of display.
- lib/backlight.c is also in cg100-sdk: the same change is needed there.

## Run

- The new light checks alone: 35 of 35 (23 of 35 with the old backlight.c).
- Not yet: the add-in's build and its size (little room is left under 2 MiB), the rest of bat1test, bat2test, pwr1test,
  v1pwrtest, baseline.txt and public.txt for the new checks, the emulator, a real calculator.

## Left to check

1. Dim, then off, then ON, as seen. The OS's own user level (0x8C0B11B9) may be the cause: its PowerOff copies the
   applied level, 0 when dimmed, onto the user level (see BOOT2 in lib/power.c, which guards only CG100+'s own way off).
   If it is ever 0, `backlight_init()` returns false and the light never changes again, and the OS's own wake sets dim too.
   Not tested. The fix above does not cover it.
2. The same from the add-ins menu and CASIO's own screens.
3. Build, size, suites, then record the real counts.
