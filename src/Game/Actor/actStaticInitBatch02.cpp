#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstddef>

namespace uking {

namespace detail_actStaticInitBatch02 {

struct StaticBlockConfig {
    u32 baseAddr;
    u32 c1Addr;
    u32 cHalfAddr;
    u32 c0Addr;
    u32 cAAddr;
    u32 cBAddr;
};

struct EnumStrings {
    u32 textAddr;
    u32 nameAddr;
};

struct SharedEnumConfig {
    u32 ctorAddr;
    std::array<EnumStrings, 6> enums;
};

#if BOTW_GUEST_LAYOUT

constexpr u32 kConstructArrayAddr = 0x0420cbd8u;
constexpr u32 kEnumParseTextAddr = 0x03c6d9acu;
constexpr u32 kAtExitAddr = 0x0420ce6cu;

struct EnumSpan {
    botw::be<u32> begin;
    botw::be<u32> end;
};

struct EnumTextView {
    botw::be<u32> data;
    botw::be<u32> length;
};

inline u32 readGuestU32(u32 addr) { return *botw::guest_to_host<botw::be<u32>>(addr); }

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline void writeGuestU32(u32 addr, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(addr) = value;
}

inline void writeGuestU8(u32 addr, u8 value) { *botw::guest_to_host<u8>(addr) = value; }

inline u32 guestStrLen(u32 strAddr) {
    u32 len = 0u;
    while (readGuestU8(strAddr + len) != 0u) {
        ++len;
    }
    return len;
}

inline void copyGuestU32(u32 dstAddr, u32 srcAddr) {
    writeGuestU32(dstAddr, readGuestU32(srcAddr));
}

inline void registerAtExit(u32 entryAddr) { botw::abi::call<void>(kAtExitAddr, entryAddr); }

inline void initCommonStaticBlock(const StaticBlockConfig& cfg) {
    const u32 c1Bits = readGuestU32(cfg.c1Addr);
    const u32 cHalfBits = readGuestU32(cfg.cHalfAddr);
    const u32 c0Bits = readGuestU32(cfg.c0Addr);
    const u32 cABits = readGuestU32(cfg.cAAddr);
    const u32 cBBits = readGuestU32(cfg.cBAddr);

    writeGuestU32(cfg.baseAddr + 0x000u, 0u);
    writeGuestU32(cfg.baseAddr + 0x004u, cABits);
    writeGuestU32(cfg.baseAddr + 0x008u, cBBits);
    writeGuestU32(cfg.baseAddr + 0x00cu, 0x008004efu);
    writeGuestU8(cfg.baseAddr + 0x010u, 0u);
    writeGuestU8(cfg.baseAddr + 0x011u, 0xfeu);

    const std::array<u32, 3> palette = {c1Bits, cHalfBits, c0Bits};
    static constexpr std::array<u8, 76> kColorSlots = {
        0, 0, 0, 2, 0, 0, 0, 1, 1, 1, 1, 2, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 1, 2, 0,
        0, 2, 2, 0, 0, 1, 0, 2, 0, 2, 0, 2, 0, 1, 0, 0, 2, 2, 0, 0, 2, 1, 2, 2, 0, 2,
        2, 2, 0, 1, 2, 0, 2, 2, 2, 0, 2, 1, 0, 2, 2, 2, 0, 2, 2, 1, 0, 0, 0, 0,
    };

    for (std::size_t i = 0; i < kColorSlots.size(); ++i) {
        writeGuestU32(cfg.baseAddr + 0x014u + static_cast<u32>(i) * 4u, palette[kColorSlots[i]]);
    }

    writeGuestU32(cfg.baseAddr + 0x144u, cBBits);
    writeGuestU32(cfg.baseAddr + 0x148u, cBBits);
    writeGuestU32(cfg.baseAddr + 0x14cu, cBBits);
}

inline void initSingleEnum(u32 guardAddr, u32 objAddr, u32 arrGuardAddr, u32 arrAddr, u32 count,
                           u32 ctorAddr, const EnumStrings& strings, u32 valGuardAddr,
                           u32 valArrAddr) {
    if (readGuestU32(guardAddr) != 0u) {
        return;
    }

    writeGuestU32(guardAddr, 1u);
    const u32 objWords = (valArrAddr != 0u) ? 6u : 4u;
    for (u32 i = 0u; i < objWords; ++i) {
        writeGuestU32(objAddr + i * 4u, 0u);
    }

    if (valGuardAddr != 0u && readGuestU32(valGuardAddr) == 0u) {
        writeGuestU32(valGuardAddr, 1u);
        static constexpr std::array<u32, 7> kEnumValues = {0u, 1u, 2u, 3u, 0u, 1u, 2u};
        for (std::size_t i = 0; i < kEnumValues.size(); ++i) {
            writeGuestU32(valArrAddr + static_cast<u32>(i) * 4u, kEnumValues[i]);
        }
    }

    if (readGuestU32(arrGuardAddr) == 0u) {
        writeGuestU32(arrGuardAddr, 1u);
        botw::abi::call<void>(kConstructArrayAddr, arrAddr, count, 8u, ctorAddr);
    }

    const u32 arrEndAddr = arrAddr + count * 8u;
    const u32 textLen = guestStrLen(strings.textAddr);

    botw::GuestLocal<EnumSpan> span;
    span->begin = arrAddr;
    span->end = arrEndAddr;

    botw::GuestLocal<EnumTextView> view;
    view->data = strings.textAddr;
    view->length = textLen;

    botw::abi::call<void>(kEnumParseTextAddr, span.ptr(), view.ptr());

    const u32 nameLen = guestStrLen(strings.nameAddr);
    writeGuestU32(objAddr + 0x00u, strings.nameAddr);
    writeGuestU32(objAddr + 0x04u, nameLen);
    writeGuestU32(objAddr + 0x08u, arrAddr);
    writeGuestU32(objAddr + 0x0cu, arrEndAddr);
    if (valArrAddr != 0u) {
        writeGuestU32(objAddr + 0x10u, valArrAddr);
        writeGuestU32(objAddr + 0x14u, valArrAddr + 28u);
    }
}

inline void initSharedEnums(const SharedEnumConfig& cfg) {
    struct SharedEnumSlot {
        u32 guardAddr;
        u32 objAddr;
        u32 arrGuardAddr;
        u32 arrAddr;
        u32 count;
        u32 valGuardAddr;
        u32 valArrAddr;
    };

    static constexpr std::array<SharedEnumSlot, 6> kSlots = {{
        {0x104868fcu, 0x10499cf4u, 0x10486900u, 0x10486904u, 5u, 0u, 0u},
        {0x1048692cu, 0x10499d04u, 0x10486930u, 0x10486934u, 13u, 0u, 0u},
        {0x1048699cu, 0x10499d14u, 0x104869a0u, 0x104869a4u, 5u, 0u, 0u},
        {0x104869ccu, 0x10499d24u, 0x104869f0u, 0x104869f4u, 7u, 0x104869d0u, 0x104869d4u},
        {0x10486a2cu, 0x10499cd4u, 0x10486a30u, 0x10486a34u, 5u, 0u, 0u},
        {0x10486a5cu, 0x10499ce4u, 0x10486a60u, 0x10486a64u, 5u, 0u, 0u},
    }};

    for (std::size_t i = 0; i < kSlots.size(); ++i) {
        const SharedEnumSlot& slot = kSlots[i];
        initSingleEnum(slot.guardAddr, slot.objAddr, slot.arrGuardAddr, slot.arrAddr, slot.count,
                       cfg.ctorAddr, cfg.enums[i], slot.valGuardAddr, slot.valArrAddr);
    }
}

#else

inline void writeGuestU32(u32 addr, u32 value) {
    (void)addr;
    (void)value;
}

inline void copyGuestU32(u32 dstAddr, u32 srcAddr) {
    (void)dstAddr;
    (void)srcAddr;
}

inline void registerAtExit(u32 entryAddr) { (void)entryAddr; }

inline void initCommonStaticBlock(const StaticBlockConfig& cfg) { (void)cfg; }

inline void initSharedEnums(const SharedEnumConfig& cfg) { (void)cfg; }

#endif

} // namespace detail_actStaticInitBatch02

void initActorStatic_02331840() {
    using namespace detail_actStaticInitBatch02;

    static constexpr StaticBlockConfig kBlockCfg = {
        0x104b9630u, 0x10087250u, 0x10087268u, 0x10087270u, 0x10087314u, 0x10087318u,
    };
    static constexpr SharedEnumConfig kEnumCfg = {
        0x02332350u,
        {{
            {0x10087114u, 0x10087140u},
            {0x100871bcu, 0x1008714cu},
            {0x1008707cu, 0x100870a4u},
            {0x10087158u, 0x10087064u},
            {0x100870b4u, 0x100870dcu},
            {0x100870e8u, 0x10087070u},
        }},
    };

    initCommonStaticBlock(kBlockCfg);
    initSharedEnums(kEnumCfg);
}

void initActorStatic_02336820() {
    using namespace detail_actStaticInitBatch02;

    static constexpr StaticBlockConfig kBlockCfg = {
        0x104b97a8u, 0x10087bbcu, 0x10087bc8u, 0x10087c68u, 0x10087c60u, 0x10087c64u,
    };
    static constexpr SharedEnumConfig kEnumCfg = {
        0x0233799cu,
        {{
            {0x10087a80u, 0x10087aacu},
            {0x10087b28u, 0x10087ab8u},
            {0x100879dcu, 0x10087a04u},
            {0x10087ac4u, 0x100879c4u},
            {0x10087a14u, 0x10087a3cu},
            {0x10087a48u, 0x100879d0u},
        }},
    };

    initCommonStaticBlock(kBlockCfg);
    initSharedEnums(kEnumCfg);
}

void initActorStatic_024785f8() {
    using namespace detail_actStaticInitBatch02;

    static constexpr StaticBlockConfig kBlockCfg = {
        0x104c96acu, 0x100bf6c0u, 0x100bf768u, 0x100bf828u, 0x100bf820u, 0x100bf824u,
    };
    static constexpr SharedEnumConfig kEnumCfg = {
        0x0247919cu,
        {{
            {0x100bf584u, 0x100bf5b0u},
            {0x100bf62cu, 0x100bf5bcu},
            {0x100bf4ecu, 0x100bf514u},
            {0x100bf5c8u, 0x100bf4d4u},
            {0x100bf524u, 0x100bf54cu},
            {0x100bf558u, 0x100bf4e0u},
        }},
    };

    initCommonStaticBlock(kBlockCfg);
    copyGuestU32(0x104c97fcu, 0x100bf82cu);
    initSharedEnums(kEnumCfg);
}

void initActorStatic_0248aa64() {
    using namespace detail_actStaticInitBatch02;

    static constexpr StaticBlockConfig kBlockCfg = {
        0x104c9d28u, 0x100c2088u, 0x100c2090u, 0x100c208cu, 0x100c21a8u, 0x100c21acu,
    };
    static constexpr SharedEnumConfig kEnumCfg = {
        0x0248bc40u,
        {{
            {0x100c1f4cu, 0x100c1f78u},
            {0x100c1ff4u, 0x100c1f84u},
            {0x100c1eb4u, 0x100c1edcu},
            {0x100c1f90u, 0x100c1e54u},
            {0x100c1eecu, 0x100c1f14u},
            {0x100c1f20u, 0x100c1ea8u},
        }},
    };

    writeGuestU32(0x104c9d18u, 0u);
    writeGuestU32(0x104c9d1cu, 0u);
    writeGuestU32(0x104c9d20u, 0u);
    writeGuestU32(0x104c9d24u, 0u);
    initCommonStaticBlock(kBlockCfg);
    writeGuestU32(0x104c9e78u, 0xffffffffu);
    writeGuestU32(0x104c9e7cu, 0xffffffffu);
    writeGuestU32(0x104c9e80u, 0u);
    writeGuestU32(0x104c9e84u, 0u);
    registerAtExit(0x10463174u);
    initSharedEnums(kEnumCfg);
}

} // namespace uking

BOTW_EXPORT(0x02331840, &uking::initActorStatic_02331840);
BOTW_EXPORT(0x02336820, &uking::initActorStatic_02336820);
BOTW_EXPORT(0x024785f8, &uking::initActorStatic_024785f8);
BOTW_EXPORT(0x0248aa64, &uking::initActorStatic_0248aa64);
