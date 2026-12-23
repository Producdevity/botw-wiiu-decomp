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

void initActorStatic_024df330() {
    initActorStaticBlock(0x104cc11cu, 0x100cb894u, 0x100cb898u, 0x100cb890u, 0x100cb89cu,
                         0x100cb8a0u);
}

void initActorStatic_024ea300() {
    initActorStaticBlock(0x104cc770u, 0x100cd558u, 0x100cd55cu, 0x100cd550u, 0x100cd560u,
                         0x100cd554u);
}

void initActorStatic_024ec018() {
    initActorStaticBlock(0x104cca30u, 0x100cda08u, 0x100cda0cu, 0x100cda10u, 0x100cda14u,
                         0x100cda18u);
}

void initActorStatic_024ff1ec() {
    initActorStaticBlock(0x104cd870u, 0x100d0d40u, 0x100d0d44u, 0x100d0d18u, 0x100d0d28u,
                         0x100d0d1cu);
}

void initActorStatic_0250dbf4() {
    initActorStaticBlock(0x104ce398u, 0x100d39ccu, 0x100d39d0u, 0x100d39b0u, 0x100d39b8u,
                         0x100d39d4u);
}

void initActorStatic_025135f0() {
    initActorStaticBlock(0x104ce920u, 0x100d4a48u, 0x100d4a4cu, 0x100d490cu, 0x100d4a40u,
                         0x100d4a44u);
}

void initActorStatic_02545a60() {
    initActorStaticBlock(0x104d00e4u, 0x100db380u, 0x100db384u, 0x100db378u, 0x100db388u,
                         0x100db37cu);
}

void initActorStatic_0256f530() {
    initActorStaticBlock(0x104d17f0u, 0x100e2ba4u, 0x100e2ba8u, 0x100e2bacu, 0x100e2ba0u,
                         0x100e2bb0u);
}

void initActorStatic_02598b64() {
    initActorStaticBlock(0x104d31d0u, 0x100e8964u, 0x100e8968u, 0x100e896cu, 0x100e8970u,
                         0x100e8974u);
}

void initActorStatic_025fd5f8() {
    initActorStaticBlock(0x104d5b60u, 0x100f3fecu, 0x100f3ff0u, 0x100f3ff4u, 0x100f3ff8u,
                         0x100f3ffcu);
}

void initActorStatic_02615ce8() {
    initActorStaticBlock(0x104d6a24u, 0x100f7478u, 0x100f747cu, 0x100f7480u, 0x100f7484u,
                         0x100f7488u);
}

void initActorStatic_02645698() {
    initActorStaticBlock(0x104d8b14u, 0x100fec04u, 0x100fec08u, 0x100feb9cu, 0x100feb58u,
                         0x100feb50u);
}

void initActorStatic_0267412c() {
    initActorStaticBlock(0x104dae3cu, 0x1010613cu, 0x10106140u, 0x10106144u, 0x10106148u,
                         0x1010614cu);
}

void initActorStatic_02674ff4() {
    initActorStaticBlock(0x104daf8cu, 0x10106430u, 0x10106434u, 0x10106438u, 0x1010643cu,
                         0x10106440u);
}

void initActorStatic_0267a2f0() {
    initActorStaticBlock(0x104db62cu, 0x10107034u, 0x10107038u, 0x1010703cu, 0x10107040u,
                         0x10107044u);
}

void initActorStatic_026a08a0() {
    initActorStaticBlock(0x104dcf80u, 0x1010c754u, 0x1010c758u, 0x1010c748u, 0x1010c750u,
                         0x1010c74cu);
}

void initActorStatic_026a2ec0() {
    initActorStaticBlock(0x104dd370u, 0x1010cc78u, 0x1010cc7cu, 0x1010cc60u, 0x1010cc64u,
                         0x1010cc80u);
}

void initActorStatic_026a30e8() {
    initActorStaticBlock(0x104dd4c0u, 0x1010cd00u, 0x1010cd04u, 0x1010ccc8u, 0x1010cd08u,
                         0x1010cd0cu);
}

void initActorStatic_026f3164() {
    initActorStaticBlock(0x104df9a8u, 0x101193c0u, 0x101193c4u, 0x101193b8u, 0x101193c8u,
                         0x101193bcu);
}

void initActorStatic_0271b22c() {
    initActorStaticBlock(0x104e0d74u, 0x1011cbfcu, 0x1011cc00u, 0x1011cbf4u, 0x1011cbf8u,
                         0x1011cc04u);
}

void initActorStatic_02756274() {
    initActorStaticBlock(0x104e26b0u, 0x10124c34u, 0x10124c38u, 0x10124be0u, 0x10124bf4u,
                         0x10124c20u);
}

void initActorStatic_027882ec() {
    initActorStaticBlock(0x104e4224u, 0x1012c9f0u, 0x1012c9f4u, 0x1012c9f8u, 0x1012c9fcu,
                         0x1012ca00u);
}

void initActorStatic_027fea7c() {
    initActorStaticBlock(0x104e6c2cu, 0x10139f4cu, 0x10139f50u, 0x10139f54u, 0x10139f58u,
                         0x10139f5cu);
}

void initActorStatic_0281c98c() {
    initActorStaticBlock(0x104e7dd8u, 0x1013e19cu, 0x1013e1a0u, 0x1013e108u, 0x1013e100u,
                         0x1013e1a4u);
}

} // namespace uking

BOTW_EXPORT(0x024df330, &uking::initActorStatic_024df330);
BOTW_EXPORT(0x024ea300, &uking::initActorStatic_024ea300);
BOTW_EXPORT(0x024ec018, &uking::initActorStatic_024ec018);
BOTW_EXPORT(0x024ff1ec, &uking::initActorStatic_024ff1ec);
BOTW_EXPORT(0x0250dbf4, &uking::initActorStatic_0250dbf4);
BOTW_EXPORT(0x025135f0, &uking::initActorStatic_025135f0);
BOTW_EXPORT(0x02545a60, &uking::initActorStatic_02545a60);
BOTW_EXPORT(0x0256f530, &uking::initActorStatic_0256f530);
BOTW_EXPORT(0x02598b64, &uking::initActorStatic_02598b64);
BOTW_EXPORT(0x025fd5f8, &uking::initActorStatic_025fd5f8);
BOTW_EXPORT(0x02615ce8, &uking::initActorStatic_02615ce8);
BOTW_EXPORT(0x02645698, &uking::initActorStatic_02645698);
BOTW_EXPORT(0x0267412c, &uking::initActorStatic_0267412c);
BOTW_EXPORT(0x02674ff4, &uking::initActorStatic_02674ff4);
BOTW_EXPORT(0x0267a2f0, &uking::initActorStatic_0267a2f0);
BOTW_EXPORT(0x026a08a0, &uking::initActorStatic_026a08a0);
BOTW_EXPORT(0x026a2ec0, &uking::initActorStatic_026a2ec0);
BOTW_EXPORT(0x026a30e8, &uking::initActorStatic_026a30e8);
BOTW_EXPORT(0x026f3164, &uking::initActorStatic_026f3164);
BOTW_EXPORT(0x0271b22c, &uking::initActorStatic_0271b22c);
BOTW_EXPORT(0x02756274, &uking::initActorStatic_02756274);
BOTW_EXPORT(0x027882ec, &uking::initActorStatic_027882ec);
BOTW_EXPORT(0x027fea7c, &uking::initActorStatic_027fea7c);
BOTW_EXPORT(0x0281c98c, &uking::initActorStatic_0281c98c);
