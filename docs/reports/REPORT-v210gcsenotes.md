# v210gcsenotes: Criftal's notes for the GCSE sciences, merged and read a second time

321 topics by Criftal are in the ordinary build: GCSE Biology (100), Chemistry (127) and Physics (94). Pull requests #186, #189 and #190 are merged with their commits. After that every note was
read again as a second reader, and most were rewritten shorter. Run in the PC simulator only, not on a real calculator.

## Who they are for

| | Boards | Tier | Combined Science |
|---|---|---|---|
| GCSE Biology, Chemistry, Physics | **AQA only** (8461, 8462, 8463) | Higher; what only Higher has is marked | AQA 8464: each note says "Also in Combined Science" or "Not in Combined Science" |

Nothing here is for Edexcel, OCR or Foundation as a course of its own.

## The files

| File | In the pull request | Now |
|---|---|---|
| CGNGBIO.CGP | 137,840 bytes | 111,228 |
| CGNGCHEM.CGP | 165,868 | 112,832 |
| CGNGPHYS.CGP | 124,016 | 89,980 |
| together | 427,724 | **314,040** |

`./build.sh cgos` makes them. They are in parts.json like the other subjects' notes, level GCSE, but with **"default": false: not ticked**. All three had "default": true.
docs/PARTS-FORMAT.md has them; the format did not change. No installer was built or started.

## What was wrong, what changed

| What | Before | Now |
|---|---|---|
| **1. Red crosses on good advice** | the new test's rule finds 245 crosses that begin with an order ("Do not ...", "Always ..."): 131 in Biology, 88 in Chemistry, 26 in Physics | none. A cross is the mistake itself, often as a quoted wrong sentence, with what is right behind it |
| **2. Wrong drawings** | the eight named, and more found by looking at all of them | redrawn, see below |
| **3. Words over the edge of a box** | 14 places in Biology and Chemistry | none. `tools/notes.py check` measures it now and calls it WRONG, in every subject |
| **4. Practicals' numbers** | "RP1 in 8462/8463": the numbers differ between the specifications | a number stands with its own specification only |
| **4. Biology 4.2.2.4** | a table with 4 columns and 5 in its line | 4 and 4 |
| **5. Tone** | "drops!", words in capitals, "not required at GCSE" | none. The words in bold are 3,435 instead of 7,771 |
| **6. Formulas** | typed as text | Physics: drawn, as in the other subjects. Reaction equations are plain text with ₂ and ⁺, as in A-level Chemistry |

## The drawings

Every drawing of the three subjects was rendered and looked at. On the left as it was in the pull request, on the right as it is now.

**Physics.** 4.6.2.2: the wave fronts were missing and the "bend" had no boundary to bend at. 4.6.2.5: the rays did not meet and there was no image; the concave lens is new.
4.8.1.2: the black dwarf, the neutron star and the black hole have their own boxes.

![4.6.2.2](../shots/v210gcsenotes/gcsephys-4.6.2.2.png)
![4.6.2.5](../shots/v210gcsenotes/gcsephys-4.6.2.5.png)
![4.8.1.2](../shots/v210gcsenotes/gcsephys-4.8.1.2.png)

**Chemistry.** 4.5.1.2 and 4.6.1.4: the curves dipped below the products. 4.2.2.1: the particles of a liquid did not touch. 4.2.3.2: graphite had no hexagons, and its weak forces looked like a bond.
4.7.3.1: the repeating unit had no carbon atoms and no brackets.

![4.5.1.2](../shots/v210gcsenotes/gcsechem-4.5.1.2.png)
![4.6.1.4](../shots/v210gcsenotes/gcsechem-4.6.1.4.png)
![4.2.2.1](../shots/v210gcsenotes/gcsechem-4.2.2.1.png)
![4.2.3.2](../shots/v210gcsenotes/gcsechem-4.2.3.2.png)
![4.7.3.1](../shots/v210gcsenotes/gcsechem-4.7.3.1.png)
![4.4.2.3](../shots/v210gcsenotes/gcsechem-4.4.2.3.png)
![4.10.4.1](../shots/v210gcsenotes/gcsechem-4.10.4.1.png)

**Biology.** 4.7.4.2 said "to scale" and was not: 120 kg was drawn 42% as wide as 1000 kg. 4.5.4.1: auxin was drawn on the lit side of the shoot, it gathers on the shaded side.
4.2.2.2, 4.5.1 and 4.6.2.5: words over lines and edges.

![4.7.4.2](../shots/v210gcsenotes/gcsebio-4.7.4.2.png)
![4.5.4.1](../shots/v210gcsenotes/gcsebio-4.5.4.1.png)
![4.2.2.2](../shots/v210gcsenotes/gcsebio-4.2.2.2.png)
![4.5.1](../shots/v210gcsenotes/gcsebio-4.5.1.png)
![4.6.2.5](../shots/v210gcsenotes/gcsebio-4.6.2.5.png)

## The second reading

Numbers, equations and definitions were read against AQA's specifications 8461, 8462, 8463 and 8464 and the equation sheet, and worked examples were worked again. Corrected, among others:
- Physics: every equation is on AQA's sheet for exams up to 2027, so none says "learn". The direction of a bar magnet's field, the sign for a cell, and the times in the air bag example.
- Chemistry: an alkaline battery is no zinc-carbon one; dot and cross drawings of ions have their brackets and charges.
- Biology: the pyramid and the auxin above; the colours that a drawing's words speak of are in the drawing (the dots were all black).

This is one reader's check, not an examiner's.

## Two changes to the pages themselves

- A box in a drawing whose words are too wide is reported by the simulator (nothing of this is in the calculator's code). No other subject's notes have one.
- In a table a line could begin with a comma when a bold word stood before it ("**stimulus** / , a change"). The two stay together now, in all subjects' notes: A-level Biology 3.3.2 had it too.

## How it was checked

- New suite `v210gcsenotestest`, 57 checks: each rule finds a bad line and leaves a good one alone; all 321 notes keep the rules; the pyramid's bars against the numbers beside them, the DNA pairs;
  17 searches on HOME find their topic among the first three, OK opens it, and it is not found by somebody who hasn't ticked the subject. On the notes as they came in 17 of its checks failed.
- Two suites said that every subject's notes have to be ticked (`v200subjtest`, `v210notesbuildtest`). They now ask for exactly these three to be unticked, and for all others to be ticked as before.
- `tools/notes.py check`: nothing WRONG in the three folders. A few WARNINGs are left on purpose ("more than one = in a line").
- After merging main, on the last commit: all four builds, and `cgos/tests/run.sh --touched`. Its result is in the job's last message, as nothing is committed after it.
- For the real calculator: one line in the maintainer's list (the drawings at the three text sizes).

## For Criftal

Thank you: the topics, their order and the words that find them are yours, and nearly all of the science was right. What would have saved the second reading:
- **!** is for what a student gets wrong, written as they would write it. "Do not forget the unit" is a + line: "Give the **unit**".
- Look at the picture of each note. The check could not see words over a box's edge; it can now.
- One or two bold words a line. When everything is bold, nothing is.
- Your three reports are kept as they were written; where they differ from the notes, the notes are newer.

## Other

No inbox for this job existed at any point. No branch in another repository. Nothing was pushed, published or put on a calculator.
