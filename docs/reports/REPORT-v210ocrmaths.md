# v210ocrmaths: OCR A and OCR MEI for A-level Maths

karanvir1727's pull request #201, merged with its commit and name, then put right. For 2.1.

## In short

- A-level Maths has four boards: AQA, Edexcel, OCR (H240), OCR MEI (H640). In My Subjects, the tour and parts-info.json, kept after a restart.
- As it came, the pull request could not do that: the boards could not be picked for A-level Maths.
- AQA, Edexcel, GCSE Maths and the screens with the + off are as before, pixel for pixel, on 92 screens each. Two differ on purpose: the list of boards, and what "ocr" finds.
- Nothing was run on a real calculator.

![Before](../shots/v210ocrmaths/boards-before.png) ![After](../shots/v210ocrmaths/boards-after.png) ![The tour](../shots/v210ocrmaths/tour.png)

## Item by item

| What was wrong | What changed | How it was checked |
|---|---|---|
| subject.c still offered AQA and Edexcel only | OCR and OCR MEI added | v210ocrmathstest 1, v200subjtest: picked, restarted, read again; settings files of every version |
| settings.c came as a copy of another main; merged as it was, it would have removed newer settings | main's file kept. Only the search words "ocr mei" on Exam Board were taken. The rest was not needed | the other suites; "ocr" finds one row |
| 3 significant figures: the code asked for the board in one place of three, so 2.5 could become 2.50 | one field in board.h, used in all three | the same questions with four boards |
| The comment said both specifications ask for 3 s.f. | H240's papers do. H640's ask for "a degree of accuracy that is appropriate to the context"; its mark schemes take what agrees to 2 s.f. or more unless a question says otherwise. 3 is kept for both | papers and mark schemes |
| AQA's cars data set was said to be hidden; it was not | hidden for Edexcel, OCR and MEI by one field | search with four boards |
| MEI's standard deviation divided by n | n-1, with Sxx in the Working; one value gives a message that says why | Python's statistics, three data sets, four boards |
| Two headings of the formulae pages were cut at the right edge | shorter headings | pictures |
| The percentage points opened the hypothesis test | they open Normal Distribution | every row opened, one by one |
| The new words had no translations | French, Spanish, Italian, Dutch, Portuguese | langpack.py --check: none missing |
| The notes knew two boards | numbers, groups and order of H240 and H640; the parts that differ (rounding, data set, standard deviation, formulae) written for each | notes.py check; the texts for AQA and Edexcel are the same as before |
| The notes' own file, CGNMATHS.CGP, was still listed for AQA and Edexcel only in parts-info.json | OCR and OCR MEI added, and its line of text | v210notesbuildtest, which found it |
| README and two documents said things that were not true or are out of date | README's line and docs/exam-boards/OCR-MATHS.md written again; the pull request's own report is replaced by this one | |

![OCR's page](../shots/v210ocrmaths/booklet-ocr.png) ![OCR's percentage points](../shots/v210ocrmaths/points-ocr.png) ![MEI's sample variance](../shots/v210ocrmaths/variance-mei.png)

The same data, 2, 4, 4, 6, with OCR and with OCR MEI:

![OCR](../shots/v210ocrmaths/data-ocr.png) ![OCR MEI](../shots/v210ocrmaths/data-mei.png)

![One value](../shots/v210ocrmaths/one-value-mei.png) ![In French](../shots/v210ocrmaths/one-value-fr.png) ![The card](../shots/v210ocrmaths/card-mei.png)

## The formulae pages

Compared by eye with pages 2 and 3 of H240/02 and H640/02 (June 2025) and with section 5d of both specifications (version 3.1). The same two pages of the papers of 2023, 2024 and 2025 have the same formulae. The test has them typed from the paper, and works out the percentage points itself.

"Must Know" is one text for all boards: both specifications' lists were compared with it.

## Not checked, not there

- OCR's papers were not worked through question by question. The question types were made from AQA's and Edexcel's papers.
- The data sets themselves, and practice for MEI's comprehension paper, are not there.
- Somebody who takes only Further Maths with OCR now sees OCR's A-level formulae page. OCR's Further Maths papers have a formulae booklet of their own, which is not in CG100+.
- The Statistics app is Casio's: it shows σx and sx, and an MEI student has to take sx. The notes say so.
- The languages were not read by a native speaker.

## The installer

parts-info.json has the four boards, so parts.json gets them. The installer's own stand-in lists for its tests (src/ui_plus.rs, src/selftest.rs) still name AQA and Edexcel only for maths. They were not changed: that is another repository.

## Tests

- Four builds without errors: the calculator's, giac, the codemap test, the big one. The core is 1,212,132 bytes. The warnings are on lines this job did not change.
- New: v210ocrmathstest, 161 checks.
- v200subjtest: 413 to 421. Three of its cases said OCR is a board A-level Maths has not; they now say it has.
- gcseboardtest expected two boards in the list, roundhalftest's stand-in for a board had no field for 3 s.f.: both brought up to date.
- Higher baselines, because of what the run counted: crithomefixtest 242, v200onbtest 404, v200dimtest 2064, resetalltest 239.
- v110edexceltest: one recorded picture, the list of boards, taken again because it has two rows more.

No notes came to the inbox. No branches in other repositories.
