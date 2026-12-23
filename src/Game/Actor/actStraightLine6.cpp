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

void initActorStatic_022dfbbc() {
    initActorStaticBlock(0x104b5080u, 0x10078a1cu, 0x10078a20u, 0x100789bcu, 0x10078a24u,
                         0x100789c0u);
}

void initActorStatic_02362cd0() {
    initActorStaticBlock(0x104bbc50u, 0x1008fc54u, 0x1008fc58u, 0x1008fc5cu, 0x1008fc60u,
                         0x1008fc64u);
}

void initActorStatic_0236d150() {
    initActorStaticBlock(0x104bc328u, 0x100912e4u, 0x100912e8u, 0x100912ecu, 0x100912f0u,
                         0x100912f4u);
}

void initActorStatic_0236d378() {
    initActorStaticBlock(0x104bc478u, 0x10091340u, 0x10091344u, 0x10091328u, 0x10091330u,
                         0x10091348u);
}

void initActorStatic_0236d5a0() {
    initActorStaticBlock(0x104bc5c8u, 0x100913ecu, 0x100913f0u, 0x100913c0u, 0x100913d0u,
                         0x100913c8u);
}

void initActorStatic_023b6258() {
    initActorStaticBlock(0x104c0970u, 0x1009eb10u, 0x1009eb14u, 0x1009eb18u, 0x1009eb0cu,
                         0x1009eb1cu);
}

void initActorStatic_023d0ed4() {
    initActorStaticBlock(0x104c2428u, 0x100a3178u, 0x100a317cu, 0x100a3180u, 0x100a3184u,
                         0x100a3188u);
}

void initActorStatic_023f4eac() {
    initActorStaticBlock(0x104c41b8u, 0x100a8a64u, 0x100a8a68u, 0x100a8a6cu, 0x100a8a70u,
                         0x100a8a74u);
}

void initActorStatic_023f50d4() {
    initActorStaticBlock(0x104c4308u, 0x100a8aa8u, 0x100a8aacu, 0x100a8ab0u, 0x100a8ab4u,
                         0x100a8ab8u);
}

void initActorStatic_0240c740() {
    initActorStaticBlock(0x104c57ecu, 0x100ac510u, 0x100ac514u, 0x100ac50cu, 0x100ac518u,
                         0x100ac51cu);
}

void initActorStatic_024146f8() {
    initActorStaticBlock(0x104c5ba0u, 0x100ae0b0u, 0x100ae0b4u, 0x100ae0a4u, 0x100ae0a8u,
                         0x100ae0acu);
}

void initActorStatic_02424884() {
    initActorStaticBlock(0x104c62b8u, 0x100b13b0u, 0x100b13b4u, 0x100b13acu, 0x100b13b8u,
                         0x100b13bcu);
}

void initActorStatic_02441bb4() {
    initActorStaticBlock(0x104c7528u, 0x100b6048u, 0x100b604cu, 0x100b6030u, 0x100b6034u,
                         0x100b6050u);
}

void initActorStatic_0244463c() {
    initActorStaticBlock(0x104c76e8u, 0x100b6774u, 0x100b6778u, 0x100b6750u, 0x100b6744u,
                         0x100b677cu);
}

void initActorStatic_0244ea34() {
    initActorStaticBlock(0x104c7fecu, 0x100b8f9cu, 0x100b8fa0u, 0x100b8f98u, 0x100b8fa4u,
                         0x100b8fa8u);
}

void initActorStatic_02462908() {
    initActorStaticBlock(0x104c8cb8u, 0x100bc464u, 0x100bc468u, 0x100bc46cu, 0x100bc470u,
                         0x100bc474u);
}

void initActorStatic_0247f610() {
    initActorStaticBlock(0x104c98e8u, 0x100c1028u, 0x100c102cu, 0x100c1030u, 0x100c1034u,
                         0x100c1038u);
}

void initActorStatic_02491b38() {
    initActorStaticBlock(0x104ca008u, 0x100c3250u, 0x100c3254u, 0x100c3258u, 0x100c325cu,
                         0x100c3260u);
}

void initActorStatic_0249231c() {
    initActorStaticBlock(0x104ca158u, 0x100c3290u, 0x100c3294u, 0x100c3298u, 0x100c3268u,
                         0x100c3280u);
}

void initActorStatic_02492c64() {
    initActorStaticBlock(0x104ca2a8u, 0x100c3310u, 0x100c3314u, 0x100c32ecu, 0x100c32e0u,
                         0x100c32f4u);
}

void initActorStatic_0249347c() {
    initActorStaticBlock(0x104ca3f8u, 0x100c3388u, 0x100c338cu, 0x100c3364u, 0x100c3358u,
                         0x100c336cu);
}

void initActorStatic_02493dc4() {
    initActorStaticBlock(0x104ca548u, 0x100c350cu, 0x100c3510u, 0x100c33f0u, 0x100c3408u,
                         0x100c3418u);
}

void initActorStatic_02494360() {
    initActorStaticBlock(0x104ca698u, 0x100c3560u, 0x100c3554u, 0x100c3564u, 0x100c355cu,
                         0x100c3568u);
}

void initActorStatic_024b713c() {
    initActorStaticBlock(0x104cadf0u, 0x100c5d20u, 0x100c5d24u, 0x100c5d28u, 0x100c5d2cu,
                         0x100c5d30u);
}

} // namespace uking

BOTW_EXPORT(0x022dfbbc, &uking::initActorStatic_022dfbbc);
BOTW_EXPORT(0x02362cd0, &uking::initActorStatic_02362cd0);
BOTW_EXPORT(0x0236d150, &uking::initActorStatic_0236d150);
BOTW_EXPORT(0x0236d378, &uking::initActorStatic_0236d378);
BOTW_EXPORT(0x0236d5a0, &uking::initActorStatic_0236d5a0);
BOTW_EXPORT(0x023b6258, &uking::initActorStatic_023b6258);
BOTW_EXPORT(0x023d0ed4, &uking::initActorStatic_023d0ed4);
BOTW_EXPORT(0x023f4eac, &uking::initActorStatic_023f4eac);
BOTW_EXPORT(0x023f50d4, &uking::initActorStatic_023f50d4);
BOTW_EXPORT(0x0240c740, &uking::initActorStatic_0240c740);
BOTW_EXPORT(0x024146f8, &uking::initActorStatic_024146f8);
BOTW_EXPORT(0x02424884, &uking::initActorStatic_02424884);
BOTW_EXPORT(0x02441bb4, &uking::initActorStatic_02441bb4);
BOTW_EXPORT(0x0244463c, &uking::initActorStatic_0244463c);
BOTW_EXPORT(0x0244ea34, &uking::initActorStatic_0244ea34);
BOTW_EXPORT(0x02462908, &uking::initActorStatic_02462908);
BOTW_EXPORT(0x0247f610, &uking::initActorStatic_0247f610);
BOTW_EXPORT(0x02491b38, &uking::initActorStatic_02491b38);
BOTW_EXPORT(0x0249231c, &uking::initActorStatic_0249231c);
BOTW_EXPORT(0x02492c64, &uking::initActorStatic_02492c64);
BOTW_EXPORT(0x0249347c, &uking::initActorStatic_0249347c);
BOTW_EXPORT(0x02493dc4, &uking::initActorStatic_02493dc4);
BOTW_EXPORT(0x02494360, &uking::initActorStatic_02494360);
BOTW_EXPORT(0x024b713c, &uking::initActorStatic_024b713c);
