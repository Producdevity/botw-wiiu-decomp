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
                                                  u32 srcGroup28, u32 srcGroup33, u32 srcGroup15,
                                                  bool hasHeaderBytes = true) {
    const u32 valAt04 = readGuestU32(srcAt04);
    const u32 valAt08 = readGuestU32(srcAt08);
    const u32 valGroup28 = readGuestU32(srcGroup28);
    const u32 valGroup33 = readGuestU32(srcGroup33);
    const u32 valGroup15 = readGuestU32(srcGroup15);

    writeGuestU32(baseAddr + 0x000u, 0u);
    writeGuestU32(baseAddr + 0x004u, valAt04);
    writeGuestU32(baseAddr + 0x008u, valAt08);
    writeGuestU32(baseAddr + 0x00cu, 0x008004efu);
    if (hasHeaderBytes) {
        writeGuestU8(baseAddr + 0x010u, 0u);
        writeGuestU8(baseAddr + 0x011u, 0xfeu);
    }

    const u32 bodyBase = hasHeaderBytes ? baseAddr : (baseAddr - 4u);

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

    fillGuestU32Offsets(bodyBase, kOffsets28, valGroup28);
    fillGuestU32Offsets(bodyBase, kOffsets33, valGroup33);
    fillGuestU32Offsets(bodyBase, kOffsets15, valGroup15);
    fillGuestU32Offsets(bodyBase, kOffsetsTail, valAt08);
}

} // namespace

namespace uking {

void initActorStatic_029ce1b8() {
    initActorStaticBlock(0x104f8c64u, 0x1017f2d4u, 0x1017f2d8u, 0x1017f2dcu, 0x1017f2e0u,
                         0x1017f2e4u);
}

void initActorStatic_029ce59c() {
    initActorStaticBlock(0x104f8db4u, 0x1017f3b8u, 0x1017f3bcu, 0x1017f3b4u, 0x1017f3c0u,
                         0x1017f3c4u);
}

void initActorStatic_029cea38() {
    initActorStaticBlock(0x104f8f04u, 0x1017f488u, 0x1017f48cu, 0x1017f490u, 0x1017f494u,
                         0x1017f498u);
}

void initActorStatic_029cefa8() {
    initActorStaticBlock(0x104f9054u, 0x1017f59cu, 0x1017f5a0u, 0x1017f590u, 0x1017f5a4u,
                         0x1017f594u);
}

void initActorStatic_029cf8b4() {
    initActorStaticBlock(0x104f91b4u, 0x1017f714u, 0x1017f718u, 0x1017f710u, 0x1017f71cu,
                         0x1017f720u);
}

void initActorStatic_029d05e0() {
    initActorStaticBlock(0x104f9344u, 0x1017fb10u, 0x1017fb14u, 0x1017fb18u, 0x1017fb1cu,
                         0x1017fb20u);
}

void initActorStatic_029d2284() {
    initActorStaticBlock(0x104f9758u, 0x1017ff14u, 0x1017ff18u, 0x1017ff1cu, 0x1017ff20u,
                         0x1017ff24u);
}

void initActorStatic_029d26dc() {
    initActorStaticBlock(0x104f98a8u, 0x10180004u, 0x10180008u, 0x1018000cu, 0x10180010u,
                         0x10180014u);
}

void initActorStatic_029d37d4() {
    initActorStaticBlock(0x104f9a18u, 0x10180578u, 0x1018057cu, 0x10180524u, 0x10180580u,
                         0x10180584u);
}

void initActorStatic_029d59d4() {
    initActorStaticBlock(0x104f9c90u, 0x10180f48u, 0x10180f4cu, 0x10180f50u, 0x10180f54u,
                         0x10180f58u);
}

void initActorStatic_029d753c() {
    initActorStaticBlock(0x104f9ea4u, 0x101817bcu, 0x101817c0u, 0x101817c4u, 0x101817c8u,
                         0x101817ccu);
}

void initActorStatic_029d82a8() {
    initActorStaticBlock(0x104fa024u, 0x10181c44u, 0x10181c48u, 0x10181c4cu, 0x10181c50u,
                         0x10181c54u);
}

void initActorStatic_029d87c8() {
    initActorStaticBlock(0x104fa174u, 0x10181cc0u, 0x10181cc4u, 0x10181cc8u, 0x10181cccu,
                         0x10181cd0u);
}

void initActorStatic_029d9da8() {
    initActorStaticBlock(0x104fa318u, 0x1018218cu, 0x10182190u, 0x10182194u, 0x10182198u,
                         0x1018219cu);
}

void initActorStatic_029dae24() {
    initActorStaticBlock(0x104fa51cu, 0x10182604u, 0x10182608u, 0x1018260cu, 0x10182610u,
                         0x10182614u);
}

void initActorStatic_029dda64() {
    initActorStaticBlock(0x104fa6d0u, 0x10182f90u, 0x10182f94u, 0x10182f98u, 0x10182f9cu,
                         0x10182fa0u);
}

void initActorStatic_029ddcac() {
    initActorStaticBlock(0x104fa820u, 0x10183064u, 0x10183068u, 0x1018306cu, 0x10183070u,
                         0x10183074u);
}

void initActorStatic_029df434() {
    initActorStaticBlock(0x104faa1cu, 0x101835e4u, 0x101835e8u, 0x101835ecu, 0x101835f0u,
                         0x101835f4u);
}

void initActorStatic_029df9d8() {
    initActorStaticBlock(0x104fab6cu, 0x101836f8u, 0x101836fcu, 0x101836d0u, 0x10183700u,
                         0x10183704u);
}

void initActorStatic_029dffa0() {
    initActorStaticBlock(0x104facbcu, 0x10183800u, 0x10183804u, 0x101837ecu, 0x101837f4u,
                         0x101837e8u);
}

void initActorStatic_029e0678() {
    initActorStaticBlock(0x104fae0cu, 0x10183908u, 0x1018390cu, 0x101838f0u, 0x10183910u,
                         0x101838f4u);
}

void initActorStatic_029e0c10() {
    initActorStaticBlock(0x104faf5cu, 0x10183a20u, 0x10183a24u, 0x10183a00u, 0x10183a28u,
                         0x10183a2cu);
}

void initActorStatic_029e0ff8() {
    initActorStaticBlock(0x104fb0acu, 0x10183accu, 0x10183ad0u, 0x10183ad4u, 0x10183ad8u,
                         0x10183adcu);
}

void initActorStatic_029e19f4() {
    initActorStaticBlock(0x104fb1fcu, 0x10183bf8u, 0x10183bfcu, 0x10183bb8u, 0x10183bbcu,
                         0x10183c00u);
}

void initActorStatic_029e25c8() {
    initActorStaticBlock(0x104fb36cu, 0x10183e4cu, 0x10183e50u, 0x10183e2cu, 0x10183e54u,
                         0x10183e58u);
}

void initActorStatic_029e3a08() {
    initActorStaticBlock(0x104fb640u, 0x10184234u, 0x10184238u, 0x1018423cu, 0x10184240u,
                         0x10184244u);
}

void initActorStatic_02a0e984() {
    initActorStaticBlock(0x10501e80u, 0x10186d20u, 0x10186cf0u, 0x10186ca4u, 0x10186ca0u,
                         0x10186cf8u);
}

void initActorStatic_02a21584() {
    initActorStaticBlock(0x105025d0u, 0x10187958u, 0x10187954u, 0x1018795cu, 0x10187960u,
                         0x10187964u);
}

void initActorStatic_02a21e44() {
    initActorStaticBlock(0x10502720u, 0x1018799cu, 0x10187998u, 0x101879a0u, 0x101879a4u,
                         0x101879a8u);
}

void initActorStatic_02a6f6a8() {
    initActorStaticBlock(0x105060b0u, 0x10193534u, 0x10193538u, 0x1019353cu, 0x10193540u,
                         0x10193544u);
}

void initActorStatic_0213163c() {
    initActorStaticBlock(0x104a0cfcu, 0x10028ed0u, 0x10028ed4u, 0x10028ed8u, 0x10028edcu,
                         0x10028ee0u, false);
}

void initActorStatic_02173708() {
    initActorStaticBlock(0x104a51dcu, 0x10035a90u, 0x10035a94u, 0x10035a98u, 0x10035a9cu,
                         0x10035aa0u, false);
}

} // namespace uking

BOTW_EXPORT(0x029ce1b8, &uking::initActorStatic_029ce1b8);
BOTW_EXPORT(0x029ce59c, &uking::initActorStatic_029ce59c);
BOTW_EXPORT(0x029cea38, &uking::initActorStatic_029cea38);
BOTW_EXPORT(0x029cefa8, &uking::initActorStatic_029cefa8);
BOTW_EXPORT(0x029cf8b4, &uking::initActorStatic_029cf8b4);
BOTW_EXPORT(0x029d05e0, &uking::initActorStatic_029d05e0);
BOTW_EXPORT(0x029d2284, &uking::initActorStatic_029d2284);
BOTW_EXPORT(0x029d26dc, &uking::initActorStatic_029d26dc);
BOTW_EXPORT(0x029d37d4, &uking::initActorStatic_029d37d4);
BOTW_EXPORT(0x029d59d4, &uking::initActorStatic_029d59d4);
BOTW_EXPORT(0x029d753c, &uking::initActorStatic_029d753c);
BOTW_EXPORT(0x029d82a8, &uking::initActorStatic_029d82a8);
BOTW_EXPORT(0x029d87c8, &uking::initActorStatic_029d87c8);
BOTW_EXPORT(0x029d9da8, &uking::initActorStatic_029d9da8);
BOTW_EXPORT(0x029dae24, &uking::initActorStatic_029dae24);
BOTW_EXPORT(0x029dda64, &uking::initActorStatic_029dda64);
BOTW_EXPORT(0x029ddcac, &uking::initActorStatic_029ddcac);
BOTW_EXPORT(0x029df434, &uking::initActorStatic_029df434);
BOTW_EXPORT(0x029df9d8, &uking::initActorStatic_029df9d8);
BOTW_EXPORT(0x029dffa0, &uking::initActorStatic_029dffa0);
BOTW_EXPORT(0x029e0678, &uking::initActorStatic_029e0678);
BOTW_EXPORT(0x029e0c10, &uking::initActorStatic_029e0c10);
BOTW_EXPORT(0x029e0ff8, &uking::initActorStatic_029e0ff8);
BOTW_EXPORT(0x029e19f4, &uking::initActorStatic_029e19f4);
BOTW_EXPORT(0x029e25c8, &uking::initActorStatic_029e25c8);
BOTW_EXPORT(0x029e3a08, &uking::initActorStatic_029e3a08);
BOTW_EXPORT(0x02a0e984, &uking::initActorStatic_02a0e984);
BOTW_EXPORT(0x02a21584, &uking::initActorStatic_02a21584);
BOTW_EXPORT(0x02a21e44, &uking::initActorStatic_02a21e44);
BOTW_EXPORT(0x02a6f6a8, &uking::initActorStatic_02a6f6a8);
BOTW_EXPORT(0x0213163c, &uking::initActorStatic_0213163c);
BOTW_EXPORT(0x02173708, &uking::initActorStatic_02173708);
