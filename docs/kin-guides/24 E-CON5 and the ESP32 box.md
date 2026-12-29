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

Laid out after CASIO's E-CON5 for the CLAB: a **Preparation** tab and an **Analysis** tab (the left and right tab
keys switch them).

- **Top screen**: Setup, Start Measurement, a row each for CH1 to CH3 and Last Sampled Data. A channel is any
  number from 0 to 9999 on the box. Without a box it says "Box disconnected".
- **A channel** (OK or TOOLS): Sensor Menu (Custom Sensor, Information, Remove Sensor), Box Channel, Decimal
  Digits, Edit Value, Line Style, Line Color.
- **Setup**: Measurement Method, Sensor Information, Box Version, Wiring.
- **Measurement Method**: Type (Time-based or Manual), Unit, Duration, Frequency, Samples, Trigger. For n samples
  in y seconds set Duration, then Samples; Frequency follows. Trigger: a channel passing a level (Up, Down or
  Both), [OK], or a countdown. The box keeps the sample times.
- **Analysis**: the graph (up and down switch channels). TOOLS: Display Table, Analyze Graph (Trace), Graph View,
  Save Format (List or CSV), Start Measurement.
- **Lists** are filled by Save Format > List: time first, then a list per channel; the SUB row has the names.
  Overwrite starts at the last first list used (1 at first); Select First List changes it.
- On the 875 with OS 02.00, HOME has no E-CON5 (as CASIO's), so the app can't be opened there.

Not in ours: CASIO's data logger and sensor probes, the accelerometer, Setup Memory, standalone mode, the sensor
library, interval measurement, custom graphs and Advanced Function.

## Sensor files (.g4c)

A custom sensor turns the box's value x into a reading. New Custom Sensor opens Properties: Calibration, Name,
Quantity, Unit, Digits, Convert (y=ax+b, y=ax²+bx+c, y=a·ln(x)+b or your own y=f(x)) and its numbers, Confirm.
Calibration reads the box at two points (three for the quadratic) and asks what each one is.

The file is text, `<name>.g4c`:

    G4C1
    q=T
    unit=°C
    digits=2
    conv=0              0 ax+b, 1 quadratic, 2 ln, 3 f(x); a file without conv= is f(x)
    a=100
    b=-50
    c=0
    f=
    e=<f(x) as the calculator's editor keeps it, in hex>

`unit` and `q` are UTF-8. The app reads f(x) from `f`.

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
6. Open E-CON5. The top row should say Box: ESP32. With GPIO0 on 3V3 through 1k, CH1 reads about 3.1 to 3.3 V;
   on GND, about 0.
7. Set Duration 10 s and Samples 100, press Start Measurement, then look at the graph and table.

"Box disconnected": swap the two signal wires only after step 1 shows which one sends.

## Protocol

38400 baud, 8N1. Lines of text `words*XX\n`, XX the XOR of the characters before `*` in hex. The calculator asks,
the box answers. Values are thousandths (1.65 is `1650`), `-` for none. The commands are listed at the top of
`econ_core.h`. A damaged line is dropped and asked for again.

## For the next session

- Code: cg100-plus PR 27 (into main), then a follow-up PR that redid the screens after CASIO's. Not yet on
  casio-latest: wait for the upstream update, then bring both over, rerun econtest, latetest, noparttest,
  v200selftest and put the handoff line in docs/HANDOFF-queue.md.
- Match CASIO's screen pictures (the manual page of the fx-CG100 E-CON5), not only its words. Kin asked for them.
- Serial.g3a is in this project's `3-pin port` folder; its steps are in guide 17.
- A part may not call `file_*` (latetest): E-CON5's go through `cgos/src/econ_fs.c` in the core.
- On casio-latest E-CON5 is HOME DOWN x5 OK; on main it is DOWN x5 RIGHT OK.
- The sketch compiles with arduino-cli from downloads.arduino.cc and the esp32 boards index, FQBN
  `esp32:esp32:esp32c3:CDCOnBoot=cdc`.
- Pictures with Casio's font, beside CASIO's: /mnt/project-files/econ5/casio-vs-ours/.
