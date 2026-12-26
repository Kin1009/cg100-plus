# v200subjsearch: a search inside each subject

- **Nothing here has run on a real calculator.** Simulator and emulator only.
- CATALOG in a subject's lists, pages and results searches that subject. It finds names, and words inside the notes.
- A word nobody has gives one row, "Search everywhere", which goes on in HOME's search.
- HOME's search finds words in the notes too, under the names.
- After a key: 3 to 41 ms in a subject, at most 125 ms on HOME in the words timed (emulator; 150 allowed). HOME's was 109 at most in those words.
- The core grew by 39,172 bytes to 1,982,572. 114,580 are left. This is over the 1 % a job may add, see "Size".
- One picture went to the private channel before landing. No inbox notes came. No branch in another repository.
- **`lib/coldlink.py` changed** (a table's long texts, packed). The SDK has a copy of `lib/`: it needs the same change.

![](../shots/v200subjsearch/preview.png)

## Three ways, and the one taken

It is HOME's search with a limit on what it lists, not a second search. The question was where the notes' words come from, because a closed part's text is not in memory:

| Way | For | Against |
|---|---|---|
| Plain text in the core | nothing to unpack | 64 KB more, always in RAM |
| **Packed text in the core, unpacked while a search is open** (taken) | no file is opened; works with every part closed | 27 KB in the core |
| A data file of its own | nothing in the core | a file read at the first search, one more thing for the installer to know |

Opening every subject's part to search it was ruled out by the job.

## What was asked

### 1. CATALOG opens the subject's search

**Was:** CATALOG did nothing in the lists and pages, and opened Casio's Catalog in a form.
**Now:** in Chemistry, Biology, Physics, Computer Science, GCSE Maths, Discrete, Formulae and Statistics Help it opens the search named after the subject. Letters are typed without ALPHA, as on HOME.
The Further options inside Solve a Question were left alone: that list already searches as you type.

![](../shots/v200subjsearch/biology.png)

### 2. Names, words a student types, words in the notes

A page found by a word in it has two lines: its name, and the line with the word in blue. OK opens the page scrolled to that line.
**Checked:** 160 words, 20 for each subject, from specification headings and paper wording (`v200subjsearch_words.py`). For each, the right page is in the first three rows.
I wrote the words and their right pages, so nobody else has reviewed them. Two early words were changed: "critical region" went because Statistics Help has nothing on it.

![](../shots/v200subjsearch/computer-science.png)
![](../shots/v200subjsearch/formulae.png)

### 3. Nothing found

![](../shots/v200subjsearch/nothing-found.png)

### 4. The way back

BACK from a result: the same list, the same row lit. BACK again: the list, page, result or form it was opened from. BACK from "Search everywhere": the subject's search. HOME goes HOME.
**Checked:** pixel for pixel against the screen before, also for a search opened from a page that a search had opened.
In a field where a value is typed, CATALOG is Casio's Catalog as before.

### 5. How somebody finds it

"[CATALOG]: Search" stands right of the list's title, in grey. Beside "Computer Science" there is no room, so it is in the status bar. It takes no row. Forms have Search in TOOLS.

![](../shots/v200subjsearch/tools.png)

### 6. HOME's search

At most 12 pages found by their notes, under every name, only of the subjects taken. A page already listed by its name or key words is not listed twice, so it has no blue line there and opens at its top.

![](../shots/v200subjsearch/home.png)

## Time

Milliseconds from the key to the picture, emulated calculator, animations off:

| Typed | Before | Now |
|---|---|---|
| HOME, "buffer" | 100 92 109 107 106 110 | 100 92 125 110 109 109 |
| HOME, "worm" | 97 83 88 95 | 97 83 106 101 |
| Biology, "buffer" | | 8 6 18 35 36 36 |
| Formulae, "sine rule" | | 24 at most |
| Biology, CATALOG itself | | 75 |

HOME's third letter is 15 to 20 ms slower, for there the notes are first looked through. The letters after it are 3 to 6 ms slower, one or two up to 18.
The first try cost 35 ms at every letter; now only places where a word can begin are looked at, and they are kept while the word grows.
`costtest`: 18 keys over its old baseline, the same number as main's build. The sum over all 579 keys, on the merged build and a main from before v200onb, differs by 0.05 %.

## Size

27 KB are the notes' texts (64 KB unpacked), the rest is the search. `sizes.txt` is raised for it. If the core gets tight, the texts can move to a data file: only `part_texts()` would change.

## Found on the way

- A list that ends in a two-high row drew its scroll bar below the panel. Only the new rows can do this. The redraw walks of `v200holdtest` found it; a subject's search is one of its lists now.
- `latetest` had three failures behind a total above its baseline: `find_topic`, `find_in_subject` and `sci_open` did not first make sure their code's texts are unpacked. They do now, and its baseline is up to date.
- Merging v200font (letters of three sizes on the pages): the line a search opens at, and the place BACK returns to, are kept as places in the text, so they are right in every size. Checked in the larger and the smaller letters.
- Four older checks were changed: `searchtest` (STRONG also finds "a strong server"), `edxsearchtest` (AQA's lists are compared without note rows), `v110edexceltest` and `gcseboardtest` (the hint beside "Formulae", four frames).

## Not translated

"Search everywhere", "type a word" and "[CATALOG]: Search" are English in every language. They are in `langlist.txt` for the translators.

## For Criftal

- Biology, Chemistry, Physics and GCSE Maths: the notes are searched as they are; nothing to do for new ones. The build copies them.
- A form whose notes use the student's word is now found by it. Biology has nothing for "membrane", "glucose" or "cytoplasm", Chemistry nothing for "catalyst" or "precipitate".

## Tests

New: `v200subjsearchtest`, 287 checks. `v200holdtest` has 12 more.
