#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>

namespace ksys {

#if BOTW_GUEST_LAYOUT

namespace detail_030f1e40 {

constexpr u32 kPlayerMgrPtrAddr = 0x1046cd00u;
constexpr u32 kEventMgrPtrAddr = 0x1046d3acu;
constexpr u32 kEventUiFlagPtrAddr = 0x1046ff38u;

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtableAddr = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kFixedSafeString64VtableAddr = 0x1027d98cu;
constexpr u32 kFixedSafeString128BaseVtableAddr = 0x1027d9c4u;
constexpr u32 kFixedSafeString128VtableAddr = 0x1027d9f4u;

constexpr u32 kNpcRttiInitFlagAddr = 0x10486a90u;
constexpr u32 kNpcRttiInfoAddr = 0x10486a94u;
constexpr u32 kNpcRttiTypeAddr = 0x1027da3cu;

constexpr u32 kZeroFloatAddr = 0x1027d948u;
constexpr u32 kInvSqrtHalfAddr = 0x1027dc44u;
constexpr u32 kInvSqrtThreeAddr = 0x1027dc48u;
constexpr u32 kAngleLimitAddr = 0x1027dc4cu;
constexpr u32 kDistScaleActiveAddr = 0x1027dc50u;
constexpr u32 kDistScaleInactiveAddr = 0x1027dc54u;
constexpr u32 kCheckAngleKeyAddr = 0x1027dc58u;
constexpr u32 kCheckDistKeyAddr = 0x1027dc64u;
constexpr u32 kUpAxisVecAddr = 0x10549de8u;
constexpr u32 kForwardAxisVecAddr = 0x10549df4u;

constexpr u32 kKeyStateNameAddr = 0x1027dc70u;
constexpr u32 kTargetStateNameAddr = 0x1027dc78u;
constexpr u32 kKeyRootAAddr = 0x1027dc80u;
constexpr u32 kKeyModeTypeAddr = 0x1027dc90u;
constexpr u32 kKeyStateListAddr = 0x1027dca4u;
constexpr u32 kKeyRootBAddr = 0x1027dcb4u;
constexpr u32 kKeyStateParamAddr = 0x1027dcccu;
constexpr u32 kModeTypeAAddr = 0x1054aef8u;
constexpr u32 kModeTypeBAddr = 0x1054aef0u;

constexpr u32 kKeyEntryListAddr = 0x1027dfdc;
constexpr u32 kKeyEntryNameAddr = 0x1027dfe4;
constexpr u32 kNeedleSubstringAddr = 0x1027dfd4;

constexpr u32 kEmptySafeStringAddr = 0x10549fecu;
constexpr u32 kKeyEntryPointAddr = 0x1027dffcu;
constexpr u32 kFormatPatternAddr = 0x1027e004u;
constexpr u32 kTalkEntryPointAddr = 0x1027e00cu;
constexpr u32 kFixedEntryPointAddr = 0x1027e014u;
constexpr u32 kSpecialKeyAAddr = 0x1027e01cu;
constexpr u32 kSpecialKeyBAddr = 0x1027e02cu;
constexpr u32 kSpecialEntryCAddr = 0x1027e03cu;
constexpr u32 kDefaultBoolKeyAddr = 0x1027e048u;
constexpr u32 kBoolKeyOverrideAAddr = 0x1027e05cu;
constexpr u32 kBoolKeyOverrideBAddr = 0x1027e074u;
constexpr u32 kSpecialEntryDAddr = 0x1027e08cu;
constexpr u32 kActorSpecialTagHash = 0xcab53f3du;

constexpr u32 kByamlIterCtorDefaultAddr = 0x0396bd98u;
constexpr u32 kByamlIterCtorDataAddr = 0x0396bdd8u;
constexpr u32 kByamlIterAssignAddr = 0x0396bf1cu;
constexpr u32 kByamlIterIsValidAddr = 0x0396bf60u;
constexpr u32 kByamlIterTryGetIterByKeyAddr = 0x0396c2bcu;
constexpr u32 kByamlIterTryGetStringByKeyAddr = 0x0396c384u;
constexpr u32 kByamlIterTryGetIntByKeyAddr = 0x0396c450u;
constexpr u32 kByamlIterTryGetFloatByKeyAddr = 0x0396c600u;
constexpr u32 kByamlIterTryGetBoolByKeyAddr = 0x0396c6c8u;
constexpr u32 kByamlIterTryGetIterByIndexAddr = 0x0396c904u;
constexpr u32 kByamlIterGetSizeAddr = 0x0396ce3cu;

constexpr u32 kSafeStringAssignAddr = 0x030b0cb8u;
constexpr u32 kBufferedSafeStringFormatAddr = 0x030b0e10u;
constexpr u32 kBufferedSafeStringAssureTermAddr = 0x030b0fbcu;
constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;

constexpr u32 kGetActorMatrixAddr = 0x030e3a9cu;
constexpr u32 kResetEventConfigAddr = 0x030edb28u;
constexpr u32 kCheckAngleAndDistAddr = 0x030edc88u;
constexpr u32 kCheckActorTagInGroupAddr = 0x030ee08cu;
constexpr u32 kOnEventCalledAddr = 0x030ef4b4u;
constexpr u32 kDestroyActorHandleAddr = 0x031f9d70u;
constexpr u32 kLookupActorAnchorVecsAddr = 0x033a09bcu;
constexpr u32 kBuildRotationMtxAddr = 0x020225b4u;
constexpr u32 kTransformVecByMtxAddr = 0x03c6fe08u;
constexpr u32 kCalcSignedAngleAddr = 0x037cd9b8u;
constexpr u32 kCalcVecDistanceAddr = 0x03c6fd44u;
constexpr u32 kCopyActorResourceNameAddr = 0x0309aad0u;
constexpr u32 kActorHasTagAddr = 0x03394870u;
constexpr u32 kGetActorSubNameAddr = 0x0379a190u;
constexpr u32 kConstructEventDescAddr = 0x031cf5fcu;
constexpr u32 kDestroyEventDescAddr = 0x031cf8d0u;
constexpr u32 kCallEventAddr = 0x031ca008u;
constexpr u32 kRegisterPendingEventAddr = 0x0332dd68u;

constexpr s32 kSafeStringMaxLength = 0x80000;
constexpr u32 kSafeStringCompareLimit = 0x80001u;

struct SafeStringRaw {
    botw::be<u32> strAddr;
    botw::be<u32> vtableAddr;
};

struct FixedSafeString64Raw {
    botw::be<u32> strAddr;
    botw::be<u32> vtableAddr;
    botw::be<s32> bufferSize;
    std::array<u8, 64> buffer;
};

struct FixedSafeString128Raw {
    botw::be<u32> strAddr;
    botw::be<u32> vtableAddr;
    botw::be<s32> bufferSize;
    std::array<u8, 128> buffer;
};

struct ByamlIterRaw {
    botw::be<u32> dataAddr;
    botw::be<u32> rootAddr;
};

struct Vec3Raw {
    botw::be<u32> x;
    botw::be<u32> y;
    botw::be<u32> z;
};

struct Vec3fRaw {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};

struct ActorHandleRaw {
    u8 flag0;
    std::array<u8, 3> pad1;
    botw::be<u32> id;
    u8 flag8;
    std::array<u8, 3> pad9;
};

struct EventCallArgRaw {
    std::array<u8, 48> reserved;
    u8 flag48;
    u8 flag49;
    u8 flag50;
    u8 flag51;
    botw::be<u32> eventDescAddr;
    botw::be<u32> extraParam;
    botw::be<u32> actorAddr;
};

struct FieldKeyEntry {
    u32 offset;
    u32 keyAddr;
};

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8* guestByte(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u32 readU32(u8* base, s32 offset) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(botw::host_to_guest(base) +
                                                                      static_cast<u32>(offset)));
}

inline s32 readS32(u8* base, s32 offset) {
    return static_cast<s32>(*botw::guest_to_host<const botw::be<s32>>(botw::host_to_guest(base) +
                                                                      static_cast<u32>(offset)));
}

inline u8 readU8(u8* base, s32 offset) { return *offsetPtr(base, offset); }

inline void writeU32(u8* base, s32 offset, u32 value) {
    *botw::guest_to_host<botw::be<u32>>(botw::host_to_guest(base) + static_cast<u32>(offset)) =
        value;
}

inline void writeU8(u8* base, s32 offset, u8 value) { *offsetPtr(base, offset) = value; }

inline u32 readGlobalU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGlobalF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<const botw::be<f32>>(addr));
}

inline u8 readNullChar() { return *botw::guest_to_host<const u8>(kNullCharAddr); }

inline void assureSafeStringTerm(u32 safeStrAddr) {
    const u32 vtable = readGlobalU32(safeStrAddr + 4u);
    const u32 fnAddr = readGlobalU32(vtable + 28u);
    botw::abi::call<void>(fnAddr, guestByte(safeStrAddr));
}

inline s32 calcSafeStringLength(u32 cstrAddr, u8 nullChar) {
    s32 length = 0;
    if (*guestByte(cstrAddr) == nullChar)
        return 0;
    while (true) {
        ++length;
        if (length > kSafeStringMaxLength)
            return 0;
        ++cstrAddr;
        if (*guestByte(cstrAddr) == nullChar)
            return length;
    }
}

inline bool safeStringEquals(u32 lhsSafeStrAddr, u32 rhsSafeStrAddr) {
    assureSafeStringTerm(lhsSafeStrAddr);
    assureSafeStringTerm(lhsSafeStrAddr);
    const u32 lhsPtrBefore = readGlobalU32(lhsSafeStrAddr);
    assureSafeStringTerm(rhsSafeStrAddr);
    const u32 rhsPtr = readGlobalU32(rhsSafeStrAddr);
    if (lhsPtrBefore == rhsPtr)
        return true;

    const u8 nullChar = readNullChar();
    u32 lhsCursor = readGlobalU32(lhsSafeStrAddr);
    u32 rhsCursor = readGlobalU32(rhsSafeStrAddr);
    for (u32 i = 0; i < kSafeStringCompareLimit; ++i) {
        const u8 lhsByte = *guestByte(lhsCursor);
        const u8 rhsByte = *guestByte(rhsCursor);
        if (lhsByte != rhsByte)
            return false;
        if (lhsByte == nullChar)
            return true;
        ++lhsCursor;
        ++rhsCursor;
    }
    return false;
}

inline void copySafeStringToBuffer(u32 dstBufAddr, s32 dstBufSize, SafeStringRaw* srcSafeStr) {
    const u32 srcSafeStrAddr = botw::host_to_guest(srcSafeStr);
    assureSafeStringTerm(srcSafeStrAddr);
    const u32 srcPtr = static_cast<u32>(srcSafeStr->strAddr);
    if (dstBufAddr == srcPtr)
        return;

    assureSafeStringTerm(srcSafeStrAddr);
    const u8 nullChar = readNullChar();
    const u32 lenBaseAddr = static_cast<u32>(srcSafeStr->strAddr);
    s32 copyLen = calcSafeStringLength(lenBaseAddr, nullChar);
    if (copyLen >= dstBufSize)
        copyLen = dstBufSize - 1;
    botw::abi::call<void>(kOSBlockMoveAddr, guestByte(dstBufAddr), guestByte(srcPtr),
                          static_cast<u32>(copyLen), 0u);
    *guestByte(dstBufAddr + static_cast<u32>(copyLen)) = nullChar;
}

inline u32 ensureNpcRttiAndCast(u32 actorAddr) {
    auto* initFlag = botw::guest_to_host<botw::be<u32>>(kNpcRttiInitFlagAddr);
    if (static_cast<u32>(*initFlag) == 0u) {
        *initFlag = 1u;
        *botw::guest_to_host<botw::be<u32>>(kNpcRttiInfoAddr) = kNpcRttiTypeAddr;
    }
    if (actorAddr == 0u)
        return 0u;
    const u32 vtable = readGlobalU32(actorAddr + 232u);
    const u32 checkFn = readGlobalU32(vtable + 12u);
    if (botw::abi::call<u32>(checkFn, guestByte(actorAddr), guestByte(kNpcRttiInfoAddr)) == 0u)
        return 0u;
    return actorAddr;
}

inline f32 invSqrt(f32 x, f32 halfConst, f32 threeConst) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
    const f32 nr = std::fma(-estSq, x, threeConst);
    return nr * halfEst;
}

inline u32 tryAssignStringField(u8* self, u8* byamlIter, u32 fieldOffset, u32 keyAddr) {
    botw::GuestLocal<botw::be<u32>> outStrAddr;
    const u32 found = botw::abi::call<u32>(kByamlIterTryGetStringByKeyAddr, byamlIter,
                                           outStrAddr.ptr(), guestByte(keyAddr));
    if (found != 0u) {
        botw::GuestLocal<SafeStringRaw> tempStr;
        tempStr->strAddr = static_cast<u32>(*outStrAddr.ptr());
        tempStr->vtableAddr = kSafeStringVtableAddr;
        botw::abi::call<void>(kSafeStringAssignAddr, offsetPtr(self, static_cast<s32>(fieldOffset)),
                              tempStr.ptr());
    }
    return found;
}

inline void initFixedSafeString64(FixedSafeString64Raw* strObj) {
    const u32 bufAddr = botw::host_to_guest(strObj->buffer.data());
    strObj->strAddr = bufAddr;
    strObj->vtableAddr = kBufferedSafeStringVtableAddr;
    strObj->bufferSize = 64;
    botw::abi::call<void>(kBufferedSafeStringAssureTermAddr, strObj);
    *guestByte(static_cast<u32>(strObj->strAddr)) = readNullChar();
    strObj->vtableAddr = kFixedSafeString64VtableAddr;
}

inline void initFixedSafeString128FromCStr(FixedSafeString128Raw* strObj, u32 srcCStrAddr) {
    const u32 bufAddr = botw::host_to_guest(strObj->buffer.data());
    strObj->strAddr = bufAddr;
    strObj->vtableAddr = kBufferedSafeStringVtableAddr;
    strObj->bufferSize = 128;

    botw::GuestLocal<SafeStringRaw> srcSafeStr;
    srcSafeStr->strAddr = srcCStrAddr;
    srcSafeStr->vtableAddr = kSafeStringVtableAddr;

    botw::abi::call<void>(kBufferedSafeStringAssureTermAddr, strObj);
    strObj->vtableAddr = kFixedSafeString128BaseVtableAddr;

    const u32 dstBufAddr = static_cast<u32>(strObj->strAddr);
    copySafeStringToBuffer(dstBufAddr, static_cast<s32>(strObj->bufferSize), srcSafeStr.ptr());
    strObj->vtableAddr = kFixedSafeString128VtableAddr;
}

} // namespace detail_030f1e40

#endif // BOTW_GUEST_LAYOUT

bool checkEventAngleAndDistance_030edc88(u8* self, u8* byamlIter, u32 activeMode) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030f1e40;

    const u32 playerMgrAddr = readGlobalU32(kPlayerMgrPtrAddr);
    const u32 actorAddr = readU32(self, 0);
    const u32 targetProviderAddr = readGlobalU32(playerMgrAddr + 144u);

    if (actorAddr == 0u || targetProviderAddr == 0u || byamlIter == nullptr)
        return false;

    if (botw::abi::call<u32>(kByamlIterIsValidAddr, byamlIter) == 0u)
        return false;

    botw::GuestLocal<ActorHandleRaw> handle;
    handle->flag0 = 0;
    handle->id = 0u;
    handle->flag8 = 0;

    const u32 providerVtable = readGlobalU32(targetProviderAddr);
    const u32 getHandleFn = readGlobalU32(providerVtable + 12u);
    botw::abi::call<void>(getHandleFn, guestByte(targetProviderAddr), handle.ptr());

    u8* targetMtx = botw::abi::call<u8*>(kGetActorMatrixAddr, handle.ptr());

    botw::GuestLocal<Vec3Raw> targetPos;
    targetPos->x = readU32(targetMtx, 12);
    targetPos->y = readU32(targetMtx, 28);
    targetPos->z = readU32(targetMtx, 44);

    const u32 curActorAddr = readU32(self, 0);
    const f32 zeroConst = readGlobalF32(kZeroFloatAddr);

    botw::GuestLocal<Vec3Raw> actorPos;
    actorPos->x = readGlobalU32(curActorAddr + 516u);
    actorPos->y = readGlobalU32(curActorAddr + 532u);
    actorPos->z = readGlobalU32(curActorAddr + 548u);

    if (activeMode == 0u) {
        botw::GuestLocal<u8> shouldCheckAngle;
        *shouldCheckAngle.ptr() = 0;
        const u32 hasCheckAngle =
            botw::abi::call<u32>(kByamlIterTryGetBoolByKeyAddr, byamlIter, shouldCheckAngle.ptr(),
                                 guestByte(kCheckAngleKeyAddr));
        if (hasCheckAngle != 0u && *shouldCheckAngle.ptr() != 0) {
            const u32 angleActorAddr = readU32(self, 0);
            const u32 tagStrAddr = readU32(self, 96);
            const u8 nullChar = readNullChar();

            botw::GuestLocal<Vec3Raw> forwardDir;
            forwardDir->x = readGlobalU32(angleActorAddr + 512u);
            forwardDir->y = readGlobalU32(angleActorAddr + 528u);
            forwardDir->z = readGlobalU32(angleActorAddr + 544u);

            if (*guestByte(tagStrAddr) != nullChar) {
                const u32 altNameAddr = readU32(self, 112);
                const u32 chosenNameField = (*guestByte(altNameAddr) == nullChar) ? 80u : 112u;

                botw::GuestLocal<SafeStringRaw> anchorNameStr;
                anchorNameStr->strAddr = readU32(self, static_cast<s32>(chosenNameField));
                anchorNameStr->vtableAddr = kSafeStringVtableAddr;

                const u32 npcActorAddr = ensureNpcRttiAndCast(angleActorAddr);
                if (npcActorAddr != 0u) {
                    botw::GuestLocal<Vec3Raw> anchorVecA;
                    botw::GuestLocal<Vec3Raw> anchorVecB;
                    const u32 anchorFlag = *guestByte(npcActorAddr + 1425u);
                    if (botw::abi::call<u32>(kLookupActorAnchorVecsAddr, anchorVecB.ptr(),
                                             anchorVecA.ptr(), guestByte(npcActorAddr),
                                             anchorNameStr.ptr(), anchorFlag) != 0u) {
                        forwardDir->x = readGlobalU32(kForwardAxisVecAddr);
                        forwardDir->y = readGlobalU32(kForwardAxisVecAddr + 4u);
                        forwardDir->z = readGlobalU32(kForwardAxisVecAddr + 8u);

                        botw::GuestLocal<std::array<u8, 48>> rotMtx;
                        botw::abi::call<void>(kBuildRotationMtxAddr, rotMtx.ptr()->data(),
                                              anchorVecA.ptr());
                        botw::abi::call<void>(kTransformVecByMtxAddr, rotMtx.ptr()->data(),
                                              forwardDir.ptr(), forwardDir.ptr());
                    }
                }
            }

            const f32 targetX = std::bit_cast<f32>(static_cast<u32>(targetPos->x));
            const f32 targetY = std::bit_cast<f32>(static_cast<u32>(targetPos->y));
            const f32 targetZ = std::bit_cast<f32>(static_cast<u32>(targetPos->z));
            const f32 actorX = std::bit_cast<f32>(static_cast<u32>(actorPos->x));
            const f32 actorY = std::bit_cast<f32>(static_cast<u32>(actorPos->y));
            const f32 actorZ = std::bit_cast<f32>(static_cast<u32>(actorPos->z));

            botw::GuestLocal<Vec3fRaw> toTarget;
            const f32 diffX = targetX - actorX;
            const f32 diffY = targetY - actorY;
            const f32 diffZ = targetZ - actorZ;
            toTarget->x = diffX;
            toTarget->y = diffY;
            toTarget->z = diffZ;

            const f32 lenSq = std::fma(diffZ, diffZ, std::fma(diffX, diffX, diffY * diffY));
            if (lenSq > zeroConst) {
                const f32 invLen = invSqrt(lenSq, readGlobalF32(kInvSqrtHalfAddr),
                                           readGlobalF32(kInvSqrtThreeAddr));
                toTarget->z = diffZ * invLen;
                toTarget->x = diffX * invLen;
                toTarget->y = diffY * invLen;
            }

            botw::GuestLocal<Vec3Raw> outAxis;
            botw::GuestLocal<botw::be<f32>> outAngle;
            botw::abi::call<void>(kCalcSignedAngleAddr, outAxis.ptr(), outAngle.ptr(),
                                  forwardDir.ptr(), toTarget.ptr(), guestByte(kUpAxisVecAddr));

            const f32 angle = static_cast<f32>(*outAngle.ptr());
            if (angle > readGlobalF32(kAngleLimitAddr)) {
                botw::abi::call<void>(kDestroyActorHandleAddr, handle.ptr(), 2u);
                return false;
            }
        }
    }

    botw::GuestLocal<botw::be<f32>> maxDist;
    *maxDist.ptr() = zeroConst;
    if (botw::abi::call<u32>(kByamlIterTryGetFloatByKeyAddr, byamlIter, maxDist.ptr(),
                             guestByte(kCheckDistKeyAddr)) == 0u) {
        botw::abi::call<void>(kDestroyActorHandleAddr, handle.ptr(), 2u);
        return false;
    }

    const f32 distScale =
        readGlobalF32(activeMode != 0u ? kDistScaleActiveAddr : kDistScaleInactiveAddr);
    const f32 actualDist =
        botw::abi::call<f32>(kCalcVecDistanceAddr, targetPos.ptr(), actorPos.ptr());
    const f32 scaledLimit = static_cast<f32>(*maxDist.ptr()) * distScale;

    botw::abi::call<void>(kDestroyActorHandleAddr, handle.ptr(), 2u);
    return !(actualDist > scaledLimit);
#else
    (void)self;
    (void)byamlIter;
    (void)activeMode;
    return false;
#endif
}

void initEventStateConfig_030ee170(u8* self, u8* overrideIter, u32 stateNameAddr, u32 skipCheck) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030f1e40;

    if (overrideIter == nullptr) {
        const u32 actorAddr = readU32(self, 0);
        const u32 actorParamAddr = readGlobalU32(actorAddr + 924u);
        bool validRoot = false;
        botw::GuestLocal<ByamlIterRaw> rootIter;

        if (actorParamAddr != 0u) {
            const u32 subParamAddr = readGlobalU32(actorParamAddr + 136u);
            if (subParamAddr != 0u) {
                const u32 byamlDataAddr = readGlobalU32(subParamAddr + 576u);
                botw::abi::call<void>(kByamlIterCtorDataAddr, rootIter.ptr(),
                                      guestByte(byamlDataAddr));
                validRoot = (botw::abi::call<u32>(kByamlIterIsValidAddr, rootIter.ptr()) != 0u);
            }
        }

        if (!validRoot) {
            botw::abi::call<void>(kResetEventConfigAddr, self);
        } else {
            if (botw::abi::call<u32>(kByamlIterTryGetIterByKeyAddr, rootIter.ptr(),
                                     offsetPtr(self, 164), guestByte(kKeyRootAAddr)) != 0u) {
                botw::abi::call<void>(kByamlIterAssignAddr, offsetPtr(self, 132),
                                      offsetPtr(self, 164));
                botw::abi::call<void>(kByamlIterAssignAddr, offsetPtr(self, 140),
                                      offsetPtr(self, 132));
            }
            botw::abi::call<u32>(kByamlIterTryGetIterByKeyAddr, rootIter.ptr(),
                                 offsetPtr(self, 156), guestByte(kKeyRootBAddr));
            botw::abi::call<void>(kByamlIterAssignAddr, offsetPtr(self, 148), offsetPtr(self, 156));

            botw::GuestLocal<botw::be<u32>> modeTypeCStrAddr;
            if (botw::abi::call<u32>(kByamlIterTryGetStringByKeyAddr, rootIter.ptr(),
                                     modeTypeCStrAddr.ptr(), guestByte(kKeyModeTypeAddr)) == 0u) {
                botw::abi::call<void>(kResetEventConfigAddr, self);
            } else {
                botw::GuestLocal<SafeStringRaw> modeTypeStrA;
                modeTypeStrA->strAddr = static_cast<u32>(*modeTypeCStrAddr.ptr());
                modeTypeStrA->vtableAddr = kSafeStringVtableAddr;

                if (safeStringEquals(kModeTypeAAddr, botw::host_to_guest(modeTypeStrA.ptr()))) {
                    writeU32(self, 436, 1u);
                    botw::abi::call<void>(kResetEventConfigAddr, self);
                } else {
                    botw::GuestLocal<SafeStringRaw> modeTypeStrB;
                    modeTypeStrB->strAddr = static_cast<u32>(*modeTypeCStrAddr.ptr());
                    modeTypeStrB->vtableAddr = kSafeStringVtableAddr;

                    (void)safeStringEquals(kModeTypeBAddr, botw::host_to_guest(modeTypeStrB.ptr()));
                    writeU32(self, 436, 0u);
                    botw::abi::call<void>(kResetEventConfigAddr, self);
                }
            }
        }
    } else {
        botw::abi::call<void>(kByamlIterAssignAddr, offsetPtr(self, 132), overrideIter);
        botw::abi::call<void>(kByamlIterAssignAddr, offsetPtr(self, 140), offsetPtr(self, 132));
        writeU8(self, 178, 1);
        writeU32(self, 444, 1u);
        botw::abi::call<void>(kResetEventConfigAddr, self);
    }

    botw::GuestLocal<SafeStringRaw> stateNameStr;
    stateNameStr->strAddr = stateNameAddr;
    stateNameStr->vtableAddr = kSafeStringVtableAddr;

    const u32 dstNameBufAddr = readU32(self, 4);
    copySafeStringToBuffer(dstNameBufAddr, readS32(self, 12), stateNameStr.ptr());

    writeU8(self, 174, 0);
    writeU8(self, 175, 0);
    writeU8(self, 173, 1);

    if (botw::abi::call<u32>(kByamlIterIsValidAddr, offsetPtr(self, 132)) == 0u)
        return;

    botw::GuestLocal<ByamlIterRaw> listIter;
    botw::abi::call<void>(kByamlIterCtorDefaultAddr, listIter.ptr());
    if (botw::abi::call<u32>(kByamlIterTryGetIterByKeyAddr, offsetPtr(self, 132), listIter.ptr(),
                             guestByte(kKeyStateListAddr)) == 0u) {
        return;
    }

    botw::GuestLocal<ByamlIterRaw> elemIter;
    botw::GuestLocal<ByamlIterRaw> paramIter;
    botw::abi::call<void>(kByamlIterCtorDefaultAddr, elemIter.ptr());
    botw::abi::call<void>(kByamlIterCtorDefaultAddr, paramIter.ptr());

    for (s32 idx = 0; idx < botw::abi::call<s32>(kByamlIterGetSizeAddr, listIter.ptr()); ++idx) {
        botw::abi::call<u32>(kByamlIterTryGetIterByIndexAddr, listIter.ptr(), elemIter.ptr(), idx);
        if (botw::abi::call<u32>(kByamlIterIsValidAddr, elemIter.ptr()) == 0u)
            continue;

        botw::GuestLocal<botw::be<u32>> elemNameCStrAddr;
        if (botw::abi::call<u32>(kByamlIterTryGetStringByKeyAddr, elemIter.ptr(),
                                 elemNameCStrAddr.ptr(), guestByte(kKeyStateNameAddr)) == 0u) {
            continue;
        }

        botw::abi::call<u32>(kByamlIterTryGetIterByKeyAddr, elemIter.ptr(), paramIter.ptr(),
                             guestByte(kKeyStateParamAddr));

        botw::GuestLocal<SafeStringRaw> elemNameStr;
        elemNameStr->strAddr = static_cast<u32>(*elemNameCStrAddr.ptr());
        elemNameStr->vtableAddr = kSafeStringVtableAddr;

        botw::GuestLocal<SafeStringRaw> targetNameStr;
        targetNameStr->strAddr = kTargetStateNameAddr;
        targetNameStr->vtableAddr = kSafeStringVtableAddr;

        if (safeStringEquals(botw::host_to_guest(elemNameStr.ptr()),
                             botw::host_to_guest(targetNameStr.ptr()))) {
            u8 enabled = 0;
            if (skipCheck == 0u) {
                const u32 actorAddr = readU32(self, 0);
                if (*guestByte(actorAddr + 84u) == 1) {
                    const u32 curActive = readU8(self, 175);
                    if (botw::abi::call<u32>(kCheckAngleAndDistAddr, self, paramIter.ptr(),
                                             curActive) != 0u) {
                        if (botw::abi::call<u32>(kCheckActorTagInGroupAddr, self) != 0u)
                            enabled = 1;
                    }
                }
            }
            writeU8(self, 175, enabled);
            return;
        }
    }
#else
    (void)self;
    (void)overrideIter;
    (void)stateNameAddr;
    (void)skipCheck;
#endif
}

u32 loadEventConfigParams_030ee754(u8* self, u8* byamlIter) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030f1e40;

    if (byamlIter == nullptr)
        return 0u;
    if (botw::abi::call<u32>(kByamlIterIsValidAddr, byamlIter) == 0u)
        return 0u;

    static constexpr std::array<FieldKeyEntry, 6> kHeadStringFields = {{
        {192u, 0x1027de50u},
        {200u, 0x1027de64u},
        {208u, 0x1027de7cu},
        {216u, 0x1027de90u},
        {224u, 0x1027dd80u},
        {232u, 0x1027dd9cu},
    }};

    static constexpr std::array<FieldKeyEntry, 14> kIntFields = {{
        {240u, 0x1027dea8u},
        {244u, 0x1027debcu},
        {248u, 0x1027ded0u},
        {252u, 0x1027dd20u},
        {256u, 0x1027dd34u},
        {260u, 0x1027dd40u},
        {264u, 0x1027dce0u},
        {268u, 0x1027dee8u},
        {272u, 0x1027def8u},
        {276u, 0x1027df08u},
        {280u, 0x1027dcf0u},
        {284u, 0x1027ddacu},
        {288u, 0x1027ddc8u},
        {292u, 0x1027df1cu},
    }};

    static constexpr std::array<FieldKeyEntry, 17> kTailStringFields = {{
        {296u, 0x1027dd08u},
        {304u, 0x1027dd4cu},
        {312u, 0x1027dde8u},
        {320u, 0x1027de00u},
        {328u, 0x1027de1cu},
        {336u, 0x1027de2cu},
        {344u, 0x1027de3cu},
        {352u, 0x1027dcd8u},
        {360u, 0x1027dd68u},
        {368u, 0x1027dd74u},
        {376u, 0x1027df34u},
        {384u, 0x1027df48u},
        {392u, 0x1027df68u},
        {400u, 0x1027df88u},
        {408u, 0x1027dfa0u},
        {416u, 0x1027dfb4u},
        {424u, 0x1027dfc8u},
    }};

    for (const auto& entry : kHeadStringFields)
        tryAssignStringField(self, byamlIter, entry.offset, entry.keyAddr);

    for (const auto& entry : kIntFields) {
        botw::abi::call<u32>(kByamlIterTryGetIntByKeyAddr, byamlIter,
                             offsetPtr(self, static_cast<s32>(entry.offset)),
                             guestByte(entry.keyAddr));
    }

    u32 lastResult = 0u;
    for (const auto& entry : kTailStringFields)
        lastResult = tryAssignStringField(self, byamlIter, entry.offset, entry.keyAddr);

    return lastResult;
#else
    (void)self;
    (void)byamlIter;
    return 0u;
#endif
}

bool checkEventEntryMatch_030eed94(u8* self, u8* byamlIter) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030f1e40;

    botw::GuestLocal<ByamlIterRaw> listIter;
    botw::abi::call<void>(kByamlIterCtorDefaultAddr, listIter.ptr());
    if (botw::abi::call<u32>(kByamlIterTryGetIterByKeyAddr, byamlIter, listIter.ptr(),
                             guestByte(kKeyEntryListAddr)) == 0u) {
        return false;
    }

    botw::GuestLocal<ByamlIterRaw> firstIter;
    botw::abi::call<void>(kByamlIterCtorDefaultAddr, firstIter.ptr());
    if (botw::abi::call<u32>(kByamlIterTryGetIterByIndexAddr, listIter.ptr(), firstIter.ptr(),
                             0u) == 0u) {
        return false;
    }

    botw::GuestLocal<botw::be<u32>> entryNameCStrAddr;
    if (botw::abi::call<u32>(kByamlIterTryGetStringByKeyAddr, firstIter.ptr(),
                             entryNameCStrAddr.ptr(), guestByte(kKeyEntryNameAddr)) == 0u) {
        return false;
    }

    botw::GuestLocal<SafeStringRaw> candidateStr;
    candidateStr->strAddr = static_cast<u32>(*entryNameCStrAddr.ptr());
    candidateStr->vtableAddr = kSafeStringVtableAddr;

    botw::GuestLocal<SafeStringRaw> primaryNameStr;
    primaryNameStr->strAddr = readU32(self, 80);
    primaryNameStr->vtableAddr = kSafeStringVtableAddr;

    const u8 nullChar = readNullChar();
    const u32 altNamePtr = readU32(self, 104);
    if (*guestByte(altNamePtr) != nullChar)
        botw::abi::call<void>(kSafeStringAssignAddr, primaryNameStr.ptr(), offsetPtr(self, 104));

    const u32 candidateAddr = botw::host_to_guest(candidateStr.ptr());
    const u32 primaryAddr = botw::host_to_guest(primaryNameStr.ptr());
    if (!safeStringEquals(candidateAddr, primaryAddr)) {
        const u32 fallbackFieldAddr = botw::host_to_guest(self) + 112u;
        if (!safeStringEquals(candidateAddr, fallbackFieldAddr))
            return false;
    }

    const u32 groupStrAddr = readU32(self, 96);
    if (*guestByte(groupStrAddr) != nullChar)
        return true;

    const u32 npcActorAddr = ensureNpcRttiAndCast(readU32(self, 0));
    if (npcActorAddr == 0u)
        return false;

    botw::GuestLocal<SafeStringRaw> needleStr;
    needleStr->strAddr = kNeedleSubstringAddr;
    needleStr->vtableAddr = kSafeStringVtableAddr;

    const u32 actorLabelFieldAddr = npcActorAddr + 1812u;
    assureSafeStringTerm(actorLabelFieldAddr);
    const s32 haystackLen = calcSafeStringLength(readGlobalU32(actorLabelFieldAddr), nullChar);

    const u32 needleSafeStrAddr = botw::host_to_guest(needleStr.ptr());
    assureSafeStringTerm(needleSafeStrAddr);
    const s32 needleLen = calcSafeStringLength(static_cast<u32>(needleStr->strAddr), nullChar);

    const s32 maxStart = haystackLen - needleLen;
    if (maxStart < 0)
        return false;

    const u32 baseAssureFn = readGlobalU32(kSafeStringVtableAddr + 28u);
    botw::GuestLocal<SafeStringRaw> sliceStr;

    for (s32 startIdx = 0; startIdx <= maxStart; ++startIdx) {
        const u32 sliceCStrAddr = readGlobalU32(actorLabelFieldAddr) + static_cast<u32>(startIdx);
        sliceStr->strAddr = sliceCStrAddr;
        sliceStr->vtableAddr = kSafeStringVtableAddr;

        const u32 sliceSafeStrAddr = botw::host_to_guest(sliceStr.ptr());
        botw::abi::call<void>(baseAssureFn, sliceStr.ptr());
        assureSafeStringTerm(sliceSafeStrAddr);
        const u32 slicePtrBefore = static_cast<u32>(sliceStr->strAddr);
        assureSafeStringTerm(needleSafeStrAddr);
        const u32 needlePtr = static_cast<u32>(needleStr->strAddr);

        bool matched = false;
        if (slicePtrBefore == needlePtr || needleLen <= 0) {
            matched = true;
        } else {
            u32 sliceCursor = static_cast<u32>(sliceStr->strAddr);
            u32 needleCursor = needlePtr;
            matched = true;
            for (s32 rem = needleLen; rem > 0; --rem) {
                const u8 needleByte = *guestByte(needleCursor);
                const u8 sliceByte = *guestByte(sliceCursor);
                if (sliceByte != needleByte) {
                    matched = false;
                    break;
                }
                if (sliceByte == nullChar)
                    break;
                ++sliceCursor;
                ++needleCursor;
            }
        }

        if (matched)
            return static_cast<s32>(readGlobalU32(npcActorAddr + 2280u)) <= 1;
    }

    return false;
#else
    (void)self;
    (void)byamlIter;
    return false;
#endif
}

bool triggerActorEventFlow_030ef4c4(u8* self, u8* byamlIter, u8* keySafeStr, u32 useKeyOverrides,
                                    u32 dispatchImmediately) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_030f1e40;

    const u32 initialEventMgrAddr = readGlobalU32(kEventMgrPtrAddr);
    if (initialEventMgrAddr == 0u || readU32(self, 0) == 0u || byamlIter == nullptr)
        return false;

    botw::GuestLocal<SafeStringRaw> boolKeyStr;
    boolKeyStr->strAddr = kDefaultBoolKeyAddr;
    boolKeyStr->vtableAddr = kSafeStringVtableAddr;

    const u32 keySafeStrAddr = botw::host_to_guest(keySafeStr);
    if (useKeyOverrides != 0u) {
        botw::GuestLocal<SafeStringRaw> specialKeyA;
        specialKeyA->strAddr = kSpecialKeyAAddr;
        specialKeyA->vtableAddr = kSafeStringVtableAddr;

        if (safeStringEquals(keySafeStrAddr, botw::host_to_guest(specialKeyA.ptr()))) {
            botw::GuestLocal<SafeStringRaw> overrideBoolKey;
            overrideBoolKey->strAddr = kBoolKeyOverrideAAddr;
            overrideBoolKey->vtableAddr = kSafeStringVtableAddr;
            botw::abi::call<void>(kSafeStringAssignAddr, boolKeyStr.ptr(), overrideBoolKey.ptr());
        } else {
            botw::GuestLocal<SafeStringRaw> specialKeyB;
            specialKeyB->strAddr = kSpecialKeyBAddr;
            specialKeyB->vtableAddr = kSafeStringVtableAddr;

            if (safeStringEquals(keySafeStrAddr, botw::host_to_guest(specialKeyB.ptr()))) {
                botw::GuestLocal<SafeStringRaw> overrideBoolKey;
                overrideBoolKey->strAddr = kBoolKeyOverrideBAddr;
                overrideBoolKey->vtableAddr = kSafeStringVtableAddr;
                botw::abi::call<void>(kSafeStringAssignAddr, boolKeyStr.ptr(),
                                      overrideBoolKey.ptr());
            }
        }
    }

    const u32 emptyVtable = readGlobalU32(kEmptySafeStringAddr + 4u);
    botw::abi::call<void>(readGlobalU32(emptyVtable + 28u), guestByte(kEmptySafeStringAddr));
    const u32 emptyCStrAddr = readGlobalU32(kEmptySafeStringAddr);

    botw::GuestLocal<botw::be<u32>> entryPointCStrAddr;
    *entryPointCStrAddr.ptr() = emptyCStrAddr;

    botw::abi::call<void>(readGlobalU32(emptyVtable + 28u), guestByte(kEmptySafeStringAddr));

    botw::GuestLocal<botw::be<u32>> flowNameCStrAddr;
    *flowNameCStrAddr.ptr() = emptyCStrAddr;

    botw::GuestLocal<u8> eventBoolFlag;
    *eventBoolFlag.ptr() = 0;

    if (botw::abi::call<u32>(kByamlIterTryGetStringByKeyAddr, byamlIter, entryPointCStrAddr.ptr(),
                             guestByte(kKeyEntryPointAddr)) == 0u) {
        return false;
    }

    assureSafeStringTerm(keySafeStrAddr);
    if (botw::abi::call<u32>(kByamlIterTryGetStringByKeyAddr, byamlIter, flowNameCStrAddr.ptr(),
                             guestByte(readGlobalU32(keySafeStrAddr))) == 0u) {
        return false;
    }

    const u32 boolKeySafeStrAddr = botw::host_to_guest(boolKeyStr.ptr());
    assureSafeStringTerm(boolKeySafeStrAddr);
    if (botw::abi::call<u32>(kByamlIterTryGetBoolByKeyAddr, byamlIter, eventBoolFlag.ptr(),
                             guestByte(static_cast<u32>(boolKeyStr->strAddr))) == 0u) {
        return false;
    }

    const u8 nullChar = readNullChar();
    const u32 flowCStrAddr = static_cast<u32>(*flowNameCStrAddr.ptr());
    if (*guestByte(flowCStrAddr) == nullChar)
        return false;

    botw::GuestLocal<SafeStringRaw> entryPointStr;
    entryPointStr->strAddr = static_cast<u32>(*entryPointCStrAddr.ptr());
    entryPointStr->vtableAddr = kSafeStringVtableAddr;

    botw::GuestLocal<FixedSafeString64Raw> actorNameStr;
    initFixedSafeString64(actorNameStr.ptr());

    const u32 selfNameBufAddr = readU32(self, 4);
    if (*guestByte(selfNameBufAddr) == nullChar || (readU32(self, 448) & 1u) != 0u) {
        const u32 actorAddr = readU32(self, 0);
        const u32 actorParamAddr = readGlobalU32(actorAddr + 924u);
        const u32 subParamAddr = readGlobalU32(actorParamAddr + 136u);
        botw::abi::call<void>(kCopyActorResourceNameAddr, actorNameStr.ptr(),
                              guestByte(subParamAddr + 404u));
    } else {
        assureSafeStringTerm(botw::host_to_guest(self) + 4u);
        botw::GuestLocal<SafeStringRaw> selfNameCopy;
        selfNameCopy->strAddr = readU32(self, 4);
        selfNameCopy->vtableAddr = kSafeStringVtableAddr;
        copySafeStringToBuffer(static_cast<u32>(actorNameStr->strAddr),
                               static_cast<s32>(actorNameStr->bufferSize), selfNameCopy.ptr());
    }

    botw::GuestLocal<FixedSafeString128Raw> flowNameStr;
    initFixedSafeString128FromCStr(flowNameStr.ptr(), static_cast<u32>(*flowNameCStrAddr.ptr()));

    if (botw::abi::call<u32>(kActorHasTagAddr, guestByte(readU32(self, 0)), kActorSpecialTagHash) !=
        0u) {
        const u32 subNameAddr =
            botw::abi::call<u32>(kGetActorSubNameAddr, guestByte(readU32(self, 0)));
        if (subNameAddr != 0u && *guestByte(subNameAddr) != nullChar) {
            botw::abi::call<void>(kBufferedSafeStringFormatAddr, flowNameStr.ptr(),
                                  guestByte(kFormatPatternAddr),
                                  guestByte(static_cast<u32>(*flowNameCStrAddr.ptr())));
        }
    }

    const u32 npcActorAddr = ensureNpcRttiAndCast(readU32(self, 0));

    const u32 entryPointSafeStrAddr = botw::host_to_guest(entryPointStr.ptr());
    {
        botw::GuestLocal<SafeStringRaw> talkLiteral;
        talkLiteral->strAddr = kTalkEntryPointAddr;
        talkLiteral->vtableAddr = kSafeStringVtableAddr;

        if (safeStringEquals(entryPointSafeStrAddr, botw::host_to_guest(talkLiteral.ptr()))) {
            if (npcActorAddr != 0u) {
                const u32 overrideFlowCStrAddr = readGlobalU32(npcActorAddr + 1672u);
                botw::GuestLocal<SafeStringRaw> overrideFlowStr;
                overrideFlowStr->strAddr = overrideFlowCStrAddr;
                overrideFlowStr->vtableAddr = kSafeStringVtableAddr;
                if (*guestByte(overrideFlowCStrAddr) != nullChar) {
                    copySafeStringToBuffer(static_cast<u32>(flowNameStr->strAddr),
                                           static_cast<s32>(flowNameStr->bufferSize),
                                           overrideFlowStr.ptr());
                }
            }
        }
    }

    const u32 actorNameSafeStrAddr = botw::host_to_guest(actorNameStr.ptr());
    const u32 flowNameSafeStrAddr = botw::host_to_guest(flowNameStr.ptr());

    if (dispatchImmediately == 0u) {
        if (npcActorAddr == 0u)
            return false;
        assureSafeStringTerm(actorNameSafeStrAddr);
        const u32 actorNameCStr = static_cast<u32>(actorNameStr->strAddr);
        assureSafeStringTerm(flowNameSafeStrAddr);
        const u32 flowNameCStr = static_cast<u32>(flowNameStr->strAddr);
        botw::abi::call<void>(kRegisterPendingEventAddr, guestByte(npcActorAddr),
                              guestByte(actorNameCStr), guestByte(flowNameCStr),
                              guestByte(static_cast<u32>(*entryPointCStrAddr.ptr())));
        return true;
    }

    botw::GuestLocal<SafeStringRaw> specialEntryC;
    specialEntryC->strAddr = kSpecialEntryCAddr;
    specialEntryC->vtableAddr = kSafeStringVtableAddr;
    const bool isSpecialEntryC =
        safeStringEquals(entryPointSafeStrAddr, botw::host_to_guest(specialEntryC.ptr()));

    const u32 actorAddr = readU32(self, 0);
    if (readGlobalU32(actorAddr + 252u) != 0u)
        return false;
    const u32 actorFlagsPtr = readGlobalU32(actorAddr + 1276u);
    if (actorFlagsPtr != 0u && (readGlobalU32(actorFlagsPtr) & 0x00020000u) != 0u)
        return false;

    if (isSpecialEntryC) {
        if (readGlobalU32(kEventMgrPtrAddr) != 0u && readU32(self, 444) == 1u) {
            const u32 uiFlagObjAddr = readGlobalU32(kEventUiFlagPtrAddr);
            if (uiFlagObjAddr != 0u)
                *guestByte(uiFlagObjAddr + 65u) = 1;

            assureSafeStringTerm(actorNameSafeStrAddr);
            const u32 actorNameCStr = static_cast<u32>(actorNameStr->strAddr);
            assureSafeStringTerm(flowNameSafeStrAddr);
            const u32 flowNameCStr = static_cast<u32>(flowNameStr->strAddr);
            assureSafeStringTerm(entryPointSafeStrAddr);
            const u32 entryPointCStr = static_cast<u32>(entryPointStr->strAddr);

            botw::GuestLocal<std::array<u8, 284>> eventDesc;
            botw::abi::call<void>(kConstructEventDescAddr, eventDesc.ptr()->data(),
                                  guestByte(actorNameCStr), guestByte(flowNameCStr),
                                  guestByte(entryPointCStr));

            botw::GuestLocal<EventCallArgRaw> callArg;
            callArg->flag48 = 0;
            callArg->flag49 = 0;
            callArg->flag50 = 0;
            callArg->flag51 = 0;
            callArg->eventDescAddr = botw::host_to_guest(eventDesc.ptr()->data());
            callArg->extraParam = 0u;
            callArg->actorAddr = readU32(self, 0);

            botw::abi::call<u32>(kCallEventAddr, guestByte(readGlobalU32(kEventMgrPtrAddr)),
                                 callArg.ptr());
            botw::abi::call<void>(kDestroyEventDescAddr, eventDesc.ptr()->data(), 2u);
        }
        return readU32(self, 444) == 2u;
    }

    bool useFixedEntryPoint = false;
    {
        botw::GuestLocal<SafeStringRaw> specialEntryD;
        specialEntryD->strAddr = kSpecialEntryDAddr;
        specialEntryD->vtableAddr = kSafeStringVtableAddr;
        if (safeStringEquals(entryPointSafeStrAddr, botw::host_to_guest(specialEntryD.ptr()))) {
            botw::GuestLocal<SafeStringRaw> specialKeyA;
            specialKeyA->strAddr = kSpecialKeyAAddr;
            specialKeyA->vtableAddr = kSafeStringVtableAddr;
            if (safeStringEquals(keySafeStrAddr, botw::host_to_guest(specialKeyA.ptr())))
                useFixedEntryPoint = true;
        }
    }

    assureSafeStringTerm(actorNameSafeStrAddr);
    const u32 actorNameCStr = static_cast<u32>(actorNameStr->strAddr);
    assureSafeStringTerm(flowNameSafeStrAddr);
    const u32 flowNameCStr = static_cast<u32>(flowNameStr->strAddr);

    botw::GuestLocal<std::array<u8, 284>> eventDesc;
    if (useFixedEntryPoint) {
        botw::abi::call<void>(kConstructEventDescAddr, eventDesc.ptr()->data(),
                              guestByte(actorNameCStr), guestByte(flowNameCStr),
                              guestByte(kFixedEntryPointAddr));
    } else {
        assureSafeStringTerm(entryPointSafeStrAddr);
        const u32 entryPointCStr = static_cast<u32>(entryPointStr->strAddr);
        botw::abi::call<void>(kConstructEventDescAddr, eventDesc.ptr()->data(),
                              guestByte(actorNameCStr), guestByte(flowNameCStr),
                              guestByte(entryPointCStr));
    }

    botw::GuestLocal<EventCallArgRaw> callArg;
    callArg->flag48 = 0;
    callArg->flag49 = *eventBoolFlag.ptr();
    callArg->flag50 = 0;
    callArg->flag51 = 0;
    callArg->eventDescAddr = botw::host_to_guest(eventDesc.ptr()->data());
    callArg->extraParam = 0u;
    callArg->actorAddr = readU32(self, 0);

    const u32 called =
        botw::abi::call<u32>(kCallEventAddr, guestByte(initialEventMgrAddr), callArg.ptr());
    if (called != 0u) {
        if (useFixedEntryPoint) {
            botw::abi::call<void>(kOnEventCalledAddr, self);
        } else {
            botw::GuestLocal<SafeStringRaw> fixedEntryStr;
            fixedEntryStr->strAddr = kFixedEntryPointAddr;
            fixedEntryStr->vtableAddr = kSafeStringVtableAddr;
            if (safeStringEquals(entryPointSafeStrAddr, botw::host_to_guest(fixedEntryStr.ptr())))
                botw::abi::call<void>(kOnEventCalledAddr, self);
        }
        botw::abi::call<void>(kDestroyEventDescAddr, eventDesc.ptr()->data(), 2u);
        return true;
    }

    botw::abi::call<void>(kDestroyEventDescAddr, eventDesc.ptr()->data(), 2u);
    return false;
#else
    (void)self;
    (void)byamlIter;
    (void)keySafeStr;
    (void)useKeyOverrides;
    (void)dispatchImmediately;
    return false;
#endif
}

BOTW_EXPORT(0x030edc88, &checkEventAngleAndDistance_030edc88);
BOTW_EXPORT(0x030ee170, &initEventStateConfig_030ee170);
BOTW_EXPORT(0x030ee754, &loadEventConfigParams_030ee754);
BOTW_EXPORT(0x030eed94, &checkEventEntryMatch_030eed94);
BOTW_EXPORT(0x030ef4c4, &triggerActorEventFlow_030ef4c4);

} // namespace ksys
