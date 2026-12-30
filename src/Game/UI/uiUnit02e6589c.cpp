#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_ui02e6589c {

constexpr u32 kMoveTowardsVec3Addr = 0x020077e4u;
constexpr u32 kApproachFloatAddr = 0x02034490u;
constexpr u32 kActionHelper02bd3b0cAddr = 0x02bd3b0cu;
constexpr u32 kActorCheck02d3b340Addr = 0x02d3b340u;
constexpr u32 kActorCheck02d3e53cAddr = 0x02d3e53cu;
constexpr u32 kActorCheck02d3ef30Addr = 0x02d3ef30u;
constexpr u32 kActorCheck02d3f130Addr = 0x02d3f130u;
constexpr u32 kActorCheck02d3f330Addr = 0x02d3f330u;
constexpr u32 kCamGetRadiusAddr = 0x02e53de4u;
constexpr u32 kCamGetPosAddr = 0x02e53e98u;
constexpr u32 kReadGlobal10467d4cAddr = 0x02e54ff4u;
constexpr u32 kReadGlobal10467d50Addr = 0x02e55000u;
constexpr u32 kReadGlobal10467d54Addr = 0x02e5500cu;
constexpr u32 kReadGlobal10467d58Addr = 0x02e55018u;
constexpr u32 kReadGlobal10467d5cAddr = 0x02e55024u;
constexpr u32 kReadGlobal10467d60Addr = 0x02e55030u;
constexpr u32 kReadGlobal10467d64Addr = 0x02e5503cu;
constexpr u32 kCamCheckFlag02e55054Addr = 0x02e55054u;
constexpr u32 kReturnSelfAddr = 0x02e57e78u;
constexpr u32 kGetDeltaTimeAddr = 0x02e590f0u;
constexpr u32 kReadActorWorldPosAddr = 0x02e5aa84u;
constexpr u32 kQueryGroundHeightAddr = 0x02e5b500u;
constexpr u32 kGetGlobalActorHandleAddr = 0x02e5b5a8u;
constexpr u32 kCamCheck02e5c090Addr = 0x02e5c090u;
constexpr u32 kCamReset02e5f7a4Addr = 0x02e5f7a4u;
constexpr u32 kCamUpdate02e5f7a8Addr = 0x02e5f7a8u;
constexpr u32 kCamUpdate02e5f85cAddr = 0x02e5f85cu;
constexpr u32 kCamValidateVecAddr = 0x02e5f8a4u;
constexpr u32 kCamValidateFloatAddr = 0x02e5f8e8u;
constexpr u32 kCamTestLineAddr = 0x02e5fb1cu;
constexpr u32 kCamApply02e5fe08Addr = 0x02e5fe08u;
constexpr u32 kCamApply02e5ff98Addr = 0x02e5ff98u;
constexpr u32 kCamCommitSweepAddr = 0x02e61098u;
constexpr u32 kCamGetMinDistAddr = 0x02e62520u;
constexpr u32 kCastSetFlagAddr = 0x02e6258cu;
constexpr u32 kCamApplyPosAddr = 0x02e63908u;
constexpr u32 kCamSphereCastStepAddr = 0x02e63a4cu;
constexpr u32 kCamFlagCheck02e64478Addr = 0x02e64478u;
constexpr u32 kCamFlagCheck02e64490Addr = 0x02e64490u;
constexpr u32 kCamFlagCheck02e644ecAddr = 0x02e644ecu;
constexpr u32 kApproachDistSpringAddr = 0x02e65af8u;
constexpr u32 kGetActorSubPtrAAddr = 0x030e3a9cu;
constexpr u32 kQueryActorVecAddr = 0x030e5374u;
constexpr u32 kCheckWorldFlag031f6a5cAddr = 0x031f6a5cu;
constexpr u32 kActorHandleDtorAddr = 0x031f9d70u;
constexpr u32 kGetLayerWordIdxAddr = 0x0332ebe4u;
constexpr u32 kGetLayerBitMaskAddr = 0x0332ec0cu;
constexpr u32 kCastGetHitPosAddr = 0x034c991cu;
constexpr u32 kCastGetHitNormalAddr = 0x034c99ccu;
constexpr u32 kRayResetAddr = 0x034c9a48u;
constexpr u32 kSetResolvedMaskBitAddr = 0x034c9b4cu;
constexpr u32 kRaySetEndpointsAddr = 0x034c9df4u;
constexpr u32 kRayGetHitPointAddr = 0x034c9f68u;
constexpr u32 kRayInitAddr = 0x034cc1f8u;
constexpr u32 kRayDtorAddr = 0x034cc278u;
constexpr u32 kRayExecuteAddr = 0x034cc2ccu;
constexpr u32 kHitIterBeginAddr = 0x034cefacu;
constexpr u32 kHitIterEndAddr = 0x034cf0b4u;
constexpr u32 kCastClearAddr = 0x034d00c4u;
constexpr u32 kCastSetSegmentAddr = 0x034d0170u;
constexpr u32 kCastDebugDrawAddr = 0x034d156cu;
constexpr u32 kSphereCastCtorAddr = 0x034d1b60u;
constexpr u32 kSphereCastDtorAddr = 0x034d1dd0u;
constexpr u32 kSphereCastSetRadiusAddr = 0x034d1e64u;
constexpr u32 kProjectVecOntoDirAddr = 0x037cfc78u;
constexpr u32 kRejectVecFromDirAddr = 0x037cfcc4u;
constexpr u32 kIsInvalidVec3Addr = 0x037d1604u;
constexpr u32 kCrossVec3Addr = 0x03c6fc8cu;
constexpr u32 kVec3DistSqAddr = 0x03c6fcc8u;
constexpr u32 kVec3LengthAddr = 0x03c6fcf0u;
constexpr u32 kVec3DistAddr = 0x03c6fd44u;
constexpr u32 kTanDoubleAddr = 0x04210340u;
constexpr u32 kAtan2DoubleAddr = 0x04210e90u;

constexpr u32 kFloatOneAddr = 0x10216588u;
constexpr u32 kFloatZeroAddr = 0x10216590u;
constexpr u32 kFloatHalfAddr = 0x10216594u;
constexpr u32 kFloatThreeAddr = 0x10216598u;
constexpr u32 kFloatSpringRateAddr = 0x1021659cu;
constexpr u32 kFloatMarginAddr = 0x102165a0u;
constexpr u32 kFloatFollowStepAddr = 0x102165a4u;
constexpr u32 kFloatSlopeDistAddr = 0x102165a8u;
constexpr u32 kStrGroundHeightTagAddr = 0x102165acu;
constexpr u32 kStrActorPosTagAddr = 0x102165b4u;
constexpr u32 kStrQueryVecTagAddr = 0x102165ccu;
constexpr u32 kFloatStepBackScaleAddr = 0x10216600u;

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kHitIterVtableAddr = 0x102ccd20u;
constexpr u32 kZeroVec3Addr = 0x10549dd0u;
constexpr u32 kEmptyStringPtrAddr = 0x10549fecu;
constexpr u32 kDebugColor1Addr = 0x1054a52cu;
constexpr u32 kDebugColor2Addr = 0x1054a53cu;
constexpr u32 kDebugColor3Addr = 0x1054a54cu;

struct Vec3fRaw {
    botw::be<f32> x;
    botw::be<f32> y;
    botw::be<f32> z;
};
BOTW_CHECK_SIZE(Vec3fRaw, 0x0c);

struct DistPairRaw {
    botw::be<f32> curDist;
    botw::be<f32> target;
};
BOTW_CHECK_SIZE(DistPairRaw, 0x08);

struct SafeStringRaw {
    botw::be<u32> strAddr;
    botw::be<u32> vtableAddr;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);

struct ActorHandleRaw {
    u8 flag0;
    u8 pad1[3];
    botw::be<u32> ptr;
    u8 flag8;
    u8 pad9[3];
};
BOTW_CHECK_SIZE(ActorHandleRaw, 0x0c);

struct HitIterRaw {
    botw::be<u32> cur;
    botw::be<u32> unk4;
    botw::be<u32> end;
    botw::be<u32> unkC;
    botw::be<u32> vtable;
};
BOTW_CHECK_SIZE(HitIterRaw, 0x14);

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

inline Vec3fRaw readVec3(const u8* ptr) {
    Vec3fRaw v;
    v.x = readF32(ptr);
    v.y = readF32(addOffset(const_cast<u8*>(ptr), 0x04u));
    v.z = readF32(addOffset(const_cast<u8*>(ptr), 0x08u));
    return v;
}

inline Vec3fRaw readZeroVec3() {
    Vec3fRaw v;
    v.x = readGuestF32(kZeroVec3Addr + 0x00u);
    v.y = readGuestF32(kZeroVec3Addr + 0x04u);
    v.z = readGuestF32(kZeroVec3Addr + 0x08u);
    return v;
}

inline void writeVec3(u8* ptr, const Vec3fRaw& v) {
    writeF32(ptr, static_cast<f32>(v.x));
    writeF32(addOffset(ptr, 0x04u), static_cast<f32>(v.y));
    writeF32(addOffset(ptr, 0x08u), static_cast<f32>(v.z));
}

template <typename Ret, typename... Args> inline Ret callGuest(u32 addr, Args&&... args) {
    return botw::abi::call<Ret>(addr, std::forward<Args>(args)...);
}

inline f32 invSqrtNewton(f32 x) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 half = readGuestF32(kFloatHalfAddr);
    const f32 three = readGuestF32(kFloatThreeAddr);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    const f32 refine = -std::fmaf(estSq, x, -three);
    return refine * halfEst;
}

inline f32 invSqrtNewtonScaled(f32 x, f32 scale) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 half = readGuestF32(kFloatHalfAddr);
    const f32 three = readGuestF32(kFloatThreeAddr);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 scaledEst = static_cast<f32>(est * static_cast<f64>(scale));
    const f32 refine = -std::fmaf(estSq, x, -three);
    return refine * (scaledEst * half);
}

inline void applyCollisionLayerMasks(u8* filterObj) {
    constexpr std::array<u32, 7> kLayers = {0u, 8u, 9u, 10u, 2u, 12u, 6u};
    for (const u32 layer : kLayers) {
        botw::GuestLocal<botw::be<u32>> layerArg1;
        *layerArg1 = layer;
        const u32 bitMask = callGuest<u32>(kGetLayerBitMaskAddr, layerArg1.ptr());
        botw::GuestLocal<botw::be<u32>> layerArg2;
        *layerArg2 = layer;
        const u32 wordIdx = callGuest<u32>(kGetLayerWordIdxAddr, layerArg2.ptr());

        const u32 orOff = wordIdx < 2u ? (0x0cu + wordIdx * 4u) : 0x0cu;
        writeU32(addOffset(filterObj, orOff), readU32(addOffset(filterObj, orOff)) | bitMask);
        const u32 andOff = wordIdx < 2u ? (0x14u + wordIdx * 4u) : 0x14u;
        writeU32(addOffset(filterObj, andOff), readU32(addOffset(filterObj, andOff)) & ~bitMask);
    }
}

inline Vec3fRaw offsetAlongDir(const u8* basePtr, const u8* dirPtr, f32 dist) {
    Vec3fRaw out;
    out.x = readF32(basePtr) + readF32(dirPtr) * dist;
    out.y = readF32(addOffset(const_cast<u8*>(basePtr), 0x04u)) +
            readF32(addOffset(const_cast<u8*>(dirPtr), 0x04u)) * dist;
    out.z = readF32(addOffset(const_cast<u8*>(basePtr), 0x08u)) +
            readF32(addOffset(const_cast<u8*>(dirPtr), 0x08u)) * dist;
    return out;
}

} // namespace detail_ui02e6589c
#endif

namespace uking {

void updateCameraCollision02e600b4(u8* self, const u8* inParams, u32 userFlag) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)inParams;
    (void)userFlag;
#else
    using namespace detail_ui02e6589c;

    for (u32 i = 0u; i < 14u; ++i) {
        const u32 val = readU32(addOffset(const_cast<u8*>(inParams), i * 4u));
        writeU32(addOffset(self, 0x04u + i * 4u), val);
    }
    for (u32 i = 0u; i < 14u; ++i) {
        const u32 val = readU32(addOffset(self, 0x04u + i * 4u));
        writeU32(addOffset(self, 0x3cu + i * 4u), val);
    }
    writeU32(addOffset(self, 0x134u), userFlag);

    botw::GuestLocal<ActorHandleRaw> actorHandle;
    actorHandle->flag0 = 0u;
    actorHandle->ptr = 0u;
    actorHandle->flag8 = 0u;
    callGuest<void>(kGetGlobalActorHandleAddr, actorHandle.ptr());

    const u8 prevFlag = readU8(addOffset(self, 0x13du));
    writeU8(addOffset(self, 0x13du), 0u);
    writeU8(addOffset(self, 0x13eu), prevFlag);
    writeU8(addOffset(self, 0x13cu), 0u);
    writeU8(addOffset(self, 0x13bu), 0u);

    if (static_cast<u32>(actorHandle->ptr) == 0u) {
        writeU8(addOffset(self, 0x13bu), 1u);
        callGuest<void>(kCamReset02e5f7a4Addr, self);
        writeU8(addOffset(self, 0x140u), 0u);
        callGuest<void>(kActorHandleDtorAddr, actorHandle.ptr(), 2u);
        return;
    }

    if (readU8(addOffset(self, 0x13bu)) != 0u) {
        callGuest<void>(kCamReset02e5f7a4Addr, self);
        writeU8(addOffset(self, 0x140u), 0u);
        callGuest<void>(kActorHandleDtorAddr, actorHandle.ptr(), 2u);
        return;
    }

    callGuest<void>(kCamUpdate02e5f7a8Addr, self, addOffset(self, 0x04u));
    callGuest<void>(kCamUpdate02e5f85cAddr, self, addOffset(self, 0x04u));

    botw::GuestLocal<Vec3fRaw> actorMtxPos;
    *actorMtxPos = readZeroVec3();
    u8* actorMtx = callGuest<u8*>(kGetActorSubPtrAAddr, actorHandle.ptr());
    actorMtxPos->x = readF32(addOffset(actorMtx, 0x0cu));
    actorMtxPos->y = readF32(addOffset(actorMtx, 0x1cu));
    actorMtxPos->z = readF32(addOffset(actorMtx, 0x2cu));

    botw::GuestLocal<SafeStringRaw> tagStr;
    tagStr->strAddr = kStrActorPosTagAddr;
    tagStr->vtableAddr = kSafeStringVtableAddr;
    if (callGuest<u32>(kCamValidateVecAddr, self, actorMtxPos.ptr(), tagStr.ptr()) != 0u) {
        callGuest<void>(kActorHandleDtorAddr, actorHandle.ptr(), 2u);
        return;
    }

    botw::GuestLocal<Vec3fRaw> worldPos;
    *worldPos = readZeroVec3();
    if (callGuest<u32>(kReadActorWorldPosAddr, actorHandle.ptr(), worldPos.ptr()) == 0u) {
        callGuest<void>(kActorHandleDtorAddr, actorHandle.ptr(), 2u);
        return;
    }

    const u8 hasPrevAnchor = readU8(addOffset(self, 0xf0u));
    botw::GuestLocal<Vec3fRaw> queryVec;
    *queryVec = readZeroVec3();
    const u32 hasQueryVec = callGuest<u32>(kQueryActorVecAddr, actorHandle.ptr(), queryVec.ptr());

    tagStr->strAddr = kStrQueryVecTagAddr;
    tagStr->vtableAddr = kSafeStringVtableAddr;
    if (callGuest<u32>(kCamValidateVecAddr, self, queryVec.ptr(), tagStr.ptr()) != 0u) {
        callGuest<void>(kActorHandleDtorAddr, actorHandle.ptr(), 2u);
        return;
    }

    bool useDirectTarget = true;
    if ((readU8(addOffset(self, 0x139u)) & 1u) == 0u &&
        callGuest<u32>(kCamCheckFlag02e55054Addr) == 0u) {
        useDirectTarget = false;
    }

    const f32 zeroF = readGuestF32(kFloatZeroAddr);
    const f32 oneF = readGuestF32(kFloatOneAddr);
    const f32 marginF = readGuestF32(kFloatMarginAddr);

    botw::GuestLocal<Vec3fRaw> anchorPos;
    *anchorPos = readZeroVec3();
    botw::GuestLocal<Vec3fRaw> liftedPos;
    botw::GuestLocal<botw::be<f32>> groundHeight;
    *groundHeight = zeroF;
    f32 clearance = 0.0f;
    u32 foundGround = 0u;

    if (useDirectTarget) {
        anchorPos->x = readF32(addOffset(self, 0x10u));
        anchorPos->y = readF32(addOffset(self, 0x14u));
        anchorPos->z = readF32(addOffset(self, 0x18u));
        *liftedPos = *anchorPos;
        clearance = readF32(addOffset(self, 0x12cu)) + marginF;
        foundGround = callGuest<u32>(kQueryGroundHeightAddr, anchorPos.ptr(), groundHeight.ptr());
    } else {
        Vec3fRaw posA = *worldPos;
        if (callGuest<u32>(kActorCheck02d3b340Addr, actorHandle.ptr()) != 0u && hasQueryVec != 0u &&
            static_cast<f32>(posA.y) < static_cast<f32>(queryVec->y)) {
            posA.y = queryVec->y;
        }
        Vec3fRaw posB = hasQueryVec != 0u ? *queryVec : *worldPos;
        Vec3fRaw blendPos = posA;

        if (callGuest<u32>(kActorCheck02d3b340Addr, actorHandle.ptr()) == 0u) {
            f32 targetW = oneF;
            if (callGuest<u32>(kActorCheck02d3f330Addr, actorHandle.ptr()) == 0u &&
                callGuest<u32>(kActorCheck02d3ef30Addr, actorHandle.ptr()) == 0u) {
                targetW = zeroF;
            }
            botw::GuestLocal<botw::be<f32>> targetWLocal;
            *targetWLocal = targetW;
            if (readU8(addOffset(self, 0x140u)) == 0u) {
                writeF32(addOffset(self, 0x130u), targetW);
            } else {
                const f32 dt = callGuest<f32>(kGetDeltaTimeAddr, readPtr(self));
                callGuest<void>(kActionHelper02bd3b0cAddr, addOffset(self, 0x130u),
                                targetWLocal.ptr(), dt, readGuestF32(kFloatSpringRateAddr));
            }
            const f32 w = readF32(addOffset(self, 0x130u));
            const f32 invW = oneF - w;
            writeU8(addOffset(self, 0x140u), 1u);
            blendPos.x = static_cast<f32>(posA.x) * invW + static_cast<f32>(posB.x) * w;
            blendPos.y = static_cast<f32>(posA.y) * invW + static_cast<f32>(posB.y) * w;
            blendPos.z = static_cast<f32>(posA.z) * invW + static_cast<f32>(posB.z) * w;
        } else {
            writeU8(addOffset(self, 0x140u), 0u);
        }

        if (readU8(addOffset(self, 0xf0u)) == 0u) {
            *anchorPos = blendPos;
            *liftedPos = blendPos;
            clearance = readF32(addOffset(self, 0x12cu)) + marginF;
            foundGround =
                callGuest<u32>(kQueryGroundHeightAddr, anchorPos.ptr(), groundHeight.ptr());
        } else {
            u8* prevPtr = callGuest<u8*>(kReturnSelfAddr, addOffset(self, 0xe4u));
            botw::GuestLocal<Vec3fRaw> followPos;
            *followPos = readVec3(prevPtr);
            botw::GuestLocal<Vec3fRaw> blendLocal;
            *blendLocal = blendPos;
            callGuest<void>(kMoveTowardsVec3Addr, followPos.ptr(), blendLocal.ptr(),
                            readGuestF32(kFloatFollowStepAddr));
            const f32 dist = callGuest<f32>(kVec3DistAddr, followPos.ptr(), blendLocal.ptr());
            if (marginF < dist) {
                f32 dx = static_cast<f32>(followPos->x) - static_cast<f32>(blendLocal->x);
                f32 dy = static_cast<f32>(followPos->y) - static_cast<f32>(blendLocal->y);
                f32 dz = static_cast<f32>(followPos->z) - static_cast<f32>(blendLocal->z);
                const f32 lenSq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
                if (lenSq > zeroF) {
                    const f32 invLen = invSqrtNewton(lenSq);
                    dx *= invLen;
                    dy *= invLen;
                    dz *= invLen;
                }
                followPos->x = static_cast<f32>(blendLocal->x) + dx * marginF;
                followPos->y = static_cast<f32>(blendLocal->y) + dy * marginF;
                followPos->z = static_cast<f32>(blendLocal->z) + dz * marginF;
            }
            *anchorPos = *followPos;
            *liftedPos = *followPos;
            clearance = readF32(addOffset(self, 0x12cu)) + marginF;
            foundGround =
                callGuest<u32>(kQueryGroundHeightAddr, anchorPos.ptr(), groundHeight.ptr());
        }
    }

    if (foundGround != 0u) {
        botw::GuestLocal<SafeStringRaw> ghTag;
        ghTag->strAddr = kStrGroundHeightTagAddr;
        ghTag->vtableAddr = kSafeStringVtableAddr;
        if (callGuest<u32>(kCamValidateFloatAddr, self, groundHeight.ptr(), ghTag.ptr()) != 0u) {
            callGuest<void>(kActorHandleDtorAddr, actorHandle.ptr(), 2u);
            return;
        }
        const f32 minY = static_cast<f32>(*groundHeight) + clearance;
        const f32 curY = static_cast<f32>(anchorPos->y);
        liftedPos->y = (minY - curY) >= 0.0f ? minY : curY;
    }

    bool committed = false;
    if (useDirectTarget || (readU8(addOffset(self, 0x138u)) & 1u) != 1u ||
        callGuest<u32>(kCamTestLineAddr, self, anchorPos.ptr(), liftedPos.ptr()) != 0u) {
        *anchorPos = *liftedPos;
        committed = true;
    } else {
        if (callGuest<u32>(kActorCheck02d3f130Addr, actorHandle.ptr()) != 0u ||
            callGuest<u32>(kActorCheck02d3e53cAddr, actorHandle.ptr()) == 2u) {
            botw::GuestLocal<Vec3fRaw> highPos;
            highPos->x = liftedPos->x;
            highPos->y = static_cast<f32>(liftedPos->y) + oneF;
            highPos->z = liftedPos->z;
            if (callGuest<u32>(kCamTestLineAddr, self, anchorPos.ptr(), highPos.ptr()) != 0u) {
                *anchorPos = *highPos;
                writeU8(addOffset(self, 0x140u), 0u);
                committed = true;
            }
        }

        if (!committed && (callGuest<u32>(kActorCheck02d3f130Addr, actorHandle.ptr()) != 0u ||
                           callGuest<u32>(kActorCheck02d3e53cAddr, actorHandle.ptr()) == 2u)) {
            botw::GuestLocal<Vec3fRaw> slopeVec;
            *slopeVec = readVec3(addOffset(self, 0xf4u));
            const f32 sy = static_cast<f32>(slopeVec->y);
            slopeVec->y = sy >= 0.0f ? sy : zeroF;
            if (static_cast<f32>(slopeVec->x) == zeroF && static_cast<f32>(slopeVec->z) == zeroF) {
                slopeVec->z = oneF;
            }

            botw::GuestLocal<Vec3fRaw> flatVec;
            flatVec->x = slopeVec->x;
            flatVec->y = zeroF;
            flatVec->z = slopeVec->z;

            const f32 dot =
                std::fmaf(static_cast<f32>(slopeVec->z), static_cast<f32>(flatVec->z),
                          static_cast<f32>(slopeVec->x) * static_cast<f32>(flatVec->x) +
                              static_cast<f32>(slopeVec->y) * static_cast<f32>(flatVec->y));
            botw::GuestLocal<Vec3fRaw> crossOut;
            callGuest<void>(kCrossVec3Addr, slopeVec.ptr(), flatVec.ptr(), crossOut.ptr());
            const f32 crossLen = callGuest<f32>(kVec3LengthAddr, crossOut.ptr());
            const f64 angle =
                callGuest<f64>(kAtan2DoubleAddr, static_cast<f64>(crossLen), static_cast<f64>(dot));

            const f32 sx = static_cast<f32>(slopeVec->x);
            const f32 sz = static_cast<f32>(slopeVec->z);
            const f32 horizLenSq = std::fmaf(sx, sx, sz * sz);
            const f32 slopeDist = readGuestF32(kFloatSlopeDistAddr);
            slopeVec->y = zeroF;
            if (horizLenSq > zeroF) {
                const f32 invLen = invSqrtNewtonScaled(horizLenSq, slopeDist);
                slopeVec->x = sx * invLen;
                slopeVec->y = zeroF * invLen;
                slopeVec->z = sz * invLen;
            }
            const f64 tanVal = callGuest<f64>(kTanDoubleAddr, angle);
            slopeVec->x = static_cast<f32>(slopeVec->x) + static_cast<f32>(liftedPos->x);
            slopeVec->y = slopeDist * static_cast<f32>(tanVal) + static_cast<f32>(liftedPos->y);
            slopeVec->z = static_cast<f32>(slopeVec->z) + static_cast<f32>(liftedPos->z);

            if (callGuest<u32>(kCamTestLineAddr, self, anchorPos.ptr(), slopeVec.ptr()) != 0u) {
                *anchorPos = *slopeVec;
                writeU8(addOffset(self, 0x140u), 0u);
                committed = true;
            }
        }

        if (!committed && hasPrevAnchor != 0u) {
            u8* prevPtr = callGuest<u8*>(kReturnSelfAddr, addOffset(self, 0xe4u));
            botw::GuestLocal<Vec3fRaw> prevVec;
            *prevVec = readVec3(prevPtr);
            if (callGuest<u32>(kCamTestLineAddr, self, anchorPos.ptr(), prevVec.ptr()) != 0u) {
                *anchorPos = *prevVec;
                writeU8(addOffset(self, 0x140u), 0u);
                committed = true;
            }
        }

        if (!committed && static_cast<f32>(anchorPos->y) < static_cast<f32>(liftedPos->y)) {
            const f32 lowerY = static_cast<f32>(*groundHeight) - clearance;
            const f32 curY = static_cast<f32>(anchorPos->y);
            anchorPos->y = (lowerY - curY) >= 0.0f ? curY : lowerY;
        }
    }

    writeVec3(addOffset(self, 0xe4u), *anchorPos);
    writeU8(addOffset(self, 0xf0u), 1u);

    callGuest<void>(kCamApply02e5fe08Addr, self, addOffset(self, 0x04u));
    callGuest<void>(kCamApply02e5ff98Addr, self, addOffset(self, 0x04u), addOffset(self, 0x3cu));

    for (u32 i = 0u; i < 14u; ++i) {
        const u32 val = readU32(addOffset(self, 0x04u + i * 4u));
        writeU32(addOffset(self, 0x74u + i * 4u), val);
    }

    botw::GuestLocal<Vec3fRaw> finalCamPos;
    *finalCamPos = readZeroVec3();
    callGuest<void>(kCamGetPosAddr, addOffset(self, 0x04u), finalCamPos.ptr());
    u8* anchorPtr = callGuest<u8*>(kReturnSelfAddr, addOffset(self, 0xe4u));
    const f32 distSq = callGuest<f32>(kVec3DistSqAddr, finalCamPos.ptr(), anchorPtr);
    writeU8(addOffset(self, 0x13fu), !(distSq > zeroF) ? 1u : 0u);

    callGuest<void>(kActorHandleDtorAddr, actorHandle.ptr(), 2u);
#endif
}

u32 stepSphereCastCamera02e616a0(u8* self, u8* camParam, const u8* prevPos, const u8* startPos,
                                 const u8* endPos, u8* outPos, s32 steps, s32 useOffset,
                                 u32 stepMask) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)camParam;
    (void)prevPos;
    (void)startPos;
    (void)endPos;
    (void)outPos;
    (void)steps;
    (void)useOffset;
    (void)stepMask;
    return 0u;
#else
    using namespace detail_ui02e6589c;

    writeVec3(outPos, readVec3(startPos));

    u8* worldObj = readPtr(addOffset(self, 0x04u));
    if (worldObj == nullptr || steps <= 0) {
        return 0u;
    }

    botw::GuestLocal<Vec3fRaw> camPos;
    *camPos = readZeroVec3();
    callGuest<void>(kCamGetPosAddr, camParam, camPos.ptr());
    if (static_cast<f32>(camPos->x) == readF32(prevPos) &&
        static_cast<f32>(camPos->y) == readF32(addOffset(const_cast<u8*>(prevPos), 0x04u)) &&
        static_cast<f32>(camPos->z) == readF32(addOffset(const_cast<u8*>(prevPos), 0x08u))) {
        return 0u;
    }

    const f32 invSteps = readGuestF32(kFloatOneAddr) / static_cast<f32>(static_cast<f64>(steps));
    botw::GuestLocal<Vec3fRaw> stepVec;
    stepVec->x = (readF32(endPos) - readF32(startPos)) * invSteps;
    stepVec->y = (readF32(addOffset(const_cast<u8*>(endPos), 0x04u)) -
                  readF32(addOffset(const_cast<u8*>(startPos), 0x04u))) *
                 invSteps;
    stepVec->z = (readF32(addOffset(const_cast<u8*>(endPos), 0x08u)) -
                  readF32(addOffset(const_cast<u8*>(startPos), 0x08u))) *
                 invSteps;

    const f32 stepLen = callGuest<f32>(kVec3LengthAddr, stepVec.ptr());

    botw::GuestLocal<Vec3fRaw> curPos;
    *curPos = readVec3(startPos);
    callGuest<void>(kMoveTowardsVec3Addr, curPos.ptr(), const_cast<u8*>(endPos), stepLen);

    f32 backX = -static_cast<f32>(stepVec->x);
    f32 backY = -static_cast<f32>(stepVec->y);
    f32 backZ = -static_cast<f32>(stepVec->z);
    const f32 backLenSq = std::fmaf(backZ, backZ, std::fmaf(backX, backX, backY * backY));
    const f32 backScale = stepLen * readGuestF32(kFloatStepBackScaleAddr);
    if (backLenSq > readGuestF32(kFloatZeroAddr)) {
        const f32 invLen = invSqrtNewtonScaled(backLenSq, backScale);
        backX *= invLen;
        backY *= invLen;
        backZ *= invLen;
    }

    botw::GuestLocal<Vec3fRaw> queryStart;
    if (useOffset != 0) {
        queryStart->x = static_cast<f32>(curPos->x) + backX;
        queryStart->y = static_cast<f32>(curPos->y) + backY;
        queryStart->z = static_cast<f32>(curPos->z) + backZ;
    } else {
        *queryStart = *curPos;
    }

    botw::GuestLocal<Vec3fRaw> hitPos;
    *hitPos = readZeroVec3();

    u32 result = 0u;
    const u32 lastIdx = static_cast<u32>(steps - 1);
    for (u32 idx = 0u; idx < static_cast<u32>(steps); ++idx) {
        callGuest<void>(kCastClearAddr, self);
        if (idx == lastIdx) {
            *curPos = readVec3(endPos);
        }
        callGuest<void>(kCastSetSegmentAddr, self, curPos.ptr(), queryStart.ptr());
        const u32 vtable = readU32(addOffset(self, 0x3cu));
        callGuest<void>(readGuestU32(vtable + 0x1cu), self, 1u);

        if (((1u << idx) & stepMask) != 0u) {
            callGuest<void>(kCastDebugDrawAddr, self, guestAddrToPtr(kDebugColor1Addr),
                            guestAddrToPtr(kDebugColor2Addr), guestAddrToPtr(kDebugColor3Addr), 1u);
        }

        botw::GuestLocal<HitIterRaw> iterBegin;
        callGuest<void>(kHitIterBeginAddr, iterBegin.ptr(), addOffset(worldObj, 0x34u),
                        readU32(addOffset(worldObj, 0x08u)));
        iterBegin->vtable = kHitIterVtableAddr;

        botw::GuestLocal<HitIterRaw> iterEnd;
        callGuest<void>(kHitIterEndAddr, iterEnd.ptr(), addOffset(worldObj, 0x34u),
                        readU32(addOffset(worldObj, 0x08u)), 1u);
        iterEnd->vtable = kHitIterVtableAddr;

        if (static_cast<u32>(iterBegin->cur) == static_cast<u32>(iterEnd->cur)) {
            return result;
        }

        callGuest<void>(kCastGetHitPosAddr, iterBegin.ptr(), hitPos.ptr(), self);
        if (callGuest<u32>(kIsInvalidVec3Addr, hitPos.ptr()) != 0u) {
            return 0u;
        }

        writeVec3(outPos, *hitPos);
        if (static_cast<f32>(hitPos->x) != static_cast<f32>(curPos->x) ||
            static_cast<f32>(hitPos->y) != static_cast<f32>(curPos->y) ||
            static_cast<f32>(hitPos->z) != static_cast<f32>(curPos->z)) {
            return 2u;
        }

        result = 2u;
        callGuest<void>(kMoveTowardsVec3Addr, curPos.ptr(), const_cast<u8*>(endPos), stepLen);
        queryStart->x = static_cast<f32>(curPos->x) + backX;
        queryStart->y = static_cast<f32>(curPos->y) + backY;
        queryStart->z = static_cast<f32>(curPos->z) + backZ;
    }

    return 1u;
#endif
}

void sweepCameraCollision02e62598(u8* self, u8* outResult, const u8* originPos, u8* castObj,
                                  s32 debugFlag, s32 extraFlag, f32 radiusAdd) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)outResult;
    (void)originPos;
    (void)castObj;
    (void)debugFlag;
    (void)extraFlag;
    (void)radiusAdd;
#else
    using namespace detail_ui02e6589c;

    botw::GuestLocal<Vec3fRaw> camPos;
    *camPos = readZeroVec3();
    callGuest<void>(kCamGetPosAddr, self, camPos.ptr());
    const f32 baseRadius =
        callGuest<f32>(kCamGetRadiusAddr, self, readGuestF32(kFloatSpringRateAddr));

    const f32 zeroF = readGuestF32(kFloatZeroAddr);
    botw::GuestLocal<Vec3fRaw> sweepDir;
    f32 dx = static_cast<f32>(camPos->x) - readF32(originPos);
    f32 dy = static_cast<f32>(camPos->y) - readF32(addOffset(const_cast<u8*>(originPos), 0x04u));
    f32 dz = static_cast<f32>(camPos->z) - readF32(addOffset(const_cast<u8*>(originPos), 0x08u));
    const f32 dirLenSq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (dirLenSq > zeroF) {
        const f32 invLen = invSqrtNewton(dirLenSq);
        dx *= invLen;
        dy *= invLen;
        dz *= invLen;
    }
    sweepDir->x = dx;
    sweepDir->y = dy;
    sweepDir->z = dz;

    f32 dist = callGuest<f32>(kVec3DistAddr, const_cast<u8*>(originPos), camPos.ptr());
    f32 minDist = callGuest<f32>(kCamGetMinDistAddr, self);
    if (!(dist > minDist)) {
        return;
    }
    dist -= minDist;
    const f32 maxStepDist = callGuest<f32>(kReadGlobal10467d58Addr);
    if (dist > maxStepDist) {
        dist = maxStepDist;
    }
    if (dist == zeroF) {
        return;
    }

    s32 steps = 1;
    const s32 cfgSteps = callGuest<s32>(kReadGlobal10467d5cAddr);
    if (cfgSteps > 1) {
        steps = cfgSteps;
    }
    const f32 stepLimit = callGuest<f32>(kReadGlobal10467d58Addr);
    const f32 stepSize = stepLimit / static_cast<f32>(static_cast<f64>(steps));
    const f32 startRadius = baseRadius + (radiusAdd >= 0.0f ? radiusAdd : zeroF);
    const f32 radiusDelta = callGuest<f32>(kReadGlobal10467d54Addr) - baseRadius;

    botw::GuestLocal<Vec3fRaw> bestPos;
    *bestPos = *camPos;

    callGuest<void>(kCastSetFlagAddr, castObj);
    u8* worldObj = readPtr(addOffset(castObj, 0x04u));
    if (worldObj == nullptr) {
        return;
    }

    const f32 oneF = readGuestF32(kFloatOneAddr);

    for (s32 stepIdx = 0; stepIdx < steps; ++stepIdx) {
        botw::GuestLocal<botw::be<f32>> nextDist;
        *nextDist = minDist;
        callGuest<void>(kApproachFloatAddr, nextDist.ptr(), dist, stepSize);
        const f32 nextD = static_cast<f32>(*nextDist);
        if (minDist == nextD) {
            break;
        }

        const f32 t = minDist / callGuest<f32>(kReadGlobal10467d58Addr);
        const f32 curRadius = std::fmaf(radiusDelta, t, startRadius);
        callGuest<void>(kSphereCastSetRadiusAddr, castObj, curRadius);

        botw::GuestLocal<Vec3fRaw> segStart;
        *segStart = readVec3(originPos);
        callGuest<void>(kMoveTowardsVec3Addr, segStart.ptr(), camPos.ptr(), minDist);

        botw::GuestLocal<Vec3fRaw> segEnd;
        *segEnd = readVec3(originPos);
        callGuest<void>(kMoveTowardsVec3Addr, segEnd.ptr(), camPos.ptr(), nextD);

        callGuest<void>(kCastSetSegmentAddr, castObj, segStart.ptr(), segEnd.ptr());
        callGuest<void>(kCastClearAddr, castObj);
        const u32 vtable = readU32(addOffset(castObj, 0x3cu));
        callGuest<void>(readGuestU32(vtable + 0x1cu), castObj, 1u);

        if (debugFlag != 0) {
            callGuest<void>(kCastDebugDrawAddr, castObj, guestAddrToPtr(kDebugColor1Addr),
                            guestAddrToPtr(kDebugColor2Addr), guestAddrToPtr(kDebugColor3Addr), 1u);
        }

        botw::GuestLocal<HitIterRaw> iterBegin;
        callGuest<void>(kHitIterBeginAddr, iterBegin.ptr(), addOffset(worldObj, 0x34u),
                        readU32(addOffset(worldObj, 0x08u)));
        iterBegin->vtable = kHitIterVtableAddr;

        botw::GuestLocal<HitIterRaw> iterEnd;
        callGuest<void>(kHitIterEndAddr, iterEnd.ptr(), addOffset(worldObj, 0x34u),
                        readU32(addOffset(worldObj, 0x08u)), 1u);
        iterEnd->vtable = kHitIterVtableAddr;

        if (static_cast<u32>(iterBegin->cur) == static_cast<u32>(iterEnd->cur)) {
            minDist = nextD;
            continue;
        }

        botw::GuestLocal<Vec3fRaw> hitPos;
        *hitPos = readZeroVec3();
        callGuest<void>(kCastGetHitPosAddr, iterBegin.ptr(), hitPos.ptr(), castObj);
        if (callGuest<u32>(kIsInvalidVec3Addr, hitPos.ptr()) != 0u) {
            return;
        }

        if (static_cast<f32>(hitPos->x) == readF32(originPos) &&
            static_cast<f32>(hitPos->y) == readF32(addOffset(const_cast<u8*>(originPos), 0x04u)) &&
            static_cast<f32>(hitPos->z) == readF32(addOffset(const_cast<u8*>(originPos), 0x08u))) {
            *bestPos = readVec3(originPos);
            break;
        }

        botw::GuestLocal<std::array<u8, 0x98>> ray2;
        botw::GuestLocal<botw::be<u32>> layerVal;
        *layerVal = 3u;
        callGuest<void>(kRayInitAddr, ray2.ptr(), 0u, layerVal.ptr());
        *layerVal = 8u;
        callGuest<void>(kSetResolvedMaskBitAddr, ray2.ptr(), layerVal.ptr());
        *layerVal = 9u;
        callGuest<void>(kSetResolvedMaskBitAddr, ray2.ptr(), layerVal.ptr());
        *layerVal = 2u;
        callGuest<void>(kSetResolvedMaskBitAddr, ray2.ptr(), layerVal.ptr());
        writeU32(addOffset(ray2.ptr()->data(), 0x54u), 1u);

        *bestPos = *hitPos;
        f32 bestDistSq = callGuest<f32>(kVec3DistSqAddr, const_cast<u8*>(originPos), bestPos.ptr());

        while (static_cast<u32>(iterBegin->cur) != static_cast<u32>(iterEnd->cur)) {
            botw::GuestLocal<Vec3fRaw> hitNormal;
            *hitNormal = readZeroVec3();
            callGuest<void>(kCastGetHitNormalAddr, iterBegin.ptr(), hitNormal.ptr(), 1u);

            botw::GuestLocal<Vec3fRaw> normalDiff;
            normalDiff->x = static_cast<f32>(hitNormal->x) - static_cast<f32>(hitPos->x);
            normalDiff->y = static_cast<f32>(hitNormal->y) - static_cast<f32>(hitPos->y);
            normalDiff->z = static_cast<f32>(hitNormal->z) - static_cast<f32>(hitPos->z);

            botw::GuestLocal<Vec3fRaw> perpDir;
            *perpDir = readZeroVec3();
            callGuest<void>(kRejectVecFromDirAddr, perpDir.ptr(), normalDiff.ptr(), sweepDir.ptr());

            f32 px = static_cast<f32>(perpDir->x);
            f32 py = static_cast<f32>(perpDir->y);
            f32 pz = static_cast<f32>(perpDir->z);
            const f32 pLenSq = std::fmaf(pz, pz, std::fmaf(px, px, py * py));
            if (pLenSq > zeroF) {
                const f32 invLen = invSqrtNewton(pLenSq);
                px *= invLen;
                py *= invLen;
                pz *= invLen;
                perpDir->x = px;
                perpDir->y = py;
                perpDir->z = pz;
            }

            botw::GuestLocal<Vec3fRaw> testPt;
            testPt->x = static_cast<f32>(hitPos->x) + static_cast<f32>(sweepDir->x) * curRadius;
            testPt->y = static_cast<f32>(hitPos->y) + static_cast<f32>(sweepDir->y) * curRadius;
            testPt->z = static_cast<f32>(hitPos->z) + static_cast<f32>(sweepDir->z) * curRadius;

            const f32 d2 = callGuest<f32>(kVec3DistAddr, const_cast<u8*>(originPos), testPt.ptr());
            f32 t2 = d2 / callGuest<f32>(kReadGlobal10467d58Addr);
            if (t2 < zeroF) {
                t2 = zeroF;
            } else if (t2 > oneF) {
                t2 = oneF;
            }
            const f32 rad2 = std::fmaf(radiusDelta, t2, startRadius);

            botw::GuestLocal<Vec3fRaw> rayEnd;
            rayEnd->x = static_cast<f32>(testPt->x) + px * rad2;
            rayEnd->y = static_cast<f32>(testPt->y) + py * rad2;
            rayEnd->z = static_cast<f32>(testPt->z) + pz * rad2;

            botw::GuestLocal<Vec3fRaw> rayStart;
            rayStart->x = readF32(originPos) + px * startRadius;
            rayStart->y = readF32(addOffset(const_cast<u8*>(originPos), 0x04u)) + py * startRadius;
            rayStart->z = readF32(addOffset(const_cast<u8*>(originPos), 0x08u)) + pz * startRadius;

            callGuest<void>(kRayResetAddr, ray2.ptr());
            callGuest<void>(kRaySetEndpointsAddr, ray2.ptr(), rayEnd.ptr(), rayStart.ptr());
            if (callGuest<u32>(kRayExecuteAddr, ray2.ptr(), 0u) != 0u) {
                if (extraFlag != 0) {
                    botw::GuestLocal<Vec3fRaw> tmpPt;
                    *tmpPt = readZeroVec3();
                    callGuest<void>(kRayGetHitPointAddr, ray2.ptr(), tmpPt.ptr());
                }
                botw::GuestLocal<Vec3fRaw> hitPt2;
                *hitPt2 = readZeroVec3();
                callGuest<void>(kRayGetHitPointAddr, ray2.ptr(), hitPt2.ptr());
                if (callGuest<u32>(kIsInvalidVec3Addr, hitPt2.ptr()) == 0u) {
                    botw::GuestLocal<Vec3fRaw> relPt;
                    relPt->x = static_cast<f32>(hitPt2->x) - static_cast<f32>(rayStart->x);
                    relPt->y = static_cast<f32>(hitPt2->y) - static_cast<f32>(rayStart->y);
                    relPt->z = static_cast<f32>(hitPt2->z) - static_cast<f32>(rayStart->z);

                    botw::GuestLocal<Vec3fRaw> candPos;
                    *candPos = readZeroVec3();
                    callGuest<void>(kProjectVecOntoDirAddr, candPos.ptr(), relPt.ptr(),
                                    sweepDir.ptr());
                    candPos->x = static_cast<f32>(candPos->x) + readF32(originPos);
                    candPos->y = static_cast<f32>(candPos->y) +
                                 readF32(addOffset(const_cast<u8*>(originPos), 0x04u));
                    candPos->z = static_cast<f32>(candPos->z) +
                                 readF32(addOffset(const_cast<u8*>(originPos), 0x08u));

                    const f32 candDistSq =
                        callGuest<f32>(kVec3DistSqAddr, const_cast<u8*>(originPos), candPos.ptr());
                    if (candDistSq < bestDistSq) {
                        bestDistSq = candDistSq;
                        *bestPos = *candPos;
                    }
                }
            }

            u32 curIt = static_cast<u32>(iterBegin->cur);
            const u32 endIt = static_cast<u32>(iterBegin->end);
            do {
                curIt += 4u;
                iterBegin->cur = curIt;
                if (curIt == endIt) {
                    break;
                }
            } while ((readU8(addOffset(readPtr(guestAddrToPtr(curIt)), 0x44u)) & 1u) != 0u);
        }

        callGuest<void>(kRayDtorAddr, ray2.ptr(), 2u);
        break;
    }

    if (static_cast<f32>(camPos->x) != static_cast<f32>(bestPos->x) ||
        static_cast<f32>(camPos->y) != static_cast<f32>(bestPos->y) ||
        static_cast<f32>(camPos->z) != static_cast<f32>(bestPos->z)) {
        callGuest<void>(kCamCommitSweepAddr, self, const_cast<u8*>(originPos), bestPos.ptr(),
                        outResult);
    }
#endif
}

void adjustCameraPullIn02e63d94(u8* self, u8* outCam, f32 maxDist, f32 targetDist) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)outCam;
    (void)maxDist;
    (void)targetDist;
#else
    using namespace detail_ui02e6589c;

    const f32 speedBase = callGuest<f32>(kReadGlobal10467d64Addr);
    const f32 zeroF = readGuestF32(kFloatZeroAddr);
    const f32 vel = readF32(addOffset(self, 0x124u));
    const f32 extraSpeed = zeroF > vel ? -vel : zeroF;
    const f32 totalSpeed = extraSpeed + speedBase;

    botw::GuestLocal<DistPairRaw> distPair;
    distPair->curDist = readF32(addOffset(self, 0x11cu));
    distPair->target = targetDist;

    const f32 springParam = callGuest<f32>(kReadGlobal10467d60Addr);
    const f32 dt = callGuest<f32>(kGetDeltaTimeAddr, readPtr(self));
    callGuest<void>(kApproachDistSpringAddr, &distPair->curDist, &distPair->target, dt, springParam,
                    totalSpeed);

    const f32 dCur = static_cast<f32>(distPair->curDist);
    if (!(maxDist > dCur)) {
        u8* basePtr = callGuest<u8*>(kReturnSelfAddr, addOffset(self, 0xe4u));
        botw::GuestLocal<Vec3fRaw> pos;
        *pos = offsetAlongDir(basePtr, addOffset(self, 0x10cu), maxDist);
        callGuest<void>(kCamApplyPosAddr, self, outCam, pos.ptr());
        return;
    }

    botw::GuestLocal<std::array<u8, 0x48>> castObj;
    botw::GuestLocal<botw::be<u32>> layer0;
    *layer0 = 0u;
    botw::GuestLocal<botw::be<u32>> layer9;
    *layer9 = 9u;
    callGuest<void>(kSphereCastCtorAddr, castObj.ptr(), layer0.ptr(), layer9.ptr(), 0u, 0x80u, 0u,
                    guestAddrToPtr(kZeroVec3Addr), guestAddrToPtr(kEmptyStringPtrAddr), 0u,
                    readF32(addOffset(self, 0x12cu)));

    u8* filterObj = readPtr(addOffset(castObj.ptr()->data(), 0x04u));
    if (filterObj == nullptr) {
        callGuest<void>(kSphereCastDtorAddr, castObj.ptr(), 2u);
        return;
    }

    applyCollisionLayerMasks(filterObj);
    writeU32(addOffset(castObj.ptr()->data(), 0x38u), 0u);

    u8* base1 = callGuest<u8*>(kReturnSelfAddr, addOffset(self, 0xe4u));
    botw::GuestLocal<Vec3fRaw> posStart;
    *posStart = offsetAlongDir(base1, addOffset(self, 0x10cu), dCur);
    botw::GuestLocal<Vec3fRaw> posStartCopy;
    *posStartCopy = *posStart;
    botw::GuestLocal<Vec3fRaw> outPos;
    *outPos = *posStart;

    const f32 dTarget = static_cast<f32>(distPair->target);
    u8* base2 = callGuest<u8*>(kReturnSelfAddr, addOffset(self, 0xe4u));
    botw::GuestLocal<Vec3fRaw> posTarget;
    *posTarget = offsetAlongDir(base2, addOffset(self, 0x10cu), dTarget);

    if (callGuest<u32>(kCamSphereCastStepAddr, castObj.ptr(), posStartCopy.ptr(), posStart.ptr(),
                       posTarget.ptr(), 10u, outPos.ptr()) == 1u) {
        u8* base3 = callGuest<u8*>(kReturnSelfAddr, addOffset(self, 0xe4u));
        botw::GuestLocal<Vec3fRaw> retryStart;
        *retryStart = offsetAlongDir(base3, addOffset(self, 0x10cu), dTarget);
        u8* base4 = callGuest<u8*>(kReturnSelfAddr, addOffset(self, 0xe4u));
        botw::GuestLocal<Vec3fRaw> retryEnd;
        *retryEnd = readVec3(base4);
        callGuest<void>(kCamSphereCastStepAddr, castObj.ptr(), posStartCopy.ptr(), retryStart.ptr(),
                        retryEnd.ptr(), 10u, outPos.ptr());
    }

    callGuest<void>(kCamApplyPosAddr, self, outCam, outPos.ptr());
    callGuest<void>(kSphereCastDtorAddr, castObj.ptr(), 2u);
#endif
}

void adjustCameraPullOut02e6454c(u8* self, u8* outCam, f32 param1, f32 param2, f32 param3) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)outCam;
    (void)param1;
    (void)param2;
    (void)param3;
#else
    using namespace detail_ui02e6589c;

    u8* basePtr = callGuest<u8*>(kReturnSelfAddr, addOffset(self, 0xe4u));
    if (callGuest<u32>(kCamFlagCheck02e64478Addr, addOffset(self, 0x13au), 1u) != 0u ||
        callGuest<u32>(kCamFlagCheck02e64490Addr, self) != 0u) {
        botw::GuestLocal<Vec3fRaw> pos;
        *pos = offsetAlongDir(basePtr, addOffset(self, 0x10cu), param2);
        callGuest<void>(kCamApplyPosAddr, self, outCam, pos.ptr());
        return;
    }

    const f32 zeroF = readGuestF32(kFloatZeroAddr);
    const f32 clampedP2 = (param3 - param2) >= 0.0f ? param2 : param3;
    const f32 deltaP1 = param1 - readF32(addOffset(self, 0x118u));

    botw::GuestLocal<botw::be<f32>> curDist;
    *curDist = readF32(addOffset(self, 0x11cu));
    botw::GuestLocal<botw::be<f32>> target;
    *target = clampedP2;

    if (deltaP1 > zeroF) {
        callGuest<void>(kApproachFloatAddr, curDist.ptr(), clampedP2, deltaP1);
    }

    if (callGuest<u32>(kCamCheck02e5c090Addr) != 0u ||
        callGuest<u32>(kCamFlagCheck02e644ecAddr, self) != 0u ||
        callGuest<u32>(kCheckWorldFlag031f6a5cAddr) != 0u) {
        const f32 speedBase = callGuest<f32>(kReadGlobal10467d50Addr);
        const f32 vel = readF32(addOffset(self, 0x124u));
        const f32 clampedVel = vel >= 0.0f ? vel : zeroF;
        const f32 totalSpeed = clampedVel + speedBase;
        const f32 springParam = callGuest<f32>(kReadGlobal10467d4cAddr);
        const f32 dt = callGuest<f32>(kGetDeltaTimeAddr, readPtr(self));
        callGuest<void>(kApproachDistSpringAddr, curDist.ptr(), target.ptr(), dt, springParam,
                        totalSpeed);
        const f32 dCur = static_cast<f32>(*curDist);
        *curDist = (param3 - dCur) >= 0.0f ? dCur : param3;
    }

    const f32 dCur = static_cast<f32>(*curDist);
    if ((readU8(addOffset(self, 0x138u)) & 1u) == 0u) {
        botw::GuestLocal<Vec3fRaw> pos;
        *pos = offsetAlongDir(basePtr, addOffset(self, 0x10cu), dCur);
        callGuest<void>(kCamApplyPosAddr, self, outCam, pos.ptr());
        return;
    }

    botw::GuestLocal<std::array<u8, 0x48>> castObj;
    botw::GuestLocal<botw::be<u32>> layer0;
    *layer0 = 0u;
    botw::GuestLocal<botw::be<u32>> layer9;
    *layer9 = 9u;
    callGuest<void>(kSphereCastCtorAddr, castObj.ptr(), layer0.ptr(), layer9.ptr(),
                    readU32(addOffset(self, 0x134u)), 0x80u, 0u, guestAddrToPtr(kZeroVec3Addr),
                    guestAddrToPtr(kEmptyStringPtrAddr), 0u, readF32(addOffset(self, 0x12cu)));

    u8* filterObj = readPtr(addOffset(castObj.ptr()->data(), 0x04u));
    if (filterObj == nullptr) {
        callGuest<void>(kSphereCastDtorAddr, castObj.ptr(), 2u);
        return;
    }

    applyCollisionLayerMasks(filterObj);
    writeU32(addOffset(castObj.ptr()->data(), 0x38u), 0u);

    const f32 savedDist = readF32(addOffset(self, 0x11cu));
    botw::GuestLocal<Vec3fRaw> posStart;
    *posStart = offsetAlongDir(basePtr, addOffset(self, 0x10cu), dCur);
    botw::GuestLocal<Vec3fRaw> outPos;
    *outPos = *posStart;
    botw::GuestLocal<Vec3fRaw> posEnd;
    *posEnd = offsetAlongDir(basePtr, addOffset(self, 0x10cu), savedDist);

    if (callGuest<u32>(kCamSphereCastStepAddr, castObj.ptr(), posStart.ptr(), posStart.ptr(),
                       posEnd.ptr(), 10u, outPos.ptr()) == 1u) {
        botw::GuestLocal<Vec3fRaw> retryStart;
        *retryStart =
            offsetAlongDir(basePtr, addOffset(self, 0x10cu), readF32(addOffset(self, 0x11cu)));
        botw::GuestLocal<Vec3fRaw> retryEnd;
        *retryEnd = readVec3(basePtr);
        *outPos = *retryStart;
        callGuest<void>(kCamSphereCastStepAddr, castObj.ptr(), retryStart.ptr(), retryStart.ptr(),
                        retryEnd.ptr(), 10u, outPos.ptr());
    }

    callGuest<void>(kCamApplyPosAddr, self, outCam, outPos.ptr());
    callGuest<void>(kSphereCastDtorAddr, castObj.ptr(), 2u);
#endif
}

} // namespace uking

BOTW_EXPORT(0x02e600b4, &uking::updateCameraCollision02e600b4);
BOTW_EXPORT(0x02e616a0, &uking::stepSphereCastCamera02e616a0);
BOTW_EXPORT(0x02e62598, &uking::sweepCameraCollision02e62598);
BOTW_EXPORT(0x02e63d94, &uking::adjustCameraPullIn02e63d94);
BOTW_EXPORT(0x02e6454c, &uking::adjustCameraPullOut02e6454c);
