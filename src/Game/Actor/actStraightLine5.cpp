#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstring>
#include <utility>

namespace {

constexpr u32 kSafeStringVtable = 0x10263910u;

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

[[maybe_unused]] inline u32 readU32(const u8* ptr) {
    be<u32> tmp{};
    std::memcpy(&tmp, ptr, sizeof(tmp));
    return static_cast<u32>(tmp);
}

[[maybe_unused]] inline void writeU32(u8* ptr, u32 val) {
    const be<u32> encoded(val);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

template <typename... Args> [[maybe_unused]] inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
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

void initActorBones_0209da98(u8* actor) {
    struct BoneBinding {
        u32 offset;
        u32 nameAddr;
    };
    static constexpr std::array<BoneBinding, 15> kBindings = {{
        {0xd08u, 0x100136d8u},
        {0xd28u, 0x100136e0u},
        {0xd48u, 0x10013728u},
        {0xd68u, 0x10013734u},
        {0xd88u, 0x10013740u},
        {0xda8u, 0x10013750u},
        {0xdc8u, 0x100136e8u},
        {0xde8u, 0x100136f0u},
        {0xe08u, 0x100136f8u},
        {0xe28u, 0x10013700u},
        {0xe48u, 0x10013760u},
        {0xe68u, 0x1001370cu},
        {0xe88u, 0x1001376cu},
        {0xea8u, 0x10013718u},
        {0xec8u, 0x10013778u},
    }};

    botw::GuestLocal<std::array<u8, 8>> boneNameBuf;
    for (const auto& binding : kBindings) {
        writeU32(boneNameBuf.ptr()->data(), binding.nameAddr);
        writeU32(boneNameBuf.ptr()->data() + 4u, kSafeStringVtable);
        callVoid(0x0398863cu, actor + binding.offset, readU32(actor + 0x330u), boneNameBuf.ptr());
    }

    const u32 defaultVal = readGuestU32(0x10012ad8u);
    writeU32(actor + 0xef0u, defaultVal);
    writeU32(actor + 0xeecu, defaultVal);
}

void initActorStatic_020b0634() {
    initActorStaticBlock(0x1049cf78u, 0x1001447cu, 0x10014464u, 0x10014458u, 0x10014460u,
                         0x10014474u);
}

void initActorStatic_0212147c() {
    initActorStaticBlock(0x1049fedcu, 0x100271acu, 0x100271b0u, 0x100271a0u, 0x100271b4u,
                         0x100271b8u);
}

void initActorStatic_02144a68() {
    initActorStaticBlock(0x104a18f8u, 0x1002c408u, 0x1002c40cu, 0x1002c410u, 0x1002c414u,
                         0x1002c418u);
}

void initActorStatic_0214b850() {
    initActorStaticBlock(0x104a21acu, 0x1002db8cu, 0x1002db78u, 0x1002db90u, 0x1002db94u,
                         0x1002db98u);
}

void initActorStatic_0215ccac() {
    initActorStaticBlock(0x104a2fc8u, 0x100311c0u, 0x100311c4u, 0x10031150u, 0x1003114cu,
                         0x100311c8u);
}

void initActorStatic_02163860() {
    initActorStaticBlock(0x104a3600u, 0x10032d4cu, 0x10032d50u, 0x10032d54u, 0x10032d58u,
                         0x10032d5cu);
}

void initActorStatic_0216ffc4() {
    initActorStaticBlock(0x104a4c44u, 0x10034ee0u, 0x10034ee4u, 0x10034ed8u, 0x10034ee8u,
                         0x10034edcu);
}

void initActorStatic_02189574() {
    initActorStaticBlock(0x104a60c0u, 0x10039a84u, 0x10039a60u, 0x10039a88u, 0x10039a8cu,
                         0x10039a68u);
}

void initActorStatic_0218de84() {
    initActorStaticBlock(0x104a6654u, 0x1003a7ecu, 0x1003a7f0u, 0x1003a7f4u, 0x1003a7f8u,
                         0x1003a7fcu);
}

void initActorStatic_02195054() {
    initActorStaticBlock(0x104a6e54u, 0x1003b420u, 0x1003b424u, 0x1003b41cu, 0x1003b418u,
                         0x1003b428u);
}

void initActorStatic_021cdaf0() {
    initActorStaticBlock(0x104a9ad0u, 0x100458b8u, 0x100458bcu, 0x100458c0u, 0x100458c4u,
                         0x100458c8u);
}

void initActorStatic_021fd600() {
    initActorStaticBlock(0x104abc48u, 0x10050cbcu, 0x10050cc0u, 0x10050ca8u, 0x10050cc4u,
                         0x10050cb4u);
}

void initActorStatic_0220ec68() {
    initActorStaticBlock(0x104acaf0u, 0x10054d5cu, 0x10054d60u, 0x10054d58u, 0x10054d54u,
                         0x10054d64u);
}

void initActorStatic_022261f4() {
    initActorStaticBlock(0x104adf78u, 0x1005ae98u, 0x1005ae9cu, 0x1005aea0u, 0x1005aea4u,
                         0x1005aea8u);
}

void initActorStatic_02253478() {
    initActorStaticBlock(0x104b015cu, 0x10062494u, 0x10062498u, 0x1006249cu, 0x100624a0u,
                         0x100624a4u);
}

void initActorStatic_02261558() {
    initActorStaticBlock(0x104b0c74u, 0x100657bcu, 0x100657c0u, 0x100657b4u, 0x100657c4u,
                         0x100657b8u);
}

void initActorStatic_02263ca0() {
    initActorStaticBlock(0x104b0f28u, 0x10065dc8u, 0x10065dccu, 0x10065dc0u, 0x10065dd0u,
                         0x10065dd4u);
}

void initActorStatic_02264a28() {
    initActorStaticBlock(0x104b1078u, 0x10065efcu, 0x10065f00u, 0x10065f04u, 0x10065f08u,
                         0x10065f0cu);
}

void initActorStatic_02265a94() {
    initActorStaticBlock(0x104b11ecu, 0x10066220u, 0x10066224u, 0x10066218u, 0x10066228u,
                         0x1006622cu);
}

void initActorStatic_0227a078() {
    initActorStaticBlock(0x104b2390u, 0x1006a954u, 0x1006a958u, 0x1006a95cu, 0x1006a960u,
                         0x1006a964u);
}

void initActorStatic_022a4c88() {
    initActorStaticBlock(0x104b2ce4u, 0x10071314u, 0x10071318u, 0x10071310u, 0x1007130cu,
                         0x1007131cu);
}

void initActorStatic_022ad444() {
    initActorStaticBlock(0x104b36bcu, 0x1007297cu, 0x10072980u, 0x1007290cu, 0x10072914u,
                         0x10072984u);
}

void initActorStatic_022c9fb0() {
    initActorStaticBlock(0x104b40c8u, 0x1007640cu, 0x10076410u, 0x10076414u, 0x10076418u,
                         0x1007641cu);
}

} // namespace uking

BOTW_EXPORT(0x0209da98, &uking::initActorBones_0209da98);
BOTW_EXPORT(0x020b0634, &uking::initActorStatic_020b0634);
BOTW_EXPORT(0x0212147c, &uking::initActorStatic_0212147c);
BOTW_EXPORT(0x02144a68, &uking::initActorStatic_02144a68);
BOTW_EXPORT(0x0214b850, &uking::initActorStatic_0214b850);
BOTW_EXPORT(0x0215ccac, &uking::initActorStatic_0215ccac);
BOTW_EXPORT(0x02163860, &uking::initActorStatic_02163860);
BOTW_EXPORT(0x0216ffc4, &uking::initActorStatic_0216ffc4);
BOTW_EXPORT(0x02189574, &uking::initActorStatic_02189574);
BOTW_EXPORT(0x0218de84, &uking::initActorStatic_0218de84);
BOTW_EXPORT(0x02195054, &uking::initActorStatic_02195054);
BOTW_EXPORT(0x021cdaf0, &uking::initActorStatic_021cdaf0);
BOTW_EXPORT(0x021fd600, &uking::initActorStatic_021fd600);
BOTW_EXPORT(0x0220ec68, &uking::initActorStatic_0220ec68);
BOTW_EXPORT(0x022261f4, &uking::initActorStatic_022261f4);
BOTW_EXPORT(0x02253478, &uking::initActorStatic_02253478);
BOTW_EXPORT(0x02261558, &uking::initActorStatic_02261558);
BOTW_EXPORT(0x02263ca0, &uking::initActorStatic_02263ca0);
BOTW_EXPORT(0x02264a28, &uking::initActorStatic_02264a28);
BOTW_EXPORT(0x02265a94, &uking::initActorStatic_02265a94);
BOTW_EXPORT(0x0227a078, &uking::initActorStatic_0227a078);
BOTW_EXPORT(0x022a4c88, &uking::initActorStatic_022a4c88);
BOTW_EXPORT(0x022ad444, &uking::initActorStatic_022ad444);
BOTW_EXPORT(0x022c9fb0, &uking::initActorStatic_022c9fb0);
