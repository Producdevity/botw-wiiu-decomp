# Architecture

## Directory Layout

- `include/botw/` — Dual-mode runtime primitives (`types.h`, `mem.h`, `abi.h`, `globals.h`).
- `lib/` — Engine libraries (`sead`, `agl`, `gsys`, `EventFlow`, `xlink2`, `hkStubs`), matching `zeldaret/botw` module boundaries.
- `src/KingSystem/` — Core engine (`ksys`) classes.
- `src/Game/` — Game-specific (`uking`) classes (actors, AI, actions, UI).
- `src/runtime/` — Thin ABI binding library (`botw_abi.cpp`) linking candidate units to either `diff_runner` or a static-recompilation host.
- `config/` — Compact binary metadata: `target.json` (SHA-256 & `.text` span), `units.tsv` (6,115 inferred Wii U translation units), and `functions.tsv` (201,784 cataloged functions covering ~98% of `.text`, pre-seeded with high-confidence Switch symbol names). Contributor PRs never edit `config/functions.tsv`, eliminating merge conflicts.
- `tools/oracle/` — C++20 Espresso PowerPC 32-bit VM, Cafe OS RPX loader, 4 GiB sparse COW guest arena, differential test runner (`diff_runner`), and standalone unit test suite (`test_oracle`).

## Dual-Mode Portable Layout (`BOTW_GUEST_LAYOUT` vs `BOTW_NATIVE_LAYOUT`)

Every class is written once in standard C++20:

- `botw::be<T>` wraps big-endian scalar/enum fields in `BOTW_GUEST_LAYOUT` (exact Wii U size/alignment, zero strict-aliasing UB) and aliases to native `T` in `BOTW_NATIVE_LAYOUT`.
- `botw::gptr<T>` stores a 4-byte big-endian guest pointer in `BOTW_GUEST_LAYOUT` (dereferencing into the 4 GiB mapped guest memory base `botw_guest_mem`) and aliases to native `T*` in `BOTW_NATIVE_LAYOUT`.
- `botw::GuestLocal<T>` allocates escaping stack objects on the guest stack (`botw_guest_sp`) in `BOTW_GUEST_LAYOUT` and on the host stack in `BOTW_NATIVE_LAYOUT`.
- `BOTW_CHECK_SIZE` and `BOTW_CHECK_OFFSET` statically enforce exact Wii U byte layout in guest mode while remaining portable in native mode.

## ABI Registration & Callee Bridging

`BOTW_EXPORT(0xADDR, &Class::method)` uses C++20 template introspection to generate a PPC32 EABI trampoline (`r3..r10`, `f1..f8`, `this`, `T&`, `void`/`bool`/`u32`/`u64`/`f32`/`f64`/pointer returns) and export the function from `libbotw_decomp`.

- Calls to **already-decompiled** functions are written as normal C++ calls; `diff_runner` automatically follows exported addresses inside the PPC VM.
- Calls to **not-yet-decompiled** functions use `botw::abi::call<Ret>(0xADDR, args...)` or `botw::abi::vcall<Ret>(this, vtbl, slot, args...)`, which both the PPC VM and candidate C++ intercept with identical seeded mock returns and verify argument-for-argument.
