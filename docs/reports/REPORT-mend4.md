# REPORT mend4: v200animtest and v200selftestemu on main

**Both failed on `e7bb2b43a` (199 of 204, 93 of 94) and pass now (204 of 204, 95 of 95). Only tests changed, nothing in CG100+. One of the two found something real that
is still there:**

## To decide: all parts together no longer leave room for Calculate's history on a calculator with 4.7 MB of storage

With the core and every part an installer ticks by default, OS 02.00's storage is so full that Calculate can't save its history, and the self-test says "Calculate: an error was
noted". Before the landing there were between 8 and 16 KB to spare (the older build passes with a file of 8 KB beside it and fails with one of 16 KB); the CAS app added about 22 KB.
Saving a few KB would only put it off: the parts being made for the next version are bigger than that. The right place is the installer: add up the sizes and tick by default only
what fits with some room left. The v210merge report comes to the same. A calculator with the 15 MB storage is not affected.

## What failed and why

- **v200selftestemu, "02.00: all screens as expected":** the full storage above. All 261 screens were right. The test installed everything; it now runs OS 02.00 twice, once without
  Further Maths and once without Documents, CAS and GCSE Maths, so each part still runs there. A wrong screen or a noted error fails it (tried on the pictures of the failing runs).
  It no longer notices when everything together is too big: that is the decision above. v210merge has the same change, with its new parts.
- **v200animtest, "a list's next row", five animations:** the steps are at most 16.2 ms apart, under the 16.7 allowed, but the test read the time in whole milliseconds and saw 17. The landing
  moved the steps by a third of a millisecond, across a tick. The test now reads tenths. The limit is the same.

## Why the landing wasn't stopped

It changed no file that either suite was listed for. `groups.txt` now asks for both when `cgos/tests/sizes.txt` changes, as it did in this landing: both depend on how big the
build is. Growth under 1 % that leaves `sizes.txt` alone still waits for the full run.

Checked in the simulator and the emulator only; nothing here has run on a real calculator. There were no inbox notes.
