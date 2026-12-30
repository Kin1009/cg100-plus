# v210ghred: GitHub's check on main is green again, and a landing asks it first

The check was red from 28 December, 20:29. **The tests were wrong, the screen is right.** No screen, answer or key changed, so there are no pictures.

| What was wrong | What changed | Checked by |
|---|---|---|
| `v110filestest` and `v110mergetest`: Display Settings has a row more, **Bold Maths**, between Smooth Text and Colour-blind Safe. It came with the notes (merge v210notesland), two hours before the top bar's rows, which are not to blame. The tests counted the rows without it, so one of them turned Bold Maths on instead of Colour-blind Safe | Both expect the row, and say themselves that Smooth Text is on, as in a fresh CG100+. One check more: with Smooth Text off, Bold Maths is not there | with the OS image 43 of 43 and 36 of 36; without it 38 and 35, the other 2 and 1 need the image |
| Why nobody here saw it: Bold Maths is only shown with Smooth Text on. `run.sh` turns that off for the suites, the public form (`public.py`) didn't. The same test looked at two different screens | `public.py` takes the settings from `run.sh`'s own `export SIM_` lines: one list. What fails only there now fails for want of the image. 7 checks more pass there because of it (`v110implicittest` 6, `searchtest` 1) | `v210ghfasttest`, 2 new checks |
| ... and a landing never ran the public form. A job's last run did, but only for suites whose own files it had edited, and nobody had edited these two | `run.sh --touched` now also tries every quick suite (up to 10 CPU seconds, about 170) that way, whatever changed, and says "GITHUB WILL BE RED for ...". A landing does the same and refuses what is worse than main | `v210ghfasttest`, 6 new checks; the rehearsal below |
| #193, `v110polishtest` red by chance | It was mended on 28 December already (commit 61b7fb9cc): without the image there is no photo to compare, and those checks count as skipped. The issue can be closed | six public runs with numpy and its maths library told to use different processor instructions: 1879 of 1922 each time |

## The landing, in under two minutes?

Yes: **1 min 2 s**, and 1 min 28 s with the other lanes busy. No suite is started after 45 seconds, and what there was no time for is named; GitHub runs it. That happened to 4 of 169 suites in the
slower of the two. On a PC with six times more work than processors, an earlier form with a 60 second limit took 2 min 35 s. The whole public run is no choice: 10 minutes on this PC when it is fairly
quiet, over 30 when it is not.

The step is in the maintainer's landing script, which is not in this repository. If a suite is worse, it is run on main alone too: red there already means the job still lands, and the log says
so. The script's rehearsal, with made-up suites in a made-up repository, has three new cases (refused, red already, mended): 28 of 28. No real landing has gone through it yet. The rehearsal
itself no longer ran, because giac has become a file of its own; that is mended.

What it can miss: a longer suite that nobody edited. GitHub still finds those.

## public.txt

The whole public run on top of main of 29 December, 17:00: green, 149,745 checks in 287 suites. Better, and recorded: `searchtest` 691, `v110implicittest` 72, `v110filestest` 38, `groupstest` 106,
`v200dimtest` 2043, `crithomefixtest` 244, `v210ghfasttest` 52.

Not recorded: `v1giactest` 9 and `v101crashtest` 39. They are better on this PC only; GitHub's own runs don't report them as better, so with those numbers it would be red.

## Seen, not changed

`recurtest` and `v1smalltest` ran out of their 25 minutes in two public runs on a very busy PC and passed at the second try, which made those runs half an hour long. Both compile a lot, one file after
another, and in a folder without `sim/build-hunt` the simulator that checks memory is made again each time. In the last run, on a quieter PC, both passed at once.

## Not done

- Nothing was run on a calculator, and nothing needs to be: the add-in's code is unchanged. No line in DEVICE-TODO.
- No branches in other repositories. There were no notes in the inbox.
