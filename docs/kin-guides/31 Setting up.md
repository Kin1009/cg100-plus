# 31 Setting up: repos, the Mac, the cloud, building and testing

Checked against the scripts and Kin's Mac on 29 December 2026.

## Repositories and branches

| Repository | What | Branches that matter |
| --- | --- | --- |
| `Kin1009/cg100-plus` (public fork) | CG100+ and eActivity | `casio-latest` = the full version, work goes here. `main` = what goes upstream. `cg100-guides` = a copy of this folder in `docs/kin-guides/` |
| `Kin1009/casio-unlocked` (public fork) | The installer | `main`. `upstream-2.0.4` = the merge with upstream 2.0.4 and the newest installer work (see 02) |
| `Kin1009/eActivity-Reimagined` | Notes as `.g4e` pages | `master` |
| `Kin1009/CG100P-Modded` | A copy of the older modded snapshot | `cg100p-modded-mega`. Not meant for upstream |
| `PointOfPressure/cg100-plus`, `PointOfPressure/casio-unlocked` | Upstream | `main` |

Kin's forks are public: everything pushed there can be read by anyone.

## The Mac

- Everything is in `/Volumes/Code` (an external drive). The main checkout is `/Volumes/Code/cg100-plus`, on `casio-latest`.
- **Remote names on the Mac: `origin` is upstream, `kin` is Kin's fork.** In a cloud clone, `origin` is Kin's fork.
- Get the newest work before starting:

```bash
cd /Volumes/Code/cg100-plus
git fetch kin && git fetch origin
git status --short          # must be empty before the next line
git merge --ff-only kin/casio-latest
```

- Load the settings in every new Terminal window: `source /Volumes/Code/cg100-plus/.work/env.sh`. It sets the toolchain, the OS image for the simulator (`CG100_OS`) and **a different `HOME`**, so write `~/...` in full after it, not `~`.
- Builds and tests share 8 CPUs through `tools/cgcache.py` ([18 Fast builds](18%20Fast%20builds.md)). Don't run a build and two full test runs at once.
- The installer's build folders are under `/Volumes/Code/casio-builds/os220-875/`. It holds Casio's OS: private.
- `/Volumes/Code/casio-unlocked` is a worktree whose repository is outside `/Volumes/Code`. Don't build the installer there. Use `installer-204` (see 34).
- `git worktree list` may call folders "prunable" when it runs inside a sandbox that sees other paths. **Don't run `git worktree prune`.**

## The cloud (Linux)

```bash
git clone https://github.com/Kin1009/cg100-plus && cd cg100-plus
git checkout casio-latest
git remote add upstream https://github.com/PointOfPressure/cg100-plus
apt-get update && apt-get install -y p7zip-full ccache libpng-dev
pip install sympy numpy pillow
tools/get-toolchain.sh                      # ~/.local/share/cg100-toolchain, checked by SHA-256
python3 cgos/sim/standin.py cgos/sim/build/standin.bin
export CG100_OS=$PWD/cgos/sim/build/standin.bin
```

Without 7z the core comes out 5 to 10 KB bigger.

## Building (Mac and cloud)

```bash
./build.sh cgos          # cgos/CGOS.g3a and its parts
./build.sh eactivity     # eactivity/EACT.g3a and .CGEACT.CGP
cgos/sim/build.sh        # the PC simulator, cgos/sim/build/sim
```

- The compiler cache (`ccache`) and the shared pack/link cache are on by themselves. `python3 tools/cgcache.py stat` shows them. `CG_NO_CACHE=1`, `CG_NO_CCACHE=1`, `CG_CLEAN=1` turn things off or start again.
- The core, `CGOS.g3a`, must stay under 2,097,152 bytes. A new big feature goes in a part (`docs/ARCHITECTURE.md`, "how to add one").
- Parts are hidden files: a shell glob needs `.CG*.CGP`. `CG*.CGP` misses them.
- A part moved in `cgos/CMakeLists.txt` also goes in `eactivity/CMakeLists.txt`, which has its own lists.
- **Core and parts must come from the same build.**

## Tests

On Linux:

```bash
cgos/tests/run.sh --touched            # with the OS image and frames: what the change needs
cgos/tests/run.sh --public             # without them, as GitHub runs it
cgos/tests/run.sh --public cqtest      # one set
CG_CPUS=12 CG_SUITES=6 python3 cgos/tests/public.py run SET... --in-place --out /tmp/x.json   # faster, in a separate worktree
```

On the Mac `run.sh` lacks Linux tools (`flock`, `nproc`, `timeout`). Use:

```bash
source /Volumes/Code/cg100-plus/.work/env.sh
cd /Volumes/Code/cg100-plus/cgos/tests
python3 public.py run searchtest cqtest --in-place --out /Volumes/Code/cg100-plus/.work/result.json
```

- `public.txt` is what a run without Casio's files reaches, `baseline.txt` what a full run reaches. They only go up. Never edit them to hide a failure.
- A run on a 4-CPU cloud machine takes over an hour. A PR into `casio-latest` runs all sets on GitHub in minutes and says what got worse.
- A red set: run it on your branch, on the branch without your change, and on upstream, with the same image. That says whose it is.
- Test runs rewrite pictures inside `cgos/tests`. Name files in `git add`.
- Sets already red before the last merge are listed in `docs/HANDOFF-queue.md`.

## The emulator (Casio's OS, no calculator)

- **On the Mac:** the driver and images are in `/Volumes/Code/casio-builds/brick-study-20261223/reserved-region/`. They hold Casio's OS: private, leave them as they are. The steps are in [13](13%20Porting%20to%20the%20newest%20upstream.md), "The emulator check". The sets that need it are those named in `cgos/tests/groups.txt`, for example `partstest.py`.
- **In the cloud:** [23 Apps on the 875](23%20Apps%20on%20the%20875%20and%20testing%20them.md) has the emulator, the patch and the traps. It needs a private flash image.
- The emulator does not show the screen light, the real keyboard, a cable or real flash. Its key times and idle use are good for comparing two builds, not as real times.

### The emulator in the cloud (works since 30 December)

Everything here is private and stays in a folder outside the repositories.

1. Take the emulator's Go source from the Mac folder above (stage the files), and install Go.
2. Make a flash image from Kin's dump: OS 02.20, pressure's loader hooks, then `tools/make-storage-patch.py 142 119` for 15 MB of storage. Without the patch the part files don't fit (error -4). Without the hooks TOOLS does nothing.
3. Set `CG_EMU_GO` (source), `CG_V101_FLASH` (image), `CU_MPM` (menu file), `CG_EMU_STORE` (a folder for kept states), `CG100_OS` (the first 11,927,552 bytes of the dump), `CG_TOOLCHAIN`.
4. Start a set through the Mac's `run.py SUITE`, two sets at a time. partstest takes about 13 minutes, the others 2 to 6.
5. To know whether a red check is ours, run the same set on a second folder with pressure's newest commit. For the see-through bar, build once more with `settings_default_topbar = 0`.

## Pictures with Casio's font

`scripts/screenshot.py` takes pictures from the simulator. With `CG100_OS` pointing at a real 2.20 image they have Casio's letters. In the cloud, the first 11,927,552 bytes of Kin's own dump in the project files work as that image. Keep it on the machine: never in git or a PR.
