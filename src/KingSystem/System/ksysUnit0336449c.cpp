#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_0336449c {

constexpr u32 kVtableSafeString = 0x10263910u;
constexpr u32 kAddrNullChar = 0x10263a00u;

constexpr u32 kAddrHalfF32 = 0x102b4f3cu;
constexpr u32 kAddrZeroF32 = 0x102b4f40u;
constexpr u32 kAddrOneF32 = 0x102b4f48u;
constexpr u32 kAddrTagPair = 0x102b4f50u;
constexpr u32 kAddrRttiRopeName = 0x102b4fb0u;
constexpr u32 kAddrSurfOffsetZ = 0x102b4fe0u;
constexpr u32 kAddrEpsF32 = 0x102b5018u;
constexpr u32 kAddrRadToDegF32 = 0x102b5030u;
constexpr u32 kAddrSecPerHourF32 = 0x102b503cu;
constexpr u32 kAddrMetersPerKmF32 = 0x102b5040u;
constexpr u32 kAddrDegToRadF32 = 0x102b5044u;
constexpr u32 kAddrSpeedDivF32 = 0x102b5048u;
constexpr u32 kAddrDeg90F32 = 0x102b5050u;
constexpr u32 kAddrStrSurfingNg = 0x102b5054u;
constexpr u32 kAddrGravityStepF32 = 0x102b50ecu;
constexpr u32 kAddrNegMaxF32 = 0x102b50f0u;
constexpr u32 kAddrStrBonePrimary = 0x102b5148u;
constexpr u32 kAddrStrBoneWeaponR = 0x102b5150u;

constexpr u32 kAddrMaxKmhGrounded = 0x1046dc70u;
constexpr u32 kAddrMaxKmhAir = 0x1046dc74u;
constexpr u32 kAddrMinGravityScale = 0x1046dc78u;
constexpr u32 kAddrSlopeMin = 0x1046dc7cu;
constexpr u32 kAddrSlopeMax = 0x1046dc80u;
constexpr u32 kAddrAccelWeightHi = 0x1046dc84u;
constexpr u32 kAddrAccelWeightLo = 0x1046dc88u;
constexpr u32 kAddrFrictionLo = 0x1046dc8cu;
constexpr u32 kAddrFrictionHi = 0x1046dc90u;
constexpr u32 kAddrDownforceHi = 0x1046dc94u;
constexpr u32 kAddrDownforceLo = 0x1046dc98u;
constexpr u32 kAddrTurnAngleDeg = 0x1046dc9cu;
constexpr u32 kAddrBrakeScale = 0x1046dca0u;
constexpr u32 kAddrAngVelDamp = 0x1046dca4u;
constexpr u32 kAddrJumpVelY = 0x1046dca8u;
constexpr u32 kAddrSlerpGrounded = 0x1046dcacu;
constexpr u32 kAddrSlerpAir = 0x1046dcb0u;
constexpr u32 kAddrDownforceBoost = 0x1046dcb4u;
constexpr u32 kAddrMaxTiltDeg = 0x1046dcb8u;
constexpr u32 kAddrTurnLimitDeg = 0x1046dcc0u;
constexpr u32 kAddrDragCoeff = 0x1046dcc4u;
constexpr u32 kAddrAirResetTime = 0x1046dcc8u;
constexpr u32 kAddrCorrScale = 0x1046dcdcu;
constexpr u32 kAddrSlopeLimit = 0x1046dd10u;
constexpr u32 kAddrSlipCoeff = 0x1046dd20u;
constexpr u32 kAddrRopeMaxKmh = 0x1046dd24u;
constexpr u32 kAddrRopeDamp = 0x1046dd28u;
constexpr u32 kAddrRopeOffsetY = 0x1046dd2cu;
constexpr u32 kAddrRopeParam1 = 0x1046dd30u;
constexpr u32 kAddrRopeParam2 = 0x1046dd34u;
constexpr u32 kAddrRopeParam3 = 0x1046dd38u;
constexpr u32 kAddrRopeStiffness = 0x1046dd3cu;
constexpr u32 kAddrRopeVecParam = 0x1046dd40u;
constexpr u32 kAddrRopeRampTime = 0x1046dd44u;

constexpr u32 kAddrWorldPhysicsPtr = 0x1047c3d8u;
constexpr u32 kAddrRttiRopeSlot = 0x10486b0cu;
constexpr u32 kAddrRttiRopeInit = 0x10486b10u;

constexpr u32 kAddrIdentityMtx34 = 0x10549864u;
constexpr u32 kAddrDefaultVec2 = 0x10549db0u;
constexpr u32 kAddrZeroVec3 = 0x10549dd0u;
constexpr u32 kAddrAxisXVec3 = 0x10549ddcu;
constexpr u32 kAddrAxisYVec3 = 0x10549de8u;
constexpr u32 kAddrAxisZVec3 = 0x10549df4u;
constexpr u32 kAddrRopeOffA = 0x1054f534u;
constexpr u32 kAddrRopeOffB = 0x1054f540u;
constexpr u32 kAddrRopeAttachZ = 0x1054f548u;
constexpr u32 kAddrRopeInertia = 0x1054f54cu;

constexpr u32 kFnMakeQuatAxisAngle = 0x0201766cu;
constexpr u32 kFnSlerpMtx34 = 0x02054accu;
constexpr u32 kFnMakeRotFromTo = 0x02435580u;
constexpr u32 kFnPrepareSurfCtx = 0x0335e468u;
constexpr u32 kFnUpdateSurfContact = 0x0335fa34u;
constexpr u32 kFnUpdateSurfTimers = 0x0335fbd0u;
constexpr u32 kFnUpdateSurfAir = 0x033607e0u;
constexpr u32 kFnPostUpdateSurf = 0x033609b0u;
constexpr u32 kFnUpdateSurfEffects = 0x0336113cu;
constexpr u32 kFnUpdateSurfAudio = 0x033615a0u;
constexpr u32 kFnUpdateSurfAnim = 0x03361ac4u;
constexpr u32 kFnUpdateRopePre = 0x033631c4u;
constexpr u32 kFnCalcBoneOffset = 0x0336354cu;
constexpr u32 kFnUpdateRopePost = 0x03363620u;
constexpr u32 kFnRopeGetLength = 0x0337b7b4u;
constexpr u32 kFnRopeSetParam3 = 0x0337bd00u;
constexpr u32 kFnRopeSetParam1 = 0x0337c400u;
constexpr u32 kFnRopeAttachEnd = 0x0337c698u;
constexpr u32 kFnRopeUpdateAnchor = 0x0337ca30u;
constexpr u32 kFnRopeActivate = 0x0337cfacu;
constexpr u32 kFnRopeSetStiffness = 0x0337d04cu;
constexpr u32 kFnRopeSetVecParam = 0x0337d10cu;
constexpr u32 kFnRopeSetParam2 = 0x0337d1bcu;
constexpr u32 kFnRopeBindOwner = 0x0337db5cu;
constexpr u32 kFnCtrlIsActive = 0x03449cb8u;
constexpr u32 kFnCtrlGetLinearVel = 0x0344a890u;
constexpr u32 kFnCtrlSetMode = 0x0344a898u;
constexpr u32 kFnCtrlSetLinearVel = 0x0344ae90u;
constexpr u32 kFnCtrlSetAngularVel = 0x0344afc8u;
constexpr u32 kFnCtrlReset = 0x0344bac4u;
constexpr u32 kFnCtrlSetState = 0x0344baccu;
constexpr u32 kFnCtrlGetPosition = 0x0344c0b8u;
constexpr u32 kFnCtrlGetTransform = 0x0344e6a0u;
constexpr u32 kFnBodyWake = 0x03485e4cu;
constexpr u32 kFnBodySetTransform = 0x03486cd4u;
constexpr u32 kFnBodyGetMatrix = 0x03488a30u;
constexpr u32 kFnBodyGetLinearVel = 0x03488aecu;
constexpr u32 kFnBodyGetAngularVel = 0x03488b8cu;
constexpr u32 kFnBodyGetPos = 0x0348957cu;
constexpr u32 kFnBodySetLinearVel = 0x03489708u;
constexpr u32 kFnBodySetAngularVel = 0x03489868u;
constexpr u32 kFnBodyCalcAngVelToMtx = 0x0348bea8u;
constexpr u32 kFnBodySetMaxLinVel = 0x0348c418u;
constexpr u32 kFnBodySetLinDamping = 0x0348c4a0u;
constexpr u32 kFnBodySetAngDamping = 0x0348ccc8u;
constexpr u32 kFnBodySetInertia = 0x0348cd68u;
constexpr u32 kFnBodySetScale1 = 0x0348ce64u;
constexpr u32 kFnBodySetScale2 = 0x0348cf04u;
constexpr u32 kFnBodySetGravityFactor = 0x0348cfa4u;
constexpr u32 kFnRaySetFilter = 0x034c9c70u;
constexpr u32 kFnRaySetSegment = 0x034c9df4u;
constexpr u32 kFnRayInit = 0x034cc1f8u;
constexpr u32 kFnRayDtor = 0x034cc278u;
constexpr u32 kFnRayCast = 0x034cc2ccu;
constexpr u32 kFnGetFrameDelta = 0x0359c4d8u;
constexpr u32 kFnActorCheckMatFlag = 0x0370e3bcu;
constexpr u32 kFnActorGetMatName = 0x0370e458u;
constexpr u32 kFnActorCheckAction = 0x0370f324u;
constexpr u32 kFnSetMotionSpeed = 0x03713060u;
constexpr u32 kFnBaseProcWakeUp = 0x0378a540u;
constexpr u32 kFnLinkResolveActor = 0x0378af4cu;
constexpr u32 kFnAdvanceTimer = 0x0379241cu;
constexpr u32 kFnActorSetMtx = 0x03798ae8u;
constexpr u32 kFnActorGetBoneMtx = 0x037b13f4u;
constexpr u32 kFnVec3Cross = 0x03c6fc8cu;
constexpr u32 kFnVec3Length = 0x03c6fcf0u;
constexpr u32 kFnMtx34TransformPos = 0x03c6fdb4u;
constexpr u32 kFnMtx34RotateVec = 0x03c6fe08u;
constexpr u32 kFnMtx34Invert = 0x03c6fe5cu;
constexpr u32 kFnMtx34Mul = 0x03c6fe90u;
constexpr u32 kFnMtx34InvertRigid = 0x03c6ff74u;
constexpr u32 kFnMtx34TranslateLocal = 0x03c700b0u;
constexpr u32 kFnAtan2F32 = 0x04210e90u;

inline u8* guestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* guestConstOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(const u8* base, u32 offset) { return *guestConstOffset(base, offset); }

inline u16 readGuestU16(const u8* base, u32 offset) {
    const u8* p = guestConstOffset(base, offset);
    return static_cast<u16>((static_cast<u16>(p[0]) << 8) | static_cast<u16>(p[1]));
}

inline u32 readGuestU32(const u8* base, u32 offset) {
    const u8* p = guestConstOffset(base, offset);
    return (static_cast<u32>(p[0]) << 24) | (static_cast<u32>(p[1]) << 16) |
           (static_cast<u32>(p[2]) << 8) | static_cast<u32>(p[3]);
}

inline f32 readGuestF32(const u8* base, u32 offset) {
    return std::bit_cast<f32>(readGuestU32(base, offset));
}

inline u8* readGuestPtr(const u8* base, u32 offset) {
    return botw::guest_to_host<u8>(readGuestU32(base, offset));
}

inline void writeGuestU8(u8* base, u32 offset, u8 val) { *guestOffset(base, offset) = val; }

inline void writeGuestU16(u8* base, u32 offset, u16 val) {
    u8* p = guestOffset(base, offset);
    p[0] = static_cast<u8>(val >> 8);
    p[1] = static_cast<u8>(val);
}

inline void writeGuestU32(u8* base, u32 offset, u32 val) {
    u8* p = guestOffset(base, offset);
    p[0] = static_cast<u8>(val >> 24);
    p[1] = static_cast<u8>(val >> 16);
    p[2] = static_cast<u8>(val >> 8);
    p[3] = static_cast<u8>(val);
}

inline void writeGuestF32(u8* base, u32 offset, f32 val) {
    writeGuestU32(base, offset, std::bit_cast<u32>(val));
}

inline u8 readGlobalU8(u32 addr) { return *botw::guest_to_host<const u8>(addr); }

inline u32 readGlobalU32(u32 addr) { return readGuestU32(botw::guest_to_host<const u8>(addr), 0u); }

inline f32 readGlobalF32(u32 addr) { return readGuestF32(botw::guest_to_host<const u8>(addr), 0u); }

inline u8* readGlobalPtr(u32 addr) { return readGuestPtr(botw::guest_to_host<const u8>(addr), 0u); }

inline void writeGlobalU32(u32 addr, u32 val) {
    writeGuestU32(botw::guest_to_host<u8>(addr), 0u, val);
}

inline f32 fsel(f32 cmp, f32 pos, f32 neg) { return cmp >= 0.0f ? pos : neg; }

inline f32 f32MulStrict(f32 a, f32 b) {
    volatile f32 prod = static_cast<f32>(a * b);
    return prod;
}

inline f32 fmaF32(f32 a, f32 b, f32 c) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(b), static_cast<f64>(c)));
}

inline f32 fmsubF32(f32 a, f32 b, f32 c) {
    return static_cast<f32>(
        std::fma(static_cast<f64>(a), static_cast<f64>(b), -static_cast<f64>(c)));
}

inline f32 fnmsubF32(f32 a, f32 b, f32 c) {
    return static_cast<f32>(
        -std::fma(static_cast<f64>(a), static_cast<f64>(b), -static_cast<f64>(c)));
}

inline f32 invSqrt(f32 x) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * 0.5);
    const f32 factor = fnmsubF32(estSq, x, 3.0f);
    return static_cast<f32>(factor * halfEst);
}

inline void copyU32Words(u8* dst, u32 dstOff, const u8* src, u32 srcOff, u32 count) {
    for (u32 i = 0u; i < count; ++i) {
        writeGuestU32(dst, dstOff + i * 4u, readGuestU32(src, srcOff + i * 4u));
    }
}

inline void callSafeStringCheck(u8* safeStr) {
    u8* vtable = readGuestPtr(safeStr, 0x04u);
    u32 fnAddr = readGuestU32(vtable, 0x1cu);
    botw::abi::call<void>(fnAddr, safeStr);
}

inline bool safeStringEquals(u8* lhsStr, u32 rhsAddr) {
    botw::GuestLocal<std::array<u8, 8>> rhsBuf;
    u8* rhsStr = rhsBuf.ptr()->data();
    writeGuestU32(rhsStr, 0x00u, rhsAddr);
    writeGuestU32(rhsStr, 0x04u, kVtableSafeString);

    callSafeStringCheck(lhsStr);
    callSafeStringCheck(lhsStr);
    const u32 lhsPtr = readGuestU32(lhsStr, 0x00u);
    callSafeStringCheck(rhsStr);
    const u32 rhsPtr = readGuestU32(rhsStr, 0x00u);
    if (lhsPtr == rhsPtr) {
        return true;
    }

    u32 pLhs = readGuestU32(lhsStr, 0x00u);
    u32 pRhs = readGuestU32(rhsStr, 0x00u);
    const u8 terminator = readGlobalU8(kAddrNullChar);
    for (u32 rem = 0x80001u; rem != 0u; --rem) {
        const u8 cLhs = *botw::guest_to_host<const u8>(pLhs);
        const u8 cRhs = *botw::guest_to_host<const u8>(pRhs);
        if (cLhs != cRhs) {
            return false;
        }
        if (cLhs == terminator) {
            return true;
        }
        pLhs += 1u;
        pRhs += 1u;
    }
    return false;
}

inline u8* resolveRopeActor(u8* linkPtr) {
    u8* ropeActor = botw::abi::call<u8*>(kFnLinkResolveActor, linkPtr);
    if (readGlobalU32(kAddrRttiRopeInit) == 0u) {
        writeGlobalU32(kAddrRttiRopeInit, 1u);
        writeGlobalU32(kAddrRttiRopeSlot, kAddrRttiRopeName);
    }
    if (ropeActor == nullptr) {
        return nullptr;
    }
    u32 checkFn = readGuestU32(readGuestPtr(ropeActor, 0xe8u), 0x0cu);
    if (botw::abi::call<u32>(checkFn, ropeActor, botw::guest_to_host<u8>(kAddrRttiRopeSlot)) ==
        0u) {
        return nullptr;
    }
    return ropeActor;
}

inline void normalizeVec3InPlace(u8* vec, f32 zero) {
    const f32 vx = readGuestF32(vec, 0x00u);
    const f32 vy = readGuestF32(vec, 0x04u);
    const f32 vz = readGuestF32(vec, 0x08u);
    const f32 lenSq = fmaF32(vz, vz, fmaF32(vx, vx, static_cast<f32>(vy * vy)));
    if (lenSq > zero) {
        const f32 inv = invSqrt(lenSq);
        writeGuestF32(vec, 0x00u, static_cast<f32>(vx * inv));
        writeGuestF32(vec, 0x04u, static_cast<f32>(vy * inv));
        writeGuestF32(vec, 0x08u, static_cast<f32>(vz * inv));
    }
}

inline void blendBodyAngularVel(u8* body, u8* targetUp, f32 slerpFactor, u8* outAngVel) {
    botw::GuestLocal<std::array<u8, 48>> mtxBuf;
    botw::GuestLocal<std::array<u8, 48>> rotBuf;
    botw::GuestLocal<std::array<u8, 48>> dstBuf;
    botw::GuestLocal<std::array<u8, 48>> blendedBuf;
    botw::GuestLocal<std::array<u8, 12>> curUpBuf;

    u8* mtx = mtxBuf.ptr()->data();
    u8* curUp = curUpBuf.ptr()->data();
    botw::abi::call<void>(kFnBodyGetMatrix, body, mtx);
    writeGuestF32(curUp, 0x00u, readGuestF32(mtx, 0x04u));
    writeGuestF32(curUp, 0x04u, readGuestF32(mtx, 0x14u));
    writeGuestF32(curUp, 0x08u, readGuestF32(mtx, 0x24u));

    botw::abi::call<void>(kFnMakeRotFromTo, rotBuf.ptr()->data(), curUp, targetUp);
    botw::abi::call<void>(kFnMtx34Mul, rotBuf.ptr()->data(), mtx, dstBuf.ptr()->data());
    botw::abi::call<void>(kFnSlerpMtx34, blendedBuf.ptr()->data(), mtx, dstBuf.ptr()->data(),
                          slerpFactor);
    botw::abi::call<void>(kFnBodyCalcAngVelToMtx, body, outAngVel, blendedBuf.ptr()->data());
}

} // namespace detail_0336449c
#endif

void updateSurfingGroundMotion(u8* self, u8* ctx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0336449c;

    const f32 zero = readGlobalF32(kAddrZeroF32);
    const f32 one = readGlobalF32(kAddrOneF32);

    const f32 brakeParam = readGuestF32(ctx, 0x10u);
    if (brakeParam < zero) {
        const f32 rawT = static_cast<f32>(brakeParam + one);
        const f32 clampedT = (rawT < zero) ? zero : ((rawT > one) ? one : rawT);
        const f32 brakeScale = readGlobalF32(kAddrBrakeScale);
        const f32 factor = fmaF32(static_cast<f32>(one - brakeScale), clampedT, brakeScale);
        writeGuestF32(ctx, 0x3cu, static_cast<f32>(readGuestF32(ctx, 0x3cu) * factor));
        writeGuestF32(ctx, 0x40u, static_cast<f32>(readGuestF32(ctx, 0x40u) * factor));
        writeGuestF32(ctx, 0x44u, static_cast<f32>(readGuestF32(ctx, 0x44u) * factor));
    }

    const f32 slope = readGuestF32(ctx, 0x1cu);
    const f32 slopeMax = readGlobalF32(kAddrSlopeMax);
    const f32 slopeMin = readGlobalF32(kAddrSlopeMin);
    if (!(slope < slopeMax)) {
        writeGuestF32(ctx, 0x4cu, readGlobalF32(kAddrFrictionHi));
    } else {
        f32 friction = readGlobalF32(kAddrFrictionLo);
        if (slope > slopeMin) {
            const f32 hi = readGlobalF32(kAddrFrictionHi);
            const f32 num = static_cast<f32>(static_cast<f32>(hi - friction) *
                                             static_cast<f32>(slope - slopeMin));
            const f32 den = static_cast<f32>(slopeMax - slopeMin);
            friction = static_cast<f32>(friction + static_cast<f32>(num / den));
        }
        writeGuestF32(ctx, 0x4cu, friction);
    }

    const f32 dirX = readGuestF32(ctx, 0x68u);
    const f32 dirY = readGuestF32(ctx, 0x6cu);
    const f32 dirZ = readGuestF32(ctx, 0x70u);
    const f32 velX = readGuestF32(ctx, 0x3cu);
    const f32 velY = readGuestF32(ctx, 0x40u);
    const f32 velZ = readGuestF32(ctx, 0x44u);

    const f32 dotXY = static_cast<f32>(f32MulStrict(dirX, velX) + f32MulStrict(dirY, velY));
    const f32 projDot = fmaF32(dirZ, velZ, dotXY);
    f32 projX = f32MulStrict(dirX, projDot);
    f32 projY = f32MulStrict(dirY, projDot);
    f32 projZ = f32MulStrict(dirZ, projDot);
    const f32 perpX = static_cast<f32>(velX - projX);
    const f32 perpY = static_cast<f32>(velY - projY);
    const f32 perpZ = static_cast<f32>(velZ - projZ);

    const f32 projLenSq =
        fmaF32(projZ, projZ, fmaF32(projX, projX, static_cast<f32>(projY * projY)));
    f32 projLen = projLenSq;
    if (projLenSq > zero) {
        const f32 inv = invSqrt(projLenSq);
        projX = static_cast<f32>(projX * inv);
        projY = static_cast<f32>(projY * inv);
        projZ = static_cast<f32>(projZ * inv);
        projLen = static_cast<f32>(projLenSq * inv);
    }

    if (readGuestU8(ctx, 0xfcu) != 0u) {
        const f32 slip = fnmsubF32(readGuestF32(ctx, 0x4cu), readGlobalF32(kAddrSlipCoeff), one);
        projLen = static_cast<f32>(projLen * slip);
    }

    botw::GuestLocal<std::array<u8, 16>> quatBuf;
    u8* quat = quatBuf.ptr()->data();
    const f32 turnRad =
        static_cast<f32>(readGlobalF32(kAddrTurnAngleDeg) * readGlobalF32(kAddrDegToRadF32));
    botw::abi::call<void>(kFnMakeQuatAxisAngle, quat, guestOffset(ctx, 0x50u), turnRad);

    const f32 qx = readGuestF32(quat, 0x00u);
    const f32 qy = readGuestF32(quat, 0x04u);
    const f32 qz = readGuestF32(quat, 0x08u);
    const f32 qw = readGuestF32(quat, 0x0cu);

    const f32 qxVz = static_cast<f32>(qx * projZ);
    const f32 qxVx = static_cast<f32>(qx * projX);
    const f32 t0 = fmsubF32(qz, projX, qxVz);
    const f32 negQxVx = -qxVx;
    const f32 qzVy = static_cast<f32>(qz * projY);
    const f32 qyVx = static_cast<f32>(qy * projX);
    const f32 t1 = fnmsubF32(qy, projY, negQxVx);
    const f32 t2 = fmsubF32(qx, projY, qyVx);
    const f32 rY0 = fmaF32(qw, projY, t0);
    const f32 t3 = fmsubF32(qy, projZ, qzVy);
    const f32 rY0Qz = static_cast<f32>(rY0 * qz);
    const f32 rX0 = fmaF32(qw, projX, t3);
    const f32 rY0Qw = static_cast<f32>(rY0 * qw);
    const f32 rZ0 = fmaF32(qw, projZ, t2);
    const f32 rX0Qz = fmaF32(rX0, qz, rY0Qw);
    const f32 rW0 = fnmsubF32(qz, projZ, t1);
    const f32 t4 = fnmsubF32(rZ0, qx, rX0Qz);
    const f32 t5 = fmsubF32(rX0, qw, rY0Qz);
    const f32 rotY = fnmsubF32(rW0, qy, t4);
    const f32 rX0Qy = static_cast<f32>(rX0 * qy);
    const f32 t6 = fmaF32(rZ0, qy, t5);
    const f32 t7 = fmsubF32(rY0, qx, rX0Qy);
    const f32 rotX = fnmsubF32(rW0, qx, t6);
    const f32 t8 = fmaF32(rZ0, qw, t7);
    const f32 rotZ = fnmsubF32(rW0, qz, t8);

    const f32 oneMinusFriction = static_cast<f32>(one - readGuestF32(ctx, 0x4cu));
    const f32 inputLen = botw::abi::call<f32>(kFnVec3Length, guestOffset(ctx, 0x30u));
    const f32 curSlope = readGuestF32(ctx, 0x1cu);
    const f32 slopeMin2 = readGlobalF32(kAddrSlopeMin);
    const f32 slopeMax2 = readGlobalF32(kAddrSlopeMax);
    const f32 slopeRatio = static_cast<f32>(static_cast<f32>(curSlope - slopeMin2) /
                                            static_cast<f32>(slopeMax2 - slopeMin2));
    const f32 clampedSlope = (slopeRatio < zero) ? zero : ((slopeRatio > one) ? one : slopeRatio);
    const f32 accelScaled = static_cast<f32>(inputLen * oneMinusFriction);
    const f32 wHi = readGlobalF32(kAddrAccelWeightHi);
    const f32 wLo = readGlobalF32(kAddrAccelWeightLo);
    const f32 accelWeight = fnmsubF32(clampedSlope, static_cast<f32>(wHi - wLo), wHi);
    const f32 newProjLen = fmaF32(accelScaled, accelWeight, projLen);

    writeGuestF32(ctx, 0x3cu, static_cast<f32>(f32MulStrict(rotX, newProjLen) + perpX));
    writeGuestF32(ctx, 0x40u, static_cast<f32>(f32MulStrict(rotY, newProjLen) + perpY));
    writeGuestF32(ctx, 0x44u, static_cast<f32>(f32MulStrict(rotZ, newProjLen) + perpZ));

    const f32 brakePos = fsel(readGuestF32(ctx, 0x10u), readGuestF32(ctx, 0x10u), zero);
    const f32 drag =
        static_cast<f32>(readGlobalF32(kAddrDragCoeff) * static_cast<f32>(one - brakePos));
    const f32 vx1 = readGuestF32(ctx, 0x3cu);
    const f32 vy1 = readGuestF32(ctx, 0x40u);
    const f32 vz1 = readGuestF32(ctx, 0x44u);
    writeGuestF32(ctx, 0x3cu, static_cast<f32>(vx1 - f32MulStrict(vx1, drag)));
    writeGuestF32(ctx, 0x40u, static_cast<f32>(vy1 - f32MulStrict(vy1, drag)));
    writeGuestF32(ctx, 0x44u, static_cast<f32>(vz1 - f32MulStrict(vz1, drag)));

    if (readGuestF32(ctx, 0x48u) < zero) {
        writeGuestF32(ctx, 0x40u, zero);
        writeGuestF32(ctx, 0x3cu, zero);
        writeGuestF32(ctx, 0x44u, zero);
    }

    const f32 sl2 = readGuestF32(ctx, 0x1cu);
    const f32 slopeT2 = static_cast<f32>(
        static_cast<f32>(sl2 - readGlobalF32(kAddrSlopeMin)) /
        static_cast<f32>(readGlobalF32(kAddrSlopeMax) - readGlobalF32(kAddrSlopeMin)));
    const f32 t2Clamped = (slopeT2 < zero) ? zero : ((slopeT2 > one) ? one : slopeT2);
    const f32 dfHi = readGlobalF32(kAddrDownforceHi);
    const f32 dfLo = readGlobalF32(kAddrDownforceLo);
    f32 dfFactor = fnmsubF32(t2Clamped, static_cast<f32>(dfHi - dfLo), dfHi);
    const f32 slLimit = readGlobalF32(kAddrSlopeLimit);
    if (sl2 < slLimit) {
        const f32 r = static_cast<f32>(sl2 / slLimit);
        dfFactor = static_cast<f32>(dfFactor * static_cast<f32>(r * r));
    }

    f32 downForce = -static_cast<f32>(readGuestF32(ctx, 0x0cu) * dfFactor);
    u8* ownerActor = readGuestPtr(ctx, 0x00u);
    u32 getStateFn = readGuestU32(readGuestPtr(ownerActor, 0x00u), 0x14u);
    u8* stateObj = botw::abi::call<u8*>(getStateFn, ownerActor);
    if ((readGuestU32(stateObj, 0x10cu) & 0x00004000u) != 0u) {
        downForce = static_cast<f32>(downForce * readGlobalF32(kAddrDownforceBoost));
    }

    botw::GuestLocal<std::array<u8, 12>> angVel1Buf;
    botw::abi::call<void>(kFnBodyGetAngularVel, readGuestPtr(self, 0x04u),
                          angVel1Buf.ptr()->data());
    const f32 angDamp1 = readGlobalF32(kAddrAngVelDamp);
    writeGuestF32(
        ctx, 0x80u,
        static_cast<f32>(readGuestF32(ctx, 0x80u) +
                         f32MulStrict(readGuestF32(angVel1Buf.ptr()->data(), 0x00u), angDamp1)));
    writeGuestF32(ctx, 0x84u, static_cast<f32>(readGuestF32(ctx, 0x84u) + downForce));
    writeGuestF32(
        ctx, 0x88u,
        static_cast<f32>(readGuestF32(ctx, 0x88u) +
                         f32MulStrict(readGuestF32(angVel1Buf.ptr()->data(), 0x08u), angDamp1)));

    botw::GuestLocal<std::array<u8, 12>> angVel2Buf;
    botw::abi::call<void>(kFnBodyGetAngularVel, readGuestPtr(self, 0x08u),
                          angVel2Buf.ptr()->data());
    const f32 angDamp2 = readGlobalF32(kAddrAngVelDamp);
    writeGuestF32(
        ctx, 0x8cu,
        static_cast<f32>(readGuestF32(ctx, 0x8cu) +
                         f32MulStrict(readGuestF32(angVel2Buf.ptr()->data(), 0x00u), angDamp2)));
    writeGuestF32(ctx, 0x90u, static_cast<f32>(readGuestF32(ctx, 0x90u) + downForce));
    writeGuestF32(
        ctx, 0x94u,
        static_cast<f32>(readGuestF32(ctx, 0x94u) +
                         f32MulStrict(readGuestF32(angVel2Buf.ptr()->data(), 0x08u), angDamp2)));

    u8* ownerActor2 = readGuestPtr(ctx, 0x00u);
    u32 checkJumpFn = readGuestU32(readGuestPtr(ownerActor2, 0x00u), 0x134u);
    if (botw::abi::call<u32>(checkJumpFn, ownerActor2) != 0u) {
        const f32 jumpVel = readGlobalF32(kAddrJumpVelY);
        writeGuestF32(self, 0x4cu, jumpVel);
        writeGuestU8(ctx, 0x20u, 1u);
        writeGuestF32(ctx, 0x78u, jumpVel);
    }

    const f32 speedMag = botw::abi::call<f32>(kFnVec3Length, guestOffset(ctx, 0x3cu));
    botw::abi::call<void>(kFnSetMotionSpeed, readGuestPtr(ctx, 0x04u), 10u, 0u,
                          static_cast<f32>(speedMag / readGlobalF32(kAddrSpeedDivF32)));

    const f32 fricScale = readGuestF32(ctx, 0x4cu);
    botw::GuestLocal<std::array<u8, 12>> outVelBuf;
    u8* outVel = outVelBuf.ptr()->data();
    const f32 sumX = static_cast<f32>(readGuestF32(ctx, 0x3cu) +
                                      f32MulStrict(readGuestF32(ctx, 0x30u), fricScale));
    const f32 sumY = static_cast<f32>(readGuestF32(ctx, 0x40u) +
                                      f32MulStrict(readGuestF32(ctx, 0x34u), fricScale));
    const f32 sumZ = static_cast<f32>(readGuestF32(ctx, 0x44u) +
                                      f32MulStrict(readGuestF32(ctx, 0x38u), fricScale));
    writeGuestF32(outVel, 0x00u, static_cast<f32>(sumX + readGuestF32(ctx, 0x74u)));
    writeGuestF32(outVel, 0x04u, static_cast<f32>(sumY + readGuestF32(ctx, 0x78u)));
    writeGuestF32(outVel, 0x08u, static_cast<f32>(sumZ + readGuestF32(ctx, 0x7cu)));
    botw::abi::call<void>(kFnBodySetLinearVel, readGuestPtr(self, 0x04u), outVel,
                          readGlobalF32(kAddrEpsF32));

    if ((readGuestU32(self, 0x5cu) & 0x00000020u) != 0u && !(readGuestF32(self, 0x4cu) > zero)) {
        botw::GuestLocal<std::array<u8, 12>> curVelBuf;
        botw::GuestLocal<std::array<u8, 12>> diffVelBuf;
        u8* curVel = curVelBuf.ptr()->data();
        u8* diffVel = diffVelBuf.ptr()->data();
        botw::abi::call<void>(kFnBodyGetLinearVel, readGuestPtr(self, 0x04u), curVel);
        writeGuestF32(diffVel, 0x00u,
                      static_cast<f32>(readGuestF32(self, 0xd4u) - readGuestF32(curVel, 0x00u)));
        writeGuestF32(diffVel, 0x04u,
                      static_cast<f32>(readGuestF32(self, 0xd8u) - readGuestF32(curVel, 0x04u)));
        writeGuestF32(diffVel, 0x08u,
                      static_cast<f32>(readGuestF32(self, 0xdcu) - readGuestF32(curVel, 0x08u)));
        const f32 diffLen = botw::abi::call<f32>(kFnVec3Length, diffVel);

        const f32 nx = readGuestF32(self, 0xc8u);
        const f32 ny = readGuestF32(self, 0xccu);
        const f32 nz = readGuestF32(self, 0xd0u);
        const f32 dx2 = readGuestF32(ctx, 0x68u);
        const f32 dy2 = readGuestF32(ctx, 0x6cu);
        const f32 dz2 = readGuestF32(ctx, 0x70u);
        const f32 ndot =
            fmaF32(nz, dz2, static_cast<f32>(f32MulStrict(nx, dx2) + f32MulStrict(ny, dy2)));
        f32 remX = static_cast<f32>(dx2 - f32MulStrict(nx, ndot));
        f32 remY = static_cast<f32>(dy2 - f32MulStrict(ny, ndot));
        f32 remZ = static_cast<f32>(dz2 - f32MulStrict(nz, ndot));
        const f32 remLenSq = fmaF32(remZ, remZ, fmaF32(remX, remX, static_cast<f32>(remY * remY)));
        if (remLenSq > zero) {
            const f32 inv = invSqrt(remLenSq);
            remX = static_cast<f32>(remX * inv);
            remY = static_cast<f32>(remY * inv);
            remZ = static_cast<f32>(remZ * inv);
        }
        const f32 corr = readGlobalF32(kAddrCorrScale);
        const f32 addX = f32MulStrict(f32MulStrict(remX, diffLen), corr);
        const f32 addY = f32MulStrict(f32MulStrict(remY, diffLen), corr);
        const f32 addZ = f32MulStrict(f32MulStrict(remZ, diffLen), corr);
        writeGuestF32(curVel, 0x00u, static_cast<f32>(readGuestF32(curVel, 0x00u) + addX));
        writeGuestF32(curVel, 0x04u, static_cast<f32>(readGuestF32(curVel, 0x04u) + addY));
        writeGuestF32(curVel, 0x08u, static_cast<f32>(readGuestF32(curVel, 0x08u) + addZ));
        botw::abi::call<void>(kFnBodySetLinearVel, readGuestPtr(self, 0x04u), curVel,
                              readGlobalF32(kAddrEpsF32));
    }

    botw::abi::call<void>(kFnBodyGetMatrix, readGuestPtr(self, 0x04u), guestOffset(ctx, 0xccu));
    writeGuestF32(self, 0x6cu, zero);

    if (readGuestU8(ctx, 0x08u) == 0u) {
        writeGuestF32(self, 0xa4u, zero);
        writeGuestF32(self, 0xa0u, zero);
        writeGuestF32(self, 0xa8u, readGlobalF32(kAddrSurfOffsetZ));
        botw::abi::call<void>(kFnMtx34Invert, guestOffset(self, 0x18u), guestOffset(self, 0x70u));

        botw::GuestLocal<std::array<u8, 12>> dirXZBuf;
        botw::GuestLocal<std::array<u8, 12>> fwdXZBuf;
        botw::GuestLocal<std::array<u8, 12>> crossBuf;
        u8* dirXZ = dirXZBuf.ptr()->data();
        u8* fwdXZ = fwdXZBuf.ptr()->data();

        f32 ax = readGuestF32(ctx, 0x68u);
        f32 az = readGuestF32(ctx, 0x70u);
        writeGuestF32(dirXZ, 0x00u, ax);
        writeGuestF32(dirXZ, 0x04u, zero);
        writeGuestF32(dirXZ, 0x08u, az);
        const f32 lenSqA = fmaF32(ax, ax, static_cast<f32>(az * az));
        if (lenSqA > zero) {
            const f32 inv = invSqrt(lenSqA);
            ax = static_cast<f32>(ax * inv);
            az = static_cast<f32>(az * inv);
            writeGuestF32(dirXZ, 0x00u, ax);
            writeGuestF32(dirXZ, 0x04u, static_cast<f32>(zero * inv));
            writeGuestF32(dirXZ, 0x08u, az);
        }

        f32 bx = readGuestF32(self, 0x20u);
        f32 bz = readGuestF32(self, 0x40u);
        writeGuestF32(fwdXZ, 0x00u, bx);
        writeGuestF32(fwdXZ, 0x04u, zero);
        writeGuestF32(fwdXZ, 0x08u, bz);
        const f32 lenSqB = fmaF32(bx, bx, static_cast<f32>(bz * bz));
        if (lenSqB > zero) {
            const f32 inv = invSqrt(lenSqB);
            bx = static_cast<f32>(bx * inv);
            bz = static_cast<f32>(bz * inv);
            writeGuestF32(fwdXZ, 0x00u, bx);
            writeGuestF32(fwdXZ, 0x04u, static_cast<f32>(zero * inv));
            writeGuestF32(fwdXZ, 0x08u, bz);
        }

        const f32 ay = readGuestF32(dirXZ, 0x04u);
        const f32 by = readGuestF32(fwdXZ, 0x04u);
        const f32 dotAB =
            fmaF32(bz, az, static_cast<f32>(f32MulStrict(bx, ax) + f32MulStrict(by, ay)));
        botw::abi::call<void>(kFnVec3Cross, fwdXZ, dirXZ, crossBuf.ptr()->data());
        const f32 crossLen = botw::abi::call<f32>(kFnVec3Length, crossBuf.ptr()->data());
        const f32 angRad = botw::abi::call<f32>(kFnAtan2F32, crossLen, dotAB);
        if (static_cast<f32>(angRad * readGlobalF32(kAddrRadToDegF32)) >
            readGlobalF32(kAddrTurnLimitDeg)) {
            writeGuestU32(self, 0x5cu, readGuestU32(self, 0x5cu) | 0x00000008u);
        }
    }
#else
    (void)self;
    (void)ctx;
#endif
}
BOTW_EXPORT(0x0335fce0, &updateSurfingGroundMotion);

void calcSurfingAngularVelocity(u8* self, u8* ctx, u8* outAngVel1, u8* outAngVel2, u8* actor) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0336449c;

    const f32 zero = readGlobalF32(kAddrZeroF32);
    writeGuestF32(outAngVel1, 0x00u, zero);
    writeGuestF32(outAngVel1, 0x08u, zero);
    writeGuestF32(outAngVel1, 0x04u, zero);

    const u8* upVec = botw::guest_to_host<const u8>(kAddrAxisYVec3);
    botw::GuestLocal<std::array<u8, 12>> curUpVecBuf;
    botw::GuestLocal<std::array<u8, 12>> crossBuf;
    u8* curUpVec = curUpVecBuf.ptr()->data();

    const f32 mx = readGuestF32(ctx, 0xd0u);
    const f32 my = readGuestF32(ctx, 0xe0u);
    const f32 mz = readGuestF32(ctx, 0xf0u);
    writeGuestF32(curUpVec, 0x00u, mx);
    writeGuestF32(curUpVec, 0x04u, my);
    writeGuestF32(curUpVec, 0x08u, mz);

    const f32 upX = readGuestF32(upVec, 0x00u);
    const f32 upY = readGuestF32(upVec, 0x04u);
    const f32 upZ = readGuestF32(upVec, 0x08u);
    const f32 dotUp =
        fmaF32(mz, upZ, static_cast<f32>(f32MulStrict(mx, upX) + f32MulStrict(my, upY)));
    botw::abi::call<void>(kFnVec3Cross, curUpVec, upVec, crossBuf.ptr()->data());
    const f32 crossLen = botw::abi::call<f32>(kFnVec3Length, crossBuf.ptr()->data());
    const f32 tiltRad = botw::abi::call<f32>(kFnAtan2F32, crossLen, dotUp);

    u32 flags = readGuestU32(self, 0x5cu);
    const f32 maxTiltRad =
        static_cast<f32>(readGlobalF32(kAddrMaxTiltDeg) * readGlobalF32(kAddrDegToRadF32));
    if (tiltRad < maxTiltRad) {
        flags &= ~0x00000010u;
        writeGuestU32(self, 0x5cu, flags);
    } else {
        bool isSurfNg = false;
        if ((flags & 0x00000010u) != 0u) {
            u8* matNameStr = botw::abi::call<u8*>(kFnActorGetMatName, actor, 0u, 0u);
            if (safeStringEquals(matNameStr, kAddrStrSurfingNg)) {
                if (botw::abi::call<u32>(kFnActorCheckMatFlag, actor, 0u, 0u) != 0u) {
                    isSurfNg = true;
                }
            }
            flags = readGuestU32(self, 0x5cu);
        }
        flags |= isSurfNg ? 0x00000008u : 0x00000010u;
        writeGuestU32(self, 0x5cu, flags);
    }

    botw::GuestLocal<std::array<u8, 12>> targetUpBuf;
    u8* targetUp = targetUpBuf.ptr()->data();
    const u8* srcUp = ((flags & 0x00000040u) != 0u) ? upVec : guestConstOffset(self, 0xbcu);
    copyU32Words(targetUp, 0u, srcUp, 0u, 3u);

    f32 slerpFactor = readGlobalF32(kAddrSlerpGrounded);
    if ((flags & 0x00000002u) != 0u) {
        botw::GuestLocal<std::array<u8, 12>> dirXZBuf;
        botw::GuestLocal<std::array<u8, 12>> upXZBuf;
        botw::GuestLocal<std::array<u8, 12>> cross2Buf;
        u8* dirXZ = dirXZBuf.ptr()->data();
        u8* upXZ = upXZBuf.ptr()->data();

        f32 dx = readGuestF32(ctx, 0x68u);
        f32 dz = readGuestF32(ctx, 0x70u);
        writeGuestF32(dirXZ, 0x00u, dx);
        writeGuestF32(dirXZ, 0x04u, zero);
        writeGuestF32(dirXZ, 0x08u, dz);
        copyU32Words(upXZ, 0u, targetUp, 0u, 3u);

        const f32 lenSqD = fmaF32(dx, dx, static_cast<f32>(dz * dz));
        if (lenSqD > zero) {
            const f32 inv = invSqrt(lenSqD);
            writeGuestF32(dirXZ, 0x00u, static_cast<f32>(dx * inv));
            writeGuestF32(dirXZ, 0x04u, static_cast<f32>(zero * inv));
            writeGuestF32(dirXZ, 0x08u, static_cast<f32>(dz * inv));
        }

        f32 ux = readGuestF32(upXZ, 0x00u);
        f32 uz = readGuestF32(upXZ, 0x08u);
        writeGuestF32(upXZ, 0x04u, zero);
        f32 upLen = fmaF32(ux, ux, static_cast<f32>(uz * uz));
        if (upLen > zero) {
            const f32 inv = invSqrt(upLen);
            writeGuestF32(upXZ, 0x00u, static_cast<f32>(ux * inv));
            writeGuestF32(upXZ, 0x04u, static_cast<f32>(zero * inv));
            writeGuestF32(upXZ, 0x08u, static_cast<f32>(uz * inv));
            upLen = static_cast<f32>(upLen * inv);
        }

        if (upLen > readGlobalF32(kAddrEpsF32)) {
            const f32 u0 = readGuestF32(upXZ, 0x00u);
            const f32 u1 = readGuestF32(upXZ, 0x04u);
            const f32 u2 = readGuestF32(upXZ, 0x08u);
            const f32 d0 = readGuestF32(dirXZ, 0x00u);
            const f32 d1 = readGuestF32(dirXZ, 0x04u);
            const f32 d2 = readGuestF32(dirXZ, 0x08u);
            const f32 dot2 =
                fmaF32(u2, d2, static_cast<f32>(f32MulStrict(u0, d0) + f32MulStrict(u1, d1)));
            botw::abi::call<void>(kFnVec3Cross, upXZ, dirXZ, cross2Buf.ptr()->data());
            const f32 cLen2 = botw::abi::call<f32>(kFnVec3Length, cross2Buf.ptr()->data());
            const f32 deg = static_cast<f32>(botw::abi::call<f32>(kFnAtan2F32, cLen2, dot2) *
                                             readGlobalF32(kAddrRadToDegF32));
            const f32 deg90 = readGlobalF32(kAddrDeg90F32);
            const f32 one = readGlobalF32(kAddrOneF32);
            const f32 rawT = (deg > deg90) ? static_cast<f32>(static_cast<f32>(deg - deg90) / deg90)
                                           : static_cast<f32>(one - static_cast<f32>(deg / deg90));
            const f32 t = (rawT < zero) ? zero : ((rawT > one) ? one : rawT);

            const f32 tx = readGuestF32(targetUp, 0x00u);
            const f32 ty = readGuestF32(targetUp, 0x04u);
            const f32 tz = readGuestF32(targetUp, 0x08u);
            const f32 ux0 = readGuestF32(upVec, 0x00u);
            const f32 uy0 = readGuestF32(upVec, 0x04u);
            const f32 uz0 = readGuestF32(upVec, 0x08u);
            writeGuestF32(targetUp, 0x00u, fmaF32(static_cast<f32>(tx - ux0), t, ux0));
            writeGuestF32(targetUp, 0x04u, fmaF32(static_cast<f32>(ty - uy0), t, uy0));
            writeGuestF32(targetUp, 0x08u, fmaF32(static_cast<f32>(tz - uz0), t, uz0));
        }
    } else {
        if (readGuestF32(self, 0xacu) > readGlobalF32(kAddrAirResetTime)) {
            writeGuestF32(self, 0xbcu, readGuestF32(upVec, 0x00u));
            writeGuestF32(self, 0xc0u, readGuestF32(upVec, 0x04u));
            writeGuestF32(self, 0xc4u, upZ);
            writeGuestF32(targetUp, 0x00u, readGuestF32(upVec, 0x00u));
            writeGuestF32(targetUp, 0x04u, readGuestF32(upVec, 0x04u));
            writeGuestF32(targetUp, 0x08u, upZ);
        }
        slerpFactor = readGlobalF32(kAddrSlerpAir);
    }

    blendBodyAngularVel(readGuestPtr(self, 0x04u), targetUp, slerpFactor, outAngVel1);
    blendBodyAngularVel(readGuestPtr(self, 0x08u), targetUp, slerpFactor, outAngVel2);
#else
    (void)self;
    (void)ctx;
    (void)outAngVel1;
    (void)outAngVel2;
    (void)actor;
#endif
}
BOTW_EXPORT(0x03360b98, &calcSurfingAngularVelocity);

void updateSurfingStep(u8* self, u8* surfInput, u8* actor) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0336449c;

    const u32 initFlags = readGuestU32(self, 0x5cu);
    if ((initFlags & 0x00000001u) == 0u || (initFlags & 0x00000200u) != 0u) {
        return;
    }

    const f32 zero = readGlobalF32(kAddrZeroF32);
    const f32 one = readGlobalF32(kAddrOneF32);
    const u8* defVec2 = botw::guest_to_host<const u8>(kAddrDefaultVec2);
    const u8* zeroVec = botw::guest_to_host<const u8>(kAddrZeroVec3);
    const u8* axisX = botw::guest_to_host<const u8>(kAddrAxisXVec3);
    const u8* axisY = botw::guest_to_host<const u8>(kAddrAxisYVec3);
    const u8* axisZ = botw::guest_to_host<const u8>(kAddrAxisZVec3);
    const u8* identMtx = botw::guest_to_host<const u8>(kAddrIdentityMtx34);

    botw::GuestLocal<std::array<u8, 0x100>> ctxBuf;
    u8* ctx = ctxBuf.ptr()->data();
    writeGuestU32(ctx, 0x00u, 0u);
    writeGuestU32(ctx, 0x04u, botw::host_to_guest(actor));
    writeGuestU8(ctx, 0x08u, 0u);
    copyU32Words(ctx, 0x0cu, defVec2, 0u, 2u);
    copyU32Words(ctx, 0x14u, defVec2, 0u, 2u);
    writeGuestF32(ctx, 0x1cu, zero);
    writeGuestU8(ctx, 0x20u, 0u);
    copyU32Words(ctx, 0x24u, zeroVec, 0u, 3u);
    copyU32Words(ctx, 0x30u, zeroVec, 0u, 3u);
    copyU32Words(ctx, 0x3cu, zeroVec, 0u, 3u);
    writeGuestF32(ctx, 0x48u, zero);
    writeGuestF32(ctx, 0x4cu, one);
    copyU32Words(ctx, 0x50u, axisX, 0u, 3u);
    copyU32Words(ctx, 0x5cu, axisY, 0u, 3u);
    copyU32Words(ctx, 0x68u, axisZ, 0u, 3u);
    copyU32Words(ctx, 0x74u, zeroVec, 0u, 3u);
    copyU32Words(ctx, 0x80u, zeroVec, 0u, 3u);
    copyU32Words(ctx, 0x8cu, zeroVec, 0u, 3u);
    copyU32Words(ctx, 0x98u, identMtx, 0u, 12u);
    writeGuestF32(ctx, 0xc8u, zero);
    copyU32Words(ctx, 0xccu, identMtx, 0u, 12u);
    writeGuestU8(ctx, 0xfcu, 0u);

    botw::abi::call<void>(kFnPrepareSurfCtx, self, ctx, surfInput);
    botw::abi::call<void>(kFnUpdateSurfContact, self, ctx);
    botw::abi::call<void>(kFnUpdateSurfTimers, self);

    f32 gravityScale =
        static_cast<f32>(readGuestF32(self, 0x54u) - readGlobalF32(kAddrGravityStepF32));
    const f32 minGravity = readGlobalF32(kAddrMinGravityScale);
    if (gravityScale < minGravity) {
        gravityScale = minGravity;
    }
    writeGuestF32(self, 0x54u, gravityScale);
    botw::abi::call<void>(kFnBodySetGravityFactor, readGuestPtr(self, 0x04u), gravityScale);
    botw::abi::call<void>(kFnBodySetGravityFactor, readGuestPtr(self, 0x08u),
                          readGuestF32(self, 0x54u));

    const bool isGrounded = (readGuestU32(self, 0x5cu) & 0x00000002u) != 0u;
    const f32 maxKmh = readGlobalF32(isGrounded ? kAddrMaxKmhGrounded : kAddrMaxKmhAir);
    const f32 maxSpeed =
        static_cast<f32>(static_cast<f32>(maxKmh * readGlobalF32(kAddrMetersPerKmF32)) /
                         readGlobalF32(kAddrSecPerHourF32));
    botw::abi::call<void>(kFnBodySetMaxLinVel, readGuestPtr(self, 0x04u), maxSpeed);
    botw::abi::call<void>(kFnBodySetMaxLinVel, readGuestPtr(self, 0x08u), maxSpeed);

    u8* worldPhys = readGlobalPtr(kAddrWorldPhysicsPtr);
    const f32 gScale = readGuestF32(self, 0x54u);
    const f32 dt = readGuestF32(worldPhys, 0x44u);
    for (u32 axis = 0u; axis < 3u; ++axis) {
        const f32 gComp =
            f32MulStrict(f32MulStrict(readGuestF32(worldPhys, 0x28u + axis * 4u), gScale), dt);
        writeGuestF32(self, 0x48u + axis * 4u,
                      static_cast<f32>(readGuestF32(self, 0x48u + axis * 4u) + gComp));
    }

    if ((readGuestU32(self, 0x5cu) & 0x00000002u) != 0u) {
        updateSurfingGroundMotion(self, ctx);
        botw::abi::call<void>(kFnPostUpdateSurf, self, ctx);
    } else {
        botw::abi::call<void>(kFnUpdateSurfAir, self, ctx);
        botw::abi::call<void>(kFnPostUpdateSurf, self, ctx);
    }

    botw::GuestLocal<std::array<u8, 12>> velBuf;
    u8* vel = velBuf.ptr()->data();
    botw::abi::call<void>(kFnBodyGetLinearVel, readGuestPtr(self, 0x04u), vel);

    const f32 dt2 = readGuestF32(readGlobalPtr(kAddrWorldPhysicsPtr), 0x44u);
    u8* ctrl = readGuestPtr(self, 0x14u);
    for (u32 axis = 0u; axis < 3u; ++axis) {
        const f32 delta = f32MulStrict(readGuestF32(ctrl, 0x40u + axis * 4u), dt2);
        writeGuestF32(vel, axis * 4u, static_cast<f32>(readGuestF32(vel, axis * 4u) + delta));
    }

    botw::abi::call<void>(kFnBodySetGravityFactor, readGuestPtr(self, 0x04u), zero);
    botw::abi::call<void>(kFnBodySetGravityFactor, readGuestPtr(self, 0x08u), zero);

    ctrl = readGuestPtr(self, 0x14u);
    const f32 vx = readGuestF32(vel, 0x00u);
    const f32 vy = readGuestF32(vel, 0x04u);
    const f32 vz = readGuestF32(vel, 0x08u);
    const f32 ax = readGuestF32(ctrl, 0x4cu);
    const f32 ay = readGuestF32(ctrl, 0x50u);
    const f32 az = readGuestF32(ctrl, 0x54u);
    const f32 projDot =
        fmaF32(vz, az, static_cast<f32>(f32MulStrict(vx, ax) + f32MulStrict(vy, ay)));
    const f32 perpX = static_cast<f32>(vx - f32MulStrict(ax, projDot));
    const f32 perpY = static_cast<f32>(vy - f32MulStrict(ay, projDot));
    const f32 perpZ = static_cast<f32>(vz - f32MulStrict(az, projDot));

    const f32 negMax = readGlobalF32(kAddrNegMaxF32);
    const f32 maxProj = readGuestF32(ctrl, 0xd4u);
    const f32 clampedProj = (projDot < negMax) ? negMax : ((projDot > maxProj) ? maxProj : projDot);
    const f32 ax2 = readGuestF32(ctrl, 0x4cu);
    const f32 ay2 = readGuestF32(ctrl, 0x50u);
    const f32 az2 = readGuestF32(ctrl, 0x54u);
    writeGuestF32(vel, 0x00u, static_cast<f32>(perpX + f32MulStrict(ax2, clampedProj)));
    writeGuestF32(vel, 0x04u, static_cast<f32>(perpY + f32MulStrict(ay2, clampedProj)));
    writeGuestF32(vel, 0x08u, static_cast<f32>(perpZ + f32MulStrict(az2, clampedProj)));

    const f32 eps = readGlobalF32(kAddrEpsF32);
    botw::abi::call<void>(kFnBodySetLinearVel, readGuestPtr(self, 0x04u), vel, eps);

    botw::GuestLocal<std::array<u8, 12>> ang1Buf;
    botw::GuestLocal<std::array<u8, 12>> ang2Buf;
    calcSurfingAngularVelocity(self, ctx, ang1Buf.ptr()->data(), ang2Buf.ptr()->data(), actor);

    for (u32 axis = 0u; axis < 3u; ++axis) {
        writeGuestF32(ctx, 0x80u + axis * 4u,
                      static_cast<f32>(readGuestF32(ctx, 0x80u + axis * 4u) +
                                       readGuestF32(ang1Buf.ptr()->data(), axis * 4u)));
        writeGuestF32(ctx, 0x8cu + axis * 4u,
                      static_cast<f32>(readGuestF32(ctx, 0x8cu + axis * 4u) +
                                       readGuestF32(ang2Buf.ptr()->data(), axis * 4u)));
    }

    botw::abi::call<void>(kFnBodySetAngularVel, readGuestPtr(self, 0x04u), guestOffset(ctx, 0x80u),
                          eps);
    botw::abi::call<void>(kFnBodySetAngularVel, readGuestPtr(self, 0x08u), guestOffset(ctx, 0x8cu),
                          eps);
    botw::abi::call<void>(kFnBodySetLinearVel, readGuestPtr(self, 0x08u), vel, eps);

    if (botw::abi::call<u32>(kFnCtrlIsActive, readGuestPtr(self, 0x14u)) != 0u) {
        botw::abi::call<void>(kFnCtrlSetAngularVel, readGuestPtr(self, 0x14u),
                              guestOffset(ctx, 0x8cu));
        botw::abi::call<void>(kFnCtrlSetLinearVel, readGuestPtr(self, 0x14u), vel);

        if ((readGuestU32(self, 0x5cu) & 0x00000100u) != 0u) {
            if (readGuestU32(self, 0x128u) != 0u) {
                botw::GuestLocal<std::array<u8, 12>> p1Buf;
                botw::GuestLocal<std::array<u8, 12>> p2Buf;
                u8* p1 = p1Buf.ptr()->data();
                u8* p2 = p2Buf.ptr()->data();
                botw::abi::call<void>(kFnCtrlGetPosition, readGuestPtr(self, 0x14u), p1);
                botw::abi::call<void>(kFnBodyGetPos, readGuestPtr(self, 0x08u), p2);

                const f32 half = readGlobalF32(kAddrHalfF32);
                for (u32 axis = 0u; axis < 3u; ++axis) {
                    const f32 uComp = readGuestF32(axisY, axis * 4u);
                    writeGuestF32(p1, axis * 4u,
                                  static_cast<f32>(readGuestF32(p1, axis * 4u) + uComp));
                    writeGuestF32(
                        p2, axis * 4u,
                        static_cast<f32>(readGuestF32(p2, axis * 4u) + f32MulStrict(uComp, half)));
                }

                botw::GuestLocal<std::array<u8, 4>> rayMaskBuf;
                writeGuestU32(rayMaskBuf.ptr()->data(), 0u, 15u);
                botw::GuestLocal<std::array<u8, 0x98>> rayBuf;
                u8* ray = rayBuf.ptr()->data();
                botw::abi::call<void>(kFnRayInit, ray, 0u, rayMaskBuf.ptr()->data());
                botw::abi::call<void>(kFnRaySetFilter, ray, guestOffset(self, 0xf0u));
                botw::abi::call<void>(kFnRaySetSegment, ray, p1, p2);
                if (botw::abi::call<u32>(kFnRayCast, ray, 0u) != 0u) {
                    writeGuestU32(self, 0x5cu, readGuestU32(self, 0x5cu) | 0x00000200u);
                }
                if ((readGuestU32(self, 0x5cu) & 0x00000200u) == 0u &&
                    readGuestU32(self, 0x128u) >= 2u) {
                    botw::abi::call<void>(kFnCtrlReset, readGuestPtr(self, 0x14u));
                    botw::GuestLocal<std::array<u8, 4>> stateBuf;
                    writeGuestU32(stateBuf.ptr()->data(), 0u, 6u);
                    botw::abi::call<void>(kFnCtrlSetState, readGuestPtr(self, 0x14u),
                                          stateBuf.ptr()->data());
                    writeGuestU32(self, 0x5cu, readGuestU32(self, 0x5cu) & ~0x00000100u);
                }
                botw::abi::call<void>(kFnRayDtor, ray, 2u);
            }
            writeGuestU32(self, 0x128u, readGuestU32(self, 0x128u) + 1u);
        }
    }

    botw::abi::call<void>(kFnUpdateSurfEffects, self, actor, ctx);
    botw::abi::call<void>(kFnUpdateSurfAudio, self, ctx);
    botw::abi::call<void>(kFnUpdateSurfAnim, self, ctx);
    botw::abi::call<void>(kFnBodyGetPos, readGuestPtr(self, 0x04u), guestOffset(self, 0xe0u));
    botw::abi::call<void>(kFnBodyGetLinearVel, readGuestPtr(self, 0x04u), guestOffset(self, 0xd4u));
    if ((readGuestU32(self, 0x5cu) & 0x00000002u) != 0u) {
        writeGuestF32(self, 0xacu, zero);
    }
    const f32 frameDt = botw::abi::call<f32>(kFnGetFrameDelta);
    writeGuestF32(self, 0x144u, static_cast<f32>(readGuestF32(self, 0x144u) + frameDt));
#else
    (void)self;
    (void)surfInput;
    (void)actor;
#endif
}
BOTW_EXPORT(0x03361d94, &updateSurfingStep);

void updateRopeAttachment(u8* self, u8* actor, u32 isActive) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0336449c;

    if ((readGuestU16(self, 0x44u) & 0x0001u) == 0u) {
        return;
    }

    botw::GuestLocal<std::array<u8, 4>> outFlagBuf;
    writeGuestU8(outFlagBuf.ptr()->data(), 0u, 0u);
    botw::abi::call<void>(kFnUpdateRopePre, self, outFlagBuf.ptr()->data());

    f32 scale2 = readGuestF32(self, 0x48u);
    f32 linDamp = readGuestF32(self, 0x4cu);
    f32 scale1 = readGlobalF32(kAddrRopeDamp);
    const f32 eps = readGlobalF32(kAddrEpsF32);
    const f32 zero = readGlobalF32(kAddrZeroF32);
    const f32 one = readGlobalF32(kAddrOneF32);
    f32 maxSpd = static_cast<f32>(
        static_cast<f32>(readGlobalF32(kAddrRopeMaxKmh) * readGlobalF32(kAddrMetersPerKmF32)) /
        readGlobalF32(kAddrSecPerHourF32));

    if (isActive == 0u) {
        botw::abi::call<void>(kFnBodySetLinearVel, readGuestPtr(self, 0x08u),
                              botw::guest_to_host<u8>(kAddrZeroVec3), eps);
        scale1 = one;
        scale2 = one;
        linDamp = zero;
        maxSpd = zero;
    }

    botw::abi::call<void>(kFnBodySetMaxLinVel, readGuestPtr(self, 0x08u), maxSpd);
    botw::abi::call<void>(kFnBodySetInertia, readGuestPtr(self, 0x08u),
                          botw::guest_to_host<u8>(kAddrRopeInertia));
    botw::abi::call<void>(kFnBodySetScale1, readGuestPtr(self, 0x08u), scale1);
    botw::abi::call<void>(kFnBodySetLinDamping, readGuestPtr(self, 0x08u), linDamp);
    botw::abi::call<void>(kFnBodySetScale2, readGuestPtr(self, 0x08u), scale2);

    botw::GuestLocal<std::array<u8, 12>> angVelBuf;
    botw::GuestLocal<std::array<u8, 12>> curAngBuf;
    botw::GuestLocal<std::array<u8, 12>> boneOffBuf;
    u8* angVel = angVelBuf.ptr()->data();
    writeGuestF32(angVel, 0x04u, zero);
    writeGuestF32(angVel, 0x08u, zero);
    writeGuestF32(angVel, 0x00u, zero);
    botw::abi::call<void>(kFnBodyGetAngularVel, readGuestPtr(self, 0x08u), curAngBuf.ptr()->data());
    writeGuestF32(angVel, 0x08u, zero);
    writeGuestF32(angVel, 0x00u, zero);
    botw::abi::call<void>(kFnCalcBoneOffset, self, boneOffBuf.ptr()->data());

    for (u32 axis = 0u; axis < 3u; ++axis) {
        writeGuestF32(angVel, axis * 4u,
                      static_cast<f32>(readGuestF32(angVel, axis * 4u) +
                                       readGuestF32(boneOffBuf.ptr()->data(), axis * 4u)));
    }
    u8* angArg = (isActive != 0u) ? angVel : botw::guest_to_host<u8>(kAddrZeroVec3);
    botw::abi::call<void>(kFnBodySetAngularVel, readGuestPtr(self, 0x08u), angArg, eps);
    botw::abi::call<void>(kFnUpdateRopePost, self, actor, outFlagBuf.ptr()->data());

    u8* ropeActor = resolveRopeActor(readGuestPtr(self, 0x04u));
    if (ropeActor == nullptr) {
        return;
    }

    botw::abi::call<void>(kFnRopeSetParam1, ropeActor, readGlobalF32(kAddrRopeParam1));
    botw::abi::call<void>(kFnRopeSetParam2, ropeActor, readGlobalF32(kAddrRopeParam2));
    botw::abi::call<void>(kFnRopeSetParam3, ropeActor, readGlobalF32(kAddrRopeParam3));

    f32 stiffness = readGlobalF32(kAddrRopeStiffness);
    if (readGuestF32(self, 0x5cu) < readGlobalF32(kAddrRopeRampTime)) {
        botw::abi::call<void>(kFnAdvanceTimer, guestOffset(self, 0x5cu), one);
        f32 ratio = static_cast<f32>(readGuestF32(self, 0x5cu) / readGlobalF32(kAddrRopeRampTime));
        if (ratio > one) {
            ratio = one;
        }
        stiffness = static_cast<f32>(stiffness * ratio);
    }
    botw::abi::call<void>(kFnRopeSetStiffness, ropeActor, stiffness);

    botw::GuestLocal<std::array<u8, 12>> ropeVecBuf;
    const f32 ropeVecVal = readGlobalF32(kAddrRopeVecParam);
    writeGuestF32(ropeVecBuf.ptr()->data(), 0x00u, ropeVecVal);
    writeGuestF32(ropeVecBuf.ptr()->data(), 0x04u, ropeVecVal);
    writeGuestF32(ropeVecBuf.ptr()->data(), 0x08u, ropeVecVal);
    botw::abi::call<void>(kFnRopeSetVecParam, ropeActor, ropeVecBuf.ptr()->data());

    botw::GuestLocal<std::array<u8, 8>> tagBuf;
    copyU32Words(tagBuf.ptr()->data(), 0u, botw::guest_to_host<const u8>(kAddrTagPair), 0u, 2u);
    const u32 hasAction =
        botw::abi::call<u32>(kFnActorCheckAction, actor, 70u, 0u, 0u, 0u, tagBuf.ptr()->data(), 1u);

    u16 hFlags = readGuestU16(self, 0x44u);
    if (hasAction != 0u || (hFlags & 0x0008u) != 0u) {
        writeGuestU16(self, 0x44u, static_cast<u16>(hFlags | 0x0004u));
        botw::abi::call<void>(kFnRopeBindOwner, ropeActor, readGuestPtr(self, 0x04u), 1u);
        hFlags = static_cast<u16>(readGuestU16(self, 0x44u) & ~0x0008u);
        writeGuestU16(self, 0x44u, hFlags);
    }

    botw::GuestLocal<std::array<u8, 8>> boneNameBuf;
    botw::GuestLocal<std::array<u8, 48>> boneMtxBuf;
    botw::GuestLocal<std::array<u8, 48>> bodyMtxBuf;
    u8* boneName = boneNameBuf.ptr()->data();
    u8* boneMtx = boneMtxBuf.ptr()->data();
    u8* bodyMtx = bodyMtxBuf.ptr()->data();

    if ((hFlags & 0x0004u) != 0u) {
        writeGuestU32(boneName, 0x00u, kAddrStrBonePrimary);
        writeGuestU32(boneName, 0x04u, kVtableSafeString);
        if (botw::abi::call<u32>(kFnActorGetBoneMtx, readGuestPtr(self, 0x04u), boneMtx,
                                 boneName) == 0u) {
            return;
        }
        botw::abi::call<void>(kFnBodyGetMatrix, readGuestPtr(self, 0x08u), bodyMtx);
        botw::abi::call<void>(kFnMtx34InvertRigid, bodyMtx, bodyMtx);

        botw::GuestLocal<std::array<u8, 12>> bonePosBuf;
        botw::GuestLocal<std::array<u8, 12>> localPosBuf;
        writeGuestF32(bonePosBuf.ptr()->data(), 0x00u, readGuestF32(boneMtx, 0x0cu));
        writeGuestF32(bonePosBuf.ptr()->data(), 0x04u, readGuestF32(boneMtx, 0x1cu));
        writeGuestF32(bonePosBuf.ptr()->data(), 0x08u, readGuestF32(boneMtx, 0x2cu));
        botw::abi::call<void>(kFnMtx34TransformPos, bodyMtx, bonePosBuf.ptr()->data(),
                              localPosBuf.ptr()->data());

        botw::GuestLocal<std::array<u8, 12>> anchorPosBuf;
        botw::GuestLocal<std::array<u8, 12>> anchorDirBuf;
        writeGuestF32(anchorPosBuf.ptr()->data(), 0x00u, zero);
        writeGuestF32(anchorPosBuf.ptr()->data(), 0x04u,
                      readGuestF32(localPosBuf.ptr()->data(), 0x04u));
        writeGuestF32(anchorPosBuf.ptr()->data(), 0x08u, readGlobalF32(kAddrRopeAttachZ));

        const u8* axisZ = botw::guest_to_host<const u8>(kAddrAxisZVec3);
        writeGuestF32(anchorDirBuf.ptr()->data(), 0x00u, -readGuestF32(axisZ, 0x00u));
        writeGuestF32(anchorDirBuf.ptr()->data(), 0x04u, -readGuestF32(axisZ, 0x04u));
        writeGuestF32(anchorDirBuf.ptr()->data(), 0x08u, -readGuestF32(axisZ, 0x08u));

        botw::abi::call<void>(kFnRopeUpdateAnchor, ropeActor, readGuestPtr(self, 0x04u),
                              readGuestPtr(self, 0x08u), 1u, anchorPosBuf.ptr()->data(),
                              anchorDirBuf.ptr()->data());
    } else {
        writeGuestU32(boneName, 0x00u, kAddrStrBoneWeaponR);
        writeGuestU32(boneName, 0x04u, kVtableSafeString);
        if (botw::abi::call<u32>(kFnActorGetBoneMtx, readGuestPtr(self, 0x04u), boneMtx,
                                 boneName) == 0u) {
            return;
        }
        botw::GuestLocal<std::array<u8, 12>> bonePosBuf;
        botw::GuestLocal<std::array<u8, 12>> boneDirBuf;
        writeGuestF32(bonePosBuf.ptr()->data(), 0x00u, readGuestF32(boneMtx, 0x0cu));
        writeGuestF32(bonePosBuf.ptr()->data(), 0x04u, readGuestF32(boneMtx, 0x1cu));
        writeGuestF32(bonePosBuf.ptr()->data(), 0x08u, readGuestF32(boneMtx, 0x2cu));
        writeGuestF32(boneDirBuf.ptr()->data(), 0x00u, -readGuestF32(boneMtx, 0x08u));
        writeGuestF32(boneDirBuf.ptr()->data(), 0x04u, -readGuestF32(boneMtx, 0x18u));
        writeGuestF32(boneDirBuf.ptr()->data(), 0x08u, -readGuestF32(boneMtx, 0x28u));

        botw::abi::call<void>(kFnBodyGetMatrix, readGuestPtr(self, 0x08u), bodyMtx);
        botw::abi::call<void>(kFnMtx34InvertRigid, bodyMtx, bodyMtx);

        botw::GuestLocal<std::array<u8, 12>> localPosBuf;
        botw::GuestLocal<std::array<u8, 12>> localDirBuf;
        botw::abi::call<void>(kFnMtx34TransformPos, bodyMtx, bonePosBuf.ptr()->data(),
                              localPosBuf.ptr()->data());
        botw::abi::call<void>(kFnMtx34RotateVec, bodyMtx, boneDirBuf.ptr()->data(),
                              localDirBuf.ptr()->data());
        botw::abi::call<void>(kFnRopeUpdateAnchor, ropeActor, readGuestPtr(self, 0x04u),
                              readGuestPtr(self, 0x08u), 1u, localPosBuf.ptr()->data(),
                              localDirBuf.ptr()->data());
    }
#else
    (void)self;
    (void)actor;
    (void)isActive;
#endif
}
BOTW_EXPORT(0x033637f8, &updateRopeAttachment);

void activateRopeAttachment(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0336449c;

    const u16 flags = static_cast<u16>((readGuestU16(self, 0x44u) | 0x0001u) & 0xfff9u);
    writeGuestU16(self, 0x44u, flags);

    botw::GuestLocal<std::array<u8, 48>> mtxBuf;
    botw::GuestLocal<std::array<u8, 12>> velBuf;
    u8* mtx = mtxBuf.ptr()->data();
    u8* vel = velBuf.ptr()->data();

    botw::abi::call<void>(kFnCtrlGetTransform, readGuestPtr(self, 0x0cu), mtx);
    botw::abi::call<void>(kFnCtrlGetLinearVel, readGuestPtr(self, 0x0cu), vel);

    const f32 zero = readGlobalF32(kAddrZeroF32);
    const f32 one = readGlobalF32(kAddrOneF32);
    botw::abi::call<void>(kFnMtx34TranslateLocal, mtx, mtx, zero, readGlobalF32(kAddrRopeOffsetY),
                          zero);
    botw::abi::call<void>(kFnBodySetTransform, readGuestPtr(self, 0x08u), mtx, 1u);

    if (readGuestF32(vel, 0x00u) == zero && readGuestF32(vel, 0x04u) == zero &&
        readGuestF32(vel, 0x08u) == zero) {
        writeGuestF32(vel, 0x04u, static_cast<f32>(readGuestF32(vel, 0x04u) - one));
    }

    const f32 eps = readGlobalF32(kAddrEpsF32);
    botw::abi::call<void>(kFnBodySetLinearVel, readGuestPtr(self, 0x08u), vel, eps);
    botw::abi::call<void>(kFnBodySetAngularVel, readGuestPtr(self, 0x08u),
                          botw::guest_to_host<u8>(kAddrZeroVec3), eps);
    botw::abi::call<void>(kFnBodySetGravityFactor, readGuestPtr(self, 0x08u), one);

    const f32 maxSpd = static_cast<f32>(
        static_cast<f32>(readGlobalF32(kAddrRopeMaxKmh) * readGlobalF32(kAddrMetersPerKmF32)) /
        readGlobalF32(kAddrSecPerHourF32));
    botw::abi::call<void>(kFnBodySetMaxLinVel, readGuestPtr(self, 0x08u), maxSpd);
    botw::abi::call<void>(kFnBodySetInertia, readGuestPtr(self, 0x08u),
                          botw::guest_to_host<u8>(kAddrRopeInertia));
    botw::abi::call<void>(kFnBodySetAngDamping, readGuestPtr(self, 0x08u), one);
    botw::abi::call<void>(kFnBodyWake, readGuestPtr(self, 0x08u));

    botw::GuestLocal<std::array<u8, 4>> modeBuf;
    writeGuestU32(modeBuf.ptr()->data(), 0u, 2u);
    botw::abi::call<void>(kFnCtrlSetMode, readGuestPtr(self, 0x0cu), modeBuf.ptr()->data());
    writeGuestF32(self, 0x5cu, zero);

    u8* ropeLink = readGuestPtr(self, 0x04u);
    if (ropeLink == nullptr) {
        return;
    }
    u8* ropeActor = resolveRopeActor(ropeLink);
    if (ropeActor == nullptr || readGuestPtr(self, 0x18u) == nullptr) {
        return;
    }

    botw::GuestLocal<std::array<u8, 48>> ropeMtxBuf;
    botw::GuestLocal<std::array<u8, 48>> tmpMtxBuf;
    botw::GuestLocal<std::array<u8, 12>> offBuf;
    botw::GuestLocal<std::array<u8, 12>> ptABuf;
    botw::GuestLocal<std::array<u8, 12>> ptBBuf;
    u8* ropeMtx = ropeMtxBuf.ptr()->data();
    u8* tmpMtx = tmpMtxBuf.ptr()->data();
    u8* off = offBuf.ptr()->data();
    u8* ptA = ptABuf.ptr()->data();
    u8* ptB = ptBBuf.ptr()->data();

    botw::abi::call<void>(kFnMtx34Invert, mtx, ropeMtx);

    botw::abi::call<void>(kFnBodyGetMatrix, readGuestPtr(self, 0x18u), tmpMtx);
    copyU32Words(off, 0u, botw::guest_to_host<const u8>(kAddrRopeOffA), 0u, 3u);
    botw::abi::call<void>(kFnMtx34RotateVec, tmpMtx, off, off);
    writeGuestF32(ptA, 0x00u,
                  static_cast<f32>(readGuestF32(tmpMtx, 0x0cu) + readGuestF32(off, 0x00u)));
    writeGuestF32(ptA, 0x04u,
                  static_cast<f32>(readGuestF32(tmpMtx, 0x1cu) + readGuestF32(off, 0x04u)));
    writeGuestF32(ptA, 0x08u,
                  static_cast<f32>(readGuestF32(tmpMtx, 0x2cu) + readGuestF32(off, 0x08u)));

    botw::abi::call<void>(kFnBodyGetMatrix, readGuestPtr(self, 0x08u), tmpMtx);
    copyU32Words(off, 0u, botw::guest_to_host<const u8>(kAddrRopeOffB), 0u, 3u);
    botw::abi::call<void>(kFnMtx34RotateVec, tmpMtx, off, off);
    writeGuestF32(ptB, 0x00u,
                  static_cast<f32>(readGuestF32(tmpMtx, 0x0cu) + readGuestF32(off, 0x00u)));
    writeGuestF32(ptB, 0x04u,
                  static_cast<f32>(readGuestF32(tmpMtx, 0x1cu) + readGuestF32(off, 0x04u)));
    writeGuestF32(ptB, 0x08u,
                  static_cast<f32>(readGuestF32(tmpMtx, 0x2cu) + readGuestF32(off, 0x08u)));

    botw::GuestLocal<std::array<u8, 12>> dirBuf;
    botw::GuestLocal<std::array<u8, 12>> upConstBuf;
    botw::GuestLocal<std::array<u8, 12>> sideBuf;
    botw::GuestLocal<std::array<u8, 12>> upBuf;
    u8* dir = dirBuf.ptr()->data();
    u8* upConst = upConstBuf.ptr()->data();
    u8* side = sideBuf.ptr()->data();
    u8* up = upBuf.ptr()->data();

    writeGuestF32(dir, 0x00u,
                  static_cast<f32>(readGuestF32(ptA, 0x00u) - readGuestF32(ptB, 0x00u)));
    writeGuestF32(dir, 0x04u,
                  static_cast<f32>(readGuestF32(ptA, 0x04u) - readGuestF32(ptB, 0x04u)));
    writeGuestF32(dir, 0x08u,
                  static_cast<f32>(readGuestF32(ptA, 0x08u) - readGuestF32(ptB, 0x08u)));
    normalizeVec3InPlace(dir, zero);

    writeGuestF32(upConst, 0x00u, zero);
    writeGuestF32(upConst, 0x04u, one);
    writeGuestF32(upConst, 0x08u, zero);
    botw::abi::call<void>(kFnVec3Cross, dir, upConst, side);
    normalizeVec3InPlace(side, zero);

    botw::abi::call<void>(kFnVec3Cross, dir, side, up);
    normalizeVec3InPlace(up, zero);

    writeGuestF32(ropeMtx, 0x00u, readGuestF32(up, 0x00u));
    writeGuestF32(ropeMtx, 0x04u, readGuestF32(dir, 0x00u));
    writeGuestF32(ropeMtx, 0x08u, readGuestF32(side, 0x00u));
    writeGuestF32(ropeMtx, 0x10u, readGuestF32(up, 0x04u));
    writeGuestF32(ropeMtx, 0x14u, readGuestF32(dir, 0x04u));
    writeGuestF32(ropeMtx, 0x18u, readGuestF32(side, 0x04u));
    writeGuestF32(ropeMtx, 0x20u, readGuestF32(up, 0x08u));
    writeGuestF32(ropeMtx, 0x24u, readGuestF32(dir, 0x08u));
    writeGuestF32(ropeMtx, 0x28u, readGuestF32(side, 0x08u));

    const f32 ropeLen = botw::abi::call<f32>(kFnRopeGetLength, ropeActor);
    writeGuestF32(ropeMtx, 0x0cu,
                  static_cast<f32>(readGuestF32(ptB, 0x00u) +
                                   f32MulStrict(readGuestF32(dir, 0x00u), ropeLen)));
    writeGuestF32(ropeMtx, 0x1cu,
                  static_cast<f32>(readGuestF32(ptB, 0x04u) +
                                   f32MulStrict(readGuestF32(dir, 0x04u), ropeLen)));
    writeGuestF32(ropeMtx, 0x2cu,
                  static_cast<f32>(readGuestF32(ptB, 0x08u) +
                                   f32MulStrict(readGuestF32(dir, 0x08u), ropeLen)));

    botw::abi::call<void>(kFnActorSetMtx, ropeActor, ropeMtx, 0u);
    writeGuestU8(ropeActor, 0x62eu, 0u);
    botw::abi::call<void>(kFnRopeBindOwner, ropeActor, readGuestPtr(self, 0x04u), 0u);

    botw::GuestLocal<std::array<u8, 12>> negAxisBuf;
    const u8* axisZ = botw::guest_to_host<const u8>(kAddrAxisZVec3);
    writeGuestF32(negAxisBuf.ptr()->data(), 0x00u, -readGuestF32(axisZ, 0x00u));
    writeGuestF32(negAxisBuf.ptr()->data(), 0x04u, -readGuestF32(axisZ, 0x04u));
    writeGuestF32(negAxisBuf.ptr()->data(), 0x08u, -readGuestF32(axisZ, 0x08u));

    botw::abi::call<void>(kFnRopeAttachEnd, ropeActor, readGuestPtr(self, 0x08u), 1u,
                          botw::guest_to_host<u8>(kAddrRopeOffB), negAxisBuf.ptr()->data());
    botw::abi::call<void>(kFnRopeAttachEnd, ropeActor, readGuestPtr(self, 0x18u), 0u,
                          botw::guest_to_host<u8>(kAddrRopeOffA), negAxisBuf.ptr()->data());
    botw::abi::call<void>(kFnRopeActivate, ropeActor);
    botw::abi::call<void>(kFnBaseProcWakeUp, ropeActor, 0u);
#else
    (void)self;
#endif
}
BOTW_EXPORT(0x03363d20, &activateRopeAttachment);

} // namespace ksys
