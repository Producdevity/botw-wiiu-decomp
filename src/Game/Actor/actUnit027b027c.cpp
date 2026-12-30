#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_act027b027c {

constexpr u32 kBuildRotMatYAddr = 0x020225b4u;
constexpr u32 kBuildRotMatEulerAddr = 0x020344ecu;
constexpr u32 kHelper027a8160Addr = 0x027a8160u;
constexpr u32 kHelper027a8210Addr = 0x027a8210u;
constexpr u32 kHelper027a8730Addr = 0x027a8730u;
constexpr u32 kHelper027a87d8Addr = 0x027a87d8u;
constexpr u32 kHelper027a8c50Addr = 0x027a8c50u;
constexpr u32 kHelper027a8cfcAddr = 0x027a8cfcu;
constexpr u32 kHelper027a8f58Addr = 0x027a8f58u;
constexpr u32 kHelper027a90b4Addr = 0x027a90b4u;
constexpr u32 kHelper027a9850Addr = 0x027a9850u;
constexpr u32 kEmitPosTargetAddr = 0x027a9b3cu;
constexpr u32 kHelper027a9ce8Addr = 0x027a9ce8u;
constexpr u32 kInlineParamElemCtorAddr = 0x027b0760u;
constexpr u32 kInlineParamElemDtorAddr = 0x027b07fcu;
constexpr u32 kActorHelper0294c5ccAddr = 0x0294c5ccu;
constexpr u32 kCheckTimeFlagAddr = 0x02b40030u;
constexpr u32 kActorHelper02b41434Addr = 0x02b41434u;
constexpr u32 kActorHelper02b41780Addr = 0x02b41780u;
constexpr u32 kGetPlayerPosAddr = 0x02b62a40u;
constexpr u32 kSafeStringAssignAddr = 0x030b0cb8u;
constexpr u32 kBufferedAssureTermAddr = 0x030b0fbcu;
constexpr u32 kRandomGetU32Addr = 0x030c499cu;
constexpr u32 kActionBaseGetNameAddr = 0x030ea5e4u;
constexpr u32 kInlineParamAddPtrAddr = 0x030ec604u;
constexpr u32 kInlineParamAddValAddr = 0x030ec860u;
constexpr u32 kConvertRotAddr = 0x031380f0u;
constexpr u32 kResolveResourceEntryAddr = 0x0339a630u;
constexpr u32 kParseParamStringAddr = 0x03420f1cu;
constexpr u32 kQueryNavHeightAddr = 0x0344ee5cu;
constexpr u32 kNavRaycastInitAddr = 0x034677b0u;
constexpr u32 kNavRaycastAssignAddr = 0x034732d8u;
constexpr u32 kNavRaycastDtorAddr = 0x0347339cu;
constexpr u32 kNavRaycastIsValidAddr = 0x03473414u;
constexpr u32 kNavRaycastCheckAddr = 0x03473988u;
constexpr u32 kSetActorParamStrAddr = 0x0370ee34u;
constexpr u32 kGetActorParamStrAddr = 0x03712fd0u;
constexpr u32 kGetNavMeshAddr = 0x037966a8u;
constexpr u32 kChangeChildActionAddr = 0x037b8284u;
constexpr u32 kCrossVec3Addr = 0x03c6fc8cu;
constexpr u32 kVec3LengthAddr = 0x03c6fcf0u;
constexpr u32 kVec3DistAddr = 0x03c6fd44u;
constexpr u32 kMat33MulVec3Addr = 0x03c6fe08u;
constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
constexpr u32 kConstructArrayAddr = 0x0420cbd8u;
constexpr u32 kDestroyArrayAddr = 0x0420cd64u;
constexpr u32 kAtan2DoubleAddr = 0x04210e90u;

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringBaseVtableAddr = 0x10263950u;
constexpr u32 kFixedSafeString32InitVtableAddr = 0x1012f708u;
constexpr u32 kFixedSafeString32VtableAddr = 0x1012f738u;
constexpr u32 kSafeStringNullCharAddr = 0x10263a00u;
constexpr u32 kEmptyStringPtrGlobalAddr = 0x10549fecu;

constexpr u32 kStrNpcSpecial1Addr = 0x1012f6d8u;
constexpr u32 kStrNpcSpecial2Addr = 0x1012f6f0u;
constexpr u32 kStrDefaultKeyAddr = 0x1012f858u;
constexpr u32 kStrSuffixAddr = 0x1012f860u;
constexpr u32 kStrDelimAddr = 0x1012f868u;
constexpr u32 kStrEmpty2Addr = 0x1012f86au;
constexpr u32 kStrPrefixAddr = 0x1012f86cu;
constexpr u32 kStrMode1Addr = 0x1012f8acu;
constexpr u32 kStrModeParamAddr = 0x1012f8b4u;
constexpr u32 kStrMode0Addr = 0x1012f8b8u;
constexpr u32 kStrMode2Addr = 0x1012f8c0u;
constexpr u32 kStrType1Addr = 0x1012f8fcu;
constexpr u32 kStrActionDayAddr = 0x1012f900u;
constexpr u32 kStrCheckStateAddr = 0x1012f908u;
constexpr u32 kStrAnimType1Addr = 0x1012f910u;
constexpr u32 kStrAnimDefaultAddr = 0x1012f918u;
constexpr u32 kStrParamNameAddr = 0x1012f920u;
constexpr u32 kStrType2Addr = 0x1012f928u;
constexpr u32 kStrAnimType2Addr = 0x1012f934u;
constexpr u32 kStrParamFlag2Addr = 0x1012f948u;
constexpr u32 kStrSkipPrefixAddr = 0x1012f958u;
constexpr u32 kStrActionNightAddr = 0x1012f964u;
constexpr u32 kStrParamFlag1Addr = 0x1012f980u;
constexpr u32 kStrMoveTypeAddr = 0x1012fa4cu;
constexpr u32 kStrPlayerCheckAddr = 0x1012fa54u;
constexpr u32 kStrNearPrefixAddr = 0x1012fa5cu;
constexpr u32 kStrTurnRightAddr = 0x1012faa0u;
constexpr u32 kStrTurnKeyAddr = 0x1012faa8u;
constexpr u32 kStrTurnLeftAddr = 0x1012faacu;
constexpr u32 kStrTurnSectionAddr = 0x1012fab4u;
constexpr u32 kStrTurnParamAddr = 0x1012fac0u;

constexpr u32 kFloatZeroAddr = 0x1012f6c0u;
constexpr u32 kFloatWaitDefaultAddr = 0x1012f840u;
constexpr u32 kFloatRayHeightScaleAddr = 0x1012f874u;
constexpr u32 kFloatHalfAddr = 0x1012f8a4u;
constexpr u32 kFloatThreeAddr = 0x1012fa28u;
constexpr u32 kFloatRayOffsetHAddr = 0x1012fa2cu;
constexpr u32 kFloatRayRadiusAddr = 0x1012fa30u;
constexpr u32 kFloatDistAltAddr = 0x1012fa34u;
constexpr u32 kFloatDistNearAddr = 0x1012fa38u;
constexpr u32 kFloatAngleThreshAddr = 0x1012fa48u;
constexpr u32 kFloatTurnAnglePosAddr = 0x1012fa90u;
constexpr u32 kFloatNavDefaultHAddr = 0x1012fa94u;
constexpr u32 kFloatRayStepDistAddr = 0x1012fa98u;
constexpr u32 kFloatTurnAngleNegAddr = 0x1012fa9cu;

constexpr u32 kGlobalRandomPtrAddr = 0x1046c948u;
constexpr u32 kUnitYVec3Addr = 0x10549de8u;
constexpr u32 kUnitZVec3Addr = 0x10549df4u;

constexpr u32 kMaxSafeStringLen = 0x80000u;

struct SafeStringRaw {
    botw::be<u32> strAddr;
    botw::be<u32> vtableAddr;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);

struct FixedSafeString32Raw {
    botw::be<u32> strAddr;
    botw::be<u32> vtableAddr;
    botw::be<s32> bufferSize;
    std::array<u8, 32> buffer;
};
BOTW_CHECK_SIZE(FixedSafeString32Raw, 0x2c);

struct Vec3fRaw {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};
BOTW_CHECK_SIZE(Vec3fRaw, 0x0c);

struct InlineParamPackRaw {
    std::array<u8, 0x680> elements;
    botw::be<u32> count;
};
BOTW_CHECK_SIZE(InlineParamPackRaw, 0x684);

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u8* guestAddrToPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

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

inline void callAssureTerm(u8* safeStrPtr) {
    const u32 vtable = readU32(addOffset(safeStrPtr, 0x04u));
    const u32 fnAddr = readGuestU32(vtable + 0x1cu);
    callGuest<void>(fnAddr, safeStrPtr);
}

inline s32 calcSafeStringLen(const u8* chars, u8 nul) {
    if (readU8(chars) == nul) {
        return 0;
    }
    u32 len = 0u;
    const u8* cur = chars;
    do {
        ++len;
        cur = addOffset(const_cast<u8*>(cur), 1u);
        if (len > kMaxSafeStringLen) {
            return 0;
        }
    } while (readU8(cur) != nul);
    return static_cast<s32>(len);
}

inline bool safeStringsEqual(u8* lhsPtr, u8* rhsPtr) {
    callAssureTerm(lhsPtr);
    callAssureTerm(lhsPtr);
    const u32 lhsAddr = readU32(lhsPtr);
    callAssureTerm(rhsPtr);
    const u32 rhsAddr = readU32(rhsPtr);
    if (lhsAddr == rhsAddr) {
        return true;
    }
    const u8 nul = readGuestU8(kSafeStringNullCharAddr);
    u8* lhs = guestAddrToPtr(lhsAddr);
    u8* rhs = guestAddrToPtr(rhsAddr);
    for (u32 rem = kMaxSafeStringLen + 1u; rem != 0u; --rem) {
        const u8 c1 = readU8(lhs);
        const u8 c2 = readU8(rhs);
        if (c1 != c2) {
            return false;
        }
        if (c1 == nul) {
            return true;
        }
        lhs = addOffset(lhs, 1u);
        rhs = addOffset(rhs, 1u);
    }
    return false;
}

inline bool safeStringEqualsLiteral(u8* lhsPtr, u32 literalAddr) {
    botw::GuestLocal<SafeStringRaw> rhs;
    rhs->strAddr = literalAddr;
    rhs->vtableAddr = kSafeStringVtableAddr;
    return safeStringsEqual(lhsPtr, reinterpret_cast<u8*>(rhs.ptr()));
}

inline bool isSpecialNpcName(u8* self) {
    botw::GuestLocal<SafeStringRaw> name1;
    name1->strAddr = callGuest<u32>(kActionBaseGetNameAddr, self);
    name1->vtableAddr = kSafeStringVtableAddr;
    if (safeStringEqualsLiteral(reinterpret_cast<u8*>(name1.ptr()), kStrNpcSpecial1Addr)) {
        return true;
    }
    botw::GuestLocal<SafeStringRaw> name2;
    name2->strAddr = callGuest<u32>(kActionBaseGetNameAddr, self);
    name2->vtableAddr = kSafeStringVtableAddr;
    return safeStringEqualsLiteral(reinterpret_cast<u8*>(name2.ptr()), kStrNpcSpecial2Addr);
}

inline void copyToFixedSafeString(FixedSafeString32Raw* dst, u8* srcPtr) {
    const u32 dstAddr = static_cast<u32>(dst->strAddr);
    callAssureTerm(srcPtr);
    const u32 srcAddr = readU32(srcPtr);
    if (dstAddr == srcAddr) {
        return;
    }
    const u8 nul = readGuestU8(kSafeStringNullCharAddr);
    callAssureTerm(srcPtr);
    const u8* srcChars = guestAddrToPtr(readU32(srcPtr));
    s32 len = calcSafeStringLen(srcChars, nul);
    const s32 bufSize = static_cast<s32>(dst->bufferSize);
    if (bufSize <= len) {
        len = bufSize - 1;
    }
    u8* dstChars = guestAddrToPtr(dstAddr);
    callGuest<void>(kOSBlockMoveAddr, dstChars, guestAddrToPtr(srcAddr), static_cast<u32>(len), 0u);
    writeU8(addOffset(dstChars, static_cast<u32>(len)), nul);
}

inline void appendToFixedSafeString(FixedSafeString32Raw* dst, u8* srcPtr) {
    const u8 nul = readGuestU8(kSafeStringNullCharAddr);
    u8* dstPtr = reinterpret_cast<u8*>(dst);
    u8* dstChars = guestAddrToPtr(static_cast<u32>(dst->strAddr));
    callAssureTerm(dstPtr);
    const s32 dstLen = calcSafeStringLen(guestAddrToPtr(static_cast<u32>(dst->strAddr)), nul);
    const s32 pos = dstLen < 0 ? 0 : dstLen;
    callAssureTerm(srcPtr);
    s32 srcLen = calcSafeStringLen(guestAddrToPtr(readU32(srcPtr)), nul);
    const s32 remain = static_cast<s32>(dst->bufferSize) - pos;
    if (remain <= srcLen) {
        srcLen = remain - 1;
    }
    if (srcLen > 0) {
        callAssureTerm(srcPtr);
        callGuest<void>(kOSBlockMoveAddr, addOffset(dstChars, static_cast<u32>(pos)),
                        guestAddrToPtr(readU32(srcPtr)), static_cast<u32>(srcLen), 0u);
        if (dstLen < pos + srcLen) {
            writeU8(addOffset(dstChars, static_cast<u32>(pos + srcLen)), nul);
        }
    }
}

inline bool startsWithLiteral(const u8* str, const u8* prefix) {
    const u8 nul = readGuestU8(kSafeStringNullCharAddr);
    u32 idx = 0u;
    while (true) {
        const u8 c = readU8(addOffset(const_cast<u8*>(prefix), idx));
        if (c == nul) {
            return true;
        }
        if (readU8(addOffset(const_cast<u8*>(str), idx)) != c) {
            return false;
        }
        ++idx;
    }
}

inline f32 invSqrtNewton(f32 x, f32 threeVal) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 half = readGuestF32(kFloatHalfAddr);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    const f32 refine = -std::fmaf(estSq, x, -threeVal);
    return refine * halfEst;
}

inline bool checkRayPair(u8* rayA, u8* rayB, const Vec3fRaw& startPt, const Vec3fRaw& endPt,
                         f32 threeVal, f32 offsetH, f32 heightScale) {
    if (callGuest<u32>(kNavRaycastIsValidAddr, rayA) == 0u) {
        return false;
    }
    const f32 uyX = readGuestF32(kUnitYVec3Addr + 0x00u) * offsetH;
    const f32 uyY = readGuestF32(kUnitYVec3Addr + 0x04u) * offsetH;
    const f32 uyZ = readGuestF32(kUnitYVec3Addr + 0x08u);

    botw::GuestLocal<Vec3fRaw> queryA;
    queryA->x = static_cast<f32>(startPt.x) + uyX * heightScale;
    queryA->y = static_cast<f32>(startPt.y) + uyY * heightScale;
    queryA->z = static_cast<f32>(startPt.z) + (uyZ + uyZ);
    if (callGuest<u32>(kNavRaycastCheckAddr, rayA, queryA.ptr(), threeVal) == 0u) {
        return false;
    }
    if (callGuest<u32>(kNavRaycastIsValidAddr, rayB) == 0u) {
        return false;
    }

    botw::GuestLocal<Vec3fRaw> queryB;
    queryB->x = static_cast<f32>(endPt.x) + uyX * heightScale;
    queryB->y = static_cast<f32>(endPt.y) + uyY * heightScale;
    queryB->z = static_cast<f32>(endPt.z) + (uyZ + uyZ);
    return callGuest<u32>(kNavRaycastCheckAddr, rayB, queryB.ptr(), threeVal) != 0u;
}

} // namespace detail_act027b027c
#endif

namespace uking {

u32 resolveNpcTargetPosRot027a7338(u8* self, u8* outPos, u8* outRot, s32 appendSuffix) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)outPos;
    (void)outRot;
    (void)appendSuffix;
    return 0u;
#else
    using namespace detail_act027b027c;

    u8* extData = readPtr(addOffset(self, 0x194u));
    u8* overrideVec = readPtr(addOffset(extData, 0xaf8u));
    if (overrideVec != nullptr) {
        writeU32(addOffset(outPos, 0x00u), readU32(addOffset(overrideVec, 0x00u)));
        writeU32(addOffset(outPos, 0x04u), readU32(addOffset(overrideVec, 0x04u)));
        writeU32(addOffset(outPos, 0x08u), readU32(addOffset(overrideVec, 0x08u)));
        writeU32(addOffset(outRot, 0x00u), readU32(addOffset(overrideVec, 0x0cu)));
        writeU32(addOffset(outRot, 0x04u), readU32(addOffset(overrideVec, 0x10u)));
        writeU32(addOffset(outRot, 0x08u), readU32(addOffset(overrideVec, 0x14u)));
        return 1u;
    }

    u8* actor = readPtr(self);
    u8* resHolder = readPtr(addOffset(actor, 0x4fcu));
    if (resHolder == nullptr) {
        return 0u;
    }
    if (readU32(addOffset(resHolder, 0x28u)) == 0u) {
        return 0u;
    }

    botw::GuestLocal<FixedSafeString32Raw> keyName;
    keyName->strAddr = botw::host_to_guest(keyName->buffer.data());
    keyName->vtableAddr = kBufferedSafeStringBaseVtableAddr;
    keyName->bufferSize = 0x20;
    callGuest<void>(kBufferedAssureTermAddr, keyName.ptr());
    keyName->vtableAddr = kFixedSafeString32InitVtableAddr;

    {
        botw::GuestLocal<SafeStringRaw> prefixStr;
        prefixStr->strAddr = kStrPrefixAddr;
        prefixStr->vtableAddr = kSafeStringVtableAddr;
        copyToFixedSafeString(keyName.ptr(), reinterpret_cast<u8*>(prefixStr.ptr()));
    }
    keyName->vtableAddr = kFixedSafeString32VtableAddr;

    botw::GuestLocal<FixedSafeString32Raw> subName;
    subName->strAddr = botw::host_to_guest(subName->buffer.data());
    subName->vtableAddr = kBufferedSafeStringBaseVtableAddr;
    subName->bufferSize = 0x20;
    callGuest<void>(kBufferedAssureTermAddr, subName.ptr());
    subName->vtableAddr = kFixedSafeString32InitVtableAddr;

    {
        botw::GuestLocal<SafeStringRaw> emptyStr;
        emptyStr->strAddr = kStrEmpty2Addr;
        emptyStr->vtableAddr = kSafeStringVtableAddr;
        copyToFixedSafeString(subName.ptr(), reinterpret_cast<u8*>(emptyStr.ptr()));
    }
    subName->vtableAddr = kFixedSafeString32VtableAddr;

    u8* actorParam = readPtr(addOffset(readPtr(self), 0x404u));
    if (safeStringEqualsLiteral(addOffset(actorParam, 0x50u), kStrDefaultKeyAddr)) {
        u8* param2 = readPtr(addOffset(readPtr(self), 0x404u));
        copyToFixedSafeString(subName.ptr(), addOffset(param2, 0x70u));
        appendToFixedSafeString(keyName.ptr(), reinterpret_cast<u8*>(subName.ptr()));
    } else {
        u8* param2 = readPtr(addOffset(readPtr(self), 0x404u));
        copyToFixedSafeString(subName.ptr(), addOffset(param2, 0x50u));
        copyToFixedSafeString(keyName.ptr(), addOffset(self, 0x24u));
    }

    if (appendSuffix != 0) {
        botw::GuestLocal<SafeStringRaw> suffixStr;
        suffixStr->strAddr = kStrSuffixAddr;
        suffixStr->vtableAddr = kSafeStringVtableAddr;
        appendToFixedSafeString(subName.ptr(), reinterpret_cast<u8*>(suffixStr.ptr()));
        appendToFixedSafeString(keyName.ptr(), reinterpret_cast<u8*>(suffixStr.ptr()));
    }

    botw::GuestLocal<SafeStringRaw> entrySubStr;
    entrySubStr->strAddr = kSafeStringNullCharAddr;
    entrySubStr->vtableAddr = kSafeStringVtableAddr;

    u8* extObj = readPtr(addOffset(self, 0x194u));
    const u8* extNameChars = readPtr(addOffset(extObj, 0x760u));
    const u8* subNameChars = guestAddrToPtr(static_cast<u32>(subName->strAddr));

    if (startsWithLiteral(extNameChars, subNameChars)) {
        const u8 nul = readGuestU8(kSafeStringNullCharAddr);
        botw::GuestLocal<SafeStringRaw> delimStr;
        delimStr->strAddr = kStrDelimAddr;
        delimStr->vtableAddr = kSafeStringVtableAddr;

        callAssureTerm(addOffset(extObj, 0x760u));
        const s32 extLen = calcSafeStringLen(readPtr(addOffset(extObj, 0x760u)), nul);
        callAssureTerm(reinterpret_cast<u8*>(delimStr.ptr()));
        const s32 delimLen = calcSafeStringLen(guestAddrToPtr(kStrDelimAddr), nul);
        const s32 maxStart = extLen - delimLen;

        s32 foundIdx = -1;
        if (maxStart >= 0) {
            for (s32 idx = 0; idx <= maxStart; ++idx) {
                botw::GuestLocal<SafeStringRaw> sliceStr;
                sliceStr->strAddr = readU32(addOffset(extObj, 0x760u)) + static_cast<u32>(idx);
                sliceStr->vtableAddr = kSafeStringVtableAddr;
                callAssureTerm(reinterpret_cast<u8*>(sliceStr.ptr()));
                callAssureTerm(reinterpret_cast<u8*>(sliceStr.ptr()));
                const u32 sliceAddr = static_cast<u32>(sliceStr->strAddr);
                callAssureTerm(reinterpret_cast<u8*>(delimStr.ptr()));
                const u32 delimAddr = static_cast<u32>(delimStr->strAddr);

                bool matched = false;
                if (sliceAddr == delimAddr || delimLen < 1) {
                    matched = true;
                } else {
                    const u8* sPtr = guestAddrToPtr(sliceAddr);
                    const u8* dPtr = guestAddrToPtr(delimAddr);
                    if (readU8(sPtr) == readU8(dPtr)) {
                        s32 rem = delimLen;
                        while (true) {
                            const u8 curC = readU8(sPtr);
                            if (curC == nul || --rem == 0) {
                                matched = true;
                                break;
                            }
                            sPtr = addOffset(const_cast<u8*>(sPtr), 1u);
                            dPtr = addOffset(const_cast<u8*>(dPtr), 1u);
                            if (readU8(sPtr) != readU8(dPtr)) {
                                break;
                            }
                        }
                    }
                }
                if (matched) {
                    foundIdx = idx;
                    break;
                }
            }
        }

        if (foundIdx > 0) {
            u8* extObj2 = readPtr(addOffset(self, 0x194u));
            callAssureTerm(addOffset(extObj2, 0x760u));
            const s32 extLen2 = calcSafeStringLen(readPtr(addOffset(extObj2, 0x760u)), nul);
            if (foundIdx + 1 < extLen2) {
                const s32 nextIdx = foundIdx + 1;
                u8* extObj3 = readPtr(addOffset(self, 0x194u));
                callAssureTerm(addOffset(extObj3, 0x760u));
                const u32 baseAddr = readU32(addOffset(extObj3, 0x760u));
                const s32 extLen3 = calcSafeStringLen(guestAddrToPtr(baseAddr), nul);

                botw::GuestLocal<SafeStringRaw> tailStr;
                tailStr->vtableAddr = kSafeStringVtableAddr;
                if (nextIdx < 0 || extLen3 < nextIdx) {
                    tailStr->strAddr = readGuestU32(kEmptyStringPtrGlobalAddr);
                } else {
                    tailStr->strAddr = baseAddr + static_cast<u32>(nextIdx);
                }
                callGuest<void>(kSafeStringAssignAddr, entrySubStr.ptr(), tailStr.ptr());
            }
        }
    }

    u8* entry = callGuest<u8*>(kResolveResourceEntryAddr, readPtr(self), keyName.ptr(),
                               entrySubStr.ptr(), 0u);
    if (entry == nullptr) {
        return 0u;
    }

    botw::GuestLocal<Vec3fRaw> tmpVec;
    tmpVec->x = readF32(addOffset(entry, 0x38u));
    tmpVec->y = readF32(addOffset(entry, 0x3cu));
    tmpVec->z = readF32(addOffset(entry, 0x40u));

    writeF32(addOffset(outPos, 0x04u), static_cast<f32>(tmpVec->y));
    writeF32(addOffset(outPos, 0x00u), static_cast<f32>(tmpVec->x));
    writeF32(addOffset(outPos, 0x08u), static_cast<f32>(tmpVec->z));

    callGuest<void>(kConvertRotAddr, tmpVec.ptr());

    writeF32(addOffset(outRot, 0x00u), static_cast<f32>(tmpVec->x));
    writeF32(addOffset(outRot, 0x04u), static_cast<f32>(tmpVec->y));
    writeF32(addOffset(outRot, 0x08u), static_cast<f32>(tmpVec->z));
    return 1u;
#endif
}

void updateNpcActionState027a87d8(u8* self, s32 useDefault, s32 isNight) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)useDefault;
    (void)isNight;
#else
    using namespace detail_act027b027c;

    const u8 nul = readGuestU8(kSafeStringNullCharAddr);
    if (readU8(addOffset(self, 0x3bu)) != 0u) {
        const bool isSpecial = isSpecialNpcName(self);
        if (!isSpecial) {
            u8* extData = readPtr(addOffset(self, 0x194u));
            const u8* stateStr = readPtr(addOffset(extData, 0xb64u));
            if (readU8(stateStr) != nul) {
                return;
            }
        }
    }

    botw::GuestLocal<SafeStringRaw> modeStr;
    modeStr->strAddr = kSafeStringNullCharAddr;
    modeStr->vtableAddr = kSafeStringVtableAddr;

    u8* extData = readPtr(addOffset(self, 0x194u));
    if (useDefault == 0 || readU8(readPtr(addOffset(extData, 0xb64u))) != nul) {
        if (isNight == 0) {
            callGuest<void>(kSafeStringAssignAddr, modeStr.ptr(), addOffset(self, 0xe8u));
        } else {
            callGuest<void>(kSafeStringAssignAddr, modeStr.ptr(), addOffset(self, 0xf0u));
        }
    } else {
        callGuest<void>(kSafeStringAssignAddr, modeStr.ptr(), addOffset(self, 0xe0u));
    }

    if (safeStringEqualsLiteral(reinterpret_cast<u8*>(modeStr.ptr()), kStrMode0Addr)) {
        writeU32(addOffset(readPtr(addOffset(self, 0x194u)), 0xb94u), 0u);
        callGuest<void>(kActorHelper02b41434Addr, readPtr(self));
        return;
    }

    if (safeStringEqualsLiteral(reinterpret_cast<u8*>(modeStr.ptr()), kStrMode1Addr)) {
        writeU32(addOffset(readPtr(addOffset(self, 0x194u)), 0xb94u), 1u);
        botw::GuestLocal<SafeStringRaw> paramStr;
        paramStr->strAddr = kStrModeParamAddr;
        paramStr->vtableAddr = kSafeStringVtableAddr;
        callGuest<void>(kSetActorParamStrAddr, readPtr(addOffset(readPtr(self), 0x394u)), 0x2cu,
                        paramStr.ptr(), 0u);
        return;
    }

    if (safeStringEqualsLiteral(reinterpret_cast<u8*>(modeStr.ptr()), kStrMode2Addr)) {
        writeU32(addOffset(readPtr(addOffset(self, 0x194u)), 0xb94u), 2u);
        botw::GuestLocal<SafeStringRaw> paramStr;
        paramStr->strAddr = kStrModeParamAddr;
        paramStr->vtableAddr = kSafeStringVtableAddr;
        callGuest<void>(kSetActorParamStrAddr, readPtr(addOffset(readPtr(self), 0x394u)), 0x2cu,
                        paramStr.ptr(), 0u);
    }
#endif
}

void startNpcWaitAction027a90b4(u8* self, s32 checkType, u32 extraFlag) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)checkType;
    (void)extraFlag;
#else
    using namespace detail_act027b027c;

    s32 isNight = 0;
    if (readU8(addOffset(self, 0x34u)) != 0u && callGuest<u32>(kCheckTimeFlagAddr, 1u) != 0u) {
        isNight = 1;
    }

    callGuest<void>(kHelper027a8730Addr, self, 1u, 0u);
    callGuest<void>(kHelper027a87d8Addr, self, 0u, static_cast<u32>(isNight));
    if (readU32(addOffset(readPtr(addOffset(self, 0x194u)), 0xb80u)) == 0u) {
        callGuest<void>(kHelper027a8c50Addr, self, 0u, static_cast<u32>(isNight));
    }
    callGuest<void>(kHelper027a8cfcAddr, self, 0u, static_cast<u32>(isNight));

    u8* actorParam = readPtr(addOffset(readPtr(self), 0x404u));
    if (readU8(addOffset(actorParam, 0xb3u)) != 0u) {
        callGuest<void>(kActorHelper0294c5ccAddr, readPtr(self), 0u);
    }

    const u8* checkStr =
        isNight == 0 ? readPtr(addOffset(self, 0x158u)) : readPtr(addOffset(self, 0x160u));
    if (startsWithLiteral(checkStr, guestAddrToPtr(kStrSkipPrefixAddr))) {
        callGuest<void>(kHelper027a8f58Addr, self);
        return;
    }

    botw::GuestLocal<SafeStringRaw> animName;
    animName->strAddr = readU32(addOffset(self, 0x158u));
    animName->vtableAddr = kSafeStringVtableAddr;
    u32 actionNameAddr = kStrActionDayAddr;

    if (isNight == 0) {
        const bool isSpecial = isSpecialNpcName(self);
        if (isSpecial &&
            ((readU32(addOffset(readPtr(addOffset(self, 0x194u)), 0xb34u)) >> 20) & 1u) == 0u) {
            if (safeStringEqualsLiteral(addOffset(self, 0x108u), kStrCheckStateAddr)) {
                callGuest<void>(kActorHelper02b41780Addr, readPtr(self), 0u);
                callGuest<void>(kHelper027a8160Addr, self, 1u);
            }
            u8* actor = readPtr(self);
            writeU32(addOffset(actor, 0x364u), readU32(addOffset(actor, 0x364u)) & ~0x8u);
        }
    } else {
        callGuest<void>(kSafeStringAssignAddr, animName.ptr(), addOffset(self, 0x160u));
        actionNameAddr = kStrActionNightAddr;
    }

    if (readU8(addOffset(self, 0x35u)) == 0u && readU8(addOffset(self, 0x36u)) == 0u) {
        if (checkType != 0) {
            botw::GuestLocal<SafeStringRaw> typeStr;
            typeStr->strAddr = callGuest<u32>(kGetActorParamStrAddr,
                                              readPtr(addOffset(readPtr(self), 0x394u)), 0x3bu, 1u);
            typeStr->vtableAddr = kSafeStringVtableAddr;

            botw::GuestLocal<SafeStringRaw> replacement;
            replacement->vtableAddr = kSafeStringVtableAddr;
            if (safeStringEqualsLiteral(reinterpret_cast<u8*>(typeStr.ptr()), kStrType1Addr)) {
                replacement->strAddr = kStrAnimType1Addr;
            } else if (safeStringEqualsLiteral(reinterpret_cast<u8*>(typeStr.ptr()),
                                               kStrType2Addr)) {
                replacement->strAddr = kStrAnimType2Addr;
            } else {
                replacement->strAddr = kStrAnimDefaultAddr;
            }
            callGuest<void>(kSafeStringAssignAddr, animName.ptr(), replacement.ptr());
        }
    } else {
        callGuest<void>(kSafeStringAssignAddr, animName.ptr(), addOffset(self, 0x120u));
    }

    botw::GuestLocal<InlineParamPackRaw> paramPack;
    callGuest<void>(kConstructArrayAddr, paramPack.ptr(), 0x20u, 0x34u, kInlineParamElemCtorAddr);
    paramPack->count = 0u;

    botw::GuestLocal<SafeStringRaw> keyStr;
    keyStr->vtableAddr = kSafeStringVtableAddr;

    keyStr->strAddr = kStrParamNameAddr;
    callAssureTerm(reinterpret_cast<u8*>(animName.ptr()));
    callGuest<void>(kInlineParamAddPtrAddr, paramPack.ptr(),
                    guestAddrToPtr(static_cast<u32>(animName->strAddr)), keyStr.ptr(), 0u,
                    0xffffffffu);

    keyStr->strAddr = kStrParamFlag1Addr;
    callGuest<void>(kInlineParamAddValAddr, paramPack.ptr(), static_cast<u32>(isNight),
                    keyStr.ptr(), 0xffffffffu);

    keyStr->strAddr = kStrParamFlag2Addr;
    callGuest<void>(kInlineParamAddValAddr, paramPack.ptr(), extraFlag, keyStr.ptr(), 0xffffffffu);

    callGuest<void>(kChangeChildActionAddr, self, guestAddrToPtr(actionNameAddr), paramPack.ptr());
    callGuest<void>(kDestroyArrayAddr, paramPack.ptr(), 0x20u, 0x34u, kInlineParamElemDtorAddr, 0u,
                    0u);
#endif
}

void updateNpcMoveOrTurn027a9e60(u8* self) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
#else
    using namespace detail_act027b027c;

    bool isNight = false;
    if (callGuest<u32>(kCheckTimeFlagAddr, 1u) != 0u && readU8(addOffset(self, 0x34u)) != 0u) {
        isNight = true;
    }

    const bool matchedMoveType =
        isNight ? safeStringEqualsLiteral(addOffset(self, 0xc8u), kStrMoveTypeAddr)
                : safeStringEqualsLiteral(addOffset(self, 0xc0u), kStrMoveTypeAddr);
    const f32 farDistThresh =
        matchedMoveType ? readGuestF32(kFloatRayRadiusAddr) : readGuestF32(kFloatDistAltAddr);

    const u8* stateName =
        isNight ? readPtr(addOffset(self, 0x160u)) : readPtr(addOffset(self, 0x158u));
    bool nearTriggered = false;
    if (startsWithLiteral(stateName, guestAddrToPtr(kStrNearPrefixAddr))) {
        u8* actor = readPtr(self);
        botw::GuestLocal<Vec3fRaw> actorPos;
        actorPos->x = readF32(addOffset(actor, 0x204u));
        actorPos->y = readF32(addOffset(actor, 0x214u));
        actorPos->z = readF32(addOffset(actor, 0x224u));
        const f32 dist = callGuest<f32>(kVec3DistAddr, actorPos.ptr(), addOffset(self, 0x17cu));
        if (dist < readGuestF32(kFloatDistNearAddr)) {
            nearTriggered = true;
        }
    }
    if (nearTriggered) {
        callGuest<void>(kHelper027a8f58Addr, self);
        return;
    }

    {
        u8* actor = readPtr(self);
        botw::GuestLocal<Vec3fRaw> actorPos;
        actorPos->x = readF32(addOffset(actor, 0x204u));
        actorPos->y = readF32(addOffset(actor, 0x214u));
        actorPos->z = readF32(addOffset(actor, 0x224u));
        const f32 dist = callGuest<f32>(kVec3DistAddr, actorPos.ptr(), addOffset(self, 0x17cu));
        if (farDistThresh < dist) {
            callGuest<void>(kHelper027a9850Addr, self);
            return;
        }
    }

    botw::GuestLocal<SafeStringRaw> playerModeStr;
    playerModeStr->vtableAddr = kSafeStringVtableAddr;
    playerModeStr->strAddr =
        isNight ? readU32(addOffset(self, 0x128u)) : readU32(addOffset(self, 0x110u));

    botw::GuestLocal<Vec3fRaw> playerPos;
    u8* playerPosSrc = callGuest<u8*>(kGetPlayerPosAddr);
    playerPos->x = readF32(addOffset(playerPosSrc, 0x00u));
    playerPos->y = readF32(addOffset(playerPosSrc, 0x04u));
    playerPos->z = readF32(addOffset(playerPosSrc, 0x08u));

    if (safeStringEqualsLiteral(reinterpret_cast<u8*>(playerModeStr.ptr()), kStrPlayerCheckAddr)) {
        u8* actor = readPtr(self);
        botw::GuestLocal<Vec3fRaw> actorPos;
        actorPos->x = readF32(addOffset(actor, 0x204u));
        actorPos->y = readF32(addOffset(actor, 0x214u));
        actorPos->z = readF32(addOffset(actor, 0x224u));
        const f32 dist = callGuest<f32>(kVec3DistAddr, actorPos.ptr(), playerPos.ptr());
        const f32 radius = static_cast<f32>(static_cast<f64>(readS32(addOffset(self, 0xbcu))));
        if (dist < radius) {
            writeU8(addOffset(self, 0x35u), 1u);
            callGuest<void>(kHelper027a8210Addr, self);
            botw::GuestLocal<std::array<u8, 24>> targetInfo;
            callGuest<void>(kHelper027a9ce8Addr, targetInfo.ptr(), self);
            callGuest<void>(kEmitPosTargetAddr, self, targetInfo.ptr());
            return;
        }
    }

    u8* actor = readPtr(self);
    botw::GuestLocal<Vec3fRaw> forwardVec;
    forwardVec->x = readF32(addOffset(actor, 0x200u));
    forwardVec->y = readF32(addOffset(actor, 0x210u));
    forwardVec->z = readF32(addOffset(actor, 0x220u));

    botw::GuestLocal<Vec3fRaw> targetDir;
    targetDir->x = readGuestF32(kUnitZVec3Addr + 0x00u);
    targetDir->y = readGuestF32(kUnitZVec3Addr + 0x04u);
    targetDir->z = readGuestF32(kUnitZVec3Addr + 0x08u);

    botw::GuestLocal<std::array<u8, 52>> rotMat;
    callGuest<void>(kBuildRotMatYAddr, rotMat.ptr(), addOffset(self, 0x188u));
    callGuest<void>(kMat33MulVec3Addr, rotMat.ptr(), targetDir.ptr(), targetDir.ptr());

    const f32 dot = std::fmaf(static_cast<f32>(forwardVec->z), static_cast<f32>(targetDir->z),
                              static_cast<f32>(forwardVec->x) * static_cast<f32>(targetDir->x) +
                                  static_cast<f32>(forwardVec->y) * static_cast<f32>(targetDir->y));

    botw::GuestLocal<Vec3fRaw> crossVec;
    callGuest<void>(kCrossVec3Addr, forwardVec.ptr(), targetDir.ptr(), crossVec.ptr());
    const f32 crossLen = callGuest<f32>(kVec3LengthAddr, crossVec.ptr());
    const f64 angle =
        callGuest<f64>(kAtan2DoubleAddr, static_cast<f64>(crossLen), static_cast<f64>(dot));
    const bool angleOk = angle < static_cast<f64>(readGuestF32(kFloatAngleThreshAddr));

    u8* extObj = readPtr(addOffset(self, 0x194u));
    const s32 waitMode = readS32(addOffset(extObj, 0xb80u));
    if (waitMode > 0) {
        const s32 timerVal =
            isNight ? readS32(addOffset(self, 0xb8u)) : readS32(addOffset(self, 0xb4u));
        if (timerVal != 0) {
            if (timerVal == -1) {
                callGuest<void>(kHelper027a8210Addr, self);
            }
            const f32 waitTime = static_cast<f32>(static_cast<f64>(timerVal));
            writeF32(addOffset(self, 0x40u), waitTime);
            writeF32(addOffset(self, 0x44u), waitTime);
            writeF32(addOffset(self, 0x48u), readGuestF32(kFloatWaitDefaultAddr));
            callGuest<void>(kHelper027a90b4Addr, self, 1u, 0u);
            return;
        }

        writeU32(addOffset(extObj, 0xb80u), 0u);
        if (isSpecialNpcName(self)) {
            if (safeStringEqualsLiteral(addOffset(self, 0x108u), kStrMoveTypeAddr)) {
                callGuest<void>(kActorHelper02b41780Addr, readPtr(self), 0u);
                callGuest<void>(kHelper027a8160Addr, self, 1u);
                u8* ext2 = readPtr(addOffset(self, 0x194u));
                writeU32(addOffset(ext2, 0xb34u), readU32(addOffset(ext2, 0xb34u)) & ~0x00100000u);
            }
        }
        callGuest<void>(kHelper027a8210Addr, self);
        if (angleOk) {
            callGuest<void>(kHelper027a90b4Addr, self, 0u, 0u);
            return;
        }
        callGuest<void>(kEmitPosTargetAddr, self, addOffset(self, 0x188u));
        return;
    }

    const u32 extraFlag = callGuest<u32>(kHelper027a8210Addr, self);
    if (angleOk) {
        callGuest<void>(kHelper027a90b4Addr, self, static_cast<u32>(readU8(addOffset(self, 0x35u))),
                        extraFlag);
        return;
    }
    callGuest<void>(kEmitPosTargetAddr, self, addOffset(self, 0x188u));
#endif
}

f32 calcNpcTurnAngle027aa94c(u8* self) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    return 0.0f;
#else
    using namespace detail_act027b027c;

    botw::GuestLocal<SafeStringRaw> sectionStr;
    sectionStr->strAddr = kStrTurnSectionAddr;
    sectionStr->vtableAddr = kSafeStringVtableAddr;
    botw::GuestLocal<SafeStringRaw> keyStr;
    keyStr->strAddr = kStrTurnKeyAddr;
    keyStr->vtableAddr = kSafeStringVtableAddr;

    u8* entry = callGuest<u8*>(kResolveResourceEntryAddr, readPtr(self), sectionStr.ptr(),
                               keyStr.ptr(), 0u);
    const f32 posTurnAngle = readGuestF32(kFloatTurnAnglePosAddr);
    if (entry != nullptr) {
        botw::GuestLocal<std::array<u8, 0x128>> parsedBuf;
        botw::GuestLocal<SafeStringRaw> paramKey;
        paramKey->strAddr = kStrTurnParamAddr;
        paramKey->vtableAddr = kSafeStringVtableAddr;
        if (callGuest<u32>(kParseParamStringAddr, addOffset(entry, 0x1cu), parsedBuf.ptr(),
                           paramKey.ptr()) != 0u) {
            botw::GuestLocal<SafeStringRaw> dirStr;
            dirStr->strAddr = readU32(parsedBuf.ptr()->data());
            dirStr->vtableAddr = kSafeStringVtableAddr;
            if (safeStringEqualsLiteral(reinterpret_cast<u8*>(dirStr.ptr()), kStrTurnLeftAddr)) {
                return posTurnAngle;
            }
            if (safeStringEqualsLiteral(reinterpret_cast<u8*>(dirStr.ptr()), kStrTurnRightAddr)) {
                return readGuestF32(kFloatTurnAngleNegAddr);
            }
        }
    }

    u8* navMesh = callGuest<u8*>(kGetNavMeshAddr, readPtr(self));
    u8* actor = readPtr(self);
    const u32 vtable = readU32(addOffset(actor, 0xe8u));
    u8* rayCtx = callGuest<u8*>(readGuestU32(vtable + 0x16cu), actor);
    const f32 zeroF = readGuestF32(kFloatZeroAddr);
    if (navMesh == nullptr || rayCtx == nullptr) {
        return zeroF;
    }

    botw::GuestLocal<botw::be<f32>> navHeight;
    *navHeight = readGuestF32(kFloatNavDefaultHAddr);
    botw::GuestLocal<botw::be<f32>> navRadius;
    *navRadius = readGuestF32(kFloatHalfAddr);
    callGuest<void>(kQueryNavHeightAddr, navMesh, navHeight.ptr(), navRadius.ptr(), 0u);

    u8* actor2 = readPtr(self);
    f32 dirX = readF32(addOffset(actor2, 0x200u));
    f32 dirY = zeroF;
    f32 dirZ = readF32(addOffset(actor2, 0x220u));
    const f32 threeVal = readGuestF32(kFloatThreeAddr);
    const f32 lenSq = std::fmaf(dirX, dirX, dirZ * dirZ);
    if (lenSq > zeroF) {
        const f32 invLen = invSqrtNewton(lenSq, threeVal);
        dirX *= invLen;
        dirY *= invLen;
        dirZ *= invLen;
    }

    botw::GuestLocal<Vec3fRaw> rotAngles;
    rotAngles->x = zeroF;
    rotAngles->y = posTurnAngle;
    rotAngles->z = zeroF;
    botw::GuestLocal<std::array<botw::be<f32>, 9>> rotMat;
    callGuest<void>(kBuildRotMatEulerAddr, rotMat.ptr(), rotAngles.ptr());

    const f32 rDirX = std::fmaf(
        static_cast<f32>((*rotMat)[2]), dirZ,
        std::fmaf(static_cast<f32>((*rotMat)[0]), dirX, static_cast<f32>((*rotMat)[1]) * dirY));
    const f32 rDirY = std::fmaf(
        static_cast<f32>((*rotMat)[5]), dirZ,
        std::fmaf(static_cast<f32>((*rotMat)[3]), dirX, static_cast<f32>((*rotMat)[4]) * dirY));
    const f32 rDirZ = std::fmaf(
        static_cast<f32>((*rotMat)[8]), dirZ,
        std::fmaf(static_cast<f32>((*rotMat)[6]), dirX, static_cast<f32>((*rotMat)[7]) * dirY));

    const f32 stepDist = readGuestF32(kFloatRayStepDistAddr);
    const f32 offsetH = readGuestF32(kFloatRayOffsetHAddr);
    const f32 rayRadius = readGuestF32(kFloatRayRadiusAddr);
    const f32 outHeight = static_cast<f32>(*navHeight);
    const f32 unitYX = readGuestF32(kUnitYVec3Addr + 0x00u) * offsetH;
    const f32 unitYY = readGuestF32(kUnitYVec3Addr + 0x04u) * offsetH;
    const f32 unitYZ = readGuestF32(kUnitYVec3Addr + 0x08u);

    u8* actor3 = readPtr(self);
    const f32 posX = readF32(addOffset(actor3, 0x204u));
    const f32 posY = readF32(addOffset(actor3, 0x214u));
    const f32 posZ = readF32(addOffset(actor3, 0x224u));

    const f32 stepX = rDirX * stepDist;
    const f32 stepY = rDirY * stepDist;
    const f32 stepZ = rDirZ * stepDist;

    botw::GuestLocal<Vec3fRaw> start1;
    start1->x = (posX + stepX) - unitYX;
    start1->y = (posY + stepY) - unitYY;
    start1->z = (posZ + stepZ) - unitYZ;

    botw::GuestLocal<Vec3fRaw> end1;
    end1->x = static_cast<f32>(start1->x) + rDirX * outHeight;
    end1->y = static_cast<f32>(start1->y) + rDirY * outHeight;
    end1->z = static_cast<f32>(start1->z) + rDirZ * outHeight;

    botw::GuestLocal<std::array<u8, 12>> rayA;
    botw::GuestLocal<std::array<u8, 12>> rayB;
    botw::GuestLocal<std::array<u8, 12>> rayHitInfo;

    callGuest<void>(kNavRaycastInitAddr, rayCtx, rayA.ptr(), rayHitInfo.ptr(), start1.ptr(),
                    rayRadius);
    callGuest<void>(kNavRaycastInitAddr, rayCtx, rayB.ptr(), rayHitInfo.ptr(), end1.ptr(),
                    rayRadius);

    const f32 heightScale = readGuestF32(kFloatRayHeightScaleAddr);
    const bool okPos = checkRayPair(rayA.ptr()->data(), rayB.ptr()->data(), *start1, *end1,
                                    threeVal, offsetH, heightScale);

    u8* actor4 = readPtr(self);
    const f32 pos2X = readF32(addOffset(actor4, 0x204u));
    const f32 pos2Y = readF32(addOffset(actor4, 0x214u));
    const f32 pos2Z = readF32(addOffset(actor4, 0x224u));
    const f32 step2Z = rDirZ * readGuestF32(kFloatRayStepDistAddr);

    botw::GuestLocal<Vec3fRaw> start2;
    start2->x = (pos2X - stepX) - unitYX;
    start2->y = (pos2Y - stepY) - unitYY;
    start2->z = (pos2Z - step2Z) - unitYZ;

    const f32 outHeight2 = static_cast<f32>(*navHeight);
    botw::GuestLocal<Vec3fRaw> end2;
    end2->x = static_cast<f32>(start2->x) + (-rDirX) * outHeight2;
    end2->y = static_cast<f32>(start2->y) + (-rDirY) * outHeight2;
    end2->z = static_cast<f32>(start2->z) + (-rDirZ) * outHeight2;

    botw::GuestLocal<std::array<u8, 12>> rayTmp;
    callGuest<void>(kNavRaycastInitAddr, rayCtx, rayTmp.ptr(), rayHitInfo.ptr(), start2.ptr(),
                    rayRadius);
    callGuest<void>(kNavRaycastAssignAddr, rayA.ptr(), rayTmp.ptr());
    callGuest<void>(kNavRaycastDtorAddr, rayTmp.ptr(), 2u);

    callGuest<void>(kNavRaycastInitAddr, rayCtx, rayTmp.ptr(), rayHitInfo.ptr(), end2.ptr(),
                    rayRadius);
    callGuest<void>(kNavRaycastAssignAddr, rayB.ptr(), rayTmp.ptr());
    callGuest<void>(kNavRaycastDtorAddr, rayTmp.ptr(), 2u);

    const bool okNeg = checkRayPair(rayA.ptr()->data(), rayB.ptr()->data(), *start2, *end2,
                                    threeVal, offsetH, heightScale);

    f32 result = zeroF;
    if (okPos) {
        if (okNeg) {
            const u32 rnd = callGuest<u32>(kRandomGetU32Addr,
                                           guestAddrToPtr(readGuestU32(kGlobalRandomPtrAddr)));
            const s32 sign = static_cast<s32>(rnd & 2u) - 1;
            result = static_cast<f32>(static_cast<f64>(sign)) * posTurnAngle;
        } else {
            result = posTurnAngle;
        }
        callGuest<void>(kNavRaycastDtorAddr, rayB.ptr(), 2u);
        callGuest<void>(kNavRaycastDtorAddr, rayA.ptr(), 2u);
        return result;
    }

    callGuest<void>(kNavRaycastDtorAddr, rayB.ptr(), 2u);
    callGuest<void>(kNavRaycastDtorAddr, rayA.ptr(), 2u);
    if (okNeg) {
        return readGuestF32(kFloatTurnAngleNegAddr);
    }
    return zeroF;
#endif
}

} // namespace uking

BOTW_EXPORT(0x027a7338, &uking::resolveNpcTargetPosRot027a7338);
BOTW_EXPORT(0x027a87d8, &uking::updateNpcActionState027a87d8);
BOTW_EXPORT(0x027a90b4, &uking::startNpcWaitAction027a90b4);
BOTW_EXPORT(0x027a9e60, &uking::updateNpcMoveOrTurn027a9e60);
BOTW_EXPORT(0x027aa94c, &uking::calcNpcTurnAngle027aa94c);
