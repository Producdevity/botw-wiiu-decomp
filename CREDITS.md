# Credits and Attribution

This repository is an independent Wii U (USA v208) decompilation of *The Legend of Zelda: Breath of the Wild*. It draws heavily on the research, structure, and open community work of several projects:

- **[zeldaret/botw](https://github.com/zeldaret/botw)** — Nintendo Switch v1.5.0 decompilation of *Breath of the Wild*. Used with maintainer permission for repository layout (`src/Game/`, `src/KingSystem/`, `lib/`), symbol names, class hierarchies, field ordering, and adapted C++ implementations (verified independently against the Wii U v208 binary).
- **[open-ead](https://github.com/open-ead)** (`sead`, `agl`, `EventFlow`, `nnheaders`, `nnsdk`, `nnware`) and **[Nitr4m12/xlink2](https://github.com/Nitr4m12/xlink2)** — Nintendo EAD engine library headers, types, and reference implementations adapted for dual-mode Wii U / native C++20 layouts.
- **[BotW-Native](https://github.com/ryderclanky/BotW-Native)** (MIT License, Ishaan Kalra / contributors) — Cafe OS RPX format reference, PowerPC analysis insights, and 4 GiB guest-memory compatibility model.
- **[ZeldaWWHDDecomp/wwhd](https://github.com/ZeldaWWHDDecomp/wwhd)** — Inspiration for using differential execution against the original binary, basic-block coverage gating, and automated mutation testing to verify non-matching Wii U C++ decompilations.
- **zarchive** (`third_party/zarchive`) — `.wua` archive reader used by `tools/wua_reader.cpp` (keeps its original license under `third_party/zarchive/`).

No Nintendo game files, machine code, SDK headers, compiler binaries, or extracted disassembly are distributed in this repository.
