# 18 Fast builds

What makes CG100+ and installer builds slow, what is set up against it, and what to type. Written 27 December 2026.

**Where the CG100+ part is:** local branch `build-cache`, not pushed. A folder has it once that branch is merged into its own. The installer part works in every folder already.

## Why it was slow

1. **Too much at once.** This was the biggest cause. The Mac has 8 CPUs, and over 100 test programs and several builds ran together. Each one then takes many times longer, and tests run out of time.
2. **Every folder started from nothing.** The last step of a build (the link) kept its work only inside its own folder.
3. **Packing was done again every time**, even when nothing had changed.
4. **Two separate compiler caches**, because `env.sh` changes what `~` means.
5. **Tests compiled their own programs every run**, with no cache.

## CG100+: what to type

The same commands as before, from the top of your folder:

```bash
./build.sh cgos
```

```bash
cgos/sim/build.sh
```

Nothing has to be switched on. If a build says "waiting", another build is running and yours starts by itself after it.

| Setting | What it does |
| --- | --- |
| `CG_JOBS=2 ./build.sh cgos` | Use at most 2 CPUs |
| `CG_CPUS=6` | All builds and tests together use at most 6 (normally 8) |
| `CG_SUITES=1` | One test at a time (normally 3) |
| `CG_NO_CACHE=1` | Don't use the shared cache for packing and linking |
| `CG_NO_CCACHE=1` | Tests compile without the cache |

See what is stored:

```bash
python3 tools/cgcache.py stat
```

The cache is in `~/Library/Caches/cg100`, and the compiler's is in `~/Library/Caches/ccache`. Both can be deleted at any time: the next build is only slower.

The limit of 8 counts only folders that have this branch. An older folder doesn't know about it.

## The installer: what to type

Open a **new** Terminal window. Don't load `env.sh` in it: that hides the cache settings.

To try a change (about 30 seconds after a small change):

```bash
cargo build --profile quick --features storage-875
```

The app is then `target/quick/casio-unlocked`. It's only for trying things on the Mac.

To make the app that is given to people or used on a calculator, build it the normal way. Its settings are unchanged:

```bash
cargo build --release --features storage-875
```

The release build's last step can't be cached, so it stays slow. The libraries before it are cached.

What was installed: `~/.local/bin/sccache` (a compiler cache for Rust) and the settings file `~/.cargo/config.toml`. All Rust builds of this user use them. To undo it, delete that settings file.

## What was measured

On a busy Mac, so other days differ.

| What | Before | Now |
| --- | --- | --- |
| Main app, built again from nothing in the same folder | 1476 s | 122 s |
| Main app in a brand-new folder | not timed | 418 s |
| eActivity in a new folder | 912 s | 144 s |
| Programs of `castest`, compiled again | 207 s | 12 s |
| `inflate64test`, run again | 99 s | 11 s |
| Installer after a small change | not timed (full build: about 12 minutes) | 25 to 31 s |

The main app, `CGOS.g3a`, differed only in its time stamp and checksum (4 bytes). `CGEACT.CGP` was the same byte for byte. `EACT.g3a` differed only in its time stamp and checksum.

## Good to know when changing this

- `tools/cgcache.py` has the cache, the places and the limit. `tools/cc/gcc` is the compiler that tests get.
- ccache can't keep "compile and link in one command", so `tools/cc/gcc` does it in two steps.
- ccache checks the compiler with `--version`. With `-v` the wrapper in `.work/cc` fails, and then nothing is cached and nothing says so.
- The add-in's build runs a simulator build inside itself. That one must not wait for a place, or both wait for ever (this happened on 27 December). `inside()` in `tools/cgcache.py` looks after it.
- Don't edit `build.sh`, `tools/` or `lib/` in a folder while it builds.
- sccache can't keep final programs, only libraries. That is why the quick profile exists.
