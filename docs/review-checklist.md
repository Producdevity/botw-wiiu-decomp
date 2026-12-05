# Review checklist

Every PR gets an independent review before merge: a reviewer agent that did not write the change
reads the diff against this list. Each item is pass or fail with the file and line. Any fail
blocks the merge until fixed. CI gates (byte match, contract audit, clang-format, style lint)
run first; the reviewer covers what they cannot.

1. **Structure.** Functions sit in their unit's file. No shared type is redefined locally. New
   shared types are in `include/`.
2. **Types.** Fields are named where the evidence allows. Padding only for unknown gaps, named
   `unknown_XX`. Sizes asserted when known.
3. **Names.** Every new name is either descriptive of observed behaviour or an original name with
   evidence in the PR body (`docs/naming.md`). No placeholder names.
4. **Families.** Near-identical functions use one macro or template. More than 10 near-identical
   files in a PR fails.
5. **Readability.** Would a developer plausibly write this? Compiler artefacts undone (inlining,
   unrolling, jump tables, merged conditions). C++ casts only. No magic offsets.
6. **Size and focus.** One subsystem or class per PR. Over 2,000 changed lines needs a reason in
   the PR body.
7. **Provenance.** Names or layouts taken from other projects cite the source; no code copied
   from unlicensed projects.
8. **Privacy.** No disassembly, game data or `.local` content anywhere in the diff or PR text.

A spot check by the maintainer samples merged files; findings feed back into this list.
