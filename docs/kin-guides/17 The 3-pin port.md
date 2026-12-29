# The 3-pin port (2.5 mm jack)

> **29 December:** OS 2.20 with add-ins is installed on the 875, and E-CON5 is built on this port ([24](24%20E-CON5%20and%20the%20ESP32%20box.md)). The serial test below has still not been run, and it is still the first thing to do.

Research by Claude, 27 December 2026. **Nothing here has run on a real calculator yet.** The test add-in was built, and its driver was checked on a PC against a small model of the chip.

Files: the `3-pin port` folder in the project files has `Serial.g3a`, `serial-add-in.patch` (its source, for CG100P-Modded) and `esp32_link/esp32_link.ino`.

## The short answer

Input and output from an add-in should work with the calculator chip's own serial block (SCIF, at 0xA4410000). It is plain serial: 9600 to 115200 baud, 8 data bits, no parity, 1 stop bit.

**Setting up the serial block is not enough.** Casio's own code also switches two other pins of the chip, called U2 and U3 here. A program that leaves this out can pass a loopback test inside the chip and still get nothing through the jack.

## The pins

| Contact | Job | Goes to |
| --- | --- | --- |
| Sleeve | GND | ESP32 GND |
| Ring | TX, the calculator sends | 1k, then ESP32 RX (XIAO D7) |
| Tip | RX, the calculator listens | 1k, then ESP32 TX (XIAO D6) |

- Best evidence: a working fx-CG50 with an ESP32 inside (cg50-espmod) uses exactly this, and so does Cahute's documentation.
- The Prizm wiki and an old pinout page say the opposite (tip sends). They may mean the other end of a crossed cable. So measure it: step 3 of the test add-in.
- Voltage: Cahute says 3.3 V on newer models and 4.5 V on older ones. The Prizm wiki measured 4.2 V on the fx-CG10/20. No source gives it for the fx-CG100. **Measure first.** Above 3.6 V, don't connect an ESP32 directly.
- The name "ECON5" was not found in any source.

## What Casio's code does

Read from OS 02.20 on the 875. Addresses are for that version only: don't call them from an add-in.

Open (0x8036F038):

1. MSTPCR0 (0xA4150030): clear bit 7. This starts the serial block.
2. SCSCR = 0, SCFCR = 6, then SCSMR and SCBRR for the speed. Wait 10 ms.
3. **PUCR (0xA4050142): bits 7-6 = 01. Pin U3 becomes an output.**
4. **PUDR (0xA4050162): set bits 3 and 2. U3 and U2 go high.**
5. SCFCR = 0xB0, SCSCR = 0x70 (send, receive, receive interrupt).

Close (0x8036F0D6): SCSCR = 0, SCFCR = 6, stop the block, U2 low and U3 high, then U3 back to an input (bits 7-6 = 11).

What U2 and U3 are wired to is not known. Switching on the jack's circuit is a guess.

Speeds in Casio's table (SCSMR, SCBRR): 9600 = 1, 23. 19200 = 0, 47. 38400 = 0, 23. 57600 = 0, 15. 115200 = 0, 7. All are exact at 29.4912 MHz, and CG100+ keeps that clock the same in every power mode. For 9600, Kin's 0, 95 gives the same speed.

The OS also contains a "COM Check" screen (Self, Send, Receive). How to open it was not looked into.

## Kin's sample code: what was changed

- The register addresses and the baud formula were right.
- Added: the two U pins (above). This is the important one.
- `keydown()` is not allowed on this calculator, and an add-in must start with `cg_init()` and leave with `cg_quit()`. The new one uses the shared base in `lib/`.
- A wait for room to send now gives up after 20 ms instead of hanging.
- Received bytes are collected every 4 ms, also while the screen is drawn. The chip holds only 16.
- Casio's settings are put back on every way out, the emergency exit too.
- gint's `serial.h` is only a template, as Kin said.

## Testing, in this order

**Wait until the unlocked OS 2.20 is installed on the 875.** On 27 December it is on Casio's plain 2.20, which cannot open add-ins, and the coming install erases the storage. Every step below needs the add-in open.

Only Kin copies it to the calculator. Quit with BACK.

1. **Nothing plugged in.** Open Serial. Line 1 should say OK. If not, stop.
2. **Find the pins.** Plug in a bare 2.5 mm plug. Multimeter on DC volts, black on sleeve. Note tip and ring. Press 3 (it sends for 20 seconds) and look again: **the contact that drops to about a tenth is TX.** It should be the ring.
3. **Loop.** Join tip and ring through 1k, press 2. It should say OK.
4. **ESP32.** Remove the loop. Wire it as in the table, load `esp32_link.ino`, press EXE. "Received" should go up by 7 each time.

If a step fails, send Claude a photo of the screen. The small "U pins" line helps to find out why.

At 57600 and 115200 bytes can be lost while the screen is drawn: 4 ms is more than 16 bytes there. A real app at those speeds needs the serial interrupt.

## The ESP32 wiring picture

- The signal wiring matches the working fx-CG50 mod. The 5 V board (DFR0569) is sold as 3-15 V in, 5 V 600 mA out, which fits 4 AAA cells.
- Test with the ESP32 outside the case, on USB, before soldering anything inside.
- Switch the ESP32 off when the calculator is off. Otherwise its TX pin pushes a little current into a switched-off calculator.
- D6 is also the pin where the ESP32-C3 prints start-up text, so expect a few junk bytes when it powers on.
- Never take a calculator changed like this into an exam.

## What could come next

- WiFi through an ESP32: cg50-espmod is a finished example for the fx-CG50 (MIT licence).
- Two calculators: slyvtt has two fx-CG100s talking with their own driver, not published yet.
- Inside CG100+: `ser.c` and `ser.h` can be used as they are, at 9600 to 38400.

## Sources

- [cg50-espmod wiring](https://github.com/samilososami/cg50-espmod/blob/main/hardware/WIRING.md)
- [Cahute: communication ports](https://next.cahute.org/topics/communication/ports.html)
- [Prizm wiki: serial](https://prizm.cemetech.net/Technical_Documentation/Serial/)
- [Old Casio pinout](https://old.pinouts.ru/PortableDevices/casio_comm_pinout.shtml)
- [slyvtt's topic on Planète Casio](https://www.planet-casio.com/Fr/forums/topic19753-1-serial-3-pins-dans-gint-ca-progresse-gentiment.html)
- [DFR0569](https://core-electronics.com.au/dc-dc-automatic-step-up-down-power-module-3-15v-to-5v-600ma.html)
- OS 02.20 from Kin's own 875 (read here only, not shared), and gint-cu's headers
