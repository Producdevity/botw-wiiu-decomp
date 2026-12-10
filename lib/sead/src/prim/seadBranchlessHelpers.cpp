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

[[maybe_unused]] u32 branchlessFn_0309fab4() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x0309f8acu);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x0309fa24u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x0309f8bcu);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 branchlessFn_030a5190(u8* a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c1038u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeU32(a0 + 8u, c0);
    return c0;
}

[[maybe_unused]] void branchlessFn_030a8430() { writeGuestU32(0x105496fcu, 0x00000000u); }

[[maybe_unused]] u32 branchlessFn_030a9e4c() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030bb668u, 0x10549740u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeGuestU32(0x1046c8b4u, 0x10549714u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030de138u, 0x10549714u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030a9dc0u, c1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x030bb69cu, 0x10549740u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] void branchlessFn_030aa6e8() { writeGuestU32(0x10549798u, 0x00000000u); }

[[maybe_unused]] void branchlessFn_030b8f4c() { writeGuestU32(0x1054a00cu, 0x1027a870u); }

[[maybe_unused]] u32 branchlessFn_030bae28() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030bb7f0u, 0x1054a4b0u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030b97f8u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x030bb7f8u, 0x1054a4b0u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 branchlessFn_030c3e70() {
    writeGuestU32(0x1054a648u, 0x1027b71cu);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030c0928u, 0x1054a5b0u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] const u32 v1 = readGuestU32(0x1054a5b0u);
    [[maybe_unused]] const u32 v2 = readGuestU32(0x1054a5b4u);
    [[maybe_unused]] const u32 v3 = (v1 & 0xfffffffcu);
    writeGuestU32(0x1054a5b0u, v3);
    [[maybe_unused]] const u32 v4 = (v2 & 0xfffffff9u);
    writeGuestU32(0x1054a5b4u, v4);
    return c0;
}

[[maybe_unused]] void branchlessFn_030c7104() {
    writeGuestU32(0x1054aa50u, 0x10263910u);
    writeGuestU32(0x1054aa4cu, 0x1027ba1cu);
}

[[maybe_unused]] void branchlessFn_030c7864() {
    writeGuestU32(0x1054aa58u, 0x10263910u);
    writeGuestU32(0x1054aa54u, 0x1027bb90u);
}

[[maybe_unused]] void branchlessFn_030c8cfc() {
    writeGuestU32(0x1054aa60u, 0x10263910u);
    writeGuestU32(0x1054aa5cu, 0x1027bdf8u);
}

[[maybe_unused]] void branchlessFn_030ca044() {
    writeGuestU32(0x1054aa88u, 0x10263910u);
    writeGuestU32(0x1054aa84u, 0x1027bf74u);
}

[[maybe_unused]] u32 branchlessFn_030cc234(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030cc1c8u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeU32(a0, 0x00000000u);
    return c1;
}

[[maybe_unused]] u32 branchlessFn_030d7ed8(u8* a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x030d730cu);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x030d733cu);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeU8(a0 + 121u, static_cast<u8>(c0));
    return c1;
}

[[maybe_unused]] u32 branchlessFn_03c9a6cc(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 8u);
    [[maybe_unused]] const u32 v1 = static_cast<u32>(static_cast<s32>(v0) * 136);
    writeU32(a0 + 4u, 0x00000000u);
    [[maybe_unused]] const u32 v2 = readU32(a0 + 12u);
    [[maybe_unused]] const u32 v3 = (v1 >> 2);
    writeU32(a0, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x04211a94u, v2, v3);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    writeU32(a0 + 16u, 0xffffffffu);
    writeU32(a0 + 20u, 0xffffffffu);
    return 0x00000000u;
}

[[maybe_unused]] u32 branchlessFn_03c9eed0() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c92f98u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c9eb8cu);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return 0x00000000u;
}

[[maybe_unused]] u32 branchlessFn_03ca0910() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c92f98u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03ca0874u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return 0x00000000u;
}

[[maybe_unused]] u32 branchlessFn_03cac5d4() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c92f98u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03cac2d4u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return 0x00000000u;
}

[[maybe_unused]] u32 branchlessFn_03cb0508(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 52u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03cafe18u, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] const u32 v2 = readU32(a0 + 52u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03cafd7cu, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    [[maybe_unused]] const u32 v4 = readU32(a0 + 52u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03cafdb0u, v4);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    [[maybe_unused]] const u32 v6 = readU32(a0 + 52u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c7 = botw::abi::call<u32>(0x03cafde4u, v6);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    [[maybe_unused]] const u32 v8 = readU32(a0 + 52u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c9 = botw::abi::call<u32>(0x03caff04u, v8);
#else
    [[maybe_unused]] const u32 c9 = 0u;
#endif
    return 0x00000000u;
}

[[maybe_unused]] u32 branchlessFn_03cb3260() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c92f98u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03cb2fe0u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return 0x00000000u;
}

[[maybe_unused]] u32 branchlessFn_03cb4d78() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c92f98u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03cb4a3cu);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return 0x00000000u;
}

[[maybe_unused]] u32 branchlessFn_03cbfe4c() {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c92f98u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03cbfcd0u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return 0x00000000u;
}

[[maybe_unused]] u32 branchlessFn_03cd3070(u32 a0, u32 a1) {
    [[maybe_unused]] const u32 v0 = static_cast<u32>(static_cast<s32>(a1) * 184);
    [[maybe_unused]] const u32 v1 = static_cast<u32>(a0 + 0x00020000u);
    [[maybe_unused]] const u32 v2 = static_cast<u32>(v1 - 29520u);
    [[maybe_unused]] const u32 v3 = (v2 + v0);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03ccc6d0u, v3, 0x00000000u, 0x0000002eu);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    [[maybe_unused]] const u32 v5 = static_cast<u32>(static_cast<s32>(a1) * 40);
    [[maybe_unused]] const u32 v6 = static_cast<u32>(v1 - 28416u);
    [[maybe_unused]] const u32 v7 = (v6 + v5);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c8 = botw::abi::call<u32>(0x03ccc6d0u, v7, 0x00000000u, 0x0000000au);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    return c8;
}

} // namespace

BOTW_EXPORT(0x0309fab4, &branchlessFn_0309fab4);
BOTW_EXPORT(0x030a5190, &branchlessFn_030a5190);
BOTW_EXPORT(0x030a8430, &branchlessFn_030a8430);
BOTW_EXPORT(0x030a9e4c, &branchlessFn_030a9e4c);
BOTW_EXPORT(0x030aa6e8, &branchlessFn_030aa6e8);
BOTW_EXPORT(0x030b8f4c, &branchlessFn_030b8f4c);
BOTW_EXPORT(0x030bae28, &branchlessFn_030bae28);
BOTW_EXPORT(0x030c3e70, &branchlessFn_030c3e70);
BOTW_EXPORT(0x030c7104, &branchlessFn_030c7104);
BOTW_EXPORT(0x030c7864, &branchlessFn_030c7864);
BOTW_EXPORT(0x030c8cfc, &branchlessFn_030c8cfc);
BOTW_EXPORT(0x030ca044, &branchlessFn_030ca044);
BOTW_EXPORT(0x030cc234, &branchlessFn_030cc234);
BOTW_EXPORT(0x030d7ed8, &branchlessFn_030d7ed8);
BOTW_EXPORT(0x03c9a6cc, &branchlessFn_03c9a6cc);
BOTW_EXPORT(0x03c9eed0, &branchlessFn_03c9eed0);
BOTW_EXPORT(0x03ca0910, &branchlessFn_03ca0910);
BOTW_EXPORT(0x03cac5d4, &branchlessFn_03cac5d4);
BOTW_EXPORT(0x03cb0508, &branchlessFn_03cb0508);
BOTW_EXPORT(0x03cb3260, &branchlessFn_03cb3260);
BOTW_EXPORT(0x03cb4d78, &branchlessFn_03cb4d78);
BOTW_EXPORT(0x03cbfe4c, &branchlessFn_03cbfe4c);
BOTW_EXPORT(0x03cd3070, &branchlessFn_03cd3070);
