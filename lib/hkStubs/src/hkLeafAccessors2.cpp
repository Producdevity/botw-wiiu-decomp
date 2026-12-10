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

[[maybe_unused]] void leafFn_03ce1330(u8* a0, u32 a1, u32 a2) {
    writeU32(a0 + 20u, a2);
    writeU32(a0 + 16u, 0x00000000u);
    writeU32(a0, a1);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0 + 4u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03ce1350(u8* a0, u8* a1) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = readU32(a0 + 8u);
    writeU32(a1 + 4u, v0);
    const u32 v2 = readU32(a0 + 12u);
    const u32 v3 = readU32(a0);
    writeU32(a1 + 8u, v1);
    const u32 v4 = readU32(a0 + 16u);
    writeU32(a1, v3);
    writeU32(a1 + 16u, v4);
    const u32 v5 = readU32(a0 + 20u);
    writeU32(a1 + 12u, v2);
    writeU32(a1 + 20u, v5);
}

[[maybe_unused]] u32 leafFn_03ce1384(u8* a0) {
    const u32 v0 = readU32(a0 + 20u);
    const u32 v1 = readU32(a0 + 16u);
    const u32 v2 = (v0 - v1);
    return v2;
}

[[maybe_unused]] u32 leafFn_03ced6e0(u8* a0, u32 a1) {
    const u32 v0 = readU8(a0 + 8u);
    const u32 v1 = (a1 * v0);
    const u32 v2 = readU32(a0);
    const u32 v3 = (v2 + v1);
    return v3;
}

[[maybe_unused]] u32 leafFn_03e34570(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = static_cast<u32>(static_cast<s32>(v0) * 112);
    const u32 v2 = readU32(a0);
    const u32 v3 = (v2 + v1);
    return v3;
}

[[maybe_unused]] void leafFn_03e743a0(u8* a0, u8* a1) {
    const u32 v0 = readU32(a0 + 116u);
    writeU32(a1, v0);
    const u32 v1 = readU32(a0 + 8u);
    writeU32(a1 + 8u, v1);
    const u32 v2 = readU32(a0 + 108u);
    writeU32(a1 + 12u, v2);
    const u32 v3 = readU32(a0 + 156u);
    writeU32(a1 + 4u, v3);
}

[[maybe_unused]] void leafFn_03e743c4(u8* a0, u8* a1) {
    const u32 v0 = readU32(a0 + 116u);
    writeU32(a1, v0);
    const u32 v1 = readU32(a0 + 8u);
    writeU32(a1 + 8u, v1);
    const u32 v2 = readU32(a0 + 108u);
    writeU32(a1 + 12u, v2);
    const u32 v3 = readU32(a0 + 156u);
    writeU32(a1 + 4u, v3);
}

[[maybe_unused]] u32 leafFn_03e7c844(u8* a0, u32 a1) {
    const u32 v0 = readU32(a0 + 32u);
    const u32 v1 = (a1 * v0);
    const u32 v2 = readU32(a0 + 20u);
    const u32 v3 = (v1 << 2);
    const u32 v4 = (v2 + v3);
    return v4;
}

[[maybe_unused]] void leafFn_03e7edbc(u32 a0, u8* a1) {
    writeU32(a1, 0xffffffffu);
    writeU32(a1 + 4u, 0x00000000u);
    writeU32(a1 + 8u, 0xffffffffu);
}

[[maybe_unused]] void leafFn_03e80880(u8* a0, u8* a1, u8* a2, u8* a3) {
    const u32 v0 = readU32(a1 + 4u);
    const u32 v1 = readU32(a0 + 8u);
    const u32 v2 = static_cast<u32>(static_cast<s32>(v0) * 144);
    const u32 v3 = (v1 + v2);
    writeU32(a2, v3);
    const u32 v4 = readU32(a0 + 12u);
    const u32 v5 = static_cast<u32>(static_cast<s32>(v4) * 144);
    const u32 v6 = readU32(a0 + 8u);
    const u32 v7 = (v6 + v5);
    writeU32(a3, v7);
}

[[maybe_unused]] void leafFn_03e808ac(u8* a0, u32 a1, u8* a2, u8* a3) {
    const u32 v0 = static_cast<u32>(static_cast<s32>(a1) * 144);
    const u32 v1 = readU32(a0 + 8u);
    const u32 v2 = (v1 + v0);
    writeU32(a2, v2);
    const u32 v3 = readU32(a0 + 12u);
    const u32 v4 = static_cast<u32>(static_cast<s32>(v3) * 144);
    const u32 v5 = readU32(a0 + 8u);
    const u32 v6 = (v5 + v4);
    writeU32(a3, v6);
}

[[maybe_unused]] void leafFn_03e96508(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    writeU32(a0, v0);
    const u32 v1 = readU32(a1 + 4u);
    writeU32(a0 + 4u, v1);
    const u32 v2 = readU32(a1 + 8u);
    writeU32(a0 + 8u, v2);
    const u32 v3 = readU32(a1 + 12u);
    writeU32(a0 + 12u, v3);
    const u32 v4 = readU8(a1 + 16u);
    writeU8(a0 + 16u, static_cast<u8>(v4));
    const u32 v5 = readU8(a1 + 17u);
    writeU8(a0 + 17u, static_cast<u8>(v5));
    const u32 v6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(readU16(a1 + 18u))));
    writeU16(a0 + 18u, static_cast<u16>(v6));
}

[[maybe_unused]] u32 leafFn_03e9733c(u8* a0, u32 a1) {
    const u32 v0 = readU8(a0);
    const u32 v1 = (v0 & a1);
    const u32 v2 = (v1 & 0x000000ffu);
    return v2;
}

[[maybe_unused]] u32 leafFn_03eafac0(u32 a0, u32 a1, u8* a2) {
    const u32 v0 = readU32(a2);
    const u32 v1 = (a1 + v0);
    const u32 v2 = (v1 << 2);
    u8* v3 = a2 + v2;
    const u32 v4 = readU32(v3 + 8u);
    return v4;
}

[[maybe_unused]] u32 leafFn_03eafb58(u8* a0, u8* a1) {
    const u32 v0 = readU8(a1);
    const u32 v1 = readU8(a0);
    const u32 v2 = (v0 ^ v1);
    const u32 v3 = (v2 == 0u ? 32u : static_cast<u32>(__builtin_clz(v2)));
    const u32 v4 = (v3 >> 5);
    return v4;
}

[[maybe_unused]] u8* leafFn_03eafb70(u32 a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = (v0 + v0);
    const u32 v2 = static_cast<u32>(v0 + 3u);
    const u32 v3 = (v1 << 2);
    const u32 v4 = (v2 & 0xfffffffcu);
    const u32 v5 = (v3 + v4);
    const u32 v6 = static_cast<u32>(v5 + 8u);
    u8* v7 = a1 + v6;
    return v7;
}

[[maybe_unused]] void leafFn_03eafc8c(u8* a0, u32 a1) {
    const u32 v0 = readU8(a0);
    const u32 v1 = (v0 | a1);
    writeU8(a0, static_cast<u8>(v1));
}

[[maybe_unused]] void leafFn_03eb438c(u8* a0, u32 a1) {
    const u32 v0 = readU8(a0);
    const u32 v1 = (v0 | a1);
    writeU8(a0, static_cast<u8>(v1));
}

[[maybe_unused]] void leafFn_03ece6b4(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    writeU32(a0, v0);
    const u32 v1 = readU32(a1 + 4u);
    writeU32(a0 + 4u, v1);
    const u32 v2 = readU32(a1 + 8u);
    writeU32(a0 + 8u, v2);
    const u32 v3 = readU32(a1 + 12u);
    writeU32(a0 + 12u, v3);
    const u32 v4 = readU8(a1 + 16u);
    writeU8(a0 + 16u, static_cast<u8>(v4));
    const u32 v5 = readU8(a1 + 17u);
    writeU8(a0 + 17u, static_cast<u8>(v5));
    const u32 v6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(readU16(a1 + 18u))));
    writeU16(a0 + 18u, static_cast<u16>(v6));
}

[[maybe_unused]] u32 leafFn_03ecec1c(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = readU32(a0);
    const u32 v2 = (v0 << 2);
    const u32 v3 = (v1 + v2);
    const u32 v4 = static_cast<u32>(v3 - 4u);
    return v4;
}

[[maybe_unused]] void leafFn_03ecec60(u8* a0, u32 a1) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = (v0 - a1);
    writeU32(a0 + 4u, v1);
}

[[maybe_unused]] u32 leafFn_03ed4d8c(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = static_cast<u32>(static_cast<s32>(v0) * 48);
    const u32 v2 = readU32(a0);
    const u32 v3 = (v2 + v1);
    const u32 v4 = static_cast<u32>(v3 - 48u);
    return v4;
}

[[maybe_unused]] void leafFn_03eeed58(u8* a0, u32 a1) {
    const u32 v0 = readU8(a0);
    const u32 v1 = (v0 | a1);
    writeU8(a0, static_cast<u8>(v1));
}

[[maybe_unused]] void leafFn_03ef7e58(u8* a0) {
    writeU32(a0 + 36u, 0xffffffffu);
    writeU32(a0 + 32u, 0x00000000u);
    writeU8(a0 + 44u, static_cast<u8>(0x00000005u));
}

[[maybe_unused]] u32 leafFn_03f0dad4(u8* a0, u32 a1) {
    const u32 v0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(readU16(a0))));
    const u32 v1 = (v0 & a1);
    const u32 v2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(v1)));
    return v2;
}

[[maybe_unused]] u32 leafFn_03f21a80(u8* a0, u32 a1) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = readU32(a0);
    const u32 v2 = (v0 + a1);
    const u32 v3 = (v0 << 2);
    writeU32(a0 + 4u, v2);
    const u32 v4 = (v1 + v3);
    return v4;
}

[[maybe_unused]] u32 leafFn_03f2a16c(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = readU32(a0);
    const u32 v2 = (v0 << 4);
    const u32 v3 = (v1 + v2);
    const u32 v4 = static_cast<u32>(v3 - 16u);
    return v4;
}

[[maybe_unused]] u32 leafFn_03f2d9f4(u8* a0, u32 a1) {
    const u32 v0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(readU16(a0))));
    const u32 v1 = (v0 & a1);
    const u32 v2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(v1)));
    return v2;
}

[[maybe_unused]] void leafFn_03f3d94c(u8* a0) {
    const u32 v0 = readU32(a0 + 64u);
    const u32 v1 = static_cast<u32>(v0 + 1u);
    writeU32(a0 + 64u, v1);
}

[[maybe_unused]] void leafFn_03f47f6c(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    writeU32(a0, v0);
    const u32 v1 = readU32(a1 + 4u);
    writeU32(a0 + 4u, v1);
}

[[maybe_unused]] u32 leafFn_03f47f80(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = static_cast<u32>(static_cast<s32>(v0) * 48);
    const u32 v2 = readU32(a0 + 8u);
    const u32 v3 = (v2 + v1);
    return v3;
}

[[maybe_unused]] u32 leafFn_03f5f420(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = (v0 == 0u ? 32u : static_cast<u32>(__builtin_clz(v0)));
    const u32 v2 = (v1 >> 5);
    return v2;
}

[[maybe_unused]] void leafFn_03f5f430(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = readU32(a0);
    writeU32(a0, v0);
    writeU32(a1, v1);
}

[[maybe_unused]] void leafFn_03f5f444(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = readU32(a0);
    writeU32(a0, v0);
    writeU32(a1, v1);
}

[[maybe_unused]] u32 leafFn_03f62538(u8* a0, u32 a1) {
    const u32 v0 = static_cast<u32>(static_cast<s32>(static_cast<s16>(readU16(a0))));
    const u32 v1 = (v0 & a1);
    const u32 v2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(v1)));
    return v2;
}

[[maybe_unused]] u32 leafFn_03f62598(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = readU32(a0);
    const u32 v2 = (v0 << 2);
    const u32 v3 = (v1 + v2);
    return v3;
}

[[maybe_unused]] void leafFn_03f6da70(u8* a0, u8* a1, u8* a2) {
    const u32 v0 = readU32(a1);
    const u32 v1 = readU32(a2);
    const u32 v2 = (v0 + v1);
    writeU32(a0, v2);
    const u32 v3 = readU32(a1 + 4u);
    const u32 v4 = readU32(a2 + 4u);
    const u32 v5 = (v3 + v4);
    writeU32(a0 + 4u, v5);
    const u32 v6 = readU32(a1 + 8u);
    const u32 v7 = readU32(a2 + 8u);
    const u32 v8 = (v6 + v7);
    writeU32(a0 + 8u, v8);
    const u32 v9 = readU32(a1 + 12u);
    const u32 v10 = readU32(a2 + 12u);
    const u32 v11 = (v9 + v10);
    writeU32(a0 + 12u, v11);
}

[[maybe_unused]] u32 leafFn_03f7a13c(u32 a0) {
    const u32 v0 = static_cast<u32>(static_cast<s32>(a0) * 12);
    const u32 v1 = static_cast<u32>(0x10480000u - 620u);
    const u32 v2 = (v1 + v0);
    return v2;
}

[[maybe_unused]] u32 leafFn_03f7a278(u32 a0, u32 a1, u32 a2, u32 a3) {
    const u32 v0 = (a3 << 24);
    const u32 v1 = (a0 << 16);
    const u32 v2 = (a1 << 8);
    const u32 v3 = (v0 + v1);
    const u32 v4 = (v3 + v2);
    const u32 v5 = (v4 + a2);
    return v5;
}

[[maybe_unused]] void leafFn_03f7bfe4(u8* a0) {
    writeU32(a0 + 20u, 0x00000000u);
    writeU32(a0, 0x00000000u);
    writeU32(a0 + 40u, 0x00000000u);
    writeU32(a0 + 52u, 0x00000000u);
    writeU32(a0 + 16u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0 + 36u, 0x00000000u);
    writeU32(a0 + 32u, 0x00000000u);
    writeU32(a0 + 4u, 0x00000000u);
    writeU32(a0 + 44u, 0x00000000u);
    writeU32(a0 + 24u, 0x00000000u);
    writeU32(a0 + 48u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03f7e770(u8* a0) {
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0 + 24u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03f8aa18(u8* a0) {
    const u32 v0 = static_cast<u32>(0x10400000u - 8540u);
    writeU32(a0 + 4u, 0x00000000u);
    writeU32(a0, v0);
}

[[maybe_unused]] void leafFn_03f8f2a0(u8* a0) {
    const u32 f0 = readU32(a0 + 16u);
    const u32 f1 = readU32(a0 + 4u);
    writeU32(a0 + 4u, f0);
    const u32 f2 = readU32(a0 + 36u);
    writeU32(a0 + 16u, f1);
    const u32 f3 = readU32(a0 + 8u);
    const u32 f4 = readU32(a0 + 32u);
    writeU32(a0 + 32u, f3);
    writeU32(a0 + 8u, f4);
    const u32 f5 = readU32(a0 + 24u);
    writeU32(a0 + 24u, f2);
    writeU32(a0 + 36u, f5);
}

[[maybe_unused]] void leafFn_03f91c38(u8* a0) {
    const u32 f0 = readU32(a0 + 36u);
    const u32 f1 = readU32(a0 + 4u);
    const u32 f2 = readU32(a0 + 16u);
    writeU32(a0 + 16u, f1);
    writeU32(a0 + 4u, f2);
    const u32 f3 = readU32(a0 + 8u);
    const u32 f4 = readU32(a0 + 32u);
    writeU32(a0 + 32u, f3);
    const u32 f5 = readU32(a0 + 12u);
    const u32 f6 = readU32(a0 + 48u);
    writeU32(a0 + 48u, f5);
    const u32 f7 = readU32(a0 + 24u);
    writeU32(a0 + 24u, f0);
    writeU32(a0 + 36u, f7);
    const u32 f8 = readU32(a0 + 28u);
    const u32 f9 = readU32(a0 + 56u);
    writeU32(a0 + 8u, f4);
    const u32 f10 = readU32(a0 + 52u);
    writeU32(a0 + 52u, f8);
    writeU32(a0 + 28u, f10);
    const u32 f11 = readU32(a0 + 44u);
    writeU32(a0 + 44u, f9);
    writeU32(a0 + 12u, f6);
    writeU32(a0 + 56u, f11);
}

[[maybe_unused]] void leafFn_03fa5530(u8* a0) {
    const u32 v0 = readU16(a0 + 8u);
    const u32 v1 = (v0 | 0x8000u);
    writeU16(a0 + 8u, static_cast<u16>(v1));
}

[[maybe_unused]] void leafFn_03fc33d8(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1 + 4u);
    const u32 v1 = readU32(a1);
    writeU32(a0 + 8u, 0x00000010u);
    writeU32(a0, v1);
    writeU32(a0 + 4u, v0);
}

[[maybe_unused]] u32 leafFn_03fc3ac8(u8* a0) {
    const u32 v0 = readU32(a0);
    const u32 v1 = readU32(a0 + 4u);
    const u32 v2 = static_cast<u32>(v0 + 8u);
    const u32 v3 = (v1 << 2);
    const u32 v4 = (v2 + v3);
    return v4;
}

[[maybe_unused]] u32 leafFn_03fd2318(u8* a0, u8* a1, u8* a2) {
    const u32 v0 = readU32(a1 + 32u);
    const u32 v1 = readU32(a0 + 36u);
    const u32 v2 = readU32(a0 + 32u);
    const u32 v3 = readU32(a2 + 36u);
    const u32 v4 = (v0 - v2);
    const u32 v5 = readU32(a2 + 32u);
    const u32 v6 = (v3 - v1);
    const u32 v7 = readU32(a1 + 36u);
    const u32 v8 = (v4 * v6);
    const u32 v9 = (v7 - v1);
    const u32 v10 = (v5 - v2);
    const u32 v11 = (v9 * v10);
    const u32 v12 = (v8 - v11);
    return v12;
}

[[maybe_unused]] void leafFn_03fdb360(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = readU32(a0);
    writeU32(a0, v0);
    const u32 v2 = readU32(a1 + 4u);
    writeU32(a1, v1);
    const u32 v3 = readU32(a0 + 4u);
    writeU32(a0 + 4u, v2);
    const u32 v4 = readU32(a1 + 8u);
    writeU32(a1 + 4u, v3);
    const u32 v5 = readU32(a0 + 8u);
    writeU32(a0 + 8u, v4);
    writeU32(a1 + 8u, v5);
}

[[maybe_unused]] u32 leafFn_03fec4ec(u32 a0, u32 a1) {
    const u32 v0 = static_cast<u32>(a0 + 8u);
    const u32 v1 = (a1 << 2);
    const u32 v2 = (v0 + v1);
    return v2;
}

[[maybe_unused]] u32 leafFn_03fec534(u8* a0) {
    const u32 v0 = readU32(a0);
    const u32 v1 = readU32(a0 + 4u);
    const u32 v2 = static_cast<u32>(v0 + 8u);
    const u32 v3 = (v1 << 2);
    const u32 v4 = (v2 + v3);
    return v4;
}

[[maybe_unused]] void leafFn_03ff18c4(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = readU32(a0);
    writeU32(a0, v0);
    const u32 v2 = readU32(a1 + 4u);
    writeU32(a1, v1);
    const u32 v3 = readU32(a0 + 4u);
    writeU32(a0 + 4u, v2);
    const u32 v4 = readU32(a1 + 8u);
    writeU32(a1 + 4u, v3);
    const u32 v5 = readU32(a0 + 8u);
    writeU32(a0 + 8u, v4);
    writeU32(a1 + 8u, v5);
}

[[maybe_unused]] u32 leafFn_04017a68(u32 a0, u8* a1, u32 a2) {
    writeU8(a1, static_cast<u8>(0x00000000u));
    return a2;
}

[[maybe_unused]] void leafFn_040296cc(u8* a0, u32 a1, u32 a2) {
    writeU32(a0, a1);
    writeU32(a0 + 4u, a2);
    writeU32(a0 + 8u, 0x00000010u);
}

[[maybe_unused]] u32 leafFn_040296f0(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = readU32(a0);
    const u32 v2 = (v0 << 1);
    const u32 v3 = (v1 + v2);
    const u32 v4 = static_cast<u32>(v3 - 2u);
    return v4;
}

[[maybe_unused]] void leafFn_04029708(u8* a0, u32 a1) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = (v0 - a1);
    writeU32(a0 + 4u, v1);
}

[[maybe_unused]] u32 leafFn_040362c0(u8* a0) {
    const u32 v0 = readU32(a0 + 28u);
    const u32 v1 = readU16(a0 + 38u);
    const u32 v2 = (v0 - v1);
    return v2;
}

[[maybe_unused]] u32 leafFn_04036620(u8* a0) {
    const u32 v0 = readU8(a0 + 20u);
    const u32 v1 = (v0 == 0u ? 32u : static_cast<u32>(__builtin_clz(v0)));
    const u32 v2 = (v1 >> 5);
    return v2;
}

[[maybe_unused]] u32 leafFn_04042cf4(u8* a0) {
    const u32 v0 = readU8(a0 + 20u);
    const u32 v1 = (v0 == 0u ? 32u : static_cast<u32>(__builtin_clz(v0)));
    const u32 v2 = (v1 >> 5);
    return v2;
}

[[maybe_unused]] u32 leafFn_04052bbc(u8* a0) {
    const u32 v0 = readU8(a0 + 23u);
    const u32 v1 = static_cast<u32>(static_cast<s32>(v0) * 3);
    const u32 v2 = static_cast<u32>(v1 + 3u);
    return v2;
}

[[maybe_unused]] void leafFn_0405b0e8(u32 a0, u32 a1, u8* a2) {
    writeU32(a2 + 4u, 0x00000001u);
    writeU32(a2, 0x00000020u);
}

[[maybe_unused]] void leafFn_0405e40c(u32 a0, u32 a1, u8* a2) {
    writeU32(a2 + 4u, 0x0000000au);
    writeU32(a2, 0x00000060u);
}

[[maybe_unused]] void leafFn_0406038c(u32 a0, u32 a1, u8* a2) {
    writeU32(a2 + 4u, 0x0000000au);
    writeU32(a2, 0x00000058u);
}

[[maybe_unused]] void leafFn_040618d0(u32 a0, u32 a1, u8* a2) {
    writeU32(a2 + 4u, 0x00000001u);
    writeU32(a2, 0x00000014u);
}

[[maybe_unused]] void leafFn_040626b4(u32 a0, u32 a1, u8* a2) {
    writeU32(a2 + 4u, 0x00000012u);
    writeU32(a2, 0x000000b0u);
}

[[maybe_unused]] void leafFn_040649d4(u32 a0, u32 a1, u8* a2) {
    writeU32(a2 + 4u, 0x00000013u);
    writeU32(a2, 0x000000c0u);
}

[[maybe_unused]] void leafFn_04064b28(u32 a0, u8* a1) {
    const u32 v0 = static_cast<u32>(a0 + 16u);
    writeU32(a1 + 16u, v0);
    writeU32(a1 + 20u, 0x00000010u);
    writeU32(a1, 0x00000000u);
    writeU32(a1 + 4u, 0x00000180u);
    writeU32(a1 + 12u, 0x00000008u);
    writeU32(a1 + 8u, 0x00000008u);
}

[[maybe_unused]] void leafFn_04064b58(u32 a0, u32 a1, u8* a2) {
    writeU32(a2 + 4u, 0x00000008u);
    writeU32(a2, 0x00000044u);
}

[[maybe_unused]] void leafFn_04068040(u8* a0, u32 a1, u8* a2) {
    const u32 v0 = readU16(a0 + 34u);
    writeU32(a2 + 4u, v0);
    const u32 v1 = readU16(a0 + 32u);
    const u32 v2 = static_cast<u32>(v1 + 52u);
    writeU32(a2, v2);
}

[[maybe_unused]] u32 leafFn_0406f8c8(u8* a0) {
    const u32 v0 = readU16(a0 + 172u);
    const u32 v1 = readU32(a0 + 180u);
    const u32 v2 = (v0 + v1);
    return v2;
}

[[maybe_unused]] void leafFn_04073818(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = readU32(a1 + 4u);
    writeU32(a0, v0);
    writeU32(a0 + 4u, v1);
    const u32 v2 = readU32(a1 + 8u);
    const u32 v3 = readU32(a1 + 12u);
    writeU32(a0 + 8u, v2);
    writeU32(a0 + 12u, v3);
    const u32 v4 = readU32(a1 + 16u);
    const u32 v5 = readU32(a1 + 20u);
    writeU32(a0 + 16u, v4);
    writeU32(a0 + 20u, v5);
    const u32 v6 = readU32(a1 + 24u);
    const u32 v7 = readU32(a1 + 28u);
    writeU32(a0 + 24u, v6);
    writeU32(a0 + 28u, v7);
}

[[maybe_unused]] void leafFn_04083c34(u32 a0, u32 a1, u8* a2) {
    writeU32(a2, 0x00000000u);
    writeU32(a2 + 4u, 0x00000000u);
}

[[maybe_unused]] u32 leafFn_0409ad48(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = readU32(a0);
    const u32 v2 = (v0 << 2);
    const u32 v3 = (v1 + v2);
    const u32 v4 = static_cast<u32>(v3 - 4u);
    return v4;
}

[[maybe_unused]] void leafFn_0409aec4(u8* a0, u32 a1) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = (v0 - a1);
    writeU32(a0 + 4u, v1);
}

[[maybe_unused]] void leafFn_040a9224(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = readU32(a0);
    writeU32(a0, v0);
    writeU32(a1, v1);
}

[[maybe_unused]] void leafFn_040a924c(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = readU32(a0);
    writeU32(a0, v0);
    const u32 v2 = readU32(a1 + 4u);
    writeU32(a1, v1);
    const u32 v3 = readU32(a0 + 4u);
    writeU32(a0 + 4u, v2);
    const u32 v4 = readU32(a1 + 8u);
    writeU32(a1 + 4u, v3);
    const u32 v5 = readU32(a0 + 8u);
    writeU32(a0 + 8u, v4);
    writeU32(a1 + 8u, v5);
}

[[maybe_unused]] void leafFn_040b9190(u8* a0, u32 a1) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = (v0 - a1);
    writeU32(a0 + 4u, v1);
}

[[maybe_unused]] void leafFn_040ba3b8(u8* a0, u8* a1) {
    const u32 v0 = readU16(a1);
    const u32 v1 = readU16(a0);
    writeU16(a0, static_cast<u16>(v0));
    writeU16(a1, static_cast<u16>(v1));
}

[[maybe_unused]] void leafFn_040ba7ac(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = readU32(a0);
    writeU32(a0, v0);
    const u32 v2 = readU32(a1 + 4u);
    writeU32(a1, v1);
    const u32 v3 = readU32(a0 + 4u);
    writeU32(a0 + 4u, v2);
    const u32 v4 = readU32(a1 + 8u);
    writeU32(a1 + 4u, v3);
    const u32 v5 = readU32(a0 + 8u);
    writeU32(a0 + 8u, v4);
    writeU32(a1 + 8u, v5);
}

[[maybe_unused]] u32 leafFn_040c71fc(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = readU32(a0 + 8u);
    const u32 v2 = (v0 + v1);
    return v2;
}

[[maybe_unused]] void leafFn_040dab90(u8* a0, u32 a1) {
    const u32 v0 = readU32(a0 + 24u);
    writeU32(a0 + 28u, a1);
    const u32 v1 = static_cast<u32>(v0 + 1u);
    writeU32(a0 + 24u, v1);
}

[[maybe_unused]] void leafFn_040daba4(u8* a0, u32 a1) {
    const u32 v0 = readU32(a0 + 24u);
    writeU32(a0 + 28u, a1);
    const u32 v1 = static_cast<u32>(v0 - 1u);
    writeU32(a0 + 24u, v1);
}

[[maybe_unused]] void leafFn_040f7ba8(u8* a0, u32 a1, u32 a2, u32 a3) {
    writeU32(a0 + 4u, a2);
    writeU32(a0 + 8u, a3);
    writeU32(a0, a1);
}

[[maybe_unused]] u8* leafFn_0410c708(u8* a0) {
    const u32 v0 = readU32(a0 + 8u);
    const u32 v1 = static_cast<u32>(v0 + 1u);
    const u32 v2 = (v0 << 6);
    writeU32(a0 + 8u, v1);
    u8* v3 = a0 + v2;
    u8* v4 = v3 + 32u;
    writeU32(v3 + 80u, 0x00000000u);
    return v4;
}

[[maybe_unused]] void leafFn_04114b1c(u8* a0, u8* a1) {
    const u32 f0 = readU32(a1);
    const u32 f1 = readU32(a0);
    writeU32(a0, f0);
    writeU32(a1, f1);
}

[[maybe_unused]] u32 leafFn_041240bc(u32 a0, u32 a1, u32 a2) {
    const u32 v0 = (a1 ^ a2);
    const u32 v1 = (0u - a0);
    const u32 v2 = (v0 & v1);
    const u32 v3 = (a1 ^ v2);
    return v3;
}

[[maybe_unused]] u32 leafFn_041bcad4(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = readU32(a0);
    const u32 v2 = (v0 << 4);
    const u32 v3 = (v1 + v2);
    return v3;
}

[[maybe_unused]] void leafFn_041bcea8(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1 + 4u);
    const u32 v1 = readU32(a1);
    writeU32(a0 + 8u, 0x00000010u);
    writeU32(a0, v1);
    writeU32(a0 + 4u, v0);
}

[[maybe_unused]] void leafFn_041d48e0(u8* a0, u32 a1) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = (v0 - a1);
    writeU32(a0 + 4u, v1);
}

[[maybe_unused]] void leafFn_041e4a54(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = readU32(a0);
    writeU32(a0, v0);
    const u32 v2 = readU32(a1 + 4u);
    writeU32(a1, v1);
    const u32 v3 = readU32(a0 + 4u);
    writeU32(a0 + 4u, v2);
    const u32 v4 = readU32(a1 + 8u);
    writeU32(a1 + 4u, v3);
    const u32 v5 = readU32(a0 + 8u);
    writeU32(a0 + 8u, v4);
    writeU32(a1 + 8u, v5);
}

[[maybe_unused]] void leafFn_041e4a88(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = readU32(a0);
    writeU32(a0, v0);
    const u32 v2 = readU32(a1 + 4u);
    writeU32(a1, v1);
    const u32 v3 = readU32(a0 + 4u);
    writeU32(a0 + 4u, v2);
    const u32 v4 = readU32(a1 + 8u);
    writeU32(a1 + 4u, v3);
    const u32 v5 = readU32(a0 + 8u);
    writeU32(a0 + 8u, v4);
    writeU32(a1 + 8u, v5);
}

[[maybe_unused]] void leafFn_041e4abc(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    const u32 v1 = readU32(a0);
    writeU32(a0, v0);
    const u32 v2 = readU32(a1 + 4u);
    writeU32(a1, v1);
    const u32 v3 = readU32(a0 + 4u);
    writeU32(a0 + 4u, v2);
    const u32 v4 = readU32(a1 + 8u);
    writeU32(a1 + 4u, v3);
    const u32 v5 = readU32(a0 + 8u);
    writeU32(a0 + 8u, v4);
    writeU32(a1 + 8u, v5);
}

[[maybe_unused]] u32 leafFn_04213640(u8* a0) {
    const u32 v0 = readU32(a0 + 28u);
    const u32 v1 = readU32(a0 + 32u);
    const u32 v2 = (v0 + v1);
    return v2;
}

[[maybe_unused]] void leafFn_04215a48(u8* a0, u32 a1) {
    writeU32(a0, a1);
    writeU16(a0 + 20u, static_cast<u16>(0x00000000u));
    writeU8(a0 + 22u, static_cast<u8>(0x00000010u));
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 16u, 0x00000000u);
    writeU8(a0 + 13u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 14u, static_cast<u8>(0x00000000u));
    writeU8(a0 + 12u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 4u, 0x00000000u);
}

[[maybe_unused]] void leafFn_04216228(u8* a0, u8* a1) {
    const u32 f0 = readU32(a1);
    writeU32(a0, f0);
    const u32 f1 = readU32(a1 + 16u);
    writeU32(a0 + 4u, f1);
    const u32 f2 = readU32(a1 + 32u);
    writeU32(a0 + 8u, f2);
    const u32 f3 = readU32(a1 + 4u);
    writeU32(a0 + 12u, f3);
    const u32 f4 = readU32(a1 + 20u);
    writeU32(a0 + 16u, f4);
    const u32 f5 = readU32(a1 + 36u);
    writeU32(a0 + 20u, f5);
    const u32 f6 = readU32(a1 + 8u);
    writeU32(a0 + 24u, f6);
    const u32 f7 = readU32(a1 + 24u);
    writeU32(a0 + 28u, f7);
    const u32 f8 = readU32(a1 + 40u);
    writeU32(a0 + 32u, f8);
    const u32 f9 = readU32(a1 + 12u);
    writeU32(a0 + 36u, f9);
    const u32 f10 = readU32(a1 + 28u);
    writeU32(a0 + 40u, f10);
    const u32 f11 = readU32(a1 + 44u);
    writeU32(a0 + 44u, f11);
}

[[maybe_unused]] void leafFn_04217c14(u8* a0, u32 a1) {
    const u32 v0 = readU32(a0 + 36u);
    const u32 v1 = ((v0 & ~0x000000ffu) | (a1 & 0x000000ffu));
    writeU32(a0 + 36u, v1);
}

[[maybe_unused]] void leafFn_04218444(u8* a0) {
    writeU32(a0, 0x00000000u);
    writeU32(a0 + 4u, 0x00000000u);
}

[[maybe_unused]] void leafFn_04255f4c(u8* a0, u32 a1) {
    const u32 v0 = readU8(a0);
    const u32 v1 = (v0 | a1);
    writeU8(a0, static_cast<u8>(v1));
}

[[maybe_unused]] u32 leafFn_0425742c(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    const u32 v0 = (a3 - a1);
    const u32 v1 = (a4 - a0);
    const u32 v2 = (v0 * v1);
    const u32 v3 = (a5 - a1);
    const u32 v4 = (a2 - a0);
    const u32 v5 = (v4 * v3);
    const u32 v6 = (v2 - v5);
    const u32 v7 = (0u - v6);
    return v7;
}

[[maybe_unused]] void leafFn_042576cc(u8* a0, u8* a1) {
    const u32 v0 = readU32(a0 + 68u);
    const u32 v1 = readU32(a1 + 68u);
    const u32 v2 = (((v0 << 16) | (v0 >> 16)) & 0x00000fffu);
    const u32 v3 = ((v1 & ~0x0fff0000u) | (((v2 << 16) | (v2 >> 16)) & 0x0fff0000u));
    writeU32(a1 + 68u, v3);
    const u32 v4 = readU16(a0 + 70u);
    writeU16(a1 + 70u, static_cast<u16>(v4));
}

[[maybe_unused]] u32 leafFn_0425775c(u8* a0, u8* a1, u8* a2) {
    const u32 v0 = readU32(a0 + 8u);
    const u32 v1 = readU32(a0 + 12u);
    const u32 v2 = readU32(a2 + 8u);
    const u32 v3 = readU32(a1 + 12u);
    const u32 v4 = (v2 - v0);
    const u32 v5 = readU32(a2 + 12u);
    const u32 v6 = (v3 - v1);
    const u32 v7 = readU32(a1 + 8u);
    const u32 v8 = (v6 * v4);
    const u32 v9 = (v7 - v0);
    const u32 v10 = (v5 - v1);
    const u32 v11 = (v9 * v10);
    const u32 v12 = (v8 - v11);
    const u32 v13 = (0u - v12);
    return v13;
}

[[maybe_unused]] u32 leafFn_0425a844(u8* a0) {
    const u32 v0 = readU32(a0);
    const u32 v1 = readU32(a0 + 4u);
    const u32 v2 = static_cast<u32>(v0 + 8u);
    const u32 v3 = (v1 << 2);
    const u32 v4 = (v2 + v3);
    return v4;
}

[[maybe_unused]] u32 leafFn_0426b184(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = readU32(a0);
    const u32 v2 = (v0 << 2);
    const u32 v3 = (v1 + v2);
    const u32 v4 = static_cast<u32>(v3 - 4u);
    return v4;
}

[[maybe_unused]] void leafFn_0426b1a4(u8* a0, u32 a1) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = (v0 - a1);
    writeU32(a0 + 4u, v1);
}

[[maybe_unused]] void leafFn_0426cd4c(u8* a0) {
    const u32 v0 = readU32(a0 + 228u);
    const u32 v1 = static_cast<u32>(v0 + 3u);
    const u32 v2 = (v1 & 0xfffffffcu);
    writeU32(a0 + 228u, v2);
}

[[maybe_unused]] u32 leafFn_04270480(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = readU32(a0);
    const u32 v2 = (v0 << 1);
    const u32 v3 = (v1 + v2);
    const u32 v4 = static_cast<u32>(v3 - 2u);
    return v4;
}

[[maybe_unused]] void leafFn_0427213c(u8* a0) {
    const u32 v0 = readU8(a0 + 3u);
    const u32 v1 = readU8(a0 + 1u);
    const u32 v2 = readU8(a0 + 2u);
    writeU8(a0 + 2u, static_cast<u8>(v1));
    writeU8(a0 + 1u, static_cast<u8>(v2));
    const u32 v3 = readU8(a0);
    writeU8(a0, static_cast<u8>(v0));
    writeU8(a0 + 3u, static_cast<u8>(v3));
}

[[maybe_unused]] void leafFn_04272164(u8* a0) {
    const u32 v0 = readU8(a0 + 4u);
    const u32 v1 = readU8(a0 + 1u);
    const u32 v2 = readU8(a0);
    writeU8(a0, static_cast<u8>(v1));
    writeU8(a0 + 1u, static_cast<u8>(v2));
    const u32 v3 = readU8(a0 + 5u);
    const u32 v4 = readU8(a0 + 2u);
    const u32 v5 = readU8(a0 + 3u);
    writeU8(a0 + 3u, static_cast<u8>(v4));
    writeU8(a0 + 4u, static_cast<u8>(v3));
    writeU8(a0 + 2u, static_cast<u8>(v5));
    writeU8(a0 + 5u, static_cast<u8>(v0));
}

[[maybe_unused]] void leafFn_04272198(u8* a0) {
    const u32 v0 = readU8(a0 + 8u);
    const u32 v1 = readU8(a0 + 11u);
    writeU8(a0 + 11u, static_cast<u8>(v0));
    writeU8(a0 + 8u, static_cast<u8>(v1));
    const u32 v2 = readU8(a0 + 7u);
    const u32 v3 = readU8(a0 + 4u);
    writeU8(a0 + 4u, static_cast<u8>(v2));
    const u32 v4 = readU8(a0 + 5u);
    const u32 v5 = readU8(a0 + 15u);
    const u32 v6 = readU8(a0 + 12u);
    writeU8(a0 + 12u, static_cast<u8>(v5));
    const u32 v7 = readU8(a0 + 13u);
    writeU8(a0 + 7u, static_cast<u8>(v3));
    const u32 v8 = readU8(a0 + 6u);
    writeU8(a0 + 6u, static_cast<u8>(v4));
    const u32 v9 = readU8(a0 + 1u);
    const u32 v10 = readU8(a0 + 2u);
    writeU8(a0 + 2u, static_cast<u8>(v9));
    const u32 v11 = readU8(a0 + 9u);
    const u32 v12 = readU8(a0 + 10u);
    writeU8(a0 + 10u, static_cast<u8>(v11));
    const u32 v13 = readU8(a0 + 14u);
    writeU8(a0 + 14u, static_cast<u8>(v7));
    writeU8(a0 + 5u, static_cast<u8>(v8));
    const u32 v14 = readU8(a0);
    const u32 v15 = readU8(a0 + 3u);
    writeU8(a0 + 3u, static_cast<u8>(v14));
    writeU8(a0 + 13u, static_cast<u8>(v13));
    writeU8(a0 + 1u, static_cast<u8>(v10));
    writeU8(a0, static_cast<u8>(v15));
    writeU8(a0 + 9u, static_cast<u8>(v12));
    writeU8(a0 + 15u, static_cast<u8>(v6));
}

[[maybe_unused]] u32 leafFn_0428035c(u8* a0, u8* a1) {
    const u32 v0 = readU32(a0 + 12u);
    const u32 v1 = readU32(a1 + 16u);
    const u32 v2 = (v0 - v1);
    return v2;
}

[[maybe_unused]] u32 leafFn_04289ac8(u8* a0, u32 a1) {
    const u32 v0 = readU8(a0);
    const u32 v1 = (v0 & a1);
    const u32 v2 = (v1 & 0x000000ffu);
    return v2;
}

[[maybe_unused]] void leafFn_042985d4(u8* a0, u8* a1, u8* a2) {
    const u32 v0 = readU32(a2 + 24u);
    const u32 v1 = readU32(a1 + 24u);
    const u32 v2 = readU32(a1 + 28u);
    const u32 v3 = (v1 & v0);
    const u32 v4 = readU32(a2 + 28u);
    const u32 v5 = (v2 & v4);
    writeU32(a0 + 24u, v3);
    writeU32(a0 + 28u, v5);
    const u32 v6 = readU32(a1 + 16u);
    const u32 v7 = readU32(a2 + 16u);
    const u32 v8 = readU32(a2 + 20u);
    const u32 v9 = (v6 & v7);
    const u32 v10 = readU32(a1 + 20u);
    const u32 v11 = (v10 & v8);
    writeU32(a0 + 16u, v9);
    writeU32(a0 + 20u, v11);
    const u32 v12 = readU32(a1 + 8u);
    const u32 v13 = readU32(a2 + 8u);
    const u32 v14 = readU32(a2 + 12u);
    const u32 v15 = (v12 & v13);
    const u32 v16 = readU32(a1 + 12u);
    const u32 v17 = (v16 & v14);
    writeU32(a0 + 8u, v15);
    writeU32(a0 + 12u, v17);
    const u32 v18 = readU32(a2);
    const u32 v19 = readU32(a1);
    const u32 v20 = readU32(a2 + 4u);
    const u32 v21 = (v19 & v18);
    const u32 v22 = readU32(a1 + 4u);
    const u32 v23 = (v22 & v20);
    writeU32(a0, v21);
    writeU32(a0 + 4u, v23);
}

[[maybe_unused]] u32 leafFn_042db254(u8* a0) {
    const u32 v0 = readU8(a0 + 20u);
    const u32 v1 = (v0 == 0u ? 32u : static_cast<u32>(__builtin_clz(v0)));
    const u32 v2 = (v1 >> 5);
    return v2;
}

[[maybe_unused]] u32 leafFn_042dfd70(u8* a0) {
    const u32 v0 = readU8(a0 + 20u);
    const u32 v1 = (v0 == 0u ? 32u : static_cast<u32>(__builtin_clz(v0)));
    const u32 v2 = (v1 >> 5);
    return v2;
}

[[maybe_unused]] u32 leafFn_042ec6b0(u8* a0) {
    const u32 v0 = readU8(a0 + 20u);
    const u32 v1 = (v0 == 0u ? 32u : static_cast<u32>(__builtin_clz(v0)));
    const u32 v2 = (v1 >> 5);
    return v2;
}

[[maybe_unused]] u32 leafFn_042ec7a4(u8* a0) {
    const u32 v0 = readU32(a0);
    const u32 v1 = readU32(a0 + 4u);
    const u32 v2 = (v0 + v1);
    const u32 v3 = static_cast<u32>(v2 - 1u);
    return v3;
}

[[maybe_unused]] u32 leafFn_042ec8cc(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = readU32(a0);
    const u32 v2 = (v0 << 1);
    const u32 v3 = (v1 + v2);
    const u32 v4 = static_cast<u32>(v3 - 2u);
    return v4;
}

[[maybe_unused]] void leafFn_042ecbd8(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    writeU32(a0, v0);
    const u32 v1 = static_cast<u32>(static_cast<s32>(static_cast<s16>(readU16(a1 + 4u))));
    writeU16(a0 + 4u, static_cast<u16>(v1));
    const u32 v2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(readU16(a1 + 6u))));
    writeU16(a0 + 6u, static_cast<u16>(v2));
    const u32 v3 = readU32(a1 + 8u);
    writeU32(a0 + 8u, v3);
}

[[maybe_unused]] u32 leafFn_042ee35c(u8* a0) {
    const u32 v0 = readU8(a0 + 20u);
    const u32 v1 = (v0 == 0u ? 32u : static_cast<u32>(__builtin_clz(v0)));
    const u32 v2 = (v1 >> 5);
    return v2;
}

[[maybe_unused]] u32 leafFn_042f20e8(u8* a0) {
    const u32 v0 = readU8(a0 + 20u);
    const u32 v1 = (v0 == 0u ? 32u : static_cast<u32>(__builtin_clz(v0)));
    const u32 v2 = (v1 >> 5);
    return v2;
}

[[maybe_unused]] u32 leafFn_042f5e64(u8* a0) {
    const u32 v0 = readU8(a0 + 20u);
    const u32 v1 = (v0 == 0u ? 32u : static_cast<u32>(__builtin_clz(v0)));
    const u32 v2 = (v1 >> 5);
    return v2;
}

[[maybe_unused]] u32 leafFn_042f95a4(u8* a0) {
    const u32 v0 = readU8(a0 + 20u);
    const u32 v1 = (v0 == 0u ? 32u : static_cast<u32>(__builtin_clz(v0)));
    const u32 v2 = (v1 >> 5);
    return v2;
}

[[maybe_unused]] u32 leafFn_042fa8d8(u8* a0) {
    const u32 v0 = readU8(a0 + 20u);
    const u32 v1 = (v0 == 0u ? 32u : static_cast<u32>(__builtin_clz(v0)));
    const u32 v2 = (v1 >> 5);
    return v2;
}

[[maybe_unused]] u32 leafFn_04302720(u8* a0) {
    const u32 v0 = readU8(a0 + 20u);
    const u32 v1 = (v0 == 0u ? 32u : static_cast<u32>(__builtin_clz(v0)));
    const u32 v2 = (v1 >> 5);
    return v2;
}

[[maybe_unused]] void leafFn_04305354(u32 a0, u32 a1, u8* a2) {
    writeU32(a2 + 4u, 0x00000003u);
    writeU32(a2, 0x0000001cu);
}

[[maybe_unused]] void leafFn_04305a98(u32 a0, u32 a1, u8* a2) {
    writeU32(a2 + 4u, 0x0000000eu);
    writeU32(a2, 0x00000078u);
}

[[maybe_unused]] void leafFn_043070f4(u32 a0, u32 a1, u8* a2) {
    writeU32(a2 + 4u, 0x00000003u);
    writeU32(a2, 0x0000001cu);
}

[[maybe_unused]] void leafFn_04317004(u8* a0, u32 a1, u8* a2) {
    const u32 v0 = readU32(a0 + 40u);
    const u32 v1 = (v0 << 3);
    writeU32(a2 + 4u, v0);
    writeU32(a2, v1);
}

[[maybe_unused]] void leafFn_043188d0(u8* a0, u32 a1, u8* a2) {
    const u32 v0 = readU32(a0 + 36u);
    const u32 v1 = static_cast<u32>(static_cast<s32>(v0) * 6);
    const u32 v2 = static_cast<u32>(v0 + 3u);
    const u32 v3 = (v2 & 0xfffffffcu);
    const u32 v4 = (v1 << 3);
    const u32 v5 = (v0 << 4);
    const u32 v6 = (v4 + v3);
    const u32 v7 = (v6 + v5);
    writeU32(a2 + 4u, v1);
    writeU32(a2, v7);
}

[[maybe_unused]] u32 leafFn_04344b54(u8* a0) {
    writeU32(a0, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 4u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
    return 0xffffffffu;
}

} // namespace

BOTW_EXPORT(0x03ce1330, &leafFn_03ce1330);
BOTW_EXPORT(0x03ce1350, &leafFn_03ce1350);
BOTW_EXPORT(0x03ce1384, &leafFn_03ce1384);
BOTW_EXPORT(0x03ced6e0, &leafFn_03ced6e0);
BOTW_EXPORT(0x03e34570, &leafFn_03e34570);
BOTW_EXPORT(0x03e743a0, &leafFn_03e743a0);
BOTW_EXPORT(0x03e743c4, &leafFn_03e743c4);
BOTW_EXPORT(0x03e7c844, &leafFn_03e7c844);
BOTW_EXPORT(0x03e7edbc, &leafFn_03e7edbc);
BOTW_EXPORT(0x03e80880, &leafFn_03e80880);
BOTW_EXPORT(0x03e808ac, &leafFn_03e808ac);
BOTW_EXPORT(0x03e96508, &leafFn_03e96508);
BOTW_EXPORT(0x03e9733c, &leafFn_03e9733c);
BOTW_EXPORT(0x03eafb58, &leafFn_03eafb58);
BOTW_EXPORT(0x03eafb70, &leafFn_03eafb70);
BOTW_EXPORT(0x03eafc8c, &leafFn_03eafc8c);
BOTW_EXPORT(0x03eb438c, &leafFn_03eb438c);
BOTW_EXPORT(0x03ece6b4, &leafFn_03ece6b4);
BOTW_EXPORT(0x03ecec1c, &leafFn_03ecec1c);
BOTW_EXPORT(0x03ecec60, &leafFn_03ecec60);
BOTW_EXPORT(0x03ed4d8c, &leafFn_03ed4d8c);
BOTW_EXPORT(0x03eeed58, &leafFn_03eeed58);
BOTW_EXPORT(0x03ef7e58, &leafFn_03ef7e58);
BOTW_EXPORT(0x03f0dad4, &leafFn_03f0dad4);
BOTW_EXPORT(0x03f21a80, &leafFn_03f21a80);
BOTW_EXPORT(0x03f2a16c, &leafFn_03f2a16c);
BOTW_EXPORT(0x03f2d9f4, &leafFn_03f2d9f4);
BOTW_EXPORT(0x03f3d94c, &leafFn_03f3d94c);
BOTW_EXPORT(0x03f47f6c, &leafFn_03f47f6c);
BOTW_EXPORT(0x03f47f80, &leafFn_03f47f80);
BOTW_EXPORT(0x03f5f420, &leafFn_03f5f420);
BOTW_EXPORT(0x03f5f430, &leafFn_03f5f430);
BOTW_EXPORT(0x03f5f444, &leafFn_03f5f444);
BOTW_EXPORT(0x03f62538, &leafFn_03f62538);
BOTW_EXPORT(0x03f62598, &leafFn_03f62598);
BOTW_EXPORT(0x03f6da70, &leafFn_03f6da70);
BOTW_EXPORT(0x03f7a13c, &leafFn_03f7a13c);
BOTW_EXPORT(0x03f7a278, &leafFn_03f7a278);
BOTW_EXPORT(0x03f7bfe4, &leafFn_03f7bfe4);
BOTW_EXPORT(0x03f7e770, &leafFn_03f7e770);
BOTW_EXPORT(0x03f8aa18, &leafFn_03f8aa18);
BOTW_EXPORT(0x03fa5530, &leafFn_03fa5530);
BOTW_EXPORT(0x03fc33d8, &leafFn_03fc33d8);
BOTW_EXPORT(0x03fc3ac8, &leafFn_03fc3ac8);
BOTW_EXPORT(0x03fd2318, &leafFn_03fd2318);
BOTW_EXPORT(0x03fdb360, &leafFn_03fdb360);
BOTW_EXPORT(0x03fec4ec, &leafFn_03fec4ec);
BOTW_EXPORT(0x03fec534, &leafFn_03fec534);
BOTW_EXPORT(0x03ff18c4, &leafFn_03ff18c4);
BOTW_EXPORT(0x04017a68, &leafFn_04017a68);
BOTW_EXPORT(0x040296cc, &leafFn_040296cc);
BOTW_EXPORT(0x040296f0, &leafFn_040296f0);
BOTW_EXPORT(0x04029708, &leafFn_04029708);
BOTW_EXPORT(0x040362c0, &leafFn_040362c0);
BOTW_EXPORT(0x04036620, &leafFn_04036620);
BOTW_EXPORT(0x04042cf4, &leafFn_04042cf4);
BOTW_EXPORT(0x04052bbc, &leafFn_04052bbc);
BOTW_EXPORT(0x0405b0e8, &leafFn_0405b0e8);
BOTW_EXPORT(0x0405e40c, &leafFn_0405e40c);
BOTW_EXPORT(0x0406038c, &leafFn_0406038c);
BOTW_EXPORT(0x040618d0, &leafFn_040618d0);
BOTW_EXPORT(0x040626b4, &leafFn_040626b4);
BOTW_EXPORT(0x040649d4, &leafFn_040649d4);
BOTW_EXPORT(0x04064b28, &leafFn_04064b28);
BOTW_EXPORT(0x04064b58, &leafFn_04064b58);
BOTW_EXPORT(0x04068040, &leafFn_04068040);
BOTW_EXPORT(0x0406f8c8, &leafFn_0406f8c8);
BOTW_EXPORT(0x04073818, &leafFn_04073818);
BOTW_EXPORT(0x04083c34, &leafFn_04083c34);
BOTW_EXPORT(0x0409ad48, &leafFn_0409ad48);
BOTW_EXPORT(0x0409aec4, &leafFn_0409aec4);
BOTW_EXPORT(0x040a9224, &leafFn_040a9224);
BOTW_EXPORT(0x040a924c, &leafFn_040a924c);
BOTW_EXPORT(0x040b9190, &leafFn_040b9190);
BOTW_EXPORT(0x040ba3b8, &leafFn_040ba3b8);
BOTW_EXPORT(0x040ba7ac, &leafFn_040ba7ac);
BOTW_EXPORT(0x040c71fc, &leafFn_040c71fc);
BOTW_EXPORT(0x040dab90, &leafFn_040dab90);
BOTW_EXPORT(0x040daba4, &leafFn_040daba4);
BOTW_EXPORT(0x040f7ba8, &leafFn_040f7ba8);
BOTW_EXPORT(0x041240bc, &leafFn_041240bc);
BOTW_EXPORT(0x041bcad4, &leafFn_041bcad4);
BOTW_EXPORT(0x041bcea8, &leafFn_041bcea8);
BOTW_EXPORT(0x041d48e0, &leafFn_041d48e0);
BOTW_EXPORT(0x041e4a54, &leafFn_041e4a54);
BOTW_EXPORT(0x041e4a88, &leafFn_041e4a88);
BOTW_EXPORT(0x041e4abc, &leafFn_041e4abc);
BOTW_EXPORT(0x04213640, &leafFn_04213640);
BOTW_EXPORT(0x04215a48, &leafFn_04215a48);
BOTW_EXPORT(0x04217c14, &leafFn_04217c14);
BOTW_EXPORT(0x04218444, &leafFn_04218444);
BOTW_EXPORT(0x04255f4c, &leafFn_04255f4c);
BOTW_EXPORT(0x0425742c, &leafFn_0425742c);
BOTW_EXPORT(0x042576cc, &leafFn_042576cc);
BOTW_EXPORT(0x0425775c, &leafFn_0425775c);
BOTW_EXPORT(0x0425a844, &leafFn_0425a844);
BOTW_EXPORT(0x0426b184, &leafFn_0426b184);
BOTW_EXPORT(0x0426b1a4, &leafFn_0426b1a4);
BOTW_EXPORT(0x0426cd4c, &leafFn_0426cd4c);
BOTW_EXPORT(0x04270480, &leafFn_04270480);
BOTW_EXPORT(0x0427213c, &leafFn_0427213c);
BOTW_EXPORT(0x04272164, &leafFn_04272164);
BOTW_EXPORT(0x04272198, &leafFn_04272198);
BOTW_EXPORT(0x0428035c, &leafFn_0428035c);
BOTW_EXPORT(0x04289ac8, &leafFn_04289ac8);
BOTW_EXPORT(0x042985d4, &leafFn_042985d4);
BOTW_EXPORT(0x042db254, &leafFn_042db254);
BOTW_EXPORT(0x042dfd70, &leafFn_042dfd70);
BOTW_EXPORT(0x042ec6b0, &leafFn_042ec6b0);
BOTW_EXPORT(0x042ec7a4, &leafFn_042ec7a4);
BOTW_EXPORT(0x042ec8cc, &leafFn_042ec8cc);
BOTW_EXPORT(0x042ecbd8, &leafFn_042ecbd8);
BOTW_EXPORT(0x042ee35c, &leafFn_042ee35c);
BOTW_EXPORT(0x042f20e8, &leafFn_042f20e8);
BOTW_EXPORT(0x042f5e64, &leafFn_042f5e64);
BOTW_EXPORT(0x042f95a4, &leafFn_042f95a4);
BOTW_EXPORT(0x042fa8d8, &leafFn_042fa8d8);
BOTW_EXPORT(0x04302720, &leafFn_04302720);
BOTW_EXPORT(0x04305354, &leafFn_04305354);
BOTW_EXPORT(0x04305a98, &leafFn_04305a98);
BOTW_EXPORT(0x043070f4, &leafFn_043070f4);
BOTW_EXPORT(0x04317004, &leafFn_04317004);
BOTW_EXPORT(0x043188d0, &leafFn_043188d0);
BOTW_EXPORT(0x04344b54, &leafFn_04344b54);
