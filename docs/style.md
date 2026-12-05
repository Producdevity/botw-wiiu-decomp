# Source style

Matching bytes is required, not sufficient. Source should read like code the original developers
could have written. Reviewers reject matching code that fails these rules.

## Layout

- One source file per inferred source unit (`config/units.json`), under `src/`. Functions of the
  same unit live in the same file, in address order.
- Classes and structs that more than one unit uses live in a header under `include/`, one class
  per header where practical. Never redefine a shared type locally.
- `clang-format` (repo `.clang-format`, 100 columns) on every new-style file. CI checks it.

## Types and names

- Model a class as a class: named fields, methods, virtual functions and inheritance. Use
  `unsigned char pad[N]` only for a gap whose fields are not yet known, and name it `unknown_XX`
  with its offset. Add `BOTW_CHECK_SIZE(T, N)` (`botw/check_size.h`) when the size is known; GHS
  5.3.22 is C++03, so no `static_assert`, `override`, `nullptr` or `enum class`.
- Names follow `docs/naming.md`: an original name needs evidence; otherwise a descriptive name of
  the observed behaviour. No `Object`, `Storage`, `Type0`, `level1`, `arg0`, `var_r31`.
- Function ids (`fn_XXXXXXXX`) stay the manifest identity. In source, prefer a named function or
  method bound to the id; keep `fn_` names only while the function is unnamed.
- Repeated shapes (runtime-type checks, accessors, destructors) are one macro or template in a
  header plus one line per use. Do not commit generator output as many near-identical files.

## Classes

- Reference layout: `include/botw/ksys/act/ai/ActionBase.h` and
  `src/ksys/snd/ListenerFixPositionAction.cpp`.
- GHS puts the vtable pointer after the first polymorphic base's data members, not at +0.
  Vtable entries are 8 bytes (`{delta, function}`) after an 8-byte header.
- Bind the method directly: write `bool ListenerFixPositionAction::init_(sead::Heap* heap)`,
  constructors and destructors as real C++, and set the row's `symbol` to the GHS-mangled name
  (`init___Q3_4ksys3snd25ListenerFixPositionActionFPQ2_4sead4Heap`). Inline virtuals from headers
  bind to the local copies the vtable pulls in. `extern "C"` `fn_` wrappers remain for rows in
  one-function sources and for units that are not converted yet.
- Bind callees by mangled name too (`"__nw__FUi": "0x0308e578"`) and vtables through
  `data_bindings` (`"__vtbl__Q3_4ksys3snd25ListenerFixPositionAction": "0x102d215c"`) plus a
  `vtables` entry: size, SHA-256 and slot bindings, computed from the RPX by a maintainer.
- Declare each callee exactly as its published definition does.
- A unit file counts every `fn_` definition, and every bound row whose method (or class, for a
  constructor or destructor) the file or its `botw/` headers name, as implemented. A bound row
  that is not emitted is reported unimplemented; keep near misses in `candidates/`.
- In units with speed-debug (`-g`) rows, `-g` emits inline helpers out of line; bind them or
  keep non-trivial bodies in the bound function itself.
- Switch-side evidence (ZeldaRET/botw, no licence) gives names, field order and virtual order
  only; cite it in the PR and never copy its code. Wii U offsets are 32-bit and big-endian.

## Code

- C++ casts (`static_cast`, `reinterpret_cast`, `const_cast`). No C-style casts in new code.
- No `(char*)p + 0xNN` field access when the field can be named.
- Undo compiler transformations: re-inline helpers, use `switch` for jump tables, write loops
  instead of unrolled copies, re-duplicate conditions the compiler merged.
- No `goto` unless the original plausibly had it. No inline asm, pragmas or emitted bytes.
  Project intrinsics from `botw/ghs_intrinsics.h` are allowed.
- Comments: rare, factual, only for non-obvious constraints. No disassembly in code, comments,
  commits or PRs.

## CI gates

`tools/style_lint.py` runs in `verify-checks` and again in auto-merge. It compares a PR with
current master; any failure blocks the merge. Run it before pushing, after staging or committing
your changes:

```sh
python3 -m pip install --require-hashes -r tools/requirements-style.txt   # pinned clang-format
python3 tools/style_lint.py --base origin/master
```

New-style files are every changed `.cpp` or `.h` under `src/` (not `src/botw_decomp/`) and every
added file under `reconstructions/` or `include/`. Existing files are not reformatted: in a
modified file only the added lines are judged. A modified legacy reconstruction is exempt
from everything except gate 4. In an added or modified `src/` file, a top-level declaration or definition
that the same change moves out of a deleted reconstruction or unit file (equal apart from
comments and whitespace outside string literals) counts as existing code, also for gate 4. Moved code must sit at
file scope, not inside a new `namespace` or `extern "C"` block.

1. **Format.** `clang-format --dry-run --Werror` with the repo `.clang-format` (`SortIncludes: Never`),
   pinned to clang-format 23.1.4. `clang-format -i FILE` fixes it.
2. **Casts.** The file is compiled with the project flags plus `-fsyntax-only
   -Werror=old-style-cast`. Only diagnostics located in the file itself count; a header that the PR
   did not add is exempt. Functional casts such as `unsigned(x)` are not old-style casts.
3. **Names** (`src/` files only). Rejected: the identifiers `Type<N>`, `level<N>`, `arg<N>` and
   `var_r<N>`; the struct, class or union names `Object`, `Storage` and `ObjectFields`; and, inside a
   struct, class or union, any member that is an array of `unsigned char`, `uint8_t` or `u8`, or
   whose name starts with `pad`, `padding`, `storage`, `unused`, `reserved`, `filler`, `gap`, `unk`
   or `unknown`, unless it is named `unknown_<hex offset>`. Comments and string literals are
   ignored. Ids such as `fn_02628a3c` never match.
4. **Bulk.** If a PR adds or modifies more than 10 `reconstructions/` or `src/` `.cpp` files
   that are identical once hex numbers and ids (`0x...`, `fn_XXXXXXXX`, `data_XXXXXXXX`,
   `Name_XXXXXXXX`) are normalised and whitespace is collapsed, it fails. Write one macro or
   template and one line per use. A group whose files all existed, were already identical to each other before
   the change and all got shorter passes: that is existing duplication being reduced to template uses.
