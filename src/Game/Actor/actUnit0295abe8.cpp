#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_0295abe8 {

constexpr u32 kVtableSafeString = 0x10263910u;
constexpr u32 kVtableBufferedSafeString = 0x10263950u;
constexpr u32 kVtableFixedSafeString9 = 0x1016d504u;
constexpr u32 kVtableActorIterA = 0x101b139cu;
constexpr u32 kVtableActorIterB = 0x101b18dcu;

constexpr u32 kAddrZeroF32 = 0x1016d398u;
constexpr u32 kAddrOneF32 = 0x1016d5f8u;
constexpr u32 kAddrHalfF32 = 0x1016d604u;
constexpr u32 kAddrThreeF32 = 0x1016d608u;
constexpr u32 kAddrEpsilonF32 = 0x1016d610u;
constexpr u32 kAddrRangeMinYF32 = 0x1016d614u;
constexpr u32 kAddrRangeMaxYF32 = 0x1016d618u;
constexpr u32 kAddrRangeScaleF32 = 0x1016d61cu;
constexpr u32 kAddrConeAngleF32 = 0x1016d620u;
constexpr u32 kAddrStrRight = 0x1016d624u;
constexpr u32 kAddrStrLeft = 0x1016d62cu;
constexpr u32 kAddrStrBack = 0x1016d634u;
constexpr u32 kAddrStrDelim = 0x1016d658u;
constexpr u32 kAddrPiF32 = 0x1016d684u;
constexpr u32 kAddrNegHalfPiF32 = 0x1016d688u;
constexpr u32 kAddrNegOneF32 = 0x1016d690u;
constexpr u32 kAddrCloseDistF32 = 0x1016d694u;

constexpr u32 kAddrRttiActorDesc = 0x1016d4b4u;
constexpr u32 kAddrRttiPlayerDesc = 0x1016d59cu;
constexpr u32 kAddrNullChar = 0x10263a00u;
constexpr u32 kAddrGlobalRandom = 0x1046c948u;
constexpr u32 kAddrRttiActorInitFlag = 0x10485cd8u;
constexpr u32 kAddrRttiActorInfo = 0x10485cdcu;
constexpr u32 kAddrRttiPlayerInitFlag = 0x10486440u;
constexpr u32 kAddrRttiPlayerInfo = 0x104864a4u;
constexpr u32 kAddrUnitZVec3 = 0x10549df4u;
constexpr u32 kAddrEmptyStrPtr = 0x10549fecu;

constexpr u32 kFnMakeRotMatrixXYZ = 0x020344ecu;
constexpr u32 kFnExtractDirName = 0x0294ccf8u;
constexpr u32 kFnCheckActorASEvent = 0x0294feecu;
constexpr u32 kFnSolveBallisticPitch = 0x02b656e4u;
constexpr u32 kFnCheckActorCylinder = 0x02b693b0u;
constexpr u32 kFnNotifyHorseEvent = 0x02d38b6cu;
constexpr u32 kFnIsLinkedHorseControllable = 0x02d3db14u;
constexpr u32 kFnAcquirePlayerHandle = 0x02d41c94u;
constexpr u32 kFnAssureTermination = 0x030b0fbcu;
constexpr u32 kFnUnlockMutex = 0x030bb69cu;
constexpr u32 kFnRandomGetU32 = 0x030c499cu;
constexpr u32 kFnQueryActorTag = 0x030e0790u;
constexpr u32 kFnCheckActorStateA = 0x030e2660u;
constexpr u32 kFnCheckActorStateB = 0x030e271cu;
constexpr u32 kFnCheckActorHidden = 0x030e2934u;
constexpr u32 kFnGetActorMatrix = 0x030e3a9cu;
constexpr u32 kFnGetActorVelocity = 0x030e4334u;
constexpr u32 kFnCheckActorFlagBit = 0x030e44e4u;
constexpr u32 kFnCheckActorDeadOrInactive = 0x030e46b0u;
constexpr u32 kFnGetActorStatusCode = 0x030e67d0u;
constexpr u32 kFnAdvanceActorList = 0x03180344u;
constexpr u32 kFnDestroyActorListIter = 0x03180688u;
constexpr u32 kFnDestroyActorHandle = 0x031f9d70u;
constexpr u32 kFnSetActorHandle = 0x031f9dc0u;
constexpr u32 kFnIsPlayerLink = 0x033976b4u;
constexpr u32 kFnLockActorTable = 0x0378d87cu;
constexpr u32 kFnLookupActorSlot = 0x0378d8dcu;
constexpr u32 kFnReleaseActorLink = 0x0378da14u;
constexpr u32 kFnIsActorLinkValid = 0x0378da88u;
constexpr u32 kFnCopyActorLink = 0x0378dc60u;
constexpr u32 kFnInitActorLink = 0x0378dca0u;
constexpr u32 kFnResolveActorRaw = 0x0378de50u;
constexpr u32 kFnGetEmptyActorLink = 0x037b4dd0u;
constexpr u32 kFnWrapAngleMod = 0x037cd910u;
constexpr u32 kFnRotateVec3X = 0x037ce4e0u;
constexpr u32 kFnRotateVec3Y = 0x037ce568u;
constexpr u32 kFnVec3Length = 0x03c6fcf0u;
constexpr u32 kFnOSBlockMove = 0x04004fd0u;
constexpr u32 kFnApproxCosScalar = 0x04210d48u;
constexpr u32 kFnAtan2F = 0x04210e90u;
constexpr u32 kFnAcosF = 0x04211114u;

constexpr u32 kTagHashCheck = 0xff2ecb67u;

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

struct GuestVec3 {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};
BOTW_CHECK_SIZE(GuestVec3, 12);

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* offsetGuest(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* offsetGuestConst(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(const u8* base, u32 offset) { return *offsetGuestConst(base, offset); }

inline u32 readGuestU32(const u8* base, u32 offset) {
    return static_cast<u32>(
        *reinterpret_cast<const botw::be<u32>*>(offsetGuestConst(base, offset)));
}

inline f32 readGuestF32(const u8* base, u32 offset) {
    return std::bit_cast<f32>(readGuestU32(base, offset));
}

inline u8* readGuestPtr(const u8* base, u32 offset) { return guestPtr(readGuestU32(base, offset)); }

inline void writeGuestU8(u8* base, u32 offset, u8 val) { *offsetGuest(base, offset) = val; }

inline void writeGuestU32(u8* base, u32 offset, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(offsetGuest(base, offset)) = val;
}

inline void writeGuestF32(u8* base, u32 offset, f32 val) {
    writeGuestU32(base, offset, std::bit_cast<u32>(val));
}

inline u8 readGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGlobalU32(u32 addr) { return readGuestU32(botw::guest_to_host<const u8>(addr), 0u); }

inline f32 readGlobalF32(u32 addr) { return std::bit_cast<f32>(readGlobalU32(addr)); }

inline u8* readGlobalPtr(u32 addr) { return guestPtr(readGlobalU32(addr)); }

inline void writeGlobalU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

inline Vec3 readVec3(const u8* base, u32 offset) {
    return {readGuestF32(base, offset), readGuestF32(base, offset + 4u),
            readGuestF32(base, offset + 8u)};
}

inline void writeVec3(u8* base, u32 offset, const Vec3& v) {
    writeGuestF32(base, offset, v.x);
    writeGuestF32(base, offset + 4u, v.y);
    writeGuestF32(base, offset + 8u, v.z);
}

inline void copyGuestVec3Bits(u8* dst, u32 dstOff, u32 srcAddr) {
    writeGuestU32(dst, dstOff, readGlobalU32(srcAddr));
    writeGuestU32(dst, dstOff + 4u, readGlobalU32(srcAddr + 4u));
    writeGuestU32(dst, dstOff + 8u, readGlobalU32(srcAddr + 8u));
}

inline void storeLocalVec3(botw::GuestLocal<GuestVec3>& dst, const Vec3& v) {
    writeVec3(reinterpret_cast<u8*>(dst.ptr()), 0u, v);
}

inline f32 mulF32(f32 a, f32 b) {
    volatile f32 res = static_cast<f32>(a * b);
    return res;
}

inline f32 addF32(f32 a, f32 b) {
    volatile f32 res = static_cast<f32>(a + b);
    return res;
}

inline f32 subF32(f32 a, f32 b) {
    volatile f32 res = static_cast<f32>(a - b);
    return res;
}

inline f32 negF32(f32 a) { return std::bit_cast<f32>(std::bit_cast<u32>(a) ^ 0x80000000u); }

inline f32 absF32(f32 a) { return std::bit_cast<f32>(std::bit_cast<u32>(a) & 0x7fffffffu); }

inline Vec3 mulVec3Scalar(const Vec3& v, f32 s) {
    return {mulF32(v.x, s), mulF32(v.y, s), mulF32(v.z, s)};
}

inline Vec3 addVec3(const Vec3& a, const Vec3& b) {
    return {addF32(a.x, b.x), addF32(a.y, b.y), addF32(a.z, b.z)};
}

inline Vec3 subVec3(const Vec3& a, const Vec3& b) {
    return {subF32(a.x, b.x), subF32(a.y, b.y), subF32(a.z, b.z)};
}

inline f32 dotVec3Fma(const Vec3& a, const Vec3& b) {
    const f32 xy = addF32(mulF32(a.x, b.x), mulF32(a.y, b.y));
    return std::fmaf(a.z, b.z, xy);
}

inline f32 rsqrtFast(f32 x) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(readGlobalF32(kAddrHalfF32)));
    const f32 sq = static_cast<f32>(est * est);
    const f32 nr = -std::fmaf(sq, x, -readGlobalF32(kAddrThreeF32));
    return mulF32(nr, halfEst);
}

inline void callSafeStringAssure(u8* strObj) {
    const u32 vtbl = readGuestU32(strObj, 0x04u);
    const u32 fnAddr = readGlobalU32(vtbl + 0x1cu);
    botw::abi::call<void>(fnAddr, strObj);
}

inline s32 calcSafeStringLen(u8* strObj, u8 nulChar) {
    callSafeStringAssure(strObj);
    const u8* cstr = readGuestPtr(strObj, 0x00u);
    if (readGuestU8(cstr, 0x00u) == nulChar) {
        return 0;
    }
    s32 len = 0;
    for (;;) {
        ++len;
        if (len > 0x80000) {
            return 0;
        }
        if (readGuestU8(cstr, static_cast<u32>(len)) == nulChar) {
            return len;
        }
    }
}

inline bool safeStringEqualsLiteral(u8* lhsStr, u32 litAddr, u8 nulChar) {
    botw::GuestLocal<std::array<u8, 0x08u>> rhsBuf{};
    u8* rhsStr = rhsBuf->data();
    writeGuestU32(rhsStr, 0x00u, litAddr);
    writeGuestU32(rhsStr, 0x04u, kVtableSafeString);

    callSafeStringAssure(lhsStr);
    callSafeStringAssure(lhsStr);
    const u32 lhsAddr = readGuestU32(lhsStr, 0x00u);
    callSafeStringAssure(rhsStr);
    const u32 rhsAddr = readGuestU32(rhsStr, 0x00u);

    if (lhsAddr == rhsAddr) {
        return true;
    }

    const u8* p1 = readGuestPtr(lhsStr, 0x00u);
    const u8* p2 = readGuestPtr(rhsStr, 0x00u);
    for (u32 i = 0u; i < 0x80001u; ++i) {
        const u8 c1 = readGuestU8(p1, i);
        const u8 c2 = readGuestU8(p2, i);
        if (c1 != c2) {
            return false;
        }
        if (c1 == nulChar) {
            return true;
        }
    }
    return false;
}

inline u32 advanceTokenIndex(u8* srcStr, u8* delimStr, u32 idx, u8 nulChar) {
    const s32 len = calcSafeStringLen(srcStr, nulChar);
    if (static_cast<s32>(idx) < 0 || static_cast<s32>(idx) > len) {
        return idx;
    }
    for (;;) {
        const u8* cstr = readGuestPtr(srcStr, 0x00u);
        const u8 ch = readGuestU8(cstr, idx);
        if (ch == nulChar) {
            return idx + 1u;
        }
        callSafeStringAssure(delimStr);
        const u8* delim = readGuestPtr(delimStr, 0x00u);
        for (u32 k = 0u; k < 0x80001u; ++k) {
            const u8 dc = readGuestU8(delim, k);
            if (dc == nulChar) {
                break;
            }
            if (dc == ch) {
                return idx + 1u;
            }
        }
        ++idx;
    }
}

inline f32 nextRandomUnitF32(f32 one) {
    const u32 raw = botw::abi::call<u32>(kFnRandomGetU32, readGlobalPtr(kAddrGlobalRandom));
    const f32 unitPlusOne = std::bit_cast<f32>((raw >> 9) | 0x3f800000u);
    return subF32(unitPlusOne, one);
}

inline void acquireActorHandleFromLink(u8* handleOut, const u8* linkPtr) {
    writeGuestU8(handleOut, 0x00u, 0u);
    writeGuestU32(handleOut, 0x04u, 0u);
    writeGuestU8(handleOut, 0x08u, 0u);

    const u32 slotIdx = readGuestU32(linkPtr, 0x04u);
    if (slotIdx == 0xffffffffu) {
        botw::abi::call<void>(kFnSetActorHandle, handleOut, 0u);
        return;
    }

    u8* lockObj = botw::abi::call<u8*>(kFnLockActorTable, readGuestPtr(linkPtr, 0x00u));
    u8* actor = botw::abi::call<u8*>(kFnLookupActorSlot, readGuestPtr(linkPtr, 0x00u),
                                     readGuestU32(linkPtr, 0x04u),
                                     static_cast<u32>(readGuestU8(linkPtr, 0x08u)));
    if (actor != nullptr) {
        if (readGlobalU32(kAddrRttiActorInitFlag) == 0u) {
            writeGlobalU32(kAddrRttiActorInfo, kAddrRttiActorDesc);
            writeGlobalU32(kAddrRttiActorInitFlag, 1u);
        }
        const u32 vtbl = readGuestU32(actor, 0xe8u);
        const u32 checkFn = readGlobalU32(vtbl + 0x0cu);
        const u32 isMatch = botw::abi::call<u32>(checkFn, actor, guestPtr(kAddrRttiActorInfo));
        if (isMatch == 0u) {
            actor = nullptr;
        }
        botw::abi::call<void>(kFnSetActorHandle, handleOut, actor);
    }
    if (lockObj != nullptr) {
        botw::abi::call<void>(kFnUnlockMutex, lockObj);
    }
}

inline f32 calcClampedVelocityAngle(u8* handle, const u8* actor, f32& outSpeed) {
    const u8* velPtr = botw::abi::call<u8*>(kFnGetActorVelocity, handle);
    Vec3 vel = readVec3(velPtr, 0x00u);
    const f32 zero = readGlobalF32(kAddrZeroF32);
    const f32 lenSq = std::fmaf(vel.z, vel.z, std::fmaf(vel.x, vel.x, mulF32(vel.y, vel.y)));
    f32 speed = lenSq;
    if (lenSq > zero) {
        const f32 inv = rsqrtFast(lenSq);
        vel = mulVec3Scalar(vel, inv);
        speed = mulF32(lenSq, inv);
    }
    outSpeed = speed;

    const Vec3 fwd = {readGuestF32(actor, 0x200u), readGuestF32(actor, 0x210u),
                      readGuestF32(actor, 0x220u)};
    f32 dot = dotVec3Fma(vel, fwd);
    const f32 negOne = readGlobalF32(kAddrNegOneF32);
    const f32 posOne = readGlobalF32(kAddrOneF32);
    if (dot < negOne) {
        dot = negOne;
    } else if (dot > posOne) {
        dot = posOne;
    }
    return botw::abi::call<f32>(kFnAcosF, dot);
}

} // namespace detail_0295abe8
#endif

void notifyPlayerHorseNearActor(u8* actor, u32 eventId, f32 radiusA, f32 radiusB, f32 strength) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0295abe8;

    if (!(strength > readGlobalF32(kAddrEpsilonF32))) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x08u>> eventNameBuf{};
    u8* eventName = eventNameBuf->data();
    writeGuestU32(eventName, 0x00u, kAddrNullChar);
    writeGuestU32(eventName, 0x04u, kVtableSafeString);

    if (botw::abi::call<u32>(kFnCheckActorASEvent, actor, eventName, eventId, 0u, 1u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x18u>> dirNameBuf{};
    u8* dirName = dirNameBuf->data();
    u8* dirText = offsetGuest(dirName, 0x0cu);
    writeGuestU32(dirName, 0x00u, botw::host_to_guest(dirText));
    writeGuestU32(dirName, 0x04u, kVtableBufferedSafeString);
    writeGuestU32(dirName, 0x08u, 9u);
    botw::abi::call<void>(kFnAssureTermination, dirName);

    const u8 nulChar = readGlobalU8(kAddrNullChar);
    writeGuestU8(readGuestPtr(dirName, 0x00u), 0x00u, nulChar);
    writeGuestU32(dirName, 0x04u, kVtableFixedSafeString9);
    botw::abi::call<void>(kFnExtractDirName, dirName, eventName);

    const bool isSideOrBack = safeStringEqualsLiteral(dirName, kAddrStrLeft, nulChar) ||
                              safeStringEqualsLiteral(dirName, kAddrStrRight, nulChar) ||
                              safeStringEqualsLiteral(dirName, kAddrStrBack, nulChar);
    const f32 effectiveRadius = isSideOrBack ? radiusB : radiusA;

    botw::GuestLocal<std::array<u8, 0x0cu>> playerHandleBuf{};
    u8* playerHandle = playerHandleBuf->data();
    writeGuestU8(playerHandle, 0x00u, 0u);
    writeGuestU32(playerHandle, 0x04u, 0u);
    writeGuestU8(playerHandle, 0x08u, 0u);

    botw::abi::call<void>(kFnAcquirePlayerHandle, playerHandle);
    const u8* playerMtx = botw::abi::call<u8*>(kFnGetActorMatrix, playerHandle);
    const Vec3 playerPos = {readGuestF32(playerMtx, 0x0cu), readGuestF32(playerMtx, 0x1cu),
                            readGuestF32(playerMtx, 0x2cu)};

    const u32 inRange =
        botw::abi::call<u32>(kFnCheckActorCylinder, actor, readGlobalF32(kAddrRangeMinYF32),
                             readGlobalF32(kAddrRangeMaxYF32), effectiveRadius, strength,
                             readGlobalF32(kAddrRangeScaleF32));
    if (inRange != 0u && botw::abi::call<u32>(kFnIsLinkedHorseControllable, playerHandle) != 0u) {
        const f32 zero = readGlobalF32(kAddrZeroF32);
        f32 dx = subF32(readGuestF32(actor, 0x204u), playerPos.x);
        f32 dy = zero;
        f32 dz = subF32(readGuestF32(actor, 0x224u), playerPos.z);

        const f32 lenSq = std::fmaf(dx, dx, mulF32(dz, dz));
        if (lenSq > zero) {
            const f32 inv = rsqrtFast(lenSq);
            dz = mulF32(dz, inv);
            dx = mulF32(dx, inv);
            dy = mulF32(dy, inv);
        }

        const u8* playerMtx2 = botw::abi::call<u8*>(kFnGetActorMatrix, playerHandle);
        const Vec3 playerFwd = {readGuestF32(playerMtx2, 0x08u), readGuestF32(playerMtx2, 0x18u),
                                readGuestF32(playerMtx2, 0x28u)};
        const f32 dot = dotVec3Fma({dx, dy, dz}, playerFwd);
        const f32 cosLimit =
            botw::abi::call<f32>(kFnApproxCosScalar, readGlobalF32(kAddrConeAngleF32));
        if (!(dot < cosLimit)) {
            botw::abi::call<void>(kFnNotifyHorseEvent, playerHandle, 1u, dirName, actor);
        }
    }

    botw::abi::call<void>(kFnDestroyActorHandle, playerHandle, 2u);
#else
    (void)actor;
    (void)eventId;
    (void)radiusA;
    (void)radiusB;
    (void)strength;
#endif
}
BOTW_EXPORT(0x0294ffa8, &notifyPlayerHorseNearActor);

u32 extractSecondToken(u8* outBufStr, u8* srcStr) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0295abe8;

    if (outBufStr == nullptr) {
        return 0u;
    }

    const u8 nulChar = readGlobalU8(kAddrNullChar);
    if (readGuestU8(readGuestPtr(srcStr, 0x00u), 0x00u) == nulChar) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x08u>> delim1Buf{};
    u8* delim1 = delim1Buf->data();
    writeGuestU32(delim1, 0x00u, kAddrStrDelim);
    writeGuestU32(delim1, 0x04u, kVtableSafeString);

    const u32 endIdx = static_cast<u32>(calcSafeStringLen(srcStr, nulChar) + 1);
    u32 tokStart = 0u;
    if (tokStart == endIdx) {
        return 0u;
    }

    tokStart = advanceTokenIndex(srcStr, delim1, tokStart, nulChar);
    if (tokStart == endIdx) {
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x08u>> delim2Buf{};
    u8* delim2 = delim2Buf->data();
    writeGuestU32(delim2, 0x00u, readGuestU32(delim1, 0x00u));
    writeGuestU32(delim2, 0x04u, kVtableSafeString);

    const u32 tokEnd = advanceTokenIndex(srcStr, delim2, tokStart, nulChar);
    s32 copyLen = static_cast<s32>(tokEnd - tokStart) - 1;

    const s32 srcLen = calcSafeStringLen(srcStr, nulChar);
    botw::GuestLocal<std::array<u8, 0x08u>> sliceBuf{};
    u8* sliceStr = sliceBuf->data();
    if (static_cast<s32>(tokStart) < 0 || static_cast<s32>(tokStart) > srcLen) {
        writeGuestU32(sliceStr, 0x00u, readGlobalU32(kAddrEmptyStrPtr));
    } else {
        writeGuestU32(sliceStr, 0x00u, readGuestU32(srcStr, 0x00u) + tokStart);
    }
    writeGuestU32(sliceStr, 0x04u, kVtableSafeString);

    u8* dstCstr = readGuestPtr(outBufStr, 0x00u);
    callSafeStringAssure(sliceStr);
    u8* srcSliceCstr = readGuestPtr(sliceStr, 0x00u);

    if (dstCstr != srcSliceCstr) {
        if (copyLen < 0) {
            copyLen = calcSafeStringLen(sliceStr, nulChar);
        }
        const s32 dstBufSize = static_cast<s32>(readGuestU32(outBufStr, 0x08u));
        if (copyLen >= dstBufSize) {
            copyLen = dstBufSize - 1;
        }
        botw::abi::call<void>(kFnOSBlockMove, dstCstr, srcSliceCstr, static_cast<u32>(copyLen), 0u);
        writeGuestU8(dstCstr, static_cast<u32>(copyLen), nulChar);
    }

    return 1u;
#else
    (void)outBufStr;
    (void)srcStr;
    return 0u;
#endif
}
BOTW_EXPORT(0x0295352c, &extractSecondToken);

void calcBallisticVelocity(u8* outVel, const u8* targetPos, const u8* originPos,
                           const u8* forwardDir, const u8* minAngles, const u8* maxAngles,
                           f32 speed, f32 gravity, f32 scatterRadius) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0295abe8;

    if (outVel == nullptr) {
        return;
    }

    botw::GuestLocal<GuestVec3> aimPosBuf{};
    botw::GuestLocal<GuestVec3> randDirBuf{};
    u8* aimPosPtr = reinterpret_cast<u8*>(aimPosBuf.ptr());
    u8* randDirPtr = reinterpret_cast<u8*>(randDirBuf.ptr());

    writeGuestU32(aimPosPtr, 0x00u, readGuestU32(targetPos, 0x00u));
    writeGuestU32(aimPosPtr, 0x04u, readGuestU32(targetPos, 0x04u));
    writeGuestU32(aimPosPtr, 0x08u, readGuestU32(targetPos, 0x08u));
    copyGuestVec3Bits(randDirPtr, 0x00u, kAddrUnitZVec3);

    const f32 one = readGlobalF32(kAddrOneF32);
    const f32 negHalfPi = readGlobalF32(kAddrNegHalfPiF32);
    const f32 pi = readGlobalF32(kAddrPiF32);

    const f32 rotX = std::fmaf(nextRandomUnitF32(one), pi, negHalfPi);
    botw::abi::call<void>(kFnRotateVec3X, randDirPtr, rotX);

    const f32 rotY = std::fmaf(nextRandomUnitF32(one), pi, negHalfPi);
    botw::abi::call<void>(kFnRotateVec3Y, randDirPtr, rotY);

    const Vec3 randDir = readVec3(randDirPtr, 0x00u);
    const f32 scatterDist = mulF32(nextRandomUnitF32(one), scatterRadius);
    const Vec3 scatterOffset = mulVec3Scalar(randDir, scatterDist);
    const Vec3 aimPos = addVec3(readVec3(aimPosPtr, 0x00u), scatterOffset);
    writeVec3(aimPosPtr, 0x00u, aimPos);

    Vec3 aimDir = subVec3(aimPos, readVec3(originPos, 0x00u));
    const f32 zero = readGlobalF32(kAddrZeroF32);
    const f32 lenSq =
        std::fmaf(aimDir.z, aimDir.z, std::fmaf(aimDir.x, aimDir.x, mulF32(aimDir.y, aimDir.y)));
    if (lenSq > zero) {
        const f32 inv = rsqrtFast(lenSq);
        aimDir = mulVec3Scalar(aimDir, inv);
    }

    auto writeFallback = [&]() {
        writeVec3(outVel, 0x00u, mulVec3Scalar(readVec3(randDirPtr, 0x00u), speed));
    };

    if ((aimDir.x == zero && aimDir.y == zero && aimDir.z == zero) || aimDir.x != aimDir.x ||
        aimDir.y != aimDir.y || aimDir.z != aimDir.z) {
        writeFallback();
        return;
    }

    botw::GuestLocal<botw::be<f32>> pitchLoBuf(zero);
    botw::GuestLocal<botw::be<f32>> pitchHiBuf(zero);
    botw::abi::call<void>(kFnSolveBallisticPitch, pitchLoBuf.ptr(), originPos, aimPosPtr,
                          pitchHiBuf.ptr(), speed, gravity);

    const f32 pLo = readGuestF32(reinterpret_cast<const u8*>(pitchLoBuf.ptr()), 0x00u);
    const f32 minP = readGuestF32(minAngles, 0x00u);
    const f32 maxP = readGuestF32(maxAngles, 0x00u);
    f32 pitch = pLo;
    if (minP > pLo || pLo > maxP) {
        const f32 pHi = readGuestF32(reinterpret_cast<const u8*>(pitchHiBuf.ptr()), 0x00u);
        if (!(minP > pHi) && !(pHi > maxP)) {
            pitch = pHi;
        } else if (pLo < minP) {
            pitch = minP;
        } else if (pLo > maxP) {
            pitch = maxP;
        }
    }

    const f32 baseYaw = botw::abi::call<f32>(kFnAtan2F, readGuestF32(forwardDir, 0x00u),
                                             readGuestF32(forwardDir, 0x08u));
    const f32 aimYaw = botw::abi::call<f32>(kFnAtan2F, aimDir.x, aimDir.z);
    f32 deltaYaw = botw::abi::call<f32>(kFnWrapAngleMod, subF32(aimYaw, baseYaw));

    const f32 minY = readGuestF32(minAngles, 0x04u);
    const f32 maxY = readGuestF32(maxAngles, 0x04u);
    if (deltaYaw < minY) {
        deltaYaw = minY;
    } else if (deltaYaw > maxY) {
        deltaYaw = maxY;
    }

    copyGuestVec3Bits(outVel, 0x00u, kAddrUnitZVec3);
    const Vec3 scaledZ = mulVec3Scalar(readVec3(outVel, 0x00u), speed);
    writeVec3(outVel, 0x00u, scaledZ);

    botw::GuestLocal<GuestVec3> eulerBuf{};
    botw::GuestLocal<std::array<u8, 0x24u>> rotMtxBuf{};
    storeLocalVec3(eulerBuf, {negF32(pitch), addF32(deltaYaw, baseYaw), zero});
    u8* rotMtx = rotMtxBuf->data();
    botw::abi::call<void>(kFnMakeRotMatrixXYZ, rotMtx, eulerBuf.ptr());

    const f32 vx = readGuestF32(outVel, 0x00u);
    const f32 vy = readGuestF32(outVel, 0x04u);
    const f32 vz = readGuestF32(outVel, 0x08u);

    const f32 rx = std::fmaf(
        readGuestF32(rotMtx, 0x08u), vz,
        std::fmaf(readGuestF32(rotMtx, 0x00u), vx, mulF32(readGuestF32(rotMtx, 0x04u), vy)));
    const f32 ryRaw = std::fmaf(
        readGuestF32(rotMtx, 0x14u), vz,
        std::fmaf(readGuestF32(rotMtx, 0x0cu), vx, mulF32(readGuestF32(rotMtx, 0x10u), vy)));
    const f32 ry = subF32(ryRaw, gravity);
    const f32 rz = std::fmaf(
        readGuestF32(rotMtx, 0x20u), vz,
        std::fmaf(readGuestF32(rotMtx, 0x18u), vx, mulF32(readGuestF32(rotMtx, 0x1cu), vy)));

    writeGuestF32(outVel, 0x00u, rx);
    writeGuestF32(outVel, 0x08u, rz);
    writeGuestF32(outVel, 0x04u, ry);

    if (rx != rx || ry != ry || rz != rz) {
        writeFallback();
    }
#else
    (void)outVel;
    (void)targetPos;
    (void)originPos;
    (void)forwardDir;
    (void)minAngles;
    (void)maxAngles;
    (void)speed;
    (void)gravity;
    (void)scatterRadius;
#endif
}
BOTW_EXPORT(0x02953edc, &calcBallisticVelocity);

u8* findNearbyTargetActorLink(u8* actor, u32 skipState4, f32 maxHorizDist, f32 minVelSpeed,
                              f32 maxVelAngle) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0295abe8;

    u8* listMgr = readGuestPtr(actor, 0x38cu);
    if (listMgr == nullptr) {
        return botw::abi::call<u8*>(kFnGetEmptyActorLink);
    }

    botw::GuestLocal<std::array<u8, 0x14u>> iterABuf{};
    u8* iterA = iterABuf->data();
    writeGuestU32(iterA, 0x00u, 0xffffffffu);
    writeGuestU32(iterA, 0x04u, 0u);
    writeGuestU32(iterA, 0x08u, 0u);
    writeGuestU32(iterA, 0x0cu, 0u);
    writeGuestU32(iterA, 0x10u, kVtableActorIterA);

    u8* node = botw::abi::call<u8*>(kFnAdvanceActorList, offsetGuest(listMgr, 0x04u), iterA);
    if (node == nullptr) {
        u8* emptyLink = botw::abi::call<u8*>(kFnGetEmptyActorLink);
        botw::abi::call<void>(kFnDestroyActorListIter, iterA, 0u);
        return emptyLink;
    }

    const f32 zero = readGlobalF32(kAddrZeroF32);
    const f32 maxCloseDist = readGlobalF32(kAddrCloseDistF32);
    const f32 maxAbsY = readGlobalF32(kAddrThreeF32);

    botw::GuestLocal<std::array<u8, 0x0cu>> handleABuf{};
    botw::GuestLocal<std::array<u8, 0x0cu>> handleBBuf{};
    botw::GuestLocal<std::array<u8, 0x20u>> iterBBuf{};
    u8* handleA = handleABuf->data();
    u8* handleB = handleBBuf->data();
    u8* iterB = iterBBuf->data();

    while (node != nullptr) {
        u8* nodeLink = offsetGuest(node, 0x04u);
        acquireActorHandleFromLink(handleA, nodeLink);

        bool skip = false;
        if (botw::abi::call<u32>(kFnCheckActorFlagBit, handleA, 30u) != 0u) {
            skip = true;
        } else if (botw::abi::call<u32>(kFnCheckActorHidden, handleA) != 0u) {
            skip = true;
        } else if (skipState4 != 0u &&
                   botw::abi::call<u32>(kFnGetActorStatusCode, handleA, 0xffffffffu) == 4u) {
            skip = true;
        }

        botw::abi::call<void>(kFnDestroyActorHandle, handleA, 2u);
        if (skip) {
            node = botw::abi::call<u8*>(kFnAdvanceActorList, offsetGuest(listMgr, 0x04u), iterA);
            continue;
        }

        const Vec3 nodePos = {readGuestF32(node, 0x58u), readGuestF32(node, 0x68u),
                              readGuestF32(node, 0x78u)};
        const Vec3 actorPos = {readGuestF32(actor, 0x204u), readGuestF32(actor, 0x214u),
                               readGuestF32(actor, 0x224u)};
        const Vec3 diff = subVec3(nodePos, actorPos);
        const f32 horizSq = std::fmaf(diff.x, diff.x, mulF32(diff.z, diff.z));
        const f32 horizDist =
            (horizSq > zero) ? mulF32(rsqrtFast(horizSq), horizSq) : mulF32(zero, horizSq);
        const f32 absY = absF32(diff.y);

        if (!(horizDist > maxCloseDist) && !(absY > maxAbsY)) {
            botw::abi::call<void>(kFnDestroyActorListIter, iterA, 0u);
            return nodeLink;
        }

        if (horizDist > maxHorizDist || absY > maxAbsY) {
            node = botw::abi::call<u8*>(kFnAdvanceActorList, offsetGuest(listMgr, 0x04u), iterA);
            continue;
        }

        writeGuestU32(iterB, 0x00u, 0xffffffffu);
        writeGuestU32(iterB, 0x04u, 0u);
        writeGuestU32(iterB, 0x08u, 0u);
        writeGuestU32(iterB, 0x0cu, 0u);
        writeGuestU32(iterB, 0x10u, kVtableActorIterB);
        u8* iterBLink = offsetGuest(iterB, 0x14u);
        botw::abi::call<void>(kFnInitActorLink, iterBLink);
        if (nodeLink != nullptr) {
            botw::abi::call<void>(kFnCopyActorLink, iterBLink, nodeLink);
        }

        u8* subList = readGuestPtr(listMgr, 0x1c4u);
        u8* subFound = (subList != nullptr)
                           ? botw::abi::call<u8*>(kFnAdvanceActorList, subList, iterB)
                           : nullptr;
        if (subFound == nullptr) {
            botw::abi::call<void>(kFnReleaseActorLink, iterBLink);
            botw::abi::call<void>(kFnDestroyActorListIter, iterB, 0u);
            node = botw::abi::call<u8*>(kFnAdvanceActorList, offsetGuest(listMgr, 0x04u), iterA);
            continue;
        }

        acquireActorHandleFromLink(handleB, nodeLink);
        f32 velSpeed = 0.0f;
        const f32 angle = calcClampedVelocityAngle(handleB, actor, velSpeed);
        botw::abi::call<void>(kFnDestroyActorHandle, handleB, 2u);
        botw::abi::call<void>(kFnReleaseActorLink, iterBLink);
        botw::abi::call<void>(kFnDestroyActorListIter, iterB, 0u);

        if (velSpeed < minVelSpeed || angle > maxVelAngle) {
            botw::abi::call<void>(kFnDestroyActorListIter, iterA, 0u);
            return nodeLink;
        }

        node = botw::abi::call<u8*>(kFnAdvanceActorList, offsetGuest(listMgr, 0x04u), iterA);
    }

    u8* emptyLink = botw::abi::call<u8*>(kFnGetEmptyActorLink);
    botw::abi::call<void>(kFnDestroyActorListIter, iterA, 0u);
    return emptyLink;
#else
    (void)actor;
    (void)skipState4;
    (void)maxHorizDist;
    (void)minVelSpeed;
    (void)maxVelAngle;
    return nullptr;
#endif
}
BOTW_EXPORT(0x02954b60, &findNearbyTargetActorLink);

u32 shouldAvoidLinkedActor(u8* linkPtr, const u8* selfActor, f32 maxDist, f32 minVelSpeed,
                           f32 maxVelAngle) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0295abe8;

    if (linkPtr == nullptr) {
        return 1u;
    }
    if (botw::abi::call<u32>(kFnIsActorLinkValid, linkPtr) == 0u) {
        return 1u;
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> handleBuf{};
    botw::GuestLocal<GuestVec3> diffBuf{};
    u8* handle = handleBuf->data();

    acquireActorHandleFromLink(handle, linkPtr);
    const u8* targetMtx = botw::abi::call<u8*>(kFnGetActorMatrix, handle);
    const Vec3 targetPos = {readGuestF32(targetMtx, 0x0cu), readGuestF32(targetMtx, 0x1cu),
                            readGuestF32(targetMtx, 0x2cu)};
    const Vec3 selfPos = {readGuestF32(selfActor, 0x204u), readGuestF32(selfActor, 0x214u),
                          readGuestF32(selfActor, 0x224u)};
    storeLocalVec3(diffBuf, subVec3(targetPos, selfPos));
    const f32 dist = botw::abi::call<f32>(kFnVec3Length, diffBuf.ptr());
    botw::abi::call<void>(kFnDestroyActorHandle, handle, 2u);

    if (!(dist < maxDist)) {
        return 1u;
    }

    acquireActorHandleFromLink(handle, linkPtr);
    f32 velSpeed = 0.0f;
    const f32 angle = calcClampedVelocityAngle(handle, selfActor, velSpeed);
    botw::abi::call<void>(kFnDestroyActorHandle, handle, 2u);

    if (!(velSpeed < minVelSpeed) && !(angle > maxVelAngle)) {
        return 1u;
    }

    if (botw::abi::call<u32>(kFnIsPlayerLink, linkPtr) != 0u) {
        u8* actor = botw::abi::call<u8*>(kFnResolveActorRaw, linkPtr, 0u, 0u);
        if (readGlobalU32(kAddrRttiActorInitFlag) == 0u) {
            writeGlobalU32(kAddrRttiActorInfo, kAddrRttiActorDesc);
            writeGlobalU32(kAddrRttiActorInitFlag, 1u);
        }
        if (actor != nullptr) {
            const u32 vtbl = readGuestU32(actor, 0xe8u);
            const u32 checkFn = readGlobalU32(vtbl + 0x0cu);
            if (botw::abi::call<u32>(checkFn, actor, guestPtr(kAddrRttiActorInfo)) == 0u) {
                actor = nullptr;
            }
        }
        if (readGlobalU32(kAddrRttiPlayerInitFlag) == 0u) {
            writeGlobalU32(kAddrRttiPlayerInitFlag, 1u);
            writeGlobalU32(kAddrRttiPlayerInfo, kAddrRttiPlayerDesc);
        }
        if (actor != nullptr) {
            const u32 vtbl = readGuestU32(actor, 0xe8u);
            const u32 checkFn = readGlobalU32(vtbl + 0x0cu);
            if (botw::abi::call<u32>(checkFn, actor, guestPtr(kAddrRttiPlayerInfo)) == 0u) {
                actor = nullptr;
            }
        }
        if (actor == nullptr) {
            return 0u;
        }
        const u32 fnA = readGlobalU32(readGuestU32(actor, 0xe8u) + 0x4b4u);
        if (botw::abi::call<u32>(fnA, actor) != 0u) {
            return 1u;
        }
        const u32 fnB = readGlobalU32(readGuestU32(actor, 0xe8u) + 0x65cu);
        if (botw::abi::call<u32>(fnB, actor) != 0u) {
            return 1u;
        }
        u8* sub = readGuestPtr(actor, 0x9b0u);
        if (sub != nullptr) {
            const u32 fnC = readGlobalU32(readGuestU32(sub, 0x00u) + 0x1cu);
            if (botw::abi::call<u32>(fnC, sub) != 0u) {
                return 1u;
            }
        }
        return 0u;
    }

    acquireActorHandleFromLink(handle, linkPtr);
    bool shouldAvoid = false;
    if (botw::abi::call<u32>(kFnCheckActorFlagBit, handle, 30u) != 0u) {
        shouldAvoid = true;
    } else if (botw::abi::call<u32>(kFnCheckActorDeadOrInactive, handle) != 0u) {
        shouldAvoid = true;
    } else if (botw::abi::call<u32>(kFnQueryActorTag, handle, kTagHashCheck) != 0u) {
        if (botw::abi::call<u32>(kFnGetActorStatusCode, handle, 0xffffffffu) == 1u &&
            botw::abi::call<u32>(kFnCheckActorStateA, handle) != 0u) {
            shouldAvoid = true;
        } else if (botw::abi::call<u32>(kFnGetActorStatusCode, handle, 0xffffffffu) == 2u &&
                   botw::abi::call<u32>(kFnCheckActorStateB, handle) != 0u) {
            shouldAvoid = true;
        } else if (botw::abi::call<u32>(kFnGetActorStatusCode, handle, 0xffffffffu) == 4u) {
            shouldAvoid = true;
        }
    } else {
        if (botw::abi::call<u32>(kFnGetActorStatusCode, handle, 0xffffffffu) == 1u) {
            shouldAvoid = true;
        } else if (botw::abi::call<u32>(kFnGetActorStatusCode, handle, 0xffffffffu) == 4u) {
            shouldAvoid = true;
        }
    }

    botw::abi::call<void>(kFnDestroyActorHandle, handle, 2u);
    return shouldAvoid ? 1u : 0u;
#else
    (void)linkPtr;
    (void)selfActor;
    (void)maxDist;
    (void)minVelSpeed;
    (void)maxVelAngle;
    return 0u;
#endif
}
BOTW_EXPORT(0x0295545c, &shouldAvoidLinkedActor);

} // namespace uking
