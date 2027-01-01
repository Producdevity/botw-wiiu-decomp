# Verification

## Local & Self-Hosted Differential Verification

1. **RPX validation:** `diff_runner` loads the contributor's local `U-King.rpx`, verifies its SHA-256 against `config/target.json`, decompresses `SHF_RPL_ZLIB` sections, and applies Cafe OS relocations.
2. **4 GiB Sparse Copy-on-Write Guest Arena:** Both the PPC32 oracle (`Arena A`) and the compiled candidate C++ shared library (`Arena B`) run on independent 4 GiB `mmap(PROT_NONE)` virtual arenas with RPX `.rodata`/`.data`/`.bss`, guest stack, and fuzzed pointer-rich heap pages mapped. First write to any writable host page traps into an async-signal-safe COW handler; invalid accesses trap cleanly as faults.
3. **Side-by-side execution:** For each exported function, `diff_runner` runs N iterations (default 2,000, covering edge cases like `0`, `1`, `-1`, `INT32_MIN/MAX`, `NULL`, zeroed/0xFF structs, NaN/Inf, and pointer-rich random object graphs) and requires exact agreement on:
   - Fault parity (both succeed or both fault; functions with 0 completed non-faulting iterations are rejected);
   - External call log (exact sequence of callee targets, candidate-supplied GPR/FPR arguments, and minimum GPR/FPR counts against known exported signatures);
   - Return value (`r3`, `r3:r4`, or `f1`);
   - Every modified byte across all dirty writable guest pages (excluding callee-local stack below initial SP).
4. **Instruction coverage gate:** The PPC VM tracks every executed instruction PC of the target function; `verify.py` rejects functions with low coverage (default `<75%`) so untested branches cannot silently pass.
5. **Mutation testing (`tools/mutate.py`):** Injects 1-operator C++ mutations (`==`↔`!=`, `<`↔`<=`, `+`↔`-`, `^`↔`|`, `&&`↔`||`, etc.), recompiles in a temporary directory, and requires `diff_runner` to catch ≥85% of mutants.

## Local batches

`verify.py --changed BASE` includes untracked source files. Use repeated `--addr` or `--file` options for differential batches; `--mutate` rejects repeated `--addr`, so select mutation batches with `--file` or `--changed`. Add `--callers` to recheck exported direct callers. Mutation testing applies to the selected files only.

`tools/verification_cases/` adds synthetic cases for allocation, resources, Player and UI before fuzzing. The requested fuzz count stays unchanged. An explicit `--trace` replaces the synthetic cases. Mutation builds link referenced guest objects from `botw_mutation_deps` and check only the selected exports.

## Public CI vs. Self-Hosted Verification

- **Public GitHub Actions (`ci.yml`, $0 cost):** Runs on every PR with **zero game files**—builds both `BOTW_GUEST_LAYOUT` and `BOTW_NATIVE_LAYOUT`, runs `test_oracle` unit tests (testing the PPC VM, paired singles, COW diffing, `be<T>`, `gptr<T>`, and `GuestLocal<T>` on synthetic PowerPC code), and runs `style_lint.py` + `progress.py --check`.
- **Self-Hosted Verification (`verify-self-hosted.yml`, opt-in):** When a maintainer enables repository variable `ENABLE_SELF_HOSTED_VERIFY=true` on an isolated self-hosted runner with the RPX mounted read-only outside the PR build context, GitHub Actions runs `verify.py --changed --mutate` automatically on PRs.
