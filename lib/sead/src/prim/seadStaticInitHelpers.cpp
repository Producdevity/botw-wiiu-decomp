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

[[maybe_unused]] void initStaticBlock_0307d994() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x02f74348u, 0x00000002u);
#endif
    [[maybe_unused]] const u32 rd1 = readGuestU32(0x104698d0u);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x02e8ed94u, rd1, 0x00000003u, 0x00000001u, 0x00000000u, 0x00000000u);
#endif
}

[[maybe_unused]] void initStaticBlock_0307da78() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x02f40838u, 0x00000001u, 0xffffffffu, 0x10549fecu);
#endif
    [[maybe_unused]] const u32 rd1 = readGuestU32(0x104698d0u);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x02e8eb14u, rd1, 0x00000002u, 0x00000000u);
#endif
}

[[maybe_unused]] void initStaticBlock_0307dac0() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x02f74348u, 0x00000001u);
#endif
    [[maybe_unused]] const u32 rd1 = readGuestU32(0x104698d0u);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x02e8eb14u, rd1, 0x00000003u, 0x00000000u);
#endif
}

[[maybe_unused]] void initStaticBlock_03091c48() {
    writeGuestU32(0x10549640u, 0x10263910u);
    writeGuestU32(0x1054963cu, 0x1025ec74u);
    writeGuestU32(0x10549638u, 0x10263910u);
    writeGuestU32(0x10549634u, 0x1025ecbcu);
    writeGuestU32(0x10549650u, 0x10263910u);
    writeGuestU32(0x10549648u, 0x10263910u);
    writeGuestU32(0x10549644u, 0x1025ec68u);
    writeGuestU32(0x1054964cu, 0x1025ec94u);
    writeGuestU32(0x10549658u, 0x10263910u);
    writeGuestU32(0x10549654u, 0x1025eca4u);
}

[[maybe_unused]] void initStaticBlock_030aa4c4() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030a9cf8u, 0x10549708u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030de0e0u, 0x10549714u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0420ce6cu, 0x1046c898u);
#endif
    writeGuestU32(0x10549728u, 0x00000000u);
    writeGuestU32(0x1054972cu, 0x00000000u);
    writeGuestU32(0x10549724u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0308ea24u, 0x10549724u, 0x00000004u, 0x10549730u);
#endif
    writeGuestU32(0x1054977cu, 0x00000000u);
    writeGuestU32(0x10549780u, 0x00000000u);
    writeGuestU32(0x10549784u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0308ea24u, 0x1054977cu, 0x00000004u, 0x10549788u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030bb49cu, 0x10549740u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0420ce6cu, 0x1046c8a4u);
#endif
    writeGuestU32(0x10549720u, 0x00000000u);
    writeGuestU32(0x10549700u, 0x00000000u);
    writeGuestU32(0x10549704u, 0x00000000u);
}

[[maybe_unused]] void initStaticBlock_030b0be0() {
    writeGuestU32(0x10549ff0u, 0x10263910u);
    writeGuestU32(0x10549fecu, 0x1026390eu);
    writeGuestU32(0x10549ff8u, 0x10263930u);
    writeGuestU32(0x10549ff4u, 0x1026390cu);
}

[[maybe_unused]] void initStaticBlock_030b4c30() {
    writeGuestU32(0x10549ffcu, 0x00000056u);
    writeGuestU32(0x1054a000u, 0x1026dc64u);
    writeGuestU32(0x1054a004u, 0x00000056u);
    writeGuestU32(0x1054a008u, 0x1026ddbcu);
}

[[maybe_unused]] void initStaticBlock_030b95f8() {
    writeGuestU32(0x1054a010u, 0x1027d0b4u);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030b9650u, 0x1054a014u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0420ce6cu, 0x1046c8fcu);
#endif
}

[[maybe_unused]] void initStaticBlock_030c9c4c() {
    writeGuestU32(0x1054aa68u, 0x10263910u);
    writeGuestU32(0x1054aa64u, 0x1027bea4u);
    writeGuestU32(0x1054aa70u, 0x10263910u);
    writeGuestU32(0x1054aa6cu, 0x1027beb0u);
}

[[maybe_unused]] void initStaticBlock_030caa2c() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030ca998u, 0x1054aaccu, 0x00000001u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030ca998u, 0x1054aad0u, 0x00000002u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030ca998u, 0x1054aad4u, 0x00000003u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030ca998u, 0x1054aad8u, 0x00000004u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030ca998u, 0x1054aadcu, 0x00000005u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030ca998u, 0x1054aae0u, 0x00000006u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030ca998u, 0x1054aae4u, 0x00000007u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030ca998u, 0x1054aae8u, 0x00000008u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030ca998u, 0x1054aaecu, 0x00000009u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030ca998u, 0x1054aaf0u, 0x0000000au);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030ca998u, 0x1054aaf4u, 0x0000000bu);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030ca998u, 0x1054aaf8u, 0x0000000cu);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030ca988u, 0x1054aafcu, 0x000007b2u);
#endif
    [[maybe_unused]] const u32 rd13 = readGuestU32(0x1054aaccu);
    writeGuestU32(0x1054ab00u, rd13);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030caa0cu, 0x1054ab04u, 0x00000001u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030caa14u, 0x1054ab08u, 0x00000000u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030caa1cu, 0x1054ab0cu);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030caa24u, 0x1054ab10u);
#endif
}

[[maybe_unused]] void initStaticBlock_030cb5f8() {
#if BOTW_GUEST_LAYOUT
    const u32 c0 =
        botw::abi::call<u32>(0x0420cbd8u, 0x1054aba0u, 0x00000020u, 0x00000004u, 0x030cb634u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x030cb57cu, c0);
#endif
}

[[maybe_unused]] void initStaticBlock_030d7820() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x1046c9ecu);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x04348b78u, 0x00000001u, rd0);
#endif
    writeGuestU32(0x1046c9ecu, 0x00000000u);
}

[[maybe_unused]] void initStaticBlock_030d8298() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x043489d0u, 0x00000001u, 0x1046c9ecu);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x04348b78u, 0x00000001u, 0x030d8244u);
#endif
}

[[maybe_unused]] void initStaticBlock_030d8730() {
    writeGuestU32(0x1054ac28u, 0x10263910u);
    writeGuestU32(0x1054ac24u, 0x1027c700u);
    writeGuestU32(0x1054ac30u, 0x10263910u);
    writeGuestU32(0x1054ac2cu, 0x1027c6e4u);
}

[[maybe_unused]] void initStaticBlock_03cc04d8() {
#if BOTW_GUEST_LAYOUT
    const u32 c0 = botw::abi::call<u32>(0x03cc0398u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03c92f98u, c0);
#endif
}

} // namespace

BOTW_EXPORT(0x0307d994, &initStaticBlock_0307d994);
BOTW_EXPORT(0x0307da78, &initStaticBlock_0307da78);
BOTW_EXPORT(0x0307dac0, &initStaticBlock_0307dac0);
BOTW_EXPORT(0x03091c48, &initStaticBlock_03091c48);
BOTW_EXPORT(0x030aa4c4, &initStaticBlock_030aa4c4);
BOTW_EXPORT(0x030b0be0, &initStaticBlock_030b0be0);
BOTW_EXPORT(0x030b4c30, &initStaticBlock_030b4c30);
BOTW_EXPORT(0x030b95f8, &initStaticBlock_030b95f8);
BOTW_EXPORT(0x030c9c4c, &initStaticBlock_030c9c4c);
BOTW_EXPORT(0x030caa2c, &initStaticBlock_030caa2c);
BOTW_EXPORT(0x030cb5f8, &initStaticBlock_030cb5f8);
BOTW_EXPORT(0x030d8730, &initStaticBlock_030d8730);
