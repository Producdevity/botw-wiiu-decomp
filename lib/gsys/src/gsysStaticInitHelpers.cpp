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

[[maybe_unused]] void initStaticBlock_039c82f0() {
#if BOTW_GUEST_LAYOUT
    const u32 c0 = botw::abi::call<u32>(0x03a54870u, 0x00000080u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeGuestU32(0x10595f88u, c0);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x030c5c8cu, 0x10352814u, 0x00000013u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x1047dd84u, c1);
#if BOTW_GUEST_LAYOUT
    const u32 c2 = botw::abi::call<u32>(0x030c5c8cu, 0x10352840u, 0x00000012u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    writeGuestU32(0x1047dd90u, c2);
#if BOTW_GUEST_LAYOUT
    const u32 c3 = botw::abi::call<u32>(0x030c5c8cu, 0x10352828u, 0x00000009u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    writeGuestU32(0x1047dd9cu, c3);
#if BOTW_GUEST_LAYOUT
    const u32 c4 = botw::abi::call<u32>(0x030c5c8cu, 0x103527dcu, 0x00000005u);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    writeGuestU32(0x1047dda8u, c4);
#if BOTW_GUEST_LAYOUT
    const u32 c5 = botw::abi::call<u32>(0x030c5c8cu, 0x103527e4u, 0x00000005u);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    writeGuestU32(0x1047ddb4u, c5);
#if BOTW_GUEST_LAYOUT
    const u32 c6 = botw::abi::call<u32>(0x030c5c8cu, 0x103527ecu, 0x00000005u);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
    writeGuestU32(0x1047ddc0u, c6);
#if BOTW_GUEST_LAYOUT
    const u32 c7 = botw::abi::call<u32>(0x030c5c8cu, 0x103527fcu, 0x00000004u);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
    writeGuestU32(0x1047ddccu, c7);
#if BOTW_GUEST_LAYOUT
    const u32 c8 = botw::abi::call<u32>(0x030c5c8cu, 0x10352804u, 0x00000004u);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
    writeGuestU32(0x1047ddd8u, c8);
#if BOTW_GUEST_LAYOUT
    const u32 c9 = botw::abi::call<u32>(0x030c5c8cu, 0x103527d4u, 0x00000003u);
#else
    [[maybe_unused]] const u32 c9 = 0u;
#endif
    writeGuestU32(0x1047dde4u, c9);
#if BOTW_GUEST_LAYOUT
    const u32 c10 = botw::abi::call<u32>(0x030c5c8cu, 0x103527f4u, 0x00000005u);
#else
    [[maybe_unused]] const u32 c10 = 0u;
#endif
    writeGuestU32(0x1047ddf0u, c10);
#if BOTW_GUEST_LAYOUT
    const u32 c11 = botw::abi::call<u32>(0x030c5c8cu, 0x103527d8u, 0x00000003u);
#else
    [[maybe_unused]] const u32 c11 = 0u;
#endif
    writeGuestU32(0x1047ddfcu, c11);
#if BOTW_GUEST_LAYOUT
    const u32 c12 = botw::abi::call<u32>(0x030c5c8cu, 0x1035280cu, 0x00000004u);
#else
    [[maybe_unused]] const u32 c12 = 0u;
#endif
    writeGuestU32(0x1047de08u, c12);
#if BOTW_GUEST_LAYOUT
    const u32 c13 = botw::abi::call<u32>(0x030c5c8cu, 0x10352834u, 0x00000009u);
#else
    [[maybe_unused]] const u32 c13 = 0u;
#endif
    writeGuestU32(0x1047de14u, c13);
    writeGuestU32(0x1047e318u, 0xffffffffu);
}

[[maybe_unused]] void initStaticBlock_03a122b0() {
#if BOTW_GUEST_LAYOUT
    const u32 c0 = botw::abi::call<u32>(0x03a1a8f8u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x03a1c364u, c0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c2 = botw::abi::call<u32>(0x03993410u, c1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c3 = botw::abi::call<u32>(0x039a2be8u, c2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c4 = botw::abi::call<u32>(0x03a09364u, c3);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c5 = botw::abi::call<u32>(0x039fbf44u, c4);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c6 = botw::abi::call<u32>(0x03abc6e8u, c5);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c7 = botw::abi::call<u32>(0x03ae86f4u, c6);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03a754ccu, c7);
#endif
}

[[maybe_unused]] void initStaticBlock_03a19618() {
    writeGuestU32(0x105961e4u, 0x10263910u);
    writeGuestU32(0x105961e0u, 0x10358d34u);
    writeGuestU32(0x105961dcu, 0x10263910u);
    writeGuestU32(0x105961d8u, 0x10358d4cu);
    writeGuestU32(0x105961ecu, 0x10263910u);
    writeGuestU32(0x105961e8u, 0x10358dd0u);
    writeGuestU32(0x105961f4u, 0x10263910u);
    writeGuestU32(0x105961fcu, 0x10263910u);
    writeGuestU32(0x10596204u, 0x10263910u);
    writeGuestU32(0x105961f0u, 0x10358d7cu);
    writeGuestU32(0x10596214u, 0x10263910u);
    writeGuestU32(0x10596210u, 0x10358decu);
    writeGuestU32(0x1059621cu, 0x10263910u);
    writeGuestU32(0x10596218u, 0x10358d94u);
    writeGuestU32(0x10596224u, 0x10263910u);
    writeGuestU32(0x10596220u, 0x10358d6cu);
    writeGuestU32(0x1059620cu, 0x10263910u);
    writeGuestU32(0x10596200u, 0x10358ddcu);
    writeGuestU32(0x105961f8u, 0x10358d88u);
    writeGuestU32(0x10596208u, 0x10358d54u);
    writeGuestU32(0x10596234u, 0x10263910u);
    writeGuestU32(0x10596230u, 0x10358da8u);
    writeGuestU32(0x1059622cu, 0x10263910u);
    writeGuestU32(0x10596228u, 0x10358d3cu);
    writeGuestU32(0x1059624cu, 0x10263910u);
    writeGuestU32(0x10596248u, 0x10358dc0u);
    writeGuestU32(0x1059623cu, 0x10263910u);
    writeGuestU32(0x10596244u, 0x10263910u);
    writeGuestU32(0x10596238u, 0x10358d5cu);
    writeGuestU32(0x1059625cu, 0x10263910u);
    writeGuestU32(0x10596254u, 0x10263910u);
    writeGuestU32(0x10596250u, 0x10358d44u);
    writeGuestU32(0x10596258u, 0x10358d64u);
    writeGuestU32(0x10596240u, 0x10358db4u);
}

} // namespace

BOTW_EXPORT(0x03a122b0, &initStaticBlock_03a122b0);
BOTW_EXPORT(0x03a19618, &initStaticBlock_03a19618);
