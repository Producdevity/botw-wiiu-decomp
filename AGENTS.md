# Agent Contributor Guide

Operational checklist for contributing verified, readable, dual-mode C++20 reconstructions of *The Legend of Zelda: Breath of the Wild* (Wii U USA v208). See [README.md](README.md) for project overview and initial build setup.

## Hard Rules

- **Never commit, push, or print game files, RPX bytes, disassembly, or `.local/` contents.** `.local/` holds private reference inputs (`.local/config.json`, dumps) and generated inspection caches (`.local/work/`); keep `.local/` and `.agents/` untracked.
- **Never edit `config/target.json`, `config/functions.tsv`, `tools/oracle/`, or `.github/` in ordinary decompilation PRs.**
- **Write idiomatic, dual-mode C++20.** Mirror `zeldaret/botw` (`lib/sead/`, `lib/agl/`, `lib/gsys/`, `src/KingSystem/`, `src/Game/`). No inline assembly, pragmas, C-style casts, placeholder names (`var_r31`, `arg0`, `ObjectFields`), or raw disassembly comments.
- **Attribute adapted Switch code.** Keep a one-line header comment citing `zeldaret/botw` or `open-ead/*`, and treat both Switch source and Ghidra pseudocode as references only — resolve every offset, vtable slot, and branch against Wii U v208.
- **Use the contributor's configured Git author.** Never add AI authorship lines or AI-themed branch names.

## 1. Check Setup & Pick Targets

Check `.local/config.json` before asking the user for a game dump path. If missing, run `python3 tools/setup.py --game <path>`.

Prefer completing whole classes or cohesive subsystems over isolated stubs:

```sh
python3 tools/queue.py --named-only --group-by-file --limit 25
python3 tools/queue.py --subsystem KingSystem --named-only --limit 30
```

## 2. Inspect Locally

```sh
python3 tools/inspect_fn.py --ghidra 0x030c48dc
```

Writes `.local/work/fn_XXXXXXXX/disasm.s`, `meta.json` (size, unit, export-annotated callees, indirect calls, Switch path), and optional `decomp.c`. Never paste disassembly or `.local/` contents into code, comments, or PR text.

## 3. Implement Dual-Mode C++20

- Use `botw::be<T>` for struct fields and guest out-pointers, `botw::gptr<T>` for struct pointer fields, and `botw::GuestLocal<T>` for stack locals passed by address to Wii U callees.
- Assert Wii U struct sizes and key offsets with `BOTW_CHECK_SIZE(T, 0xNN)` and `BOTW_CHECK_OFFSET(T, field, 0xNN)`. Use `BOTW_PAD(0xOff, size)` for unknown gaps.
- **Inspect every outgoing call.** Account for all integer, floating-point, pointer, 64-bit, and implicit `this` arguments (including forwarded arguments).
- **Prefer direct C++ calls** when an exported callee has an accessible declaration (check `exported_in` / `symbol` in `meta.json`); keep `botw::abi::call` / `vcall` for un-decompiled or private ABI targets.
- **Preserve float bit patterns** during plain copies (including signalling NaNs) and preserve component access order where source and destination buffers may overlap.
- **Use TU-unique names** for structural NTTP helper types in anonymous namespaces (avoids Linux `clang` + `ld.lld` COMDAT collisions across translation units).
- Register every function with `BOTW_EXPORT(0xADDR, &Class::method)` or `BOTW_EXPORT_OVERLOAD(0xADDR, Sig, &Class::method)`.

## 4. Verification Checklist

Run all gates and confirm 100% pass before publishing:

```sh
clang-format -i path/to/changed.h path/to/changed.cpp
python3 tools/verify.py --file path/to/changed.cpp --iters 2000 --mutate --check-native
python3 tools/style_lint.py --base origin/master
ctest --test-dir build/guest --output-on-failure
```

Requirements:
- **Verify every affected export**, including callers affected by shared header edits; confirm requested and verified address sets match.
- `verify.py`: 0 failures across ≥2,000 fuzzed inputs per function, at least 1 completed (non-faulting) iteration, and instruction coverage ≥75% (`verify.py` rejects lower coverage by default unless explicitly overridden and justified).
- `mutate.py`: report kills, survivors, skipped mutants, and runner errors; require ≥85% kill rate when mutants run, and never claim mutation coverage when 0 mutants ran (`N/A`).
- Both `BOTW_NATIVE_LAYOUT=OFF` and `BOTW_NATIVE_LAYOUT=ON` compile with zero warnings/errors.
- `style_lint.py` (which also runs `progress.py --check`) and `ctest --test-dir build/guest` pass cleanly.

## 5. Prepare Summary / Publication

Keep changes scoped to a coherent class or subsystem. Prepare a concise summary with implemented classes/functions, `python3 tools/progress.py` output, verification/mutation results, and Switch attribution if applicable; commit, push, or open a PR only according to the user's instructions.
