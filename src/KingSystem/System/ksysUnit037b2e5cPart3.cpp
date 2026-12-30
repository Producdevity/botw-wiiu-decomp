#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_unit037b2e5c_part3 {

constexpr u32 kOperatorNewAlignedAddr = 0x0308e5a0u;
constexpr u32 kOperatorNewArrayAlignedAddr = 0x0308e5b4u;
constexpr u32 kOperatorNewWithTagAddr = 0x0308e5c8u;
constexpr u32 kHeapMgrFindContainingHeapAddr = 0x030a9eb8u;
constexpr u32 kHeapMgrGetCurrentHeapAddr = 0x030aa1acu;
constexpr u32 kSafeStringAssignAddr = 0x030b0cb8u;
constexpr u32 kBufferedSafeStringFormatAddr = 0x030b0e10u;
constexpr u32 kAssureTerminationAddr = 0x030b0fbcu;
constexpr u32 kGetMapObjDistAddr = 0x03137f38u;
constexpr u32 kGetMapObjLodMarginAddr = 0x0313b84cu;
constexpr u32 kGetActorInfoTraverseDistAddr = 0x03143a18u;
constexpr u32 kGetActorInfoDeleteDistAddr = 0x03148228u;
constexpr u32 kCheckActorTagAddr = 0x03394870u;
constexpr u32 kParseParamStringAddr = 0x03420f1cu;
constexpr u32 kGetUMiiModelCountAddr = 0x03443da0u;
constexpr u32 kGetUMiiModelPathAddr = 0x03445868u;
constexpr u32 kConstructModelUnitSlotAddr = 0x034ebc10u;
constexpr u32 kReleaseModelUnitSlotAddr = 0x034ebca0u;
constexpr u32 kIsSpecialModelEnabledAddr = 0x034edfa0u;
constexpr u32 kConstructShapeQueryAddr = 0x0367104cu;
constexpr u32 kCheckResourceFlagAddr = 0x0371e578u;
constexpr u32 kRaiseActorEventAddr = 0x037978e4u;
constexpr u32 kGetActorClassNameAddr = 0x03798bf0u;
constexpr u32 kHasUMiiFlagAddr = 0x03798bfcu;
constexpr u32 kClearActorEventAddr = 0x03799cd4u;
constexpr u32 kGetActorLinkParamObjAddr = 0x037a15acu;
constexpr u32 kNeedsAttentionNameAddr = 0x037a15d8u;
constexpr u32 kHasSpecialModelArchiveAddr = 0x037a25dcu;
constexpr u32 kInitActorComponent400Addr = 0x037a83ccu;
constexpr u32 kEnsureActorComponentAAddr = 0x037a86a8u;
constexpr u32 kEnsureActorComponentBAddr = 0x037a8768u;
constexpr u32 kGetSpecialModelArchiveAddr = 0x037aaca0u;
constexpr u32 kDestroyTrivialObjectAddr = 0x037b37e8u;
constexpr u32 kSetActorFlagBitAddr = 0x037b3948u;
constexpr u32 kConstructSafeStringAddr = 0x037b3974u;
constexpr u32 kGetSafeStringLenAddr = 0x037b39c4u;
constexpr u32 kIsSafeStringEmptyAddr = 0x037b3a54u;
constexpr u32 kConstructBufferedSafeStringAddr = 0x037b3a74u;
constexpr u32 kCopySafeStringAddr = 0x037b3b24u;
constexpr u32 kConstructFixedStr16Addr = 0x037b3ee8u;
constexpr u32 kGetMapObjTraverseDistAddr = 0x037c684cu;
constexpr u32 kGetMapObjLodDist1Addr = 0x037c692cu;
constexpr u32 kGetMapObjLodDist2Addr = 0x037c6964u;
constexpr u32 kConstructModelResHandleAddr = 0x037dda70u;
constexpr u32 kDestroyLoadArgAddr = 0x037e5be8u;
constexpr u32 kConstructLoadArgAddr = 0x037e5bfcu;
constexpr u32 kLoadModelResourceAddr = 0x037e6210u;
constexpr u32 kGetActorLodDistancesAddr = 0x03858aa4u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;

constexpr u32 kModelSlotNewTagAddr = 0x10319f84u;
constexpr u32 kFixedStr64VtblAddr = 0x1031a0b0u;

constexpr u32 kFloatOneAddr = 0x1031a790u;
constexpr u32 kLodMarginTwoAddr = 0x1031a938u;
constexpr u32 kLodMarginTenAddr = 0x1031aa44u;

constexpr u32 kStrLinkTagAddr = 0x1031aa48u;
constexpr u32 kStrClassFlag1ExcludeBAddr = 0x1031aa50u;
constexpr u32 kStrArmorAddr = 0x1031aa58u;
constexpr u32 kStrCameraAddr = 0x1031aa60u;
constexpr u32 kStrPlayerAddr = 0x1031aa68u;
constexpr u32 kStrAreaManagementForPlayerAddr = 0x1031aa70u;
constexpr u32 kStrNpcTripMasterPrefixAddr = 0x1031aa88u;
constexpr u32 kStrActorFlagSkipSubBAddr = 0x1031aa98u;
constexpr u32 kStrChangeAttentionTypeAddr = 0x1031aaa4u;
constexpr u32 kStrClassFlag1cAAddr = 0x1031aab8u;
constexpr u32 kStrGameRomPlayerAddr = 0x1031aac8u;
constexpr u32 kStrActorFlagSkipExactEAddr = 0x1031aad8u;
constexpr u32 kStrActorFlagSkipExactFAddr = 0x1031aaecu;
constexpr u32 kStrNpcZoraGoron001Addr = 0x1031ab00u;
constexpr u32 kStrClassFlag17BAddr = 0x1031ab14u;
constexpr u32 kStrClassFlag17CAddr = 0x1031ab20u;
constexpr u32 kStrClassFlag17SubAddr = 0x1031ab2cu;
constexpr u32 kStrEditCameraAddr = 0x1031ab3cu;
constexpr u32 kStrActorFlagSkipSubAAddr = 0x1031ab48u;
constexpr u32 kStrWeaponSword500Addr = 0x1031ab58u;
constexpr u32 kStrActorFlagSkipExactBAddr = 0x1031ab6cu;
constexpr u32 kStrActorFlagSkipExactCAddr = 0x1031ab7cu;
constexpr u32 kStrActorFlagSkipExactDAddr = 0x1031ab8cu;
constexpr u32 kStrNpcOasisGoron001Addr = 0x1031ab9cu;
constexpr u32 kStrUMiiCommonFaceAddr = 0x1031abd0u;
constexpr u32 kStrModelPathFmtAddr = 0x1031abe4u;
constexpr u32 kStrModelSpecialNeedleAddr = 0x1031abf4u;
constexpr u32 kStrUMiiFaceSubBAddr = 0x1031ac00u;

constexpr u32 kHeapMgrGlobalAddr = 0x1046c8b0u;
constexpr u32 kAttachMgrGlobalAddr = 0x1046f694u;
constexpr u32 kSpecialModelMgrGlobalAddr = 0x1046ff74u;
constexpr u32 kResourceMgrGlobalAddr = 0x1047c184u;
constexpr u32 kActorCfgGlobalAddr = 0x1047c318u;
constexpr u32 kMetricMgrGlobalAddr = 0x1047c728u;
constexpr u32 kSpecialModelNameGlobalAddr = 0x1057f428u;
constexpr u32 kUMiiFaceArchiveGlobalAddr = 0x1057f45cu;
constexpr u32 kUMiiSlot1ArchiveGlobalAddr = 0x1057f46cu;

constexpr s32 kMaxSafeStringLen = 0x80000;

struct SafeStringRaw {
    botw::gptr<u8> cstr;
    botw::be<u32> vtbl;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);
BOTW_CHECK_OFFSET(SafeStringRaw, vtbl, 0x04);

template <std::size_t N> struct FixedSafeStringRaw {
    botw::gptr<u8> cstr;
    botw::be<u32> vtbl;
    botw::be<s32> bufSize;
    std::array<u8, N> buf;
};

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u8* readGuestPtr(u32 addr) {
    const u32 target = readGuestU32(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

inline u8* guestAddrToPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u32 toGuestAddr(const void* ptr) { return botw::host_to_guest(ptr); }

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline s8 readS8(const u8* ptr) { return static_cast<s8>(*ptr); }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    const u32 target = readU32(ptr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<botw::be<u32>*>(ptr) = val; }

inline void writeF32(u8* ptr, f32 val) { *reinterpret_cast<botw::be<f32>*>(ptr) = val; }

inline void writePtr(u8* ptr, const void* val) { writeU32(ptr, toGuestAddr(val)); }

template <typename Ret, typename... Args> inline Ret callGuest(u32 addr, Args&&... args) {
    return botw::abi::call<Ret>(addr, std::forward<Args>(args)...);
}

template <typename Ret, typename... Args>
inline Ret vcallGuest(u8* obj, u32 vtblOff, u32 slotOff, Args&&... args) {
    u8* vtbl = readPtr(addOffset(obj, vtblOff));
    const u32 fnAddr = readU32(addOffset(vtbl, slotOff));
    return botw::abi::call<Ret>(fnAddr, obj, std::forward<Args>(args)...);
}

inline f32 fselFloat(f32 cond, f32 ifGeZero, f32 ifLtOrNan) {
    return (cond >= 0.0f) ? ifGeZero : ifLtOrNan;
}

inline s32 calcSafeStringLength(const u8* str, u8 nullChar) {
    s32 len = 0;
    while (str[len] != nullChar) {
        ++len;
        if (len > kMaxSafeStringLen) {
            return 0;
        }
    }
    return len;
}

inline bool safeStringEqualsObj(u8* lhsObj, u8* rhsObj, u8 nullChar) {
    vcallGuest<void>(lhsObj, 0x04u, 0x1cu);
    vcallGuest<void>(lhsObj, 0x04u, 0x1cu);
    u8* lhsPtr = readPtr(lhsObj);
    vcallGuest<void>(rhsObj, 0x04u, 0x1cu);
    u8* rhsPtr = readPtr(rhsObj);
    if (lhsPtr == rhsPtr) {
        return true;
    }

    const u8* curLhs = readPtr(lhsObj);
    const u8* curRhs = rhsPtr;
    for (s32 i = 0; i <= kMaxSafeStringLen; ++i) {
        const u8 chL = curLhs[i];
        const u8 chR = curRhs[i];
        if (chL != chR) {
            return false;
        }
        if (chL == nullChar) {
            return true;
        }
    }
    return false;
}

inline bool safeStringEqualsLiteralWithNull(u8* lhsObj, u32 rhsStrAddr, u8 nullChar) {
    botw::GuestLocal<SafeStringRaw> rhs;
    rhs->cstr = guestAddrToPtr(rhsStrAddr);
    rhs->vtbl = kSafeStringVtblAddr;
    return safeStringEqualsObj(lhsObj, reinterpret_cast<u8*>(rhs.ptr()), nullChar);
}

inline bool safeStringContainsObj(u8* hayObj, u8* needleObj, u8 nullChar) {
    vcallGuest<void>(hayObj, 0x04u, 0x1cu);
    const s32 hayLen = calcSafeStringLength(readPtr(hayObj), nullChar);

    vcallGuest<void>(needleObj, 0x04u, 0x1cu);
    const s32 needleLen = calcSafeStringLength(readPtr(needleObj), nullChar);

    const s32 maxPos = hayLen - needleLen;
    if (maxPos < 0) {
        return false;
    }

    const u32 safeStrAssureFn = readGuestU32(kSafeStringVtblAddr + 0x1cu);
    for (s32 pos = 0; pos <= maxPos; ++pos) {
        botw::GuestLocal<SafeStringRaw> sub;
        sub->cstr = addOffset(readPtr(hayObj), static_cast<u32>(pos));
        sub->vtbl = kSafeStringVtblAddr;
        u8* subPtr = reinterpret_cast<u8*>(sub.ptr());

        callGuest<void>(safeStrAssureFn, subPtr);
        vcallGuest<void>(subPtr, 0x04u, 0x1cu);
        u8* subCstr = readPtr(subPtr);
        vcallGuest<void>(needleObj, 0x04u, 0x1cu);
        u8* needleCstr = readPtr(needleObj);

        if (subCstr == needleCstr || needleLen <= 0) {
            return true;
        }

        const u8* curSub = readPtr(subPtr);
        const u8* curNeedle = needleCstr;
        s32 rem = needleLen;
        while (*curSub == *curNeedle) {
            if (*curSub == nullChar) {
                return true;
            }
            --rem;
            if (rem == 0) {
                return true;
            }
            ++curSub;
            ++curNeedle;
        }
    }
    return false;
}

inline bool safeStringContainsLiteral(u8* hayObj, u32 needleStrAddr, u8 nullChar) {
    botw::GuestLocal<SafeStringRaw> needle;
    needle->cstr = guestAddrToPtr(needleStrAddr);
    needle->vtbl = kSafeStringVtblAddr;
    return safeStringContainsObj(hayObj, reinterpret_cast<u8*>(needle.ptr()), nullChar);
}

inline void initEmptyFixedStr64(FixedSafeStringRaw<64>* str, u8 nullChar) {
    str->cstr = str->buf.data();
    str->vtbl = kBufferedSafeStringVtblAddr;
    str->bufSize = 64;
    callGuest<void>(kAssureTerminationAddr, reinterpret_cast<u8*>(str));
    *static_cast<u8*>(str->cstr) = nullChar;
    str->vtbl = kFixedStr64VtblAddr;
}

inline void storeLodDistancesSq(u8* actor, f32 d0, f32 d1, f32 d2) {
    const f32 sq1 = d1 * d1;
    const f32 cur284 = readF32(addOffset(actor, 0x284u));
    const f32 diff1 = sq1 - cur284;
    const f32 sq2 = d2 * d2;
    const f32 new284 = fselFloat(diff1, sq1, cur284);
    const f32 sq0 = d0 * d0;
    const f32 diff2 = sq2 - new284;
    writeF32(addOffset(actor, 0x280u), sq0);
    const f32 new288 = fselFloat(diff2, sq2, new284);
    writeF32(addOffset(actor, 0x284u), new284);
    writeF32(addOffset(actor, 0x288u), new288);
}

} // namespace detail_unit037b2e5c_part3
#endif

namespace ksys {

u32 initActorLodAndFlags037a9394(u8* actor, u8* heap, u8* createData, u32 flags) {
#if !BOTW_GUEST_LAYOUT
    (void)actor;
    (void)heap;
    (void)createData;
    (void)flags;
    return 0u;
#else
    using namespace detail_unit037b2e5c_part3;

    u8* mapObj = readPtr(addOffset(actor, 0x4fcu));
    if (mapObj == nullptr) {
        const f32 scaleOne = readGuestF32(kFloatOneAddr);
        const f32 d0 =
            callGuest<f32>(kGetActorInfoTraverseDistAddr, addOffset(actor, 0x04u), scaleOne);
        const f32 marginTen = readGuestF32(kLodMarginTenAddr);
        const f32 d1 = d0 + marginTen;
        const f32 d2Base =
            callGuest<f32>(kGetActorInfoDeleteDistAddr, addOffset(actor, 0x04u), scaleOne);
        const f32 d2 = d2Base + marginTen;
        storeLodDistancesSq(actor, d0, d1, d2);
    } else if (((readU32(mapObj) >> 2) & 1u) != 0u) {
        const f32 d0 = callGuest<f32>(kGetMapObjDistAddr, mapObj, 0u, 0u);
        const f32 d1 = callGuest<f32>(kGetMapObjLodDist1Addr, readGuestPtr(kActorCfgGlobalAddr),
                                      readPtr(addOffset(actor, 0x4fcu)));
        const f32 d2 = callGuest<f32>(kGetMapObjLodDist2Addr, readGuestPtr(kActorCfgGlobalAddr),
                                      readPtr(addOffset(actor, 0x4fcu)));
        storeLodDistancesSq(actor, d0, d1, d2);
    } else {
        const f32 d0 =
            callGuest<f32>(kGetMapObjTraverseDistAddr, readGuestPtr(kActorCfgGlobalAddr), mapObj);
        const f32 d1 = d0 + readGuestF32(kLodMarginTwoAddr);
        const f32 extra =
            callGuest<f32>(kGetMapObjLodMarginAddr, readPtr(addOffset(actor, 0x4fcu)));
        const f32 d2 = d1 + extra;
        storeLodDistancesSq(actor, d0, d1, d2);
    }

    u8* metricMgr = readGuestPtr(kMetricMgrGlobalAddr);
    if (metricMgr != nullptr) {
        callGuest<void>(kGetActorLodDistancesAddr, metricMgr, actor, addOffset(actor, 0x280u),
                        addOffset(actor, 0x284u), addOffset(actor, 0x288u));
    }

    u8* className = callGuest<u8*>(kGetActorClassNameAddr, actor);
    const u8 nullChar = readGuestU8(kNullCharAddr);

    if (safeStringEqualsLiteralWithNull(className, kStrLinkTagAddr, nullChar) ||
        safeStringEqualsLiteralWithNull(className, kStrClassFlag17BAddr, nullChar) ||
        safeStringEqualsLiteralWithNull(className, kStrClassFlag17CAddr, nullChar) ||
        safeStringContainsLiteral(className, kStrClassFlag17SubAddr, nullChar)) {
        callGuest<void>(kRaiseActorEventAddr, actor, 0x17u);
    } else if (safeStringEqualsLiteralWithNull(className, kStrCameraAddr, nullChar) ||
               safeStringEqualsLiteralWithNull(className, kStrEditCameraAddr, nullChar)) {
        callGuest<void>(kRaiseActorEventAddr, actor, 0x1du);
    }

    if (safeStringEqualsLiteralWithNull(className, kStrClassFlag1cAAddr, nullChar) ||
        safeStringEqualsLiteralWithNull(className, kStrAreaManagementForPlayerAddr, nullChar)) {
        callGuest<void>(kRaiseActorEventAddr, actor, 0x1cu);
    }

    if (readPtr(addOffset(actor, 0x444u)) == nullptr) {
        u8* queryObj = callGuest<u8*>(kOperatorNewAlignedAddr, 0x6cu, heap, 4u);
        if (queryObj != nullptr) {
            queryObj = callGuest<u8*>(kConstructShapeQueryAddr, queryObj);
        }
        writePtr(addOffset(actor, 0x444u), queryObj);
        if (queryObj == nullptr) {
            return 0u;
        }
    }

    if ((flags & 0x400u) != 0u && callGuest<u32>(kInitActorComponent400Addr, actor, heap) == 0u) {
        return 0u;
    }
    if (callGuest<u32>(kEnsureActorComponentAAddr, actor, heap) == 0u) {
        return 0u;
    }
    if (callGuest<u32>(kEnsureActorComponentBAddr, actor, heap) == 0u) {
        return 0u;
    }

    if (!safeStringEqualsLiteralWithNull(className, kStrPlayerAddr, nullChar) &&
        !safeStringEqualsLiteralWithNull(className, kStrClassFlag1ExcludeBAddr, nullChar) &&
        callGuest<u32>(kCheckActorTagAddr, actor, 0xb54a7a34u) == 0u) {
        callGuest<void>(kRaiseActorEventAddr, actor, 1u);
    }

    if (callGuest<u32>(kCheckActorTagAddr, actor, 0xe91ea5f6u) != 0u) {
        callGuest<void>(kRaiseActorEventAddr, actor, 4u);
    }
    if (callGuest<u32>(kCheckActorTagAddr, actor, 0xc5b7c123u) != 0u) {
        callGuest<void>(kRaiseActorEventAddr, actor, 0x1cu);
    }
    if (callGuest<u32>(kCheckActorTagAddr, actor, 0xc28d054eu) != 0u) {
        callGuest<void>(kRaiseActorEventAddr, actor, 0x20u);
    }

    u8* actorName = addOffset(actor, 0x04u);
    const bool skipArmorFlag =
        safeStringEqualsLiteralWithNull(actorName, kStrGameRomPlayerAddr, nullChar) ||
        safeStringContainsLiteral(actorName, kStrActorFlagSkipSubAAddr, nullChar) ||
        safeStringContainsLiteral(actorName, kStrActorFlagSkipSubBAddr, nullChar) ||
        safeStringEqualsLiteralWithNull(actorName, kStrWeaponSword500Addr, nullChar) ||
        safeStringEqualsLiteralWithNull(actorName, kStrActorFlagSkipExactBAddr, nullChar) ||
        safeStringEqualsLiteralWithNull(actorName, kStrActorFlagSkipExactCAddr, nullChar) ||
        safeStringEqualsLiteralWithNull(actorName, kStrActorFlagSkipExactDAddr, nullChar) ||
        safeStringEqualsLiteralWithNull(actorName, kStrActorFlagSkipExactEAddr, nullChar) ||
        safeStringEqualsLiteralWithNull(actorName, kStrActorFlagSkipExactFAddr, nullChar) ||
        safeStringEqualsLiteralWithNull(actorName, kStrNpcOasisGoron001Addr, nullChar) ||
        safeStringEqualsLiteralWithNull(actorName, kStrNpcZoraGoron001Addr, nullChar) ||
        safeStringContainsLiteral(actorName, kStrNpcTripMasterPrefixAddr, nullChar);

    if (!skipArmorFlag) {
        botw::GuestLocal<SafeStringRaw> armorNeedle;
        armorNeedle->cstr = guestAddrToPtr(kStrArmorAddr);
        armorNeedle->vtbl = kSafeStringVtblAddr;

        u8* cls2 = callGuest<u8*>(kGetActorClassNameAddr, actor);
        const bool isArmor =
            safeStringContainsObj(cls2, reinterpret_cast<u8*>(armorNeedle.ptr()), nullChar);
        callGuest<void>(kDestroyTrivialObjectAddr, reinterpret_cast<u8*>(armorNeedle.ptr()), 2u);
        callGuest<void>(kSetActorFlagBitAddr, addOffset(actor, 0x364u), isArmor ? 11u : 12u, 1u);
    }

    if (callGuest<u32>(kNeedsAttentionNameAddr, actor, createData) == 0u) {
        return 1u;
    }

    u8* linkParam = callGuest<u8*>(kGetActorLinkParamObjAddr, actor, 19u);
    u8* attnObj = callGuest<u8*>(kOperatorNewAlignedAddr, 0x20u, heap, 4u);
    if (attnObj != nullptr) {
        callGuest<void>(kConstructFixedStr16Addr, addOffset(attnObj, 4u));
    }
    writePtr(addOffset(actor, 0x3ccu), attnObj);
    if (attnObj == nullptr) {
        return 0u;
    }

    if (callGuest<u32>(kIsSafeStringEmptyAddr, addOffset(createData, 8u)) != 0u) {
        writeU32(attnObj, 0u);
    } else {
        const u32 bufLen = callGuest<u32>(kGetSafeStringLenAddr, addOffset(createData, 8u)) + 1u;
        u8* charBuf = callGuest<u8*>(kOperatorNewArrayAlignedAddr, bufLen, heap, 4u);
        if (charBuf == nullptr) {
            return 0u;
        }
        u8* strObj = callGuest<u8*>(kOperatorNewAlignedAddr, 0x0cu, heap, 4u);
        if (strObj != nullptr) {
            strObj = callGuest<u8*>(kConstructBufferedSafeStringAddr, strObj, charBuf, bufLen);
        }
        writePtr(readPtr(addOffset(actor, 0x3ccu)), strObj);
        if (strObj == nullptr) {
            return 0u;
        }
        callGuest<void>(kCopySafeStringAddr, readPtr(readPtr(addOffset(actor, 0x3ccu))),
                        addOffset(createData, 8u), 0xffffffffu);
    }

    if (linkParam != nullptr) {
        botw::GuestLocal<botw::be<u32>> outAttnCstr;
        *outAttnCstr = 0u;
        botw::GuestLocal<SafeStringRaw> keyStr;
        u8* keyObj = callGuest<u8*>(kConstructSafeStringAddr, reinterpret_cast<u8*>(keyStr.ptr()),
                                    kStrChangeAttentionTypeAddr, 0u);
        const u32 found = callGuest<u32>(kParseParamStringAddr, addOffset(linkParam, 8u),
                                         reinterpret_cast<u8*>(outAttnCstr.ptr()), keyObj);
        callGuest<void>(kDestroyTrivialObjectAddr, reinterpret_cast<u8*>(keyStr.ptr()), 2u);
        if (found != 0u) {
            botw::GuestLocal<SafeStringRaw> valStr;
            u8* valObj =
                callGuest<u8*>(kConstructSafeStringAddr, reinterpret_cast<u8*>(valStr.ptr()),
                               static_cast<u32>(*outAttnCstr), 0u);
            callGuest<void>(kCopySafeStringAddr, addOffset(readPtr(addOffset(actor, 0x3ccu)), 4u),
                            valObj, 0xffffffffu);
            callGuest<void>(kDestroyTrivialObjectAddr, reinterpret_cast<u8*>(valStr.ptr()), 2u);
        }
    }

    return 1u;
#endif
}

u32 loadActorModelResources037aacc0(u8* actor, u32 modelListRes, u8* modelInfo, u8* heap,
                                    u8* outFlag, u32 param6) {
#if !BOTW_GUEST_LAYOUT
    (void)actor;
    (void)modelListRes;
    (void)modelInfo;
    (void)heap;
    (void)outFlag;
    (void)param6;
    return 0u;
#else
    using namespace detail_unit037b2e5c_part3;

    writeU8(addOffset(actor, 0x428u), 0u);
    const u32 isUMii = callGuest<u32>(kHasUMiiFlagAddr, actor);
    u8* resData = readPtr(addOffset(readPtr(addOffset(actor, 0x39cu)), 0x70u));
    u8 useDefaultUMiiSlots = 0u;
    const s32 extraCount = readS32(addOffset(resData, 0x254u));

    if (isUMii != 0u) {
        u8* umii = readPtr(addOffset(actor, 0x528u));
        if (readU32(addOffset(umii, 0x240u)) == 0u) {
            writeU32(addOffset(actor, 0x534u), readU32(addOffset(umii, 0x700u)));
            u8* umiiReload = readPtr(addOffset(actor, 0x528u));
            writeU8(addOffset(actor, 0x429u), 14u);
            useDefaultUMiiSlots = 1u;
            writeU32(addOffset(actor, 0x538u), readU32(addOffset(umiiReload, 0x628u)));
        } else {
            u32 count = callGuest<u32>(kGetUMiiModelCountAddr, addOffset(umii, 0x240u));
            if (count >= 0x80u) {
                count = 0x7fu;
            }
            writeU8(addOffset(actor, 0x429u), static_cast<u8>(count));
        }
    } else {
        s32 countSigned = readS32(addOffset(modelInfo, 0x48u));
        if (countSigned > 1) {
            countSigned = 1;
        }
        u32 count = static_cast<u32>(countSigned);
        if (count >= 0x80u) {
            count = 0x7fu;
        }
        writeU8(addOffset(actor, 0x429u), static_cast<u8>(count));
    }

    botw::GuestLocal<std::array<u8, 0x50>> loadArg;
    u8* loadArgPtr = loadArg->data();
    callGuest<void>(kConstructLoadArgAddr, loadArgPtr);
    writeU32(addOffset(loadArgPtr, 0x04u), param6);
    callGuest<void>(kSafeStringAssignAddr, addOffset(loadArgPtr, 0x08u), addOffset(actor, 0x04u));
    writeU8(loadArgPtr, 1u);

    auto failReturn = [&]() -> u32 {
        callGuest<void>(kDestroyLoadArgAddr, loadArgPtr, 0u);
        return 0u;
    };

    u8* arr424 = readPtr(addOffset(actor, 0x424u));
    if (arr424 != nullptr) {
        s32 curCount = readS32(addOffset(actor, 0x420u));
        for (s32 i = 0; i < curCount; ++i) {
            u8* elem = addOffset(arr424, static_cast<u32>(i) * 0x30u);
            vcallGuest<void>(elem, 0x2cu, 0x1cu, 2u);
            curCount = readS32(addOffset(actor, 0x420u));
            arr424 = readPtr(addOffset(actor, 0x424u));
        }
        u8* curHeap = callGuest<u8*>(kHeapMgrFindContainingHeapAddr,
                                     readGuestPtr(kHeapMgrGlobalAddr), arr424);
        vcallGuest<void>(curHeap, 0x0cu, 0x3cu, readPtr(addOffset(actor, 0x424u)));
        writeU32(addOffset(actor, 0x420u), 0u);
        writeU32(addOffset(actor, 0x424u), 0u);
    }

    const s32 totalCount = static_cast<s32>(readS8(addOffset(actor, 0x429u))) + extraCount;
    if (totalCount <= 0) {
        return failReturn();
    }

    u8* allocHeap = heap;
    if (allocHeap == nullptr) {
        allocHeap = callGuest<u8*>(kHeapMgrGetCurrentHeapAddr, readGuestPtr(kHeapMgrGlobalAddr));
    }
    u8* newArr424 =
        vcallGuest<u8*>(allocHeap, 0x0cu, 0x34u, static_cast<u32>(totalCount * 0x30), 4u);
    if (newArr424 == nullptr) {
        return failReturn();
    }

    const u32 newArr424Base = toGuestAddr(newArr424);
    for (s32 i = 0; i < totalCount; ++i) {
        const u32 elemAddr = newArr424Base + static_cast<u32>(i) * 0x30u;
        if (elemAddr != 0u) {
            callGuest<void>(kConstructModelResHandleAddr, guestAddrToPtr(elemAddr));
        }
    }
    writePtr(addOffset(actor, 0x424u), newArr424);
    writeU32(addOffset(actor, 0x420u), static_cast<u32>(totalCount));

    u8* arr41c = readPtr(addOffset(actor, 0x41cu));
    const u32 oldCount418 = readU32(addOffset(actor, 0x418u));
    const u32 arr41cStart = toGuestAddr(arr41c);
    const u32 arr41cEnd = arr41cStart + (oldCount418 << 2);
    if (arr41cStart != arr41cEnd) {
        for (u32 curAddr = arr41cStart; curAddr != arr41cEnd; curAddr += 4u) {
            u8* slotPtr = guestAddrToPtr(curAddr);
            callGuest<void>(kReleaseModelUnitSlotAddr, readPtr(slotPtr));
            u8* entry = readPtr(slotPtr);
            if (entry != nullptr) {
                vcallGuest<void>(entry, 0x18u, 0x0cu, 3u);
            }
            writeU32(slotPtr, 0u);
        }
        arr41c = readPtr(addOffset(actor, 0x41cu));
    }
    if (arr41c != nullptr) {
        u8* curHeap = callGuest<u8*>(kHeapMgrFindContainingHeapAddr,
                                     readGuestPtr(kHeapMgrGlobalAddr), arr41c);
        vcallGuest<void>(curHeap, 0x0cu, 0x3cu, readPtr(addOffset(actor, 0x41cu)));
        writeU32(addOffset(actor, 0x418u), 0u);
        writeU32(addOffset(actor, 0x41cu), 0u);
    }

    const s32 count420 = readS32(addOffset(actor, 0x420u));
    if (count420 <= 0) {
        return failReturn();
    }

    u8* allocHeap2 = heap;
    if (allocHeap2 == nullptr) {
        allocHeap2 = callGuest<u8*>(kHeapMgrGetCurrentHeapAddr, readGuestPtr(kHeapMgrGlobalAddr));
    }
    u8* newArr41c = vcallGuest<u8*>(allocHeap2, 0x0cu, 0x34u, static_cast<u32>(count420) << 2, 4u);
    if (newArr41c == nullptr) {
        return failReturn();
    }

    writePtr(addOffset(actor, 0x41cu), newArr41c);
    writeU32(addOffset(actor, 0x418u), static_cast<u32>(count420));

    const u32 curCount418 = readU32(addOffset(actor, 0x418u));
    const u32 newArr41cStart = toGuestAddr(newArr41c);
    const u32 newArr41cEnd = newArr41cStart + (curCount418 << 2);
    for (u32 curAddr = newArr41cStart; curAddr != newArr41cEnd; curAddr += 4u) {
        u8* obj = callGuest<u8*>(kOperatorNewWithTagAddr, 0x1cu, heap,
                                 guestAddrToPtr(kModelSlotNewTagAddr));
        if (obj != nullptr) {
            obj = callGuest<u8*>(kConstructModelUnitSlotAddr, obj);
        }
        writePtr(guestAddrToPtr(curAddr), obj);
    }

    botw::GuestLocal<botw::be<s32>> primaryIdx;
    *primaryIdx = 0;
    botw::GuestLocal<FixedSafeStringRaw<64>> pathStr;
    u8* pathStrPtr = reinterpret_cast<u8*>(pathStr.ptr());

    if (static_cast<s32>(readS8(addOffset(actor, 0x429u))) > 0) {
        const u8 nullChar = readGuestU8(kNullCharAddr);
        do {
            initEmptyFixedStr64(pathStr.ptr(), nullChar);
            if (isUMii != 0u) {
                callGuest<void>(kGetUMiiModelPathAddr, pathStrPtr,
                                reinterpret_cast<u8*>(primaryIdx.ptr()),
                                readPtr(addOffset(actor, 0x528u)));
                if (useDefaultUMiiSlots != 0u) {
                    const s32 curIdx = static_cast<s32>(*primaryIdx);
                    if (curIdx == 1) {
                        writeU32(addOffset(loadArgPtr, 0x44u), kUMiiSlot1ArchiveGlobalAddr);
                    } else if (curIdx == 10) {
                        writeU32(addOffset(loadArgPtr, 0x44u),
                                 readGuestU32(kAttachMgrGlobalAddr) + 0x14u);
                    } else if (readU32(addOffset(loadArgPtr, 0x44u)) != 0u) {
                        writeU32(addOffset(loadArgPtr, 0x44u), 0u);
                    }
                }
            } else {
                if (static_cast<s32>(*primaryIdx) == 0 &&
                    callGuest<u32>(kHasSpecialModelArchiveAddr, actor, modelListRes) != 0u) {
                    writeU32(addOffset(loadArgPtr, 0x44u),
                             callGuest<u32>(kGetSpecialModelArchiveAddr));
                }
                callGuest<void>(kBufferedSafeStringFormatAddr, pathStrPtr,
                                guestAddrToPtr(kStrModelPathFmtAddr),
                                readU32(addOffset(modelInfo, 0x44u)));
            }

            if (readU8(static_cast<u8*>(pathStr->cstr)) != nullChar) {
                const bool matchedNeedle =
                    safeStringContainsLiteral(pathStrPtr, kStrModelSpecialNeedleAddr, nullChar);
                if (readU8(outFlag) == 0u) {
                    writeU8(addOffset(loadArgPtr, 0x16u), matchedNeedle ? 1u : 0u);
                    if (callGuest<u32>(kCheckResourceFlagAddr, readGuestPtr(kResourceMgrGlobalAddr),
                                       pathStrPtr) != 0u) {
                        writeU8(outFlag, 1u);
                    }
                }
                writeU8(addOffset(loadArgPtr, 0x16u), 1u);
                botw::GuestLocal<botw::be<u32>> modeLocal;
                *modeLocal = 7u;
                const s32 slotIdx = static_cast<s32>(readS8(addOffset(actor, 0x428u)));
                u8* slot = readPtr(addOffset(actor, 0x424u));
                if (static_cast<u32>(slotIdx) < readU32(addOffset(actor, 0x420u))) {
                    slot = addOffset(slot, static_cast<u32>(slotIdx) * 0x30u);
                }
                if (callGuest<u32>(kLoadModelResourceAddr, slot, pathStrPtr, loadArgPtr,
                                   reinterpret_cast<u8*>(modeLocal.ptr())) == 0u) {
                    return failReturn();
                }
            }

            writeU8(addOffset(actor, 0x428u),
                    static_cast<u8>(readU8(addOffset(actor, 0x428u)) + 1u));
            *primaryIdx = static_cast<s32>(*primaryIdx) + 1;
        } while (static_cast<s32>(*primaryIdx) <
                 static_cast<s32>(readS8(addOffset(actor, 0x429u))));
    }

    writeU32(addOffset(loadArgPtr, 0x30u), 0u);
    callGuest<void>(kClearActorEventAddr, actor, 0x37u);

    s32 extraIdx = extraCount - 1;
    if (extraIdx >= 0) {
        const u8 nullChar = readGuestU8(kNullCharAddr);
        u8* specialModelNameObj = guestAddrToPtr(kSpecialModelNameGlobalAddr);
        do {
            const u32 entryCap = readU32(addOffset(resData, 0x254u));
            u8* entryBase = readPtr(addOffset(resData, 0x258u));
            u8* entry = (static_cast<u32>(extraIdx) < entryCap)
                            ? addOffset(entryBase, static_cast<u32>(extraIdx) * 0x54u)
                            : entryBase;
            vcallGuest<void>(addOffset(entry, 0x0cu), 0x04u, 0x1cu);
            u8* entryCstr = readPtr(addOffset(entry, 0x0cu));

            botw::GuestLocal<SafeStringRaw> entryStr;
            entryStr->cstr = entryCstr;
            entryStr->vtbl = kSafeStringVtblAddr;
            u8* entryStrPtr = reinterpret_cast<u8*>(entryStr.ptr());

            if (readU8(entryCstr) != nullChar) {
                if (safeStringEqualsObj(specialModelNameObj, entryStrPtr, nullChar) &&
                    callGuest<u32>(kIsSpecialModelEnabledAddr,
                                   readGuestPtr(kSpecialModelMgrGlobalAddr)) != 0u) {
                    callGuest<void>(kRaiseActorEventAddr, actor, 0x37u);
                } else {
                    initEmptyFixedStr64(pathStr.ptr(), nullChar);
                    vcallGuest<void>(entryStrPtr, 0x04u, 0x1cu);
                    callGuest<void>(kBufferedSafeStringFormatAddr, pathStrPtr,
                                    guestAddrToPtr(kStrModelPathFmtAddr), readU32(entryStrPtr));

                    if (isUMii != 0u) {
                        const bool isUMiiFace =
                            safeStringContainsLiteral(entryStrPtr, kStrUMiiCommonFaceAddr,
                                                      nullChar) &&
                            safeStringContainsLiteral(entryStrPtr, kStrUMiiFaceSubBAddr, nullChar);
                        if (isUMiiFace) {
                            writeU32(addOffset(loadArgPtr, 0x44u), kUMiiFaceArchiveGlobalAddr);
                        } else if (readU32(addOffset(loadArgPtr, 0x44u)) != 0u) {
                            writeU32(addOffset(loadArgPtr, 0x44u), 0u);
                        }
                    } else if (readU32(addOffset(loadArgPtr, 0x44u)) != 0u) {
                        writeU32(addOffset(loadArgPtr, 0x44u), 0u);
                    }

                    if (readU8(outFlag) == 0u &&
                        callGuest<u32>(kCheckResourceFlagAddr, readGuestPtr(kResourceMgrGlobalAddr),
                                       pathStrPtr) != 0u) {
                        writeU8(outFlag, 1u);
                    }

                    botw::GuestLocal<botw::be<u32>> modeLocal;
                    *modeLocal = 7u;
                    const s32 slotIdx = static_cast<s32>(readS8(addOffset(actor, 0x428u)));
                    u8* slot = readPtr(addOffset(actor, 0x424u));
                    if (static_cast<u32>(slotIdx) < readU32(addOffset(actor, 0x420u))) {
                        slot = addOffset(slot, static_cast<u32>(slotIdx) * 0x30u);
                    }
                    if (callGuest<u32>(kLoadModelResourceAddr, slot, pathStrPtr, loadArgPtr,
                                       reinterpret_cast<u8*>(modeLocal.ptr())) == 0u) {
                        return failReturn();
                    }
                    writeU8(addOffset(actor, 0x428u),
                            static_cast<u8>(readU8(addOffset(actor, 0x428u)) + 1u));
                }
            }
            --extraIdx;
        } while (extraIdx >= 0);
    }

    callGuest<void>(kDestroyLoadArgAddr, loadArgPtr, 0u);
    return 1u;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x037a9394, &ksys::initActorLodAndFlags037a9394);
BOTW_EXPORT(0x037aacc0, &ksys::loadActorModelResources037aacc0);
