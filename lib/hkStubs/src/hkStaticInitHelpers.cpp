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

[[maybe_unused]] void initStaticBlock_03f76874() {
#if BOTW_GUEST_LAYOUT
    const u32 c0 = botw::abi::call<u32>(0x03f92140u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03f925acu, c0);
#endif
}

[[maybe_unused]] void initStaticBlock_03f7a86c() {
    writeGuestU32(0x105baf50u, 0x103fcabcu);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0420ce6cu, 0x1047ff44u);
#endif
    writeGuestU32(0x105baf58u, 0x103fcb8cu);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0420ce6cu, 0x1047ff50u);
#endif
    writeGuestU32(0x105baf54u, 0x103fcb24u);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0420ce6cu, 0x1047ff5cu);
#endif
}

[[maybe_unused]] void initStaticBlock_03f7be24() {
    writeGuestU32(0x105baf5cu, 0x103fd6fcu);
    writeGuestU32(0x105baf60u, 0x00000000u);
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x105bb51cu);
    writeGuestU32(0x105baf68u, 0x1047ff68u);
    writeGuestU32(0x105bb51cu, 0x105baf5cu);
    writeGuestU32(0x105baf64u, rd0);
}

[[maybe_unused]] void initStaticBlock_03f7beec() {
    writeGuestU32(0x105baf6cu, 0x103fd750u);
    writeGuestU32(0x105baf70u, 0x00000000u);
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x105bb51cu);
    writeGuestU32(0x105baf78u, 0x1047ff6cu);
    writeGuestU32(0x105bb51cu, 0x105baf6cu);
    writeGuestU32(0x105baf74u, rd0);
}

[[maybe_unused]] void initStaticBlock_03fa5570() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03f99d2cu, 0x105bb5d8u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0420ce6cu, 0x10480008u);
#endif
}

[[maybe_unused]] void initStaticBlock_0403cf3c() {
    writeGuestU32(0x105bc808u, 0xffff0001u);
    writeGuestU32(0x105bc80cu, 0x00000000u);
    writeGuestU32(0x105bc804u, 0x10404480u);
}

[[maybe_unused]] void initStaticBlock_04052378() {
    writeGuestU32(0x105bcc60u, 0x00000000u);
    writeGuestU32(0x105bcc64u, 0x00000001u);
    writeGuestU32(0x105bcc68u, 0x00000002u);
    writeGuestU32(0x105bcc6cu, 0x00000000u);
    writeGuestU32(0x105bcc70u, 0x00000001u);
    writeGuestU32(0x105bcc74u, 0x00000002u);
}

[[maybe_unused]] void initStaticBlock_04160b58() {
#if BOTW_GUEST_LAYOUT
    const u32 c0 = botw::abi::call<u32>(0x0419e38cu);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x041a5fccu, c0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c2 = botw::abi::call<u32>(0x041622f4u, c1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c3 = botw::abi::call<u32>(0x04164798u, c2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c4 = botw::abi::call<u32>(0x041a0c28u, c3);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c5 = botw::abi::call<u32>(0x041a3294u, c4);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c6 = botw::abi::call<u32>(0x0419d788u, c5);
#else
    [[maybe_unused]] const u32 c6 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c7 = botw::abi::call<u32>(0x041a4050u, c6);
#else
    [[maybe_unused]] const u32 c7 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c8 = botw::abi::call<u32>(0x041995b8u, c7);
#else
    [[maybe_unused]] const u32 c8 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c9 = botw::abi::call<u32>(0x0419ac80u, c8);
#else
    [[maybe_unused]] const u32 c9 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c10 = botw::abi::call<u32>(0x04164120u, c9);
#else
    [[maybe_unused]] const u32 c10 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c11 = botw::abi::call<u32>(0x041a63e0u, c10);
#else
    [[maybe_unused]] const u32 c11 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c12 = botw::abi::call<u32>(0x041a7fb8u, c11);
#else
    [[maybe_unused]] const u32 c12 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c13 = botw::abi::call<u32>(0x04178ab0u, c12);
#else
    [[maybe_unused]] const u32 c13 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c14 = botw::abi::call<u32>(0x041961f4u, c13);
#else
    [[maybe_unused]] const u32 c14 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c15 = botw::abi::call<u32>(0x041988acu, c14);
#else
    [[maybe_unused]] const u32 c15 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c16 = botw::abi::call<u32>(0x0419c094u, c15);
#else
    [[maybe_unused]] const u32 c16 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c17 = botw::abi::call<u32>(0x0419d248u, c16);
#else
    [[maybe_unused]] const u32 c17 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c18 = botw::abi::call<u32>(0x0419cc64u, c17);
#else
    [[maybe_unused]] const u32 c18 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c19 = botw::abi::call<u32>(0x041a50c8u, c18);
#else
    [[maybe_unused]] const u32 c19 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x04196768u, c19);
#endif
}

[[maybe_unused]] void initStaticBlock_041622f4() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x1040e5dcu, 0x041621c4u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x10480374u, c1);
}

[[maybe_unused]] void initStaticBlock_04164120() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x1040e810u, 0x04163f88u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x1048037cu, c1);
}

[[maybe_unused]] void initStaticBlock_04164798() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x1040ea00u, 0x041646f0u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x10480380u, c1);
}

[[maybe_unused]] void initStaticBlock_04178ab0() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x1040ee10u, 0x04178008u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x1048038cu, c1);
    [[maybe_unused]] const u32 rd2 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c3 = botw::abi::call<u32>(0x0420c3a4u, rd2, 0x1040ee18u, 0x041785ecu);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    writeGuestU32(0x10480390u, c3);
}

[[maybe_unused]] void initStaticBlock_04178f00() {
#if BOTW_GUEST_LAYOUT
    const u32 c0 =
        botw::abi::call<u32>(0x03f7a278u, 0x000000f0u, 0x000000f0u, 0x000000f0u, 0x000000ffu);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeGuestU32(0x105c9b84u, c0);
#if BOTW_GUEST_LAYOUT
    const u32 c1 =
        botw::abi::call<u32>(0x03f7a278u, 0x00000078u, 0x00000078u, 0x00000078u, 0x000000ffu);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x105c9b88u, c1);
}

[[maybe_unused]] void initStaticBlock_041961f4() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x1040f174u, 0x04196018u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x10480398u, c1);
}

[[maybe_unused]] void initStaticBlock_04196768() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x1040f2dcu, 0x04196658u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x1048039cu, c1);
}

[[maybe_unused]] void initStaticBlock_041988ac() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x1040f554u, 0x04198764u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104803a4u, c1);
}

[[maybe_unused]] void initStaticBlock_041988ec() {
#if BOTW_GUEST_LAYOUT
    const u32 c0 =
        botw::abi::call<u32>(0x03f7a278u, 0x000000c8u, 0x000000c8u, 0x000000ffu, 0x00000050u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeGuestU32(0x105c9b9cu, c0);
#if BOTW_GUEST_LAYOUT
    const u32 c1 =
        botw::abi::call<u32>(0x03f7a278u, 0x000000c8u, 0x000000ffu, 0x000000c8u, 0x00000096u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x105c9ba0u, c1);
}

[[maybe_unused]] void initStaticBlock_041995b8() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x1040f7f8u, 0x04199510u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104803a8u, c1);
}

[[maybe_unused]] void initStaticBlock_0419ac80() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x1040f9acu, 0x0419ab18u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104803acu, c1);
}

[[maybe_unused]] void initStaticBlock_0419c094() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x1040fc38u, 0x0419bf64u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104803b0u, c1);
}

[[maybe_unused]] void initStaticBlock_0419cc64() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x1040fe44u, 0x0419cb6cu);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104803b4u, c1);
}

[[maybe_unused]] void initStaticBlock_0419d248() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x1040ff9cu, 0x0419d1a4u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x105c9bd0u, c1);
    [[maybe_unused]] const u32 rd2 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c3 = botw::abi::call<u32>(0x0420c3a4u, rd2, 0x1040ffc4u, 0x0419d100u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    writeGuestU32(0x105c9bccu, c3);
}

[[maybe_unused]] void initStaticBlock_0419d788() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x10410230u, 0x0419d6d4u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104803b8u, c1);
}

[[maybe_unused]] void initStaticBlock_0419e38c() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x10410390u, 0x0419e224u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104803bcu, c1);
}

[[maybe_unused]] void initStaticBlock_041a0c28() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x10410510u, 0x041a0ac0u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104803c0u, c1);
}

[[maybe_unused]] void initStaticBlock_041a3294() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x10410888u, 0x041a3134u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104803c8u, c1);
}

[[maybe_unused]] void initStaticBlock_041a32d4() {
#if BOTW_GUEST_LAYOUT
    const u32 c0 =
        botw::abi::call<u32>(0x03f7a278u, 0x0000008cu, 0x000000f0u, 0x0000008cu, 0x0000008cu);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeGuestU32(0x105c9bd4u, c0);
#if BOTW_GUEST_LAYOUT
    const u32 c1 =
        botw::abi::call<u32>(0x03f7a278u, 0x00000046u, 0x000000c8u, 0x00000046u, 0x0000008cu);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x105c9bd8u, c1);
}

[[maybe_unused]] void initStaticBlock_041a4050() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x10410ba0u, 0x041a3f9cu);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104803ccu, c1);
}

[[maybe_unused]] void initStaticBlock_041a50c8() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x10410d24u, 0x041a5014u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104803d0u, c1);
}

[[maybe_unused]] void initStaticBlock_041a5fcc() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x10410f88u, 0x041a5e64u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104803d4u, c1);
}

[[maybe_unused]] void initStaticBlock_041a63e0() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x104110e4u, 0x041a632cu);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104803d8u, c1);
}

[[maybe_unused]] void initStaticBlock_041a7fb8() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x104112f0u, 0x041a7e88u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104803e0u, c1);
}

[[maybe_unused]] void initStaticBlock_041a7ff8() {
#if BOTW_GUEST_LAYOUT
    const u32 c0 =
        botw::abi::call<u32>(0x03f7a278u, 0x000000f0u, 0x000000c8u, 0x00000000u, 0x000000c8u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeGuestU32(0x105c9becu, c0);
    [[maybe_unused]] const u32 rd1 = readGuestU32(0x105bb51cu);
    writeGuestU32(0x105c9bdcu, 0x104112fcu);
    writeGuestU32(0x105bb51cu, 0x105c9bdcu);
    writeGuestU32(0x105c9be8u, 0x104803e4u);
    writeGuestU32(0x105c9be0u, 0x041a6970u);
    writeGuestU32(0x105c9be4u, rd1);
}

[[maybe_unused]] void initStaticBlock_041cdbe4() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x041d01c0u, 0x105ca7d8u, 0x1041972cu, 0xffffffffu, 0x1041480cu);
#endif
    [[maybe_unused]] const u32 rd1 = readGuestU32(0x105bb51cu);
    writeGuestU32(0x105ca7f0u, 0x104146e0u);
    writeGuestU32(0x105bb51cu, 0x105ca7f0u);
    writeGuestU32(0x105ca7fcu, 0x10480984u);
    writeGuestU32(0x105ca7f4u, 0x041cd9a8u);
    writeGuestU32(0x105ca7f8u, rd1);
}

[[maybe_unused]] void initStaticBlock_04209bec() {
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x104809acu);
#if BOTW_GUEST_LAYOUT
    const u32 c1 = botw::abi::call<u32>(0x0420c3a4u, rd0, 0x10416c64u, 0x04209ad4u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeGuestU32(0x104809a8u, c1);
}

[[maybe_unused]] void initStaticBlock_04217654() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0428e428u, 0x105d56b8u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0428e428u, 0x105bd4f8u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0428e428u, 0x105bd61cu);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0428e428u, 0x105bd5d4u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0428e428u, 0x105c9b10u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0428e428u, 0x105d3af0u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0428e428u, 0x105c9af8u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0428e428u, 0x105d8e44u);
#endif
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0428e428u, 0x105d5e54u);
#endif
}

[[maybe_unused]] void initStaticBlock_04290118() {
    writeGuestU32(0x105d222cu, 0x1043980cu);
    [[maybe_unused]] const u32 rd0 = readGuestU32(0x105bb51cu);
    writeGuestU32(0x105bb51cu, 0x105d222cu);
    writeGuestU32(0x105d223cu, 0x00000000u);
    writeGuestU32(0x105d2240u, 0x00000000u);
    writeGuestU32(0x105d2244u, 0x00000000u);
    writeGuestU32(0x105d2230u, 0x0428ff40u);
    writeGuestU32(0x105d2238u, 0x10483728u);
    writeGuestU32(0x105d2234u, rd0);
    writeGuestU32(0x105d2248u, 0x00000000u);
}

[[maybe_unused]] void initStaticBlock_0432babc() {
#if BOTW_GUEST_LAYOUT
    const u32 c0 =
        botw::abi::call<u32>(0x03f7a278u, 0x000000ffu, 0x000000ffu, 0x000000ffu, 0x00000070u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] const u32 rd1 = readGuestU32(0x10485030u);
    writeGuestU32(0x105d9a58u, c0);
    writeGuestU32(0x1048506cu, rd1);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03f78708u, 0x105d99c8u, 0x10454b64u, 0x00000000u, 0x00000010u,
                          0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u);
#endif
    writeGuestU32(0x105d99fcu, 0x10454b80u);
    writeGuestU32(0x105d9a04u, 0x0432ba70u);
    writeGuestU32(0x105d9a08u, 0x00000000u);
    writeGuestU32(0x105d9a00u, 0x00000000u);
    writeGuestU32(0x105d9a0cu, 0x00000010u);
    writeGuestU32(0x105d99f8u, 0x10454b64u);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x03f78708u, 0x105d9a10u, 0x10454ba0u, 0x105bacb4u, 0x00000044u,
                          0x00000000u, 0x00000003u, 0x10454c18u, 0x00000002u);
#endif
#if BOTW_GUEST_LAYOUT
    const u32 c4 = botw::abi::call<u32>(0x0420ce94u, 0x1045596cu);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
    writeGuestU32(0x105d9a48u, 0x0432ba74u);
    writeGuestU32(0x105d9a44u, 0x10454bb4u);
    writeGuestU32(0x105d9a54u, 0x00000044u);
    writeGuestU32(0x105d9a40u, 0x10454ba0u);
    writeGuestU32(0x105d9a50u, c4);
    writeGuestU32(0x105d9a4cu, 0x0432baa8u);
}

[[maybe_unused]] void initStaticBlock_04332340() {
#if BOTW_GUEST_LAYOUT
    const u32 c0 =
        botw::abi::call<u32>(0x03f7a278u, 0x000000ffu, 0x000000ffu, 0x000000ffu, 0x00000070u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeGuestU32(0x105d9a5cu, c0);
}

} // namespace

BOTW_EXPORT(0x03f76874, &initStaticBlock_03f76874);
BOTW_EXPORT(0x03f7a86c, &initStaticBlock_03f7a86c);
BOTW_EXPORT(0x03f7be24, &initStaticBlock_03f7be24);
BOTW_EXPORT(0x03f7beec, &initStaticBlock_03f7beec);
BOTW_EXPORT(0x03fa5570, &initStaticBlock_03fa5570);
BOTW_EXPORT(0x0403cf3c, &initStaticBlock_0403cf3c);
BOTW_EXPORT(0x04052378, &initStaticBlock_04052378);
BOTW_EXPORT(0x04160b58, &initStaticBlock_04160b58);
BOTW_EXPORT(0x041622f4, &initStaticBlock_041622f4);
BOTW_EXPORT(0x04164120, &initStaticBlock_04164120);
BOTW_EXPORT(0x04164798, &initStaticBlock_04164798);
BOTW_EXPORT(0x04178ab0, &initStaticBlock_04178ab0);
BOTW_EXPORT(0x04178f00, &initStaticBlock_04178f00);
BOTW_EXPORT(0x041961f4, &initStaticBlock_041961f4);
BOTW_EXPORT(0x04196768, &initStaticBlock_04196768);
BOTW_EXPORT(0x041988ac, &initStaticBlock_041988ac);
BOTW_EXPORT(0x041988ec, &initStaticBlock_041988ec);
BOTW_EXPORT(0x041995b8, &initStaticBlock_041995b8);
BOTW_EXPORT(0x0419ac80, &initStaticBlock_0419ac80);
BOTW_EXPORT(0x0419c094, &initStaticBlock_0419c094);
BOTW_EXPORT(0x0419cc64, &initStaticBlock_0419cc64);
BOTW_EXPORT(0x0419d248, &initStaticBlock_0419d248);
BOTW_EXPORT(0x0419d788, &initStaticBlock_0419d788);
BOTW_EXPORT(0x0419e38c, &initStaticBlock_0419e38c);
BOTW_EXPORT(0x041a0c28, &initStaticBlock_041a0c28);
BOTW_EXPORT(0x041a3294, &initStaticBlock_041a3294);
BOTW_EXPORT(0x041a32d4, &initStaticBlock_041a32d4);
BOTW_EXPORT(0x041a4050, &initStaticBlock_041a4050);
BOTW_EXPORT(0x041a50c8, &initStaticBlock_041a50c8);
BOTW_EXPORT(0x041a5fcc, &initStaticBlock_041a5fcc);
BOTW_EXPORT(0x041a63e0, &initStaticBlock_041a63e0);
BOTW_EXPORT(0x041a7fb8, &initStaticBlock_041a7fb8);
BOTW_EXPORT(0x041a7ff8, &initStaticBlock_041a7ff8);
BOTW_EXPORT(0x041cdbe4, &initStaticBlock_041cdbe4);
BOTW_EXPORT(0x04209bec, &initStaticBlock_04209bec);
BOTW_EXPORT(0x04217654, &initStaticBlock_04217654);
BOTW_EXPORT(0x04290118, &initStaticBlock_04290118);
BOTW_EXPORT(0x0432babc, &initStaticBlock_0432babc);
BOTW_EXPORT(0x04332340, &initStaticBlock_04332340);
