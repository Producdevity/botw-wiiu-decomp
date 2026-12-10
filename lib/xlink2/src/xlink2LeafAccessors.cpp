// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }
[[maybe_unused]] inline u32 readU16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }
[[maybe_unused]] inline u32 readU8(const u8* p) { return *p; }
[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }
[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }
[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] void leafFn_03b846d8(u8* a0) {
    writeU32(a0 + 324u, 0x00000000u);
    writeU8(a0 + 76u, static_cast<u8>(0x000000ffu));
    writeU32(a0 + 316u, 0x00000000u);
    writeU32(a0 + 312u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03b88644(u8* a0) {
    const u32 v0 = readU8(a0 + 80u);
    const u32 v1 = (v0 & 0xffffffbfu);
    const u32 v2 = (0x00000000u | 0xffffu);
    writeU8(a0 + 80u, static_cast<u8>(v1));
    writeU16(a0 + 108u, static_cast<u16>(v2));
}

[[maybe_unused]] void leafFn_03b93c00(u8* a0) {
    writeU32(a0, 0x00000000u);
    writeU8(a0 + 4u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void leafFn_03b96358(u8* a0) {
    writeU32(a0, 0x00000000u);
    writeU8(a0 + 4u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void leafFn_03b96dbc(u8* a0) {
    writeU32(a0 + 20u, 0x00000000u);
    writeU32(a0 + 32u, 0x00000000u);
    writeU32(a0, 0x00000000u);
    writeU32(a0 + 24u, 0x00000000u);
    writeU32(a0 + 4u, 0x00000000u);
    writeU8(a0 + 48u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 16u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 28u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0 + 44u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03ba141c(u8* a0) {
    writeU32(a0, 0x00000000u);
    writeU8(a0 + 4u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void leafFn_03ba26a8(u8* a0) {
    writeU8(a0 + 32u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 24u, 0x00000000u);
    writeU32(a0 + 28u, 0x00000000u);
    writeU32(a0 + 20u, 0x00000000u);
    writeU32(a0 + 16u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03ba7b08(u8* a0) {
    writeU32(a0, 0x00000000u);
    writeU8(a0 + 4u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void leafFn_03ba7b30(u8* a0) {
    writeU32(a0, 0x00000000u);
    writeU32(a0 + 12u, 0xffffffffu);
    writeU32(a0 + 20u, 0x00000000u);
    writeU8(a0 + 4u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 16u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03baa464(u8* a0) {
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0 + 20u, 0xffffffffu);
    writeU32(a0 + 24u, 0x00000000u);
    writeU32(a0 + 16u, 0x00000000u);
    writeU32(a0, 0x00000000u);
    writeU32(a0 + 4u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03bac648(u8* a0) {
    writeU8(a0 + 224u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 225u, static_cast<u8>(0x00000001u));
    writeU8(a0 + 227u, static_cast<u8>(0x00000005u));
    writeU8(a0 + 229u, static_cast<u8>(0x00000003u));
    writeU8(a0 + 228u, static_cast<u8>(0x00000002u));
    writeU8(a0 + 226u, static_cast<u8>(0x00000004u));
}

[[maybe_unused]] u32 leafFn_03bb1e8c(u8* a0) {
    writeU32(a0 + 4u, 0x00000002u);
    return 0x00000001u;
}

[[maybe_unused]] void leafFn_03bb3824(u8* a0) {
    writeU32(a0 + 64u, 0x00000000u);
    writeU32(a0 + 76u, 0x00000000u);
    writeU32(a0 + 68u, 0x00000000u);
    writeU32(a0 + 72u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03bbe73c(u8* a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    const u32 v0 = readU32(a0 + 248u);
    const u32 v1 = readU32(a0 + 252u);
    const u32 v2 = (v0 + a1);
    const u32 v3 = readU32(a0 + 256u);
    const u32 v4 = readU32(a0 + 260u);
    const u32 v5 = (v1 + a2);
    writeU32(a0 + 248u, v2);
    const u32 v6 = (v3 + a3);
    writeU32(a0 + 252u, v5);
    const u32 v7 = (v4 + a4);
    writeU32(a0 + 256u, v6);
    writeU32(a0 + 260u, v7);
}

[[maybe_unused]] void leafFn_03bc286c(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    writeU32(a0 + 8u, v0);
    const u32 v1 = readU32(a1 + 4u);
    writeU32(a0 + 12u, v1);
    const u32 v2 = readU32(a1 + 8u);
    writeU32(a0 + 16u, v2);
}

[[maybe_unused]] void leafFn_03bc3004(u8* a0, u8* a1) {
    const u32 f0 = readU32(a1);
    writeU32(a0 + 4u, f0);
    const u32 f1 = readU32(a1 + 4u);
    writeU32(a0 + 8u, f1);
    const u32 f2 = readU32(a1 + 8u);
    writeU32(a0 + 12u, f2);
    const u32 v3 = readU32(a1 + 12u);
    writeU32(a0 + 16u, v3);
    writeU32(a0 + 44u, v3);
}

[[maybe_unused]] void leafFn_03bc34c0(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    writeU32(a0, v0);
    const u32 v1 = readU32(a1 + 4u);
    writeU32(a0 + 4u, v1);
}

} // namespace

BOTW_EXPORT(0x03b846d8, &leafFn_03b846d8);
BOTW_EXPORT(0x03b88644, &leafFn_03b88644);
BOTW_EXPORT(0x03b93c00, &leafFn_03b93c00);
BOTW_EXPORT(0x03b96358, &leafFn_03b96358);
BOTW_EXPORT(0x03b96dbc, &leafFn_03b96dbc);
BOTW_EXPORT(0x03ba141c, &leafFn_03ba141c);
BOTW_EXPORT(0x03ba26a8, &leafFn_03ba26a8);
BOTW_EXPORT(0x03ba7b08, &leafFn_03ba7b08);
BOTW_EXPORT(0x03ba7b30, &leafFn_03ba7b30);
BOTW_EXPORT(0x03baa464, &leafFn_03baa464);
BOTW_EXPORT(0x03bac648, &leafFn_03bac648);
BOTW_EXPORT(0x03bb1e8c, &leafFn_03bb1e8c);
BOTW_EXPORT(0x03bb3824, &leafFn_03bb3824);
BOTW_EXPORT(0x03bbe73c, &leafFn_03bbe73c);
BOTW_EXPORT(0x03bc286c, &leafFn_03bc286c);
BOTW_EXPORT(0x03bc34c0, &leafFn_03bc34c0);
