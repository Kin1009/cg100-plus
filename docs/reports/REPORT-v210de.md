# v210de: Slope Field, differential equations drawn

CG100+ solved differential equations (Equation > Differential Equation, with the Working) and drew none of them. Now it draws them:
slope field and solution curves, the exact solution over the curve, the numerical methods as a table, second order equations and systems
against the time and in the phase plane. Everything here was run in the simulator and in the emulator. **Nothing was run on a real calculator.**

![The slope field of dy/dx=x-y and the curve through (0, 1)](../shots/v210de/field.png)

(Each picture: Amber, Femboy Dark, OLED.)

## Where it is

- **Equation > Differential Equation > Slope Field, Phase Plane** ([menu](../shots/v210de/menu.png)), under the three forms that were there.
- **HOME's search:** slope field, tangent field, direction field, phase plane, predator prey, epidemic, ap calculus and others.
  "Euler's method" gives Solve a Question's form.
- Neither is there with the + off, or when the part isn't installed.

Three ways were weighed:

| | for | against |
|---|---|---|
| a type in Graph&Table | the graph is there | its rows are one formula each; two or three equations with starting points don't fit in them, and the code would be in the core |
| an app on HOME, as CASIO's add-in for the fx-CG50 | easy to see | another icon for everyone, most of whom never meet it; HOME was being changed by another job at the time |
| **a screen of its own, opened from Equation and the search** | beside the forms that solve the same equations; the core pays only for the names | one press further than an icon |

An icon can be added later without changing anything else.

It is a part, `CGDIFF.CGP` (34,428 bytes). The core grew by **1,328 bytes** (1,855,516 to 1,856,844, the branch at 25 Dec and
the main it was made from; a later merge doesn't change what it adds). `sizes.txt` was written again for it: all files together went over the 1 % it allows, by this
part and CGTEST.CGP (15 KB) which is new on main.
The axes, View Window, Zoom, Pan, smooth lines, readouts and the sliders are Graph&Table's own code, by its hooks.

## 1. First order: the field, curves, Trace

- **Was:** nothing drawn. **Now:** dy/dx= any formula in x and y, up to 8 starting points, typed or
  [picked on the field](../shots/v210de/pick.png). [Trace](../shots/v210de/trace.png) shows x, y and the slope; a number jumps to that x.
- Angles are in radians here, and the status bar says so, whatever the setting is.
- The curves are worked out by Dormand and Prince's 5(4) method, which chooses its own step. A curve that can't go on stops, and
  [one line says why](../shots/v210de/pole.png): goes to infinity near x=1, slope goes to infinity, no slope after, changes too fast, too big to draw.
  Nothing is drawn across a pole.
- **Checked:** 29 equations against SciPy (DOP853 at 1e-12, Radau for the stiff one): values, where they stop and why.
- **Found while checking:** a very fast exponential was called a pole. It now says "Too big to draw".

## 2. The exact solution

- TOOLS > Exact Solution draws it in dashes [over the curve](../shots/v210de/exactcurve.png) and shows
  [its Working](../shots/v210de/working.png). It is the symbolic maths that Equation's forms use.
- It is held against the numerical curve first, and is only shown if the two agree: a root of the wrong sign, or another branch, is refused.
  Where there is none: "No exact solution found for this one".
- First order, second order that is linear with constant coefficients, and two linear equations. The last two only from x=0 or T=0.
- **Checked:** the tests' own closed forms are put back into the equations, then compared with the screens.

## 3. The numerical methods

- Solve a Question's **Further: Euler's Method** already had the methods with their Working (Euler, mid-point, second order, modified Euler,
  Runge-Kutta). This job had first written a Working of its own; it was taken out again.
- **What was missing, and is new:** [a table](../shots/v210de/table.png) from the graph (TOOLS > Numerical Table) with every step's y beside the exact
  value and the error, and the step h to change. ERROR beyond a pole.
- OK on a row opens that form [filled in](../shots/v210de/step.png) up to that row, for the Working. BACK is the table again.
- The table works its rows out itself (about 40 lines in `de_num.c`), as the form gives one answer for one x with symbolic maths and would be asked 400 times.
  The tests hold the two together.
- "heun" now finds the form.
- **Checked:** each method against a few lines of Python of its own, and exact fractions.

## 4. Second order and systems

- d²y/dx²= (with d for dy/dx), two equations, three equations; [against the time](../shots/v210de/time.png) or in the
  [phase plane](../shots/v210de/phase.png) with arrows.
- [Equilibrium points](../shots/v210de/point.png) with their type and eigenvalues, from the Jacobian, as a textbook names
  them. For an equation that isn't linear a "Centre" is what the linear part says (it is one for predator and prey; in general it could also be a
  slow spiral). Where the determinant is 0: "Not Decided". **Checked** at 10 systems against NumPy's eigenvalues.
- [Ten examples](../shots/v210de/examples.png) that fill the form: growth, cooling, logistic, damped and forced oscillation, pendulum, predator and
  prey, competing species, coupled equations, [epidemic](../shots/v210de/epidemic.png).
- [Modify](../shots/v210de/modify.png): Graph&Table's sliders move the letters. The step starts at a size that suits them; Graph&Table keeps its own.
- What was typed is kept, also after a power-off.

## Speed

In the emulator, from the key to the finished picture:

| | ms |
|---|---|
| opening it | 190 |
| field and curve, dy/dx=x-y | 449 |
| logistic | 468 |
| damped oscillation | 568 |
| pendulum, phase plane | 820 |
| predator and prey, two curves | 1,220 |
| forced oscillation to x=40 | 1,297 |
| Trace, a step | 13 |
| Pan, a step | 363 |

The field is within the half second asked for; **the longer systems are not**. AC stops them. Each step of a slider draws the picture again,
so it takes about as long as the first one.

## Not done

- No exact solution for three equations, or for starts away from 0 in second order and systems.
- No equilibrium points for three equations.
- No icon on HOME (above).
- The new texts are in English in the other languages, as the other extras without a translation.

## Also changed

- `shown_letters()` (the first line of a Working): with two letters side by side the second stayed a capital (`aD`). Now `ad`.
- Modify's sliders can be given their letters by another screen (`gt_mod_letters`).

## Tests

- New: `v210detest`, 137 checks: the numbers (the solver under the address and undefined-behaviour sanitizers) and the screens by the keys from HOME.
- The frame of the Differential Equation popup was recorded again: it has a fourth row.
- Added to: `noparttest` (without the part), `partstest` (its file on the emulated calculator), `latetest` (no pointer into it is left outside).

### What was run

- `run.sh --touched` on the commit before the last change: 270 suites, all at their baseline but one check of `v200subjtest` (what a letter in HOME's search costs:
  1,331,937 instructions, 1,330,000 allowed; main itself is at 1,329,600 to 1,330,000). The loop over the search's rows looked up each row's number the long way;
  it doesn't any more, and a letter costs a little less than on main.
- After that change: the builds again, and the twelve suites it touches by name.
- **Full run not done, waits for 2.0.0.**

## Notes acted on

- 25 Dec 12:15: the methods are on main already, link to them and add only what is missing: done, section 3. AP Calculus' words: "ap calculus" finds Slope Field.
- 25 Dec 12:19: this is for 2.1. The branch `v210de` stays as it is until 2.0.0 is cut.
- 26 Dec 16:15: no more full runs until 2.0.0 is out: suites by name only.
