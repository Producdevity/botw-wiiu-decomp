# Breath of the Wild — Wii U (USA v208) Decompilation

[![CI](https://github.com/Producdevity/botw-wiiu-decomp/actions/workflows/ci.yml/badge.svg?branch=master)](https://github.com/Producdevity/botw-wiiu-decomp/actions/workflows/ci.yml)
[![Decompilation Progress](https://raw.githubusercontent.com/Producdevity/botw-wiiu-decomp/progress/progress.svg)](https://raw.githubusercontent.com/Producdevity/botw-wiiu-decomp/blob/progress/progress.json)
[![Decompilation Progress (functions)](https://raw.githubusercontent.com/Producdevity/botw-wiiu-decomp/progress/fn-progress.svg)](https://raw.githubusercontent.com/Producdevity/botw-wiiu-decomp/blob/progress/progress.json)

[![Decompilation coverage map](https://raw.githubusercontent.com/Producdevity/botw-wiiu-decomp/progress/progress-map.svg)](https://raw.githubusercontent.com/Producdevity/botw-wiiu-decomp/blob/progress/progress.json)

C++20 decompilation of **The Legend of Zelda: Breath of the Wild** for **Wii U (USA v208)**.

Progress is tracked primarily by `.text` bytes registered in `src/` and `lib/` (out of 37.0 MB in `U-King.rpx`), since function counts alone are skewed by tiny wrappers. In the map above, green is registered in source, blue is named, and dark gray is remaining.

## How it works

This is **not** a Green Hills byte-matching decomp (the earlier GHS 5.3.22 attempt is preserved on [`legacy-ghs-matching`](https://github.com/Producdevity/botw-wiiu-decomp/tree/legacy-ghs-matching)). Correctness is checked by **differential execution** against a local `U-King.rpx` via `tools/oracle/` and `tools/verify.py` (see [docs/verification.md](docs/verification.md)):

- **Public CI** builds both layouts, runs oracle unit tests, and checks `style_lint.py` / `progress.py --check` with zero game files.
- **Differential verification & mutation testing** run locally against the contributor's own `U-King.rpx` (or via opt-in self-hosted runners; fork PRs do not run automatic self-hosted RPX verification).

The codebase mirrors [zeldaret/botw](https://github.com/zeldaret/botw) (`lib/sead/`, `lib/agl/`, `lib/gsys/`, `src/KingSystem/`, `src/Game/`; see [CREDITS.md](CREDITS.md)) and builds in two modes (`include/botw/mem.h`):

- `BOTW_GUEST_LAYOUT` (`BOTW_NATIVE_LAYOUT=OFF`): 32-bit big-endian Wii U layout (`be<T>`, `gptr<T>`), exercised by the differential runner and compatible with static-recompilation hosts.
- `BOTW_NATIVE_LAYOUT=ON`: 64-bit little-endian C++20 compilation target (`be<T>` → `T`, `gptr<T>` → `T*`).

## Building and verifying locally

Needs CMake 3.22+, Ninja, Clang (or GCC) with C++20, `zlib`, `clang-format`, and Python 3.10+. Optional inspection helpers: `llvm-mc` / `llvm-objdump` and Ghidra (`analyzeHeadless` on `PATH`).

```sh
# Build both layouts and run oracle unit tests (no game files needed)
cmake -B build/guest -G Ninja -DBOTW_NATIVE_LAYOUT=OFF && cmake --build build/guest
ctest --test-dir build/guest --output-on-failure
cmake -B build/native -G Ninja -DBOTW_NATIVE_LAYOUT=ON && cmake --build build/native

# Point setup at your USA v208 dump folder, .wua, or U-King.rpx
python3 tools/setup.py --game /path/to/dump-or-U-King.rpx

# Inspect a function or batch (optionally caching Ghidra C pseudocode)
python3 tools/inspect_fn.py --ghidra 0x030c48dc

# Run differential verification (+ mutation tests on a file)
python3 tools/verify.py --file lib/sead/src/random/seadRandom.cpp --mutate --check-native

# Check progress or list open classes
python3 tools/progress.py
python3 tools/queue.py --named-only --group-by-file --limit 25
```

### Prioritizing shared functions

With a local RPX, use `python3 tools/queue.py --by-callers --min-size 400` to rank by distinct open callers. Analyze open targets together with `--impact 0x03223bd8 unit_03776e24 --json`. Use `python3 tools/queue.py --impact-since HEAD --json` to review new exports, including untracked files.

`callers_to_reverify` lists existing exports. `follow_up` lists open callers whose remaining known direct callees are all in the batch. These estimates omit indirect calls, conditional branches and targets outside the catalog. Caller bytes do not count toward progress.

## Contributing

See [AGENTS.md](AGENTS.md) for the contributor and coding-agent workflow.

## Docs

- [Dual-mode layout & ABI](docs/architecture.md)
- [Differential verification & mutation testing](docs/verification.md)
- [Porting from `zeldaret/botw`](docs/porting-from-switch.md)
- [Credits & attribution](CREDITS.md)

## Legal

This repo contains only original tooling, reconstructed source code, and address tables. No Nintendo game files, machine code, SDK headers, compiler binaries, or disassembly are included. Not affiliated with Nintendo.
