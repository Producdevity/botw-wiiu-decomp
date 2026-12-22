#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstddef>

namespace {

constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kDefaultFlags = 0x008004efu;
constexpr u8 kDefaultTag = 0xfeu;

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
inline void fillGuestOffsetU32(u32 baseAddr, const std::array<u32, N>& offsets, u32 val) {
    for (u32 offset : offsets) {
        writeGuestU32(baseAddr + offset, val);
    }
}

inline void fillActorStaticBlock(u32 blockBase, u32 primaryVal, u32 secondaryVal, u32 tertiaryVal,
                                 u32 tailVal) {
    static constexpr std::array<u32, 28> kPrimaryOffsets = {
        0x000u, 0x004u, 0x008u, 0x010u, 0x014u, 0x018u, 0x064u, 0x068u, 0x074u, 0x078u,
        0x080u, 0x088u, 0x090u, 0x098u, 0x0a0u, 0x0a4u, 0x0b0u, 0x0b4u, 0x0c8u, 0x0d8u,
        0x0e4u, 0x0f4u, 0x100u, 0x110u, 0x120u, 0x124u, 0x128u, 0x12cu,
    };
    static constexpr std::array<u32, 33> kSecondaryOffsets = {
        0x00cu, 0x02cu, 0x040u, 0x044u, 0x048u, 0x04cu, 0x050u, 0x054u, 0x058u, 0x060u, 0x06cu,
        0x070u, 0x084u, 0x08cu, 0x094u, 0x0a8u, 0x0acu, 0x0b8u, 0x0c0u, 0x0c4u, 0x0ccu, 0x0d0u,
        0x0d4u, 0x0e0u, 0x0e8u, 0x0ecu, 0x0f0u, 0x0f8u, 0x104u, 0x108u, 0x10cu, 0x114u, 0x118u,
    };
    static constexpr std::array<u32, 15> kTertiaryOffsets = {
        0x01cu, 0x020u, 0x024u, 0x028u, 0x030u, 0x034u, 0x038u, 0x03cu,
        0x05cu, 0x07cu, 0x09cu, 0x0bcu, 0x0dcu, 0x0fcu, 0x11cu,
    };
    static constexpr std::array<u32, 3> kTailOffsets = {
        0x130u,
        0x134u,
        0x138u,
    };

    fillGuestOffsetU32(blockBase, kPrimaryOffsets, primaryVal);
    fillGuestOffsetU32(blockBase, kSecondaryOffsets, secondaryVal);
    fillGuestOffsetU32(blockBase, kTertiaryOffsets, tertiaryVal);
    fillGuestOffsetU32(blockBase, kTailOffsets, tailVal);
}

inline void initActorStaticBlockWithLeadingZeros(u32 blockBase, u32 primaryAddr, u32 secondaryAddr,
                                                 u32 tertiaryAddr, u32 tailAddr, u32 headerAddr) {
    const u32 primaryVal = readGuestU32(primaryAddr);
    const u32 secondaryVal = readGuestU32(secondaryAddr);
    const u32 tertiaryVal = readGuestU32(tertiaryAddr);
    const u32 tailVal = readGuestU32(tailAddr);
    const u32 headerVal = readGuestU32(headerAddr);

    writeGuestU32(blockBase - 0x24u, 0u);
    writeGuestU32(blockBase - 0x20u, 0u);
    writeGuestU32(blockBase - 0x1cu, 0u);
    writeGuestU32(blockBase - 0x18u, 0u);
    writeGuestU32(blockBase - 0x14u, 0u);
    writeGuestU32(blockBase - 0x10u, headerVal);
    writeGuestU32(blockBase - 0x0cu, tailVal);
    writeGuestU32(blockBase - 0x08u, kDefaultFlags);
    writeGuestU8(blockBase - 0x04u, 0u);
    writeGuestU8(blockBase - 0x03u, kDefaultTag);

    fillActorStaticBlock(blockBase, primaryVal, secondaryVal, tertiaryVal, tailVal);
}

inline void initActorStaticBlockWithTrailingZeros(u32 blockBase, u32 primaryAddr, u32 secondaryAddr,
                                                  u32 tertiaryAddr, u32 tailAddr, u32 headerAddr) {
    const u32 primaryVal = readGuestU32(primaryAddr);
    const u32 secondaryVal = readGuestU32(secondaryAddr);
    const u32 tertiaryVal = readGuestU32(tertiaryAddr);
    const u32 tailVal = readGuestU32(tailAddr);
    const u32 headerVal = readGuestU32(headerAddr);

    writeGuestU32(blockBase - 0x24u, 0u);
    writeGuestU32(blockBase - 0x20u, headerVal);
    writeGuestU32(blockBase - 0x1cu, tailVal);
    writeGuestU32(blockBase - 0x18u, kDefaultFlags);
    writeGuestU32(blockBase - 0x14u, 0u);
    writeGuestU32(blockBase - 0x10u, 0u);
    writeGuestU32(blockBase - 0x0cu, 0u);
    writeGuestU32(blockBase - 0x08u, 0u);
    writeGuestU8(blockBase - 0x04u, 0u);
    writeGuestU8(blockBase - 0x03u, kDefaultTag);

    fillActorStaticBlock(blockBase, primaryVal, secondaryVal, tertiaryVal, tailVal);
}

inline void initActorStaticBlockUntagged(u32 blockBase, u32 primaryAddr, u32 secondaryAddr,
                                         u32 tertiaryAddr, u32 tailAddr, u32 headerAddr) {
    const u32 primaryVal = readGuestU32(primaryAddr);
    const u32 secondaryVal = readGuestU32(secondaryAddr);
    const u32 tertiaryVal = readGuestU32(tertiaryAddr);
    const u32 tailVal = readGuestU32(tailAddr);
    const u32 headerVal = readGuestU32(headerAddr);

    writeGuestU32(blockBase - 0x20u, 0u);
    writeGuestU32(blockBase - 0x1cu, 0u);
    writeGuestU32(blockBase - 0x18u, 0u);
    writeGuestU32(blockBase - 0x14u, 0u);
    writeGuestU32(blockBase - 0x10u, 0u);
    writeGuestU32(blockBase - 0x0cu, headerVal);
    writeGuestU32(blockBase - 0x08u, tailVal);
    writeGuestU32(blockBase - 0x04u, kDefaultFlags);

    fillActorStaticBlock(blockBase, primaryVal, secondaryVal, tertiaryVal, tailVal);
}

inline void initActorStaticBlockCompact(u32 blockBase, u32 primaryAddr, u32 secondaryAddr,
                                        u32 tertiaryAddr, u32 tailAddr, u32 headerAddr) {
    const u32 primaryVal = readGuestU32(primaryAddr);
    const u32 secondaryVal = readGuestU32(secondaryAddr);
    const u32 tertiaryVal = readGuestU32(tertiaryAddr);
    const u32 tailVal = readGuestU32(tailAddr);
    const u32 headerVal = readGuestU32(headerAddr);

    writeGuestU32(blockBase - 0x14u, 0u);
    writeGuestU32(blockBase - 0x10u, headerVal);
    writeGuestU32(blockBase - 0x0cu, tailVal);
    writeGuestU32(blockBase - 0x08u, kDefaultFlags);
    writeGuestU8(blockBase - 0x04u, 0u);
    writeGuestU8(blockBase - 0x03u, kDefaultTag);

    fillActorStaticBlock(blockBase, primaryVal, secondaryVal, tertiaryVal, tailVal);
}

} // namespace

namespace uking {

void initActorStatic_02070b64() {
    initActorStaticBlockWithLeadingZeros(0x1049b2d0u, 0x1000beecu, 0x1000bef0u, 0x1000bef8u,
                                         0x1000bef4u, 0x1000befcu);
}

void initActorStatic_020828e0() {
    initActorStaticBlockWithLeadingZeros(0x1049c210u, 0x1000f530u, 0x1000f52cu, 0x1000f528u,
                                         0x1000f564u, 0x1000f568u);
}

void initActorStatic_0267b6d8() {
    initActorStaticBlockWithLeadingZeros(0x104dbbbcu, 0x10107638u, 0x1010764cu, 0x10107644u,
                                         0x10107658u, 0x10107654u);
}

void initActorStatic_0267ba40() {
    initActorStaticBlockWithTrailingZeros(0x104dbd68u, 0x10107788u, 0x10107798u, 0x10107790u,
                                          0x101077b8u, 0x101077b4u);
}

void initActorStatic_0267bd48() {
    initActorStaticBlockWithTrailingZeros(0x104dbef8u, 0x10107930u, 0x10107954u, 0x10107944u,
                                          0x101079a8u, 0x101079a4u);
}

void initActorStatic_029d1cd0() {
    initActorStaticBlockWithLeadingZeros(0x104f961cu, 0x1017fe08u, 0x1017fdf0u, 0x1017fe0cu,
                                         0x1017fe04u, 0x1017fe00u);
}

void initActorStatic_029e35d4() {
    initActorStaticBlockWithLeadingZeros(0x104fb504u, 0x10184158u, 0x1018415cu, 0x10184160u,
                                         0x10184154u, 0x10184150u);
}

void initActorStatic_02a07324() {
    initActorStaticBlockUntagged(0x10501bf4u, 0x10186950u, 0x10186954u, 0x10186958u, 0x1018694cu,
                                 0x10186948u);
}

void initActorStatic_02a18ab4() {
    initActorStaticBlockWithTrailingZeros(0x1050242cu, 0x101876fcu, 0x1018770cu, 0x10187710u,
                                          0x10187708u, 0x10187704u);
}

void initActorStatic_02a25c8c() {
    initActorStaticBlockWithTrailingZeros(0x10502894u, 0x10187ad4u, 0x10187ad0u, 0x10187ac8u,
                                          0x10187b90u, 0x10187b8cu);
}

void initActorStatic_02a388ac() {
    initActorStaticBlockCompact(0x1050311cu, 0x10188c74u, 0x10188c90u, 0x10188c94u, 0x10188c8cu,
                                0x10188c88u);
    writeGuestU32(0x10503100u, 0x10188c98u);
    writeGuestU32(0x10503104u, kSafeStringVtable);
}

void initActorStatic_029d13ac() {
    initActorStaticBlockCompact(0x104f94bcu, 0x1017fd14u, 0x1017fd18u, 0x1017fd1cu, 0x1017fd10u,
                                0x1017fd0cu);
}

void initActorStatic_0288ce20() {
    initActorStaticBlockUntagged(0x104ebebcu, 0x1014eb20u, 0x1014eb34u, 0x1014eb28u, 0x1014eb38u,
                                 0x1014eb48u);
}

void initActorStatic_0226cb08() {
    initActorStaticBlockCompact(0x104b1540u, 0x10067bfcu, 0x10067c00u, 0x10067c04u, 0x10067bf8u,
                                0x10067bf4u);
}

void initActorStatic_0267ae0c() {
    initActorStaticBlockCompact(0x104db8e0u, 0x10107244u, 0x10107248u, 0x1010724cu, 0x10107240u,
                                0x1010723cu);
}

void initActorStatic_029c6700() {
    initActorStaticBlockCompact(0x104f80f0u, 0x1017db7cu, 0x1017db80u, 0x1017db84u, 0x1017db78u,
                                0x1017db74u);
}

} // namespace uking

BOTW_EXPORT(0x02070b64, &uking::initActorStatic_02070b64);
BOTW_EXPORT(0x020828e0, &uking::initActorStatic_020828e0);
BOTW_EXPORT(0x0267b6d8, &uking::initActorStatic_0267b6d8);
BOTW_EXPORT(0x0267ba40, &uking::initActorStatic_0267ba40);
BOTW_EXPORT(0x0267bd48, &uking::initActorStatic_0267bd48);
BOTW_EXPORT(0x029d1cd0, &uking::initActorStatic_029d1cd0);
BOTW_EXPORT(0x029e35d4, &uking::initActorStatic_029e35d4);
BOTW_EXPORT(0x02a07324, &uking::initActorStatic_02a07324);
BOTW_EXPORT(0x02a18ab4, &uking::initActorStatic_02a18ab4);
BOTW_EXPORT(0x02a25c8c, &uking::initActorStatic_02a25c8c);
BOTW_EXPORT(0x02a388ac, &uking::initActorStatic_02a388ac);
BOTW_EXPORT(0x029d13ac, &uking::initActorStatic_029d13ac);
BOTW_EXPORT(0x0288ce20, &uking::initActorStatic_0288ce20);
BOTW_EXPORT(0x0226cb08, &uking::initActorStatic_0226cb08);
BOTW_EXPORT(0x0267ae0c, &uking::initActorStatic_0267ae0c);
BOTW_EXPORT(0x029c6700, &uking::initActorStatic_029c6700);
