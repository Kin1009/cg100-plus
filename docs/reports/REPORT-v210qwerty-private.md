# v210qwerty: letters in QWERTY order in Search (pull request #200, by Ouolus2)

**Take it with changes; they are made on this branch.** The keyboard is well made and looks like CG100+.
As it was sent it took room from everybody's search, open or not. Now a closed search is `main`'s to the pixel.
It isn't quicker: about four and a half times the key presses. It is for people who can't find the letters on the keys.

Not merged: the maintainer decides from the pictures.

| | Closed | Open (TOOLS) |
|---|---|---|
| Search on HOME | ![](../shots/v210qwerty/home-closed.png) | ![](../shots/v210qwerty/home-open.png) |
| Search in Calculate | ![](../shots/v210qwerty/calc-closed.png) | ![](../shots/v210qwerty/calc-open.png) |
| Solve a Question | ![](../shots/v210qwerty/picker-closed.png) | ![](../shots/v210qwerty/picker-open.png) |

TAN typed on the screen, then EXE for the results:

![](../shots/v210qwerty/typing.png) ![](../shots/v210qwerty/results.png)

A long question, the Dark theme, Dutch:

![](../shots/v210qwerty/long-open.png) ![](../shots/v210qwerty/dark-open.png) ![](../shots/v210qwerty/dutch-open.png)

## How it works

TOOLS shows it. The arrows move, OK types the letter, the decimal point is a space, DEL deletes. EXE goes to the list, or opens the result
if there is only one. TOOLS or BACK puts it away with what was typed still there. The letters on the real keys go on typing while it is open.

## What was asked

- **Does it cost anything when it isn't open?** As sent, yes: a "TOOLS Show" label stood in the top line of every search, so about 10 letters
  of a long question stayed in view instead of about 19, "type a name or a word" became "type a word", and Solve a Question lost "type its words".
  Now nothing on the screen changes. A key costs 0.1 to 0.2 % more instructions in the simulator's count (one more row to look through).
  CGOS.g3a is 1,452 bytes larger.
- **Is TOOLS free?** Yes. It did nothing on these three pages. With the + off nothing changes.
- **How many results show?** Two while it is open, five when it is closed.
- **Is it quicker?** No. Fewest possible presses, TOOLS included:

| Word | Keys' own letters | On the screen |
|---|---|---|
| TANGENT | 7 | 35 |
| INTEGRATE | 9 | 38 |
| STATIONARY | 10 | 44 |
| BINOMIAL | 8 | 34 |
| NORMAL | 6 | 29 |
| PROBABILITY | 11 | 47 |
| VECTOR | 6 | 31 |
| GRADIENT | 8 | 41 |
| AREA | 4 | 14 |
| SOLVE | 5 | 20 |
| **All ten** | **74** | **333** |

  Search takes the letters printed on the keys without ALPHA, so one press is one letter. The ten routes were replayed in the simulator and typed the words.
  Often the first few letters are enough, either way.
- **Long prompts, languages, themes, Smooth Text?** The top line is the one Search always had, so long questions and all five
  other languages fit as before. As sent, the open keyboard dropped the prompt in those languages, and its "Show" and "Hide" stayed English.
  Light, Dark, Ocean, Mint and Lavender are fine. Smooth Text doesn't reach Search, so it looks the same on or off.

## What was changed after the merge

| As sent | Now |
|---|---|
| ![](../shots/v210qwerty/as-sent-closed.png) | ![](../shots/v210qwerty/now-closed.png) |
| ![](../shots/v210qwerty/as-sent-open.png) | ![](../shots/v210qwerty/long-open.png) |

1. The label in the top line is gone, open and closed. The search's own line is back, and so are the three older tests that had been loosened for it.
2. An EXE key is drawn where a keyboard has its Enter: it says how to get to the results.
3. With the keyboard put away again the typing cursor is back. It was hidden until the next letter.
4. SHIFT counts for one key, as everywhere else: an arrow on the keyboard uses it up. It stayed on.
5. Search finds "QWERTY Keyboard" by QWERTY or KEYBOARD (from four letters on, so no maths search changes) and says which key shows it, in six languages.

Kept from the pull request: the keyboard itself, its partial redraws, the shared key outline and selection drawing, and both of its commits.

## To decide

Nothing on a closed search says the keyboard is there. That is the price of costing nothing. The README and the search row say it; a line in the Welcome
Tour would reach more people, but it is one more thing to read for everybody, so it isn't in.

## How it was checked

- All of the outside code was read before it was built.
- `qwertytest`: 92 checks (85 as sent). The label's checks are replaced by: the same top line open and closed, the screen exactly as it was
  after TOOLS twice or TOOLS then BACK, Solve a Question, the + off, SHIFT, and the search row.
- `searchtest`, `homesearchtest`, `opt1test` (every screen and list of its recorded searches), `onbtest` and the language suites pass
  with their old checks. `crithomefixtest` has two more, for the new row.
- In the simulator only. **Not run on a real calculator**: how fast the marker moves with an arrow held, and how the EXE key reads on the panel.
