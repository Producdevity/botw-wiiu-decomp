#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "botw/types.h"
#include "random/seadRandom.h"

#include <array>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>

namespace ksys {

namespace detail_03490c40 {

#if BOTW_GUEST_LAYOUT
constexpr u32 kFnQuatNormSq = 0x0208dcd4u;
constexpr u32 kFnReportHitResult = 0x0344fffcu;
constexpr u32 kFnGetMotionA = 0x03485c84u;
constexpr u32 kFnGetMotionTarget = 0x03486014u;
constexpr u32 kFnGetShapeHolder = 0x034870f8u;
constexpr u32 kFnGetShapeKind = 0x03487148u;
constexpr u32 kFnGetMotionB = 0x03488464u;
constexpr u32 kFnGetTimeStepScale = 0x0348846cu;
constexpr u32 kFnGetBodyTransform = 0x03488a30u;
constexpr u32 kFnGetLocalCenter = 0x03488cbcu;
constexpr u32 kFnSyncMotionState = 0x03488d08u;
constexpr u32 kFnSetLinearVelocity = 0x03489708u;
constexpr u32 kFnSetAngularVelocity = 0x03489868u;
constexpr u32 kFnGetPointVelocity = 0x034898ecu;
constexpr u32 kFnGetWorldCenter = 0x03489980u;
constexpr u32 kFnResetTargetState = 0x034a1f6cu;
constexpr u32 kFnGetBodyVelocities = 0x034aad90u;
constexpr u32 kFnApplyPointImpulse = 0x0348c8fcu;
constexpr u32 kFnApplyForce = 0x0348ca28u;
constexpr u32 kFnGetBodyMass = 0x0348cd20u;
constexpr u32 kFnGetGravityScale = 0x0348d008u;
constexpr u32 kFnGetBuoyancyScale = 0x0348db58u;
constexpr u32 kFnGetFlowScale = 0x0348dbfcu;
constexpr u32 kFnGetContactExtraFloat = 0x03491e50u;
constexpr u32 kFnGetSurfaceKind = 0x034928a8u;
constexpr u32 kFnGetContactPoint = 0x034d91d0u;
constexpr u32 kFnQueryWaterSurface = 0x0369e33cu;
constexpr u32 kFnComputeSubmergedVolume = 0x038d8d78u;
constexpr u32 kFnVec3Cross = 0x03c6fc8cu;
constexpr u32 kFnQuatAxisAngle = 0x03f96270u;
constexpr u32 kFnApplyInverseScale = 0x03f9cbd8u;
constexpr u32 kFnCommitTransformA = 0x04077284u;
constexpr u32 kFnCommitTransformB = 0x040773b4u;
constexpr u32 kFnNotifyStateListener = 0x0407c528u;
constexpr u32 kFnComputeLinkScale = 0x04096790u;
constexpr u32 kFnPowf = 0x0421067cu;

constexpr u32 kAlignOneAddr = 0x102c9b24u;
constexpr u32 kAlignZeroAddr = 0x102c9b28u;
constexpr u32 kAlignQuarterAddr = 0x102c9b74u;
constexpr u32 kAlignHalfAddr = 0x102c9b78u;
constexpr u32 kAlignThreeAddr = 0x102c9b7cu;
constexpr u32 kAlignNormThreshAddr = 0x102c9bd0u;

constexpr u32 kWaterRttiNameAAddr = 0x102cb4d8u;
constexpr u32 kWaterRttiNameBAddr = 0x102cb4e8u;
constexpr u32 kWaterOneAddr = 0x102cb510u;
constexpr u32 kWaterHalfAddr = 0x102cb524u;
constexpr u32 kWaterZeroAddr = 0x102cb52cu;
constexpr u32 kWaterThreeAddr = 0x102cb574u;
constexpr u32 kWaterNegOneAddr = 0x102cb578u;
constexpr u32 kWaterVelEpsAddr = 0x102cb57cu;

constexpr u32 kRandomMgrPtrAddr = 0x1046c948u;
constexpr u32 kWaterVolScaleAddr = 0x1046fe60u;
constexpr u32 kWaterFlowForceScaleAddr = 0x1046fe64u;
constexpr u32 kWaterPointLerpAddr = 0x1046fe68u;
constexpr u32 kWaterContactScaleAddr = 0x1046fe6cu;
constexpr u32 kWaterTangentBlendAddr = 0x1046fe70u;
constexpr u32 kWaterUpPushScaleAddr = 0x1046fe74u;
constexpr u32 kWaterAabbScaleAddr = 0x1046fe78u;
constexpr u32 kWaterKind11MultAddr = 0x1046fe7cu;
constexpr u32 kWaterDepthForceScaleAddr = 0x1046fe80u;
constexpr u32 kWaterDisableFlowByteAddr = 0x1046fe90u;
constexpr u32 kWaterSyncFlagByteAddr = 0x1046fe92u;
constexpr u32 kPhysicsWorldPtrAddr = 0x1047c3d8u;

constexpr u32 kWaterRttiGuardAAddr = 0x10486598u;
constexpr u32 kWaterRttiTypeAAddr = 0x10486cb0u;
constexpr u32 kWaterRttiGuardBAddr = 0x1048b6e8u;
constexpr u32 kWaterRttiGuardCAddr = 0x10493c3cu;
constexpr u32 kWaterRttiTypeCAddr = 0x10493c48u;
constexpr u32 kWaterRttiTypeBAddr = 0x10493ca4u;

constexpr u32 kZeroVecAddr = 0x10549dd0u;
constexpr u32 kWaterMaterialTableAddr = 0x10555094u;
constexpr u32 kHalfVecAddr = 0x105bb210u;
constexpr u32 kAabbIdentityMtxAddr = 0x105bb2c0u;
constexpr u32 kAlignMinAxisSqAddr = 0x105bb330u;

constexpr u32 kWaterMaterialCount = 5u;
constexpr u32 kWaterMaterialStride = 0x10u;

constexpr u32 kBodyFlagSkipContact = 0x00160000u;
constexpr u32 kBodyFlagSkipWaterFlow = 0x00200000u;
constexpr u32 kBodyFlagSurfaceQuery = 0x00002000u;
constexpr u32 kSyncFlagCommitA = 0x10u;
constexpr u32 kSyncFlagCommitB = 0x08u;
constexpr u32 kSyncFlagReset = 0x04u;
constexpr u32 kBodyStateBitActive = 0x01u;
constexpr u32 kBodyStateBitAltMode = 0x80u;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u16 readU16(const u8* ptr) {
    botw::be<u16> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u16>(val);
}

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline u8* readPtr(const u8* ptr) {
    botw::gptr<u8> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u8*>(val);
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU16(u8* ptr, u16 val) {
    const botw::be<u16> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeU32(u8* ptr, u32 val) {
    const botw::be<u32> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeF32(u8* ptr, f32 val) { writeU32(ptr, std::bit_cast<u32>(val)); }

inline void writePtr(u8* ptr, u8* val) {
    const botw::gptr<u8> encoded = val;
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void copyRawU32(u8* dst, const u8* src) { writeU32(dst, readU32(src)); }

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline u8* readGuestPtr(u32 addr) {
    return static_cast<u8*>(*botw::guest_to_host<botw::gptr<u8>>(addr));
}

inline void writeGuestU32(u32 addr, u32 val) { *botw::guest_to_host<botw::be<u32>>(addr) = val; }

inline u32 encodeBeU32(u32 val) {
    const botw::be<u32> encoded = val;
    u32 raw = 0u;
    std::memcpy(&raw, &encoded, sizeof(raw));
    return raw;
}

inline void atomicAndBeU32(u8* ptr, u32 mask) {
    std::atomic_ref<u32>(*reinterpret_cast<u32*>(ptr))
        .fetch_and(encodeBeU32(mask), std::memory_order_acq_rel);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename Ret, typename... Args>
inline Ret vcallAt(u8* obj, u32 vptrOffset, u32 slotOffset, Args&&... args) {
    u8* const vtbl = readPtr(addOffset(obj, vptrOffset));
    const u32 fnAddr = readU32(addOffset(vtbl, slotOffset));
    return botw::abi::call<Ret>(fnAddr, obj, std::forward<Args>(args)...);
}

inline f32 invSqrtThreeHalf(f32 value, f32 halfConst, f32 threeConst) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 refine = -std::fmaf(estSq, value, -threeConst);
    return refine * halfEst;
}

inline f32 invSqrtOneHalf(f32 value, f32 halfConst, f32 oneConst) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estF = static_cast<f32>(est);
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(halfConst));
    const f32 refine = -std::fmaf(value, estSq, -oneConst);
    return std::fmaf(refine, halfEst, estF);
}

inline f32 invRecip(f32 value, f32 oneConst) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f32 est = static_cast<f32>(1.0 / static_cast<f64>(value));
    const f32 refine = -std::fmaf(est, value, -oneConst);
    return std::fmaf(refine, est, est);
}

inline f32 selectNonNeg(f32 cond, f32 ifNonNeg, f32 ifNeg) {
    return cond >= 0.0f ? ifNonNeg : ifNeg;
}

inline void storeVec3(u8* dst, f32 x, f32 y, f32 z) {
    writeF32(addOffset(dst, 0x00u), x);
    writeF32(addOffset(dst, 0x04u), y);
    writeF32(addOffset(dst, 0x08u), z);
}

inline void storeVec4(u8* dst, f32 x, f32 y, f32 z, f32 w) {
    writeF32(addOffset(dst, 0x00u), x);
    writeF32(addOffset(dst, 0x04u), y);
    writeF32(addOffset(dst, 0x08u), z);
    writeF32(addOffset(dst, 0x0cu), w);
}

inline void computeAlignVelocities(u8* body, const u8* targetTransform, std::array<f32, 4>& outLin,
                                   std::array<f32, 4>& outAng, bool& outHasAng) {
    const f32 timeScale = callF32(kFnGetTimeStepScale, body);
    const f32 zeroConst = readGuestF32(kAlignZeroAddr);
    const f32 worldScale = readF32(addOffset(readGuestPtr(kPhysicsWorldPtrAddr), 0x44u));
    const f32 oneConst = readGuestF32(kAlignOneAddr);
    const f32 denom = worldScale * timeScale;
    const f32 invDenom = (timeScale == zeroConst) ? zeroConst : (oneConst / denom);

    const f32 m00 = readF32(addOffset(targetTransform, 0x00u));
    const f32 m01 = readF32(addOffset(targetTransform, 0x04u));
    const f32 m02 = readF32(addOffset(targetTransform, 0x08u));
    const f32 m10 = readF32(addOffset(targetTransform, 0x10u));
    const f32 m11 = readF32(addOffset(targetTransform, 0x14u));
    const f32 m12 = readF32(addOffset(targetTransform, 0x18u));
    const f32 m20 = readF32(addOffset(targetTransform, 0x20u));
    const f32 m21 = readF32(addOffset(targetTransform, 0x24u));
    const f32 m22 = readF32(addOffset(targetTransform, 0x28u));

    const f32 quarterConst = readGuestF32(kAlignQuarterAddr);
    const f32 halfConst = readGuestF32(kAlignHalfAddr);
    const f32 threeConst = readGuestF32(kAlignThreeAddr);

    const f32 sum01 = m00 + m11;
    const f32 trace = sum01 + m22;
    const f32 sum12 = m11 + m22;
    const f32 sum20 = m22 + m00;

    const f32 qwSq = quarterConst * (trace + oneConst);
    const f32 qxSq = -std::fmaf(halfConst, sum12, -qwSq);
    const f32 qySq = -std::fmaf(halfConst, sum20, -qwSq);
    const f32 qzSq = -std::fmaf(halfConst, sum01, -qwSq);

    u32 dominantAxis = 3u;
    if (qwSq > qxSq) {
        if (qwSq > qySq) {
            if (qwSq > qzSq) {
                dominantAxis = 0u;
            }
        } else if (qySq > qzSq) {
            dominantAxis = 2u;
        }
    } else if (qxSq > qySq) {
        if (qxSq > qzSq) {
            dominantAxis = 1u;
        }
    } else if (qySq > qzSq) {
        dominantAxis = 2u;
    }

    botw::GuestLocal<std::array<u8, 16>> targetQuatBuf{};
    u8* const targetQuatPtr = targetQuatBuf.ptr()->data();

    if (dominantAxis == 0u) {
        const f32 inv =
            (qwSq > zeroConst) ? invSqrtThreeHalf(qwSq, halfConst, threeConst) : zeroConst;
        const f32 qw = qwSq * inv;
        const f32 scale = inv * quarterConst;
        storeVec4(targetQuatPtr, (m21 - m12) * scale, (m02 - m20) * scale, (m10 - m01) * scale, qw);
    } else if (dominantAxis == 1u) {
        const f32 inv =
            (qxSq > zeroConst) ? invSqrtThreeHalf(qxSq, halfConst, threeConst) : zeroConst;
        const f32 qx = qxSq * inv;
        const f32 scale = inv * quarterConst;
        storeVec4(targetQuatPtr, qx, (m01 + m10) * scale, (m02 + m20) * scale, (m21 - m12) * scale);
    } else if (dominantAxis == 2u) {
        const f32 inv =
            (qySq > zeroConst) ? invSqrtThreeHalf(qySq, halfConst, threeConst) : zeroConst;
        const f32 qy = qySq * inv;
        const f32 scale = inv * quarterConst;
        storeVec4(targetQuatPtr, (m01 + m10) * scale, qy, (m12 + m21) * scale, (m02 - m20) * scale);
    } else {
        const f32 inv =
            (qzSq > zeroConst) ? invSqrtThreeHalf(qzSq, halfConst, threeConst) : zeroConst;
        const f32 qz = qzSq * inv;
        const f32 scale = inv * quarterConst;
        storeVec4(targetQuatPtr, (m20 + m02) * scale, (m21 + m12) * scale, qz, (m10 - m01) * scale);
    }

    const f32 quatLenSq = callF32(kFnQuatNormSq, targetQuatPtr);
    if (quatLenSq > zeroConst) {
        const f32 invNorm = invSqrtThreeHalf(quatLenSq, halfConst, threeConst);
        storeVec4(targetQuatPtr, readF32(addOffset(targetQuatPtr, 0x00u)) * invNorm,
                  readF32(addOffset(targetQuatPtr, 0x04u)) * invNorm,
                  readF32(addOffset(targetQuatPtr, 0x08u)) * invNorm,
                  readF32(addOffset(targetQuatPtr, 0x0cu)) * invNorm);
    }

    const f32 qx = readF32(addOffset(targetQuatPtr, 0x00u));
    const f32 qy = readF32(addOffset(targetQuatPtr, 0x04u));
    const f32 qz = readF32(addOffset(targetQuatPtr, 0x08u));
    const f32 qw = readF32(addOffset(targetQuatPtr, 0x0cu));

    const f32 tx = readF32(addOffset(targetTransform, 0x0cu));
    const f32 ty = readF32(addOffset(targetTransform, 0x1cu));
    const f32 tz = readF32(addOffset(targetTransform, 0x2cu));

    botw::GuestLocal<std::array<u8, 16>> posBuf{};
    u8* const posPtr = posBuf.ptr()->data();
    callVoid(kFnGetLocalCenter, posPtr, body);

    const f32 lx = readF32(addOffset(posPtr, 0x00u));
    const f32 ly = readF32(addOffset(posPtr, 0x04u));
    const f32 lz = readF32(addOffset(posPtr, 0x08u));

    const f32 wwMinusHalf = qw * qw - readGuestF32(kHalfVecAddr);
    const f32 dot = std::fmaf(qz, lz, qx * lx) + qy * ly;
    const f32 crossX = qy * lz - ly * qz;
    const f32 crossY = lx * qz - qx * lz;
    const f32 crossZ = qx * ly - qy * lx;

    const f32 rotX = std::fmaf(crossX, qw, std::fmaf(qx, dot, lx * wwMinusHalf));
    const f32 rotY = std::fmaf(crossY, qw, std::fmaf(qy, dot, ly * wwMinusHalf));
    const f32 rotZ = std::fmaf(crossZ, qw, std::fmaf(qz, dot, lz * wwMinusHalf));

    const f32 targetComX = (rotX + rotX) + tx;
    const f32 targetComY = (rotY + rotY) + ty;
    const f32 targetComZ = (rotZ + rotZ) + tz;

    callVoid(kFnGetWorldCenter, posPtr, body);
    const f32 curX = readF32(addOffset(posPtr, 0x00u));
    const f32 curY = readF32(addOffset(posPtr, 0x04u));
    const f32 curZ = readF32(addOffset(posPtr, 0x08u));

    outLin = {
        (targetComX - curX) * invDenom,
        (targetComY - curY) * invDenom,
        (targetComZ - curZ) * invDenom,
        ((zeroConst + zeroConst) - zeroConst) * invDenom,
    };

    botw::GuestLocal<std::array<u8, 16>> curQuatBuf{};
    u8* const curQuatPtr = curQuatBuf.ptr()->data();
    u8* const motion = callPtr(kFnGetMotionB, body);
    vcallAt<void>(motion, 0x0cu, 0xb4u, curQuatPtr);

    const f32 curQx = readF32(addOffset(curQuatPtr, 0x00u));
    const f32 curQy = readF32(addOffset(curQuatPtr, 0x04u));
    const f32 curQz = readF32(addOffset(curQuatPtr, 0x08u));
    const f32 curQw = readF32(addOffset(curQuatPtr, 0x0cu));

    const f32 relCrossX = curQy * qz - qy * curQz;
    const f32 relCrossY = qx * curQz - curQx * qz;
    const f32 relCrossZ = curQx * qy - curQy * qx;

    const f32 rawDiffX = std::fmaf(qx, curQw, -std::fmaf(curQx, qw, -relCrossX));
    const f32 rawDiffY = std::fmaf(qy, curQw, -std::fmaf(curQy, qw, -relCrossY));
    const f32 rawDiffZ = std::fmaf(qz, curQw, -std::fmaf(curQz, qw, -relCrossZ));
    const f32 rawDiffW = std::fmaf(qz, curQz, qx * curQx) + std::fmaf(qw, curQw, qy * curQy);

    const f32 diffLenSq = std::fmaf(rawDiffZ, rawDiffZ, rawDiffX * rawDiffX) +
                          std::fmaf(rawDiffW, rawDiffW, rawDiffY * rawDiffY);
    const f32 invDiff = invSqrtOneHalf(diffLenSq, halfConst, oneConst);

    const f32 diffX = rawDiffX * invDiff;
    const f32 diffY = rawDiffY * invDiff;
    const f32 diffZ = rawDiffZ * invDiff;
    const f32 diffW = rawDiffW * invDiff;

    const f32 xyzLenSq = std::fmaf(diffZ, diffZ, diffX * diffX) + diffY * diffY;
    if (xyzLenSq > readGuestF32(kAlignMinAxisSqAddr)) {
        const f32 thresh = readGuestF32(kAlignNormThreshAddr);
        const f32 invAxis =
            selectNonNeg(xyzLenSq - thresh, invSqrtOneHalf(xyzLenSq, halfConst, oneConst), 0.0f);
        f32 axisX = diffX * invAxis;
        f32 axisY = diffY * invAxis;
        f32 axisZ = diffZ * invAxis;
        f32 axisW = diffW * invAxis;
        if (diffW < zeroConst) {
            axisX = -axisX;
            axisY = -axisY;
            axisZ = -axisZ;
            axisW = -axisW;
        }

        botw::GuestLocal<std::array<u8, 16>> diffBuf{};
        u8* const diffPtr = diffBuf.ptr()->data();
        storeVec4(diffPtr, diffX, diffY, diffZ, diffW);
        const f32 angle = std::bit_cast<f32>(callU32(kFnQuatAxisAngle, diffPtr));
        const f32 angScale = angle * invDenom;
        outAng = {axisX * angScale, axisY * angScale, axisZ * angScale, axisW * angScale};
        outHasAng = true;
    } else {
        outAng = {zeroConst, zeroConst, zeroConst, zeroConst};
        outHasAng = false;
    }
}
#endif

} // namespace detail_03490c40

void alignBodyToTransform_03489a80(u8* body, const u8* targetTransform, f32 scaleFactor) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03490c40;
    std::array<f32, 4> linVel{};
    std::array<f32, 4> angVel{};
    bool hasAng = false;
    computeAlignVelocities(body, targetTransform, linVel, angVel, hasAng);
    (void)hasAng;

    botw::GuestLocal<std::array<u8, 16>> linBuf{};
    botw::GuestLocal<std::array<u8, 16>> angBuf{};
    storeVec4(linBuf.ptr()->data(), linVel[0], linVel[1], linVel[2], linVel[3]);
    storeVec4(angBuf.ptr()->data(), angVel[0], angVel[1], angVel[2], angVel[3]);

    u8* const motionLin = callPtr(kFnGetMotionA, body);
    vcallAt<void>(motionLin, 0x0cu, 0x5cu, linBuf.ptr()->data(), scaleFactor);
    u8* const motionAng = callPtr(kFnGetMotionA, body);
    vcallAt<void>(motionAng, 0x0cu, 0x74u, angBuf.ptr()->data(), scaleFactor);
#else
    (void)body;
    (void)targetTransform;
    (void)scaleFactor;
#endif
}

void calcAlignVelocities_0348b00c(u8* body, u8* outLinVel, u8* outAngVel,
                                  const u8* targetTransform) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03490c40;
    std::array<f32, 4> linVel{};
    std::array<f32, 4> angVel{};
    bool hasAng = false;
    computeAlignVelocities(body, targetTransform, linVel, angVel, hasAng);

    storeVec3(outLinVel, linVel[0], linVel[1], linVel[2]);
    if (hasAng) {
        storeVec3(outAngVel, angVel[0], angVel[1], angVel[2]);
    } else {
        writeF32(addOffset(outAngVel, 0x08u), angVel[2]);
        writeF32(addOffset(outAngVel, 0x00u), angVel[0]);
        writeF32(addOffset(outAngVel, 0x04u), angVel[1]);
    }
#else
    (void)body;
    (void)outLinVel;
    (void)outAngVel;
    (void)targetTransform;
#endif
}

u32 applyBuoyancyForces_034a7bd0(u8* self, u8* contactInfo, f32 forceScale, f32 dampScale,
                                 f32 torqueScale, f32 depthScale) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03490c40;
    (void)self;

    u8* const body = readPtr(addOffset(contactInfo, 0x1cu));
    const f32 submergeSpeed = vcallAt<f32>(body, 0x0cu, 0x24u);
    callF32(kFnGetBodyMass, body);

    u8* const shapeWrap = readPtr(callPtr(kFnGetShapeHolder, body));
    const f32 zeroConst = readGuestF32(kWaterZeroAddr);
    botw::GuestLocal<std::array<u8, 32>> aabbBuf{};
    u8* const aabbPtr = aabbBuf.ptr()->data();
    vcallAt<void>(shapeWrap, 0x00u, 0x34u, zeroConst, guestPtr(kAabbIdentityMtxAddr), aabbPtr);

    const s32 shapeKind = callS32(kFnGetShapeKind, body);
    const f32 oneConst = readGuestF32(kWaterOneAddr);

    if (shapeKind == 12) {
        const f32 halfConst = readGuestF32(kHalfVecAddr);
        const f32 minX = readF32(addOffset(aabbPtr, 0x00u));
        const f32 minY = readF32(addOffset(aabbPtr, 0x04u));
        const f32 minZ = readF32(addOffset(aabbPtr, 0x08u));
        const f32 minW = readF32(addOffset(aabbPtr, 0x0cu));
        const f32 maxX = readF32(addOffset(aabbPtr, 0x10u));
        const f32 maxY = readF32(addOffset(aabbPtr, 0x14u));
        const f32 maxZ = readF32(addOffset(aabbPtr, 0x18u));
        const f32 maxW = readF32(addOffset(aabbPtr, 0x1cu));

        const f32 centerX = (minX + maxX) * halfConst;
        const f32 centerY = (minY + maxY) * halfConst;
        const f32 centerZ = (minZ + maxZ) * halfConst;
        const f32 centerW = (minW + maxW) * halfConst;

        const f32 scaleFactor = readGuestF32(kWaterAabbScaleAddr);
        const f32 invScale = oneConst / scaleFactor;

        const f32 extX = ((maxX - minX) * halfConst) * scaleFactor;
        const f32 extY = ((maxY - minY) * halfConst) * oneConst;
        const f32 extZ = ((maxZ - minZ) * halfConst) * invScale;
        const f32 extW = ((maxW - minW) * halfConst) * oneConst;

        const f32 posX = centerX + extX;
        const f32 negX = centerX - extX;
        const f32 posY = centerY + extY;
        const f32 negY = centerY - extY;
        const f32 posZ = centerZ + extZ;
        const f32 negZ = centerZ - extZ;
        const f32 posW = centerW + extW;
        const f32 negW = centerW - extW;

        writeF32(addOffset(aabbPtr, 0x00u), selectNonNeg(posX - negX, negX, posX));
        writeF32(addOffset(aabbPtr, 0x04u), selectNonNeg(posY - negY, negY, posY));
        writeF32(addOffset(aabbPtr, 0x08u), selectNonNeg(posZ - negZ, negZ, posZ));
        writeF32(addOffset(aabbPtr, 0x0cu), selectNonNeg(posW - negW, negW, posW));
        writeF32(addOffset(aabbPtr, 0x10u), selectNonNeg(negX - posX, negX, posX));
        writeF32(addOffset(aabbPtr, 0x14u), selectNonNeg(negY - posY, negY, posY));
        writeF32(addOffset(aabbPtr, 0x18u), selectNonNeg(negZ - posZ, negZ, posZ));
        writeF32(addOffset(aabbPtr, 0x1cu), selectNonNeg(negW - posW, negW, posW));
    }

    botw::GuestLocal<std::array<u8, 48>> bodyMtxBuf{};
    u8* const bodyMtxPtr = bodyMtxBuf.ptr()->data();
    callVoid(kFnGetBodyTransform, body, bodyMtxPtr);

    botw::GuestLocal<f32> volumeBuf{};
    callVoid(kFnComputeSubmergedVolume, volumeBuf.ptr(), addOffset(contactInfo, 0x30u),
             addOffset(contactInfo, 0x10u), addOffset(contactInfo, 0x20u), aabbPtr, bodyMtxPtr,
             submergeSpeed);

    f32 submergedVol = std::bit_cast<f32>(readU32(reinterpret_cast<const u8*>(volumeBuf.ptr())));
    if (!(submergedVol > zeroConst) || std::isnan(submergedVol) ||
        std::isnan(readF32(addOffset(contactInfo, 0x30u))) ||
        std::isnan(readF32(addOffset(contactInfo, 0x34u))) ||
        std::isnan(readF32(addOffset(contactInfo, 0x38u)))) {
        return 0u;
    }

    submergedVol *= readGuestF32(kWaterVolScaleAddr);
    writeF32(reinterpret_cast<u8*>(volumeBuf.ptr()), submergedVol);
    writeF32(addOffset(contactInfo, 0x3cu), submergedVol / submergeSpeed);

    const u32 rawMatIdx = readU8(addOffset(contactInfo, 0x0du));
    const u32 matIdx = rawMatIdx < kWaterMaterialCount ? rawMatIdx : 0u;
    const u8* const matEntry =
        addOffset(guestPtr(kWaterMaterialTableAddr), matIdx * kWaterMaterialStride);
    const f32 dragCoeff = readF32(matEntry);

    botw::GuestLocal<std::array<u8, 12>> applyPosBuf{};
    u8* const applyPosPtr = applyPosBuf.ptr()->data();

    if (callS32(kFnGetShapeKind, body) == 12) {
        botw::GuestLocal<std::array<u8, 12>> upAxisBuf{};
        u8* const upAxisPtr = upAxisBuf.ptr()->data();
        copyRawU32(addOffset(upAxisPtr, 0x00u), addOffset(bodyMtxPtr, 0x04u));
        copyRawU32(addOffset(upAxisPtr, 0x04u), addOffset(bodyMtxPtr, 0x14u));
        copyRawU32(addOffset(upAxisPtr, 0x08u), addOffset(bodyMtxPtr, 0x24u));

        callVoid(kFnGetPointVelocity, body, applyPosPtr);

        const f32 upX = readF32(addOffset(upAxisPtr, 0x00u));
        const f32 upY = readF32(addOffset(upAxisPtr, 0x04u));
        const f32 upZ = readF32(addOffset(upAxisPtr, 0x08u));

        const f32 dotUp = std::fmaf(readF32(addOffset(contactInfo, 0x08u)), upZ,
                                    readF32(addOffset(contactInfo, 0x00u)) * upX +
                                        readF32(addOffset(contactInfo, 0x04u)) * upY);
        const f32 signSel = selectNonNeg(-dotUp, readGuestF32(kWaterNegOneAddr), oneConst);
        const f32 pushScale = signSel * readGuestF32(kWaterUpPushScaleAddr);

        const f32 posX = readF32(addOffset(applyPosPtr, 0x00u)) + upX * pushScale;
        const f32 posY = readF32(addOffset(applyPosPtr, 0x04u)) + upY * pushScale;
        const f32 posZ = readF32(addOffset(applyPosPtr, 0x08u)) + upZ * pushScale;
        storeVec3(applyPosPtr, posX, posY, posZ);
        if (std::isnan(posX) || std::isnan(posY) || std::isnan(posZ)) {
            return 0u;
        }
    } else {
        botw::GuestLocal<std::array<u8, 12>> centerBuf{};
        u8* const centerPtr = centerBuf.ptr()->data();
        callVoid(kFnGetWorldCenter, centerPtr, body);

        const f32 lerpRate = readGuestF32(kWaterPointLerpAddr);
        const f32 cPosX = readF32(addOffset(contactInfo, 0x30u));
        const f32 cPosY = readF32(addOffset(contactInfo, 0x34u));
        const f32 cPosZ = readF32(addOffset(contactInfo, 0x38u));
        const f32 posX = std::fmaf(readF32(addOffset(centerPtr, 0x00u)) - cPosX, lerpRate, cPosX);
        const f32 posY = std::fmaf(readF32(addOffset(centerPtr, 0x04u)) - cPosY, lerpRate, cPosY);
        const f32 posZ = std::fmaf(readF32(addOffset(centerPtr, 0x08u)) - cPosZ, lerpRate, cPosZ);
        storeVec3(applyPosPtr, posX, posY, posZ);
        if (std::isnan(posX) || std::isnan(posY) || std::isnan(posZ)) {
            return 0u;
        }
    }

    if (depthScale != zeroConst) {
        const f32 scaledDepth = forceScale * depthScale;
        const f32 massNow = callF32(kFnGetBodyMass, body);
        const f32 downForce = -((scaledDepth * massNow) * readGuestF32(kWaterDepthForceScaleAddr));
        botw::GuestLocal<std::array<u8, 12>> depthForceBuf{};
        storeVec3(depthForceBuf.ptr()->data(), zeroConst, downForce, zeroConst);
        callVoid(kFnApplyForce, body, depthForceBuf.ptr()->data());
    }

    const f32 stepScale = callF32(kFnGetTimeStepScale, body);
    dampScale *= stepScale;
    torqueScale *= stepScale;
    forceScale *= stepScale;
    callF32(kFnGetGravityScale, body);

    botw::GuestLocal<std::array<u8, 12>> linVelBuf{};
    botw::GuestLocal<std::array<u8, 12>> angVelBuf{};
    u8* const linVelPtr = linVelBuf.ptr()->data();
    u8* const angVelPtr = angVelBuf.ptr()->data();
    callVoid(kFnGetBodyVelocities, addOffset(body, 0x70u), linVelPtr, angVelPtr);

    const f32 velEps = readGuestF32(kWaterVelEpsAddr);
    const f32 linX = readF32(addOffset(linVelPtr, 0x00u));
    const f32 linY = readF32(addOffset(linVelPtr, 0x04u));
    const f32 linZ = readF32(addOffset(linVelPtr, 0x08u));
    const bool linValid = !std::isnan(linX) && !std::isnan(linY) && !std::isnan(linZ);

    if (!linValid) {
        callVoid(kFnSetLinearVelocity, body, guestPtr(kZeroVecAddr), velEps);
    } else {
        const f32 negMass = -callF32(kFnGetBodyMass, body);
        const f32 dragX = linX * negMass;
        const f32 dragY = linY * negMass;
        const f32 dragZ = linZ * negMass;
        const f32 invTorque = oneConst / torqueScale;

        const f32 linExp =
            readF32(addOffset(matEntry, 0x04u)) * readF32(addOffset(contactInfo, 0x3cu));
        const f32 linPow = callF32(kFnPowf, linExp, invTorque);
        botw::GuestLocal<std::array<u8, 12>> dragForceBuf{};
        storeVec3(dragForceBuf.ptr()->data(), dragX * linPow, dragY * linPow, dragZ * linPow);
        callVoid(kFnApplyForce, body, dragForceBuf.ptr()->data());

        if (shapeKind != 11) {
            const f32 vertPow = callF32(kFnPowf, readF32(addOffset(matEntry, 0x08u)), invTorque);
            botw::GuestLocal<std::array<u8, 12>> vertForceBuf{};
            storeVec3(vertForceBuf.ptr()->data(), zeroConst * vertPow, dragY * vertPow,
                      zeroConst * vertPow);
            callVoid(kFnApplyForce, body, vertForceBuf.ptr()->data());
        }
    }

    const f32 angX = readF32(addOffset(angVelPtr, 0x00u));
    const f32 angY = readF32(addOffset(angVelPtr, 0x04u));
    const f32 angZ = readF32(addOffset(angVelPtr, 0x08u));
    if (!std::isnan(angX) && !std::isnan(angY) && !std::isnan(angZ)) {
        const f32 angExp = -std::fmaf(readF32(addOffset(matEntry, 0x0cu)),
                                      readF32(addOffset(contactInfo, 0x3cu)), -oneConst);
        const f32 angPow = callF32(kFnPowf, angExp, torqueScale);
        botw::GuestLocal<std::array<u8, 12>> newAngBuf{};
        storeVec3(newAngBuf.ptr()->data(), angX * angPow, angY * angPow, angZ * angPow);
        callVoid(kFnSetAngularVelocity, body, newAngBuf.ptr()->data(), velEps);
    } else {
        callVoid(kFnSetAngularVelocity, body, guestPtr(kZeroVecAddr), velEps);
    }

    const f32 buoyScale = callF32(kFnGetBuoyancyScale, body);
    const f32 normalY = readF32(addOffset(contactInfo, 0x24u));
    f32 buoyMag =
        ((((buoyScale * dragCoeff) * submergedVol) * (forceScale * dampScale)) * normalY) * normalY;
    if (buoyMag > zeroConst) {
        if (shapeKind == 11) {
            buoyMag *= readGuestF32(kWaterKind11MultAddr);
        }
        botw::GuestLocal<std::array<u8, 12>> buoyImpBuf{};
        storeVec3(buoyImpBuf.ptr()->data(), readF32(addOffset(contactInfo, 0x20u)) * buoyMag,
                  normalY * buoyMag, readF32(addOffset(contactInfo, 0x28u)) * buoyMag);
        callVoid(kFnApplyPointImpulse, body, buoyImpBuf.ptr()->data(),
                 addOffset(contactInfo, 0x30u));
    }

    const f32 flowScale = callF32(kFnGetFlowScale, body);
    const f32 flowMass = callF32(kFnGetBodyMass, body);
    const f32 flowMag =
        ((((flowScale * flowMass) * dampScale) * readGuestF32(kWaterFlowForceScaleAddr)) *
         readF32(addOffset(contactInfo, 0x3cu))) *
        torqueScale;
    if (flowMag > zeroConst) {
        botw::GuestLocal<std::array<u8, 12>> flowImpBuf{};
        storeVec3(flowImpBuf.ptr()->data(), readF32(addOffset(contactInfo, 0x00u)) * flowMag,
                  readF32(addOffset(contactInfo, 0x04u)) * flowMag,
                  readF32(addOffset(contactInfo, 0x08u)) * flowMag);
        callVoid(kFnApplyPointImpulse, body, flowImpBuf.ptr()->data(), applyPosPtr);
    }

    if (readGuestU8(kWaterSyncFlagByteAddr) != 0u) {
        callVoid(kFnSyncMotionState, body);
    }
    return 1u;
#else
    (void)self;
    (void)contactInfo;
    (void)forceScale;
    (void)dampScale;
    (void)torqueScale;
    (void)depthScale;
    return 0u;
#endif
}

u32 evalWaterContact_034a6ffc(u8* self, const u8* contactRef, u8* outHit) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03490c40;

    u8* const contact = readPtr(readPtr(contactRef));
    u8* const bodyA = readPtr(addOffset(contact, 0x00u));
    u8* const bodyB = readPtr(addOffset(contact, 0x04u));

    if ((readU32(addOffset(bodyB, 0x50u)) & kBodyFlagSkipContact) != 0u) {
        return 0u;
    }

    const u32 matBits = readU32(addOffset(contact, 0x24u));
    const bool isMat9 = ((matBits >> 10u) & 0x1fu) == 9u;
    const u32 subType = (matBits >> 6u) & 0xfu;

    botw::GuestLocal<std::array<u8, 12>> posBuf{};
    u8* const posPtr = posBuf.ptr()->data();
    callVoid(kFnGetContactPoint, posPtr, contactRef, 0u);
    if (std::isnan(readF32(addOffset(posPtr, 0x00u))) ||
        std::isnan(readF32(addOffset(posPtr, 0x04u))) ||
        std::isnan(readF32(addOffset(posPtr, 0x08u)))) {
        return 0u;
    }

    u8* const contactCheck = readPtr(readPtr(contactRef));
    if (std::isnan(readF32(addOffset(contactCheck, 0x14u))) ||
        std::isnan(readF32(addOffset(contactCheck, 0x18u))) ||
        std::isnan(readF32(addOffset(contactCheck, 0x1cu)))) {
        return 0u;
    }

    const bool isBodyBKind5 = readU32(addOffset(bodyB, 0x7cu)) == 5u;
    const u32 lowMat = readU32(addOffset(contact, 0x24u)) & 0x3fu;
    writePtr(addOffset(outHit, 0x1cu), bodyB);

    callVoid(kFnGetContactPoint, posPtr, contactRef, 0u);
    copyRawU32(addOffset(outHit, 0x10u), addOffset(posPtr, 0x00u));
    copyRawU32(addOffset(outHit, 0x14u), addOffset(posPtr, 0x04u));
    copyRawU32(addOffset(outHit, 0x18u), addOffset(posPtr, 0x08u));

    u8* const contactCopy = readPtr(readPtr(contactRef));
    copyRawU32(addOffset(outHit, 0x20u), addOffset(contactCopy, 0x14u));
    copyRawU32(addOffset(outHit, 0x24u), addOffset(contactCopy, 0x18u));
    copyRawU32(addOffset(outHit, 0x28u), addOffset(contactCopy, 0x1cu));

    const s32 bodyAKind = callS32(kFnGetShapeKind, bodyA);
    if (bodyAKind == 8) {
        writeU8(addOffset(outHit, 0x0du), 4u);
    } else if (lowMat == 12u) {
        writeU8(addOffset(outHit, 0x0du), 1u);
    } else if (lowMat == 11u) {
        writeU8(addOffset(outHit, 0x0du), 2u);
    } else if (lowMat == 27u) {
        writeU8(addOffset(outHit, 0x0du), 3u);
    } else {
        writeU8(addOffset(outHit, 0x0du), 0u);
    }

    if (subType == readU32(addOffset(self, 0x1a4u))) {
        writeU8(addOffset(outHit, 0x0eu), 1u);
    } else if (subType == readU32(addOffset(self, 0x1a8u))) {
        writeU8(addOffset(outHit, 0x0eu), 2u);
    } else if (subType == readU32(addOffset(self, 0x1acu))) {
        writeU8(addOffset(outHit, 0x0eu), 3u);
    } else {
        writeU8(addOffset(outHit, 0x0eu), 0u);
    }

    writeU8(addOffset(outHit, 0x0cu), isMat9 ? 2u : 0u);

    const f32 halfConst = readGuestF32(kWaterHalfAddr);
    const f32 zeroConst = readGuestF32(kWaterZeroAddr);
    const f32 oneConst = readGuestF32(kWaterOneAddr);

    writeU8(addOffset(outHit, 0x0fu), 0u);
    writeF32(addOffset(outHit, 0x2cu), zeroConst);

    bool wroteVelocity = false;
    if (readGuestU8(kWaterDisableFlowByteAddr) == 0u &&
        (readU32(addOffset(bodyB, 0x50u)) & kBodyFlagSkipWaterFlow) == 0u &&
        callF32(kFnGetFlowScale, bodyB) != zeroConst) {
        if ((readU32(addOffset(bodyB, 0x50u)) & kBodyFlagSurfaceQuery) != 0u) {
            writeU8(addOffset(outHit, 0x0fu), 1u);
            u8* const waterMgr = readPtr(addOffset(readGuestPtr(kPhysicsWorldPtrAddr), 0x110u));
            botw::GuestLocal<std::array<u8, 12>> p1Buf{};
            botw::GuestLocal<std::array<u8, 12>> p2Buf{};
            callVoid(kFnGetContactPoint, p1Buf.ptr()->data(), contactRef, 0u);
            callVoid(kFnGetContactPoint, p2Buf.ptr()->data(), contactRef, 0u);

            botw::GuestLocal<std::array<u8, 8>> queryPosBuf{};
            copyRawU32(queryPosBuf.ptr()->data(), p1Buf.ptr()->data());
            copyRawU32(addOffset(queryPosBuf.ptr()->data(), 0x04u),
                       addOffset(p2Buf.ptr()->data(), 0x08u));

            botw::GuestLocal<std::array<u8, 8>> flowOutBuf{};
            u8* const flowOutPtr = flowOutBuf.ptr()->data();
            const s32 queryResult =
                callS32(kFnQueryWaterSurface, flowOutPtr, queryPosBuf.ptr()->data(), waterMgr);
            if ((queryResult == 2 || queryResult == 1) &&
                !std::isnan(readF32(addOffset(flowOutPtr, 0x00u))) &&
                !std::isnan(readF32(addOffset(flowOutPtr, 0x04u)))) {
                copyRawU32(addOffset(outHit, 0x00u), addOffset(flowOutPtr, 0x00u));
                writeF32(addOffset(outHit, 0x04u), zeroConst);
                copyRawU32(addOffset(outHit, 0x08u), addOffset(flowOutPtr, 0x04u));
                wroteVelocity = true;
            }
        } else if (readU32(addOffset(bodyA, 0x7cu)) == 0u) {
            if (readGuestU32(kWaterRttiGuardAAddr) == 0u) {
                writeGuestU32(kWaterRttiTypeAAddr, kWaterRttiNameAAddr);
                writeGuestU32(kWaterRttiGuardAAddr, 1u);
            }
            u8* castA = nullptr;
            if (vcallAt<u32>(bodyA, 0x0cu, 0x14u, guestPtr(kWaterRttiTypeAAddr)) != 0u) {
                castA = bodyA;
            }

            f32 flowSpeed = 0.0f;
            const s32 surfKind = callS32(kFnGetSurfaceKind, castA);
            if (surfKind == 2) {
                writeU8(addOffset(outHit, 0x0cu), 2u);
                flowSpeed = callF32(kFnGetFlowScale, castA);
                botw::GuestLocal<std::array<u8, 48>> mtxBuf{};
                u8* const mtxPtr = mtxBuf.ptr()->data();
                callVoid(kFnGetBodyTransform, castA, mtxPtr);
                copyRawU32(addOffset(outHit, 0x00u), addOffset(mtxPtr, 0x04u));
                copyRawU32(addOffset(outHit, 0x04u), addOffset(mtxPtr, 0x14u));
                copyRawU32(addOffset(outHit, 0x08u), addOffset(mtxPtr, 0x24u));
            } else {
                if (callS32(kFnGetSurfaceKind, castA) == 7) {
                    writeU8(addOffset(outHit, 0x0cu), 0u);
                    flowSpeed = callF32(kFnGetFlowScale, castA) * readF32(addOffset(outHit, 0x24u));
                } else {
                    if (callS32(kFnGetSurfaceKind, castA) == 8) {
                        writeU8(addOffset(outHit, 0x0cu), 1u);
                        if (readGuestU32(kWaterRttiGuardBAddr) == 0u) {
                            writeGuestU32(kWaterRttiGuardBAddr, 1u);
                            writeGuestU32(kWaterRttiTypeBAddr, kWaterRttiNameBAddr);
                        }
                        if (castA != nullptr && vcallAt<u32>(castA, 0x0cu, 0x14u,
                                                             guestPtr(kWaterRttiTypeBAddr)) != 0u) {
                            writeF32(addOffset(outHit, 0x2cu),
                                     callF32(kFnGetContactExtraFloat, castA));
                        } else {
                            writeF32(addOffset(outHit, 0x2cu), zeroConst);
                        }
                    }
                    flowSpeed = callF32(kFnGetFlowScale, castA) * readF32(addOffset(outHit, 0x24u));
                }

                botw::GuestLocal<std::array<u8, 48>> mtxBuf{};
                u8* const mtxPtr = mtxBuf.ptr()->data();
                callVoid(kFnGetBodyTransform, castA, mtxPtr);

                botw::GuestLocal<std::array<u8, 12>> axisXBuf{};
                u8* const axisXPtr = axisXBuf.ptr()->data();
                copyRawU32(addOffset(axisXPtr, 0x00u), addOffset(mtxPtr, 0x00u));
                copyRawU32(addOffset(axisXPtr, 0x04u), addOffset(mtxPtr, 0x10u));
                copyRawU32(addOffset(axisXPtr, 0x08u), addOffset(mtxPtr, 0x20u));

                callVoid(kFnVec3Cross, axisXPtr, addOffset(outHit, 0x20u), outHit);

                const f32 vx = readF32(addOffset(outHit, 0x00u));
                const f32 vy = readF32(addOffset(outHit, 0x04u));
                const f32 vz = readF32(addOffset(outHit, 0x08u));
                const f32 lenSq = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
                if (lenSq > zeroConst) {
                    const f32 inv =
                        invSqrtThreeHalf(lenSq, halfConst, readGuestF32(kWaterThreeAddr));
                    storeVec3(outHit, vx * inv, vy * inv, vz * inv);
                }

                const u32 subMode =
                    (readU32(addOffset(readPtr(readPtr(contactRef)), 0x24u)) >> 10u) & 0x1fu;
                if (subMode == 2u) {
                    // Preserve normalized cross direction.
                } else if (subMode == 3u) {
                    const f32 blend = readGuestF32(kWaterTangentBlendAddr);
                    const f32 col0X = readF32(addOffset(mtxPtr, 0x00u));
                    const f32 col0Y = readF32(addOffset(mtxPtr, 0x10u));
                    const f32 col0Z = readF32(addOffset(mtxPtr, 0x20u));
                    const f32 curX = readF32(addOffset(outHit, 0x00u));
                    const f32 curY = readF32(addOffset(outHit, 0x04u));
                    const f32 curZ = readF32(addOffset(outHit, 0x08u));
                    storeVec3(outHit, std::fmaf(col0X - curX, blend, curX),
                              std::fmaf(col0Y - curY, blend, curY),
                              std::fmaf(col0Z - curZ, blend, curZ));
                } else if (subMode == 4u) {
                    const f32 blend = readGuestF32(kWaterTangentBlendAddr);
                    const f32 negCol0X = -readF32(addOffset(mtxPtr, 0x00u));
                    const f32 negCol0Y = -readF32(addOffset(mtxPtr, 0x10u));
                    const f32 negCol0Z = -readF32(addOffset(mtxPtr, 0x20u));
                    const f32 curX = readF32(addOffset(outHit, 0x00u));
                    const f32 curY = readF32(addOffset(outHit, 0x04u));
                    const f32 curZ = readF32(addOffset(outHit, 0x08u));
                    storeVec3(outHit, std::fmaf(negCol0X - curX, blend, curX),
                              std::fmaf(negCol0Y - curY, blend, curY),
                              std::fmaf(negCol0Z - curZ, blend, curZ));
                } else {
                    storeVec3(outHit, zeroConst, zeroConst, zeroConst);
                }
            }

            const f32 contactScale = readGuestF32(kWaterContactScaleAddr);
            f32 finalScale = 0.0f;
            if (isBodyBKind5) {
                finalScale = (contactScale * flowSpeed) * halfConst;
            } else {
                auto* const rng = reinterpret_cast<sead::Random*>(readGuestPtr(kRandomMgrPtrAddr));
                const f32 randVal =
                    std::bit_cast<f32>((rng->getU32() >> 9u) | 0x3f800000u) - oneConst;
                finalScale = (randVal * contactScale) * flowSpeed;
            }
            storeVec3(outHit, readF32(addOffset(outHit, 0x00u)) * finalScale,
                      readF32(addOffset(outHit, 0x04u)) * finalScale,
                      readF32(addOffset(outHit, 0x08u)) * finalScale);
            wroteVelocity = true;
        }
    }

    if (!wroteVelocity) {
        writeF32(addOffset(outHit, 0x08u), zeroConst);
        writeF32(addOffset(outHit, 0x00u), zeroConst);
        writeF32(addOffset(outHit, 0x04u), zeroConst);
    }

    writeF32(addOffset(outHit, 0x3cu), isMat9 ? halfConst : oneConst);

    if (isBodyBKind5) {
        if (readGuestU32(kWaterRttiGuardCAddr) == 0u) {
            writeGuestU32(kWaterRttiTypeCAddr, kWaterRttiNameAAddr);
            writeGuestU32(kWaterRttiGuardCAddr, 1u);
        }
        u8* castB = nullptr;
        if (bodyB != nullptr &&
            vcallAt<u32>(bodyB, 0x0cu, 0x14u, guestPtr(kWaterRttiTypeCAddr)) != 0u) {
            castB = bodyB;
        }
        callVoid(kFnReportHitResult, castB, outHit);
    }

    return 1u;
#else
    (void)self;
    (void)contactRef;
    (void)outHit;
    return 0u;
#endif
}

void syncRigidBodyState_034860e0(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03490c40;

    u8* const state = readPtr(addOffset(self, 0x5cu));
    std::array<u8, 0x40> savedTransform{};
    std::memcpy(savedTransform.data(), addOffset(state, 0xf0u), savedTransform.size());

    std::array<u8, 0x60> savedProps{};
    std::memcpy(savedProps.data(), addOffset(state, 0x130u), savedProps.size());

    std::array<u8, 0x20> savedTail{};
    std::memcpy(savedTail.data(), addOffset(state, 0x1b0u), savedTail.size());

    const u32 scalar190 = readU32(addOffset(state, 0x190u));
    const u16 half194 = readU16(addOffset(state, 0x194u));
    const u16 half196 = readU16(addOffset(state, 0x196u));
    const u16 half198 = readU16(addOffset(state, 0x198u));
    const u8 byte19a = readU8(addOffset(state, 0x19au));
    const u8 byte19b = readU8(addOffset(state, 0x19bu));
    const u8 byte19c = readU8(addOffset(state, 0x19cu));

    const u8 metaByte = readU8(addOffset(state, 0xe9u));
    const u16 metaHalfA = readU16(addOffset(state, 0xeau));
    const u16 metaHalfB = readU16(addOffset(state, 0xecu));

    const f32 invMassCheck = readF32(addOffset(state, 0x14cu));
    const f32 massAddend = readF32(addOffset(state, 0x13cu));

    const u32 syncFlags = readU32(addOffset(self, 0x54u));
    if ((syncFlags & kSyncFlagCommitA) != 0u) {
        botw::GuestLocal<std::array<u8, 16>> vecABuf{};
        botw::GuestLocal<std::array<u8, 16>> vecBBuf{};
        std::memcpy(vecABuf.ptr()->data(), addOffset(state, 0x120u), 16u);
        std::memcpy(vecBBuf.ptr()->data(), addOffset(state, 0x160u), 16u);

        u8* motion = addOffset(state, 0xe0u);
        if (motion != nullptr) {
            motion =
                callPtr(kFnCommitTransformA, motion, vecABuf.ptr()->data(), vecBBuf.ptr()->data());
        }

        std::memcpy(addOffset(motion, 0x10u), savedTransform.data(), savedTransform.size());
        std::memcpy(addOffset(motion, 0x50u), savedProps.data(), savedProps.size());
        writeU32(addOffset(motion, 0xb0u), scalar190);
        writeU16(addOffset(motion, 0xb4u), half194);
        writeU16(addOffset(motion, 0xb6u), half196);
        writeU16(addOffset(motion, 0xb8u), half198);
        writeU8(addOffset(motion, 0xbau), byte19a);
        writeU8(addOffset(motion, 0xbbu), byte19b);
        writeU8(addOffset(motion, 0xbcu), byte19c);

        writeU32(addOffset(readPtr(addOffset(self, 0x5cu)), 0xa0u), 0u);
        writeU8(addOffset(readPtr(addOffset(self, 0x5cu)), 0x2au), 0u);
        atomicAndBeU32(addOffset(self, 0x54u), ~kSyncFlagCommitA);

        writeU8(addOffset(motion, 0x09u), metaByte);
        writeU16(addOffset(motion, 0x0au), metaHalfA);
        writeU16(addOffset(motion, 0x0cu), metaHalfB);

        if (invMassCheck != readGuestF32(kAlignZeroAddr)) {
            u8* const linkState = readPtr(addOffset(self, 0x5cu));
            u8* const linkObj = readPtr(addOffset(linkState, 0x08u));
            f32 scaleVal = 0.0f;
            if (linkObj != nullptr) {
                scaleVal = callF32(kFnComputeLinkScale, linkObj);
            } else {
                scaleVal = invRecip(invMassCheck, readGuestF32(kAlignOneAddr)) + massAddend;
            }
            botw::GuestLocal<std::array<u8, 8>> scaleBuf{};
            writeF32(scaleBuf.ptr()->data(), scaleVal);
            writeF32(addOffset(scaleBuf.ptr()->data(), 0x04u), scaleVal);
            callVoid(kFnApplyInverseScale, scaleBuf.ptr()->data(), addOffset(motion, 0x10u));
        }
    } else if ((syncFlags & kSyncFlagCommitB) != 0u) {
        botw::GuestLocal<std::array<u8, 16>> vecABuf{};
        botw::GuestLocal<std::array<u8, 16>> vecBBuf{};
        std::memcpy(vecABuf.ptr()->data(), addOffset(state, 0x120u), 16u);
        std::memcpy(vecBBuf.ptr()->data(), addOffset(state, 0x160u), 16u);

        u8* motion = addOffset(state, 0xe0u);
        if (motion != nullptr) {
            motion =
                callPtr(kFnCommitTransformB, motion, vecABuf.ptr()->data(), vecBBuf.ptr()->data());
        }

        std::memcpy(addOffset(motion, 0x10u), savedTransform.data(), savedTransform.size());
        std::memcpy(addOffset(motion, 0x50u), savedProps.data(), savedProps.size());
        std::memcpy(addOffset(motion, 0xd0u), savedTail.data(), savedTail.size());
        writeU32(addOffset(motion, 0xb0u), scalar190);
        writeU16(addOffset(motion, 0xb4u), half194);
        writeU16(addOffset(motion, 0xb6u), half196);
        writeU16(addOffset(motion, 0xb8u), half198);
        writeU8(addOffset(motion, 0xbau), byte19a);
        writeU8(addOffset(motion, 0xbbu), byte19b);
        writeU8(addOffset(motion, 0xbcu), byte19c);

        writeU32(addOffset(readPtr(addOffset(self, 0x5cu)), 0xa0u), 0u);
        writeU8(addOffset(motion, 0x09u), metaByte);
        writeU16(addOffset(motion, 0x0au), metaHalfA);
        writeU16(addOffset(motion, 0x0cu), metaHalfB);

        const u32 bodyStateFlags = readU32(addOffset(self, 0x50u));
        u8* const stateAfter = readPtr(addOffset(self, 0x5cu));
        if ((bodyStateFlags & kBodyStateBitActive) != 0u) {
            const u8 modeByte =
                (readU32(addOffset(self, 0x50u)) & kBodyStateBitAltMode) != 0u ? 4u : 9u;
            writeU8(addOffset(stateAfter, 0x2au), modeByte);
        } else {
            writeU8(addOffset(stateAfter, 0x2au), 9u);
        }
        atomicAndBeU32(addOffset(self, 0x54u), ~kSyncFlagCommitB);
    } else if ((syncFlags & kSyncFlagReset) != 0u) {
        u8* const target = callPtr(kFnGetMotionTarget, self);
        callVoid(kFnResetTargetState, target);
        const u8 modeByte =
            (readU32(addOffset(self, 0x50u)) & kBodyStateBitAltMode) != 0u ? 6u : 3u;
        writeU8(addOffset(readPtr(addOffset(self, 0x5cu)), 0x2au), modeByte);
        atomicAndBeU32(addOffset(self, 0x54u), ~kSyncFlagReset);
    }

    u8* const stateEnd = readPtr(addOffset(self, 0x5cu));
    writePtr(addOffset(stateEnd, 0x18u), addOffset(stateEnd, 0xf0u));

    u8* const stateForListener = readPtr(addOffset(self, 0x5cu));
    u8* const listener = readPtr(addOffset(stateForListener, 0x10u));
    if (listener != nullptr) {
        botw::GuestLocal<std::array<u8, 0x14>> scratchBuf{};
        callVoid(kFnNotifyStateListener, stateForListener, listener, scratchBuf.ptr()->data());
    }

    u8* const stateForMeta = readPtr(addOffset(self, 0x5cu));
    u8* const linkObj = readPtr(addOffset(stateForMeta, 0x08u));
    if (linkObj != nullptr) {
        const u8 linkByte = readU8(addOffset(stateForMeta, 0xe9u));
        const u8 objFlag = readU8(addOffset(linkObj, 0x32fu));
        u8 srcA = readU8(addOffset(linkObj, 0x32du));
        u8 srcB = readU8(addOffset(linkObj, 0x32eu));
        if ((objFlag & 3u) < (linkByte & 3u)) {
            srcA = static_cast<u8>(~srcA);
        }
        if (objFlag < linkByte) {
            srcB = static_cast<u8>(~srcB);
        }
        const u16 oldA = readU16(addOffset(stateForMeta, 0xeau));
        const u16 oldB = readU16(addOffset(stateForMeta, 0xecu));
        writeU16(addOffset(stateForMeta, 0xecu),
                 static_cast<u16>((oldB & 0x3fffu) | ((static_cast<u32>(srcB) & 3u) << 14u)));
        writeU16(addOffset(stateForMeta, 0xeau),
                 static_cast<u16>((oldA & 0x3fffu) | ((static_cast<u32>(srcA) & 3u) << 14u)));
    }
#else
    (void)self;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03489a80, &ksys::alignBodyToTransform_03489a80);
BOTW_EXPORT(0x0348b00c, &ksys::calcAlignVelocities_0348b00c);
BOTW_EXPORT(0x034a7bd0, &ksys::applyBuoyancyForces_034a7bd0);
BOTW_EXPORT(0x034a6ffc, &ksys::evalWaterContact_034a6ffc);
BOTW_EXPORT(0x034860e0, &ksys::syncRigidBodyState_034860e0);
