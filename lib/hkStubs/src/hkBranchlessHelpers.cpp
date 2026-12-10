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
[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u32 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u16>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] inline void writeGuestU16(u32 addr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u16>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] void branchlessFn_03e34318() {
    writeGuestU8(0x105b90e4u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_03e3b07c() {
    writeGuestU8(0x105b91f4u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_03e51bf4() {
    writeGuestU8(0x105b91f5u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_03e66b18() {
    writeGuestU8(0x105b9b56u, static_cast<u8>(0x00000000u));
    writeGuestU8(0x105b9b55u, static_cast<u8>(0x000000feu));
    writeGuestU8(0x105b9b54u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_03e70074() {
    writeGuestU8(0x105b9b66u, static_cast<u8>(0x00000000u));
    writeGuestU8(0x105b9b65u, static_cast<u8>(0x000000feu));
    writeGuestU8(0x105b9b64u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_03e730a0() {
    writeGuestU8(0x105b9b78u, static_cast<u8>(0x00000000u));
    writeGuestU8(0x105b9b77u, static_cast<u8>(0x000000feu));
    writeGuestU8(0x105b9b76u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] u32 branchlessFn_03ef6ff8(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 40u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03f275c8u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] const u32 v2 = readU32(a0 + 32u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03ee54d0u, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] void branchlessFn_03f98e00() {
    writeGuestU8(0x105bb520u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_03fa4368() {
    writeGuestU8(0x105bb5a4u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_03fe04d8() { writeGuestU32(0x105bbf80u, 0x104005d0u); }

[[maybe_unused]] u32 branchlessFn_03fec488(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 4u);
    [[maybe_unused]] const u32 v1 = readU32(a0 + 8u);
    [[maybe_unused]] const u32 v2 = (v0 << 5);
    [[maybe_unused]] const u32 v3 = readU32(a0 + 12u);
    [[maybe_unused]] const u32 v4 = (v0 ^ v2);
    [[maybe_unused]] const u32 v5 = readU32(a0 + 16u);
    [[maybe_unused]] const u32 v6 = (v4 >> 7);
    [[maybe_unused]] const u32 v7 = (v1 + v3);
    [[maybe_unused]] const u32 v8 = (v4 ^ v6);
    [[maybe_unused]] const u32 v9 = (v7 + v5);
    [[maybe_unused]] const u32 v10 = readU32(a0);
    [[maybe_unused]] const u32 v11 = (v8 << 22);
    writeU32(a0 + 8u, v3);
    [[maybe_unused]] const u32 v12 = (v8 ^ v11);
    [[maybe_unused]] const u32 v13 = static_cast<u32>(v10 + 0x54200000u);
    [[maybe_unused]] const u32 v14 = (v9 >> 31);
    writeU32(a0 + 4u, v12);
    [[maybe_unused]] const u32 v15 = (v9 & 0x7fffffffu);
    writeU32(a0 + 16u, v14);
    [[maybe_unused]] const u32 v16 = static_cast<u32>(v13 + 9131u);
    writeU32(a0 + 12u, v15);
    [[maybe_unused]] const u32 v17 = (v16 + v12);
    writeU32(a0, v16);
    [[maybe_unused]] const u32 v18 = (v17 + v15);
    return v18;
}

[[maybe_unused]] u32 branchlessFn_03fecf14(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0);
    [[maybe_unused]] const u32 v1 = readU32(a0 + 4u);
    return v0;
}

[[maybe_unused]] void branchlessFn_03fed364(u8* a0, u8* a1) {
    [[maybe_unused]] const u32 v0 = readU32(a1);
    [[maybe_unused]] const u32 v1 = readU32(a0);
    writeU32(a0, v0);
    [[maybe_unused]] const u32 v2 = readU32(a1 + 4u);
    [[maybe_unused]] const u32 v3 = readU32(a0 + 4u);
    writeU32(a0 + 4u, v2);
    writeU32(a1, v1);
    writeU32(a1 + 4u, v3);
}

[[maybe_unused]] void branchlessFn_03ff6c5c() {
    writeGuestU8(0x105bc094u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] u32 branchlessFn_0402005c(u32 a0, u32 a1, u8* a2) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0403e210u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] const u32 v1 = readU8(a2 + 11u);
    [[maybe_unused]] const u32 v2 = (v1 | 0x0020u);
    [[maybe_unused]] const u32 v3 = (v2 & 0x00bfu);
    writeU8(a2 + 11u, static_cast<u8>(v3));
    return c0;
}

[[maybe_unused]] void branchlessFn_04035054(u8* a0) {
    writeU32(a0 + 8u, 0x00000000u);
    writeU32(a0 + 20u, 0x00000000u);
    writeU32(a0 + 36u, 0x00000000u);
    writeU32(a0, 0x04034b18u);
    writeU32(a0 + 16u, 0x00000000u);
    writeU32(a0 + 12u, 0x00000000u);
    writeU32(a0 + 4u, 0x04035048u);
    writeU32(a0 + 24u, 0x04034fbcu);
    writeU32(a0 + 28u, 0x04035030u);
    writeU32(a0 + 32u, 0x0403503cu);
    writeU8(a0 + 44u, static_cast<u8>(0x00000001u));
    writeU32(a0 + 40u, 0x04034bf8u);
}

[[maybe_unused]] u32 branchlessFn_04046730() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c6 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c9 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c10 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c10 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c11 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c11 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c12 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c12 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c13 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c13 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c14 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c14 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c15 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c15 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c16 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c16 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c17 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c17 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c18 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c18 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c19 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c19 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c20 = botw::abi::call<u32>(0x04018408u);
#else
    [[maybe_unused]] const u32 c20 = 0u;
#endif
    return c20;
}

[[maybe_unused]] u32 branchlessFn_0406497c(u8* a0, u8* a1) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 640u);
    [[maybe_unused]] const u32 v1 = readU32(a0 + 644u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0405b6ecu, v0, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    [[maybe_unused]] const u32 v3 = readU32(a1 + 4u);
    [[maybe_unused]] const u32 v4 = readU32(a1 + 12u);
    [[maybe_unused]] const u32 v5 = static_cast<u32>(v3 + 256u);
    [[maybe_unused]] const u32 v6 = static_cast<u32>(v4 + 4u);
    writeU32(a1 + 4u, v5);
    writeU32(a1 + 12u, v6);
    return c2;
}

[[maybe_unused]] void branchlessFn_040651fc(u8* a0, u32 a1) {
    writeU32(a0 + 8u, a1);
    writeU32(a0 + 4u, 0x040651ecu);
}

[[maybe_unused]] u32 branchlessFn_04093894(u8* a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03f984f8u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] const u32 v1 = readU32(a0 + 184u);
    [[maybe_unused]] const u32 v2 = static_cast<u32>(v1 + 1u);
    writeU32(a0 + 184u, v2);
    return c0;
}

[[maybe_unused]] void branchlessFn_04099a68() {
    writeGuestU8(0x105bd510u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_040c2178() {
    writeGuestU8(0x105bd5d0u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_040c2694() {
    writeGuestU32(0x10480334u, 0x040d0174u);
    writeGuestU32(0x10480338u, 0x040c23d0u);
}

[[maybe_unused]] void branchlessFn_0411c664() {
    writeGuestU8(0x105c99e4u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_0411d778() {
    writeGuestU8(0x105c99e5u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_04122d84() {
    writeGuestU8(0x105c9af4u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_0413cb54() {
    writeGuestU32(0x104837b4u, 0x0413ac7cu);
    writeGuestU32(0x104837b8u, 0x0413af84u);
}

[[maybe_unused]] void branchlessFn_04164160() {
    [[maybe_unused]] const u32 v0 = readGuestU32(0x103fca74u);
    writeGuestU32(0x105c9b70u, v0);
}

[[maybe_unused]] u32 branchlessFn_041a6438(u8* a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x04313260u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeU32(a0 + 24u, 0x00000000u);
    return c0;
}

[[maybe_unused]] void branchlessFn_041d1f28() {
    [[maybe_unused]] const u32 v0 = readGuestU32(0x1041513cu);
    [[maybe_unused]] const u32 v1 = (v0 ^ 0x0001u);
    [[maybe_unused]] const u32 v2 = (v1 == 0u ? 32u : static_cast<u32>(__builtin_clz(v1)));
    [[maybe_unused]] const u32 v3 = (v2 >> 5);
    writeGuestU8(0x10480989u, static_cast<u8>(v3));
}

[[maybe_unused]] u32 branchlessFn_042174ec() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x042173c8u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0421744cu);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return c1;
}

[[maybe_unused]] void branchlessFn_042175e8(u32 a0, u32 a1) {
    writeGuestU32(0x104809e4u, a0);
    writeGuestU32(0x104809e8u, a1);
}

[[maybe_unused]] u32 branchlessFn_042179fc(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 12u);
    [[maybe_unused]] const u32 v1 = readU32(a0 + 40u);
    [[maybe_unused]] const u32 v2 = (v1 - v0);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x04217d20u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    [[maybe_unused]] const u32 v4 = readU32(a0 + 12u);
    writeU32(a0 + 48u, 0x00000000u);
    writeU32(a0 + 40u, v4);
    return c3;
}

[[maybe_unused]] void branchlessFn_04217dc8() {
    writeGuestU32(0x105caf38u, 0x00000000u);
    writeGuestU32(0x105caf40u, 0x105caf3cu);
    writeGuestU32(0x105caf3cu, 0x105caf3cu);
}

[[maybe_unused]] void branchlessFn_0425566c() {
    writeGuestU8(0x105ce696u, static_cast<u8>(0x00000000u));
    writeGuestU8(0x105ce695u, static_cast<u8>(0x000000feu));
    writeGuestU8(0x105ce694u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] u32 branchlessFn_0426060c(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0);
    [[maybe_unused]] const u32 v1 = readU32(a0 + 4u);
    [[maybe_unused]] const u32 v2 = (v0 + v1);
    return v2;
}

[[maybe_unused]] void branchlessFn_04265b08() {
    writeGuestU8(0x105cedc2u, static_cast<u8>(0x00000000u));
    writeGuestU8(0x105cedc1u, static_cast<u8>(0x000000feu));
    writeGuestU8(0x105cedc0u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_04272114() {
    writeGuestU8(0x105cedd4u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_04272124() {
    writeGuestU8(0x105cedd5u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_0427221c() {
    writeGuestU8(0x105cedd6u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_042c370c() {
    writeGuestU8(0x105d3aecu, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_0431d144() {
    writeGuestU8(0x105d8cbcu, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_0431d154() {
    writeGuestU8(0x105d8cc0u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_0431de54() {
    writeGuestU8(0x105d8cc4u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_0431de64() {
    writeGuestU8(0x105d8cd4u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_0431de74() {
    writeGuestU8(0x105d8cd8u, static_cast<u8>(0x00000000u));
}

[[maybe_unused]] void branchlessFn_0432041c() { writeGuestU32(0x104837bcu, 0x0431e288u); }

[[maybe_unused]] void branchlessFn_04326968() {
    writeGuestU8(0x105d8e5cu, static_cast<u8>(0x00000000u));
}

} // namespace

BOTW_EXPORT(0x03e34318, &branchlessFn_03e34318);
BOTW_EXPORT(0x03e3b07c, &branchlessFn_03e3b07c);
BOTW_EXPORT(0x03e51bf4, &branchlessFn_03e51bf4);
BOTW_EXPORT(0x03e66b18, &branchlessFn_03e66b18);
BOTW_EXPORT(0x03e70074, &branchlessFn_03e70074);
BOTW_EXPORT(0x03e730a0, &branchlessFn_03e730a0);
BOTW_EXPORT(0x03ef6ff8, &branchlessFn_03ef6ff8);
BOTW_EXPORT(0x03f98e00, &branchlessFn_03f98e00);
BOTW_EXPORT(0x03fa4368, &branchlessFn_03fa4368);
BOTW_EXPORT(0x03fe04d8, &branchlessFn_03fe04d8);
BOTW_EXPORT(0x03fec488, &branchlessFn_03fec488);
BOTW_EXPORT(0x03fecf14, &branchlessFn_03fecf14);
BOTW_EXPORT(0x03fed364, &branchlessFn_03fed364);
BOTW_EXPORT(0x03ff6c5c, &branchlessFn_03ff6c5c);
BOTW_EXPORT(0x0402005c, &branchlessFn_0402005c);
BOTW_EXPORT(0x04035054, &branchlessFn_04035054);
BOTW_EXPORT(0x04046730, &branchlessFn_04046730);
BOTW_EXPORT(0x0406497c, &branchlessFn_0406497c);
BOTW_EXPORT(0x040651fc, &branchlessFn_040651fc);
BOTW_EXPORT(0x04093894, &branchlessFn_04093894);
BOTW_EXPORT(0x04099a68, &branchlessFn_04099a68);
BOTW_EXPORT(0x040c2178, &branchlessFn_040c2178);
BOTW_EXPORT(0x040c2694, &branchlessFn_040c2694);
BOTW_EXPORT(0x0411c664, &branchlessFn_0411c664);
BOTW_EXPORT(0x0411d778, &branchlessFn_0411d778);
BOTW_EXPORT(0x04122d84, &branchlessFn_04122d84);
BOTW_EXPORT(0x0413cb54, &branchlessFn_0413cb54);
BOTW_EXPORT(0x04164160, &branchlessFn_04164160);
BOTW_EXPORT(0x041a6438, &branchlessFn_041a6438);
BOTW_EXPORT(0x041d1f28, &branchlessFn_041d1f28);
BOTW_EXPORT(0x042174ec, &branchlessFn_042174ec);
BOTW_EXPORT(0x042175e8, &branchlessFn_042175e8);
BOTW_EXPORT(0x042179fc, &branchlessFn_042179fc);
BOTW_EXPORT(0x04217dc8, &branchlessFn_04217dc8);
BOTW_EXPORT(0x0425566c, &branchlessFn_0425566c);
BOTW_EXPORT(0x0426060c, &branchlessFn_0426060c);
BOTW_EXPORT(0x04265b08, &branchlessFn_04265b08);
BOTW_EXPORT(0x04272114, &branchlessFn_04272114);
BOTW_EXPORT(0x04272124, &branchlessFn_04272124);
BOTW_EXPORT(0x0427221c, &branchlessFn_0427221c);
BOTW_EXPORT(0x042c370c, &branchlessFn_042c370c);
BOTW_EXPORT(0x0431d144, &branchlessFn_0431d144);
BOTW_EXPORT(0x0431d154, &branchlessFn_0431d154);
BOTW_EXPORT(0x0431de54, &branchlessFn_0431de54);
BOTW_EXPORT(0x0431de64, &branchlessFn_0431de64);
BOTW_EXPORT(0x0431de74, &branchlessFn_0431de74);
BOTW_EXPORT(0x0432041c, &branchlessFn_0432041c);
BOTW_EXPORT(0x04326968, &branchlessFn_04326968);
