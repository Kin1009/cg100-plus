# v201homekeys: HOME's letters after L, the CAS switch, the cursor with a key held

Sayer's list of 26 December, the evening of the 2.0.0 release. For 2.1.

- **HOME's letters go on after L.** The subjects, CAS and Link have badges M to S (fewer cells: they close up), drawn as Casio's
  are, greys of the corners included. ALPHA and the letter opens one: M is on the 7, which opens place 7 without ALPHA, as before.
  ALPHA A to L work too. An add-in's place has a letter as well, but no badge: its picture is its own. With the + off HOME is Casio's.
- **The CAS switch** (System > CG100+) stays Off when CAS isn't on the calculator, and says "Can't open CAS: It isn't installed".
- **The cursor with a key held down** hopped: a glide took 60 ms, most of its way in the first 20, and repeats come every 50. Now,
  when keys come within 100 ms of each other, the cursor goes at one speed, the way of a key in the time the last key took, and goes on
  while the screen is drawn. Measured in the simulator with 12 to 45 ms a frame: 18 pixels in 50 ms, never more than 2.5 off (before: up
  to 17 behind, then all at once; at 45 ms a frame it did not glide at all).
- **EXE** in Calculate and in a program: the cursor glides to the new line instead of being there at once.

Tests: `v201homekeystest` (25), four more checks in `v200carettest`. Not tried on a calculator yet.
