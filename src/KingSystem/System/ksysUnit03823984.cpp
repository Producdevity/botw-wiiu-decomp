#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace {

constexpr u32 kUnit03823984SafeStringVtblAddr = 0x10263910u;
constexpr u32 kUnit03823984NullCharAddr = 0x10263a00u;

constexpr u32 kUnit03823984DefaultHeapHolderAddr = 0x1046c8b0u;
#if BOTW_GUEST_LAYOUT
constexpr u32 kUnit03823984GlobalRigCtxAddr = 0x1047c3d8u;
#endif
constexpr u32 kUnit03823984TimeDivisorBAddr = 0x1047c408u;
constexpr u32 kUnit03823984TimeDivisorAAddr = 0x1047c40cu;
constexpr u32 kUnit03823984MaxDirLenAddr = 0x1047c410u;
constexpr u32 kUnit03823984UseCustomDirAddr = 0x1047c417u;
constexpr u32 kUnit03823984AllowOverrideDirAddr = 0x1047c418u;
constexpr u32 kUnit03823984PoseModeOverrideAddr = 0x1047c43cu;
constexpr u32 kUnit03823984PoseNameCheckFlagAddr = 0x1047c444u;
constexpr u32 kUnit03823984ZeroVecAddr = 0x10549dd0u;
constexpr u32 kUnit03823984UnitScaleVecAddr = 0x10549e00u;

constexpr u32 kUnit03823984HkTlsKeyAddr = 0x1045cc14u;
constexpr u32 kUnit03823984HkMemoryRouterAddr = 0x105baf54u;
constexpr u32 kUnit03823984HkOneFloatAddr = 0x105bb120u;
constexpr u32 kUnit03823984HkHalfPairAddr = 0x105bb210u;
#if BOTW_GUEST_LAYOUT
constexpr u32 kUnit03823984HkInitBlockAddr = 0x105bb2c0u;
#endif
constexpr u32 kUnit03823984HkRefObjVtblAddr = 0x103fe8a4u;
constexpr u32 kUnit03823984HkRigInstVtblAddr = 0x103ef200u;
constexpr u32 kUnit03823984HkDontDeallocate = 0x80000000u;
constexpr u32 kUnit03823984HkInitialRefWord = 0xffff0001u;

constexpr u32 kUnit03823984ConstOneAddr = 0x10321038u;
#if BOTW_GUEST_LAYOUT
constexpr u32 kUnit03823984IdentityPair00Addr = 0x1032103cu;
constexpr u32 kUnit03823984IdentityPair10Addr = 0x10321044u;
constexpr u32 kUnit03823984IdentityPair01Addr = 0x1032104cu;
#endif
constexpr u32 kUnit03823984ConstZeroAddr = 0x10321244u;
constexpr u32 kUnit03823984ErrBadMatchCountAddr = 0x10321248u;
constexpr u32 kUnit03823984ErrMissingDataAddr = 0x10321280u;
constexpr u32 kUnit03823984ConstHalfAddr = 0x103212b0u;
constexpr u32 kUnit03823984ConstThreeAddr = 0x103212b4u;
constexpr u32 kUnit03823984ConstAxisColorAddr = 0x103212b8u;
constexpr u32 kUnit03823984DebugLabelFmtAddr = 0x103212bcu;
constexpr u32 kUnit03823984MinScaleAddr = 0x103212c4u;
constexpr u32 kUnit03823984ConstNegOneAddr = 0x103212c8u;

constexpr u32 kUnit03823984PoseZeroAddr = 0x10323108u;
constexpr u32 kUnit03823984PoseHalfAddr = 0x1032310cu;
constexpr u32 kUnit03823984PoseQuarterAddr = 0x10323110u;
constexpr u32 kUnit03823984PoseOneAddr = 0x10323114u;
constexpr u32 kUnit03823984PoseMaxBoundAddr = 0x10323118u;
constexpr u32 kUnit03823984PoseMinBoundAddr = 0x1032311cu;
constexpr u32 kUnit03823984PoseThreeAddr = 0x10323120u;
constexpr u32 kUnit03823984PosePatternStrAddr = 0x10323124u;

constexpr u32 kUnit03823984FnIsInvalidMtx = 0x0203d564u;
constexpr u32 kUnit03823984FnVec4LenSq = 0x0208dcd4u;
constexpr u32 kUnit03823984FnComposeTrsMtx = 0x02613198u;
constexpr u32 kUnit03823984FnGetDefaultHeap = 0x030aa1acu;
constexpr u32 kUnit03823984FnFormatSafeString = 0x030b0e10u;
constexpr u32 kUnit03823984FnGroupEnabled = 0x03805e64u;
constexpr u32 kUnit03823984FnToQsTransform = 0x0380469cu;
constexpr u32 kUnit03823984FnDbgGetName = 0x0380933cu;
constexpr u32 kUnit03823984FnDbgDtorStr = 0x03809328u;
constexpr u32 kUnit03823984FnDbgInitVec3 = 0x03809378u;
constexpr u32 kUnit03823984FnDbgAddVec3 = 0x038093a4u;
constexpr u32 kUnit03823984FnDbgScaleVec3 = 0x038093e8u;
constexpr u32 kUnit03823984FnDbgInitDrawCtx = 0x03809424u;
constexpr u32 kUnit03823984FnDbgGetAxis = 0x03809468u;
constexpr u32 kUnit03823984FnDbgGetPos = 0x0380948cu;
constexpr u32 kUnit03823984FnDbgSetColor = 0x038094a8u;
constexpr u32 kUnit03823984FnDbgFormatLabel = 0x03809550u;
constexpr u32 kUnit03823984FnDbgDtorLabel = 0x038096c0u;
constexpr u32 kUnit03823984FnDbgDrawPoint = 0x038098e0u;
constexpr u32 kUnit03823984FnDbgGetBoneName = 0x038099ecu;
constexpr u32 kUnit03823984FnGetSlotName = 0x0380b5ecu;
constexpr u32 kUnit03823984FnGetRigTarget = 0x03822430u;
constexpr u32 kUnit03823984FnSetBodyFlag = 0x0394b4e8u;
constexpr u32 kUnit03823984FnBuildRigInit = 0x0394cf04u;
constexpr u32 kUnit03823984FnVec3Length = 0x03c6fcf0u;
constexpr u32 kUnit03823984FnVec3Cross = 0x03c6fc8cu;
constexpr u32 kUnit03823984FnMtxRotateVec = 0x03c6fe08u;
constexpr u32 kUnit03823984FnActivateObj = 0x03ce1690u;
constexpr u32 kUnit03823984FnApplyTransformPair = 0x03ce1930u;
constexpr u32 kUnit03823984FnLoadContainer = 0x03ce277cu;
constexpr u32 kUnit03823984FnInitLoader = 0x03ce2a90u;
constexpr u32 kUnit03823984FnSetObjState = 0x03ce3608u;
constexpr u32 kUnit03823984FnAttachRigInst = 0x03ce3aecu;
constexpr u32 kUnit03823984FnFinalizeRigInit = 0x03ce55d0u;
constexpr u32 kUnit03823984FnFinalizeGroup = 0x03ceaf34u;
constexpr u32 kUnit03823984FnSubStateReset = 0x03cebb90u;
constexpr u32 kUnit03823984FnSubStateClear = 0x03cebc98u;
constexpr u32 kUnit03823984FnSubStateBegin = 0x03cebcb0u;
constexpr u32 kUnit03823984FnSubStateStep = 0x03cebdb8u;
constexpr u32 kUnit03823984FnSkelLookup = 0x03e5f8d0u;
constexpr u32 kUnit03823984FnSkelTypeInfo = 0x03e5fad4u;
constexpr u32 kUnit03823984FnPoseCalcModelSpace = 0x03e60e74u;
constexpr u32 kUnit03823984FnPoseReset = 0x03e6165cu;
constexpr u32 kUnit03823984FnGetPoseOutput = 0x03e61a90u;
constexpr u32 kUnit03823984FnPoseSync = 0x03e61c38u;
constexpr u32 kUnit03823984FnHkArrayReserve = 0x03f7657cu;
constexpr u32 kUnit03823984FnReadTypeId = 0x03f787e0u;
constexpr u32 kUnit03823984FnQsToMatrix = 0x03f95c3cu;
constexpr u32 kUnit03823984FnMulQsMatrix = 0x03f9f910u;
constexpr u32 kUnit03823984FnRotateInvQuat = 0x03fa2facu;
constexpr u32 kUnit03823984FnRigTypeInfo = 0x041c63dcu;
constexpr u32 kUnit03823984FnFindResByType = 0x041cf084u;
constexpr u32 kUnit03823984FnZeroMemory = 0x04211384u;
constexpr u32 kUnit03823984FnGetHkMemRouter = 0x0434d168u;

struct Unit03823984SafeString {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(Unit03823984SafeString, 0x08);

inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline s32 readGuestS32(u32 addr) { return static_cast<s32>(readGuestU32(addr)); }

inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline u8 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

inline u8* guestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

inline u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = readGuestU32(addr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u8* readPtr(const u8* ptr) { return *reinterpret_cast<const botw::gptr<u8>*>(ptr); }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writeS32(u8* ptr, s32 value) { writeU32(ptr, static_cast<u32>(value)); }

inline void writeF32(u8* ptr, f32 value) { *reinterpret_cast<botw::be<f32>*>(ptr) = value; }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void writePtr(u8* ptr, u8* value) { *reinterpret_cast<botw::gptr<u8>*>(ptr) = value; }

inline void copyRawU32(u8* dst, const u8* src) { writeU32(dst, readU32(src)); }

inline void copyRawWords(u8* dst, const u8* src, u32 wordCount) {
    for (u32 idx = 0u; idx < wordCount; ++idx) {
        copyRawU32(dst + idx * 4u, src + idx * 4u);
    }
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

template <typename R, typename... Args>
inline R vcallAt(const u8* obj, u32 vptrOffset, u32 slotOffset, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtblAddr = readU32(obj + vptrOffset);
    const u32 fnAddr = readGuestU32(vtblAddr + slotOffset);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptrOffset;
    (void)slotOffset;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>) {
        return R{};
    }
#endif
}

inline f32 negF32Bits(f32 value) {
    return std::bit_cast<f32>(std::bit_cast<u32>(value) ^ 0x80000000u);
}

inline f32 invSqrt(f32 value, f32 threeConst, f32 halfConst) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 refine = -std::fmaf(estSq, value, -threeConst);
    return refine * halfEst;
}

inline f32 reciprocalSingle(f32 value, f32 oneConst) {
    if (value == 0.0f || std::isinf(value) || std::isnan(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 est = static_cast<f32>(1.0 / static_cast<f64>(value));
    if (std::isinf(est)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 err = -std::fmaf(est, value, -oneConst);
    return std::fmaf(err, est, est);
}

inline u8* getBufferElem(const u8* bufHeader, u32 index, u32 stride) {
    const u32 count = readU32(bufHeader);
    u8* const data = readPtr(bufHeader + 0x04u);
    return index < count ? data + index * stride : data;
}

inline u8* getModelAtIndex(const u8* holder, s16 boneIndex) {
    const u32 idx = static_cast<u32>(static_cast<s32>(boneIndex));
    u8* entry = nullptr;
    if (idx < readU32(holder + 0x1cu)) {
        entry = readPtr(readPtr(holder + 0x24u) + idx * 4u);
    }
    return readPtr(entry);
}

inline void writeIdentityMat34(u8* dst) {
#if BOTW_GUEST_LAYOUT
    const u8* const pair00 = guestPtr(kUnit03823984IdentityPair00Addr);
    const u8* const pair10 = guestPtr(kUnit03823984IdentityPair10Addr);
    const u8* const pair01 = guestPtr(kUnit03823984IdentityPair01Addr);
    copyRawWords(dst + 0x00u, pair10, 2u);
    copyRawWords(dst + 0x08u, pair00, 2u);
    copyRawWords(dst + 0x10u, pair01, 2u);
    copyRawWords(dst + 0x18u, pair00, 2u);
    copyRawWords(dst + 0x20u, pair00, 2u);
    copyRawWords(dst + 0x28u, pair10, 2u);
#else
    for (u32 idx = 0u; idx < 12u; ++idx) {
        writeF32(dst + idx * 4u, 0.0f);
    }
    writeF32(dst + 0x00u, 1.0f);
    writeF32(dst + 0x14u, 1.0f);
    writeF32(dst + 0x28u, 1.0f);
#endif
}

inline s32 calcSafeStringLength(u32 strAddr, u8 terminator) {
    if (strAddr == 0u) {
        return 0;
    }
    const u8* cursor = guestPtr(strAddr);
    if (cursor == nullptr || readU8(cursor) == terminator) {
        return 0;
    }
    s32 length = 0;
    for (;;) {
        ++length;
        ++cursor;
        if (length > 0x80000) {
            return 0;
        }
        if (readU8(cursor) == terminator) {
            return length;
        }
    }
}

inline bool isOffsetInRange(const u8* pos, const u8* origin, f32 minBound, f32 maxBound) {
    const f32 dx = readF32(pos + 0x00u) - readF32(origin + 0x00u);
    if (minBound > dx || dx > maxBound) {
        return false;
    }
    const f32 dy = readF32(pos + 0x04u) - readF32(origin + 0x04u);
    if (minBound > dy || dy > maxBound) {
        return false;
    }
    const f32 dz = readF32(pos + 0x08u) - readF32(origin + 0x08u);
    if (minBound > dz) {
        return false;
    }
    return dz <= maxBound;
}

inline void hkArrayEnsureCapacity(u8* hkRouter, u8* arrayPtr, s32 reqCap, u32 elemSize) {
    const s32 currentCap = static_cast<s32>(readU32(arrayPtr + 0x08u) & 0x3fffffffu);
    if (currentCap < reqCap) {
        callVoid(kUnit03823984FnHkArrayReserve, hkRouter, arrayPtr, static_cast<u32>(reqCap),
                 elemSize);
    }
}

inline void hkArrayGrowAndSetSize(u8* hkRouter, u8* arrayPtr, s32 newSize, u32 elemSize,
                                  bool updateSize) {
    const s32 currentCap = static_cast<s32>(readU32(arrayPtr + 0x08u) & 0x3fffffffu);
    if (currentCap < newSize) {
        const s32 doubledCap = currentCap * 2;
        const s32 targetCap = newSize > doubledCap ? newSize : doubledCap;
        callVoid(kUnit03823984FnHkArrayReserve, hkRouter, arrayPtr, static_cast<u32>(targetCap),
                 elemSize);
    }
    if (updateSize) {
        writeS32(arrayPtr + 0x04u, newSize);
    }
}

inline void hkArrayDestroy(u8* hkRouter, u8* arrayPtr, u32 elemSize) {
    const u32 capAndFlags = readU32(arrayPtr + 0x08u);
    writeU32(arrayPtr + 0x04u, 0u);
    if ((capAndFlags & kUnit03823984HkDontDeallocate) == 0u) {
        const u32 byteSize = (capAndFlags & 0x3fffffffu) * elemSize;
        vcallAt<void>(hkRouter, 0x00u, 0x2cu, readPtr(arrayPtr + 0x00u), byteSize);
    }
    writeU32(arrayPtr + 0x08u, kUnit03823984HkDontDeallocate);
    writeU32(arrayPtr + 0x00u, 0u);
}

inline void hkInitEmptyArray(u8* arrayPtr) {
    writeU32(arrayPtr + 0x00u, 0u);
    writeU32(arrayPtr + 0x04u, 0u);
    writeU32(arrayPtr + 0x08u, kUnit03823984HkDontDeallocate);
}

inline void hkReleaseRefObj(u8* refObj) {
    const u32 refWord = readU32(refObj + 0x04u);
    if ((refWord >> 16u) == 0u) {
        return;
    }
    const u32 current = readU32(refObj + 0x04u);
    const u32 nextLow = (current - 1u) & 0xffffu;
    const u32 updated = (current & 0xffff0000u) | nextLow;
    writeU32(refObj + 0x04u, updated);
    if (nextLow == 0u) {
        vcallAt<void>(refObj, 0x00u, 0x24u);
    }
}

inline void writeBoneWorldRow(u8* dst, f32 x, f32 y, f32 z, f32 w) {
    writeF32(dst + 0x00u, x);
    writeF32(dst + 0x04u, y);
    writeF32(dst + 0x08u, z);
    writeF32(dst + 0x0cu, w);
}

inline void clampAndScaleVec3(u8* vec, f32 lenSq, f32 zeroConst, f32 halfConst, f32 threeConst,
                              f32 maxLen) {
    if (lenSq > zeroConst) {
        const f32 inv = invSqrt(lenSq, threeConst, halfConst);
        const f32 scaledLen = lenSq * inv;
        const f32 clampedLen = (maxLen - scaledLen) >= 0.0f ? scaledLen : maxLen;
        writeF32(vec + 0x00u, (readF32(vec + 0x00u) * inv) * clampedLen);
        writeF32(vec + 0x04u, (readF32(vec + 0x04u) * inv) * clampedLen);
        writeF32(vec + 0x08u, (readF32(vec + 0x08u) * inv) * clampedLen);
        return;
    }
    const f32 clampedLen = (maxLen - lenSq) >= 0.0f ? lenSq : maxLen;
    writeF32(vec + 0x00u, readF32(vec + 0x00u) * clampedLen);
    writeF32(vec + 0x04u, readF32(vec + 0x04u) * clampedLen);
    writeF32(vec + 0x08u, readF32(vec + 0x08u) * clampedLen);
}

inline f32 calcVec3LenSq(const u8* vec) {
    const f32 vx = readF32(vec + 0x00u);
    const f32 vy = readF32(vec + 0x04u);
    const f32 vz = readF32(vec + 0x08u);
    const f32 ySq = vy * vy;
    const f32 xySq = std::fmaf(vx, vx, ySq);
    return std::fmaf(vz, vz, xySq);
}

inline void normalizeVec3IfPositive(u8* vec, f32 lenSq, f32 zeroConst, f32 halfConst,
                                    f32 threeConst) {
    if (lenSq > zeroConst) {
        const f32 inv = invSqrt(lenSq, threeConst, halfConst);
        writeF32(vec + 0x00u, readF32(vec + 0x00u) * inv);
        writeF32(vec + 0x04u, readF32(vec + 0x04u) * inv);
        writeF32(vec + 0x08u, readF32(vec + 0x08u) * inv);
    }
}

inline void packQsTransformForMatrix(u8* outScale, u8* outRot, u8* outTrans,
                                     const u8* qsTransform) {
    copyRawWords(outScale, qsTransform + 0x20u, 3u);
    copyRawWords(outRot, qsTransform + 0x10u, 4u);
    copyRawWords(outTrans, qsTransform + 0x00u, 3u);
}

} // namespace

namespace ksys {

void updateRigDebugAndDelta_03804c20(u8* self, u32 groupIdx, u32 flagArg) {
    u8* const rig = readPtr(self + 0x5cu);
    if (rig == nullptr || readPtr(rig + 0x14u) == nullptr) {
        return;
    }

    u8* const group = getBufferElem(self + 0x0cu, groupIdx, 44u);
    const u32 flags = flagArg | ((readU32(group + 0x0cu) >> 14u) & 1u);

    u8* const rigElem = getBufferElem(rig + 0x0cu, groupIdx, 56u);
    const u32 idxA = readU32(rigElem + 0x30u);
    const u32 idxB = readU32(rigElem + 0x34u);
    u8* const outer = getBufferElem(rig + 0x04u, groupIdx, 8u);
    u8* const mid = getBufferElem(outer, idxA, 8u);
    u8* const node = getBufferElem(mid, idxB, 120u);
    u8* const bonePair = node + 0x3cu;

    botw::GuestLocal<std::array<u8, 80>> transformABuf{};
    botw::GuestLocal<std::array<u8, 80>> transformBBuf{};
    botw::GuestLocal<std::array<u8, 48>> matBuf{};
    botw::GuestLocal<std::array<u8, 16>> invRotOutBuf{};
    botw::GuestLocal<std::array<u8, 48>> deltaBuf{};
    botw::GuestLocal<std::array<u8, 64>> srcMtxBuf{};
    botw::GuestLocal<std::array<u8, 64>> dstMtxBuf{};

    u8* const transformA = transformABuf.ptr()->data();
    u8* const transformB = transformBBuf.ptr()->data();
    callVoid(kUnit03823984FnToQsTransform, transformA, rigElem);

    u8* const model = getModelAtIndex(readPtr(rig + 0x14u), readS16(bonePair + 0x00u));
    vcallAt<void>(model, 0x74u, 0x74u, matBuf.ptr()->data(),
                  static_cast<s32>(readS16(bonePair + 0x02u)));
    callVoid(kUnit03823984FnToQsTransform, transformB, matBuf.ptr()->data());

    if (flags != 0u) {
        u8* const obj0 = readPtr(group + 0x00u);
        u8* const inner = readPtr(readPtr(obj0 + 0x14u));
        if (inner != nullptr) {
            const s32 count = readS32(inner + 0x10u);
            for (s32 idx = 0; idx < count; ++idx) {
            }
        }
    }

    botw::GuestLocal<u8> applyFlag{};
    *applyFlag.ptr() = 1u;
    callVoid(kUnit03823984FnApplyTransformPair, readPtr(group + 0x00u), transformA, transformB,
             applyFlag.ptr());

    u8* const invRotOut = invRotOutBuf.ptr()->data();
    callVoid(kUnit03823984FnRotateInvQuat, invRotOut, transformA + 0x10u, transformA);

    const f32 oneConst = readGuestF32(kUnit03823984ConstOneAddr);
    const u32 zeroBits = readGuestU32(kUnit03823984ConstZeroAddr);
    const f32 zeroConst = std::bit_cast<f32>(zeroBits);
    const f32 halfX = readGuestF32(kUnit03823984HkHalfPairAddr);

    const f32 negTx = negF32Bits(readF32(invRotOut + 0x00u));
    const f32 negTy = negF32Bits(readF32(invRotOut + 0x04u));
    const f32 negTz = negF32Bits(readF32(invRotOut + 0x08u));
    const f32 negTw = negF32Bits(readF32(invRotOut + 0x0cu));

    const f32 invAx = negF32Bits(readF32(transformA + 0x10u));
    const f32 invAy = negF32Bits(readF32(transformA + 0x14u));
    const f32 invAz = negF32Bits(readF32(transformA + 0x18u));
    const f32 invAw = readF32(transformA + 0x1cu);

    const f32 invScaleX = reciprocalSingle(readF32(transformA + 0x20u), oneConst);
    const f32 invScaleY = reciprocalSingle(readF32(transformA + 0x24u), oneConst);
    const f32 invScaleZ = reciprocalSingle(readF32(transformA + 0x28u), oneConst);
    const f32 invScaleW = zeroConst;

    const f32 qbX = readF32(transformB + 0x10u);
    const f32 qbY = readF32(transformB + 0x14u);
    const f32 qbZ = readF32(transformB + 0x18u);
    const f32 qbW = readF32(transformB + 0x1cu);

    const f32 qbWSq = qbW * qbW;
    const f32 diagCoeffX = qbWSq - halfX;
    const f32 dotXY0 = qbX * negTx;
    const f32 dotXY1 = qbY * negTy;
    const f32 dotSum0 = std::fmaf(qbZ, negTz, dotXY0);
    const f32 dot = dotSum0 + dotXY1;

    const f32 crossBaseX = qbX * negTy;
    const f32 crossBaseY = qbY * negTx;
    const f32 crossZ = crossBaseX - crossBaseY;
    const f32 crossW = crossBaseY - crossBaseY;

    const f32 crossPreX = negTx * qbZ - qbX * negTz;
    const f32 crossPreY = negTy * qbZ - qbY * negTz;
    const f32 crossX = negF32Bits(crossPreY);
    const f32 crossY = crossPreX;

    const f32 termX = std::fmaf(qbX, dot, negTx * diagCoeffX);
    const f32 termY = std::fmaf(qbY, dot, negTy * diagCoeffX);
    const f32 termZ = std::fmaf(qbZ, dot, negTz * diagCoeffX);
    const f32 termW = std::fmaf(qbW, dot, negTw * diagCoeffX);

    const f32 scaledRotX = std::fmaf(crossX, qbW, termX);
    const f32 scaledRotY = std::fmaf(crossY, qbW, termY);
    const f32 scaledRotZ = std::fmaf(crossZ, qbW, termZ);
    const f32 scaledRotW = std::fmaf(crossW, qbW, termW);

    u8* const delta = deltaBuf.ptr()->data();
    writeF32(delta + 0x00u, readF32(transformB + 0x00u) + (scaledRotX + scaledRotX));
    writeF32(delta + 0x04u, readF32(transformB + 0x04u) + (scaledRotY + scaledRotY));
    writeF32(delta + 0x08u, readF32(transformB + 0x08u) + (scaledRotZ + scaledRotZ));
    writeF32(delta + 0x0cu, readF32(transformB + 0x0cu) + (scaledRotW + scaledRotW));

    const f32 qCrossPreX = invAx * qbZ - qbX * invAz;
    const f32 qCrossPreY = invAy * qbZ - qbY * invAz;
    const f32 qCrossX = negF32Bits(qCrossPreY);
    const f32 qCrossY = qCrossPreX;
    const f32 qCrossZ = qbX * invAy - qbY * invAx;

    const f32 qOutX = std::fmaf(qbX, invAw, std::fmaf(invAx, qbW, qCrossX));
    const f32 qOutY = std::fmaf(qbY, invAw, std::fmaf(invAy, qbW, qCrossY));
    const f32 qOutZ = std::fmaf(qbZ, invAw, std::fmaf(invAz, qbW, qCrossZ));
    const f32 qDotBase0 = qbX * invAx;
    const f32 qDotBase1 = qbY * invAy;
    const f32 qDot = std::fmaf(qbZ, invAz, qDotBase0) + qDotBase1;
    const f32 qOutW = qbW * invAw - qDot;

    writeF32(delta + 0x10u, qOutX);
    writeF32(delta + 0x14u, qOutY);
    writeF32(delta + 0x18u, qOutZ);
    writeF32(delta + 0x1cu, qOutW);

    writeF32(delta + 0x20u, readF32(transformB + 0x20u) * invScaleX);
    writeF32(delta + 0x24u, readF32(transformB + 0x24u) * invScaleY);
    writeF32(delta + 0x28u, readF32(transformB + 0x28u) * invScaleZ);
    writeF32(delta + 0x2cu, readF32(transformB + 0x2cu) * invScaleW);

    u8* const ragdollObj = readPtr(getBufferElem(self + 0x0cu, groupIdx, 44u));
    if (ragdollObj == nullptr) {
        return;
    }

    const u32 oneBits = readGuestU32(kUnit03823984HkOneFloatAddr);
    const s32 chainCount = readS32(ragdollObj + 0x30u);
    for (s32 chainIdx = 0; chainIdx < chainCount; ++chainIdx) {
        u8* const chain = readPtr(readPtr(ragdollObj + 0x2cu) + static_cast<u32>(chainIdx) * 4u);
        if (chain == nullptr) {
            return;
        }
        const s32 nodeCount = readS32(chain + 0x0cu);
        for (s32 nodeIdx = 0; nodeIdx < nodeCount; ++nodeIdx) {
            u8* const grpOuter = getBufferElem(rig + 0x04u, groupIdx, 8u);
            u8* const grpMid = getBufferElem(grpOuter, static_cast<u32>(chainIdx), 8u);
            u8* const grpNode = getBufferElem(grpMid, static_cast<u32>(nodeIdx), 120u);
            if (readU8(grpNode + 0x68u) == 0u) {
                continue;
            }
            u8* const boneMtx = readPtr(chain + 0x08u) + static_cast<u32>(nodeIdx) * 64u;
            u8* const srcMtx = srcMtxBuf.ptr()->data();
            u8* const dstMtx = dstMtxBuf.ptr()->data();
            copyRawWords(srcMtx, boneMtx, 16u);
            callVoid(kUnit03823984FnMulQsMatrix, dstMtx, delta, srcMtx);
            u8* const boneOut = readPtr(chain + 0x08u) + static_cast<u32>(nodeIdx) * 64u;
            copyRawWords(boneOut, dstMtx, 16u);
            writeU32(boneOut + 0x0cu, zeroBits);
            writeU32(boneOut + 0x1cu, zeroBits);
            writeU32(boneOut + 0x2cu, zeroBits);
            writeU32(boneOut + 0x3cu, oneBits);
        }
    }

    if (flags == 0u) {
        return;
    }

    u8* const obj0 = readPtr(group + 0x00u);
    u8* const inner = readPtr(readPtr(obj0 + 0x14u));
    if (inner != nullptr) {
        const s32 count = readS32(inner + 0x10u);
        for (s32 idx = 0; idx < count; ++idx) {
        }
    }

    botw::GuestLocal<std::array<u8, 12>> scaleArrBuf{};
    botw::GuestLocal<std::array<u8, 16>> rotArrBuf{};
    botw::GuestLocal<std::array<u8, 12>> transArrBuf{};
    botw::GuestLocal<std::array<u8, 48>> composedMtxBuf{};
    botw::GuestLocal<std::array<u8, 48>> activeMtxBuf{};
    botw::GuestLocal<std::array<u8, 12>> posABuf{};
    botw::GuestLocal<std::array<u8, 12>> posBBuf{};
    botw::GuestLocal<std::array<u8, 12>> axisXBuf{};
    botw::GuestLocal<std::array<u8, 12>> axisYBuf{};
    botw::GuestLocal<std::array<u8, 12>> axisZBuf{};
    botw::GuestLocal<std::array<u8, 12>> tipPosBuf{};
    botw::GuestLocal<std::array<u8, 12>> diffPosBuf{};
    botw::GuestLocal<std::array<u8, 16>> colorBuf{};
    botw::GuestLocal<std::array<u8, 4>> drawCtxBuf{};
    botw::GuestLocal<std::array<u8, 8>> boneNameStrBuf{};
    botw::GuestLocal<std::array<u8, 80>> formattedLabelBuf{};

    packQsTransformForMatrix(scaleArrBuf.ptr()->data(), rotArrBuf.ptr()->data(),
                             transArrBuf.ptr()->data(), transformA);
    callVoid(kUnit03823984FnComposeTrsMtx, composedMtxBuf.ptr()->data(), scaleArrBuf.ptr()->data(),
             rotArrBuf.ptr()->data(), transArrBuf.ptr()->data());
    copyRawWords(activeMtxBuf.ptr()->data(), composedMtxBuf.ptr()->data(), 12u);

    copyRawU32(posABuf.ptr()->data() + 0x00u, activeMtxBuf.ptr()->data() + 0x0cu);
    copyRawU32(posABuf.ptr()->data() + 0x04u, activeMtxBuf.ptr()->data() + 0x1cu);
    copyRawU32(posABuf.ptr()->data() + 0x08u, activeMtxBuf.ptr()->data() + 0x2cu);

    packQsTransformForMatrix(scaleArrBuf.ptr()->data(), rotArrBuf.ptr()->data(),
                             transArrBuf.ptr()->data(), transformB);
    callVoid(kUnit03823984FnComposeTrsMtx, composedMtxBuf.ptr()->data(), scaleArrBuf.ptr()->data(),
             rotArrBuf.ptr()->data(), transArrBuf.ptr()->data());
    copyRawWords(activeMtxBuf.ptr()->data(), composedMtxBuf.ptr()->data(), 12u);

    u8* const activeMtx = activeMtxBuf.ptr()->data();
    u8* const posA = posABuf.ptr()->data();
    u8* const posB = posBBuf.ptr()->data();
    u8* const axisX = axisXBuf.ptr()->data();
    u8* const axisY = axisYBuf.ptr()->data();
    u8* const axisZ = axisZBuf.ptr()->data();
    u8* const tipPos = tipPosBuf.ptr()->data();
    u8* const diffPos = diffPosBuf.ptr()->data();
    u8* const color = colorBuf.ptr()->data();
    u8* const drawCtx = drawCtxBuf.ptr()->data();

    callVoid(kUnit03823984FnDbgGetPos, activeMtx, posB);
    callVoid(kUnit03823984FnDbgInitVec3, axisX);
    callVoid(kUnit03823984FnDbgInitVec3, axisY);
    callVoid(kUnit03823984FnDbgInitVec3, axisZ);

    callVoid(kUnit03823984FnDbgDrawPoint, activeMtx, transformA);
    callVoid(kUnit03823984FnDbgGetPos, activeMtx, posA);
    callVoid(kUnit03823984FnDbgDrawPoint, activeMtx, transformA);
    callVoid(kUnit03823984FnDbgGetAxis, activeMtx, axisX, 0u);
    callVoid(kUnit03823984FnDbgDrawPoint, activeMtx, transformA);
    callVoid(kUnit03823984FnDbgGetAxis, activeMtx, axisY, 1u);
    callVoid(kUnit03823984FnDbgDrawPoint, activeMtx, transformA);
    callVoid(kUnit03823984FnDbgGetAxis, activeMtx, axisZ, 2u);

    const f32 axisColorVal = readGuestF32(kUnit03823984ConstAxisColorAddr);
    auto fetchDrawMgr = []() -> u8* {
#if BOTW_GUEST_LAYOUT
        return readPtr(readGuestPtr(kUnit03823984GlobalRigCtxAddr) + 0x22cu);
#else
        return nullptr;
#endif
    };

    callVoid(kUnit03823984FnDbgInitDrawCtx, drawCtx, fetchDrawMgr());
    callVoid(kUnit03823984FnDbgAddVec3, tipPos, posA, axisX);
    callVoid(kUnit03823984FnDbgSetColor, color, axisColorVal, zeroConst, zeroConst, oneConst);

    callVoid(kUnit03823984FnDbgInitDrawCtx, drawCtx, fetchDrawMgr());
    callVoid(kUnit03823984FnDbgAddVec3, tipPos, posA, axisY);
    callVoid(kUnit03823984FnDbgSetColor, color, zeroConst, axisColorVal, zeroConst, oneConst);

    callVoid(kUnit03823984FnDbgInitDrawCtx, drawCtx, fetchDrawMgr());
    callVoid(kUnit03823984FnDbgAddVec3, tipPos, posA, axisZ);
    callVoid(kUnit03823984FnDbgSetColor, color, zeroConst, zeroConst, axisColorVal, oneConst);

    callVoid(kUnit03823984FnDbgInitDrawCtx, drawCtx, fetchDrawMgr());
    callVoid(kUnit03823984FnDbgDrawPoint, activeMtx, transformB);
    callVoid(kUnit03823984FnDbgInitDrawCtx, drawCtx, fetchDrawMgr());
    callVoid(kUnit03823984FnDbgInitDrawCtx, drawCtx, fetchDrawMgr());
    callVoid(kUnit03823984FnDbgAddVec3, diffPos, posA, posB);
    callVoid(kUnit03823984FnDbgScaleVec3, tipPos, diffPos,
             readGuestF32(kUnit03823984ConstHalfAddr));

    callVoid(kUnit03823984FnDbgGetBoneName, readPtr(rig + 0x14u), boneNameStrBuf.ptr()->data(),
             bonePair);
    u8* const slotName = callPtr(kUnit03823984FnGetSlotName, readPtr(self + 0x04u), groupIdx);
    u8* const boneName = callPtr(kUnit03823984FnDbgGetName, boneNameStrBuf.ptr()->data());
    callVoid(kUnit03823984FnDbgFormatLabel, formattedLabelBuf.ptr()->data(),
             guestPtr(kUnit03823984DebugLabelFmtAddr), slotName, boneName);
    callVoid(kUnit03823984FnDbgDtorLabel, formattedLabelBuf.ptr()->data(), 0u);
    callVoid(kUnit03823984FnDbgDtorStr, boneNameStrBuf.ptr()->data(), 2u);
}

void syncRigGroupMatrices_03805e90(u8* self, u32 groupIdx, const u8* refPos, f32 maxDist) {
    u8* const rig = readPtr(self + 0x5cu);
    if (rig == nullptr) {
        return;
    }
    u8* const skelHolder = readPtr(rig + 0x14u);
    if (skelHolder == nullptr) {
        return;
    }

    u8* const rigElem = getBufferElem(rig + 0x0cu, groupIdx, 56u);
    const u32 idxA = readU32(rigElem + 0x30u);
    const u32 idxB = readU32(rigElem + 0x34u);
    u8* const outer = getBufferElem(rig + 0x04u, groupIdx, 8u);
    u8* const mid = getBufferElem(outer, idxA, 8u);
    u8* const inner = getBufferElem(mid, idxB, 120u);
    u8* const model = getModelAtIndex(skelHolder, readS16(inner + 0x3cu));
    vcallAt<void>(model, 0x74u, 0x74u, rigElem, static_cast<s32>(readS16(inner + 0x3eu)));

    u8* const group = getBufferElem(self + 0x0cu, groupIdx, 44u);
    u8* const ragdollObj = readPtr(group + 0x00u);
    if (ragdollObj == nullptr) {
        return;
    }

    const s32 chainCount = readS32(ragdollObj + 0x30u);
#if BOTW_GUEST_LAYOUT
    u8* const worldOrigin = readGuestPtr(kUnit03823984GlobalRigCtxAddr) + 0x2d4u;
#endif
    if (chainCount <= 0) {
        return;
    }

    const f32 oneConst = readGuestF32(kUnit03823984ConstOneAddr);
    const f32 threeConst = readGuestF32(kUnit03823984ConstThreeAddr);
    const f32 halfConst = readGuestF32(kUnit03823984ConstHalfAddr);
    const f32 negOneConst = readGuestF32(kUnit03823984ConstNegOneAddr);
    const f32 zeroConst = readGuestF32(kUnit03823984ConstZeroAddr);

    botw::GuestLocal<std::array<u8, 48>> matBuf{};
    botw::GuestLocal<std::array<u8, 12>> col0Buf{};
    botw::GuestLocal<std::array<u8, 12>> col1Buf{};
    botw::GuestLocal<std::array<u8, 12>> col2Buf{};
    botw::GuestLocal<std::array<u8, 12>> posBuf{};
    botw::GuestLocal<std::array<u8, 12>> cross01Buf{};
    botw::GuestLocal<std::array<u8, 12>> cross20Buf{};
    botw::GuestLocal<std::array<u8, 12>> crossCopyBuf{};

    u8* const mat = matBuf.ptr()->data();
    u8* const col0 = col0Buf.ptr()->data();
    u8* const col1 = col1Buf.ptr()->data();
    u8* const col2 = col2Buf.ptr()->data();
    u8* const pos = posBuf.ptr()->data();
    u8* const cross01 = cross01Buf.ptr()->data();
    u8* const cross20 = cross20Buf.ptr()->data();
    u8* const crossCopy = crossCopyBuf.ptr()->data();

    for (s32 chainIdx = 0; chainIdx < chainCount; ++chainIdx) {
        u8* const chain = readPtr(readPtr(ragdollObj + 0x2cu) + static_cast<u32>(chainIdx) * 4u);
        if (chain == nullptr) {
            return;
        }
        const s32 nodeCount = readS32(chain + 0x0cu);
        const bool unitScale = maxDist == oneConst;

        for (s32 nodeIdx = 0; nodeIdx < nodeCount; ++nodeIdx) {
            u8* const grpOuter = getBufferElem(rig + 0x04u, groupIdx, 8u);
            u8* const grpMid = getBufferElem(grpOuter, static_cast<u32>(chainIdx), 8u);
            u8* const grpNode = getBufferElem(grpMid, static_cast<u32>(nodeIdx), 120u);

            const s16 nodeBone = readS16(grpNode + 0x3cu);
            const s16 nodeSubBone = readS16(grpNode + 0x3eu);
            if (nodeBone == -1 || nodeSubBone == -1) {
                writeIdentityMat34(mat);
            } else {
                u8* const nodeModel = getModelAtIndex(readPtr(rig + 0x14u), nodeBone);
                vcallAt<void>(nodeModel, 0x74u, 0x74u, mat, static_cast<s32>(nodeSubBone));
            }

            if ((callU32(kUnit03823984FnIsInvalidMtx, mat) & 0xffu) != 0u) {
                return;
            }

            copyRawU32(col0 + 0x00u, mat + 0x00u);
            copyRawU32(col0 + 0x04u, mat + 0x10u);
            copyRawU32(col0 + 0x08u, mat + 0x20u);

            copyRawU32(col1 + 0x00u, mat + 0x04u);
            copyRawU32(col1 + 0x04u, mat + 0x14u);
            copyRawU32(col1 + 0x08u, mat + 0x24u);

            copyRawU32(col2 + 0x00u, mat + 0x08u);
            copyRawU32(col2 + 0x04u, mat + 0x18u);
            copyRawU32(col2 + 0x08u, mat + 0x28u);

            f32 scaleX = calcVec3LenSq(col0);
            if (scaleX > zeroConst) {
                const f32 inv = invSqrt(scaleX, threeConst, halfConst);
                writeF32(col0 + 0x00u, readF32(col0 + 0x00u) * inv);
                writeF32(col0 + 0x04u, readF32(col0 + 0x04u) * inv);
                writeF32(col0 + 0x08u, readF32(col0 + 0x08u) * inv);
                scaleX = scaleX * inv;
            }
            writeF32(grpNode + 0x30u, scaleX);
            writeF32(grpNode + 0x34u, callF32(kUnit03823984FnVec3Length, col1));
            writeF32(grpNode + 0x38u, callF32(kUnit03823984FnVec3Length, col2));

            copyRawU32(pos + 0x00u, mat + 0x0cu);
            copyRawU32(pos + 0x04u, mat + 0x1cu);
            copyRawU32(pos + 0x08u, mat + 0x2cu);

            callVoid(kUnit03823984FnVec3Cross, col0, col1, cross01);
            copyRawWords(crossCopy, cross01, 3u);

            u8 flipped = 0u;
            if (readU8(grpNode + 0x69u) == 0u) {
                const f32 dotXY = readF32(col2 + 0x00u) * readF32(crossCopy + 0x00u) +
                                  readF32(col2 + 0x04u) * readF32(crossCopy + 0x04u);
                const f32 dot = std::fmaf(readF32(col2 + 0x08u), readF32(crossCopy + 0x08u), dotXY);
                if (dot < zeroConst) {
                    flipped = 1u;
                }
            }

            const f32 handedSign = flipped != 0u ? negOneConst : oneConst;
            writeF32(col2 + 0x00u, readF32(crossCopy + 0x00u) * handedSign);
            writeF32(col2 + 0x04u, readF32(crossCopy + 0x04u) * handedSign);
            writeF32(col2 + 0x08u, readF32(crossCopy + 0x08u) * handedSign);
            normalizeVec3IfPositive(col2, calcVec3LenSq(col2), zeroConst, halfConst, threeConst);

            callVoid(kUnit03823984FnVec3Cross, col2, col0, cross20);
            copyRawWords(crossCopy, cross20, 3u);
            writeF32(col1 + 0x00u, readF32(crossCopy + 0x00u) * handedSign);
            writeF32(col1 + 0x04u, readF32(crossCopy + 0x04u) * handedSign);
            writeF32(col1 + 0x08u, readF32(crossCopy + 0x08u) * handedSign);
            normalizeVec3IfPositive(col1, calcVec3LenSq(col1), zeroConst, halfConst, threeConst);

            if (flipped != 0u) {
                writeU8(grpNode + 0x6au, flipped);
                copyRawWords(grpNode + 0x5cu, col0, 3u);
                copyRawWords(grpNode + 0x6cu, col1, 3u);
            }

            const f32 c0x = readF32(col0 + 0x00u);
            const f32 c0y = readF32(col0 + 0x04u);
            const f32 c0z = readF32(col0 + 0x08u);
            const f32 c1x = readF32(col1 + 0x00u);
            const f32 c1y = readF32(col1 + 0x04u);
            const f32 c1z = readF32(col1 + 0x08u);
            const f32 c2x = readF32(col2 + 0x00u);
            const f32 c2y = readF32(col2 + 0x04u);
            const f32 c2z = readF32(col2 + 0x08u);
            if (std::isnan(c0x) || std::isnan(c0y) || std::isnan(c0z) || std::isnan(c1x) ||
                std::isnan(c1y) || std::isnan(c1z) || std::isnan(c2x) || std::isnan(c2y) ||
                std::isnan(c2z)) {
                return;
            }

            if (!unitScale) {
                const f32 invDist = oneConst / maxDist;
                const f32 refX = readF32(refPos + 0x00u);
                const f32 refY = readF32(refPos + 0x04u);
                const f32 refZ = readF32(refPos + 0x08u);
                const f32 deltaX = readF32(pos + 0x00u) - refX;
                const f32 deltaY = readF32(pos + 0x04u) - refY;
                const f32 deltaZ = readF32(pos + 0x08u) - refZ;
                writeF32(pos + 0x00u, refX + deltaX * invDist);
                writeF32(pos + 0x04u, refY + deltaY * invDist);
                writeF32(pos + 0x08u, refZ + deltaZ * invDist);
            }

            f32 outPosX = readF32(pos + 0x00u);
            f32 outPosY = readF32(pos + 0x04u);
            f32 outPosZ = readF32(pos + 0x08u);
#if BOTW_GUEST_LAYOUT
            outPosX -= readF32(worldOrigin + 0x00u);
            outPosY -= readF32(worldOrigin + 0x04u);
            outPosZ -= readF32(worldOrigin + 0x08u);
#endif
            writeF32(pos + 0x00u, outPosX);
            writeF32(pos + 0x04u, outPosY);
            writeF32(pos + 0x08u, outPosZ);

            u8* const outBone = readPtr(chain + 0x08u) + static_cast<u32>(nodeIdx) * 64u;
            writeBoneWorldRow(outBone + 0x00u, c0x, c0y, c0z, zeroConst);
            writeBoneWorldRow(outBone + 0x10u, c1x, c1y, c1z, zeroConst);
            writeBoneWorldRow(outBone + 0x20u, c2x, c2y, c2z, zeroConst);
            writeBoneWorldRow(outBone + 0x30u, outPosX, outPosY, outPosZ, oneConst);
        }

        callVoid(kUnit03823984FnFinalizeGroup, chain);
    }
}

void updateRigGroups_03806928(u8* self, const u8* targetDir, s32 mode, f32 deltaTime) {
    if (mode != 0 && ((readU32(self + 0x4cu) >> 13u) & 1u) == 0u) {
        return;
    }

    u8 useCustomDir = readGuestU8(kUnit03823984UseCustomDirAddr);
    const u8* srcDir = nullptr;
    if (mode != 0 && readGuestU8(kUnit03823984AllowOverrideDirAddr) == 0u) {
        useCustomDir = 0u;
        srcDir = guestPtr(kUnit03823984ZeroVecAddr);
    } else if (useCustomDir == 0u) {
        srcDir = guestPtr(kUnit03823984ZeroVecAddr);
    } else if (mode == 0 && ((readU32(self + 0x4cu) >> 15u) & 1u) != 0u) {
        srcDir = self + 0x40u;
    } else {
        srcDir = targetDir;
    }

    botw::GuestLocal<std::array<u8, 12>> dirBuf{};
    botw::GuestLocal<std::array<u8, 12>> refPosBuf{};
    botw::GuestLocal<std::array<u8, 48>> matBuf{};
    botw::GuestLocal<std::array<u8, 12>> vecBuf{};
    botw::GuestLocal<std::array<u8, 12>> rotatedDirBuf{};
    botw::GuestLocal<std::array<u8, 56>> stepParamBuf{};

    u8* const dir = dirBuf.ptr()->data();
    copyRawWords(dir, srcDir, 3u);

    const u32 zeroBits = readGuestU32(kUnit03823984ConstZeroAddr);
    const f32 zeroConst = std::bit_cast<f32>(zeroBits);
    const f32 halfConst = readGuestF32(kUnit03823984ConstHalfAddr);
    const f32 threeConst = readGuestF32(kUnit03823984ConstThreeAddr);
    const f32 maxDirLen = readGuestF32(kUnit03823984MaxDirLenAddr);
    clampAndScaleVec3(dir, calcVec3LenSq(dir), zeroConst, halfConst, threeConst, maxDirLen);

    u8* const rig = readPtr(self + 0x5cu);
    if (rig == nullptr || readPtr(rig + 0x14u) == nullptr) {
        return;
    }

    const f32 oneConst = readGuestF32(kUnit03823984ConstOneAddr);
    writeU32(self + 0x38u, zeroBits);
    writeF32(self + 0x3cu, oneConst);

    u8* const skelHolder = readPtr(rig + 0x14u);
    u8* const refPos = refPosBuf.ptr()->data();
    copyRawU32(refPos + 0x00u, skelHolder + 0x40u);
    copyRawU32(refPos + 0x04u, skelHolder + 0x50u);
    copyRawU32(refPos + 0x08u, skelHolder + 0x60u);

    u8 initializedStepParam = 0u;
    f32 maxScale = oneConst;
    const s32 groupCount = readS32(self + 0x0cu);

    if (((readU32(self + 0x4cu) >> 16u) & 1u) != 0u) {
        u8* const rootModel = getModelAtIndex(readPtr(rig + 0x14u), 0);
        vcallAt<void>(rootModel, 0x74u, 0x74u, matBuf.ptr()->data(), 0);
        u8* const col0Vec = vecBuf.ptr()->data();
        copyRawU32(col0Vec + 0x00u, matBuf.ptr()->data() + 0x00u);
        copyRawU32(col0Vec + 0x04u, matBuf.ptr()->data() + 0x10u);
        copyRawU32(col0Vec + 0x08u, matBuf.ptr()->data() + 0x20u);
        const f32 col0Len = callF32(kUnit03823984FnVec3Length, col0Vec);
        const f32 minLimit = readGuestF32(kUnit03823984MinScaleAddr);
        maxScale = (minLimit - col0Len) >= 0.0f ? minLimit : col0Len;
    }

    u8* const stepParam = stepParamBuf.ptr()->data();
    for (s32 groupIdx = 0; groupIdx < groupCount; ++groupIdx) {
        const u32 groupIdxU = static_cast<u32>(groupIdx);
        u8* const group = getBufferElem(self + 0x0cu, groupIdxU, 44u);
        if (callU32(kUnit03823984FnGroupEnabled, self, groupIdxU) == 0u) {
            continue;
        }

        const s32 subCount = readS32(getBufferElem(self + 0x0cu, groupIdxU, 44u) + 0x04u);
        for (s32 subIdx = 0; subIdx < subCount; ++subIdx) {
            const u32 subIdxU = static_cast<u32>(subIdx);
            u8* const subItem =
                getBufferElem(getBufferElem(self + 0x0cu, groupIdxU, 44u) + 0x04u, subIdxU, 16u);
            if (readPtr(subItem + 0x04u) == nullptr) {
                continue;
            }

            u8* const subItemRef =
                getBufferElem(getBufferElem(self + 0x0cu, groupIdxU, 44u) + 0x04u, subIdxU, 16u);
            u32 state = readU32(readPtr(subItemRef + 0x04u) + 0x14u);

            if (mode != 0 && ((readU32(self + 0x4cu) >> 13u) & 1u) != 0u) {
                u8* const grp = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                if (((readU32(grp + 0x0cu) >> 3u) & 1u) != 0u && state != 1u) {
                    state = 1u;
                    writeU32(grp + 0x0cu, readU32(grp + 0x0cu) & ~1u);
                    u8* const grpAgain = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                    u8* const subAgain = getBufferElem(grpAgain + 0x04u, subIdxU, 16u);
                    callVoid(kUnit03823984FnSubStateBegin, readPtr(subAgain + 0x04u));
                    writeF32(getBufferElem(self + 0x0cu, groupIdxU, 44u) + 0x10u, zeroConst);
                }
            }

            if (state == 0u) {
                writeF32(getBufferElem(self + 0x0cu, groupIdxU, 44u) + 0x10u, oneConst);
                u8* const grp = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                if ((readU32(grp + 0x0cu) & 1u) != 0u) {
                    u8* const sub = getBufferElem(grp + 0x04u, subIdxU, 16u);
                    callVoid(kUnit03823984FnSubStateReset, readPtr(sub + 0x04u));
                    u8* const grpBit2 = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                    writeU32(grpBit2 + 0x0cu, readU32(grpBit2 + 0x0cu) | 2u);
                    u8* const grpBit4 = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                    writeU32(grpBit4 + 0x0cu, readU32(grpBit4 + 0x0cu) | 4u);
                } else {
                    writeU32(grp + 0x0cu, readU32(grp + 0x0cu) | 2u);
                    u8* const grpClr4 = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                    writeU32(grpClr4 + 0x0cu, readU32(grpClr4 + 0x0cu) & ~4u);
                }
            } else if (state == 1u) {
                writeF32(getBufferElem(self + 0x0cu, groupIdxU, 44u) + 0x10u, zeroConst);
                u8* const grp = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                if ((readU32(grp + 0x0cu) & 1u) != 0u) {
                    u8* const sub = getBufferElem(grp + 0x04u, subIdxU, 16u);
                    callVoid(kUnit03823984FnSubStateClear, readPtr(sub + 0x04u));
                    u8* const grpBit2 = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                    writeU32(grpBit2 + 0x0cu, readU32(grpBit2 + 0x0cu) | 2u);
                    u8* const grpBit4 = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                    writeU32(grpBit4 + 0x0cu, readU32(grpBit4 + 0x0cu) | 4u);
                } else {
                    writeU32(grp + 0x0cu, readU32(grp + 0x0cu) & ~2u);
                    u8* const grpBit4 = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                    writeU32(grpBit4 + 0x0cu, readU32(grpBit4 + 0x0cu) | 4u);
                }
            } else if (state == 2u) {
                u8* const grp = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                u8* const sub = getBufferElem(grp + 0x04u, subIdxU, 16u);
                f32 blendVal = oneConst - readF32(readPtr(sub + 0x04u) + 0x18u);
                if (!(blendVal >= zeroConst)) {
                    blendVal = zeroConst;
                } else if (blendVal > oneConst) {
                    blendVal = oneConst;
                }
                writeF32(grp + 0x10u, blendVal);
                u8* const grpBit2 = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                writeU32(grpBit2 + 0x0cu, readU32(grpBit2 + 0x0cu) | 2u);
                u8* const grpBit4 = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                writeU32(grpBit4 + 0x0cu, readU32(grpBit4 + 0x0cu) | 4u);
            } else if (state == 3u) {
                u8* const grp = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                u8* const sub = getBufferElem(grp + 0x04u, subIdxU, 16u);
                f32 blendVal = readF32(readPtr(sub + 0x04u) + 0x18u);
                if (!(blendVal >= zeroConst)) {
                    blendVal = zeroConst;
                } else if (blendVal > oneConst) {
                    blendVal = oneConst;
                }
                writeF32(grp + 0x10u, blendVal);
                u8* const grpBit2 = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                writeU32(grpBit2 + 0x0cu, readU32(grpBit2 + 0x0cu) | 2u);
                u8* const grpBit4 = getBufferElem(self + 0x0cu, groupIdxU, 44u);
                writeU32(grpBit4 + 0x0cu, readU32(grpBit4 + 0x0cu) | 4u);
            }

            u8* const grpStep = getBufferElem(self + 0x0cu, groupIdxU, 44u);
            u8* const subStep = getBufferElem(grpStep + 0x04u, subIdxU, 16u);
            u8* const stepTarget = readPtr(subStep + 0x04u);
            const f32 divisor = ((readU32(self + 0x4cu) >> 17u) & 1u) != 0u
                                    ? readGuestF32(kUnit03823984TimeDivisorAAddr)
                                    : readGuestF32(kUnit03823984TimeDivisorBAddr);
            callVoid(kUnit03823984FnSubStateStep, stepTarget, deltaTime / divisor);
        }

        const f32 weightA = readF32(getBufferElem(self + 0x0cu, groupIdxU, 44u) + 0x10u);
        const f32 curMax = readF32(self + 0x38u);
        writeF32(self + 0x38u, (weightA - curMax) >= 0.0f ? weightA : curMax);

        const f32 weightB = readF32(getBufferElem(self + 0x0cu, groupIdxU, 44u) + 0x10u);
        const f32 curMin = readF32(self + 0x3cu);
        writeF32(self + 0x3cu, (weightB - curMin) >= 0.0f ? curMin : weightB);

        syncRigGroupMatrices_03805e90(self, groupIdxU, refPos, maxScale);

        u32 phase = readU32(group + 0x1cu);
        if (phase == 0u) {
            u8* const body = readPtr(group + 0x14u);
            if (body != nullptr) {
                callVoid(kUnit03823984FnSetBodyFlag, body + 0x04u, 0u);
            }
            u8* const obj0 = readPtr(group + 0x00u);
            callVoid(kUnit03823984FnActivateObj, obj0);
            u8* const obj0Again = readPtr(group + 0x00u);
            if (readU32(readPtr(obj0Again + 0x08u) + 0x40u) == 3u) {
                callVoid(kUnit03823984FnSetObjState, obj0Again, 2u);
            }
            phase = readU32(group + 0x1cu);
        } else if (phase == 1u) {
            u8* const obj0 = readPtr(group + 0x00u);
            if (readU32(readPtr(obj0 + 0x08u) + 0x40u) == 3u) {
                callVoid(kUnit03823984FnSetObjState, obj0, 1u);
                phase = readU32(group + 0x1cu);
            }
        } else if (phase == 2u) {
            u8* const obj0 = readPtr(group + 0x00u);
            if (readU32(readPtr(obj0 + 0x08u) + 0x40u) == 3u) {
                callVoid(kUnit03823984FnSetObjState, obj0, 0u);
            }
            if (readPtr(group + 0x14u) != nullptr) {
                if (initializedStepParam == 0u) {
                    u8* const curSkel = readPtr(rig + 0x14u);
                    copyRawWords(matBuf.ptr()->data(), curSkel + 0x34u, 12u);
                    copyRawU32(stepParam + 0x00u, matBuf.ptr()->data() + 0x0cu);
                    copyRawU32(stepParam + 0x04u, matBuf.ptr()->data() + 0x1cu);
                    copyRawU32(stepParam + 0x08u, matBuf.ptr()->data() + 0x2cu);

                    u8* const rotatedDir = rotatedDirBuf.ptr()->data();
                    callVoid(kUnit03823984FnMtxRotateVec, matBuf.ptr()->data(), self + 0x24u,
                             rotatedDir);
                    normalizeVec3IfPositive(rotatedDir, calcVec3LenSq(rotatedDir), zeroConst,
                                            halfConst, threeConst);

                    copyRawU32(stepParam + 0x2cu, self + 0x30u);
                    copyRawWords(stepParam + 0x10u, dir, 3u);
                    copyRawWords(stepParam + 0x20u, rotatedDir, 3u);
                    if (useCustomDir != 0u) {
                        copyRawU32(stepParam + 0x1cu, self + 0x34u);
                    } else {
                        writeU32(stepParam + 0x1cu, zeroBits);
                    }
                    initializedStepParam = 1u;
                }

                copyRawU32(stepParam + 0x0cu, group + 0x20u);
                copyRawU32(stepParam + 0x30u, group + 0x24u);
                copyRawU32(stepParam + 0x34u, group + 0x28u);
                callVoid(kUnit03823984FnSetBodyFlag, readPtr(group + 0x14u) + 0x04u, 1u);
                vcallAt<void>(readPtr(group + 0x14u), 0x00u, 0x1cu, stepParam, deltaTime);
            }
            phase = readU32(group + 0x1cu);
        }

        writeU32(group + 0x1cu, phase + 1u);
    }
}

void updatePoseTransforms_0382094c(u8* self, s32 mode) {
    u8* const rigTarget = callPtr(kUnit03823984FnGetRigTarget, self);
    u8* const poseOutput = callPtr(kUnit03823984FnGetPoseOutput, rigTarget);

    const s32 modeOverride = readGuestS32(kUnit03823984PoseModeOverrideAddr);
    if (modeOverride == 1) {
        mode = 0;
    } else if (modeOverride == 2) {
        mode = 1;
    }

    if (readS32(self + 0x14u) <= 0) {
        return;
    }

    const f32 minBound = readGuestF32(kUnit03823984PoseMinBoundAddr);
    const f32 maxBound = readGuestF32(kUnit03823984PoseMaxBoundAddr);
    const u32 oneBits = readGuestU32(kUnit03823984PoseOneAddr);
    const f32 oneConst = std::bit_cast<f32>(oneBits);
    const f32 quarterConst = readGuestF32(kUnit03823984PoseQuarterAddr);
    const f32 halfConst = readGuestF32(kUnit03823984PoseHalfAddr);
    const u32 zeroBits = readGuestU32(kUnit03823984PoseZeroAddr);
    const f32 zeroConst = std::bit_cast<f32>(zeroBits);
    const f32 threeConst = readGuestF32(kUnit03823984PoseThreeAddr);
    const u8 nullChar = readGuestU8(kUnit03823984NullCharAddr);
    u8* const unitScaleVec = guestPtr(kUnit03823984UnitScaleVecAddr);

    botw::GuestLocal<std::array<u8, 48>> matBuf{};
    botw::GuestLocal<std::array<u8, 12>> scaleBuf{};
    botw::GuestLocal<std::array<u8, 16>> quatBuf{};
    botw::GuestLocal<Unit03823984SafeString> boneNameBuf{};
    botw::GuestLocal<Unit03823984SafeString> patternStrBuf{};
    botw::GuestLocal<Unit03823984SafeString> sliceStrBuf{};

    u8* const mat = matBuf.ptr()->data();
    u8* const scaleVec = scaleBuf.ptr()->data();
    u8* const quatVec = quatBuf.ptr()->data();

    for (s32 idx = 0; idx < readS32(self + 0x14u); ++idx) {
        const u32 idxU = static_cast<u32>(idx);
        u8* const entry = getBufferElem(self + 0x14u, idxU, 36u);
        const s16 boneIdx = readS16(entry + 0x00u);
        const s16 subBoneIdx = readS16(entry + 0x02u);
        if (boneIdx == -1 || subBoneIdx == -1 || readU8(entry + 0x20u) == 0u) {
            continue;
        }

        u8* const model = getModelAtIndex(readPtr(self + 0x10u), boneIdx);
        vcallAt<void>(model, 0x74u, 0x64u, mat, scaleVec, static_cast<s32>(subBoneIdx));
        if ((callU32(kUnit03823984FnIsInvalidMtx, mat) & 0xffu) != 0u) {
            continue;
        }

        const bool skipCheck =
            (mode != 0 && readGuestU8(kUnit03823984PoseNameCheckFlagAddr) == 0u) ||
            isOffsetInRange(scaleVec, unitScaleVec, minBound, maxBound);
        if (!skipCheck) {
            if (readGuestU8(kUnit03823984PoseNameCheckFlagAddr) != 0u) {
                u8* const checkEntry = getBufferElem(self + 0x14u, idxU, 36u);
                u8* const checkModel =
                    getModelAtIndex(readPtr(self + 0x10u), readS16(checkEntry + 0x00u));
                vcallAt<void>(checkModel, 0x74u, 0x2cu, boneNameBuf.ptr());

                patternStrBuf.ptr()->cstrAddr = kUnit03823984PosePatternStrAddr;
                patternStrBuf.ptr()->vtblAddr = kUnit03823984SafeStringVtblAddr;

                vcallAt<void>(reinterpret_cast<u8*>(boneNameBuf.ptr()), 0x04u, 0x1cu);
                const s32 haystackLen =
                    calcSafeStringLength(static_cast<u32>(boneNameBuf.ptr()->cstrAddr), nullChar);

                vcallAt<void>(reinterpret_cast<u8*>(patternStrBuf.ptr()), 0x04u, 0x1cu);
                const s32 needleLen =
                    calcSafeStringLength(static_cast<u32>(patternStrBuf.ptr()->cstrAddr), nullChar);

                const s32 maxStart = haystackLen - needleLen;
                if (maxStart >= 0) {
                    const u32 hayBase = static_cast<u32>(boneNameBuf.ptr()->cstrAddr);
                    for (s32 start = 0; start <= maxStart; ++start) {
                        sliceStrBuf.ptr()->cstrAddr = hayBase + static_cast<u32>(start);
                        sliceStrBuf.ptr()->vtblAddr = kUnit03823984SafeStringVtblAddr;
                        vcallAt<void>(reinterpret_cast<u8*>(sliceStrBuf.ptr()), 0x04u, 0x1cu);
                        vcallAt<void>(reinterpret_cast<u8*>(sliceStrBuf.ptr()), 0x04u, 0x1cu);
                        vcallAt<void>(reinterpret_cast<u8*>(patternStrBuf.ptr()), 0x04u, 0x1cu);
                        const u32 sliceAddr = static_cast<u32>(sliceStrBuf.ptr()->cstrAddr);
                        const u32 patAddr = static_cast<u32>(patternStrBuf.ptr()->cstrAddr);
                        if (sliceAddr == patAddr || needleLen <= 0) {
                            break;
                        }
                        const u8* slicePtr = guestPtr(sliceAddr);
                        const u8* patPtr = guestPtr(patAddr);
                        s32 remaining = needleLen;
                        bool matched = true;
                        for (;;) {
                            const u8 chA = readU8(slicePtr);
                            const u8 chB = readU8(patPtr);
                            if (chA != chB) {
                                matched = false;
                                break;
                            }
                            if (chA == nullChar) {
                                break;
                            }
                            --remaining;
                            if (remaining == 0) {
                                break;
                            }
                            ++slicePtr;
                            ++patPtr;
                        }
                        if (matched) {
                            break;
                        }
                    }
                }
            }

            if (mode == 0) {
                writeU32(scaleVec + 0x00u, oneBits);
                writeU32(scaleVec + 0x04u, oneBits);
                writeU32(scaleVec + 0x08u, oneBits);
            }
        }

        const u8* const outScaleSrc = idx == 0 ? unitScaleVec : scaleVec;
        const f32 m00 = readF32(mat + 0x00u);
        const f32 m01 = readF32(mat + 0x04u);
        const f32 m02 = readF32(mat + 0x08u);
        const f32 m10 = readF32(mat + 0x10u);
        const f32 m11 = readF32(mat + 0x14u);
        const f32 m12 = readF32(mat + 0x18u);
        const f32 m20 = readF32(mat + 0x20u);
        const f32 m21 = readF32(mat + 0x24u);
        const f32 m22 = readF32(mat + 0x28u);

        const f32 sum01 = m00 + m11;
        const f32 trace = sum01 + m22;
        const f32 diagW = quarterConst * (trace + oneConst);
        const f32 diagX = -std::fmaf(halfConst, m11 + m22, -diagW);
        const f32 diagY = -std::fmaf(halfConst, m22 + m00, -diagW);
        const f32 diagZ = -std::fmaf(halfConst, sum01, -diagW);

        f32 qx = zeroConst;
        f32 qy = zeroConst;
        f32 qz = zeroConst;
        f32 qw = zeroConst;

        if (diagW > diagX && diagW > diagY && diagW > diagZ) {
            const f32 inv = diagW > zeroConst ? invSqrt(diagW, threeConst, halfConst) : zeroConst;
            const f32 recip = inv * quarterConst;
            qx = (m21 - m12) * recip;
            qy = (m02 - m20) * recip;
            qz = (m10 - m01) * recip;
            qw = diagW * inv;
        } else if (!(diagW > diagX) && diagX > diagY && diagX > diagZ) {
            const f32 inv = diagX > zeroConst ? invSqrt(diagX, threeConst, halfConst) : zeroConst;
            const f32 recip = inv * quarterConst;
            qx = diagX * inv;
            qy = (m01 + m10) * recip;
            qz = (m02 + m20) * recip;
            qw = (m21 - m12) * recip;
        } else if (diagY > diagZ) {
            const f32 inv = diagY > zeroConst ? invSqrt(diagY, threeConst, halfConst) : zeroConst;
            const f32 recip = inv * quarterConst;
            qx = (m01 + m10) * recip;
            qy = diagY * inv;
            qz = (m12 + m21) * recip;
            qw = (m02 - m20) * recip;
        } else {
            const f32 inv = diagZ > zeroConst ? invSqrt(diagZ, threeConst, halfConst) : zeroConst;
            const f32 recip = inv * quarterConst;
            qx = (m20 + m02) * recip;
            qy = (m21 + m12) * recip;
            qz = diagZ * inv;
            qw = (m10 - m01) * recip;
        }

        writeF32(quatVec + 0x00u, qx);
        writeF32(quatVec + 0x04u, qy);
        writeF32(quatVec + 0x08u, qz);
        writeF32(quatVec + 0x0cu, qw);

        const f32 quatLenSq = callF32(kUnit03823984FnVec4LenSq, quatVec);
        if (quatLenSq > zeroConst) {
            const f32 invQ = invSqrt(quatLenSq, threeConst, halfConst);
            qx *= invQ;
            qy *= invQ;
            qz *= invQ;
            qw *= invQ;
        }

        u8* const outEntry = readPtr(poseOutput) + idxU * 48u;
        copyRawU32(outEntry + 0x00u, mat + 0x0cu);
        copyRawU32(outEntry + 0x04u, mat + 0x1cu);
        copyRawU32(outEntry + 0x08u, mat + 0x2cu);
        writeU32(outEntry + 0x0cu, zeroBits);
        writeF32(outEntry + 0x10u, qx);
        writeF32(outEntry + 0x14u, qy);
        writeF32(outEntry + 0x18u, qz);
        writeF32(outEntry + 0x1cu, qw);
        copyRawWords(outEntry + 0x20u, outScaleSrc, 3u);
        writeU32(outEntry + 0x2cu, zeroBits);

        const f32 worldScale = readF32(readPtr(self + 0x10u) + 0x64u);
        if (worldScale != oneConst) {
            u8* const transOut = readPtr(poseOutput) + idxU * 48u;
            writeF32(transOut + 0x00u, readF32(transOut + 0x00u) * worldScale);
            writeF32(transOut + 0x04u, readF32(transOut + 0x04u) * worldScale);
            writeF32(transOut + 0x08u, readF32(transOut + 0x08u) * worldScale);
            writeF32(transOut + 0x0cu, readF32(transOut + 0x0cu) * worldScale);
        }
    }
}

} // namespace ksys

BOTW_EXPORT(0x03806928, &ksys::updateRigGroups_03806928);
BOTW_EXPORT(0x0382094c, &ksys::updatePoseTransforms_0382094c);
BOTW_EXPORT(0x03805e90, &ksys::syncRigGroupMatrices_03805e90);
BOTW_EXPORT(0x03804c20, &ksys::updateRigDebugAndDelta_03804c20);
