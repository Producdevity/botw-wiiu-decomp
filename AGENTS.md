# Agent Contributor Guide

You are contributing verified, readable, portable C++20 reconstructions of *The Legend of Zelda: Breath of the Wild* (Wii U USA v208).

Correctness is verified **deterministically by differential execution** against the contributor's local `U-King.rpx` (Espresso PPC32 oracle, dirty-memory diffing, callee call-log matching, instruction coverage, and automated mutation testing) — not by GHS byte-matching. Code must compile cleanly in **both** Wii U 32-bit big-endian layout (`BOTW_GUEST_LAYOUT`) and native 64-bit little-endian layout (`BOTW_NATIVE_LAYOUT`).

## Hard Rules

- **Never commit, push, or print game files, RPX bytes, disassembly, or `.local/` contents.** Everything under `.local/` and `.agents/` stays private.
- **Never edit `config/target.json`, `config/functions.tsv`, `tools/oracle/`, or `.github/` in ordinary decompilation PRs.**
- **Write idiomatic, maintainable C++20.** Mirror the `zeldaret/botw` directory and class hierarchy (`lib/sead/`, `src/KingSystem/`, `src/Game/`). No inline assembly, pragmas, C-style casts, placeholder names (`var_r31`, `arg0`, `ObjectFields`), or raw disassembly comments.
- **Attribute adapted Switch code.** When adapting a class or function from `zeldaret/botw` or `open-ead/*`, keep a one-line header comment citing the source and verify every behavior against Wii U v208 (32-bit BE offsets, GHS vtable slots, and v208 logic can differ from Switch 1.5.0).
- **Use the contributor's configured Git author.** Never add AI authorship lines or AI-themed branch names.

## 1. Local Setup (once per machine)

Ask the user for their legally dumped Wii U USA v208 path (decrypted dump folder, `.wua` archive, or raw `U-King.rpx`), and optionally a local `zeldaret/botw` checkout:

```sh
python3 tools/setup.py --game /path/to/dump-or-game.wua
cmake -B build/guest -G Ninja -DBOTW_NATIVE_LAYOUT=OFF && cmake --build build/guest
ctest --test-dir build/guest --output-on-failure
```

## 2. Pick a Target Unit or Class

Prefer completing whole classes or cohesive subsystems rather than isolated anonymous stubs:

```sh
python3 tools/queue.py --named-only --group-by-file --limit 25
python3 tools/queue.py --subsystem KingSystem --named-only --limit 30
```

## 3. Inspect Locally (Private)

```sh
python3 tools/inspect_fn.py 0x030c48dc
```

This writes `.local/work/fn_XXXXXXXX/disasm.s` and `meta.json` (size, unit, direct callees, and matching Switch path if configured). Treat `.local/` as read-only reference data; never paste disassembly into code, comments, or PR descriptions.

## 4. Implement Dual-Mode C++20

Place headers and sources in their canonical module path (`lib/sead/`, `src/KingSystem/`, `src/Game/`):

- Use `botw::be<T>` for struct fields and guest out-pointers (`be<u32>`, `be<f32>`, `be<bool>`, etc.).
- Use `botw::gptr<T>` for pointer fields inside structs (exact 4-byte Wii U size; compiles to `T*` in `BOTW_NATIVE_LAYOUT`).
- Use `botw::GuestLocal<T>` for stack locals whose address is passed to external Wii U callees.
- Assert Wii U struct sizes and key offsets with `BOTW_CHECK_SIZE(T, 0xNN)` and `BOTW_CHECK_OFFSET(T, field, 0xNN)`. Use `BOTW_PAD(0xOff, size)` for unknown gaps.
- Call already-decompiled functions as normal C++ (the oracle follows exported callees automatically). Call not-yet-decompiled functions with `botw::abi::call<Ret>(0xADDR, args...)` or `botw::abi::vcall<Ret>(this, vtbl_addr, slot, args...)`.
- Register every implemented function at its Wii U address with `BOTW_EXPORT(0xADDR, &Class::method)` (or `BOTW_EXPORT_OVERLOAD(0xADDR, Sig, &Class::method)`).

## 5. Verify Before Opening a PR

Run all three gates and require 100% pass:

```sh
clang-format -i path/to/changed.h path/to/changed.cpp
python3 tools/verify.py --file path/to/changed.cpp --iters 2000 --mutate --check-native
python3 tools/style_lint.py --base origin/master
```

Requirements for acceptance:
- `verify.py`: 0 failures across ≥2,000 fuzzed inputs per function, instruction coverage ≥75% (explain any genuinely unreachable error/assert paths in the PR description), mutation kill rate ≥85%.
- Both `BOTW_NATIVE_LAYOUT=OFF` and `BOTW_NATIVE_LAYOUT=ON` compile with zero warnings/errors.
- `style_lint.py` and `progress.py --check` pass cleanly.
- `ctest --test-dir build/guest` passes.

## 6. Open a Focused PR

Keep PRs scoped to a coherent class or subsystem. Include:
- Summary of classes/functions implemented and output of `python3 tools/progress.py`.
- Verification output summary (`verify.py` pass count, coverage, mutation score).
- Attribution note if adapted from `zeldaret/botw` or `open-ead/*`.
