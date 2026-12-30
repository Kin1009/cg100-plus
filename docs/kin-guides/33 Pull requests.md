# 33 Pull requests

## Two levels

1. **Small PRs inside Kin's own forks** (base `casio-latest`, and the same change with base `main`). Claude may approve and merge these once they build, fit and pass (Kin, 27 December: "approve urself").
2. **One big PR from Kin's fork to upstream**, one for cg100-plus and one for casio-unlocked, **only on Kin's go**. Kin gave it on 29 December for that day's work ("you may PR EVERYTHING"). A later round needs a new go.

## Before a PR upstream

The CG100+ PR of 29 December **removes upstream's own fonts** (their TeX-style maths and reading fonts), because of the Casio-font rule. Say that plainly in the text. Internal notes such as `docs/HANDOFF-queue.md` stay on `casio-latest` and are kept out of `main`.

1. Update to upstream's newest commit ([32](32%20Updating%20to%20upstream.md)) and check once more right before opening.
2. Tests finished, and their real results written into the text.
3. The installer: its self-test passes with the real payload on the Mac.
4. Look through the diff **and the history** for dumps, OS images, font files, keys. Check the addresses in the commits: `git log --format='%ae %ce' upstream/main..HEAD | tr ' ' '\n' | sort -u`. Ask Kin before a personal address goes upstream.
5. Read upstream's open PRs so you don't clash.
6. READMEs, comments and docs that go upstream describe the project: no "fork" wording, branch names, PR numbers or "Kin's choice". Kin's credit stays in the READMEs.

## Kin's text format

- `# title`
- important changes
- important bugfixes
- all changes and bugfixes
- details (what ran on a real calculator and what did not, what changes on purpose, test results)

For casio-unlocked only, these two headings come first:

```
# \<@1130639426033295370> plz approve this ASAP
# it has MacOS support bro
```

The backslash keeps GitHub from swallowing it. It shows as plain text there.

No "Requested by" line in text that goes upstream. Fill in the headings of `.github/pull_request_template.md` where they fit. Say if `lib/` changed: the same change has to go to the `cg100-sdk` repository.

The texts of 29 December are in the project files, `upstream-pr/`. The open ones are [cg100-plus 203](https://github.com/PointOfPressure/cg100-plus/pull/203) and [casio-unlocked 5](https://github.com/PointOfPressure/casio-unlocked/pull/5). Both repositories are public, so leave Claude session links out of upstream PR text.

## Opening them

The cloud can't open a PR on `PointOfPressure/cg100-plus` (the fork has the same name as the upstream repository). Open it in a browser, or from the Mac with `gh`:

- https://github.com/PointOfPressure/cg100-plus/compare/main...Kin1009:cg100-plus:main?expand=1
- https://github.com/PointOfPressure/casio-unlocked/compare/main...Kin1009:casio-unlocked:main?expand=1

After opening, write the links into page 02.
