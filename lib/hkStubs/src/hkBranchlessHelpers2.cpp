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
[[maybe_unused]] u32 branchlessFn2_040bb510(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 20u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x04093aacu, a1, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x04093f5cu, a1, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] u32 branchlessFn2_040bb55c(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 32u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x04093fd4u, a1, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 20u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x04093b24u, a1, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] u32 branchlessFn2_0419a0e4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 44u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x04093f5cu, a1, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 40u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x040940ecu, a1, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] u32 branchlessFn2_0419aa70(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 48u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0406f2c0u, a1, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 52u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03e72e88u, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] u32 branchlessFn2_0419aac4(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 48u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0406f2c0u, a1, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 52u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03e72e88u, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] u32 branchlessFn2_0419ad54(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 40u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x04093994u, a1, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 44u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x04093fd4u, a1, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] u32 branchlessFn2_041a4500(u32 a0, u32 a1) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 40u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x04093fd4u, a1, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] u32 v2 = static_cast<u32>(a0 + 44u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x04093cb4u, a1, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] void branchlessFn2_042139cc() {
    writeGuestU32(0x105cabc8u, 0x7fffffffu);
    writeGuestU32(0x105cabc4u, 0x7fffffffu);
    writeGuestU32(0x105cabd4u, 0xffffffffu);
    writeGuestU32(0x105cabd8u, 0xffffffffu);
    writeGuestU32(0x105cabdcu, 0x00000000u);
    writeGuestU32(0x105cabd0u, 0x80000000u);
    writeGuestU32(0x105cabccu, 0x80000000u);
    writeGuestU32(0x105cabe0u, 0x00000000u);
    writeGuestU32(0x105cabe8u, 0x7fffffffu);
    writeGuestU32(0x105cabecu, 0xffffffffu);
    writeGuestU32(0x105cabf0u, 0x7fffffffu);
    writeGuestU32(0x105cabf4u, 0xffffffffu);
    writeGuestU32(0x105cabf8u, 0x80000000u);
    writeGuestU32(0x105cabfcu, 0x00000000u);
    writeGuestU32(0x105cac04u, 0x00000000u);
    [[maybe_unused]] u32 v0 = readGuestU32(0x10418364u);
    writeGuestU32(0x105cac00u, 0x80000000u);
    writeGuestU32(0x105cac08u, 0xffffffffu);
    writeGuestU32(0x105cac30u, v0);
    [[maybe_unused]] u32 v1 = readGuestU32(0x10418360u);
    [[maybe_unused]] u64 v2 = readGuestU64(0x10418368u);
    writeGuestU32(0x105cac58u, 0x7fffffffu);
    writeGuestU32(0x105cac5cu, 0x7fffffffu);
    [[maybe_unused]] u64 v3 = readGuestU64(0x10418370u);
    writeGuestU32(0x105cac34u, v0);
    writeGuestU32(0x105cac60u, 0x7fffffffu);
    writeGuestU32(0x105cac0cu, 0xffffffffu);
    writeGuestU32(0x105cac10u, 0xffffffffu);
    writeGuestU32(0x105cac14u, 0xffffffffu);
    writeGuestU32(0x105cac20u, 0x00000000u);
    writeGuestU32(0x105cac1cu, 0x00000000u);
    writeGuestU32(0x105cac24u, 0x00000000u);
    writeGuestU32(0x105cac18u, 0x00000000u);
    writeGuestU32(0x105cac84u, 0x00000000u);
    writeGuestU32(0x105cac80u, 0x00000000u);
    writeGuestU32(0x105cac7cu, 0x00000000u);
    writeGuestU32(0x105cac74u, 0xffffffffu);
    writeGuestU32(0x105cac78u, 0xffffffffu);
    writeGuestU32(0x105cac70u, 0xffffffffu);
    writeGuestU32(0x105cac28u, v1);
    writeGuestU32(0x105cac2cu, v1);
    writeGuestU32(0x105cac68u, 0x80000000u);
    writeGuestU32(0x105cac64u, 0x80000000u);
    writeGuestU32(0x105cac6cu, 0x80000000u);
    writeGuestU64(0x105cac48u, v3);
    writeGuestU64(0x105cac38u, v2);
    writeGuestU64(0x105cac40u, v2);
    writeGuestU64(0x105cac50u, v3);
    writeGuestU32(0x105cac88u, 0x7fffffffu);
    writeGuestU32(0x105cac8cu, 0xffffffffu);
    writeGuestU32(0x105cac90u, 0x7fffffffu);
    writeGuestU32(0x105cac94u, 0xffffffffu);
    writeGuestU32(0x105cac98u, 0x7fffffffu);
    writeGuestU32(0x105cac9cu, 0xffffffffu);
    writeGuestU32(0x105caca0u, 0x80000000u);
    writeGuestU32(0x105caca4u, 0x00000000u);
    writeGuestU32(0x105caca8u, 0x80000000u);
    writeGuestU32(0x105cacacu, 0x00000000u);
    writeGuestU32(0x105cacb4u, 0x00000000u);
    writeGuestU32(0x105cacb0u, 0x80000000u);
    writeGuestU32(0x105cacb8u, 0xffffffffu);
    writeGuestU32(0x105cacbcu, 0xffffffffu);
    writeGuestU64(0x105cad28u, v3);
    writeGuestU64(0x105cad20u, v3);
    writeGuestU64(0x105cad18u, v3);
    writeGuestU64(0x105cad10u, v2);
    writeGuestU64(0x105cad00u, v2);
    writeGuestU32(0x105cacc0u, 0xffffffffu);
    writeGuestU32(0x105cacc4u, 0xffffffffu);
    writeGuestU32(0x105cace4u, 0x00000000u);
    writeGuestU32(0x105cacd4u, 0x00000000u);
    writeGuestU32(0x105cacd8u, 0x00000000u);
    writeGuestU32(0x105cacdcu, 0x00000000u);
    writeGuestU32(0x105cacccu, 0xffffffffu);
    writeGuestU32(0x105cacc8u, 0xffffffffu);
    writeGuestU32(0x105cace0u, 0x00000000u);
    writeGuestU32(0x105cacd0u, 0x00000000u);
    writeGuestU32(0x105cacf4u, v0);
    writeGuestU32(0x105cacf8u, v0);
    writeGuestU32(0x105cacf0u, v1);
    writeGuestU32(0x105cacecu, v1);
    writeGuestU32(0x105cace8u, v1);
    writeGuestU32(0x105cacfcu, v0);
    writeGuestU64(0x105cad08u, v2);
}

[[maybe_unused]] void branchlessFn2_04216a04() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x10418790u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x10418794u);
    writeGuestU32(0x105caf30u, v0);
    writeGuestU32(0x105caf34u, v1);
}

[[maybe_unused]] u32 branchlessFn2_0432a724() {
    writeGuestU8(0x10484e38u, static_cast<u8>(0x00000000u));
    [[maybe_unused]] u32 v0 = readGuestU32(0x10453f18u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x10453f1cu);
    writeGuestU8(0x10484e3eu, static_cast<u8>(0x00000000u));
    writeGuestU8(0x10484e29u, static_cast<u8>(0x00000001u));
    writeGuestU8(0x10484e28u, static_cast<u8>(0x00000001u));
    writeGuestU8(0x10484e3au, static_cast<u8>(0x00000000u));
    writeGuestU8(0x10484e39u, static_cast<u8>(0x00000000u));
    writeGuestU8(0x10484e3du, static_cast<u8>(0x00000001u));
    writeGuestU8(0x10484e4du, static_cast<u8>(0x00000000u));
    writeGuestU8(0x10484e4eu, static_cast<u8>(0x00000000u));
    writeGuestU32(0x105d96e4u, v0);
    writeGuestU8(0x10484e4cu, static_cast<u8>(0x00000000u));
    writeGuestU8(0x10484e3cu, static_cast<u8>(0x00000001u));
    writeGuestU32(0x105d96e8u, v1);
    writeGuestU32(0x105d96e0u, v1);
    writeGuestU32(0x105d96dcu, v0);
    writeGuestU32(0x105d96d8u, 0x000003e8u);
    writeGuestU32(0x105d96d0u, 0x000003e8u);
    writeGuestU32(0x105d96d4u, 0x00000000u);
    writeGuestU32(0x105d96ccu, 0x00000000u);
    writeGuestU8(0x10484e2au, static_cast<u8>(0x00000000u));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 =
        botw::abi::call<u32>(0x03f78708u, 0x105d9684u, 0x10453f20u, 0x105d932cu, 0x00000040u,
                             0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x0420ce94u, 0x10455568u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    writeGuestU32(0x105d96bcu, 0x0432a554u);
    writeGuestU32(0x105d96b8u, 0x10453f34u);
    writeGuestU32(0x105d96c8u, 0x00000040u);
    writeGuestU32(0x105d96b4u, 0x10453f20u);
    writeGuestU32(0x105d96c4u, c3);
    writeGuestU32(0x105d96c0u, 0x0432a710u);
    return c3;
}

} // namespace

BOTW_EXPORT(0x040bb510, &branchlessFn2_040bb510);
BOTW_EXPORT(0x040bb55c, &branchlessFn2_040bb55c);
BOTW_EXPORT(0x0419a0e4, &branchlessFn2_0419a0e4);
BOTW_EXPORT(0x0419aa70, &branchlessFn2_0419aa70);
BOTW_EXPORT(0x0419aac4, &branchlessFn2_0419aac4);
BOTW_EXPORT(0x0419ad54, &branchlessFn2_0419ad54);
BOTW_EXPORT(0x041a4500, &branchlessFn2_041a4500);
BOTW_EXPORT(0x042139cc, &branchlessFn2_042139cc);
BOTW_EXPORT(0x04216a04, &branchlessFn2_04216a04);
BOTW_EXPORT(0x0432a724, &branchlessFn2_0432a724);
