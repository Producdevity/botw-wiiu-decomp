# Verification

Acceptance is a deterministic compile-and-compare step. No model or reviewer
judges whether two implementations are equivalent.

## Exact match

1. Setup verifies the whole RPX SHA-256, then every reference span in
   [the manifest](../config/functions/).
2. The checker compiles one source file to a big-endian PowerPC ELF object. It rejects
   assembly, pragma overrides, non-project includes and unsupported object
   dependencies.
3. It places the function at its original address and resolves supported
   relocations through the reference's trusted bindings. Every byte is compared.
   No instruction, immediate or relocation field is masked.
4. Local checks compare against the original bytes. CI compares the length and
   SHA-256 against the reference. CI never sees game files.

Supported object relocations: `ADDR32`, `ADDR16_LO`, `ADDR16_HI`, `ADDR16_HA`,
`REL24`, `REL14` and `REL32`, each with range and opcode checks. External
functions and data resolve only through manifest bindings. References to local
`.rodata`, jump tables outside the span, unresolved symbols and malformed ELF
fail closed.

### Compiler profiles

A reference pins one profile or `ghs-5.3.22-auto`, which tries the six standard
GHS profiles in turn. The checker uses the first that matches.
[Toolchain](toolchain.md) lists them.

### Original relocation profiles

By default a reference excludes any span that contains an original RPX
relocation. A reviewed reference can opt into one of these profiles:

- `cafe-data-address-v1`: absolute `ADDR32`/`ADDR16_*` fields that point to
  allocated data and already hold their link-time value. The reference lists
  `data_bindings` (`data_XXXXXXXX` names that encode the address) and
  `data_relocations` (offset, type, symbol). Declare the data in source, for
  example `extern "C" unsigned char data_10008000[];`. The compiled object's data
  relocations must equal the trusted list field by field, including the resolved
  destination. Numeric pointer literals cannot pass.
- `cafe-import-rel24-v1`: `REL24` branches to function-import thunks such as
  Coreinit calls. The reference pins library, name, offset and thunk address.
- `cafe-code-address-v1`: absolute `ADDR32`/`ADDR16_*` fields that hold the
  address of a function in `.text`, such as a destructor passed to a
  registration call. The reference lists `code_relocations` (offset, type,
  symbol) and binds each `fn_XXXXXXXX` symbol to the address its name encodes.
  Take the address in source, for example `register(object, &fn_023e75c8);`.
  The compiled object's absolute relocations against functions must equal the
  trusted list field by field, with a zero addend. Numeric literals and
  addresses inside a function cannot pass. Every reference, whatever its
  profile, rejects compiled function-address fields that its list does not pin.
  The original destination must be aligned in the referencing function's
  section, lie outside its body, and have entry evidence: the RPX entry, an
  unrelocated direct-call target, or the address after an unconditional `blr`
  or `b` that no conditional branch targets. Addresses after `bctr` start GHS
  branch tables and need direct-call evidence. No trusted reference may contain
  a pinned destination inside its body.
- Combinations, each requiring every listed kind of field:
  `cafe-data-import-rel24-v1` (data and imports), `cafe-data-code-address-v1`,
  `cafe-code-import-rel24-v1` and `cafe-data-code-import-rel24-v1`.

### Unit files

A manifest row's `source` is either `reconstructions/fn_XXXXXXXX.cpp`, which
holds exactly that function, or a unit file under `src/` (outside
`src/botw_decomp/`) that many rows share. The checker compiles a unit file
once per needed profile and checks every selected row by its symbol, each
under its own allowed profiles. All explicit `fn_` definitions and bound
mangled symbols in the file are placed at their original addresses, so calls
between them resolve.

- A row counts as implemented when its unit file defines it by name at
  namespace scope. Tools without a compiler (claims, coverage map, auto-merge)
  use the same text scan, and the checker rejects any compiled `fn_`
  definition the scan misses, such as one a macro generates.
  Write each definition plainly (`extern "C" R fn_X(...) {`), outside `#if`
  blocks and without trailing specifiers such as `noexcept`. A PR may not
  remove an existing definition from a unit file.
- A unit file may only define its own rows. `static`, `inline` and
  anonymous-namespace helpers are allowed; a helper body that is still
  emitted is not verified, and a checked function that calls it fails because
  relocations resolve only through trusted bindings.
- File-scope declarations, types and constants are shared by the whole file.
  Emitted data sections still fail closed: data must be declared `extern` and
  bound through `data_bindings`.
- `compile_with` applies only to one-function sources.

#### Mangled bindings

A unit row's `symbol` may be a GHS-mangled C++ name instead of its id, such
as `__ct__Q3_4ksys3snd25ListenerFixPositionActionFRCQ5_4ksys3act2ai10ActionBase7InitArg`.
Only maintainers change the manifest, so the binding is trusted.

- A bound row counts as defined while its unit file, or a `botw/` header the
  file includes, names the method outside comments and strings (the class name
  for `__ct__`/`__dt__`). That claim feeds the claims, coverage map, CI
  selection, the definition-removal check and auto-merge. It is cheap, not
  proof: verification compiles the unit, and a bound row the object does not
  emit is reported `unimplemented` for that row alone. A row whose status is
  `matched` must be emitted, or the whole unit fails. A local copy, such as an
  inline virtual the vtable pulls in, counts; under `-g` its global
  `...<path>` alias, at the same section, value and size, is ignored. Two rows
  of one unit cannot bind the same symbol.
- `bindings` keys may be mangled names (`"__nw__FUi": "0x0308e578"`). A
  `fn_` binding to a row that binds a mangled name also resolves that name. A
  name that would resolve to two addresses resolves to neither.
- `data_bindings` may name a vtable, `__vtbl__<class>`, at its original
  address. Data relocations to it are compared by field, kind and destination.
  Each such binding needs a `vtables` entry with the original table's `size`,
  `sha256` and optional slot `bindings` (mangled or `fn_` name to address).
  Maintainers compute them from the RPX when they bind the vtable, like a
  row's `sha256`; `setup` and `doctor` recheck them against the RPX.
- In unit mode a read-only data section is accepted only when it holds bound
  vtables of the declared sizes. Each slot relocation must be a plain absolute
  address of a function the unit verifies or of a slot binding; anything else,
  including a pointer to data, is rejected. The slots are resolved to absolute
  addresses and the linked bytes must hash to the entry. Code may refer to
  vtable data only through an accepted vtable symbol. One unit binds each
  vtable to one address and entry.
- Mangled rows cannot carry a `source_contract`, and the declaration audit
  covers only C-linkage `fn_` definitions and bindings.

### Supporting compilation

Some GHS output only matches when related functions share a translation unit.
A reference's `compile_with` lists up to seven other trusted IDs. The checker
loads their sources automatically, compiles them together, and verifies every
emitted body against its own reference. Changing a compilation set is a
reference change.

## Declaration audit

`python3 tools/contract_audit.py --strict --summary` parses every published
source with libclang. It compares each caller's declaration of a callee with the
callee's definition, with other declarations of the same callee, and with any
`source_contract` pinned in the manifest. Published definitions without a pin
act as their own baseline. A candidate cannot change an existing function's
return type, arity, parameter types or variadicness, even if its bytes still
match.

Exit codes: `0` clean, `1` conflict or required review, `2` parse failure or
incomplete analysis. In CI, `1` and `2` both fail. The audit checks consistency
only. It cannot recover the original prototype or prove a layout.

A `source_contract` has exactly `return_type`, `parameter_types` and `variadic`.
Types are primitive C types or single pointers such as `void *`,
`const unsigned int *` and `struct Opaque_02e54e74 *`.

## Pull request checks

PR workflows run current master's checker and references against GitHub's test
merge of the PR into master, so a branch never has to be up to date. A PR with
merge conflicts cannot be checked until it is rebased. Candidate code is checked
out as data and compiled on a disposable runner with a read-only token.
Candidate scripts never run.

- `verify` compiles the reconstructions whose sources changed, plus their
  supporting-compilation partners. It rebuilds everything when a header changes.
  It then runs the strict audit on the whole tree and the symbol catalog and
  linked-component checks. Changes outside `reconstructions/`, manifest unit
  files, `include/botw/`
  and documentation fail as maintainer-only changes. Compilation runs in
  `verify-shard` jobs (one for PR checks, four in parallel for full verifies)
  and the other checks in `verify-checks`; `verify` passes only when both pass
  and the shard results cover every selected function exactly once.
- `verify-checks` also runs the [source-style gates](style.md#ci-gates)
  (`tools/ci.py --style`) on the files the PR changes. Auto-merge repeats them, so a
  style failure blocks the merge.
- `pr-metadata` requires the `## Functions` list and a complete model table.

Every master push and every auto-merge rebuilds all implementations and publishes
the [coverage badge](https://github.com/Producdevity/botw-wiiu-decomp/blob/progress/progress.json).

## Auto-merge

The `automerge` workflow runs after each check completes and every 30 minutes,
one run at a time. A PR is eligible when:

- every changed file is a new `reconstructions/fn_XXXXXXXX.cpp` for a
  trusted reference that has no source on master yet; a unit file named by
  the manifest that keeps every existing line in order, keeps every existing
  definition and only adds definitions of its own references (a new unit file
  adds its rows bound to mangled names as well); or an
  `include/botw/*.h` header that is new or keeps every existing line in order
  and only inserts lines;
- `## Functions` lists exactly the newly defined function IDs across the new
  sources and unit files (`none` for a header-only PR) and the model table is
  complete;
- `verify` and `pr-metadata` passed on the PR head.

The selection job re-checks eligible PRs on top of current master, with a
read-only token. It recompiles each new function, or every published function
when a header changes, and reruns the strict audit on the combined tree. This catches two PRs that declare the same callee differently.
A separate job merges the verified plan only while master is still the verified
commit, then triggers the full rebuild. Claims are advisory and do not affect
merging. Whichever PR lands first wins.

## Coverage

`python3 tools/decomp.py check --all --hash-only --summary` reports
`matched_functions` and `matched_bytes` without game files. Coverage is
`matched_bytes` divided by the `.text` size in
[the target manifest](../config/target.json). `python3 tools/community.py
summary` reports reference, source, claim and blocker counts from the default
branch.

## Linked component

`python3 tools/check_linked_component.py` links a numeric getter and its
four-byte zero-initialized word at their original addresses with LLD. It checks
symbols, span sizes and the code hash, and falls back to no original code. Add
`--game PATH` to also compare against your RPX.
