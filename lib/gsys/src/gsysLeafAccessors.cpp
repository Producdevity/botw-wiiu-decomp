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

[[maybe_unused]] void leafFn_039a24f4(u8* a0) {
    const u32 v0 = readU32(a0);
    const u32 v1 = static_cast<u32>(v0 + 48u);
    writeU32(a0, v1);
}

[[maybe_unused]] u32 leafFn_039a2f7c(u8* a0, u8* a1) {
    const u32 v0 = readU32(a0 + 272u);
    const u32 v1 = readU32(a1 + 272u);
    const u32 v2 = (v0 - v1);
    return v2;
}

[[maybe_unused]] void leafFn_039ad644(u8* a0) {
    const u32 v0 = readU32(a0);
    const u32 v1 = static_cast<u32>(v0 + 4u);
    writeU32(a0, v1);
}

[[maybe_unused]] void leafFn_039ad6b4(u8* a0) {
    const u32 v0 = readU32(a0);
    const u32 v1 = static_cast<u32>(v0 + 580u);
    writeU32(a0, v1);
}

[[maybe_unused]] u32 leafFn_039ad980(u8* a0) {
    const u32 v0 = readU32(a0);
    const u32 v1 = readU32(a0 + 8u);
    const u32 v2 = (v0 << 2);
    const u32 v3 = (v1 + v2);
    return v3;
}

[[maybe_unused]] u32 leafFn_039b9ec4(u8* a0) {
    const u32 v0 = readU8(a0 + 36u);
    const u32 v1 = (v0 ^ 0x0001u);
    const u32 v2 = (v1 & 0x000000ffu);
    return v2;
}

[[maybe_unused]] void leafFn_039bb23c(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = static_cast<u32>(v0 + 16u);
    writeU32(a0 + 4u, v1);
}

[[maybe_unused]] void leafFn_039bb3ec(u8* a0) {
    const u32 v0 = readU32(a0 + 4u);
    const u32 v1 = static_cast<u32>(v0 + 88u);
    writeU32(a0 + 4u, v1);
}

[[maybe_unused]] void leafFn_039c8af4(u8* a0) {
    const u32 v0 = readU32(a0);
    const u32 v1 = static_cast<u32>(v0 + 4u);
    writeU32(a0, v1);
}

[[maybe_unused]] void leafFn_039c8b1c(u8* a0) {
    const u32 v0 = readU32(a0);
    const u32 v1 = static_cast<u32>(v0 + 276u);
    writeU32(a0, v1);
}

[[maybe_unused]] u32 leafFn_039c97b4(u8* a0) {
    const u32 v0 = readU32(a0);
    const u32 v1 = readU32(a0 + 8u);
    const u32 v2 = (v0 << 2);
    const u32 v3 = (v1 + v2);
    return v3;
}

[[maybe_unused]] void leafFn_039d8794(u8* a0) {
    writeU16(a0 + 468u, static_cast<u16>(0xffffffffu));
    const u32 v0 = static_cast<u32>(0x00010000u - 1u);
    writeU16(a0 + 482u, static_cast<u16>(0x00000000u));
    writeU16(a0 + 480u, static_cast<u16>(v0));
    writeU32(a0 + 472u, 0x00000000u);
}

[[maybe_unused]] void leafFn_039d89bc(u8* a0) {
    writeU16(a0 + 492u, static_cast<u16>(0xffffffffu));
    const u32 v0 = static_cast<u32>(0x00010000u - 1u);
    writeU16(a0 + 506u, static_cast<u16>(0x00000000u));
    writeU16(a0 + 504u, static_cast<u16>(v0));
    writeU32(a0 + 496u, 0x00000000u);
}

[[maybe_unused]] void leafFn_039e3fd8(u8* a0) {
    writeU32(a0, 0x00000000u);
    writeU32(a0 + 4u, 0x00000000u);
}

[[maybe_unused]] void leafFn_039e4040(u8* a0, u8* a1) {
    const u32 v0 = readU32(a0);
    writeU32(a1, v0);
    const u32 v1 = readU32(a0 + 4u);
    writeU32(a1 + 4u, v1);
}

[[maybe_unused]] void leafFn_039e409c(u8* a0, u32 a1, u32 a2) {
    const u32 v0 = readU32(a0);
    const u32 v1 = (v0 << 2);
    u8* v2 = a0 + v1;
    writeU32(v2 + 4u, a1);
    const u32 v3 = readU32(a0);
    const u32 v4 = (v3 << 2);
    u8* v5 = a0 + v4;
    writeU32(v5 + 132u, a2);
    const u32 v6 = readU32(a0);
    const u32 v7 = static_cast<u32>(v6 + 1u);
    writeU32(a0, v7);
}

[[maybe_unused]] u32 leafFn_039e5678(u32 a0, u32 a1, u32 a2) {
    const u32 v0 = static_cast<u32>(static_cast<s32>(a1) * 12);
    const u32 v1 = (a0 * a1);
    const u32 v2 = static_cast<u32>(static_cast<s32>(v1) * 12);
    const u32 v3 = static_cast<u32>(v0 + 3u);
    const u32 v4 = (v3 & 0xfffffffcu);
    const u32 v5 = (a0 * a2);
    const u32 v6 = (v2 + v4);
    const u32 v7 = static_cast<u32>(v6 + 3u);
    const u32 v8 = static_cast<u32>(static_cast<s32>(v5) * 60);
    const u32 v9 = (v7 & 0xfffffffcu);
    const u32 v10 = static_cast<u32>(static_cast<s32>(a0) * 68);
    const u32 v11 = (v10 + v8);
    const u32 v12 = (v11 + v9);
    const u32 v13 = static_cast<u32>(v12 + 3u);
    const u32 v14 = (v13 >> 2);
    const u32 v15 = (a2 + v14);
    const u32 v16 = (v15 << 2);
    const u32 v17 = static_cast<u32>(v16 + 3u);
    const u32 v18 = (v17 & 0xfffffffcu);
    return v18;
}

[[maybe_unused]] void leafFn_03a12fc8(u8* a0) {
    const u32 v0 = readU32(a0 + 804u);
    const u32 v1 = (v0 == 0u ? 32u : static_cast<u32>(__builtin_clz(v0)));
    const u32 v2 = (v1 >> 5);
    writeU8(a0 + 836u, static_cast<u8>(v2));
}

[[maybe_unused]] u32 leafFn_03a1b630(u32 a0, u32 a1) {
    const u32 v0 = static_cast<u32>(static_cast<s32>(a1) * 52);
    const u32 v1 = static_cast<u32>(a0 + 28u);
    const u32 v2 = (v1 + v0);
    const u32 v3 = static_cast<u32>(v2 + 4u);
    return v3;
}

[[maybe_unused]] u32 leafFn_03a1b664(u8* a0, u32 a1) {
    const u32 v0 = static_cast<u32>(static_cast<s32>(a1) * 52);
    const u32 v1 = readU8(a0 + 184u);
    u8* v2 = a0 + 28u;
    const u32 v3 = (v1 << 3);
    u8* v4 = v2 + v0;
    u8* v5 = v4 + v3;
    const u32 v6 = readU32(v5 + 28u);
    const u32 v7 = readU32(v5 + 32u);
    const u32 v8 = readU32(v4 + 44u);
    const u32 v9 = (v7 - v6);
    const u32 v10 = (v8 - v9);
    return v10;
}

[[maybe_unused]] void leafFn_03a235e0(u8* a0) {
    writeU16(a0 + 4u, static_cast<u16>(0xffffffffu));
    writeU32(a0, 0xffffffffu);
}

[[maybe_unused]] u32 leafFn_03a24480(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1 + 136u);
    const u32 v1 = readU32(a0 + 136u);
    const u32 v2 = (v0 - v1);
    return v2;
}

[[maybe_unused]] void leafFn_03a24574(u8* a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    writeU32(a0 + 24u, a3);
    writeU32(a0 + 20u, a2);
    writeU32(a0 + 28u, a4);
    writeU32(a0 + 16u, a1);
}

[[maybe_unused]] void leafFn_03a36fdc(u8* a0, u8* a1) {
    const u32 v0 = readU8(a1 + 8u);
    writeU8(a0, static_cast<u8>(v0));
    const u32 v1 = readU8(a1 + 9u);
    writeU8(a0 + 1u, static_cast<u8>(v1));
    const u32 v2 = readU8(a1 + 10u);
    writeU8(a0 + 2u, static_cast<u8>(v2));
    const u32 v3 = readU8(a1 + 11u);
    writeU8(a0 + 3u, static_cast<u8>(v3));
}

[[maybe_unused]] void leafFn_03a38d9c(u8* a0, u8* a1) {
    const u32 v0 = readU32(a1);
    writeU32(a0, v0);
    const u32 v1 = readU32(a1 + 4u);
    writeU32(a0 + 4u, v1);
}

[[maybe_unused]] void leafFn_03a397a0(u8* a0) {
    const u32 v0 = readU32(a0 + 40u);
    const u32 v1 = static_cast<u32>(v0 - 1u);
    writeU32(a0 + 40u, v1);
}

[[maybe_unused]] void leafFn_03a397ec(u8* a0) {
    const u32 v0 = readU32(a0 + 40u);
    const u32 v1 = static_cast<u32>(v0 - 1u);
    writeU32(a0 + 40u, v1);
}

[[maybe_unused]] u8* leafFn_03a39dac(u8* a0, u32 a1, u32 a2) {
    writeU8(a0 + 9u, static_cast<u8>(a2));
    writeU16(a0 + 4u, static_cast<u16>(0x00000080u));
    const u32 v0 = (a1 ^ 0x0001u);
    writeU16(a0, static_cast<u16>(0x0000000eu));
    writeU8(a0 + 8u, static_cast<u8>(v0));
    writeU16(a0 + 2u, static_cast<u16>(0x00000000u));
    writeU16(a0 + 6u, static_cast<u16>(0x00000002u));
    u8* v1 = a0 + 10u;
    return v1;
}

[[maybe_unused]] u8* leafFn_03a39de0(u8* a0, u32 a1) {
    writeU16(a0 + 8u, static_cast<u16>(a1));
    writeU16(a0 + 2u, static_cast<u16>(0x00000000u));
    writeU16(a0 + 6u, static_cast<u16>(0x00000002u));
    writeU16(a0 + 4u, static_cast<u16>(0x00000081u));
    u8* v0 = a0 + 10u;
    writeU16(a0, static_cast<u16>(0x0000000eu));
    return v0;
}

[[maybe_unused]] u8* leafFn_03a39e10(u8* a0, u32 a1) {
    writeU16(a0 + 8u, static_cast<u16>(a1));
    writeU16(a0 + 2u, static_cast<u16>(0x00000000u));
    writeU16(a0 + 6u, static_cast<u16>(0x00000002u));
    writeU16(a0 + 4u, static_cast<u16>(0x00000082u));
    u8* v0 = a0 + 10u;
    writeU16(a0, static_cast<u16>(0x0000000eu));
    return v0;
}

[[maybe_unused]] u8* leafFn_03a39ed4(u8* a0, u32 a1) {
    writeU16(a0 + 8u, static_cast<u16>(a1));
    writeU16(a0, static_cast<u16>(0x0000000eu));
    writeU16(a0 + 2u, static_cast<u16>(0x00000000u));
    writeU16(a0 + 6u, static_cast<u16>(0x00000002u));
    u8* v0 = a0 + 10u;
    writeU16(a0 + 4u, static_cast<u16>(0x00000002u));
    return v0;
}

[[maybe_unused]] void leafFn_03a3b258(u32 a0, u8* a1, u8* a2) {
    writeU16(a1, static_cast<u16>(0x00000000u));
    writeU16(a2, static_cast<u16>(0x00000000u));
}

[[maybe_unused]] void leafFn_03a4d604(u8* a0) {
    const u32 v0 = readU8(a0 + 12u);
    const u32 v1 = (v0 | 0x0001u);
    writeU8(a0 + 12u, static_cast<u8>(v1));
}

[[maybe_unused]] void leafFn_03a4d614(u8* a0) {
    const u32 v0 = readU8(a0 + 12u);
    const u32 v1 = (v0 & 0xfffffffeu);
    writeU8(a0 + 12u, static_cast<u8>(v1));
}

[[maybe_unused]] void leafFn_03a4d6c8(u8* a0) {
    writeU32(a0, 0x00000000u);
    writeU32(a0 + 4u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03a4d91c(u8* a0) {
    const u32 v0 = readU8(a0 + 16u);
    writeU16(a0 + 18u, static_cast<u16>(0x00000000u));
    const u32 v1 = (v0 & 0xfffffffeu);
    writeU32(a0 + 12u, 0x00000000u);
    writeU8(a0 + 16u, static_cast<u8>(v1));
    writeU32(a0 + 20u, 0x00000000u);
    writeU32(a0, 0x00000000u);
    writeU32(a0 + 4u, 0x00000000u);
    writeU32(a0 + 8u, 0x00000000u);
}

[[maybe_unused]] void leafFn_03a4dce4(u8* a0, u32 a1, u32 a2, u32 a3) {
    writeU32(a0 + 4u, a2);
    writeU32(a0 + 8u, a3);
    writeU32(a0, a1);
}

} // namespace

BOTW_EXPORT(0x039a24f4, &leafFn_039a24f4);
BOTW_EXPORT(0x039a2f7c, &leafFn_039a2f7c);
BOTW_EXPORT(0x039ad644, &leafFn_039ad644);
BOTW_EXPORT(0x039ad6b4, &leafFn_039ad6b4);
BOTW_EXPORT(0x039ad980, &leafFn_039ad980);
BOTW_EXPORT(0x039b9ec4, &leafFn_039b9ec4);
BOTW_EXPORT(0x039bb23c, &leafFn_039bb23c);
BOTW_EXPORT(0x039bb3ec, &leafFn_039bb3ec);
BOTW_EXPORT(0x039c8af4, &leafFn_039c8af4);
BOTW_EXPORT(0x039c8b1c, &leafFn_039c8b1c);
BOTW_EXPORT(0x039c97b4, &leafFn_039c97b4);
BOTW_EXPORT(0x039d8794, &leafFn_039d8794);
BOTW_EXPORT(0x039d89bc, &leafFn_039d89bc);
BOTW_EXPORT(0x039e3fd8, &leafFn_039e3fd8);
BOTW_EXPORT(0x039e4040, &leafFn_039e4040);
BOTW_EXPORT(0x039e5678, &leafFn_039e5678);
BOTW_EXPORT(0x03a12fc8, &leafFn_03a12fc8);
BOTW_EXPORT(0x03a1b630, &leafFn_03a1b630);
BOTW_EXPORT(0x03a235e0, &leafFn_03a235e0);
BOTW_EXPORT(0x03a24480, &leafFn_03a24480);
BOTW_EXPORT(0x03a24574, &leafFn_03a24574);
BOTW_EXPORT(0x03a36fdc, &leafFn_03a36fdc);
BOTW_EXPORT(0x03a38d9c, &leafFn_03a38d9c);
BOTW_EXPORT(0x03a397a0, &leafFn_03a397a0);
BOTW_EXPORT(0x03a397ec, &leafFn_03a397ec);
BOTW_EXPORT(0x03a39dac, &leafFn_03a39dac);
BOTW_EXPORT(0x03a39de0, &leafFn_03a39de0);
BOTW_EXPORT(0x03a39e10, &leafFn_03a39e10);
BOTW_EXPORT(0x03a39ed4, &leafFn_03a39ed4);
BOTW_EXPORT(0x03a3b258, &leafFn_03a3b258);
BOTW_EXPORT(0x03a4d604, &leafFn_03a4d604);
BOTW_EXPORT(0x03a4d614, &leafFn_03a4d614);
BOTW_EXPORT(0x03a4d6c8, &leafFn_03a4d6c8);
BOTW_EXPORT(0x03a4d91c, &leafFn_03a4d91c);
BOTW_EXPORT(0x03a4dce4, &leafFn_03a4dce4);
