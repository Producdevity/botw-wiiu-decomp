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

void initActorStatic_024945f0() {
    initActorStaticBlock(0x104ca7e8u, 0x100c3624u, 0x100c3628u, 0x100c362cu, 0x100c3630u,
                         0x100c3634u);
}

void initActorStatic_02495f88() {
    initActorStaticBlock(0x104ca938u, 0x100c370cu, 0x100c3710u, 0x100c363cu, 0x100c3638u,
                         0x100c3714u);
}

void initActorStatic_02497908() {
    initActorStaticBlock(0x104caa88u, 0x100c3834u, 0x100c3838u, 0x100c3774u, 0x100c37b8u,
                         0x100c37dcu);
}

void initActorStatic_026f2f38() {
    initActorStaticBlock(0x104df858u, 0x10119324u, 0x10119328u, 0x1011932cu, 0x10119330u,
                         0x10119334u);
}

void initActorStatic_029b865c() {
    initActorStaticBlock(0x104f6ed8u, 0x1017b608u, 0x1017b60cu, 0x1017b610u, 0x1017b614u,
                         0x1017b5f4u);
}

void initActorStatic_029e4dd8() {
    initActorStaticBlock(0x104fb7f4u, 0x101845f8u, 0x101845fcu, 0x101845f4u, 0x10184600u,
                         0x10184604u);
}

void initActorStatic_0200176c() {
    initActorStaticBlock(0x10498f4cu, 0x10000668u, 0x1000066cu, 0x10000658u, 0x10000670u,
                         0x10000674u);
}

void initActorStatic_02004654() {
    initActorStaticBlock(0x104990f0u, 0x100018a0u, 0x100018a4u, 0x100018a8u, 0x100018acu,
                         0x100018b0u);
}

void initActorStatic_020071c0() {
    initActorStaticBlock(0x10499240u, 0x10001c00u, 0x10001c04u, 0x10001adcu, 0x10001ae0u,
                         0x10001c08u);
}

void initActorStatic_02023d0c() {
    initActorStaticBlock(0x1049999cu, 0x10004c7cu, 0x10004c80u, 0x10004c84u, 0x10004c78u,
                         0x10004c88u);
}

void initActorStatic_020364a4() {
    initActorStaticBlock(0x10499ed4u, 0x10006ba4u, 0x10006ba8u, 0x10006b9cu, 0x10006bacu,
                         0x10006bb0u);
}

void initActorStatic_02038fd0() {
    initActorStaticBlock(0x1049a024u, 0x10007314u, 0x10007318u, 0x100072acu, 0x100072a4u,
                         0x1000731cu);
}

void initActorStatic_02065c44() {
    initActorStaticBlock(0x1049a9f8u, 0x1000a4b8u, 0x1000a4bcu, 0x1000a4b4u, 0x1000a4c0u,
                         0x1000a4c4u);
}

void initActorStatic_0207093c() {
    initActorStaticBlock(0x1049b15cu, 0x1000beb8u, 0x1000bea8u, 0x1000beb0u, 0x1000beb4u,
                         0x1000beacu);
}

void initActorStatic_020826b8() {
    initActorStaticBlock(0x1049c09cu, 0x1000f524u, 0x1000f514u, 0x1000f51cu, 0x1000f520u,
                         0x1000f518u);
}

void initActorStatic_020889f8() {
    initActorStaticBlock(0x1049c550u, 0x100108d4u, 0x100108d8u, 0x100108dcu, 0x100108e0u,
                         0x100108e4u);
}

} // namespace uking

BOTW_EXPORT(0x024945f0, &uking::initActorStatic_024945f0);
BOTW_EXPORT(0x02495f88, &uking::initActorStatic_02495f88);
BOTW_EXPORT(0x02497908, &uking::initActorStatic_02497908);
BOTW_EXPORT(0x026f2f38, &uking::initActorStatic_026f2f38);
BOTW_EXPORT(0x029b865c, &uking::initActorStatic_029b865c);
BOTW_EXPORT(0x029e4dd8, &uking::initActorStatic_029e4dd8);
BOTW_EXPORT(0x0200176c, &uking::initActorStatic_0200176c);
BOTW_EXPORT(0x02004654, &uking::initActorStatic_02004654);
BOTW_EXPORT(0x020071c0, &uking::initActorStatic_020071c0);
BOTW_EXPORT(0x02023d0c, &uking::initActorStatic_02023d0c);
BOTW_EXPORT(0x020364a4, &uking::initActorStatic_020364a4);
BOTW_EXPORT(0x02038fd0, &uking::initActorStatic_02038fd0);
BOTW_EXPORT(0x02065c44, &uking::initActorStatic_02065c44);
BOTW_EXPORT(0x0207093c, &uking::initActorStatic_0207093c);
BOTW_EXPORT(0x020826b8, &uking::initActorStatic_020826b8);
BOTW_EXPORT(0x020889f8, &uking::initActorStatic_020889f8);
