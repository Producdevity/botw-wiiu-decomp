#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_unit037b2e5c_part2 {

constexpr u32 kApproachFloatAddr = 0x02034490u;
constexpr u32 kOperatorNewAlignedAddr = 0x0308e5a0u;
constexpr u32 kSafeStringAssignAddr = 0x030b0cb8u;
constexpr u32 kAssureTerminationAddr = 0x030b0fbcu;
constexpr u32 kCheckPosInAreaAddr = 0x030f5258u;
constexpr u32 kCheckVisSphereExAddr = 0x030fcc58u;
constexpr u32 kGetActorDistAAddr = 0x03137f38u;
constexpr u32 kGetSub4fcPosAddr = 0x03138038u;
constexpr u32 kCheckVerticalRangeAddr = 0x0313a788u;
constexpr u32 kCheckSub4fcFlag22Addr = 0x0313b628u;
constexpr u32 kNotifySub4fc28Addr = 0x0313e97cu;
constexpr u32 kCheckSub4fc28Addr = 0x0313e99cu;
constexpr u32 kCheckInCullRegionAddr = 0x03150f28u;
constexpr u32 kCheckSpecialFadeModeAddr = 0x033926a0u;
constexpr u32 kCheckActorTagAddr = 0x03394870u;
constexpr u32 kCreateSpecialModelAddr = 0x03432520u;
constexpr u32 kRenderMeshSubPassAddr = 0x03436170u;
constexpr u32 kUpdateEntryActiveByModeAddr = 0x03445ce8u;
constexpr u32 kConfigureModelMode2Addr = 0x03446d40u;
constexpr u32 kGetDefaultMatNameAddr = 0x03448464u;
constexpr u32 kFindPhysBodySubAddr = 0x034a9a10u;
constexpr u32 kFindPhysBodyAddr = 0x034bcbbcu;
constexpr u32 kInitPhysSystemAddr = 0x034be670u;
constexpr u32 kSetPhysTagFlagAddr = 0x034c0720u;
constexpr u32 kConstructObj414Addr = 0x034eb744u;
constexpr u32 kInitObj414Addr = 0x034eb92cu;
constexpr u32 kConstructSaveLoadEntryAddr = 0x034f2720u;
constexpr u32 kDestroySaveLoadEntryAddr = 0x034f2930u;
constexpr u32 kAddSaveLoadEntryItemAddr = 0x034f2998u;
constexpr u32 kHasSaveLoadEntryFlagAddr = 0x034f2a94u;
constexpr u32 kCheckSpatialOverlapAddr = 0x03635abcu;
constexpr u32 kHandleDrawBitAddr = 0x0378a24cu;
constexpr u32 kHasActorFlagAddr = 0x03797790u;
constexpr u32 kRaiseActorEventAddr = 0x037978e4u;
constexpr u32 kGetActorClassNameAddr = 0x03798bf0u;
constexpr u32 kHasFlag8Addr = 0x03798bfcu;
constexpr u32 kForwardMsgOffset980Addr = 0x03799f3cu;
constexpr u32 kCheckDistFlagAddr = 0x0379a228u;
constexpr u32 kClearDrawReqAddr = 0x0379a624u;
constexpr u32 kCheckFarModeFlagAddr = 0x0379b9e8u;
constexpr u32 kCheckActorFlag10Addr = 0x0379e128u;
constexpr u32 kCheckActorInfo6cAddr = 0x037a25dcu;
constexpr u32 kFinalizeActorModelAddr = 0x037a2e04u;
constexpr u32 kQueryPhysLinkF8Addr = 0x037a7fa8u;
constexpr u32 kCheckPhysFlag20Addr = 0x037a8b30u;
constexpr u32 kCreateStandardModelAddr = 0x037abd00u;
constexpr u32 kInitActorMatAnimAddr = 0x037ac0c0u;
constexpr u32 kFormatFixedStr128Addr = 0x037b414cu;
constexpr u32 kGetResHandleSubAddr = 0x037ddb18u;
constexpr u32 kGetResHandleAnimAddr = 0x037ddba0u;
constexpr u32 kExtractModelBaseNameAddr = 0x037e3084u;
constexpr u32 kBeginCullProfileAddr = 0x03840334u;
constexpr u32 kEndCullProfileAddr = 0x03840394u;
constexpr u32 kGetCullDistScaleAddr = 0x038582b4u;
constexpr u32 kUpdateCullDistsAddr = 0x03858aa4u;
constexpr u32 kDestroyTrivialObjectAddr = 0x038cb33cu;
constexpr u32 kSetModelLodFlagAddr = 0x039870e4u;
constexpr u32 kInitModelCreateArgAddr = 0x03987f08u;
constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
constexpr u32 kOSGetCoreIdAddr = 0x04005070u;

constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kFixedStr64BaseVtblAddr = 0x1031a080u;
constexpr u32 kFixedStr64VtblAddr = 0x1031a0b0u;
constexpr u32 kFixedStr128VtblAddr = 0x1031a1d0u;
constexpr u32 kFloatZeroAddr = 0x1031a78cu;
constexpr u32 kFloatOneAddr = 0x1031a790u;
constexpr u32 kSpecialFadeTargetAddr = 0x1031a824u;
constexpr u32 kCullScaleMultAddr = 0x1031a86cu;
constexpr u32 kFarDistScaleAddr = 0x1031a890u;
constexpr u32 kFarVerticalMarginAddr = 0x1031a894u;
constexpr u32 kNoSub4fcDistThreshAddr = 0x1031a898u;
constexpr u32 kFadeStepCountAddr = 0x1031a938u;
constexpr u32 kFadeStep0Addr = 0x1031a93cu;
constexpr u32 kFadeStep1Addr = 0x1031a940u;
constexpr u32 kPhysMatchStrAAddr = 0x1031aa14u;
constexpr u32 kPhysLinkStrF8Addr = 0x1031aa18u;
constexpr u32 kPhysMatchStrBAddr = 0x1031aa1cu;
constexpr u32 kPhysBodyKeyAddr = 0x1031aa24u;
constexpr u32 kPhysMatchStrCAddr = 0x1031aa2cu;
constexpr u32 kModelLodMatchStrAddr = 0x1031ac40u;
constexpr u32 kModelPrefixStrAddr = 0x1031ac44u;
constexpr u32 kModelFmtStrAddr = 0x1031ac50u;
constexpr u32 kPhysConfigVtblAddr = 0x10332678u;

constexpr u32 kHeightMarginGlobalAddr = 0x1046ca68u;
constexpr u32 kActorWorldMgrGlobalAddr = 0x1046cd00u;
constexpr u32 kModelSceneMgrGlobalAddr = 0x1046f428u;
constexpr u32 kAttachMgrGlobalAddr = 0x1046f694u;
constexpr u32 kSpatialMgrGlobalAddr = 0x1047be88u;
constexpr u32 kFrameDeltaMgrGlobalAddr = 0x1047c258u;
constexpr u32 kFadeFrameCountGlobalAddr = 0x1047c2b0u;
constexpr u32 kCullProfilerGlobalAddr = 0x1047c2b8u;
constexpr u32 kActorCfgGlobalAddr = 0x1047c318u;
constexpr u32 kMetricMgrGlobalAddr = 0x1047c728u;
constexpr u32 kEmptySafeStringAddr = 0x10549fecu;
constexpr u32 kCoreSlotTableAddr = 0x1054aba0u;

constexpr s32 kMaxSafeStringLen = 0x80000;
constexpr u32 kMaxTableEntries = 6000u;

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

struct PhysInitConfigRaw {
    botw::be<u32> vtbl;
    FixedSafeStringRaw<64> nameA;
    FixedSafeStringRaw<64> nameB;
    u8 hasConfig;
    std::array<u8, 3> pad;
};
BOTW_CHECK_SIZE(PhysInitConfigRaw, 0xa0);
BOTW_CHECK_OFFSET(PhysInitConfigRaw, nameA, 0x04);
BOTW_CHECK_OFFSET(PhysInitConfigRaw, nameB, 0x50);
BOTW_CHECK_OFFSET(PhysInitConfigRaw, hasConfig, 0x9c);

struct SaveEntryAddArgRaw {
    u8 flag;
    std::array<u8, 3> pad;
    SafeStringRaw str;
    botw::be<u32> reserved;
};
BOTW_CHECK_SIZE(SaveEntryAddArgRaw, 0x10);
BOTW_CHECK_OFFSET(SaveEntryAddArgRaw, str, 0x04);
BOTW_CHECK_OFFSET(SaveEntryAddArgRaw, reserved, 0x0c);

struct Vec3Raw {
    botw::be<u32> x;
    botw::be<u32> y;
    botw::be<u32> z;
};
BOTW_CHECK_SIZE(Vec3Raw, 0x0c);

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

inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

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

template <typename Ret, typename... Args> inline Ret callGuest(u32 addr, Args&&... args) {
    return botw::abi::call<Ret>(addr, std::forward<Args>(args)...);
}

template <typename Ret, typename... Args>
inline Ret vcallGuest(u8* obj, u32 vtblOff, u32 slotOff, Args&&... args) {
    u8* vtbl = readPtr(addOffset(obj, vtblOff));
    const u32 fnAddr = readU32(addOffset(vtbl, slotOff));
    return botw::abi::call<Ret>(fnAddr, obj, std::forward<Args>(args)...);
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

inline bool safeStringEqualsLiteral(u8* lhsObj, u32 rhsStrAddr) {
    botw::GuestLocal<SafeStringRaw> rhs;
    rhs->cstr = guestAddrToPtr(rhsStrAddr);
    rhs->vtbl = kSafeStringVtblAddr;

    vcallGuest<void>(lhsObj, 0x04u, 0x1cu);
    vcallGuest<void>(lhsObj, 0x04u, 0x1cu);
    u8* lhsPtr = readPtr(lhsObj);
    vcallGuest<void>(reinterpret_cast<u8*>(rhs.ptr()), 0x04u, 0x1cu);
    u8* rhsPtr = static_cast<u8*>(rhs->cstr);
    if (lhsPtr == rhsPtr) {
        return true;
    }

    const u8 nullChar = readGuestU8(kNullCharAddr);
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

inline void initFixedStr64FromEmpty(FixedSafeStringRaw<64>* dst, u8* emptyStrObj, u8* emptyVtbl,
                                    u8*& cachedSrcPtr, bool loadSrcPtr) {
    dst->cstr = dst->buf.data();
    dst->vtbl = kBufferedSafeStringVtblAddr;
    dst->bufSize = 64;
    callGuest<void>(kAssureTerminationAddr, reinterpret_cast<u8*>(dst));

    dst->vtbl = kFixedStr64BaseVtblAddr;
    u8* dstPtr = static_cast<u8*>(dst->cstr);
    const u32 assureFn = readU32(addOffset(emptyVtbl, 0x1cu));
    callGuest<void>(assureFn, emptyStrObj);
    if (loadSrcPtr) {
        cachedSrcPtr = readPtr(emptyStrObj);
    }

    if (dstPtr != cachedSrcPtr) {
        callGuest<void>(readU32(addOffset(emptyVtbl, 0x1cu)), emptyStrObj);
        const u8 nullChar = readGuestU8(kNullCharAddr);
        s32 len = calcSafeStringLength(cachedSrcPtr, nullChar);
        const s32 cap = static_cast<s32>(dst->bufSize);
        if (len >= cap) {
            len = cap - 1;
        }
        callGuest<void>(kOSBlockMoveAddr, dstPtr, cachedSrcPtr, static_cast<u32>(len), 0u);
        dstPtr[len] = nullChar;
    }
    dst->vtbl = kFixedStr64VtblAddr;
}

inline u8* getActorCfgEntry(u8* cfgSub, u16 index) {
    u8* base = addOffset(cfgSub, 0x2d0u);
    if (static_cast<u32>(index) < kMaxTableEntries) {
        base = addOffset(base, static_cast<u32>(index) * 0x124u);
    }
    return base;
}

inline f32 getCurrentCoreFrameDelta(u8* frameDeltaMgr) {
    const u32 coreId = callGuest<u32>(kOSGetCoreIdAddr);
    const u32 slot = readGuestU32(kCoreSlotTableAddr + coreId * 4u);
    u8* deltaPtrSlot = addOffset(frameDeltaMgr, 0x3cu);
    if (slot < 3u) {
        deltaPtrSlot = addOffset(deltaPtrSlot, slot * 4u);
    }
    return readF32(readPtr(deltaPtrSlot));
}

inline void clearSub4fcBit22(u8* sub4fc) {
    const u32 cur = readU32(sub4fc);
    writeU32(sub4fc, cur & ~0x00400000u);
}

} // namespace detail_unit037b2e5c_part2
#endif

namespace ksys {

u32 checkActorSleepOrDelete0379e3d4(u8* actor) {
#if !BOTW_GUEST_LAYOUT
    (void)actor;
    return 0u;
#else
    using namespace detail_unit037b2e5c_part2;

    if (callGuest<u32>(kHasActorFlagAddr, actor, 0x27u) != 0u) {
        return 1u;
    }
    if (((readU32(addOffset(actor, 0x364u)) >> 9) & 1u) != 0u) {
        return 1u;
    }

    u8* sub4fc28 = nullptr;
    u32 flag28 = 0u;
    u32 overlapRes = 0u;
    u32 forceKeep = 0u;

    u8* sub4fc = readPtr(addOffset(actor, 0x4fcu));
    if (sub4fc != nullptr) {
        sub4fc28 = readPtr(addOffset(sub4fc, 0x28u));
        if (sub4fc28 != nullptr) {
            const u32 ready = callGuest<u32>(kCheckSub4fc28Addr, sub4fc28);
            sub4fc = readPtr(addOffset(actor, 0x4fcu));
            if (ready != 0u) {
                if (((readU32(sub4fc) >> 23) & 1u) == 0u) {
                    clearSub4fcBit22(sub4fc);
                    callGuest<void>(kRaiseActorEventAddr, actor, 0x27u);
                }
                return 1u;
            }
        }

        flag28 = (readU32(sub4fc) >> 13) & 1u;
        if (callGuest<u32>(kCheckFarModeFlagAddr, actor) != 0u) {
            botw::GuestLocal<u8> outByte;
            *outByte = 0u;
            u8* spatialMgr = readGuestPtr(kSpatialMgrGlobalAddr);
            u8* spatialArg = nullptr;
            if (readU32(addOffset(spatialMgr, 0x45cu)) > 8u) {
                spatialArg = readPtr(addOffset(readPtr(addOffset(spatialMgr, 0x464u)), 0x20u));
            }
            overlapRes = callGuest<u32>(kCheckSpatialOverlapAddr, spatialArg, outByte.ptr(),
                                        readPtr(addOffset(actor, 0x4fcu)), actor, 0u);
        }

        u8* sub4fcNow = readPtr(addOffset(actor, 0x4fcu));
        u8* sub28Now = readPtr(addOffset(sub4fcNow, 0x28u));
        if (sub28Now != nullptr && readU8(addOffset(sub28Now, 0x2fu)) != 0u) {
            forceKeep = 1u;
        }
        if (callGuest<u32>(kCheckInCullRegionAddr, readGuestPtr(kActorWorldMgrGlobalAddr)) != 0u) {
            forceKeep = 1u;
        }
    }

    if (callGuest<u32>(kHasActorFlagAddr, actor, 0x17u) != 0u) {
        return 0u;
    }

    if (flag28 == 0u && readPtr(addOffset(actor, 0xfcu)) == nullptr) {
        u8* sub4fcCheck = readPtr(addOffset(actor, 0x4fcu));
        const bool bit17Set = sub4fcCheck != nullptr && ((readU32(sub4fcCheck) >> 17) & 1u) != 0u;
        if (!bit17Set && (overlapRes | forceKeep) == 0u &&
            callGuest<u32>(kHasActorFlagAddr, actor, 0x26u) != 0u &&
            callGuest<u32>(kCheckActorFlag10Addr, actor, 10u) != 0u) {
            return 0u;
        }
    }

    u8* worldMgr = readGuestPtr(kActorWorldMgrGlobalAddr);
    u8* camPos = addOffset(worldMgr, 0x9cu);
    if (callGuest<u32>(kCheckFarModeFlagAddr, actor) == 0u) {
        callGuest<void>(kRaiseActorEventAddr, actor, 0x26u);
    }

    const f32 floatZero = readGuestF32(kFloatZeroAddr);
    botw::GuestLocal<Vec3Raw> posVec;
    u8* sub4fcPos = readPtr(addOffset(actor, 0x4fcu));
    if (sub4fcPos != nullptr) {
        botw::GuestLocal<botw::be<f32>> outRadius;
        *outRadius = floatZero;
        callGuest<void>(kGetSub4fcPosAddr, sub4fcPos, posVec.ptr(), outRadius.ptr());
    } else {
        posVec->x = readU32(addOffset(actor, 0x204u));
        posVec->y = readU32(addOffset(actor, 0x214u));
        posVec->z = readU32(addOffset(actor, 0x224u));
    }

    const f32 posX = readF32(reinterpret_cast<const u8*>(&posVec->x));
    const f32 posZ = readF32(reinterpret_cast<const u8*>(&posVec->z));
    const f32 dz = posZ - readF32(addOffset(camPos, 0x08u));
    const f32 dx = posX - readF32(camPos);
    const f32 distSqRaw = std::fmaf(dx, dx, dz * dz);

    const f32 distScale = callGuest<f32>(kGetCullDistScaleAddr, readGuestPtr(kMetricMgrGlobalAddr),
                                         actor, posVec.ptr());
    const f32 floatOne = readGuestF32(kFloatOneAddr);
    const f32 invScale = floatOne / distScale;
    const f32 invScaleSq = invScale * invScale;
    writeF32(addOffset(actor, 0x490u), distScale);
    const f32 distSqScaled = distSqRaw * invScaleSq;

    botw::GuestLocal<botw::be<f32>> cullDistSq;
    *cullDistSq = readF32(addOffset(actor, 0x280u));

    u8* sub4fcCull = readPtr(addOffset(actor, 0x4fcu));
    if (sub4fcCull != nullptr) {
        u8* cfgMgr = readGuestPtr(kActorCfgGlobalAddr);
        u8* cfgSub = readPtr(addOffset(cfgMgr, 0x11cu));
        const u16 idx1 = readU16(addOffset(sub4fcCull, 0x04u));
        if ((readU32(addOffset(getActorCfgEntry(cfgSub, idx1), 0x04u)) & 0x20u) != 0u) {
            const u16 idx2 = readU16(addOffset(sub4fcCull, 0x04u));
            if ((readU32(addOffset(getActorCfgEntry(cfgSub, idx2), 0x04u)) & 0x40u) != 0u) {
                botw::GuestLocal<Vec3Raw> actorPos;
                actorPos->x = readU32(addOffset(actor, 0x204u));
                actorPos->y = readU32(addOffset(actor, 0x214u));
                actorPos->z = readU32(addOffset(actor, 0x224u));
                u8* areaObj = readPtr(addOffset(readPtr(addOffset(cfgMgr, 0x11cu)), 0x88u));
                if (callGuest<u32>(kCheckPosInAreaAddr, areaObj, actorPos.ptr()) == 0u) {
                    u8* areaObj2 = readPtr(addOffset(
                        readPtr(addOffset(readGuestPtr(kActorCfgGlobalAddr), 0x11cu)), 0x88u));
                    if (((readU16(areaObj2) >> 3) & 1u) != 0u) {
                        *cullDistSq =
                            static_cast<f32>(*cullDistSq) * readGuestF32(kCullScaleMultAddr);
                    }
                }
            }
        }
        callGuest<void>(kUpdateCullDistsAddr, readGuestPtr(kMetricMgrGlobalAddr), actor,
                        cullDistSq.ptr(), 0u, 0u);
        sub4fcCull = readPtr(addOffset(actor, 0x4fcu));
    }

    const bool outsideCullDist = distSqScaled > static_cast<f32>(*cullDistSq);
    bool withinNo4fcDist = true;
    bool withinVertical = true;
    bool keepBit22 = false;

    if (sub4fcCull != nullptr) {
        if (((readU32(sub4fcCull) >> 2) & 1u) != 0u) {
            const f32 posY = readF32(reinterpret_cast<const u8*>(&posVec->y));
            const f32 camY = readF32(addOffset(camPos, 0x04u));
            const u32 outVert =
                callGuest<u32>(kCheckVerticalRangeAddr, sub4fcCull, posY, camY, floatZero);
            sub4fcCull = readPtr(addOffset(actor, 0x4fcu));
            if (outVert != 0u) {
                withinVertical = false;
            }
        } else {
            u8* cfgSub = readPtr(addOffset(readGuestPtr(kActorCfgGlobalAddr), 0x11cu));
            u8* entry = getActorCfgEntry(cfgSub, readU16(addOffset(sub4fcCull, 0x04u)));
            const f32 posY = readF32(reinterpret_cast<const u8*>(&posVec->y));
            const f32 camY = readF32(addOffset(camPos, 0x04u));
            const f32 heightLimit =
                readGuestF32(kHeightMarginGlobalAddr) + readF32(addOffset(entry, 0xacu));
            if (std::fabs(posY - camY) > heightLimit) {
                withinVertical = false;
            }
        }
    }

    bool skipVisCheck = false;

    if (sub4fcCull == nullptr) {
        withinNo4fcDist = distSqScaled > readGuestF32(kNoSub4fcDistThreshAddr);
        skipVisCheck = true;
    } else {
        if (((readU32(sub4fcCull) >> 22) & 1u) != 0u) {
            const u32 checkRes = callGuest<u32>(kCheckSub4fcFlag22Addr, sub4fcCull);
            sub4fcCull = readPtr(addOffset(actor, 0x4fcu));
            if (checkRes == 0u && ((readU32(sub4fcCull) >> 17) & 1u) == 0u) {
                keepBit22 = true;
                if (((readU32(sub4fcCull) >> 23) & 1u) == 0u) {
                    const u32 farMode = callGuest<u32>(kCheckFarModeFlagAddr, actor);
                    const f32 farScale = readGuestF32(kFarDistScaleAddr);
                    f32 farThreshSq = 0.0f;
                    if (farMode != 0u) {
                        const f32 d = callGuest<f32>(kGetActorDistAAddr,
                                                     readPtr(addOffset(actor, 0x4fcu)), 0u, 0u);
                        const f32 scaled = d * farScale;
                        farThreshSq = scaled * scaled;
                    } else {
                        farThreshSq = (readF32(addOffset(actor, 0x280u)) * farScale) * farScale;
                    }
                    bool clearNow = distSqScaled > farThreshSq;
                    if (!clearNow) {
                        const f32 posY = readF32(reinterpret_cast<const u8*>(&posVec->y));
                        const f32 camY = readF32(addOffset(camPos, 0x04u));
                        const f32 farVertMargin = readGuestF32(kFarVerticalMarginAddr);
                        if (callGuest<u32>(kCheckVerticalRangeAddr,
                                           readPtr(addOffset(actor, 0x4fcu)), posY, camY,
                                           farVertMargin) != 0u) {
                            clearNow = true;
                        }
                    }
                    if (clearNow) {
                        clearSub4fcBit22(readPtr(addOffset(actor, 0x4fcu)));
                        keepBit22 = false;
                    }
                    sub4fcCull = readPtr(addOffset(actor, 0x4fcu));
                }
            } else {
                clearSub4fcBit22(sub4fcCull);
                sub4fcCull = readPtr(addOffset(actor, 0x4fcu));
            }
            if (sub4fcCull == nullptr) {
                skipVisCheck = true;
            }
        }
    }

    bool doSoftCheck = false;

    if (!skipVisCheck) {
        bool allowVis = true;
        if (readPtr(addOffset(actor, 0x330u)) == nullptr) {
            u8* cfgSub = readPtr(addOffset(readGuestPtr(kActorCfgGlobalAddr), 0x11cu));
            u8* entry = getActorCfgEntry(cfgSub, readU16(addOffset(sub4fcCull, 0x04u)));
            if ((readU32(addOffset(entry, 0x04u)) & 0x1000u) == 0u &&
                ((readU16(readPtr(addOffset(cfgSub, 0x88u))) >> 14) & 1u) == 0u) {
                allowVis = false;
            }
        }

        if (!allowVis) {
            skipVisCheck = true;
        } else if (outsideCullDist) {
            doSoftCheck = true;
        } else if (readPtr(addOffset(actor, 0x1f4u)) != nullptr ||
                   readPtr(addOffset(actor, 0x1f0u)) != nullptr) {
            if (!withinVertical || keepBit22) {
                doSoftCheck = true;
            }
        } else {
            const u32 hasFlag3b = callGuest<u32>(kHasActorFlagAddr, actor, 0x3bu);
            u8* cfgMgr = readGuestPtr(kActorCfgGlobalAddr);
            u8* cur4fc = readPtr(addOffset(actor, 0x4fcu));
            u8* cfgSub = readPtr(addOffset(cfgMgr, 0x11cu));
            bool runVisSphere = true;
            if (hasFlag3b != 0u) {
                u8* entry = getActorCfgEntry(cfgSub, readU16(addOffset(cur4fc, 0x04u)));
                if ((readU32(addOffset(entry, 0x04u)) & 0x40u) == 0u &&
                    ((readU16(readPtr(addOffset(cfgSub, 0x88u))) >> 14) & 1u) == 0u) {
                    runVisSphere = false;
                }
            }
            if (!runVisSphere) {
                if (!withinVertical || keepBit22) {
                    doSoftCheck = true;
                }
            } else {
                botw::GuestLocal<Vec3Raw> spherePos;
                if (((readU16(readPtr(addOffset(cfgSub, 0x88u))) >> 2) & 1u) != 0u) {
                    spherePos->x = readU32(addOffset(cur4fc, 0x38u));
                    spherePos->y = readU32(addOffset(cur4fc, 0x3cu));
                    spherePos->z = readU32(addOffset(cur4fc, 0x40u));
                } else {
                    spherePos->x = posVec->x;
                    spherePos->y = posVec->y;
                    spherePos->z = posVec->z;
                }
                u8* cfgSub2 = readPtr(addOffset(cfgMgr, 0x11cu));
                u8* entry2 = getActorCfgEntry(cfgSub2, readU16(addOffset(cur4fc, 0x04u)));
                f32 radius = floatZero;
                if ((readU32(addOffset(entry2, 0x04u)) & 0x80u) == 0u) {
                    u8* entry3 = getActorCfgEntry(cfgSub2, readU16(addOffset(cur4fc, 0x04u)));
                    radius = readF32(addOffset(entry3, 0xa4u)) * readF32(addOffset(actor, 0x274u));
                }
                botw::GuestLocal<botw::be<f32>> radiusLocal;
                *radiusLocal = radius;
                const u32 visRes =
                    callGuest<u32>(kCheckVisSphereExAddr, readPtr(addOffset(cfgSub, 0x88u)),
                                   spherePos.ptr(), radiusLocal.ptr(), cur4fc, 0u);
                if (visRes == 0u) {
                    clearSub4fcBit22(readPtr(addOffset(actor, 0x4fcu)));
                    doSoftCheck = true;
                } else if (!withinVertical || keepBit22) {
                    doSoftCheck = true;
                }
            }
        }
    }

    if (skipVisCheck) {
        if (outsideCullDist || !withinNo4fcDist || !withinVertical || keepBit22) {
            doSoftCheck = true;
        }
    }

    if (doSoftCheck) {
        if (readPtr(addOffset(actor, 0xfcu)) == nullptr) {
            u8* cur4fc = readPtr(addOffset(actor, 0x4fcu));
            const bool bit17Set = cur4fc != nullptr && ((readU32(cur4fc) >> 17) & 1u) != 0u;
            if (!bit17Set && (overlapRes | flag28 | forceKeep) == 0u) {
                return 0u;
            }
        }
    }

    if (sub4fc28 != nullptr) {
        callGuest<void>(kNotifySub4fc28Addr, sub4fc28);
        if (callGuest<u32>(kCheckSub4fc28Addr, sub4fc28) == 0u) {
            return 0u;
        }
    }

    u8* final4fc = readPtr(addOffset(actor, 0x4fcu));
    if (final4fc != nullptr) {
        if (((readU32(final4fc) >> 23) & 1u) != 0u) {
            return 1u;
        }
        clearSub4fcBit22(final4fc);
    }
    callGuest<void>(kRaiseActorEventAddr, actor, 0x27u);
    return 1u;
#endif
}

u32 initActorModel037ace20(u8* actor, u8* initInfo, u8* modelUserArg, u8* heap) {
#if !BOTW_GUEST_LAYOUT
    (void)actor;
    (void)initInfo;
    (void)modelUserArg;
    (void)heap;
    return 0u;
#else
    using namespace detail_unit037b2e5c_part2;

    const u32 isSpecial = callGuest<u32>(kHasFlag8Addr, actor);
    botw::GuestLocal<std::array<u8, 0x10>> modelCreateArg;
    callGuest<void>(kInitModelCreateArgAddr, modelCreateArg.ptr()->data());

    u8* sceneMgr = readGuestPtr(kModelSceneMgrGlobalAddr);
    u8* sceneEntry = readU32(addOffset(sceneMgr, 0xbcu)) != 0u
                         ? readPtr(readPtr(addOffset(sceneMgr, 0xc4u)))
                         : nullptr;
    writeU32(addOffset(modelCreateArg.ptr()->data(), 0x04u), readU32(addOffset(sceneEntry, 0x98u)));
    writeU8(addOffset(modelCreateArg.ptr()->data(), 0x0au), 0u);

    botw::GuestLocal<std::array<u8, 0x24>> outBuf;
    if (isSpecial != 0u) {
        botw::GuestLocal<std::array<botw::be<u32>, 32>> resArray;
        for (u32 i = 0u; i < 32u; ++i) {
            (*resArray)[i] = 0u;
        }

        s8 resCount = readS8(addOffset(actor, 0x429u));
        for (s32 i = 0; i < static_cast<s32>(resCount); ++i) {
            const u32 slotIdx = static_cast<u32>(i) < 32u ? static_cast<u32>(i) : 0u;
            const u32 arrLen = readU32(addOffset(actor, 0x420u));
            u8* elemPtr = readPtr(addOffset(actor, 0x424u));
            if (static_cast<u32>(i) < arrLen) {
                elemPtr = addOffset(elemPtr, static_cast<u32>(i) * 0x30u);
            }
            (*resArray)[slotIdx] = callGuest<u32>(kGetResHandleAnimAddr, elemPtr);
            resCount = readS8(addOffset(actor, 0x429u));
        }

        u8* profSub = readPtr(addOffset(readGuestPtr(kCullProfilerGlobalAddr), 0x30u));
        if (profSub != nullptr) {
            callGuest<void>(kBeginCullProfileAddr, profSub, readU32(addOffset(actor, 0x3c0u)), 0u);
        }

        botw::GuestLocal<std::array<u8, 0x10>> modelCreateArgCopy;
        *modelCreateArgCopy = *modelCreateArg;
        u8* model = callGuest<u8*>(
            kCreateSpecialModelAddr, readGuestPtr(kAttachMgrGlobalAddr),
            readPtr(addOffset(actor, 0x528u)), addOffset(readPtr(addOffset(actor, 0x39cu)), 0x08u),
            resArray.ptr(), modelCreateArgCopy.ptr()->data(), outBuf.ptr()->data(), heap);
        writeU32(addOffset(actor, 0x330u), toGuestAddr(model));
        if (model != nullptr) {
            writeU32(addOffset(model, 0xa8u), toGuestAddr(addOffset(actor, 0x454u)));
        }

        u8* profSubEnd = readPtr(addOffset(readGuestPtr(kCullProfilerGlobalAddr), 0x30u));
        if (profSubEnd != nullptr) {
            callGuest<void>(kEndCullProfileAddr, profSubEnd);
        }
        if (readPtr(addOffset(actor, 0x330u)) == nullptr) {
            return 0u;
        }
    } else {
        if (callGuest<u32>(kCreateStandardModelAddr, actor, initInfo, modelCreateArg.ptr()->data(),
                           heap) == 0u) {
            return 0u;
        }
    }

    u8* model = readPtr(addOffset(actor, 0x330u));
    bool enableLod = false;
    if (model != nullptr && readS32(addOffset(model, 0x1cu)) > 1) {
        if (isSpecial != 0u) {
            enableLod = true;
        } else {
            u8* className = callGuest<u8*>(kGetActorClassNameAddr, actor);
            if (safeStringEqualsLiteral(className, kModelLodMatchStrAddr)) {
                enableLod = true;
            }
            model = readPtr(addOffset(actor, 0x330u));
        }
    }
    if (enableLod) {
        callGuest<void>(kSetModelLodFlagAddr, model, 0u);
        model = readPtr(addOffset(actor, 0x330u));
    }

    if (model != nullptr && callGuest<u32>(kCheckActorTagAddr, actor, 0xc2b19615u) != 0u) {
        u8* curModel = readPtr(addOffset(actor, 0x330u));
        const s32 meshCount = readS32(addOffset(curModel, 0x1cu));
        for (s32 i = 0; i < meshCount; ++i) {
            u8* meshSlot = static_cast<u32>(i) < readU32(addOffset(curModel, 0x1cu))
                               ? readPtr(addOffset(readPtr(addOffset(curModel, 0x24u)),
                                                   static_cast<u32>(i) * 4u))
                               : nullptr;
            u8* meshObj = readPtr(meshSlot);
            vcallGuest<void>(meshObj, 0x74u, 0x23cu, 1u);
            if (i + 1 < meshCount) {
                curModel = readPtr(addOffset(actor, 0x330u));
            }
        }
    }

    u8* sub528 = readPtr(addOffset(actor, 0x528u));
    if (sub528 != nullptr && readS32(addOffset(sub528, 0x240u)) == 2) {
        callGuest<void>(kConfigureModelMode2Addr, readPtr(addOffset(actor, 0x330u)), sub528, 0u);
    }

    if (vcallGuest<u32>(actor, 0xe8u, 0x21cu, heap) == 0u) {
        return 0u;
    }

    const u32 info6c = readU32(addOffset(readPtr(addOffset(actor, 0x39cu)), 0x6cu));
    if (callGuest<u32>(kInitActorMatAnimAddr, actor, heap) == 0u) {
        return 0u;
    }

    u8* curModel = readPtr(addOffset(actor, 0x330u));
    if (isSpecial != 0u) {
        if (readPtr(addOffset(curModel, 0xa4u)) == nullptr) {
            return 0u;
        }
        botw::GuestLocal<std::array<u8, 0xe8>> saveEntry;
        callGuest<void>(kConstructSaveLoadEntryAddr, saveEntry.ptr()->data());
        u8* sub528Now = readPtr(addOffset(actor, 0x528u));
        if (readU32(addOffset(sub528Now, 0x240u)) == 0u) {
            const u32 arrLen = readU32(addOffset(actor, 0x420u));
            u8* elemPtr = readPtr(addOffset(actor, 0x424u));
            if (arrLen > 10u) {
                elemPtr = addOffset(elemPtr, 0x1e0u);
            }
            if (callGuest<u32>(kGetResHandleAnimAddr, elemPtr) != 0u) {
                botw::GuestLocal<SaveEntryAddArgRaw> addArg;
                addArg->flag = 1u;
                addArg->str.cstr = guestAddrToPtr(kNullCharAddr);
                addArg->str.vtbl = kSafeStringVtblAddr;
                addArg->reserved = 0u;

                botw::GuestLocal<SafeStringRaw> defName;
                defName->cstr = guestAddrToPtr(callGuest<u32>(kGetDefaultMatNameAddr));
                defName->vtbl = kSafeStringVtblAddr;
                callGuest<void>(kSafeStringAssignAddr, reinterpret_cast<u8*>(&addArg->str),
                                reinterpret_cast<u8*>(defName.ptr()));
                addArg->reserved = 0u;
                addArg->flag = 1u;
                callGuest<void>(kAddSaveLoadEntryItemAddr, saveEntry.ptr()->data(), addArg.ptr());
            }
            if (callGuest<u32>(kHasSaveLoadEntryFlagAddr, saveEntry.ptr()->data()) != 0u) {
                u8* alloc = callGuest<u8*>(kOperatorNewAlignedAddr, 0x1cu, heap, 4u);
                u8* obj414 =
                    alloc != nullptr ? callGuest<u8*>(kConstructObj414Addr, alloc) : nullptr;
                writeU32(addOffset(actor, 0x414u), toGuestAddr(obj414));

                botw::GuestLocal<std::array<botw::be<u32>, 3>> initArg;
                (*initArg)[0] = 0x10u;
                (*initArg)[1] = 0u;
                (*initArg)[2] = 0u;
                const u32 arrLen2 = readU32(addOffset(actor, 0x420u));
                u8* elemPtr2 = readPtr(addOffset(actor, 0x424u));
                if (arrLen2 > 1u) {
                    elemPtr2 = addOffset(elemPtr2, 0x30u);
                }
                (*initArg)[2] = callGuest<u32>(kGetResHandleSubAddr, elemPtr2);
                (*initArg)[1] = toGuestAddr(heap);
                callGuest<void>(kInitObj414Addr, readPtr(addOffset(actor, 0x414u)), initArg.ptr());
            }
            callGuest<void>(kRenderMeshSubPassAddr, readGuestPtr(kAttachMgrGlobalAddr),
                            readPtr(addOffset(actor, 0x330u)), readPtr(addOffset(actor, 0x414u)),
                            addOffset(actor, 0x520u), addOffset(actor, 0x530u),
                            readPtr(addOffset(actor, 0x528u)), saveEntry.ptr()->data(),
                            outBuf.ptr()->data(), readU32(addOffset(actor, 0x52cu)), heap);
            callGuest<void>(kDestroySaveLoadEntryAddr, saveEntry.ptr()->data(), 2u);
        } else {
            callGuest<void>(kRenderMeshSubPassAddr, readGuestPtr(kAttachMgrGlobalAddr),
                            readPtr(addOffset(actor, 0x330u)), nullptr, addOffset(actor, 0x520u),
                            addOffset(actor, 0x530u), sub528Now, saveEntry.ptr()->data(),
                            outBuf.ptr()->data(), readU32(addOffset(actor, 0x52cu)), heap);
            callGuest<void>(kDestroySaveLoadEntryAddr, saveEntry.ptr()->data(), 2u);
        }
    } else {
        bool needSetup = false;
        if (curModel != nullptr) {
            const u8 nullChar = readGuestU8(kNullCharAddr);
            const u8* prefix = guestAddrToPtr(kModelPrefixStrAddr);
            const u8* actorName = readPtr(addOffset(actor, 0x04u));
            bool prefixMatch = true;
            for (u32 i = 0u; prefix[i] != nullChar; ++i) {
                if (actorName[i] != prefix[i]) {
                    prefixMatch = false;
                    break;
                }
            }
            if (prefixMatch) {
                needSetup = true;
            } else if (callGuest<u32>(kCheckActorInfo6cAddr, actor, info6c) != 0u) {
                needSetup = true;
            }
        }
        if (needSetup) {
            botw::GuestLocal<std::array<u8, 0xe8>> saveEntry;
            callGuest<void>(kConstructSaveLoadEntryAddr, saveEntry.ptr()->data());

            botw::GuestLocal<FixedSafeStringRaw<128>> baseName;
            baseName->cstr = baseName->buf.data();
            baseName->vtbl = kBufferedSafeStringVtblAddr;
            baseName->bufSize = 128;
            callGuest<void>(kAssureTerminationAddr, reinterpret_cast<u8*>(baseName.ptr()));
            writeU8(static_cast<u8*>(baseName->cstr), readGuestU8(kNullCharAddr));

            botw::GuestLocal<SafeStringRaw> srcName;
            srcName->cstr = readPtr(addOffset(initInfo, 0x44u));
            srcName->vtbl = kSafeStringVtblAddr;
            baseName->vtbl = kFixedStr128VtblAddr;
            callGuest<void>(kExtractModelBaseNameAddr, reinterpret_cast<u8*>(baseName.ptr()),
                            reinterpret_cast<u8*>(srcName.ptr()));
            vcallGuest<void>(reinterpret_cast<u8*>(baseName.ptr()), 0x04u, 0x1cu);

            botw::GuestLocal<std::array<u8, 0x8c>> fmtName;
            callGuest<void>(kFormatFixedStr128Addr, fmtName.ptr()->data(),
                            guestAddrToPtr(kModelFmtStrAddr), static_cast<u8*>(baseName->cstr));

            botw::GuestLocal<SaveEntryAddArgRaw> addArg;
            addArg->flag = 1u;
            addArg->str.cstr = guestAddrToPtr(kNullCharAddr);
            addArg->str.vtbl = kSafeStringVtblAddr;
            addArg->reserved = 0u;
            callGuest<void>(kSafeStringAssignAddr, reinterpret_cast<u8*>(&addArg->str),
                            fmtName.ptr()->data());
            addArg->reserved = 0u;
            addArg->flag = 1u;
            callGuest<void>(kAddSaveLoadEntryItemAddr, saveEntry.ptr()->data(), addArg.ptr());

            u8* alloc = callGuest<u8*>(kOperatorNewAlignedAddr, 0x1cu, heap, 4u);
            u8* obj414 = alloc != nullptr ? callGuest<u8*>(kConstructObj414Addr, alloc) : nullptr;
            writeU32(addOffset(actor, 0x414u), toGuestAddr(obj414));

            botw::GuestLocal<std::array<botw::be<u32>, 4>> setupArg;
            (*setupArg)[0] = 0u;
            (*setupArg)[1] = 0u;
            (*setupArg)[2] = 0u;
            (*setupArg)[3] = 0u;
            (*setupArg)[0] =
                callGuest<u32>(kGetResHandleSubAddr, readPtr(addOffset(actor, 0x424u)));
            (*setupArg)[1] = toGuestAddr(saveEntry.ptr()->data());
            (*setupArg)[2] = toGuestAddr(heap);
            (*setupArg)[3] = toGuestAddr(modelUserArg);
            vcallGuest<void>(actor, 0xe8u, 0x364u, setupArg.ptr());
            callGuest<void>(kDestroySaveLoadEntryAddr, saveEntry.ptr()->data(), 2u);
        }
    }

    u8* finalModel = readPtr(addOffset(actor, 0x330u));
    if (finalModel != nullptr) {
        writeU8(addOffset(finalModel, 0x7cu),
                static_cast<u8>(readU8(addOffset(finalModel, 0x7cu)) | 1u));
        writeU32(addOffset(finalModel, 0x70u), readU32(addOffset(initInfo, 0x4cu)));
        writeU32(addOffset(finalModel, 0x74u), readU32(addOffset(initInfo, 0x50u)));
        writeU32(addOffset(finalModel, 0x78u), readU32(addOffset(initInfo, 0x54u)));
    }

    return callGuest<u32>(kFinalizeActorModelAddr, actor, heap) != 0u ? 1u : 0u;
#endif
}

u32 initActorPhysics037a8b58(u8* actor, u8* physInfo, u8* heap) {
#if !BOTW_GUEST_LAYOUT
    (void)actor;
    (void)physInfo;
    (void)heap;
    return 0u;
#else
    using namespace detail_unit037b2e5c_part2;

    u8* physObj = readPtr(addOffset(actor, 0x3a0u));
    if (physObj == nullptr) {
        return 0u;
    }

    const u32 physFlag20 = callGuest<u32>(kCheckPhysFlag20Addr, actor);
    const u32 curFlags = readU32(addOffset(physObj, 0x14u));
    if (physFlag20 != 0u) {
        writeU32(addOffset(physObj, 0x14u), curFlags | 0x00100000u);
    } else {
        writeU32(addOffset(physObj, 0x14u), curFlags & ~0x00100000u);
    }

    botw::GuestLocal<PhysInitConfigRaw> config;
    config->vtbl = kPhysConfigVtblAddr;
    u8* emptyStrObj = guestAddrToPtr(kEmptySafeStringAddr);
    u8* emptyVtbl = readPtr(addOffset(emptyStrObj, 0x04u));
    u8* cachedEmptyCstr = nullptr;
    initFixedStr64FromEmpty(&config->nameA, emptyStrObj, emptyVtbl, cachedEmptyCstr, true);
    initFixedStr64FromEmpty(&config->nameB, emptyStrObj, emptyVtbl, cachedEmptyCstr, false);
    config->hasConfig = 0u;

    if (callGuest<u32>(kHasFlag8Addr, actor) != 0u) {
        callGuest<void>(kUpdateEntryActiveByModeAddr, config.ptr(), addOffset(actor, 0x04u),
                        readPtr(addOffset(actor, 0x528u)), heap);
    }

    u8* classNameA = callGuest<u8*>(kGetActorClassNameAddr, actor);
    const u32 matchA = safeStringEqualsLiteral(classNameA, kPhysMatchStrAAddr) ? 1u : 0u;

    u8* classNameB = callGuest<u8*>(kGetActorClassNameAddr, actor);
    const u32 matchB = safeStringEqualsLiteral(classNameB, kPhysMatchStrBAddr) ? 1u : 0u;

    const u32 matchC =
        safeStringEqualsLiteral(addOffset(actor, 0x04u), kPhysMatchStrCAddr) ? 1u : 0u;

    const u32 anyMatch = (matchA | matchB | matchC) & 0xffu;

    u8* info = readPtr(addOffset(actor, 0x39cu));
    u8* optConfig = config->hasConfig != 0u ? reinterpret_cast<u8*>(config.ptr()) : nullptr;
    const u32 initOk =
        callGuest<u32>(kInitPhysSystemAddr, readPtr(addOffset(actor, 0x3a0u)),
                       addOffset(actor, 0x374u), readPtr(addOffset(info, 0x98u)),
                       readPtr(addOffset(info, 0x94u)), physInfo, heap, optConfig, anyMatch);

    u8* physNow = readPtr(addOffset(actor, 0x3a0u));
    if (initOk == 0u) {
        if (physNow != nullptr) {
            vcallGuest<void>(physNow, 0x00u, 0x14u, 3u);
        }
        writeU32(addOffset(actor, 0x3a0u), 0u);
        callGuest<void>(kDestroyTrivialObjectAddr, config.ptr(), 2u);
        return 1u;
    }

    if (physNow != nullptr) {
        botw::GuestLocal<SafeStringRaw> key1;
        key1->cstr = guestAddrToPtr(kPhysBodyKeyAddr);
        key1->vtbl = kSafeStringVtblAddr;
        u8* body = callGuest<u8*>(kFindPhysBodyAddr, physNow, key1.ptr());
        if (body != nullptr) {
            botw::GuestLocal<SafeStringRaw> key2;
            key2->cstr = guestAddrToPtr(kPhysBodyKeyAddr);
            key2->vtbl = kSafeStringVtblAddr;
            u32 subBody = callGuest<u32>(kFindPhysBodySubAddr, body, key2.ptr());
            if (subBody == 0u && readU32(addOffset(body, 0x0cu)) != 0u) {
                subBody = readU32(readPtr(addOffset(body, 0x14u)));
            }
            writeU32(addOffset(actor, 0xf4u), subBody);
        }

        const u32 linkF8 =
            callGuest<u32>(kQueryPhysLinkF8Addr, actor, guestAddrToPtr(kPhysLinkStrF8Addr), 0u);
        writeU32(addOffset(actor, 0xf8u), linkF8);

        if (callGuest<u32>(kCheckActorTagAddr, actor, 0x8e8a8052u) != 0u) {
            callGuest<void>(kSetPhysTagFlagAddr, readPtr(addOffset(actor, 0x3a0u)), 1u);
        }
    }

    callGuest<void>(kDestroyTrivialObjectAddr, config.ptr(), 2u);
    return 1u;
#endif
}

void updateActorFadeAndDrawState037a335c(u8* actor) {
#if !BOTW_GUEST_LAYOUT
    (void)actor;
#else
    using namespace detail_unit037b2e5c_part2;

    botw::GuestLocal<botw::be<f32>> targetAlphaLocal;
    botw::GuestLocal<botw::be<s32>> modeLocal;
    *modeLocal = 0;

    const u32 specialMode = callGuest<u32>(kCheckSpecialFadeModeAddr, actor);
    const f32 floatOne = readGuestF32(kFloatOneAddr);
    const u8 fadeReq = readU8(addOffset(actor, 0x435u));

    f32 targetAlpha = floatOne;
    if (specialMode == 0u) {
        if (fadeReq == 0u) {
            *targetAlphaLocal = floatOne;
        } else {
            const u8 curReq = readU8(addOffset(actor, 0x435u));
            u32 slotOff = 0x38cu;
            if (curReq == 1u) {
                slotOff = 0x374u;
            } else if (curReq == 2u) {
                slotOff = 0x37cu;
            } else if (curReq == 3u) {
                slotOff = 0x384u;
            }
            vcallGuest<void>(actor, 0xe8u, slotOff, targetAlphaLocal.ptr(), modeLocal.ptr());
            targetAlpha = static_cast<f32>(*targetAlphaLocal);
        }
    } else {
        targetAlpha = fadeReq == 0u ? floatOne : readGuestF32(kSpecialFadeTargetAddr);
        *modeLocal = 2;
        *targetAlphaLocal = targetAlpha;
    }

    const f32 curAlpha = readF32(addOffset(actor, 0x334u));
    writeU8(addOffset(actor, 0x435u), 0u);
    if (!(curAlpha == targetAlpha)) {
        const s32 mode = static_cast<s32>(*modeLocal);
        if (mode == 0) {
            const f32 denom = static_cast<f32>(
                static_cast<f64>(static_cast<s32>(readGuestU32(kFadeFrameCountGlobalAddr))));
            const f32 invDenom = floatOne / denom;
            const f32 delta = getCurrentCoreFrameDelta(readGuestPtr(kFrameDeltaMgrGlobalAddr));
            callGuest<void>(kApproachFloatAddr, addOffset(actor, 0x334u),
                            static_cast<f32>(*targetAlphaLocal), invDenom * delta);
            writeU8(addOffset(actor, 0x436u), 1u);
        } else if (mode == 1) {
            const f32 stepLimit = readGuestF32(kFadeStepCountAddr);
            const std::array<f32, 2> steps = {
                readGuestF32(kFadeStep0Addr),
                readGuestF32(kFadeStep1Addr),
            };
            bool updated = false;
            s32 idx = 0;
            do {
                if (curAlpha > steps[static_cast<std::size_t>(idx)]) {
                    writeF32(addOffset(actor, 0x334u), steps[static_cast<std::size_t>(idx)]);
                    writeU8(addOffset(actor, 0x436u), 1u);
                    updated = true;
                    break;
                }
                ++idx;
            } while (static_cast<f32>(static_cast<f64>(idx)) < stepLimit);
            if (!updated) {
                writeF32(addOffset(actor, 0x334u), targetAlpha);
                writeU8(addOffset(actor, 0x436u), 1u);
            }
        } else {
            writeF32(addOffset(actor, 0x334u), targetAlpha);
            writeU8(addOffset(actor, 0x436u), 1u);
        }
    }

    const f32 floatZero = readGuestF32(kFloatZeroAddr);
    if (readF32(addOffset(actor, 0x344u)) > floatZero) {
        const f32 delta = getCurrentCoreFrameDelta(readGuestPtr(kFrameDeltaMgrGlobalAddr));
        callGuest<void>(kApproachFloatAddr, addOffset(actor, 0x344u), floatZero, delta);
    }

    const bool hasDrawReq = readU32(addOffset(actor, 0x43cu)) != 0u;
    if (hasDrawReq || readS32(addOffset(actor, 0x440u)) > 0 ||
        readS8(addOffset(actor, 0x434u)) != 0) {
        if (readPtr(addOffset(actor, 0x330u)) == nullptr) {
            writeF32(addOffset(actor, 0x338u), floatZero);
        } else {
            const f32 denom = static_cast<f32>(
                static_cast<f64>(static_cast<s32>(readGuestU32(kFadeFrameCountGlobalAddr))));
            const f32 invDenom = floatOne / denom;
            const f32 delta = getCurrentCoreFrameDelta(readGuestPtr(kFrameDeltaMgrGlobalAddr));
            callGuest<void>(kApproachFloatAddr, addOffset(actor, 0x338u), floatZero,
                            invDenom * delta);
            if (readF32(addOffset(actor, 0x338u)) > floatZero) {
                if (callGuest<u32>(kCheckFarModeFlagAddr, actor) == 0u ||
                    callGuest<u32>(kCheckDistFlagAddr, actor) != 0u) {
                    writeU8(addOffset(actor, 0x436u), 1u);
                }
                return;
            }
        }

        if (hasDrawReq) {
            callGuest<void>(kClearDrawReqAddr, actor, 0u);
            return;
        }
        if (readS32(addOffset(actor, 0x440u)) > 0) {
            for (u32 bit = 0u; bit < 4u; ++bit) {
                if (((readU32(addOffset(actor, 0x440u)) >> bit) & 1u) != 0u) {
                    callGuest<void>(kHandleDrawBitAddr, actor, bit);
                }
            }
            return;
        }
        if (readS8(addOffset(actor, 0x434u)) == 1) {
            botw::GuestLocal<botw::be<u32>> msgId;
            *msgId = 0x03000010u;
            callGuest<void>(kForwardMsgOffset980Addr, actor, readU32(addOffset(actor, 0x3d8u)),
                            msgId.ptr(), 0u, 1u);
            writeU8(addOffset(actor, 0x434u), 2u);
            return;
        }
        return;
    }

    if (readF32(addOffset(actor, 0x338u)) < floatOne) {
        if (readF32(addOffset(actor, 0x344u)) > floatZero) {
            if (callGuest<u32>(kCheckFarModeFlagAddr, actor) == 0u ||
                callGuest<u32>(kCheckDistFlagAddr, actor) != 0u) {
                writeU8(addOffset(actor, 0x436u), 1u);
            }
            return;
        }
        if (readPtr(addOffset(actor, 0x330u)) == nullptr) {
            writeF32(addOffset(actor, 0x338u), floatOne);
            writeU8(addOffset(actor, 0x436u), 1u);
        } else {
            const f32 denom = static_cast<f32>(
                static_cast<f64>(static_cast<s32>(readGuestU32(kFadeFrameCountGlobalAddr))));
            const f32 invDenom = floatOne / denom;
            const f32 delta = getCurrentCoreFrameDelta(readGuestPtr(kFrameDeltaMgrGlobalAddr));
            callGuest<void>(kApproachFloatAddr, addOffset(actor, 0x338u), floatOne,
                            invDenom * delta);
            writeU8(addOffset(actor, 0x436u), 1u);
        }
    }
#endif
}

} // namespace ksys

BOTW_EXPORT(0x0379e3d4, &ksys::checkActorSleepOrDelete0379e3d4);
BOTW_EXPORT(0x037ace20, &ksys::initActorModel037ace20);
BOTW_EXPORT(0x037a8b58, &ksys::initActorPhysics037a8b58);
BOTW_EXPORT(0x037a335c, &ksys::updateActorFadeAndDrawState037a335c);
