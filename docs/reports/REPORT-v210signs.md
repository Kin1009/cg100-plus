# v210signs: signs and code in notes look like the text beside them

- ⇐ and ↦ are smooth, and so is every other character that the notes, Help and the subjects show.
- Signs are as heavy as the letters beside them and stand on the same middle line as + and =.
- Code in notes is in JetBrains Mono. A line still holds 39 letters.
- **Not run on a real calculator.** The three checks for it are in DEVICE-TODO.md.

![Signs and Sets, before and now](../shots/v210signs/signs-sets.png)

## 1. Signs

| What was wrong | What changed | Checked by |
|---|---|---|
| ⇐ and ↦ were in CASIO's pixels. The smooth letters did have them, but two characters added to `mkchars.py` later had moved every code behind them by two, and the letters weren't made again. **The accented letters behind that place showed the letter two further on** | Made again. Each `readfont_*.h` now says which characters it was made from | `v210signstest` all: fails when the letters are older than `mkchars.py` |
| Level strokes were whole pixels: 1 px beside letters of 1.5 to 1.9 | A stroke has one sharp edge and a grey row on the other side, so it can be 1.4 or 1.6 px thick | weight: each stroke lies between that of + and that of H, give or take 15 % |
| ∴ ∵ too small, bold ⇔ ran together, ∪ too close to brackets, ⊆ closed up | Dots at least as large as a full stop; ⇔ wider; more room round ∪ and ∩; more between the parts of ⊆ | weight, and looked at |
| ℕ ℤ ℚ ℝ were thin all over | Only the doubled stroke is thin, the rest is as thick as a letter's | looked at |
| Inter's + × ÷ < > stood 1 to 1.5 px lower than our = − ≤ (found by the new test) | Inter's own raised ones, made for beside capitals and figures. They are as wide as the plain ones, so no line changes | weight: within 1 px of + |
| ≈ was pale | Drawn, as ≃ and ≅ were | looked at |

Inter has ≤ ≥ ⇒ ⇔ ∅ = − too, but at these sizes their level strokes fall between two rows of pixels and go grey, so ours stay drawn.

Small, Normal and Large, regular above bold, four times as large:

![Normal](../shots/v210signs/letters-normal.png)
![Small](../shots/v210signs/letters-small.png)
![Large, dark](../shots/v210signs/letters-large-dark.png)

Only the four pointing hands and the two characters of a theme's name have no smooth letter. No note, Help page or subject text uses them.

![Inequalities](../shots/v210signs/inequalities.png)

## 2. Code

![Code, before and now](../shots/v210signs/code.png)

Three fonts at our size, at two weights each:

![JetBrains Mono, IBM Plex Mono, Source Code Pro](../shots/v210signs/three-fonts.png)

**JetBrains Mono**: its small letters are the tallest, 0 O and 1 l I | differ most, and it lacks the fewest signs. Its licence reserves no name, the other two do. ← and → are ours: its own were thin and small.

- **Size of the letters:** nine pixels each, as before, whatever Text Size is. So 39 on a line, and pages are as high as they were. In all notes with code, no line is too long.
- **Where:** a pack of its own (`rfc`) in CGFONT.CGP, read when a page has code. CGFONT.CGP is 251,412 bytes, about 12 KB more, with the heavier signs. The core has only the few lines that choose the letters: CGOS.g3a is 1,205,700 bytes.
- **Words marked `mono` in a drawing** have the same letters.
- **Without the part, or with Smooth Text off:** CASIO's letters, as before. The Python app keeps CASIO's always.
- 53 rare signs (① ⅔ ☆ ...) are CASIO's in code. No note has them there.
- **Licence:** `docs/licences/JetBrainsMono-OFL.txt`, NOTICE.md, README.md, and a line on System > Version > Licence. That page's lines stand a little closer to make room.

## Every note, before and now

All 851 notes at three sizes (2,553 pages): no new complaint from the page (too wide, cut off). Three pages have another height, by 3 to 38 px, because a row wraps elsewhere: Computer Science 4.2.8.1 and 4.5.1.1, Maths 0.3.

## Tests

- New: `v210signstest`, 172 checks. With the old letters 61 of the 145 that look at the letters fail.
- `latetest`: its note has a line of code, so the new pack is tried with the others: 5 checks more.
- Stored again: the Licence page (`v101tlbtest`, `v1giactest`), with its new line.
- `partstest`: it looked for the heap that parts use by its name, read from the emulated calculator's memory. A constant can only be read there while the
  processor has its page in its table. This build moved the name to another page, so the heap seemed to be gone (it wasn't: the parts opened). The name is read
  from the build's file now.
- Baselines up: `latecalltest` 39, `partstest` 536, `partsgiactest` 392: one more each for the new pack.
- `groups.txt`: a change to the reading letters runs the notes' emulator suite.

## Left

- A minus typed in a sentence (−3, −∞) is shown as a hyphen, so it is shorter than the − in a formula. `mkchars.py` turns it into one for all of CG100+; that is not changed here.

No inbox notes came. No other repository was changed.
