#include "basis/seadTypes.h"
#include "botw/abi.h"

#include <array>
#include <cstdint>
#include <cstring>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_02ee66b0_part2 {

constexpr u32 kFnHudBeforeAlloc = 0x02ead63cu;
constexpr u32 kFnHudAfterAlloc = 0x02ead67cu;
constexpr u32 kFnInitHudPartBase = 0x02ed6450u;
constexpr u32 kFnBindHudPartA = 0x02edc7d8u;
constexpr u32 kFnBindHudPartB = 0x02edc900u;
constexpr u32 kFnBindHudPartC = 0x02edc9d0u;
constexpr u32 kFnBindHudPartD = 0x02edcefcu;
constexpr u32 kFnBindHudPartE = 0x02edd134u;
constexpr u32 kFnFormatFixedSafeString64 = 0x02ee72c4u;
constexpr u32 kFnCreateLayoutAnimNode = 0x03009c58u;
constexpr u32 kFnFindLayoutPaneA = 0x03009e04u;
constexpr u32 kFnFindLayoutPaneB = 0x03009f84u;
constexpr u32 kFnOperatorNew = 0x0308e578u;
constexpr u32 kFnOperatorNewAligned = 0x0308e5a0u;
constexpr u32 kFnAllocPaneInstances = 0x03a3264cu;
constexpr u32 kFnDetachChildNode = 0x03c49ea8u;

constexpr u32 kHudPartBaseVtblAddr = 0x1021fed4u;
constexpr u32 kFloatZeroAddr = 0x1021f534u;
constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kHudMgrGlobalAddr = 0x104698f8u;

constexpr u32 kRootRttiFlagAddr = 0x10486668u;
constexpr u32 kBaseRttiMidFlagAddr = 0x10486670u;
constexpr u32 kAltRttiLowFlagAddr = 0x10486678u;
constexpr u32 kBaseRttiFlagAddr = 0x104866bcu;
constexpr u32 kAltRttiMidFlagAddr = 0x1048845cu;
constexpr u32 kRootRttiAddr = 0x10491704u;
constexpr u32 kBaseRttiAddr = 0x1049178cu;
constexpr u32 kBaseRttiMidAddr = 0x10491790u;
constexpr u32 kAltRttiFlagAddr = 0x10491898u;
constexpr u32 kAltRttiLowAddr = 0x10491bb0u;
constexpr u32 kAltRttiMidAddr = 0x10491bb4u;
constexpr u32 kAltRttiAddr = 0x10491bb8u;

struct HudPartCreateSpec {
    u32 prefixLiteralAddr;
    u32 primaryFmtAddr;
    u32 altFmtAddr;
    u32 cloneFmtAddr;
    u32 bindPartFn;
    u32 partSize;
    u32 derivedVtblAddr;
    bool useFloatZeroPair;
};

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* offsetGuestPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u8*>(val);
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline u8 readGuestU8(u32 addr) { return readU8(guestPtr(addr)); }
inline u32 readGuestU32(u32 addr) { return readU32(guestPtr(addr)); }
inline s32 readGuestS32(u32 addr) { return static_cast<s32>(readGuestU32(addr)); }
inline u8* readGuestPtr(u32 addr) { return readPtr(guestPtr(addr)); }

inline void writeGuestU32(u32 addr, u32 val) { writeU32(guestPtr(addr), val); }
inline void writeGuestS32(u32 addr, s32 val) { writeGuestU32(addr, static_cast<u32>(val)); }

inline void assureSafeStringTerm(u8* safeStr) {
    const u32 vtbl = readU32(offsetGuestPtr(safeStr, 4u));
    botw::abi::call<void>(readU32(guestPtr(vtbl + 0x1cu)), safeStr);
}

inline void ensureRootRttiInitialized() {
    if (readGuestS32(kRootRttiFlagAddr) == 0) {
        writeGuestU32(kRootRttiAddr, 0u);
        writeGuestS32(kRootRttiFlagAddr, 1);
    }
}

inline bool matchesGuestRtti(u8* obj, u32 targetRttiAddr) {
    if (obj == nullptr) {
        return false;
    }
    const u32 vtbl = readU32(offsetGuestPtr(obj, 8u));
    u32 rttiAddr = botw::abi::call<u32>(readU32(guestPtr(vtbl + 0x14u)), obj);
    while (rttiAddr != 0u) {
        if (rttiAddr == targetRttiAddr) {
            return true;
        }
        rttiAddr = readGuestU32(rttiAddr);
    }
    return false;
}

inline u8* allocAndInitHudPart(u8* heap, const HudPartCreateSpec& spec, u32 zeroFloatBits) {
    u8* part = botw::abi::call<u8*>(kFnOperatorNewAligned, spec.partSize, heap, 4u);
    if (part == nullptr) {
        return nullptr;
    }
    botw::abi::call<void>(kFnInitHudPartBase, part);
    if (spec.useFloatZeroPair) {
        writeU32(offsetGuestPtr(part, 0x18u), spec.derivedVtblAddr);
        u8* pair = offsetGuestPtr(part, 0x1cu);
        if (pair == nullptr) {
            pair = botw::abi::call<u8*>(kFnOperatorNew, 8u);
        }
        if (pair != nullptr) {
            writeU32(offsetGuestPtr(pair, 4u), zeroFloatBits);
            writeU32(pair, zeroFloatBits);
        }
    } else {
        writeU32(offsetGuestPtr(part, 0x1cu), 0u);
        writeU32(offsetGuestPtr(part, 0x20u), 0u);
        writeU32(offsetGuestPtr(part, 0x18u), kHudPartBaseVtblAddr);
        writeU32(offsetGuestPtr(part, 0x24u), 0u);
        writeU32(offsetGuestPtr(part, 0x18u), spec.derivedVtblAddr);
        for (u32 off = 0x28u; off < spec.partSize; off += 4u) {
            writeU32(offsetGuestPtr(part, off), 0u);
        }
    }
    return part;
}

inline void createLayoutHudPartsImpl(u8* self, u8* heap, u8* baseNameStr, s32 count, u8* altNameStr,
                                     const HudPartCreateSpec& spec) {
    botw::GuestLocal<std::array<botw::be<u32>, 2>> prefixStrBuf;
    botw::GuestLocal<std::array<u8, 0x4cu>> primaryNameBuf;
    botw::GuestLocal<std::array<u8, 0x4cu>> itemNameBuf;
    u8* prefixStr = reinterpret_cast<u8*>(prefixStrBuf.ptr());
    u8* primaryName = primaryNameBuf.ptr()->data();
    u8* itemName = itemNameBuf.ptr()->data();

    (*prefixStrBuf)[0] = spec.prefixLiteralAddr;
    (*prefixStrBuf)[1] = kSafeStringVtblAddr;

    assureSafeStringTerm(prefixStr);
    const u32 prefixCStr = readU32(prefixStr);
    assureSafeStringTerm(baseNameStr);
    const u32 baseCStr = readU32(baseNameStr);
    botw::abi::call<void>(kFnFormatFixedSafeString64, primaryName, guestPtr(spec.primaryFmtAddr),
                          prefixCStr, baseCStr, 0u);

    u8* basePane = botw::abi::call<u8*>(kFnFindLayoutPaneA, readPtr(offsetGuestPtr(self, 0xa0u)),
                                        primaryName, 0u);
    if (readGuestS32(kBaseRttiFlagAddr) == 0) {
        writeGuestS32(kBaseRttiFlagAddr, 1);
        if (readGuestS32(kBaseRttiMidFlagAddr) == 0) {
            writeGuestS32(kBaseRttiMidFlagAddr, 1);
            ensureRootRttiInitialized();
            writeGuestU32(kBaseRttiMidAddr, kRootRttiAddr);
        }
        writeGuestU32(kBaseRttiAddr, kBaseRttiMidAddr);
    }
    if (!matchesGuestRtti(basePane, kBaseRttiAddr)) {
        basePane = nullptr;
    }

    u8* altPane = nullptr;
    if (readGuestU8(readU32(altNameStr)) != readGuestU8(kNullCharAddr)) {
        assureSafeStringTerm(prefixStr);
        const u32 altPrefixCStr = readU32(prefixStr);
        assureSafeStringTerm(altNameStr);
        const u32 altCStr = readU32(altNameStr);
        botw::abi::call<void>(kFnFormatFixedSafeString64, itemName, guestPtr(spec.altFmtAddr),
                              altPrefixCStr, altCStr);

        altPane = botw::abi::call<u8*>(kFnFindLayoutPaneB, readPtr(offsetGuestPtr(self, 0xa0u)),
                                       itemName, 0u);
        if (readGuestS32(kAltRttiFlagAddr) == 0) {
            writeGuestS32(kAltRttiFlagAddr, 1);
            if (readGuestS32(kAltRttiMidFlagAddr) == 0) {
                writeGuestS32(kAltRttiMidFlagAddr, 1);
                if (readGuestS32(kAltRttiLowFlagAddr) == 0) {
                    writeGuestS32(kAltRttiLowFlagAddr, 1);
                    ensureRootRttiInitialized();
                    writeGuestU32(kAltRttiLowAddr, kRootRttiAddr);
                }
                writeGuestU32(kAltRttiMidAddr, kAltRttiLowAddr);
            }
            writeGuestU32(kAltRttiAddr, kAltRttiMidAddr);
        }
        if (!matchesGuestRtti(altPane, kAltRttiAddr)) {
            altPane = nullptr;
        }
    }

    const u32 zeroFloatBits = spec.useFloatZeroPair ? readGuestU32(kFloatZeroAddr) : 0u;

    if (basePane == nullptr) {
        if (altPane == nullptr || count <= 0) {
            return;
        }
        writeU8(offsetGuestPtr(altPane, 0x44u),
                static_cast<u8>((readU8(offsetGuestPtr(altPane, 0x44u)) & 0xfeu) + 1u));
        botw::abi::call<void>(kFnAllocPaneInstances, altPane, heap, static_cast<u32>(count));
        for (s32 remaining = count; remaining > 0; --remaining) {
            botw::abi::call<void>(kFnHudBeforeAlloc, readGuestPtr(kHudMgrGlobalAddr), heap);
            u8* part = allocAndInitHudPart(heap, spec, zeroFloatBits);
            botw::abi::call<void>(spec.bindPartFn, self, part, nullptr, altPane);
            botw::abi::call<void>(kFnHudAfterAlloc, readGuestPtr(kHudMgrGlobalAddr), heap, part);
        }
        return;
    }

    if (count <= 0) {
        u8* childNode = readPtr(offsetGuestPtr(readPtr(offsetGuestPtr(basePane, 0xacu)), 0x0cu));
        u8* parentNode = readPtr(offsetGuestPtr(childNode, 0x0cu));
        if (parentNode != nullptr) {
            botw::abi::call<void>(kFnDetachChildNode, parentNode, childNode);
        }
        return;
    }

    if (altPane != nullptr) {
        writeU8(offsetGuestPtr(altPane, 0x44u),
                static_cast<u8>((readU8(offsetGuestPtr(altPane, 0x44u)) & 0xfeu) + 1u));
        botw::abi::call<void>(kFnAllocPaneInstances, altPane, heap, static_cast<u32>(count));
    }

    for (s32 cloneIdx = count - 1; cloneIdx > 0; --cloneIdx) {
        assureSafeStringTerm(baseNameStr);
        botw::abi::call<void>(kFnFormatFixedSafeString64, itemName, guestPtr(spec.cloneFmtAddr),
                              readU32(baseNameStr), static_cast<u32>(cloneIdx));
        botw::abi::call<void>(kFnHudBeforeAlloc, readGuestPtr(kHudMgrGlobalAddr), heap);
        u8* part = allocAndInitHudPart(heap, spec, zeroFloatBits);
        u8* animNode = readPtr(offsetGuestPtr(basePane, 0xacu));
        u8* clonedPane =
            botw::abi::call<u8*>(kFnCreateLayoutAnimNode, readPtr(offsetGuestPtr(self, 0xa0u)),
                                 heap, 1u, animNode, itemName, basePane, 1u, 1u);
        botw::abi::call<void>(spec.bindPartFn, self, part, clonedPane, altPane);
        botw::abi::call<void>(kFnHudAfterAlloc, readGuestPtr(kHudMgrGlobalAddr), heap, part);
    }

    u8* rootPart = allocAndInitHudPart(heap, spec, zeroFloatBits);
    botw::abi::call<void>(spec.bindPartFn, self, rootPart, readPtr(offsetGuestPtr(basePane, 0xacu)),
                          altPane);
}

} // namespace detail_02ee66b0_part2
#endif

void createLayoutHudParts_02eeff04(u8* self, u8* heap, u8* baseNameStr, s32 count, u8* altNameStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ee66b0_part2;
    static constexpr HudPartCreateSpec kSpec{
        0x1021e9c4u,     0x1021e9d4u, 0x1021e244u, 0x1021e34cu,
        kFnBindHudPartA, 0x24u,       0x1021ff5cu, true,
    };
    createLayoutHudPartsImpl(self, heap, baseNameStr, count, altNameStr, kSpec);
#else
    (void)self;
    (void)heap;
    (void)baseNameStr;
    (void)count;
    (void)altNameStr;
#endif
}

void createLayoutHudParts_02ef0b6c(u8* self, u8* heap, u8* baseNameStr, s32 count, u8* altNameStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ee66b0_part2;
    static constexpr HudPartCreateSpec kSpec{
        0x1021e9fcu,     0x1021ea0cu, 0x1021e254u, 0x1021e35cu,
        kFnBindHudPartB, 0x2cu,       0x10220524u, false,
    };
    createLayoutHudPartsImpl(self, heap, baseNameStr, count, altNameStr, kSpec);
#else
    (void)self;
    (void)heap;
    (void)baseNameStr;
    (void)count;
    (void)altNameStr;
#endif
}

void createLayoutHudParts_02ef11b8(u8* self, u8* heap, u8* baseNameStr, s32 count, u8* altNameStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ee66b0_part2;
    static constexpr HudPartCreateSpec kSpec{
        0x1021ea18u,     0x1021ea28u, 0x1021e25cu, 0x1021e364u,
        kFnBindHudPartC, 0x2cu,       0x102205acu, false,
    };
    createLayoutHudPartsImpl(self, heap, baseNameStr, count, altNameStr, kSpec);
#else
    (void)self;
    (void)heap;
    (void)baseNameStr;
    (void)count;
    (void)altNameStr;
#endif
}

void createLayoutHudParts_02ef3b68(u8* self, u8* heap, u8* baseNameStr, s32 count, u8* altNameStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ee66b0_part2;
    static constexpr HudPartCreateSpec kSpec{
        0x1021eadcu,     0x1021eaecu, 0x1021e294u, 0x1021e39cu,
        kFnBindHudPartD, 0x34u,       0x10220734u, false,
    };
    createLayoutHudPartsImpl(self, heap, baseNameStr, count, altNameStr, kSpec);
#else
    (void)self;
    (void)heap;
    (void)baseNameStr;
    (void)count;
    (void)altNameStr;
#endif
}

void createLayoutHudParts_02ef4fbc(u8* self, u8* heap, u8* baseNameStr, s32 count, u8* altNameStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02ee66b0_part2;
    static constexpr HudPartCreateSpec kSpec{
        0x1021eb30u,     0x1021eb40u, 0x1021e2acu, 0x1021e3b4u,
        kFnBindHudPartE, 0x30u,       0x102208ccu, false,
    };
    createLayoutHudPartsImpl(self, heap, baseNameStr, count, altNameStr, kSpec);
#else
    (void)self;
    (void)heap;
    (void)baseNameStr;
    (void)count;
    (void)altNameStr;
#endif
}

} // namespace uking

BOTW_EXPORT(0x02eeff04, &uking::createLayoutHudParts_02eeff04);
BOTW_EXPORT(0x02ef0b6c, &uking::createLayoutHudParts_02ef0b6c);
BOTW_EXPORT(0x02ef11b8, &uking::createLayoutHudParts_02ef11b8);
BOTW_EXPORT(0x02ef3b68, &uking::createLayoutHudParts_02ef3b68);
BOTW_EXPORT(0x02ef4fbc, &uking::createLayoutHudParts_02ef4fbc);
