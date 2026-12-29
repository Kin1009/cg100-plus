# Show Me: how to write a lesson

A lesson is a text file. The calculator reads it, presses its keys by itself on the real screens, says a few words with them, and then lets the
student do the same. A new lesson is writing, not programming.

- On the calculator: search for the words of the task ("binomial probability") and choose **Show Me: ...**; or TOOLS > Show Me in a question type.
- The files: `cgos/lessons/*.txt` start at HOME. `cgos/lessons/forms/*.txt` start in the form of a question type.
- `cgos/tools/mklessons.py` puts them into the program. A mistake is said with its file and line.

## A lesson

    title: Binomial Distribution
    find: binomial probability, binomial distribution, binompdf, exactly, trials
    ask: X has the distribution B(10, 0.5).
    ask: Find P(X = 3).
    see: 0.1171875

    HOME:Distribution | Open Distribution
    OK | Binomial
    OK 4 | Tail: X = for "exactly 3"
    DOWN*2 3 EXE | x: 3
    10 EXE | Numtrial: 10 trials
    0.5 EXE | p: the probability, 0.5
    DOWN EXE | Execute
    | P(X=3) = 0.117

| Line | What it is | Room |
|---|---|---|
| `title:` | its name, as the search shows it | 21 characters |
| `find:` | the words a student would type, with commas between. One of them, typed whole or past its first word, brings the lesson up | |
| `ask:` | the question, as an exam would put it | 4 lines of 44 |
| `see:` | what the last screen must show. Nobody sees this: it is the test | one or more |
| `keys \| text` | a step: what is pressed, and what is said while it is | text: 38 |
| `\| text` | the last step: no keys, the answer | |

A line that starts with `#` is a note. Order: the named lines first, then the steps.

**The text of a step** says what the student should look at, in the words that are on the screen: "Numtrial: 10 trials". Not what the key is called: its
picture is beside the text. Use Casio's name for a menu item, letter for letter. Then the other languages have it already.

## A question type's example

    form: XS_IMPLICIT
    ask: Find the tangent to x² + y² = 25
    ask: at the point (3, 4).
    keys: [x²+y²=25] EXE 3 EXE 4 EXE NEXTTAB DOWN*2
    see: -(3)÷(4)
    see: (25)÷(4)

`form:` is the type's name in `cgos/src/x_solve.h`. No title, no words to find it by and no texts: the form's own rows say what they take. `keys:` may
be on more than one line. One example for each type.

## Keys

| Written | Pressed |
|---|---|
| `OK` `EXE` `DOWN` `BACK` `TOOLS` `NEXTTAB` `SETTINGS` `VARIABLE` `CATALOG` `SHIFT` ... | that key. The names are in `NAMES` in mklessons.py |
| `DOWN*3` | three times |
| `110`, `0.5` | each digit |
| `XTT` `SQUARE` `POW` `FRAC` `SQRT` `EXP` `SIN` `PLUS` `MINUS` `MUL` `DIV` `LPAR` `RPAR` | x, x², a power, a fraction, ... |
| `[x^3-3x]` | what types it: x, the power key, 3, right, minus, 3, x. Knows `x² ^ e^ sqrt( ) sin cos tan ln pi = < > ,` and letters |
| `'a` | the letter a (ALPHA first) |
| `"word` | a word in a search box, where letters need no ALPHA |
| `HOME:Distribution` | the key that opens that app from HOME. Never write its number: HOME's order depends on the country. A space in a name is a `-` |

A lesson always starts as a new calculator: nothing typed, nothing stored, Casio's own settings (but the student's country, language, theme and sizes).

## Try it

    cgos/tools/mklessons.py && cgos/sim/build.sh
    cgos/tools/lessoncheck.py                           # plays them all: "176 of 176 lessons end as they say"
    cgos/tools/lessoncheck.py 01-binomial               # one; says what the last screen has if see: isn't on it
    SIM_SHOW=0 cgos/sim/build/sim PLAY=4 EXE > a.ppm     # lesson 0 after four keys, as a picture
    SIM_SHOW=0,turn cgos/sim/build/sim SIN > a.ppm       # Your Turn, after a wrong key

- Work the answer out yourself, on paper or with another program, and write it in `see:` **before** the first try. Never copy it off the screen.
- In `see:` a fraction is `(3)÷(4)`. Spaces don't count.
- Look at every step once as a picture: is the text true for the screen under it?
- Every build of the calculator plays all lessons and stops if one doesn't get to its answer.

## Another player, such as the browser version

`cgos/tools/mklessons.py --json` prints all lessons:

    { "name": "01-binomial", "title": "...", "find": "...", "form": "", "ask": ["..."], "see": ["0.1171875"],
      "steps": [["HOME:Distribution", "Open Distribution"], ["OK", "Binomial"], ... , ["", "P(X=3) = 0.117"]] }

`[x^3]` is keys by then; `*3`, `'a`, `"word` and `HOME:` are left to the player. A question type (`form` not empty) has one step without a text.
Such a player starts from a new CG100+ (no saved files), shows a key, waits, presses it, and goes on when the calculator waits for a key again.
How long the calculator shows a key: 1.4 s, more with a new text; `-` and `+` make that 2.4, 0.8 or 0.35 s.

## Languages

Titles, questions and texts of the lessons that start at HOME are translated like all of CG100+'s own words: a line in each of the five files of
`cgos/lang/` (docs/ARCHITECTURE.md, "Languages"). `cgos/tools/langpack.py --check` names what is missing. The questions of the question types stay in English,
as the exam is.
