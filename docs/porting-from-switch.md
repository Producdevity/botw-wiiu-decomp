# Porting from `zeldaret/botw` (Switch → Wii U)

`zeldaret/botw` targets Switch v1.5.0 (64-bit little-endian ARM64, Clang, NVN, `nn::os`), while this repository targets Wii U USA v208 (32-bit big-endian PowerPC, GHS, GX2, Cafe OS).

## Checklist When Adapting a Class

1. **Pointers and sizes shrink:** Every pointer (`T*`, `void*`, vptr) is **4 bytes** (`gptr<T>`), not 8 bytes. Recompute `BOTW_CHECK_SIZE` and `BOTW_CHECK_OFFSET` against the Wii U disassembly.
2. **Endianness:** Wrap all struct scalar/enum fields in `be<T>` (`be<u32>`, `be<f32>`, `be<bool>`, etc.).
3. **GHS vtables differ from Itanium ABI:**
   - GHS places the `vptr` after the first non-polymorphic base's data members (not necessarily at `+0x00`).
   - Vtable entries are 8 bytes (`{s16 delta, s16 index, u32 fn_addr}`) after an 8-byte `{0, 0}` header; there is one destructor slot rather than two.
   - `sead::RuntimeTypeInfo` uses guarded statics on Wii U.
4. **Never copy blindly:** Wii U v208 and Switch 1.5.0 have small behavioral and subsystem differences (especially in `agl`, `gsys`, `aal`, and platform wrappers). Always verify every function with `python3 tools/verify.py --file ... --mutate`.
5. **Attribution:** Keep a brief provenance header comment (`// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.`).
