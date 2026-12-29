# v210solvewhole: the Solver and whole numbers (29 Dec)

Done. Two photos of Equation > Solver on `40C18 = 40!/(18! p!)`. Before (left) and after: `docs/shots/v210solvewhole/before-after.png`.

- **"Can't Solve!"**: the answer is 22. `n!` refused any whole number that was worked out and not typed, so the Solver never got a value; it takes them now, as nCr did.
- `n!`, nCr and nPr exist for whole numbers only, so a slope or a change of sign finds nothing. Where an equation has no values in between, whole numbers are tried
  outwards from the start value (1000 each way), then further apart and halved down. `40C18 = 40Cx` gives 18 from 0, and 22 from 30. No whole number fits: "Can't Solve!".
- With the + off this search isn't there.
- **The line through "Eq:"** in dark themes: the lit row was found by its looks, and the row with a wide fraction's bar in it was missed. The Solver names its lit row now.
- `tests/v210solvewholetest.py`: 24 checks (5 passed before).
