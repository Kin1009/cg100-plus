# E-CON5: sensors on the 3-pin port

HOME > E-CON5 reads sensors through an ESP32-C3 mini on the calculator's 2.5 mm jack.
**Not yet run on a calculator or on an ESP32.** The app and the box code were tested in the simulator, where a
pretend box runs the same protocol code. The sketch compiles for the ESP32-C3.

## Pieces

| What | Where |
| --- | --- |
| The app | `cgos/src/econ.c`, in the part `.CGECON.CGP` |
| The port driver, and the simulator's pretend box | `cgos/src/econ_link.c` |
| The protocol, shared by both ends | `cgos/econ_esp32/econ_core.h` |
| The sketch | `cgos/econ_esp32/econ_esp32.ino` |
| **Your sensors** | `cgos/econ_esp32/sensors.ino` |
| Test | `cgos/tests/econtest.py` |

## The app

- **CH1 to CH3**: three channels are measured at once. Each one is any channel number from 0 to 9999 on the box.
  EXE on a row: Channel Number, Off, Voltage (V), New Sensor, or a saved sensor.
- **Sensors** turn the value the box sends into a reading: a name, a unit and f(x), where x is that value.
  2-Point Calibration makes a straight line f(x) from two readings. TOOLS: New, Edit, Delete.
- **Start Capture** takes Samples (1 to 999) over Time (s). The box keeps the time, so drawing on the calculator
  does not disturb it. Trigger: start when a channel rises or falls to a level.
- **Manual Capture**: EXE takes one sample.
- On the 875 with OS 02.00, HOME has no E-CON5 (as CASIO's), so the app can't be opened there.
- Results go to Lists (time first, then the channels; the SUB row has the unit), to a graph with a trace, to a
  table, and to CSV (TOOLS on the results).
- TOOLS > Zero Channel takes the lit channel's present reading off it. TOOLS > Wiring shows the wiring.

Differences from CASIO's E-CON3/E-CON4: no CASIO data logger or sensor probes, no multimeter or sound modes.

## Sensor files (.g4c)

A text file in storage, `<name>.g4c`:

    G4C1
    unit=°C
    f=(x-0.5)×100
    e=<the formula as the calculator's editor keeps it, in hex>

`unit` is UTF-8. The app reads the formula from `e`, so to change f(x) use the app; `f` is there to read.

## Wiring

**Measure before you connect the ESP32.** Which contact sends and at what voltage is not confirmed on the
fx-CG100. The ESP32-C3's pins take 3.3 V and no more.

| Plug | Job | Goes to |
| --- | --- | --- |
| Sleeve | GND | ESP32 GND |
| Ring | the calculator sends | 1k, then GPIO20 (RX) |
| Tip | the calculator listens | 1k, then GPIO21 (TX) |

Sensors: 0 to 3.3 V on the ESP32's pins, never below 0 V. Sensor GND goes to ESP32 GND.

## The sketch

Arduino IDE with the "esp32" boards package (3.x). Open the folder `econ_esp32`, board "ESP32C3 Dev Module",
"USB CDC On Boot: Enabled". No other library.

Other pins: change `PIN_RX` and `PIN_TX` at the top of `econ_esp32.ino`, or build with
`-DPIN_RX=6 -DPIN_TX=7`.

`sensors.ino` has `float readChannel(int channel)`: return what that channel measures, or `NAN` for a number you
don't use. As shipped, channels 1 to 5 are GPIO0 to GPIO4 in volts. Keep it quick: it runs once per sample.
`MIN_INTERVAL_US` (1000) is the shortest interval the calculator may ask for; raise it for slow sensors.
The box only reads what you wire and code, so three channels need three inputs that `readChannel` answers for.

## First test on the calculator

Only you copy to the calculator. Stop at the first step that fails and send a photo.

1. **Measure the port** with a serial test add-in that holds the
   port open and sends (`Serial.g3a`, built separately; it is not in this repository). E-CON5 opens the port only for a moment, so a meter can't read it there. Nothing but a bare 2.5 mm plug
   in the jack. Black probe on the sleeve, DC volts. Note tip and ring. Press 3 (sends for 20 seconds): the
   contact that drops is the calculator's TX; it should be the ring. **Above 3.6 V, stop: don't connect the
   ESP32 directly.**
2. **Loop**: join tip and ring through 1k, press 2 in Serial. It should say OK.
3. Copy `CGOS.g3a` and **all** `.CG*.CGP` files of the same build to the calculator's storage (they are hidden
   files; on a Mac press Cmd+Shift+. to see them). `.CGECON.CGP` is E-CON5; without it the icon is grey.
4. Load the sketch on the ESP32-C3 by USB. The USB monitor says "E-CON5 sensor box ready".
5. Wire it as in the table, ESP32 powered by USB.
6. Open E-CON5. The top line should say Connected. With GPIO0 on 3V3 through 1k, CH1 reads about 3.1 to 3.3 V;
   on GND, about 0.
7. Start Capture with 100 samples in 10 s, and look at Graph and Table.

"Not connected": swap the two signal wires only after step 1 shows which one sends.

## Protocol

38400 baud, 8N1. Lines of text `words*XX\n`, XX the XOR of the characters before `*` in hex. The calculator asks,
the box answers. Values are thousandths (1.65 is `1650`), `-` for none. The commands are listed at the top of
`econ_core.h`. A damaged line is dropped and asked for again.
