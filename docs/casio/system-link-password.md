# Password & Username, Link, CATALOG and the Periodic Table

All of this is there with the + on. With the + off, these screens are Casio's own.

## Password & Username

This is System's last row (`User Name` with the + off). The rest of System is as on `main`, except that
Start in CG100+ stays on while there is a password.

![System's last row, and its page](../shots/casio/system-password.png)

![Making a password](../shots/casio/password-make.png)

To make a password:

1. HOME > System > Password/Username, then `OK` on Password.
2. Choose 4, 6 or 8 digits, or Custom (4 to 16 letters or digits).
3. Type it twice. After a custom one, press `EXE`.
4. Write down the 12-digit recovery code. It is shown only this once. Press `OK`.

Start in CG100+ is then turned on, and it stays on while there is a password.

![The lock screen, and TOOLS for a forgotten password](../shots/casio/password-lock.png)

- CG100+ asks for the password when it starts and after `ON`.
- With no key for one minute, the lock screen turns the calculator off.
- After 5 wrong tries you wait 30 seconds, then 1, 5 and 15 minutes. Turning it off does not shorten the wait.
- Forgot it? Press `TOOLS`, type the recovery code and choose a new password.
- `OK` on Password, once there is one, offers Change Password, New Recovery Code and Delete Password.
- Username and Organization are Casio's own User Name, kept in the OS. `ALPHA` changes between abc, ABC and 123. With a
  password on, changing them asks for it first.

### What the password does not do

- It asks before CG100+ opens. It does not encrypt anything: someone with a computer may
  still be able to read or erase the storage.
- It needs an OS and loader that can start CG100+ at power-on. If they can't, CG100+ says so.
- In Casio's Exam Mode it does not ask. To know that, it reads the OS's own record of Exam Mode (`cgos/src/exam.h`).
  It only reads it. `main` has a test, `tests/noexamtest.py`, that keeps the old exam check out of CG100+. This is a new
  use, so please say if you would rather not have it.
- If both of its files are damaged, the lock turns itself off and says so.

## Link

![Link with no cable, with a cable, and with a computer](../shots/casio/link.png)

HOME > Link. The line at the top changes by itself:

- **USB: Not connected**: no cable.
- **USB: Cable in**: a cable, but no computer has answered. A charger stays like this.
- **USB: Connected**: a computer has answered.

| Key | What it does |
|---|---|
| `1` USB Flash | the calculator's files show up as a drive on the computer |
| `2` OS Update | asks first, then starts the OS's update mode |
| `3` Select Connection Mode | opens the OS's own box |

**On every other screen a cable opens nothing.** This is a choice, and it differs from `main`. The processor can sleep
between key presses with a cable in. Before, a due look for the cable kept the key wait running without a pause.

Because of that, a tool on a computer (`cg100-remote`, or the installer's update by cable) can only connect if CG100+ was
started with the cable in, or after Link has been opened. My Files > `TOOLS` > Add files still opens the OS's box when the
cable goes in, because that page asks for the cable.

## CATALOG: Sci Constants and Formulae

![CATALOG > Sci Constants](../shots/casio/catalog-constants.png)

In Calculate press `CATALOG`, then `A` for Sci Constants. Choose a group, then a constant. `OK` puts it in the line.
With Country set to International, Sci Constants is row 6.

![CATALOG > Formulae](../shots/casio/catalog-formulae.png)

The row after it is Formulae: the formula booklet, what to know by heart, the GCSE sheet, the unit circle and exact
values. They are the screens `main` has in Database. Exam Board in Calculate's `SETTINGS` picks AQA or Edexcel.

## Periodic Table

![The table, zoomed in, an element, and TOOLS](../shots/casio/periodic-table.png)

HOME > Periodic Table (`ALPHA` and its letter, or choose it). It is Casio's table, opened directly.

- The arrow keys move, `OK` shows the element, `+` and `-` zoom.
- `TOOLS` has Series, Clear, Store, Initialize Weight and Search.

## How it was tested

Everything here ran in the PC simulator with an OS 02.20 image. Each suite is in `cgos/tests/`.

| Suite | What it covers |
|---|---|
| `locktest` | the password's files and hashes, wrong tries, the recovery code, Exam Mode, damaged files |
| `linktest`, `v110linktest` | cables in and out, chargers, a computer, sleep, power off, and that no other screen opens a box |
| `cntrytest`, `searchtest`, `homesearchtest` | CATALOG's order in each country, and search |
| `v110learntest` | Formulae |
| `v1dbtest` | the Periodic Table and the constants against frames of the real OS |
| `v103themetest`, `theme3test` | these screens in every theme |

**Not tested on a real calculator:** this merged version of all of it. That matters most for Link and sleep with a real
cable, and for the password at power-on.
