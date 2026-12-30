#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_030fd78c {

constexpr u32 kVtableSafeString = 0x10263910u;
constexpr u32 kAddrNullChar = 0x10263a00u;

constexpr u32 kAddrZeroF32 = 0x1027e200u;
constexpr u32 kAddrAreaDistLimits = 0x1027e440u;
constexpr u32 kAddrMaxDist2DF32 = 0x1027e974u;
constexpr u32 kAddrRangeBonusF32 = 0x1027e980u;

constexpr u32 kAddrStrBeeHome = 0x1027e894u;
constexpr u32 kAddrStrMusicianBallad = 0x1027e89cu;
constexpr u32 kAddrStrGuardianFixedMoss = 0x1027e8bcu;
constexpr u32 kAddrStrDungeonEntranceA = 0x1027e8d8u;
constexpr u32 kAddrStrNpcOasis = 0x1027e8f4u;
constexpr u32 kAddrStrWildHorseCreateTag = 0x1027e900u;
constexpr u32 kAddrStrKorokIronRock = 0x1027e914u;
constexpr u32 kAddrStrDRStoneStand = 0x1027e92cu;
constexpr u32 kAddrStrDungeonEntranceSP = 0x1027e940u;
constexpr u32 kAddrStrDmLocator = 0x1027e95cu;
constexpr u32 kAddrStrObjTree = 0x1027e968u;
constexpr u32 kAddrStrGrudge = 0x1027e984u;
constexpr u32 kAddrStrWarpPoint = 0x1027e98cu;
constexpr u32 kAddrStrPrefixSpecial = 0x1027e998u;
constexpr u32 kAddrStrEntrance = 0x1027e9acu;
constexpr u32 kAddrStrTerminal = 0x1027e9b8u;

constexpr u32 kAddrCullingOverrideGlobal = 0x1046ce34u;
constexpr u32 kAddrGdtMgrGlobal = 0x1046d5b0u;
constexpr u32 kAddrStageMgrGlobal = 0x1047c318u;

constexpr u32 kAddrRegionCenter = 0x1054afb4u;
constexpr u32 kAddrGdtFlagAfc0 = 0x1054afc0u;
constexpr u32 kAddrGdtFlagGrudge = 0x1054afecu;
constexpr u32 kAddrGdtFlagB018 = 0x1054b018u;
constexpr u32 kAddrGdtFlagB020 = 0x1054b020u;
constexpr u32 kAddrCullingStateBits = 0x1054b028u;

constexpr u32 kFnCheckSphereInArea = 0x030f6964u;
constexpr u32 kFnCheckAreaEntryExtra = 0x030f9eb4u;
constexpr u32 kFnCheckPosInCurrentArea = 0x030f9fc4u;
constexpr u32 kFnCheckPosInRegion = 0x030fa0e4u;
constexpr u32 kFnDestroyTrivialObject = 0x030fe29cu;
constexpr u32 kFnConstructSafeString = 0x030fe2b0u;
constexpr u32 kFnSafeStringEquals = 0x030fe4bcu;
constexpr u32 kFnInitVec3Scalar = 0x030fe78cu;
constexpr u32 kFnCopyVec3 = 0x030fe80cu;
constexpr u32 kFnCalcDist3D = 0x030fe828u;
constexpr u32 kFnCalcDistXZ = 0x030fe82cu;
constexpr u32 kFnIsVec3Zero = 0x030fe944u;
constexpr u32 kFnTestU8Bit = 0x030fe980u;
constexpr u32 kFnTestU16Bit = 0x030fe9d0u;
constexpr u32 kFnTestU16BitClear = 0x030fe9f0u;
constexpr u32 kFnBoxContainsPoint = 0x030fea8cu;
constexpr u32 kFnTestObjFlagBit = 0x030feaf0u;
constexpr u32 kFnSetObjFlagBitAtomic = 0x030feb0cu;
constexpr u32 kFnSafeArrayAt26F32 = 0x030feedcu;
constexpr u32 kFnEntryHasTag = 0x030feef0u;
constexpr u32 kFnSafeArrayAt6000Actor = 0x030ff47cu;
constexpr u32 kFnSafeArrayAt64Zone = 0x030ff490u;
constexpr u32 kFnGetObjectActorName = 0x031378ecu;
constexpr u32 kFnCalcObjectDistance = 0x03137f38u;
constexpr u32 kFnGetObjectBoundsA = 0x031380f0u;
constexpr u32 kFnGetObjectScale = 0x0313813cu;
constexpr u32 kFnCheckObjectCullable = 0x0313a8c8u;
constexpr u32 kFnSetActorCullingFlag = 0x0313ec14u;
constexpr u32 kFnActorHasTag = 0x0313ec24u;
constexpr u32 kFnActorNameMatches = 0x0313ec68u;
constexpr u32 kFnSetGdtBool = 0x032002d4u;
constexpr u32 kFnGetGdtBool = 0x0320fa14u;

constexpr s32 kMaxSafeStringLen = 0x80000;
constexpr u32 kMaxSafeStringCompareIters = 0x80001u;
constexpr u32 kActorTableCount = 6000u;
constexpr u32 kActorTableStride = 292u;
constexpr u32 kAreaArrayCount = 512u;
constexpr u32 kAreaArrayStride = 332u;

struct GuestSafeString {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(GuestSafeString, 8);

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* offsetGuest(u8* base, s32 offset) {
    return guestPtr(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline u8 readU8(const u8* base, s32 offset) { return base[offset]; }

inline u16 readU16(const u8* base, s32 offset) {
    botw::be<u16> val;
    std::memcpy(&val, base + offset, sizeof(val));
    return static_cast<u16>(val);
}

inline s16 readS16(const u8* base, s32 offset) { return static_cast<s16>(readU16(base, offset)); }

inline u32 readU32(const u8* base, s32 offset) {
    botw::be<u32> val;
    std::memcpy(&val, base + offset, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readS32(const u8* base, s32 offset) { return static_cast<s32>(readU32(base, offset)); }

inline f32 readF32(const u8* base, s32 offset) { return std::bit_cast<f32>(readU32(base, offset)); }

inline u8* readPtr(const u8* base, s32 offset) { return guestPtr(readU32(base, offset)); }

inline void writeU32(u8* base, s32 offset, u32 value) {
    botw::be<u32> val(value);
    std::memcpy(base + offset, &val, sizeof(val));
}

inline void writeF32(u8* base, s32 offset, f32 value) {
    writeU32(base, offset, std::bit_cast<u32>(value));
}

inline void copyVec3Bits(u8* dst, const u8* src, s32 srcOffset) {
    writeU32(dst, 0, readU32(src, srcOffset));
    writeU32(dst, 4, readU32(src, srcOffset + 4));
    writeU32(dst, 8, readU32(src, srcOffset + 8));
}

inline void callAssureTermination(u8* strObj) {
    const u32 vtbl = readU32(strObj, 4);
    const u32 fn = readGuestU32(vtbl + 0x1cu);
    botw::abi::call<void>(fn, strObj);
}

inline s32 safeStringCalcLength(u8* strObj, u8 nullChar) {
    callAssureTermination(strObj);
    u32 cur = readU32(strObj, 0);
    s32 len = 0;
    if (readGuestU8(cur) != nullChar) {
        do {
            ++len;
            ++cur;
            if (len > kMaxSafeStringLen) {
                len = 0;
                break;
            }
        } while (readGuestU8(cur) != nullChar);
    }
    return len;
}

inline s32 safeStringFindIndex(u8* haystackObj, u32 needleCstrAddr, u8 nullChar) {
    botw::GuestLocal<GuestSafeString> needle;
    needle->cstrAddr = needleCstrAddr;
    needle->vtblAddr = kVtableSafeString;
    auto* needleBytes = reinterpret_cast<u8*>(needle.ptr());

    const s32 hayLen = safeStringCalcLength(haystackObj, nullChar);
    const s32 needleLen = safeStringCalcLength(needleBytes, nullChar);
    const s32 maxStart = hayLen - needleLen;
    if (maxStart < 0)
        return -1;

    botw::GuestLocal<GuestSafeString> sub;
    auto* subBytes = reinterpret_cast<u8*>(sub.ptr());
    const u32 safeTermFn = readGuestU32(kVtableSafeString + 0x1cu);

    for (s32 i = 0; i <= maxStart; ++i) {
        sub->cstrAddr = readU32(haystackObj, 0) + static_cast<u32>(i);
        sub->vtblAddr = kVtableSafeString;
        botw::abi::call<void>(safeTermFn, subBytes);
        callAssureTermination(subBytes);
        const u32 subPtr = readU32(subBytes, 0);
        callAssureTermination(needleBytes);
        const u32 needlePtr = readU32(needleBytes, 0);

        bool matched = true;
        if (subPtr != needlePtr && needleLen > 0) {
            u32 pSub = subPtr;
            u32 pNeedle = needlePtr;
            s32 rem = needleLen;
            while (true) {
                const u8 cSub = readGuestU8(pSub);
                const u8 cNeedle = readGuestU8(pNeedle);
                if (cSub != cNeedle) {
                    matched = false;
                    break;
                }
                if (cSub == nullChar)
                    break;
                --rem;
                if (rem == 0)
                    break;
                ++pSub;
                ++pNeedle;
            }
        }
        if (matched)
            return i;
    }
    return -1;
}

inline bool safeStringIsEqualInlined(u8* lhsObj, GuestSafeString* rhs, u32 rhsCstrAddr) {
    rhs->cstrAddr = rhsCstrAddr;
    rhs->vtblAddr = kVtableSafeString;
    auto* rhsBytes = reinterpret_cast<u8*>(rhs);

    callAssureTermination(lhsObj);
    callAssureTermination(lhsObj);
    const u32 lhsPtr = readU32(lhsObj, 0);
    callAssureTermination(rhsBytes);
    const u32 rhsPtr = readU32(rhsBytes, 0);
    if (lhsPtr == rhsPtr)
        return true;

    const u8 nullChar = readGuestU8(kAddrNullChar);
    for (u32 i = 0u; i < kMaxSafeStringCompareIters; ++i) {
        const u8 cLhs = readGuestU8(lhsPtr + i);
        const u8 cRhs = readGuestU8(rhsPtr + i);
        if (cLhs != cRhs)
            return false;
        if (cLhs == nullChar)
            return true;
    }
    return false;
}

inline bool cstrStartsWith(u32 strAddr, u32 prefixAddr, u8 nullChar) {
    u8 prefixCh = readGuestU8(prefixAddr);
    if (prefixCh == nullChar)
        return true;
    u32 idx = 0u;
    while (true) {
        if (readGuestU8(strAddr + idx) != prefixCh)
            return false;
        ++idx;
        prefixCh = readGuestU8(prefixAddr + idx);
        if (prefixCh == nullChar)
            return true;
    }
}

inline u8* getActorTableEntry(const u8* obj) {
    const u32 entryId = readU16(obj, 4);
    u8* table = readPtr(readGuestPtr(kAddrStageMgrGlobal), 0x11c);
    u8* base = offsetGuest(table, 0x2d0);
    if (entryId < kActorTableCount)
        return offsetGuest(base, static_cast<s32>(entryId * kActorTableStride));
    return base;
}

inline u8* getAreaEntry(u8* arrBase, u32 idx) {
    if (idx < kAreaArrayCount)
        return offsetGuest(arrBase, static_cast<s32>(idx * kAreaArrayStride));
    return arrBase;
}

inline u8* getAreaFlagPtr(u8* arrBase, u32 idx) {
    return offsetGuest(getAreaEntry(arrBase, idx), 0x148);
}

inline u32 queryGdtBool(const u8* gdtMgr, u8* outFlag, u32 keyAddr) {
    u8* paramPtr = readPtr(readPtr(gdtMgr, 0x700), 0);
    const u32 modeFlag = static_cast<u32>(readU8(gdtMgr, 0x704));
    return botw::abi::call<u32>(kFnGetGdtBool, paramPtr, outFlag, guestPtr(keyAddr), modeFlag, 1u);
}

inline bool checkActorNameMatch(u8* actor, u32 nameAddr, u32 matchMode) {
    botw::GuestLocal<GuestSafeString> nameStr;
    nameStr->cstrAddr = nameAddr;
    nameStr->vtblAddr = kVtableSafeString;
    botw::GuestLocal<botw::be<u32>> modeLocal;
    *modeLocal = matchMode;
    return botw::abi::call<u32>(kFnActorNameMatches, actor, nameStr.ptr(), modeLocal.ptr()) != 0u;
}

inline bool checkActorHasTag38(u8* actor) {
    botw::GuestLocal<botw::be<u32>> tagLocal;
    *tagLocal = 0x26u;
    return botw::abi::call<u32>(kFnActorHasTag, actor, tagLocal.ptr()) != 0u;
}

} // namespace detail_030fd78c
#endif

bool checkObjectCullingFlag(u8* self, u8* obj) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030fd78c;

    if ((readU32(obj, 0) & 0x04000000u) != 0u && readU8(self, 2) != 0u)
        return true;
    if (readU8(self, 3) == 0u)
        return false;
    if ((readU8(obj, 0x4a) & 0x04u) != 0u)
        return readU8(self, 2) == 0u;
    if (readU8(self, 2) == 0u)
        return false;

    u8* actor = readPtr(obj, 0x28);
    if (actor != nullptr) {
        if (readPtr(actor, 0x30) != nullptr) {
            bool matched = false;
            if (checkActorHasTag38(actor) ||
                checkActorNameMatch(actor, kAddrStrGuardianFixedMoss, 0u) ||
                checkActorNameMatch(actor, kAddrStrWildHorseCreateTag, 2u) ||
                checkActorNameMatch(actor, kAddrStrKorokIronRock, 0u)) {
                if (!checkActorNameMatch(actor, kAddrStrDRStoneStand, 0u) &&
                    !checkActorNameMatch(actor, kAddrStrDungeonEntranceA, 0u) &&
                    !checkActorNameMatch(actor, kAddrStrDungeonEntranceSP, 0u) &&
                    !checkActorNameMatch(actor, kAddrStrDmLocator, 2u) &&
                    !checkActorNameMatch(actor, kAddrStrMusicianBallad, 0u) &&
                    !checkActorNameMatch(actor, kAddrStrNpcOasis, 2u) &&
                    !checkActorNameMatch(actor, kAddrStrObjTree, 2u) &&
                    !checkActorNameMatch(actor, kAddrStrBeeHome, 0u)) {
                    matched = true;
                }
            }
            if (!matched)
                return false;
            botw::abi::call<void>(kFnSetActorCullingFlag, actor, 1u, 26u);
            return true;
        }

        botw::GuestLocal<GuestSafeString> tmpStr;
        u8* entry = getActorTableEntry(obj);
        if ((readU32(entry, 4) & 0x40u) == 0u) {
            bool groupAMatch = safeStringIsEqualInlined(offsetGuest(entry, 0xd8), tmpStr.ptr(),
                                                        kAddrStrGuardianFixedMoss);
            if (!groupAMatch) {
                entry = getActorTableEntry(obj);
                const u8 nullChar = readGuestU8(kAddrNullChar);
                groupAMatch =
                    cstrStartsWith(readU32(entry, 0xd8), kAddrStrWildHorseCreateTag, nullChar);
            }
            if (!groupAMatch) {
                entry = getActorTableEntry(obj);
                groupAMatch = safeStringIsEqualInlined(offsetGuest(entry, 0xd8), tmpStr.ptr(),
                                                       kAddrStrKorokIronRock);
            }
            if (!groupAMatch)
                return false;
        }

        entry = getActorTableEntry(obj);
        if (safeStringIsEqualInlined(offsetGuest(entry, 0xd8), tmpStr.ptr(), kAddrStrDRStoneStand))
            return false;
        entry = getActorTableEntry(obj);
        if (safeStringIsEqualInlined(offsetGuest(entry, 0xd8), tmpStr.ptr(),
                                     kAddrStrDungeonEntranceA))
            return false;
        entry = getActorTableEntry(obj);
        if (safeStringIsEqualInlined(offsetGuest(entry, 0xd8), tmpStr.ptr(),
                                     kAddrStrDungeonEntranceSP))
            return false;
        entry = getActorTableEntry(obj);
        const u8 nullChar = readGuestU8(kAddrNullChar);
        if (cstrStartsWith(readU32(entry, 0xd8), kAddrStrDmLocator, nullChar))
            return false;
        entry = getActorTableEntry(obj);
        if (safeStringIsEqualInlined(offsetGuest(entry, 0xd8), tmpStr.ptr(),
                                     kAddrStrMusicianBallad))
            return false;
        entry = getActorTableEntry(obj);
        if (cstrStartsWith(readU32(entry, 0xd8), kAddrStrNpcOasis, nullChar))
            return false;
        entry = getActorTableEntry(obj);
        if (cstrStartsWith(readU32(entry, 0xd8), kAddrStrObjTree, nullChar))
            return false;
        entry = getActorTableEntry(obj);
        if (safeStringIsEqualInlined(offsetGuest(entry, 0xd8), tmpStr.ptr(), kAddrStrBeeHome))
            return false;

        writeU32(obj, 0, readU32(obj, 0) | 0x04000000u);
        return true;
    }

    botw::GuestLocal<std::array<GuestSafeString, 11>> temps;
    auto* tempArr = temps.ptr()->data();
    std::array<bool, 11> constructed{};
    bool result = false;

    u8* entry = getActorTableEntry(obj);
    bool passGroupA = (readU32(entry, 4) & 0x40u) != 0u;
    if (!passGroupA) {
        constructed[0] = true;
        passGroupA = safeStringIsEqualInlined(offsetGuest(entry, 0xd8), &tempArr[0],
                                              kAddrStrGuardianFixedMoss);
        if (!passGroupA) {
            entry = getActorTableEntry(obj);
            tempArr[1].cstrAddr = kAddrStrWildHorseCreateTag;
            tempArr[1].vtblAddr = kVtableSafeString;
            constructed[1] = true;
            const u8 nullChar = readGuestU8(kAddrNullChar);
            passGroupA = cstrStartsWith(readU32(entry, 0xd8), kAddrStrWildHorseCreateTag, nullChar);
        }
        if (!passGroupA) {
            entry = getActorTableEntry(obj);
            constructed[2] = true;
            passGroupA = safeStringIsEqualInlined(offsetGuest(entry, 0xd8), &tempArr[2],
                                                  kAddrStrKorokIronRock);
        }
    }

    if (passGroupA) {
        entry = getActorTableEntry(obj);
        constructed[3] = true;
        if (!safeStringIsEqualInlined(offsetGuest(entry, 0xd8), &tempArr[3],
                                      kAddrStrDRStoneStand)) {
            entry = getActorTableEntry(obj);
            constructed[4] = true;
            if (!safeStringIsEqualInlined(offsetGuest(entry, 0xd8), &tempArr[4],
                                          kAddrStrDungeonEntranceA)) {
                entry = getActorTableEntry(obj);
                constructed[5] = true;
                if (!safeStringIsEqualInlined(offsetGuest(entry, 0xd8), &tempArr[5],
                                              kAddrStrDungeonEntranceSP)) {
                    entry = getActorTableEntry(obj);
                    tempArr[6].cstrAddr = kAddrStrDmLocator;
                    tempArr[6].vtblAddr = kVtableSafeString;
                    constructed[6] = true;
                    const u8 nullChar = readGuestU8(kAddrNullChar);
                    if (!cstrStartsWith(readU32(entry, 0xd8), kAddrStrDmLocator, nullChar)) {
                        entry = getActorTableEntry(obj);
                        constructed[7] = true;
                        if (!safeStringIsEqualInlined(offsetGuest(entry, 0xd8), &tempArr[7],
                                                      kAddrStrMusicianBallad)) {
                            entry = getActorTableEntry(obj);
                            tempArr[8].cstrAddr = kAddrStrNpcOasis;
                            tempArr[8].vtblAddr = kVtableSafeString;
                            constructed[8] = true;
                            if (!cstrStartsWith(readU32(entry, 0xd8), kAddrStrNpcOasis, nullChar)) {
                                entry = getActorTableEntry(obj);
                                tempArr[9].cstrAddr = kAddrStrObjTree;
                                tempArr[9].vtblAddr = kVtableSafeString;
                                constructed[9] = true;
                                if (!cstrStartsWith(readU32(entry, 0xd8), kAddrStrObjTree,
                                                    nullChar)) {
                                    entry = getActorTableEntry(obj);
                                    botw::abi::call<u8*>(kFnConstructSafeString, &tempArr[10],
                                                         guestPtr(kAddrStrBeeHome));
                                    constructed[10] = true;
                                    if (botw::abi::call<u32>(kFnSafeStringEquals,
                                                             offsetGuest(entry, 0xd8),
                                                             &tempArr[10]) == 0u) {
                                        result = true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    for (s32 i = 10; i >= 0; --i) {
        if (constructed[static_cast<size_t>(i)]) {
            botw::abi::call<void>(kFnDestroyTrivialObject, &tempArr[i], 2u);
        }
    }

    if (!result)
        return false;
    botw::abi::call<void>(kFnSetObjFlagBitAtomic, obj, 26u);
    return true;
#else
    (void)self;
    (void)obj;
    return false;
#endif
}
BOTW_EXPORT(0x030f8b0c, &checkObjectCullingFlag);

bool shouldCullObject(u8* self, u8* obj, bool skipAreaDistCheck) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030fd78c;

    const u16 selfFlags = readU16(self, 0);
    const f32 zero = readGuestF32(kAddrZeroF32);
    const s32 areaIdx = readS32(self, 0x29c54);

    if ((selfFlags & 0x0010u) == 0u) {
        if ((selfFlags & 0x8000u) == 0u)
            return false;
        if ((readGuestU8(kAddrCullingStateBits) & 0x01u) == 0u)
            return false;

        botw::GuestLocal<std::array<u8, 16>> boundsA;
        botw::GuestLocal<std::array<u8, 12>> scaleVec;
        botw::abi::call<void>(kFnGetObjectBoundsA, boundsA.ptr(), obj);
        botw::abi::call<void>(kFnGetObjectScale, scaleVec.ptr(), obj);

        u8* entry = getActorTableEntry(obj);
        f32 radius = zero;
        if ((readU32(entry, 4) & 0x80u) == 0u) {
            const f32 scaleX = readF32(scaleVec.ptr()->data(), 0);
            const f32 baseRadius = readF32(entry, 0xa4);
            radius = static_cast<f32>(baseRadius * scaleX);
        }
        botw::GuestLocal<botw::be<f32>> radiusLocal;
        *radiusLocal = radius;

        botw::GuestLocal<std::array<u8, 12>> centerVec;
        u8* centerBytes = centerVec.ptr()->data();
        const f32 posX = readF32(obj, 0x38);
        const f32 posY = readF32(obj, 0x3c);
        const f32 posZ = readF32(obj, 0x40);
        writeF32(centerBytes, 0, static_cast<f32>(zero + posX));
        writeF32(centerBytes, 4, static_cast<f32>(radius + posY));
        writeF32(centerBytes, 8, static_cast<f32>(zero + posZ));

        s32 count = readS32(self, 0x29808);
        botw::GuestLocal<botw::be<s32>> idxLocal;
        *idxLocal = 0;
        u8* arrBase = offsetGuest(self, 8);

        if (0 < count) {
            s32 i = 0;
            while (i < count) {
                const u16 eFlags = readU16(getAreaEntry(arrBase, static_cast<u32>(i)), 0x148);
                if ((eFlags & 0x0004u) != 0u && (eFlags & 0x1000u) != 0u) {
                    const u32 hit = botw::abi::call<u32>(kFnCheckSphereInArea, self, centerBytes,
                                                         radiusLocal.ptr(), idxLocal.ptr());
                    count = readS32(self, 0x29808);
                    if (hit != 0u)
                        break;
                    i = static_cast<s32>(*idxLocal);
                }
                if (static_cast<u32>(i) == static_cast<u32>(count - 1))
                    return false;
                i = i + 1;
                *idxLocal = i;
            }
        }

        botw::GuestLocal<botw::be<s32>> idx2Local;
        *idx2Local = 0;
        if (0 >= count)
            return true;

        s32 j = 0;
        while (j < count) {
            u8* ep = getAreaEntry(arrBase, static_cast<u32>(j));
            const u16 eFlags = readU16(ep, 0x148);
            if ((eFlags & 0x0004u) != 0u && (eFlags & 0x1000u) != 0u) {
                const bool hasExtra = readU8(ep, 0x12e) != 0u;
                const bool bit3 = (eFlags & 0x0008u) != 0u;
                bool testSphere = bit3;
                if (!bit3 && hasExtra) {
                    testSphere =
                        botw::abi::call<u32>(kFnCheckAreaEntryExtra, self, idx2Local.ptr()) != 0u;
                }
                if (testSphere) {
                    if (botw::abi::call<u32>(kFnCheckSphereInArea, self, centerBytes,
                                             radiusLocal.ptr(), idx2Local.ptr()) != 0u) {
                        return false;
                    }
                    count = readS32(self, 0x29808);
                    j = static_cast<s32>(*idx2Local);
                }
            }
            j = j + 1;
            *idx2Local = j;
        }
        return true;
    }

    const u8* overrideMgr = readGuestPtr(kAddrCullingOverrideGlobal);
    const bool skipBit1Check = overrideMgr != nullptr && (readU32(overrideMgr, 0x18) & 1u) != 0u;
    if (!skipBit1Check && (readU8(obj, 0x4a) & 0x02u) != 0u)
        return true;

    u8* entry = getActorTableEntry(obj);
    if ((readU32(entry, 4) & 0x2000u) != 0u && areaIdx == 6)
        return true;
    if ((readU32(obj, 0) & 0x04000000u) != 0u && (selfFlags & 0x0040u) != 0u)
        return true;

    if (checkObjectCullingFlag(self, obj))
        return true;

    u8* gdtMgr = readGuestPtr(kAddrGdtMgrGlobal);
    botw::GuestLocal<u8> flagB018;
    botw::GuestLocal<u8> flagB020;
    *flagB018 = 0u;
    *flagB020 = 0u;
    const u32 okB018 = queryGdtBool(gdtMgr, flagB018.ptr(), kAddrGdtFlagB018);
    const u32 okB020 = queryGdtBool(gdtMgr, flagB020.ptr(), kAddrGdtFlagB020);
    if (okB018 != 0u) {
        if (okB020 != 0u && *flagB020 != 0u && *flagB018 == 0u) {
            *flagB018 = 1u;
            botw::abi::call<u32>(kFnSetGdtBool, gdtMgr, 1u, guestPtr(kAddrGdtFlagB018));
        }
        if (*flagB018 != 0u) {
            u8* actor = readPtr(obj, 0x28);
            const u32 nameAddr = botw::abi::call<u32>(kFnGetObjectActorName, obj);
            botw::GuestLocal<GuestSafeString> nameStr;
            nameStr->cstrAddr = nameAddr;
            nameStr->vtblAddr = kVtableSafeString;

            if (actor != nullptr && readPtr(actor, 0x30) != nullptr) {
                const bool keepActor = checkActorHasTag38(actor) ||
                                       checkActorNameMatch(actor, kAddrStrPrefixSpecial, 2u) ||
                                       checkActorNameMatch(actor, kAddrStrEntrance, 1u) ||
                                       checkActorNameMatch(actor, kAddrStrWarpPoint, 1u) ||
                                       checkActorNameMatch(actor, kAddrStrTerminal, 1u);
                if (keepActor) {
                    botw::abi::call<void>(kFnSetActorCullingFlag, actor, 1u, 26u);
                    return true;
                }
            } else {
                u8* actorEntry = getActorTableEntry(obj);
                bool matched = (readU32(actorEntry, 4) & 0x40u) != 0u;
                if (!matched) {
                    const u8 nullChar = readGuestU8(kAddrNullChar);
                    auto* nameStrBytes = reinterpret_cast<u8*>(nameStr.ptr());
                    matched =
                        cstrStartsWith(nameAddr, kAddrStrPrefixSpecial, nullChar) ||
                        (safeStringFindIndex(nameStrBytes, kAddrStrEntrance, nullChar) != -1) ||
                        (safeStringFindIndex(nameStrBytes, kAddrStrWarpPoint, nullChar) != -1) ||
                        (safeStringFindIndex(nameStrBytes, kAddrStrTerminal, nullChar) != -1);
                }
                if (matched) {
                    writeU32(obj, 0, readU32(obj, 0) | 0x04000000u);
                    return true;
                }
            }
        }
    }

    botw::GuestLocal<u8> flagGrudge;
    *flagGrudge = 0u;
    queryGdtBool(gdtMgr, flagGrudge.ptr(), kAddrGdtFlagGrudge);
    if (*flagGrudge != 0u) {
        const u32 nameAddr = botw::abi::call<u32>(kFnGetObjectActorName, obj);
        botw::GuestLocal<GuestSafeString> nameStr;
        nameStr->cstrAddr = nameAddr;
        nameStr->vtblAddr = kVtableSafeString;
        const u8 nullChar = readGuestU8(kAddrNullChar);
        if (safeStringFindIndex(reinterpret_cast<u8*>(nameStr.ptr()), kAddrStrGrudge, nullChar) !=
            -1) {
            writeU32(obj, 0, readU32(obj, 0) | 0x04000000u);
            return true;
        }
    }

    if (readF32(self, 0x2caf4) > zero) {
        const f32 dist = botw::abi::call<f32>(kFnCalcObjectDistance, obj, 0u, 0u);
        if (dist < readF32(self, 0x2caf4))
            return true;
    }

    const u16 curFlags = readU16(self, 0);
    if ((curFlags & 0x0001u) != 0u)
        return false;

    if ((readU32(obj, 0) & 0x01000000u) != 0u) {
        const u8 stateBits = readGuestU8(kAddrCullingStateBits);
        if ((stateBits & 0x20u) != 0u && (stateBits & 0x80u) != 0u) {
            u8* subTable = readPtr(self, 0x29c58);
            const u32 targetKey = readU32(obj, 0x34);
            u32 pairCount = readU32(subTable, 8);
            for (u32 k = 0u; k < pairCount; ++k) {
                const u32 curPairCount = readU32(subTable, 8);
                u8* pairs = readPtr(subTable, 0x0c);
                u8* pair = k < curPairCount ? offsetGuest(pairs, static_cast<s32>(k * 8u)) : pairs;
                if (readU32(pair, 0) == targetKey) {
                    const u32 curPairCount2 = readU32(subTable, 8);
                    u8* pairs2 = readPtr(subTable, 0x0c);
                    u8* pair2 =
                        k < curPairCount2 ? offsetGuest(pairs2, static_cast<s32>(k * 8u)) : pairs2;
                    const u32 slotIdx = readU32(pair2, 4);
                    const u32 slotCap = readU32(subTable, 0);
                    u8* slots = readPtr(subTable, 4);
                    u8* slot = slotIdx < slotCap
                                   ? offsetGuest(slots, static_cast<s32>(slotIdx * 80u))
                                   : slots;
                    if (readU8(slot, 0x4c) == 0u)
                        return true;
                    break;
                }
                pairCount = readU32(subTable, 8);
            }
        }
    }

    if ((curFlags & 0x1000u) != 0u && (curFlags & 0x8000u) != 0u && readU8(obj, 8) == 0u)
        return true;

    u8* entry2 = getActorTableEntry(obj);
    if ((readU32(entry2, 4) & 0x20u) == 0u && (curFlags & 0x4000u) == 0u)
        return false;

    botw::GuestLocal<u8> flagAfc0;
    *flagAfc0 = 0u;
    queryGdtBool(gdtMgr, flagAfc0.ptr(), kAddrGdtFlagAfc0);
    if (*flagAfc0 != 0u) {
        u8* actor = readPtr(obj, 0x28);
        if (actor != nullptr && readPtr(actor, 0x30) != nullptr) {
            if (checkActorHasTag38(actor)) {
                botw::abi::call<void>(kFnSetActorCullingFlag, actor, 1u, 26u);
                return true;
            }
        } else {
            u8* tableBase = offsetGuest(readPtr(readGuestPtr(kAddrStageMgrGlobal), 0x11c), 0x2d0);
            u8* actorEntry = botw::abi::call<u8*>(kFnSafeArrayAt6000Actor, tableBase,
                                                  static_cast<u32>(readU16(obj, 4)));
            if (botw::abi::call<u32>(kFnEntryHasTag, actorEntry, 0x26u) != 0u) {
                botw::abi::call<void>(kFnSetObjFlagBitAtomic, obj, 26u);
                return true;
            }
        }
    }

    botw::GuestLocal<std::array<u8, 12>> cachedPos;
    u8* cachedPosBytes = cachedPos.ptr()->data();
    botw::abi::call<void>(kFnInitVec3Scalar, cachedPosBytes, zero);

    botw::GuestLocal<std::array<u8, 12>> tmpPos;
    u8* tmpPosBytes = tmpPos.ptr()->data();

    if (!skipAreaDistCheck && areaIdx >= 0 &&
        botw::abi::call<u32>(kFnTestU8Bit, guestPtr(kAddrCullingStateBits), 2u) != 0u) {
        const f32 dist = botw::abi::call<f32>(kFnCalcObjectDistance, obj, 0u, 0u);
        const u8* limitPtr = botw::abi::call<const u8*>(
            kFnSafeArrayAt26F32, guestPtr(kAddrAreaDistLimits), static_cast<u32>(areaIdx));
        if (!(dist > readF32(limitPtr, 0))) {
            copyVec3Bits(tmpPosBytes, obj, 0x38);
            botw::abi::call<void>(kFnCopyVec3, cachedPosBytes, tmpPosBytes);
            if (botw::abi::call<u32>(kFnCheckPosInCurrentArea, self, cachedPosBytes) != 0u)
                return true;
        }
    } else if (botw::abi::call<u32>(kFnTestU16Bit, self, 15u) != 0u) {
        copyVec3Bits(tmpPosBytes, obj, 0x38);
        botw::abi::call<void>(kFnCopyVec3, cachedPosBytes, tmpPosBytes);
    }

    if (botw::abi::call<u32>(kFnTestU16Bit, self, 12u) != 0u) {
        bool checkDist2D = false;
        if (botw::abi::call<u32>(kFnTestU16Bit, self, 13u) != 0u) {
            checkDist2D = botw::abi::call<u32>(kFnCheckPosInRegion, self, cachedPosBytes,
                                               guestPtr(kAddrRegionCenter)) != 0u;
        } else {
            checkDist2D = botw::abi::call<u32>(kFnTestU16Bit, self, 15u) == 0u;
        }
        if (checkDist2D) {
            const f32 distXZ =
                botw::abi::call<f32>(kFnCalcDistXZ, cachedPosBytes, offsetGuest(self, 0x29c44));
            if (distXZ > readGuestF32(kAddrMaxDist2DF32))
                return true;
        }
    }

    if (botw::abi::call<u32>(kFnTestObjFlagBit, obj, 17u) != 0u)
        return false;

    u8* zoneOverride = readPtr(self, 0x2aaec);
    if (zoneOverride != nullptr) {
        copyVec3Bits(tmpPosBytes, obj, 0x38);
        return botw::abi::call<u32>(kFnBoxContainsPoint, readPtr(zoneOverride, 0), tmpPosBytes) ==
               0u;
    }

    const s32 zoneCount = readS32(self, 0x2aa64);
    for (s32 i = 0; i < zoneCount; ++i) {
        u8* zone = botw::abi::call<u8*>(kFnSafeArrayAt64Zone, offsetGuest(self, 0x2a264),
                                        static_cast<u32>(i));
        if (readU8(zone, 0x1d) != 0u) {
            copyVec3Bits(tmpPosBytes, obj, 0x38);
            if (botw::abi::call<u32>(kFnBoxContainsPoint, zone, tmpPosBytes) != 0u)
                return readU8(zone, 0x1d) == 0u;
        }
    }

    u8* tableBaseA = offsetGuest(readPtr(readGuestPtr(kAddrStageMgrGlobal), 0x11c), 0x2d0);
    u8* entry52 = botw::abi::call<u8*>(kFnSafeArrayAt6000Actor, tableBaseA,
                                       static_cast<u32>(readU16(obj, 4)));
    if (botw::abi::call<u32>(kFnEntryHasTag, entry52, 0x34u) != 0u)
        return false;

    u8* tableBaseB = offsetGuest(readPtr(readGuestPtr(kAddrStageMgrGlobal), 0x11c), 0x2d0);
    u8* entry41 = botw::abi::call<u8*>(kFnSafeArrayAt6000Actor, tableBaseB,
                                       static_cast<u32>(readU16(obj, 4)));
    if (botw::abi::call<u32>(kFnEntryHasTag, entry41, 0x29u) != 0u && areaIdx != 6)
        return false;

    if (botw::abi::call<u32>(kFnIsVec3Zero, cachedPosBytes) != 0u) {
        copyVec3Bits(tmpPosBytes, obj, 0x38);
        botw::abi::call<void>(kFnCopyVec3, cachedPosBytes, tmpPosBytes);
    }

    if (areaIdx != 6 && botw::abi::call<u32>(kFnTestU16BitClear, self, 1u) != 0u &&
        botw::abi::call<u32>(kFnCheckObjectCullable, obj) != 0u) {
        const f32 dist3D =
            botw::abi::call<f32>(kFnCalcDist3D, offsetGuest(self, 0x29c44), cachedPosBytes);
        const f32 rangeF = static_cast<f32>(readS16(obj, 0x48));
        const f32 bonus = readGuestF32(kAddrRangeBonusF32);
        if (dist3D < static_cast<f32>(rangeF + bonus))
            return false;
    }

    if (botw::abi::call<u32>(kFnTestU8Bit, guestPtr(kAddrCullingStateBits), 0u) == 0u)
        return false;

    botw::GuestLocal<std::array<u8, 12>> boundsB;
    botw::GuestLocal<std::array<u8, 12>> scaleVecB;
    botw::abi::call<void>(kFnGetObjectBoundsA, boundsB.ptr(), obj);
    botw::abi::call<void>(kFnGetObjectScale, scaleVecB.ptr(), obj);

    u8* finalEntry = getActorTableEntry(obj);
    f32 radiusB = zero;
    if ((readU32(finalEntry, 4) & 0x80u) == 0u) {
        const f32 scaleX = readF32(scaleVecB.ptr()->data(), 0);
        const f32 baseRadius = readF32(finalEntry, 0xa4);
        radiusB = static_cast<f32>(baseRadius * scaleX);
    }
    botw::GuestLocal<botw::be<f32>> radiusBLocal;
    *radiusBLocal = radiusB;

    botw::GuestLocal<std::array<u8, 12>> centerVecB;
    u8* centerBytesB = centerVecB.ptr()->data();
    writeF32(centerBytesB, 0, static_cast<f32>(zero + readF32(cachedPosBytes, 0)));
    writeF32(centerBytesB, 4, static_cast<f32>(radiusB + readF32(cachedPosBytes, 4)));
    writeU32(centerBytesB, 8, readU32(cachedPosBytes, 8));

    s32 count = readS32(self, 0x29808);
    botw::GuestLocal<botw::be<s32>> idxLocal;
    *idxLocal = 0;
    u8* arrBase = offsetGuest(self, 8);

    if (0 < count) {
        s32 i = 0;
        while (i < count) {
            u8* flagPtr = getAreaFlagPtr(arrBase, static_cast<u32>(i));
            if (botw::abi::call<u32>(kFnTestU16Bit, flagPtr, 2u) != 0u) {
                const u32 hit = botw::abi::call<u32>(kFnCheckSphereInArea, self, centerBytesB,
                                                     radiusBLocal.ptr(), idxLocal.ptr());
                count = readS32(self, 0x29808);
                if (hit != 0u)
                    break;
                i = static_cast<s32>(*idxLocal);
            }
            if (static_cast<u32>(i) == static_cast<u32>(count - 1))
                return false;
            i = i + 1;
            *idxLocal = i;
        }
    }

    botw::GuestLocal<botw::be<s32>> idx2Local;
    *idx2Local = 0;
    if (0 >= count)
        return true;

    s32 j = 0;
    while (j < count) {
        u8* ep = getAreaEntry(arrBase, static_cast<u32>(j));
        const u16 eFlags = readU16(ep, 0x148);
        if ((eFlags & 0x0004u) != 0u) {
            const bool hasExtra = readU8(ep, 0x12e) != 0u;
            const bool bit3 = (eFlags & 0x0008u) != 0u;
            bool testSphere = bit3;
            if (!bit3 && hasExtra) {
                testSphere =
                    botw::abi::call<u32>(kFnCheckAreaEntryExtra, self, idx2Local.ptr()) != 0u;
            }
            if (testSphere) {
                if (botw::abi::call<u32>(kFnCheckSphereInArea, self, centerBytesB,
                                         radiusBLocal.ptr(), idx2Local.ptr()) != 0u) {
                    return false;
                }
                j = static_cast<s32>(*idx2Local);
                count = readS32(self, 0x29808);
            }
        }
        j = j + 1;
        *idx2Local = j;
    }
    return true;
#else
    (void)self;
    (void)obj;
    (void)skipAreaDistCheck;
    return false;
#endif
}
BOTW_EXPORT(0x030fa1e8, &shouldCullObject);

} // namespace ksys
