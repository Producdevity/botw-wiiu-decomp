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

[[maybe_unused]] void leafFn_0308ecec(u8* a0) {
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 4u, 0x00000000u);
}

[[maybe_unused]] u32 leafFn_03097e28(u32 a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = (v0 ^ a0);
    const u32 v2 = (v1 == 0u ? 32u : static_cast<u32>(__builtin_clz(v1)));
    const u32 v3 = (v2 >> 5);
    return v3;
}

[[maybe_unused]] void leafFn_030a58b4(u8* a0, u8* a1, u8* a2) {
    writeU8(a0 + 52u, static_cast<u8>(0x00000000u));
    const u32 v0 = readU32(a1);
    writeU32(a0 + 20u, v0);
    const u32 v1 = readU32(a1 + 4u);
    writeU32(a0 + 24u, v1);
    const u32 v2 = readU32(a1 + 8u);
    writeU32(a0 + 28u, v2);
    const u32 v3 = readU32(a1 + 12u);
    writeU32(a0 + 32u, v3);
    const u32 v4 = readU32(a2);
    writeU32(a0 + 36u, v4);
    const u32 v5 = readU32(a2 + 4u);
    writeU32(a0 + 40u, v5);
    const u32 v6 = readU32(a2 + 8u);
    writeU32(a0 + 44u, v6);
    const u32 v7 = readU32(a2 + 12u);
    writeU32(a0 + 48u, v7);
}

[[maybe_unused]] void leafFn_030a5900(u8* a0, u8* a1, u8* a2) {
    writeU8(a0 + 52u, static_cast<u8>(0x00000001u));
    const u32 v0 = readU32(a1);
    writeU32(a0 + 20u, v0);
    const u32 v1 = readU32(a1 + 4u);
    writeU32(a0 + 24u, v1);
    const u32 v2 = readU32(a1 + 8u);
    writeU32(a0 + 28u, v2);
    const u32 v3 = readU32(a1 + 12u);
    writeU32(a0 + 32u, v3);
    const u32 v4 = readU32(a2);
    writeU32(a0 + 36u, v4);
    const u32 v5 = readU32(a2 + 4u);
    writeU32(a0 + 40u, v5);
    const u32 v6 = readU32(a2 + 8u);
    writeU32(a0 + 44u, v6);
    const u32 v7 = readU32(a2 + 12u);
    writeU32(a0 + 48u, v7);
}

[[maybe_unused]] u32 leafFn_030a7dbc(u8* a0) {
    const u32 v0 = readU32(a0 + 28u);
    const u32 v1 = readU32(a0 + 32u);
    const u32 v2 = (v0 + v1);
    return v2;
}

[[maybe_unused]] u32 leafFn_030a8dfc(u8* a0) {
    const u32 v0 = readU32(a0 + 28u);
    const u32 v1 = readU32(a0 + 32u);
    const u32 v2 = (v0 + v1);
    return v2;
}

[[maybe_unused]] u32 leafFn_030ab4d0(u8* a0) {
    const u32 v0 = readU32(a0 + 156u);
    const u32 v1 = (v0 == 0u ? 32u : static_cast<u32>(__builtin_clz(v0)));
    const u32 v2 = (v1 >> 5);
    return v2;
}

[[maybe_unused]] u32 leafFn_030ac2ec(u32 a0) {
    const u32 v0 = (a0 >> 1);
    const u32 v1 = (0x55550000u | 0x5555u);
    const u32 v2 = (v1 & v0);
    const u32 v3 = (a0 - v2);
    const u32 v4 = static_cast<u32>(0x33330000u + 13107u);
    const u32 v5 = (v3 >> 2);
    const u32 v6 = (v4 & v3);
    const u32 v7 = (v4 & v5);
    const u32 v8 = (v6 + v7);
    const u32 v9 = (v8 >> 4);
    const u32 v10 = (0x0f0f0000u | 0x0f0fu);
    const u32 v11 = (v8 + v9);
    const u32 v12 = (v10 & v11);
    const u32 v13 = (v12 >> 8);
    const u32 v14 = (v12 + v13);
    const u32 v15 = (v14 >> 16);
    const u32 v16 = (v14 + v15);
    const u32 v17 = (v16 & 0x0000003fu);
    return v17;
}

[[maybe_unused]] u32 leafFn_030ac4a4(u32 a0) {
    const u32 v0 = (((a0 << 8) | (a0 >> 24)) & 0x00ffffffu);
    const u32 v1 = (((a0 << 24) | (a0 >> 8)) & 0x0000ff00u);
    const u32 v2 = ((v0 & ~0xff000000u) | (((a0 << 24) | (a0 >> 8)) & 0xff000000u));
    const u32 v3 = ((v1 & ~0xffff00ffu) | (v2 & 0xffff00ffu));
    return v3;
}

[[maybe_unused]] u32 leafFn_030ac4bc(u32 a0, u32 a1) {
    const u32 v0 = (a1 << 24);
    const u32 v1 = (a1 & 0x00ff0000u);
    const u32 v2 = ((v0 & ~0x00ff0000u) | (((a1 << 8) | (a1 >> 24)) & 0x00ff0000u));
    const u32 v3 = ((0x00000000u & ~0x0000ff00u) | (((a1 << 24) | (a1 >> 8)) & 0x0000ff00u));
    const u32 v4 = (v1 << 24);
    const u32 v5 = (v2 | v3);
    const u32 v6 = (a1 & 0xff000000u);
    const u32 v7 = (v6 << 8);
    const u32 v8 = ((0x00000000u & ~0x000000ffu) | (((a1 << 8) | (a1 >> 24)) & 0x000000ffu));
    const u32 v9 = (a0 >> 24);
    const u32 v10 = (v4 | v7);
    const u32 v11 = (((a0 << 24) | (a0 >> 8)) & 0x0000ff00u);
    const u32 v12 = (v10 | v9);
    const u32 v13 = (v12 | v11);
    const u32 v14 = ((0x00000000u & ~0x00ff0000u) | (((a0 << 8) | (a0 >> 24)) & 0x00ff0000u));
    const u32 v15 = (a0 & 0x0000ff00u);
    const u32 v16 = (v5 | v8);
    const u32 v17 = (v13 | v14);
    const u32 v18 = (a0 & 0x000000ffu);
    const u32 v19 = (v15 >> 24);
    const u32 v20 = (v18 >> 8);
    const u32 v21 = (v16 | v19);
    const u32 v22 = ((0x00000000u & ~0xff000000u) | (((a0 << 24) | (a0 >> 8)) & 0xff000000u));
    const u32 v23 = (v21 | v20);
    (void)(v17 | v22);
    return v23;
}

[[maybe_unused]] void leafFn_030b1f4c(u8* a0) {
    writeU32(a0 + 20u, 0x00000000u);
    writeU32(a0 + 28u, 0x00000002u);
    writeU8(a0 + 24u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 16u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
}

[[maybe_unused]] u32 leafFn_030b4a80(u8* a0, u8* a1) {
    const u32 v0 = readU16(a0);
    const u32 v1 = readU16(a1);
    const u32 v2 = (v0 - v1);
    return v2;
}

[[maybe_unused]] void leafFn_030beba0(u8* a0, u32 a1, u32 a2) {
    writeU32(a0 + 20u, a1);
    writeU32(a0 + 28u, a2);
    writeU8(a0 + 32u, static_cast<u8>(0x00000001u));
    writeU32(a0 + 24u, 0x00000000u);
}

[[maybe_unused]] void leafFn_030bebbc(u8* a0) {
    writeU32(a0 + 20u, 0x00000000u);
    writeU32(a0 + 24u, 0x00000001u);
    writeU32(a0 + 28u, 0x00000000u);
    writeU8(a0 + 32u, static_cast<u8>(0x00000001u));
}

[[maybe_unused]] void leafFn_030bee28(u8* a0, u8* a1) {
    const u32 f0 = readU32(a0 + 36u);
    const u32 f1 = readU32(a0 + 32u);
    const u32 f2 = readU32(a0 + 40u);
    writeU32(a1, f1);
    writeU32(a1 + 4u, f0);
    writeU32(a1 + 8u, f2);
}

[[maybe_unused]] void leafFn_030bee44(u8* a0, u8* a1) {
    const u32 f0 = readU32(a0 + 4u);
    const u32 f1 = readU32(a0);
    const u32 f2 = readU32(a0 + 8u);
    writeU32(a1, f1);
    writeU32(a1 + 4u, f0);
    writeU32(a1 + 8u, f2);
}

[[maybe_unused]] void leafFn_030bee60(u8* a0, u8* a1) {
    const u32 f0 = readU32(a0 + 20u);
    const u32 f1 = readU32(a0 + 16u);
    const u32 f2 = readU32(a0 + 24u);
    writeU32(a1, f1);
    writeU32(a1 + 4u, f0);
    writeU32(a1 + 8u, f2);
}

[[maybe_unused]] void leafFn_030c197c(u8* a0, u8* a1) {
    const u32 f0 = readU32(a0 + 176u);
    writeU32(a1, f0);
    const u32 f1 = readU32(a0 + 180u);
    writeU32(a1 + 4u, f1);
}

[[maybe_unused]] void leafFn_030c2758(u8* a0, u8* a1) {
    const u32 f0 = readU32(a0 + 228u);
    writeU32(a1, f0);
    const u32 f1 = readU32(a0 + 232u);
    writeU32(a1 + 4u, f1);
}

[[maybe_unused]] void leafFn_030df838(u8* a0) {
    writeU32(a0 + 104u, 0x00000005u);
    writeU32(a0 + 124u, 0x00000000u);
    writeU32(a0 + 120u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
}

[[maybe_unused]] u32 leafFn_030df858(u32 a0, u32 a1, u8* a2) {
    writeU32(a2, 0x00000000u);
    return 0x00000001u;
}

[[maybe_unused]] u32 leafFn_030dffac(u8* a0, u32 a1) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = (v0 ^ a1);
    const u32 v2 = (v1 == 0u ? 32u : static_cast<u32>(__builtin_clz(v1)));
    const u32 v3 = (v2 >> 5);
    return v3;
}

[[maybe_unused]] void leafFn_03c92f6c(u8* a0) {
    writeU32(a0 + 28u, 0x00000000u);
    writeU8(a0 + 16u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 36u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 32u, 0x00000000u);
    writeU32(a0 + 24u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0, 0x00000000u);
    writeU32(a0 + 20u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03c93858(u8* a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    writeU32(a0 + 100u, a3);
    writeU32(a0 + 88u, a4);
    writeU32(a0 + 96u, a2);
}

[[maybe_unused]] void leafFn_03c93d60(u8* a0) {
    writeU32(a0 + 20u, 0x00000000u);
    writeU32(a0 + 32u, 0x00000000u);
    writeU8(a0 + 4u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 16u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 36u, 0x00000000u);
    writeU8(a0 + 40u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 28u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
    writeU8(a0 + 5u, static_cast<u8>(0x00000000u));
    writeU32(a0, 0x00000000u);
    writeU32(a0 + 24u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03c9409c(u8* a0) {
    writeU32(a0 + 48u, 0x00000000u);
    writeU32(a0 + 68u, 0x00000000u);
    writeU32(a0 + 56u, 0x00000000u);
    writeU32(a0 + 72u, 0x00000000u);
    writeU32(a0 + 52u, 0x00000000u);
    writeU32(a0 + 64u, 0x00000000u);
    writeU32(a0 + 76u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03c965e4(u8* a0) {
    writeU8(a0 + 86u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 40u, 0x00000064u);
    writeU32(a0 + 56u, 0x00000000u);
    writeU32(a0 + 44u, 0x00000064u);
    writeU32(a0 + 64u, 0x00000000u);
    writeU32(a0 + 48u, 0x00000064u);
    writeU32(a0 + 52u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 68u, 0x00000000u);
    writeU32(a0 + 24u, 0x00000000u);
    writeU32(a0 + 36u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0 + 72u, 0x00000000u);
    writeU32(a0 + 4u, 0x00000000u);
    writeU32(a0 + 32u, 0x00000000u);
    writeU32(a0, 0x00000000u);
    writeU32(a0 + 76u, 0x00000000u);
    writeU32(a0 + 20u, 0x00000000u);
    writeU32(a0 + 80u, 0x00000000u);
    writeU8(a0 + 85u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 60u, 0x00000000u);
    writeU8(a0 + 84u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void leafFn_03c98df4(u8* a0) {
    writeU32(a0 + 4u, 0x00000000u);
    writeU32(a0, 0x00000000u);
}

[[maybe_unused]] void leafFn_03c9a438(u8* a0) {
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0 + 16u, 0xffffffffu);
    writeU32(a0 + 4u, 0x00000000u);
    writeU32(a0 + 20u, 0xffffffffu);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0, 0x00000000u);
}

[[maybe_unused]] void leafFn_03c9db60(u8* a0) {
    writeU32(a0 + 60u, 0x00000000u);
    writeU32(a0 + 64u, 0x00000000u);
    writeU32(a0 + 52u, 0x00000000u);
    writeU8(a0 + 48u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 56u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03ca0e10(u8* a0) {
    writeU8(a0 + 76u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 64u, 0xffffffffu);
    writeU8(a0 + 50u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 68u, 0xffffffffu);
    writeU32(a0 + 8u, 0x00000000u);
    writeU8(a0 + 57u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 78u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 49u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 60u, 0x00000000u);
    writeU8(a0 + 56u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 79u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 48u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 72u, 0x00000000u);
    writeU8(a0 + 77u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 52u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03ca1b24(u8* a0) {
    writeU32(a0 + 60u, 0x00000000u);
    writeU16(a0 + 56u, static_cast<u16>(0x00000000u));
    writeU16(a0 + 64u, static_cast<u16>(0x00000000u));
}

[[maybe_unused]] void leafFn_03ca2a68(u8* a0, u32 a1, u32 a2, u32 a3) {
    writeU8(a0 + 1049u, static_cast<u8>(a2));
    writeU8(a0 + 1050u, static_cast<u8>(a3));
    writeU8(a0 + 1048u, static_cast<u8>(a1));
}

[[maybe_unused]] void leafFn_03ca2b04(u8* a0, u32 a1, u32 a2, u32 a3) {
    writeU8(a0 + 1072u, static_cast<u8>(a2));
    writeU8(a0 + 1073u, static_cast<u8>(a3));
    writeU8(a0 + 1071u, static_cast<u8>(a1));
}

[[maybe_unused]] u32 leafFn_03ca3c88(u8* a0) {
    const u32 v0 = readU8(a0 + 2369u);
    const u32 v1 = readU8(a0 + 2370u);
    const u32 v2 = (((v0 << 8) | (v0 >> 24)) & 0x0000ff00u);
    const u32 v3 = (v2 | v1);
    return v3;
}

[[maybe_unused]] void leafFn_03ca63cc(u8* a0) {
    writeU32(a0 + 60u, 0x00000000u);
    writeU16(a0 + 56u, static_cast<u16>(0x00000000u));
    writeU16(a0 + 64u, static_cast<u16>(0x00000000u));
}

[[maybe_unused]] void leafFn_03ca6a1c(u8* a0) {
    writeU8(a0 + 52u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 64u, 0x0000000au);
    writeU32(a0 + 160u, 0x00000000u);
    writeU32(a0 + 72u, 0x00000000u);
    writeU32(a0 + 68u, 0x00000000u);
    writeU32(a0 + 48u, 0x00000000u);
    writeU32(a0 + 56u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03ca75dc(u8* a0) {
    writeU16(a0 + 56u, static_cast<u16>(0x00000000u));
    writeU32(a0 + 60u, 0x00000000u);
    writeU16(a0 + 64u, static_cast<u16>(0x00000000u));
}

[[maybe_unused]] void leafFn_03cb33e0(u8* a0) {
    writeU32(a0, 0x00000000u);
    writeU32(a0 + 4u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03cb7cb8(u8* a0) {
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 48u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03cb8e58(u8* a0) {
    writeU32(a0 + 48u, 0x00000000u);
    writeU32(a0 + 52u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03cba6f4(u8* a0) {
    writeU16(a0 + 56u, static_cast<u16>(0x00000000u));
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0 + 52u, 0x00000000u);
    writeU8(a0 + 48u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void leafFn_03cbadd8(u8* a0) {
    writeU16(a0 + 56u, static_cast<u16>(0x00000000u));
    writeU32(a0 + 60u, 0x00000000u);
    writeU16(a0 + 64u, static_cast<u16>(0x00000000u));
}

[[maybe_unused]] void leafFn_03cbb60c(u8* a0) {
    writeU32(a0 + 72u, 0x00000000u);
    writeU32(a0 + 68u, 0x00000000u);
    writeU32(a0 + 56u, 0x00000000u);
    writeU32(a0 + 64u, 0x00000000u);
    writeU32(a0 + 60u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03cbcd00(u8* a0) {
    writeU32(a0 + 56u, 0x00000000u);
    writeU32(a0 + 84u, 0x00000000u);
    writeU32(a0 + 64u, 0x00000000u);
    writeU32(a0 + 68u, 0x00000000u);
    writeU32(a0 + 60u, 0x00000000u);
    writeU32(a0 + 80u, 0x00000000u);
    writeU32(a0 + 72u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03cbd59c(u8* a0) {
    writeU32(a0 + 12u, 0x00000000u);
    writeU8(a0 + 89u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 48u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 64u, 0x00000000u);
    writeU32(a0 + 72u, 0x00000000u);
    writeU32(a0 + 76u, 0x00000000u);
    writeU32(a0 + 52u, 0x00000000u);
    writeU32(a0 + 80u, 0x00000000u);
    writeU32(a0 + 84u, 0x00000000u);
    writeU32(a0 + 56u, 0x00000000u);
    writeU8(a0 + 90u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 88u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 68u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03cbdfd4(u8* a0) {
    writeU32(a0 + 56u, 0x00000000u);
    writeU32(a0 + 84u, 0x00000000u);
    writeU32(a0 + 60u, 0x00000000u);
    writeU32(a0 + 64u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03cbeae8(u8* a0) {
    writeU32(a0 + 28u, 0xffffffffu);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 16u, 0xffffffffu);
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0 + 20u, 0xffffffffu);
    writeU32(a0, 0xffffffffu);
    writeU32(a0 + 24u, 0xffffffffu);
    writeU32(a0 + 4u, 0xffffffffu);
}

[[maybe_unused]] void leafFn_03cc0398(u8* a0) {
    writeU32(a0 + 48u, 0x00000000u);
    writeU32(a0 + 52u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03cc1888(u8* a0) {
    writeU8(a0 + 16u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 48u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 56u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 52u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03cc4000(u8* a0) {
    writeU32(a0 + 456u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0 + 52u, 0x00000000u);
    writeU8(a0 + 48u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void leafFn_03cc48ac(u8* a0) {
    writeU8(a0 + 316u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 308u, 0x0000000au);
    writeU32(a0 + 324u, 0x00000000u);
    writeU8(a0 + 320u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 8u, 0x00000000u);
    writeU8(a0 + 315u, static_cast<u8>(0x00000000u));
    writeU16(a0 + 312u, static_cast<u16>(0x00000000u));
    writeU16(a0 + 318u, static_cast<u16>(0x00000000u));
    writeU32(a0 + 300u, 0x00000000u);
    writeU8(a0 + 296u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 314u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void leafFn_03cc5380(u8* a0) {
    writeU32(a0 + 60u, 0x00000000u);
    writeU32(a0 + 56u, 0x00000000u);
    writeU32(a0 + 68u, 0x00000000u);
    writeU32(a0 + 64u, 0x00000000u);
    writeU8(a0 + 48u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 52u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03cc6294(u8* a0) {
    writeU32(a0 + 56u, 0x00000000u);
    writeU32(a0 + 60u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03cc6cec(u8* a0) {
    writeU8(a0 + 66u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 60u, 0x0000000au);
    writeU8(a0 + 48u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 65u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 52u, 0x00000000u);
    writeU8(a0 + 64u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void leafFn_03cc77f4(u8* a0) {
    writeU32(a0 + 244u, 0x00000000u);
    writeU32(a0 + 228u, 0x0000000au);
    writeU8(a0 + 233u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 240u, 0x00000000u);
    writeU32(a0 + 220u, 0x00000000u);
    writeU32(a0 + 236u, 0x00000000u);
    writeU8(a0 + 216u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 234u, static_cast<u8>(0x00000000u));
}

} // namespace

BOTW_EXPORT(0x0308ecec, &leafFn_0308ecec);
BOTW_EXPORT(0x03097e28, &leafFn_03097e28);
BOTW_EXPORT(0x030a58b4, &leafFn_030a58b4);
BOTW_EXPORT(0x030a5900, &leafFn_030a5900);
BOTW_EXPORT(0x030a7dbc, &leafFn_030a7dbc);
BOTW_EXPORT(0x030a8dfc, &leafFn_030a8dfc);
BOTW_EXPORT(0x030ab4d0, &leafFn_030ab4d0);
BOTW_EXPORT(0x030ac2ec, &leafFn_030ac2ec);
BOTW_EXPORT(0x030ac4a4, &leafFn_030ac4a4);
BOTW_EXPORT(0x030ac4bc, &leafFn_030ac4bc);
BOTW_EXPORT(0x030b1f4c, &leafFn_030b1f4c);
BOTW_EXPORT(0x030b4a80, &leafFn_030b4a80);
BOTW_EXPORT(0x030beba0, &leafFn_030beba0);
BOTW_EXPORT(0x030bebbc, &leafFn_030bebbc);
BOTW_EXPORT(0x030df838, &leafFn_030df838);
BOTW_EXPORT(0x030df858, &leafFn_030df858);
BOTW_EXPORT(0x030dffac, &leafFn_030dffac);
BOTW_EXPORT(0x03c92f6c, &leafFn_03c92f6c);
BOTW_EXPORT(0x03c93858, &leafFn_03c93858);
BOTW_EXPORT(0x03c93d60, &leafFn_03c93d60);
BOTW_EXPORT(0x03c9409c, &leafFn_03c9409c);
BOTW_EXPORT(0x03c965e4, &leafFn_03c965e4);
BOTW_EXPORT(0x03c98df4, &leafFn_03c98df4);
BOTW_EXPORT(0x03c9a438, &leafFn_03c9a438);
BOTW_EXPORT(0x03c9db60, &leafFn_03c9db60);
BOTW_EXPORT(0x03ca0e10, &leafFn_03ca0e10);
BOTW_EXPORT(0x03ca1b24, &leafFn_03ca1b24);
BOTW_EXPORT(0x03ca2a68, &leafFn_03ca2a68);
BOTW_EXPORT(0x03ca2b04, &leafFn_03ca2b04);
BOTW_EXPORT(0x03ca3c88, &leafFn_03ca3c88);
BOTW_EXPORT(0x03ca63cc, &leafFn_03ca63cc);
BOTW_EXPORT(0x03ca6a1c, &leafFn_03ca6a1c);
BOTW_EXPORT(0x03ca75dc, &leafFn_03ca75dc);
BOTW_EXPORT(0x03cb33e0, &leafFn_03cb33e0);
BOTW_EXPORT(0x03cb7cb8, &leafFn_03cb7cb8);
BOTW_EXPORT(0x03cb8e58, &leafFn_03cb8e58);
BOTW_EXPORT(0x03cba6f4, &leafFn_03cba6f4);
BOTW_EXPORT(0x03cbadd8, &leafFn_03cbadd8);
BOTW_EXPORT(0x03cbb60c, &leafFn_03cbb60c);
BOTW_EXPORT(0x03cbcd00, &leafFn_03cbcd00);
BOTW_EXPORT(0x03cbd59c, &leafFn_03cbd59c);
BOTW_EXPORT(0x03cbdfd4, &leafFn_03cbdfd4);
BOTW_EXPORT(0x03cbeae8, &leafFn_03cbeae8);
BOTW_EXPORT(0x03cc0398, &leafFn_03cc0398);
BOTW_EXPORT(0x03cc1888, &leafFn_03cc1888);
BOTW_EXPORT(0x03cc4000, &leafFn_03cc4000);
BOTW_EXPORT(0x03cc48ac, &leafFn_03cc48ac);
BOTW_EXPORT(0x03cc5380, &leafFn_03cc5380);
BOTW_EXPORT(0x03cc6294, &leafFn_03cc6294);
BOTW_EXPORT(0x03cc6cec, &leafFn_03cc6cec);
BOTW_EXPORT(0x03cc77f4, &leafFn_03cc77f4);
