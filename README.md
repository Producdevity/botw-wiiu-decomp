# Breath of the Wild — Wii U (USA v208) Decompilation

[![CI](https://github.com/Producdevity/botw-wiiu-decomp/actions/workflows/ci.yml/badge.svg?branch=master)](https://github.com/Producdevity/botw-wiiu-decomp/actions/workflows/ci.yml)
[![Decompilation Progress](https://raw.githubusercontent.com/Producdevity/botw-wiiu-decomp/progress/progress.svg)](https://github.com/Producdevity/botw-wiiu-decomp/blob/progress/progress.json)
[![Decompilation Progress (functions)](https://raw.githubusercontent.com/Producdevity/botw-wiiu-decomp/progress/fn-progress.svg)](https://github.com/Producdevity/botw-wiiu-decomp/blob/progress/progress.json)

[![Decompilation coverage map](https://raw.githubusercontent.com/Producdevity/botw-wiiu-decomp/progress/progress-map.svg)](https://github.com/Producdevity/botw-wiiu-decomp/blob/progress/progress.json)

C++20 decompilation of **The Legend of Zelda: Breath of the Wild** for **Wii U (USA v208)**.

The map tiles the `.text` section of `U-King.rpx` (37.0 MB) into 1 MiB regions split by inferred source unit. Green is decompiled and verified, blue is named, and dark gray is everything remaining.

## How it works

This is **not** a Green Hills byte-matching decomp. The earlier GHS 5.3.22 matching attempt is kept on [`legacy-ghs-matching`](https://github.com/Producdevity/botw-wiiu-decomp/tree/legacy-ghs-matching) if you want to look at it, but fighting GHS register allocation does not scale on a 37 MB binary.

Instead, every function is verified by **differential execution** against the original PowerPC code in your local `U-King.rpx` (`tools/oracle/` + `tools/verify.py`). The runner feeds thousands of edge-case and random inputs to both the PPC32 VM and the compiled C++ code side-by-side and checks return values, external call traces, fault parity, dirty guest memory byte-for-byte, instruction coverage, and mutation kill rate (`tools/mutate.py`).

The codebase follows the [zeldaret/botw](https://github.com/zeldaret/botw) layout (`lib/sead/`, `lib/agl/`, `lib/gsys/`, `src/KingSystem/`, `src/Game/`); see [CREDITS.md](CREDITS.md). Every struct and function builds in two modes (`include/botw/mem.h`):

- `BOTW_GUEST_LAYOUT` (`BOTW_NATIVE_LAYOUT=OFF`): 32-bit big-endian Wii U layout using `be<T>` and `gptr<T>`, used for differential verification and drop-in use inside static-recompilation hosts.
- `BOTW_NATIVE_LAYOUT=ON`: plain 64-bit little-endian C++20 where `be<T>` is `T` and `gptr<T>` is `T*`.

## Building and verifying locally

Needs CMake 3.22+, Ninja, Clang (or GCC) with C++20, `zlib`, `clang-format`, and Python 3.10+.

```sh
# Build both layouts and run oracle unit tests (no game files needed)
cmake -B build/guest -G Ninja -DBOTW_NATIVE_LAYOUT=OFF && cmake --build build/guest
ctest --test-dir build/guest --output-on-failure
cmake -B build/native -G Ninja -DBOTW_NATIVE_LAYOUT=ON && cmake --build build/native

# Point setup at your USA v208 dump folder, .wua, or U-King.rpx
python3 tools/setup.py --game /path/to/dump-or-U-King.rpx

# Run differential verification (+ mutation tests on a file)
python3 tools/verify.py --file lib/sead/src/random/seadRandom.cpp --mutate --check-native

# Check progress or list open classes
python3 tools/progress.py
python3 tools/queue.py --named-only --group-by-file --limit 25
```

## Contributing with an agent

Point your coding agent at [AGENTS.md](AGENTS.md):

> Read `AGENTS.md` and decompile a verified class or subsystem in `botw-wiiu-decomp`. Ask for my USA v208 dump path if `.local/config.json` is not set up.

## Docs

- [Dual-mode layout & ABI](docs/architecture.md)
- [Differential verification & mutation testing](docs/verification.md)
- [Porting from `zeldaret/botw`](docs/porting-from-switch.md)
- [Credits & attribution](CREDITS.md)

## Legal

This repo contains only original tooling, reconstructed source code, and address tables. No Nintendo game files, machine code, SDK headers, compiler binaries, or disassembly are included. Not affiliated with Nintendo.
