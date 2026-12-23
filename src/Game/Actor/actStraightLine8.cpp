#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>

namespace {

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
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

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

template <std::size_t N>
[[maybe_unused]] inline void fillGuestU32Offsets(u32 baseAddr, const std::array<u32, N>& offsets,
                                                 u32 val) {
    for (u32 offset : offsets) {
        writeGuestU32(baseAddr + offset, val);
    }
}

[[maybe_unused]] inline void initActorStaticBlock(u32 baseAddr, u32 srcAt04, u32 srcAt08,
                                                  u32 srcGroup28, u32 srcGroup33, u32 srcGroup15) {
    const u32 valAt04 = readGuestU32(srcAt04);
    const u32 valAt08 = readGuestU32(srcAt08);
    const u32 valGroup28 = readGuestU32(srcGroup28);
    const u32 valGroup33 = readGuestU32(srcGroup33);
    const u32 valGroup15 = readGuestU32(srcGroup15);

    writeGuestU32(baseAddr + 0x000u, 0u);
    writeGuestU32(baseAddr + 0x004u, valAt04);
    writeGuestU32(baseAddr + 0x008u, valAt08);
    writeGuestU32(baseAddr + 0x00cu, 0x008004efu);
    writeGuestU8(baseAddr + 0x010u, 0u);
    writeGuestU8(baseAddr + 0x011u, 0xfeu);

    static constexpr std::array<u32, 28> kOffsets28 = {
        0x014u, 0x018u, 0x01cu, 0x024u, 0x028u, 0x02cu, 0x078u, 0x07cu, 0x088u, 0x08cu,
        0x094u, 0x09cu, 0x0a4u, 0x0acu, 0x0b4u, 0x0b8u, 0x0c4u, 0x0c8u, 0x0dcu, 0x0ecu,
        0x0f8u, 0x108u, 0x114u, 0x124u, 0x134u, 0x138u, 0x13cu, 0x140u,
    };
    static constexpr std::array<u32, 33> kOffsets33 = {
        0x020u, 0x040u, 0x054u, 0x058u, 0x05cu, 0x060u, 0x064u, 0x068u, 0x06cu, 0x074u, 0x080u,
        0x084u, 0x098u, 0x0a0u, 0x0a8u, 0x0bcu, 0x0c0u, 0x0ccu, 0x0d4u, 0x0d8u, 0x0e0u, 0x0e4u,
        0x0e8u, 0x0f4u, 0x0fcu, 0x100u, 0x104u, 0x10cu, 0x118u, 0x11cu, 0x120u, 0x128u, 0x12cu,
    };
    static constexpr std::array<u32, 15> kOffsets15 = {
        0x030u, 0x034u, 0x038u, 0x03cu, 0x044u, 0x048u, 0x04cu, 0x050u,
        0x070u, 0x090u, 0x0b0u, 0x0d0u, 0x0f0u, 0x110u, 0x130u,
    };
    static constexpr std::array<u32, 3> kOffsetsTail = {
        0x144u,
        0x148u,
        0x14cu,
    };

    fillGuestU32Offsets(baseAddr, kOffsets28, valGroup28);
    fillGuestU32Offsets(baseAddr, kOffsets33, valGroup33);
    fillGuestU32Offsets(baseAddr, kOffsets15, valGroup15);
    fillGuestU32Offsets(baseAddr, kOffsetsTail, valAt08);
}

} // namespace

namespace uking {

void initActorStatic_02845db8() {
    initActorStaticBlock(0x104e92d4u, 0x10144248u, 0x1014424cu, 0x10144240u, 0x10144244u,
                         0x10144250u);
}

void initActorStatic_02852b58() {
    initActorStaticBlock(0x104e96f4u, 0x101468e4u, 0x101468e8u, 0x101468ecu, 0x101468f0u,
                         0x101468f4u);
}

void initActorStatic_0285c554() {
    initActorStaticBlock(0x104e9dd0u, 0x10147fb4u, 0x10147fb8u, 0x10147fbcu, 0x10147fc0u,
                         0x10147fc4u);
}

void initActorStatic_0288cb10() {
    initActorStaticBlock(0x104ebd14u, 0x1014e9dcu, 0x1014e9e0u, 0x1014e9d8u, 0x1014e9e4u,
                         0x1014e9e8u);
}

void initActorStatic_0289e43c() {
    initActorStaticBlock(0x104ec6f4u, 0x10152734u, 0x10152738u, 0x1015272cu, 0x1015273cu,
                         0x10152730u);
}

void initActorStatic_0291b0f8() {
    initActorStaticBlock(0x104f12c0u, 0x10164da0u, 0x10164da4u, 0x10164d5cu, 0x10164da8u,
                         0x10164d68u);
}

void initActorStatic_029345bc() {
    initActorStaticBlock(0x104f2318u, 0x1016a100u, 0x1016a104u, 0x1016a108u, 0x1016a10cu,
                         0x1016a110u);
}

void initActorStatic_02934dc8() {
    initActorStaticBlock(0x104f2578u, 0x1016a5a8u, 0x1016a5acu, 0x1016a5b0u, 0x1016a5b4u,
                         0x1016a5b8u);
}

void initActorStatic_029372ec() {
    initActorStaticBlock(0x104f270cu, 0x1016ac9cu, 0x1016aca0u, 0x1016ac90u, 0x1016ac94u,
                         0x1016ac98u);
}

void initActorStatic_0295bf10() {
    initActorStaticBlock(0x104f3164u, 0x1016dbf8u, 0x1016dbfcu, 0x1016dc00u, 0x1016dc04u,
                         0x1016dc08u);
}

void initActorStatic_029afa48() {
    initActorStaticBlock(0x104f6344u, 0x10179068u, 0x1017906cu, 0x10179070u, 0x10179074u,
                         0x10179078u);
}

void initActorStatic_029b11d8() {
    initActorStaticBlock(0x104f6500u, 0x101794e0u, 0x101794e4u, 0x101794b8u, 0x101794e8u,
                         0x101794bcu);
}

void initActorStatic_029b3d70() {
    initActorStaticBlock(0x104f6748u, 0x10179f88u, 0x10179f8cu, 0x10179f58u, 0x10179f90u,
                         0x10179f94u);
}

void initActorStatic_029b4304() {
    initActorStaticBlock(0x104f6898u, 0x1017a070u, 0x1017a074u, 0x1017a078u, 0x1017a07cu,
                         0x1017a080u);
}

void initActorStatic_029b5e7c() {
    initActorStaticBlock(0x104f6a60u, 0x1017a90cu, 0x1017a910u, 0x1017a8dcu, 0x1017a914u,
                         0x1017a918u);
}

void initActorStatic_029b7440() {
    initActorStaticBlock(0x104f6c18u, 0x1017b1bcu, 0x1017b1c0u, 0x1017b1c4u, 0x1017b1c8u,
                         0x1017b1ccu);
}

void initActorStatic_029b7698() {
    initActorStaticBlock(0x104f6d68u, 0x1017b2a0u, 0x1017b2a4u, 0x1017b2a8u, 0x1017b2acu,
                         0x1017b2b0u);
}

void initActorStatic_029b9714() {
    initActorStaticBlock(0x104f70d8u, 0x1017b9f0u, 0x1017b9f4u, 0x1017b9f8u, 0x1017b9fcu,
                         0x1017ba00u);
}

void initActorStatic_029ba114() {
    initActorStaticBlock(0x104f729cu, 0x1017bc34u, 0x1017bc38u, 0x1017bc3cu, 0x1017bc40u,
                         0x1017bc44u);
}

void initActorStatic_029ba968() {
    initActorStaticBlock(0x104f73ecu, 0x1017bd6cu, 0x1017bd70u, 0x1017bd08u, 0x1017bd74u,
                         0x1017bd78u);
}

void initActorStatic_029bb91c() {
    initActorStaticBlock(0x104f755cu, 0x1017c030u, 0x1017c034u, 0x1017c038u, 0x1017c03cu,
                         0x1017c040u);
}

void initActorStatic_029bd040() {
    initActorStaticBlock(0x104f76dcu, 0x1017c47cu, 0x1017c480u, 0x1017c484u, 0x1017c46cu,
                         0x1017c488u);
}

void initActorStatic_029be98c() {
    initActorStaticBlock(0x104f7840u, 0x1017c878u, 0x1017c87cu, 0x1017c7b8u, 0x1017c880u,
                         0x1017c7c8u);
}

void initActorStatic_029bfca0() {
    initActorStaticBlock(0x104f7990u, 0x1017ca74u, 0x1017ca78u, 0x1017c98cu, 0x1017ca7cu,
                         0x1017ca80u);
}

void initActorStatic_029c1008() {
    initActorStaticBlock(0x104f7b24u, 0x1017cdc4u, 0x1017cdc8u, 0x1017cdccu, 0x1017cdd0u,
                         0x1017cdd4u);
}

void initActorStatic_029c62e0() {
    initActorStaticBlock(0x104f7f78u, 0x1017dab8u, 0x1017dabcu, 0x1017dac0u, 0x1017dac4u,
                         0x1017dac8u);
}

void initActorStatic_029c7840() {
    initActorStaticBlock(0x104f8300u, 0x1017de6cu, 0x1017de70u, 0x1017de74u, 0x1017de78u,
                         0x1017de7cu);
}

void initActorStatic_029c8a88() {
    initActorStaticBlock(0x104f8484u, 0x1017e154u, 0x1017e158u, 0x1017e15cu, 0x1017e160u,
                         0x1017e164u);
}

void initActorStatic_029c9fd4() {
    initActorStaticBlock(0x104f8660u, 0x1017e798u, 0x1017e79cu, 0x1017e7a0u, 0x1017e7a4u,
                         0x1017e7a8u);
}

void initActorStatic_029ca754() {
    initActorStaticBlock(0x104f87d0u, 0x1017e99cu, 0x1017e9a0u, 0x1017e9a4u, 0x1017e9a8u,
                         0x1017e9acu);
}

void initActorStatic_029cc624() {
    initActorStaticBlock(0x104f8974u, 0x1017edbcu, 0x1017edc0u, 0x1017edc4u, 0x1017eda8u,
                         0x1017edc8u);
}

void initActorStatic_029cd6b4() {
    initActorStaticBlock(0x104f8b04u, 0x1017f10cu, 0x1017f110u, 0x1017f114u, 0x1017f0f4u,
                         0x1017f118u);
}

} // namespace uking

BOTW_EXPORT(0x02845db8, &uking::initActorStatic_02845db8);
BOTW_EXPORT(0x02852b58, &uking::initActorStatic_02852b58);
BOTW_EXPORT(0x0285c554, &uking::initActorStatic_0285c554);
BOTW_EXPORT(0x0288cb10, &uking::initActorStatic_0288cb10);
BOTW_EXPORT(0x0289e43c, &uking::initActorStatic_0289e43c);
BOTW_EXPORT(0x0291b0f8, &uking::initActorStatic_0291b0f8);
BOTW_EXPORT(0x029345bc, &uking::initActorStatic_029345bc);
BOTW_EXPORT(0x02934dc8, &uking::initActorStatic_02934dc8);
BOTW_EXPORT(0x029372ec, &uking::initActorStatic_029372ec);
BOTW_EXPORT(0x0295bf10, &uking::initActorStatic_0295bf10);
BOTW_EXPORT(0x029afa48, &uking::initActorStatic_029afa48);
BOTW_EXPORT(0x029b11d8, &uking::initActorStatic_029b11d8);
BOTW_EXPORT(0x029b3d70, &uking::initActorStatic_029b3d70);
BOTW_EXPORT(0x029b4304, &uking::initActorStatic_029b4304);
BOTW_EXPORT(0x029b5e7c, &uking::initActorStatic_029b5e7c);
BOTW_EXPORT(0x029b7440, &uking::initActorStatic_029b7440);
BOTW_EXPORT(0x029b7698, &uking::initActorStatic_029b7698);
BOTW_EXPORT(0x029b9714, &uking::initActorStatic_029b9714);
BOTW_EXPORT(0x029ba114, &uking::initActorStatic_029ba114);
BOTW_EXPORT(0x029ba968, &uking::initActorStatic_029ba968);
BOTW_EXPORT(0x029bb91c, &uking::initActorStatic_029bb91c);
BOTW_EXPORT(0x029bd040, &uking::initActorStatic_029bd040);
BOTW_EXPORT(0x029be98c, &uking::initActorStatic_029be98c);
BOTW_EXPORT(0x029bfca0, &uking::initActorStatic_029bfca0);
BOTW_EXPORT(0x029c1008, &uking::initActorStatic_029c1008);
BOTW_EXPORT(0x029c62e0, &uking::initActorStatic_029c62e0);
BOTW_EXPORT(0x029c7840, &uking::initActorStatic_029c7840);
BOTW_EXPORT(0x029c8a88, &uking::initActorStatic_029c8a88);
BOTW_EXPORT(0x029c9fd4, &uking::initActorStatic_029c9fd4);
BOTW_EXPORT(0x029ca754, &uking::initActorStatic_029ca754);
BOTW_EXPORT(0x029cc624, &uking::initActorStatic_029cc624);
BOTW_EXPORT(0x029cd6b4, &uking::initActorStatic_029cd6b4);
