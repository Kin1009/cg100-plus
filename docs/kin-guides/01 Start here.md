# 01 Start here: how work is done

Written 29 December 2026 for a new person or a new Claude who has never seen the chat. **This is the first page. Start reading here**, then 02 (where we are now), then whichever of these you need.

| Page | For |
| --- | --- |
| [02 Where we are now](02%20Where%20we%20are%20now.md) | Today's commits and what is still moving. Update it, don't add a new status page |
| [31 Setting up](31%20Setting%20up.md) | The repos and branches, the Mac, the cloud, building, tests, the emulator |
| [32 Updating to upstream's latest commit](32%20Updating%20to%20upstream.md) | **The job that comes back most often** |
| [33 Pull requests](33%20Pull%20requests.md) | Small ones in Kin's forks, the big ones to upstream, the text format |
| [34 The installer and the calculator](34%20Installer%20and%20calculator.md) | Packing, self-test, flashing, recovery, what only Kin may do |
| [35 What was built](35%20What%20was%20built.md) | Each feature, where its code is, what has never run on a calculator, open problems |
| [30 Where everything is](30%20Where%20everything%20is.md) | Folders on the Mac, where things are in the code, backups |

## What the project is

- **CG100+**: an add-in for the Casio fx-CG100 and Graph Math+ that redraws Casio's system and adds maths help, apps and more. It is `CGOS.g3a` plus part files (`.CG*.CGP`) from the same build. It is never written into flash (that was dropped on 26 December).
- **eActivity**: a second add-in, `EACT.g3a` plus `.CGEACT.CGP`, built from the same code.
- **Casio Unlocked**: the computer app that installs the add-in menu and CG100+, and writes the calculator's OS. A separate repository.
- **Upstream** is PointOfPressure. **Kin's version** is in the forks under `Kin1009`.

## The life of one task

1. Kin asks in plain words. Read it for the goal. If it can be read two ways, pick the likely one and say so.
2. Read this folder, then `AGENTS.md` and `docs/PLAN.md` in the repository.
3. Fetch both remotes. Branch from the newest `casio-latest`.
4. Make the smallest change that works ([03 How to code](03%20How%20to%20code.md), [07 Styling](07%20Styling%20rules.md)). Anything added to a Casio screen is hidden behind `os_extras`, so with the + off the screens stay Casio's.
5. Look at it in the simulator, in Light and Femboy Dark. **All letters are Casio's** (`os_text` or `readtext.h`). Pictures shown to Kin use Casio's real font, never the stand-in.
6. Run the tests the change touches. The full run once, at the end.
7. PR into `casio-latest`, and the same thing as a small PR into the fork's `main` ([33](33%20Pull%20requests.md)).
8. Tell Kin what was tested and what was not. "It built", "simulator", "emulator" and "calculator" are four different things.
9. Write down what you learned: a page here, or a section of one.

## Kin's standing rules

- **Only Kin runs anything against the calculator.** Never flash, copy to it or eject it without Kin's yes for that exact step.
- Never share, upload or commit dumps, OS images, Casio fonts, `payload/`, passwords or keys. Don't open `/Volumes/Code/API-KEYS.txt`.
- Read this folder before working, and add to it while you work.
- Show progress: what was found, what was decided, what was tried and dropped. Attach pictures and test results.
- Never force push. Never `git reset --hard` or `git clean` someone's work.
- On 29 December, 07:02, Kin said "autoapprove everything": downloads, pushes, merges and choices inside the project's work go ahead. **Kin alone flashes the calculator.** A new session should not take this as covering anything outside the project, and a Mac safety check may still need Kin to type a yes in that same thread.
- Kin finds gradient colours ugly on the calculator. Themes use flat colours.
- When Kin links reference screens, they decide the look, not only the behaviour.
- One task per chat, to save usage. Sonnet for clear work with tests, Opus for the installer, OS writes, bytecode, new engines, unknown bugs and room in the core.
