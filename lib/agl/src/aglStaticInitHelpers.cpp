// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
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

[[maybe_unused]] void initStaticBlock_03a754cc() {
#if BOTW_GUEST_LAYOUT
    const u32 c0 = botw::abi::call<u32>(0x03ae403cu);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x03b403b4u, c0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c2 = botw::abi::call<u32>(0x03add8bcu, c1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c3 = botw::abi::call<u32>(0x03ade4c0u, c2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c4 = botw::abi::call<u32>(0x03ad5d58u, c3);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c5 = botw::abi::call<u32>(0x03ac2b7cu, c4);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c6 = botw::abi::call<u32>(0x03abca44u, c5);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c7 = botw::abi::call<u32>(0x03b3d8e0u, c6);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c8 = botw::abi::call<u32>(0x03b3e8e4u, c7);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c9 = botw::abi::call<u32>(0x03b3f334u, c8);
#else
    [[maybe_unused]] const u32 c9 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c10 = botw::abi::call<u32>(0x03a53e94u, c9);
#else
    [[maybe_unused]] const u32 c10 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03a548c0u, c10);
#endif
    writeGuestU8(0x1047e6c0u, static_cast<u8>(0x00u));
}

[[maybe_unused]] void initStaticBlock_03b36c74() {
    writeGuestU32(0x10597b20u, 0x10263910u);
    writeGuestU32(0x10597b1cu, 0x10374a3cu);
    writeGuestU32(0x10597b30u, 0x10263910u);
    writeGuestU32(0x10597b28u, 0x10263910u);
    writeGuestU32(0x10597b2cu, 0x10374a58u);
    writeGuestU32(0x10597b24u, 0x10374a2cu);
}

[[maybe_unused]] void initStaticBlock_03b55284() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x1054a4fcu);
    [[maybe_unused]] const u32 rd1 = readGuestU32(0x1054a500u);
    writeGuestU32(0x10597b58u, rd0);
    writeGuestU32(0x10597b5cu, rd1);
    [[maybe_unused]] const u32 rd2 = readGuestU32(0x1054a504u);
    [[maybe_unused]] const u32 rd3 = readGuestU32(0x1054a508u);
    writeGuestU32(0x10597b60u, rd2);
    writeGuestU32(0x10597b64u, rd3);
    writeGuestU32(0x10597b68u, rd0);
    writeGuestU32(0x10597b6cu, rd1);
    writeGuestU32(0x10597b70u, rd2);
    writeGuestU32(0x10597b74u, rd3);
}

} // namespace

BOTW_EXPORT(0x03a754cc, &initStaticBlock_03a754cc);
BOTW_EXPORT(0x03b36c74, &initStaticBlock_03b36c74);
BOTW_EXPORT(0x03b55284, &initStaticBlock_03b55284);
