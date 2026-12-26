# REPORT mend3: v200smoothtest on main

**The suite passes on today's main (`af5cbab78`): 374 of 374. It needed no change, only which changes ask for it did.
Something else is mended here: since the tag `v2.0.0` no job could land (below).**
That commit also has a full pass of all suites (26 December, 19:53).

- **What failed:** the full run on `d3ff4dae7` (26 December, 01:08), with 272 of 354.
- **Why:** the landing `4fd73b9ca` (critgraphfix) made CG100+ show a message when a graph has nothing in the window. The test draws such a graph (y = 1E5) to get
  the page without a curve, and compares every other picture with it. The message was in that picture, so 82 checks failed. The graphs themselves were right.
- **Mended already:** `8dffb9ead` (v200eqfast, landed as `121657633`) closes the message with BACK before the picture is taken. No check was taken out.
- **Why the landing wasn't stopped:** critgraphfix changed `gt_graph.c` and other `gt_` files, and `groups.txt` asked for this suite only after changes to the line drawer, the 3D drawer
  and the themes. It now asks for it after a change to any `cgos/src/gt_*.c` too (about 60 CPU seconds).

## Since the tag v2.0.0 every build was "not of this code"

`run.sh` starts a full or `--touched` run only if the builds are of the code in the folder, and reads that from the build id, which has `git describe` in it. Until the tag was made
(26 December, 19:55) that was only a commit. Now it is `v2.0.0-1-g04337f5`, and at the tag itself `v2.0.0`. `tested.py` could read neither, so every run stopped with "build first", however often one built.
v201ci was refused for that at 20:08 and can be landed again as it is once this is on main.

`tested.py` reads all three now. `groupstest` has five more cases (93): a build of the tag, one after it, and three that must still be refused (older code at the tag,
an older commit after it, uncommitted changes). With the old `tested.py` the first two fail. `public.txt` keeps its lower number for groupstest, because v201ci is changing those lines.

## Checked

- The test's old key list, run on today's build, fails 102 of its checks: the same 82, and two for each of the ten themes added since.
- With the new rule a change to `gt_graph.c`, `gt_func.c` or `gt_table.c` picks v200smoothtest.

Nothing here has run on a real calculator, and nothing on the calculator changes.
