# Breath of the Wild — Wii U (USA v208) Decompilation

[![CI](https://github.com/Producdevity/botw-wiiu-decomp/actions/workflows/ci.yml/badge.svg?branch=master)](https://github.com/Producdevity/botw-wiiu-decomp/actions/workflows/ci.yml)
[![Decompiled](https://raw.githubusercontent.com/Producdevity/botw-wiiu-decomp/progress/progress.svg)](https://github.com/Producdevity/botw-wiiu-decomp/blob/progress/progress.json)

Portable, readable C++20 decompilation of **The Legend of Zelda: Breath of the Wild (Wii U, USA v208)**.

## Design

- **Clean, maintainable codebase** structured to mirror [zeldaret/botw](https://github.com/zeldaret/botw) (`lib/sead/`, `lib/agl/`, `lib/gsys/`, `src/KingSystem/`, `src/Game/`) with maintainer permission and attribution (see [CREDITS.md](CREDITS.md)).
- **Dual-mode portable layouts** (`include/botw/mem.h`): every struct and function compiles in **both**:
  - `BOTW_GUEST_LAYOUT` (32-bit big-endian Wii U layout via `be<T>` / `gptr<T>`) for differential verification and drop-in execution inside static-recompilation hosts like BotW-Native; and
  - `BOTW_NATIVE_LAYOUT` (standard 64-bit little-endian C++20 where `be<T> = T` and `gptr<T> = T*`).
- **Deterministic differential verification** (`tools/oracle/` + `tools/verify.py`): instead of fighting proprietary Green Hills compiler register allocation, every function is executed side-by-side against the original PowerPC Espresso machine code from the contributor's local `U-King.rpx` across thousands of edge-case and fuzzed inputs—checking return values, hardware-tracked dirty guest memory byte-for-byte, external call targets/arguments, instruction coverage, and automated mutation testing (`tools/mutate.py`).

> **Archive note:** The earlier GHS 5.3.22 byte-matching experiment is preserved intact on branch [`legacy-ghs-matching`](https://github.com/Producdevity/botw-wiiu-decomp/tree/legacy-ghs-matching).

## Quickstart

Requires CMake 3.22+, Ninja, Clang (or GCC) with C++20, `zlib`, `clang-format`, and Python 3.10+.

```sh
# 1. Build both layouts and run self-contained oracle unit tests (no game files required)
cmake -B build/guest -G Ninja -DBOTW_NATIVE_LAYOUT=OFF && cmake --build build/guest
ctest --test-dir build/guest --output-on-failure
cmake -B build/native -G Ninja -DBOTW_NATIVE_LAYOUT=ON && cmake --build build/native

# 2. Point setup at your own Wii U USA v208 dump, .wua, or U-King.rpx
python3 tools/setup.py --game /path/to/dump-or-U-King.rpx

# 3. Verify all decompiled functions (+ automated mutation testing)
python3 tools/verify.py --mutate --check-native

# 4. Check progress or browse open classes/functions
python3 tools/progress.py
python3 tools/queue.py --named-only --group-by-file --limit 25
```

## Contributing with an AI Agent

Point your coding agent at [AGENTS.md](AGENTS.md):

> Read `AGENTS.md` and contribute a verified class or subsystem to `botw-wiiu-decomp`. Ask for my USA v208 dump path if `.local/config.json` is not configured.

## Documentation

- [Architecture (Dual-Mode Layout & ABI)](docs/architecture.md)
- [Verification (Differential Oracle, Coverage & Mutation Testing)](docs/verification.md)
- [Porting from `zeldaret/botw` (Switch → Wii U)](docs/porting-from-switch.md)
- [Credits & Attribution](CREDITS.md)

## Legal

Only original tooling, clean-room/attributed reconstructions, and address metadata belong in this repository. No Nintendo game files, machine code, SDK headers, compiler binaries, or disassembly are distributed. Not affiliated with Nintendo.
