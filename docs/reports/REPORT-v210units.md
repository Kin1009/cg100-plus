# v210units: calculations with units

In Calculate a number can have its unit, and the answer has one. **For 2.1**: this branch waits until 2.0.0 is out.

| typed | answer |
|---|---|
| 5[km/h] × 20[min] | 1.666666667[km] |
| 1/2 × 3[kg] × (4[m/s])² | 24[J] |
| 12[V] ÷ 4[Ω] | 3[A] |
| 25[g] ÷ 40[g/mol] | 0.625[mol] |
| 3/4[m] | 3/4[m], exact |
| 20[°C] ▸ [K] | 293.15[K] |
| 5[m] + 3[s] | Conversion ERROR: Can't add m and s |
| [J] = [N] × [m] | 1, "Both sides: kg m²/s²" |

**Nothing here has run on a real calculator.** The calculator's build ran in the emulator; the checks for a real one are in DEVICE-TODO.

![](../shots/v210units/casio.png)

## A better path

**The science forms and Calculate have two tables of units.** Physics, Chemistry and Mechanics each have lists of { name, factor, offset } per field
(`sci_unit_t`, about 100 of them), Calculate has `unit_table.h`. Two tables can disagree. If a form's list named units of the one table, a factor would be
in one place, checked against scipy.constants once, and an answer could be copied into Calculate with its unit. Those screens belong to others, so
none of them was touched ("Where it would fit" below).

## What was wrong

- A value had no unit anywhere in Calculate. Converting was left to the student, and so were its mistakes (km/h with s, g with kg, °C with K).
- Casio's own way (CATALOG > Unit Conversions, International model) was not in CG100+: 5[km]▸[m] was a Syntax ERROR. It converts one number and gives one
  without a unit; 5[km]+3[m] is a Syntax ERROR on the OS too.

## What it does

- **SHIFT VARIABLE** (nothing on the OS), or TOOLS > Units: the last five units used, Search, Convert to, then the units by quantity, then the constants with
  their units. A unit is one item in the line and always in [ ]. The letters M, G and N stay letters.
- **136 units**, those that take them with the SI prefixes: SI, A-level Physics, Chemistry and Mechanics, everyday and imperial, light year, parsec, AU.
- **FORMAT on an answer: Convert to.** Standard/decimal, the fewest significant figures of what was typed, base units (J: kg m²/s²), then every unit that fits.
- **Temperature.** 20[°C] is a point on the scale, 25[°C]−20[°C] is a rise of 5[K]. Twice 20[°C] is refused in words. A rise stays a rise in Ans and in letters.
- **Letters and Ans keep their units**, over a restart too.
- **Working**: each value in SI units, the sum in SI, the answer in its unit.
- **Both sides**: a line with one = says whether the units are the same. 1 or 0 is about the values, as 5=5 is on the OS; the units are said in words.
- **The + off**: only the OS's Unit Conversions, with the OS's own seven-figure factors.

What it doesn't do: units in lists, matrices, ∫, d/dx and Σ (said in words), and units in the other apps.

## The structure: three ways weighed

| | way | why, why not |
|---|---|---|
| A | seven powers in every `value_t` | simple rules, but every value grows and every sum pays, also without a unit |
| B | a parser and evaluator of its own | costs a plain sum nothing, but a second set of rules for brackets, powers, fractions and exact answers, which would drift from the first |
| **C** | **a quantity is one more kind of `value_t`, next to matrix and list** | the one evaluator, its exact arithmetic, and only the branches a number never takes |

C is what is here. The value is kept in SI; the powers of m, kg, s, A, K and mol (in sixths, for roots) are in the eight bytes where a complex number has its
imaginary part. `unit.c` (core) knows names and what a line needs; `units.c` is a part, **CGUNITS.CGP, 21 KB**, opened by the first unit. The core grew
7 KB. A plain sum opens nothing and reads nothing (tested in the emulator).

## How it was checked

| what | against | result |
|---|---|---|
| 133 of the 136 factors | scipy.constants 1.18.1 and pint 0.26.2 | the same to 1 in 10⁹, but for the three below |
| + off: 106 conversions, 22 orders of signs and errors | Casio's OS 02.20 in the emulator | pixel for pixel, the blinking cursor apart |
| 300 random sums | worked out a second time in Python: value, unit, refusals | all |
| 11 exam questions by keys from HOME, 10 of them sums | written answers | all |
| 11 screens on the calculator's build | the simulator's, in the emulator | the same pixels |
| cost of 579 keys (costtest) | main's own build | the sum up to 0.3 % up; graph keys up to 2 % (below) |

- The cost: a row for ▸ in the table that every typed character is looked up in cost graphs about 0.3 %; it is out of the table now. What is left on graph keys is where
  the constants lie in the simulator's memory: main itself costs 1.5 to 1.8 % more on the same keys with 160 bytes of unused text in it. Against that, 0.2 %.
- Not the same to 1 in 10⁹: mmHg is the conventional 133.322387415 Pa (scipy has the torr, 1.4 in 10⁷ away); the tropical and sidereal year depend on the epoch (1 in 10⁸).
- With no reference in either library: cal₁₅, kcal₁₅, cal/s. They are from their definitions.
- Suites: `v210unitstest` (686), `v210unitsemutest` (23); new cases in noparttest, partstest and latetest; the calculator's self-test has a check "Calculate: units".

Mistakes of this job's own that the checks found: the list did not know the last units after a restart when it was opened first; **Ω was drawn as Ψ** (one
code off, and the test had the same wrong code; seen in the pictures, and now compared with Casio's character table); a faster test for the arrow ▸ also took
▸DMS and ▸a+bi for one (cplxtest).

Changed in others' suites:
- `opt1test` recorded again: 24 pictures are Calculate's Tools with a shorter scroll bar, 9 are search lists with the row "Units  Calculate" more. Of 29,055 search lists
  679 have that row more, late in the list; no other row moved.
- `homes4test`, `ux2test`: the pictures of Calculate's Tools have the row Units (looked at beside main's); `v1solvetest`, `v110merge2test` name it.
- `sizes.txt`: the new part.

## Pictures

[Casio's colours](../shots/v210units/casio.png), [Amber](../shots/v210units/amber.png), [Femboy Dark](../shots/v210units/femboy-dark.png),
[OLED](../shots/v210units/oled.png), [Full Screen](../shots/v210units/full.png)

## For Criftal: where it would fit

Offered, nothing changed. `unit_find("km/h", 4)` gives a unit's item; the part has its factor, its powers and "every unit that fits".
- `sci_phys.c`, `sci_chem.c`: a field's unit list from the shared table, and the result copied with its unit.
- `x_mech.c`: speeds in km/h and masses in g, which the fields take as m/s and kg today.
- Physics' homogeneity questions: `[J]=[kg]×[m/s]²` in Calculate answers them now; a row in Physics could lead there.

## Notes acted on

- Base units and "do both sides have the same units?" (for Physics): both are in.
- The job is for 2.1, and stays on its branch until 2.0.0 is cut.

Branches in other repositories: none.
