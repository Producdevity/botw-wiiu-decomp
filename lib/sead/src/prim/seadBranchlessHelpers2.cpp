// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }
[[maybe_unused]] inline u32 readU16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }
[[maybe_unused]] inline u32 readU8(const u8* p) { return *p; }
[[maybe_unused]] inline u64 readU64(const u8* p) { return *reinterpret_cast<const be<u64>*>(p); }
[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }
[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }
[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }
[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<be<u64>*>(p) = v; }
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
[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u64>>(addr);
#else
    (void)addr;
    return 0ull;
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
[[maybe_unused]] inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u64>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] void branchlessFn2_030abde4() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x102630a8u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x102630acu);
    writeGuestU32(0x10549c14u, v0);
    [[maybe_unused]] u64 v2 = readGuestU64(0x102630b0u);
    [[maybe_unused]] u64 v3 = readGuestU64(0x102630b8u);
    writeGuestU64(0x10549c30u, v2);
    writeGuestU64(0x10549c20u, v3);
    writeGuestU64(0x10549c18u, v3);
    writeGuestU32(0x10549c08u, v1);
    writeGuestU32(0x10549c10u, v1);
    writeGuestU32(0x10549c0cu, v1);
    writeGuestU64(0x10549c28u, v3);
}

[[maybe_unused]] u32 branchlessFn2_030ac490(u32 a0) {
    [[maybe_unused]] u32 v0 = (a0 << 8);
    [[maybe_unused]] u32 v1 = static_cast<u32>(static_cast<s32>(a0) >> 8);
    [[maybe_unused]] u32 v2 = (v0 | v1);
    [[maybe_unused]] u32 v3 = (v2 & 0x0000ffffu);
    return v3;
}

[[maybe_unused]] u32 branchlessFn2_030c1008(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c0f4cu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 4u);
    return v1;
}

[[maybe_unused]] u32 branchlessFn2_030c1038(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c0f4cu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 68u);
    return v1;
}

[[maybe_unused]] u32 branchlessFn2_030e96e4(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    [[maybe_unused]] u32 v0 = readGuestU32(0x1027d41cu);
    writeGuestU32(0x1054ae48u, 0x00000000u);
    writeGuestU32(0x1054ae5cu, 0xffffffffu);
    writeGuestU32(0x1054ae60u, 0xffffffffu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x1027d724u);
    writeGuestU32(0x1054ae64u, 0x00000000u);
    writeGuestU32(0x1054ae50u, v0);
    writeGuestU32(0x1054ae4cu, v1);
    writeGuestU32(0x1054ae68u, 0x00000000u);
    writeGuestU8(0x1054ae58u, static_cast<u8>(0x00000000u));
    writeGuestU8(0x1054ae59u, static_cast<u8>(0x000000feu));
    writeGuestU32(0x1054ae54u, 0x008004efu);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0420ce6cu, 0x1046c9fcu, a1, a2, a3, a4,
                                                         a5, 0x10550000u, 0x10550000u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    writeGuestU32(0x1054ae6cu, 0x00000000u);
    return c2;
}

[[maybe_unused]] u32 branchlessFn2_03ca1f34(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03ca1dd0u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    return a0;
}

[[maybe_unused]] u32 branchlessFn2_03cac664(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03cac60cu, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    return a0;
}

[[maybe_unused]] u32 branchlessFn2_03cafa50(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03caf9b0u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    return a0;
}

[[maybe_unused]] u32 branchlessFn2_03cb4328(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03cb5c60u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03cb4204u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return 0x00000000u;
}

[[maybe_unused]] u32 branchlessFn2_03cb8fb4(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c92f98u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03cb8e58u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return 0x00000000u;
}

[[maybe_unused]] u32 branchlessFn2_03cba858(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c92f98u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03cba6f4u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return 0x00000000u;
}

[[maybe_unused]] u32 branchlessFn2_03cbcf00(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03cb5c60u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03cbcd00u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return 0x00000000u;
}

[[maybe_unused]] u32 branchlessFn2_03cd610c(u32 a0, u32 a1, u32 a2) {
    [[maybe_unused]] u32 v0 = (a2 << 9);
    [[maybe_unused]] u32 v1 = (a0 * a1);
    [[maybe_unused]] u32 v2 = static_cast<u32>(static_cast<s32>(static_cast<s16>(v0)));
    [[maybe_unused]] u32 v3 = static_cast<u32>(static_cast<s32>(v2) * 27594);
    [[maybe_unused]] u32 v4 = (v3 << 2);
    [[maybe_unused]] u32 v5 = static_cast<u32>(static_cast<s32>(v4) >> 16);
    [[maybe_unused]] u32 v6 = static_cast<u32>(static_cast<s32>(static_cast<s16>(v1)));
    [[maybe_unused]] u32 v7 = (v6 * v5);
    [[maybe_unused]] u32 v8 = static_cast<u32>(static_cast<s32>(v7) >> 15);
    return v8;
}

} // namespace

BOTW_EXPORT(0x030abde4, &branchlessFn2_030abde4);
BOTW_EXPORT(0x030ac490, &branchlessFn2_030ac490);
BOTW_EXPORT(0x030c1008, &branchlessFn2_030c1008);
BOTW_EXPORT(0x030c1038, &branchlessFn2_030c1038);
BOTW_EXPORT(0x030e96e4, &branchlessFn2_030e96e4);
BOTW_EXPORT(0x03ca1f34, &branchlessFn2_03ca1f34);
BOTW_EXPORT(0x03cac664, &branchlessFn2_03cac664);
BOTW_EXPORT(0x03cafa50, &branchlessFn2_03cafa50);
BOTW_EXPORT(0x03cb4328, &branchlessFn2_03cb4328);
BOTW_EXPORT(0x03cb8fb4, &branchlessFn2_03cb8fb4);
BOTW_EXPORT(0x03cba858, &branchlessFn2_03cba858);
BOTW_EXPORT(0x03cbcf00, &branchlessFn2_03cbcf00);
BOTW_EXPORT(0x03cd610c, &branchlessFn2_03cd610c);
