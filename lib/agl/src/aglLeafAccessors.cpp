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

[[maybe_unused]] void leafFn_03a60108(u8* a0) {
    const u32 v0 = readU32(a0 + 1020u);
    const u32 v1 = readU8(a0 + 1036u);
    writeU32(a0 + 436u, v0);
    const u32 v2 = readU8(a0 + 1052u);
    writeU8(a0 + 440u, static_cast<u8>(v1));
    writeU8(a0 + 441u, static_cast<u8>(v2));
}

[[maybe_unused]] void leafFn_03a63f38(u8* a0) {
    const u32 v0 = readU32(a0 + 436u);
    const u32 v1 = readU8(a0 + 440u);
    writeU32(a0 + 1020u, v0);
    const u32 v2 = readU8(a0 + 441u);
    writeU8(a0 + 1036u, static_cast<u8>(v1));
    writeU8(a0 + 1052u, static_cast<u8>(v2));
}

[[maybe_unused]] void leafFn_03a64f70(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1 + 320u);
    const u32 v1 = readU32(a1 + 324u);
    const u32 v2 = (v0 + v1);
    writeU32(a0, v2);
    const u32 v3 = readU32(a1 + 340u);
    writeU32(a0 + 4u, v3);
    const u32 v4 = readU32(a1 + 332u);
    writeU32(a0 + 16u, 0x00000000u);
    writeU16(a0 + 12u, static_cast<u16>(v4));
    writeU32(a0 + 8u, 0x00000000u);
    writeU16(a0 + 14u, static_cast<u16>(0x00000001u));
}

[[maybe_unused]] void leafFn_03a65b98(u8* a0, u32 a1) {
    const u32 v0 = readU16(a0 + 916u);
    const u32 v1 = (a1 & 0x000000ffu);
    const u32 v2 = readU32(a0 + 892u);
    const u32 v3 = (v1 * v0);
    const u32 v4 = readU32(a0 + 904u);
    const u32 v5 = (v2 * v3);
    const u32 v6 = readU16(a0 + 960u);
    const u32 v7 = readU32(a0 + 900u);
    const u32 v8 = (v5 + v4);
    const u32 v9 = readU32(a0 + 948u);
    const u32 v10 = (v7 + v8);
    const u32 v11 = (v1 * v6);
    const u32 v12 = readU32(a0 + 936u);
    writeU8(a0 + 913u, static_cast<u8>(v1));
    const u32 v13 = (v12 * v11);
    const u32 v14 = readU32(a0 + 944u);
    writeU32(a0 + 884u, v10);
    const u32 v15 = (v13 + v9);
    writeU8(a0 + 957u, static_cast<u8>(v1));
    const u32 v16 = (v14 + v15);
    writeU32(a0 + 928u, v16);
}

[[maybe_unused]] void leafFn_03a79048(u8* a0) {
    writeU8(a0 + 6u, static_cast<u8>(0x0000002cu));
    writeU8(a0 + 4u, static_cast<u8>(0x00000030u));
    writeU8(a0 + 8u, static_cast<u8>(0x000000c8u));
    writeU8(a0 + 10u, static_cast<u8>(0x0000004cu));
    writeU8(a0 + 11u, static_cast<u8>(0x000000b0u));
    writeU8(a0 + 9u, static_cast<u8>(0x000000c0u));
    writeU8(a0 + 13u, static_cast<u8>(0x00000030u));
    writeU8(a0 + 7u, static_cast<u8>(0x00000020u));
    writeU8(a0 + 12u, static_cast<u8>(0x00000040u));
    writeU8(a0 + 5u, static_cast<u8>(0x00000040u));
}

[[maybe_unused]] void leafFn_03a7e6f8(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    writeU32(a0, v0);
    const u32 v1 = readU32(a1 + 4u);
    writeU32(a0 + 4u, v1);
    const u32 v2 = readU32(a1 + 8u);
    writeU32(a0 + 8u, v2);
    const u32 v3 = readU32(a1);
    const u32 v4 = readU32(a1 + 4u);
    const u32 v5 = (v3 + v4);
    writeU32(a0 + 60u, v5);
}

[[maybe_unused]] void leafFn_03a7e764(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    writeU32(a0 + 12u, v0);
    const u32 v1 = readU32(a1 + 4u);
    writeU32(a0 + 16u, v1);
    const u32 v2 = readU32(a1 + 8u);
    writeU32(a0 + 20u, v2);
    const u32 v3 = readU32(a1);
    const u32 v4 = readU32(a1 + 4u);
    const u32 v5 = (v3 + v4);
    writeU32(a0 + 68u, v5);
}

[[maybe_unused]] void leafFn_03a83890(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = readU8(a0 + 34u);
    writeU32(a0, v0);
    const u32 v2 = readU32(a1 + 8u);
    const u32 v3 = (v1 & 0xfffffffeu);
    writeU32(a0 + 8u, v2);
    const u32 v4 = readU32(a1 + 12u);
    writeU8(a0 + 34u, static_cast<u8>(v3));
    writeU32(a0 + 12u, v4);
}

[[maybe_unused]] u32 leafFn_03a838b8(u8* a0, u32 a1, u32 a2) {
    const u32 v0 = (a1 * a2);
    const u32 v1 = readU32(a0 + 8u);
    const u32 v2 = readU32(a0 + 12u);
    const u32 v3 = static_cast<u32>(v0 - 1u);
    const u32 v4 = static_cast<u32>(v1 + 31u);
    const u32 v5 = (v2 * v3);
    const u32 v6 = (v4 & 0xffffffe0u);
    const u32 v7 = (v5 + v6);
    return v7;
}

[[maybe_unused]] void leafFn_03a84c18(u8* a0, u8* a1, u32 a2) {
    const u32 v0 = readU32(a1);
    writeU32(a0 + 320u, v0);
    const u32 v1 = readU32(a1 + 4u);
    writeU32(a0 + 324u, v1);
    const u32 v2 = readU32(a1 + 8u);
    writeU32(a0 + 340u, a2);
    writeU32(a0 + 328u, v2);
}

[[maybe_unused]] void leafFn_03a8a6dc(u32 a0, u8* a1, u8* a2) {
    const u32 f0 = readU32(a2);
    writeU32(a1 + 400u, f0);
    const u32 f1 = readU32(a2 + 4u);
    writeU32(a1 + 404u, f1);
    const u32 f2 = readU32(a2 + 8u);
    writeU32(a1 + 408u, f2);
}

[[maybe_unused]] void leafFn_03a93000(u8* a0) {
    const u32 v0 = readU32(a0 + 484u);
    const u32 v1 = readU16(a0 + 84u);
    const u32 v2 = (v0 | 0x0001u);
    const u32 v3 = (v1 | 0x0001u);
    writeU32(a0 + 484u, v2);
    writeU16(a0 + 84u, static_cast<u16>(v3));
}

[[maybe_unused]] void leafFn_03ac2de8(u8* a0) {
    const u32 v0 = readU8(a0 + 230u);
    writeU32(a0 + 160u, 0x00000000u);
    const u32 v1 = (v0 & 0xfffffffcu);
    writeU8(a0 + 222u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 230u, static_cast<u8>(v1));
    writeU16(a0 + 226u, static_cast<u16>(0x00000000u));
    writeU8(a0 + 228u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 223u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 192u, 0x00000000u);
    writeU32(a0 + 204u, 0x00000000u);
    writeU8(a0 + 221u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void leafFn_03acc7e8(u8* a0) {
    writeU32(a0 + 164u, 0x00000004u);
    writeU32(a0 + 180u, 0x00000001u);
    writeU32(a0 + 196u, 0x00000009u);
}

[[maybe_unused]] void leafFn_03acd3c4(u8* a0) {
    writeU32(a0 + 164u, 0x00000004u);
    writeU32(a0 + 180u, 0x00000000u);
    writeU32(a0 + 212u, 0x00000002u);
    writeU32(a0 + 228u, 0x00000003u);
    writeU32(a0 + 196u, 0x00000001u);
}

[[maybe_unused]] u32 leafFn_03ad6614(u32 a0, u32 a1) {
    const u32 v0 = (a1 >> 1);
    const u32 v1 = static_cast<u32>(v0 + 1u);
    const u32 v2 = (a0 * v1);
    const u32 v3 = static_cast<u32>(v2 + 1u);
    return v3;
}

[[maybe_unused]] u32 leafFn_03ad6b48(u32 a0, u32 a1) {
    const u32 v0 = static_cast<u32>(a1 + 3u);
    const u32 v1 = (a0 * v0);
    const u32 v2 = static_cast<u32>(v1 + 2u);
    return v2;
}

[[maybe_unused]] u32 leafFn_03ad70f0(u32 a0, u32 a1, u32 a2) {
    const u32 v0 = static_cast<u32>(a2 - 1u);
    const u32 v1 = (a0 * v0);
    const u32 v2 = static_cast<u32>(a1 + 1u);
    const u32 v3 = (a0 * v2);
    const u32 v4 = (v1 << 1);
    const u32 v5 = (v4 + v3);
    const u32 v6 = static_cast<u32>(v5 + 2u);
    return v6;
}

[[maybe_unused]] u32 leafFn_03ad78b8(u32 a0, u32 a1) {
    const u32 v0 = static_cast<u32>(a1 + 2u);
    const u32 v1 = (a0 * v0);
    const u32 v2 = static_cast<u32>(v1 + 1u);
    return v2;
}

[[maybe_unused]] u32 leafFn_03ae456c(u8* a0, u8* a1) {
    const u32 v0 = readU32(a0 + 28u);
    const u32 v1 = readU32(a1 + 28u);
    const u32 v2 = (v0 - v1);
    return v2;
}

[[maybe_unused]] u32 leafFn_03ae9688(u8* a0) {
    const u32 v0 = readU8(a0 + 252u);
    const u32 v1 = (v0 ^ 0x0001u);
    const u32 v2 = (v1 == 0u ? 32u : static_cast<u32>(__builtin_clz(v1)));
    const u32 v3 = (v2 >> 5);
    return v3;
}

[[maybe_unused]] void leafFn_03b1120c(u8* a0, u8* a1) {
    const u32 f0 = readU32(a1);
    writeU32(a0, f0);
    const u32 f1 = readU32(a1 + 16u);
    writeU32(a0 + 4u, f1);
    const u32 f2 = readU32(a1 + 32u);
    writeU32(a0 + 8u, f2);
    const u32 f3 = readU32(a1 + 48u);
    writeU32(a0 + 12u, f3);
    const u32 f4 = readU32(a1 + 4u);
    writeU32(a0 + 16u, f4);
    const u32 f5 = readU32(a1 + 20u);
    writeU32(a0 + 20u, f5);
    const u32 f6 = readU32(a1 + 36u);
    writeU32(a0 + 24u, f6);
    const u32 f7 = readU32(a1 + 52u);
    writeU32(a0 + 28u, f7);
    const u32 f8 = readU32(a1 + 8u);
    writeU32(a0 + 32u, f8);
    const u32 f9 = readU32(a1 + 24u);
    writeU32(a0 + 36u, f9);
    const u32 f10 = readU32(a1 + 40u);
    writeU32(a0 + 40u, f10);
    const u32 f11 = readU32(a1 + 56u);
    writeU32(a0 + 44u, f11);
    const u32 f12 = readU32(a1 + 12u);
    writeU32(a0 + 48u, f12);
    const u32 f13 = readU32(a1 + 28u);
    writeU32(a0 + 52u, f13);
    const u32 f14 = readU32(a1 + 44u);
    writeU32(a0 + 56u, f14);
    const u32 f15 = readU32(a1 + 60u);
    writeU32(a0 + 60u, f15);
}

[[maybe_unused]] void leafFn_03b159f0(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = static_cast<u32>(v0 + 7u);
    const u32 v2 = (v1 & 0xfffffff8u);
    writeU32(a0 + 60u, v2);
    const u32 v3 = readU32(a1 + 4u);
    const u32 v4 = static_cast<u32>(v3 + 7u);
    const u32 v5 = (v4 & 0xfffffff8u);
    writeU32(a0 + 76u, v5);
}

[[maybe_unused]] void leafFn_03b1d738(u8* a0, u8* a1) {
    const u32 f0 = readU32(a1);
    writeU32(a0, f0);
    const u32 f1 = readU32(a1 + 4u);
    writeU32(a0 + 4u, f1);
    const u32 f2 = readU32(a1 + 8u);
    writeU32(a0 + 8u, f2);
    const u32 f3 = readU32(a1 + 12u);
    writeU32(a0 + 12u, f3);
}

[[maybe_unused]] void leafFn_03b292cc(u8* a0) {
    writeU32(a0 + 2600u, 0x00000000u);
    writeU32(a0 + 2604u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03b4ac88(u8* a0, u32 a1, u32 a2, u32 a3) {
    const u32 v0 = (a1 & 0x0000ffffu);
    const u32 v1 = (a2 & 0x0000ffffu);
    writeU32(a0 + 4u, v0);
    const u32 v2 = (a3 & 0x0000ffffu);
    writeU32(a0 + 8u, v1);
    writeU32(a0 + 12u, v2);
}

[[maybe_unused]] u32 leafFn_03b4b6f4(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1 + 24u);
    const u32 v1 = readU32(a0 + 24u);
    const u32 v2 = (v0 - v1);
    return v2;
}

[[maybe_unused]] void leafFn_03b4cf20(u8* a0) {
    writeU32(a0 + 40u, 0x00000000u);
    writeU32(a0 + 52u, 0x00000000u);
}

[[maybe_unused]] u32 leafFn_03b50058(u8* a0, u8* a1) {
    const u32 v0 = readU32(a0 + 32u);
    const u32 v1 = readU32(a1 + 32u);
    const u32 v2 = (v0 - v1);
    return v2;
}

[[maybe_unused]] void leafFn_03b554b4(u8* a0) {
    const u32 v0 = readU32(a0);
    const u32 v1 = static_cast<u32>(v0 + 216u);
    writeU32(a0, v1);
}

[[maybe_unused]] void leafFn_03b67bf4(u8* a0) {
    writeU32(a0 + 16u, 0x00000000u);
    writeU32(a0 + 44u, 0x00000000u);
    writeU32(a0 + 4u, 0x00000000u);
    writeU32(a0 + 28u, 0x00000000u);
    writeU32(a0 + 56u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0 + 36u, 0x00000000u);
    writeU32(a0 + 24u, 0x00000000u);
    writeU32(a0 + 52u, 0x00000000u);
    writeU32(a0 + 48u, 0x00000000u);
    writeU8(a0, static_cast<u8>(0x00000000u));
    writeU32(a0 + 60u, 0x00000000u);
    writeU32(a0 + 40u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 20u, 0x00000000u);
    writeU32(a0 + 32u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03b68188(u8* a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    writeU32(a0 + 24u, a4);
    writeU32(a0 + 16u, a2);
    writeU32(a0 + 20u, a3);
}

[[maybe_unused]] void leafFn_03b686e4(u8* a0) {
    writeU32(a0, 0x00000000u);
    writeU8(a0 + 12u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 4u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03b687a0(u8* a0, u32 a1, u32 a2, u32 a3) {
    writeU32(a0 + 4u, a2);
    writeU32(a0, a3);
    writeU32(a0 + 8u, a1);
}

[[maybe_unused]] void leafFn_03b75d40(u8* a0, u8* a1) {
    writeU8(a1 + 10332u, static_cast<u8>(0x00000000u));
    const u32 v0 = readU32(a0 + 20u);
    const u32 v1 = static_cast<u32>(v0 - 1u);
    writeU32(a0 + 20u, v1);
}

[[maybe_unused]] void leafFn_03b7bda0(u8* a0, u8* a1) {
    writeU8(a1 + 16496u, static_cast<u8>(0x00000000u));
    const u32 v0 = readU32(a0 + 20u);
    const u32 v1 = static_cast<u32>(v0 - 1u);
    writeU32(a0 + 20u, v1);
}

} // namespace

BOTW_EXPORT(0x03a60108, &leafFn_03a60108);
BOTW_EXPORT(0x03a63f38, &leafFn_03a63f38);
BOTW_EXPORT(0x03a64f70, &leafFn_03a64f70);
BOTW_EXPORT(0x03a65b98, &leafFn_03a65b98);
BOTW_EXPORT(0x03a79048, &leafFn_03a79048);
BOTW_EXPORT(0x03a7e6f8, &leafFn_03a7e6f8);
BOTW_EXPORT(0x03a7e764, &leafFn_03a7e764);
BOTW_EXPORT(0x03a83890, &leafFn_03a83890);
BOTW_EXPORT(0x03a838b8, &leafFn_03a838b8);
BOTW_EXPORT(0x03a84c18, &leafFn_03a84c18);
BOTW_EXPORT(0x03a93000, &leafFn_03a93000);
BOTW_EXPORT(0x03ac2de8, &leafFn_03ac2de8);
BOTW_EXPORT(0x03acc7e8, &leafFn_03acc7e8);
BOTW_EXPORT(0x03acd3c4, &leafFn_03acd3c4);
BOTW_EXPORT(0x03ad6614, &leafFn_03ad6614);
BOTW_EXPORT(0x03ad6b48, &leafFn_03ad6b48);
BOTW_EXPORT(0x03ad70f0, &leafFn_03ad70f0);
BOTW_EXPORT(0x03ad78b8, &leafFn_03ad78b8);
BOTW_EXPORT(0x03ae456c, &leafFn_03ae456c);
BOTW_EXPORT(0x03ae9688, &leafFn_03ae9688);
BOTW_EXPORT(0x03b159f0, &leafFn_03b159f0);
BOTW_EXPORT(0x03b292cc, &leafFn_03b292cc);
BOTW_EXPORT(0x03b4ac88, &leafFn_03b4ac88);
BOTW_EXPORT(0x03b4b6f4, &leafFn_03b4b6f4);
BOTW_EXPORT(0x03b4cf20, &leafFn_03b4cf20);
BOTW_EXPORT(0x03b50058, &leafFn_03b50058);
BOTW_EXPORT(0x03b554b4, &leafFn_03b554b4);
BOTW_EXPORT(0x03b67bf4, &leafFn_03b67bf4);
BOTW_EXPORT(0x03b68188, &leafFn_03b68188);
BOTW_EXPORT(0x03b686e4, &leafFn_03b686e4);
BOTW_EXPORT(0x03b687a0, &leafFn_03b687a0);
BOTW_EXPORT(0x03b75d40, &leafFn_03b75d40);
BOTW_EXPORT(0x03b7bda0, &leafFn_03b7bda0);
