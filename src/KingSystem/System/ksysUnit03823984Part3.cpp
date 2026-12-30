#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_03823984p3 {

constexpr u32 kEmptyCharAddr = 0x10263a00u;
constexpr u32 kSafeStringVtblAddr = 0x10263910u;
constexpr u32 kBufferedSafeStringVtblAddr = 0x10263950u;
constexpr u32 kFixedSafeString128VtblAddr = 0x10321174u;
constexpr u32 kRagdollDriverVtblAddr = 0x103211acu;
constexpr u32 kAnimBindingVtblAddr = 0x103ef200u;

constexpr u32 kRagdollFmtSlotNullAddr = 0x10321280u;
constexpr u32 kRagdollFmtMeshCountAddr = 0x10321248u;

constexpr u32 kRagdollDefaultFloatAAddr = 0x10321038u;
constexpr u32 kRagdollZeroFloatAddr = 0x10321244u;
constexpr u32 kRagdollDriverInitWAddr = 0x103212a4u;
constexpr u32 kRagdollDriverParamAddr = 0x103212a8u;

constexpr u32 kOneFloatAddr = 0x10321b58u;
constexpr u32 kZeroFloatAddr = 0x10321d80u;
constexpr u32 kHalfFloatAddr = 0x10321d8cu;
constexpr u32 kThreeFloatAddr = 0x10321d90u;
constexpr u32 kValidMatrixEpsAddr = 0x10321da0u;
constexpr u32 kNegOneFloatAddr = 0x10321dacu;
constexpr u32 kConstraintOneAddr = 0x103222fcu;
constexpr u32 kConstraintZeroAddr = 0x10322300u;

constexpr u32 kTlsRouterKeyAddr = 0x1045cc14u;
constexpr u32 kHeapMgrInstanceAddr = 0x1046c8b0u;
constexpr u32 kRagdollGlobalMgrAddr = 0x1047c3d8u;
constexpr u32 kRigBlendModelSpaceFlagAddr = 0x1047c437u;
constexpr u32 kIdentityMtx34Addr = 0x10549864u;
constexpr u32 kDefaultScaleVecAddr = 0x10549e00u;
constexpr u32 kHkMemoryRouterAddr = 0x105baf54u;
constexpr u32 kHkOnePairAddr = 0x105bb120u;
constexpr u32 kHkHalfPairAddr = 0x105bb210u;
constexpr u32 kHkIdentityTransformAddr = 0x105bb2c0u;

constexpr u32 kFnIsMatrixZero = 0x0203d564u;
constexpr u32 kFnQuatMul = 0x020aeda8u;
constexpr u32 kFnComposeMatrix34 = 0x02613198u;
constexpr u32 kFnAllocDefault = 0x0308e578u;
constexpr u32 kFnAllocAligned = 0x0308e5a0u;
constexpr u32 kFnGetCurrentHeap = 0x030aa1acu;
constexpr u32 kFnFormatSafeString = 0x030b0e10u;
constexpr u32 kFnAssureTermination = 0x030b0fbcu;
constexpr u32 kFnGetBodyMatrix = 0x03488a84u;
constexpr u32 kFnRegisterRagdollEntry = 0x0380088cu;
constexpr u32 kFnFindRagdollParam = 0x0380a934u;
constexpr u32 kFnCheckRagdollRes = 0x0380b520u;
constexpr u32 kFnMtx34ToQsTransform = 0x0380ea50u;
constexpr u32 kFnEulerToQuat = 0x0381ed28u;
constexpr u32 kFnGetPoseFromHolder = 0x03822430u;
constexpr u32 kFnSetBoneWorldTransform = 0x03822438u;
constexpr u32 kFnGetBoneWorldTransform = 0x0382282cu;
constexpr u32 kFnSetBoneLocalTransform = 0x03822b28u;
constexpr u32 kFnGetBoneLocalTransform = 0x03822fecu;
constexpr u32 kFnSetStageFlag = 0x0394b4e8u;
constexpr u32 kFnInitStageHeap = 0x0394b62cu;
constexpr u32 kFnConstructRenderStage = 0x0394b8e0u;
constexpr u32 kFnConstructRagdollAux = 0x0394c1a0u;
constexpr u32 kFnInitRagdollAux = 0x0394c4e8u;
constexpr u32 kFnBuildRagdollBindingCtx = 0x0394cf04u;
constexpr u32 kFnVec3Cross = 0x03c6fc8cu;
constexpr u32 kFnCreateRagdollInstance = 0x03ce277cu;
constexpr u32 kFnInitRagdollParam = 0x03ce2a90u;
constexpr u32 kFnSetInstanceMode = 0x03ce3608u;
constexpr u32 kFnBindAnimToInstance = 0x03ce3aecu;
constexpr u32 kFnFinalizeBindingCtx = 0x03ce55d0u;
constexpr u32 kFnCreateDriverTarget = 0x03ceab68u;
constexpr u32 kFnFinalizeAnimBinding = 0x03ceaf34u;
constexpr u32 kFnInitMeshPart = 0x03cebcb0u;
constexpr u32 kFnCreateRagdollGroup = 0x03cee464u;
constexpr u32 kFnAddInstanceToGroup = 0x03ceeb28u;
constexpr u32 kFnFinalizeRagdollGroup = 0x03cef608u;
constexpr u32 kFnInitGroupConfig = 0x03cef838u;
constexpr u32 kFnFindSkeletonByName = 0x03e5f8d0u;
constexpr u32 kFnGetSkeletonTypeAddr = 0x03e5fad4u;
constexpr u32 kFnSyncBoneModelSpace = 0x03e60e74u;
constexpr u32 kFnGetSyncedLocalPose = 0x03e610e4u;
constexpr u32 kFnSyncPoseModelSpace = 0x03e6165cu;
constexpr u32 kFnGetSyncedModelPose = 0x03e61874u;
constexpr u32 kFnAccessLocalPose = 0x03e61a90u;
constexpr u32 kFnAccessModelPose = 0x03e61b64u;
constexpr u32 kFnSetToReferencePose = 0x03e61c38u;
constexpr u32 kFnSampleRigModelSpace = 0x03f71bbcu;
constexpr u32 kFnHkArrayReserve = 0x03f7657cu;
constexpr u32 kFnReadFieldZeroU32 = 0x03f787e0u;
constexpr u32 kFnTempAllocSlow = 0x03f8aca4u;
constexpr u32 kFnTempFreeSlow = 0x03f8b108u;
constexpr u32 kFnQsToMatrix4 = 0x03f95c3cu;
constexpr u32 kFnIsValidMatrix3x4 = 0x03f95d4cu;
constexpr u32 kFnInitDriverMember = 0x03f9c0b0u;
constexpr u32 kFnAssignTaggedStringPtr = 0x03f9c2c4u;
constexpr u32 kFnRotateInvQuat = 0x03fa2facu;
constexpr u32 kFnDCZeroRange = 0x04004e68u;
constexpr u32 kFnTlsGetAddr = 0x04005288u;
constexpr u32 kFnGetBindingTypeAddr = 0x041c63dcu;
constexpr u32 kFnFindTypedContainer = 0x041cf084u;
constexpr u32 kFnZeroMemory = 0x04211384u;

constexpr u32 kHkDontDeallocate = 0x80000000u;
constexpr u32 kHkCapMask = 0x3fffffffu;
constexpr u32 kHkRefCountInit = 0xffff0001u;

inline u32 toGuestAddr(const void* ptr) { return ptr != nullptr ? botw::host_to_guest(ptr) : 0u; }

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addGuestOffsetConst(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 readGuestU8(u32 addr) { return *botw::guest_to_host<u8>(addr); }

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline u8 readU8(const u8* ptr) { return *ptr; }

inline s16 readS16(const u8* ptr) {
    return static_cast<s16>(*reinterpret_cast<const botw::be<s16>*>(ptr));
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const botw::gptr<u8>*>(ptr));
}

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writeS32(u8* ptr, s32 value) { writeU32(ptr, static_cast<u32>(value)); }

inline void writeF32(u8* ptr, f32 value) { *reinterpret_cast<botw::be<f32>*>(ptr) = value; }

inline void writePtr(u8* ptr, const void* value) { writeU32(ptr, toGuestAddr(value)); }

inline void copyRawU32(u8* dst, const u8* src) { writeU32(dst, readU32(src)); }

inline void copyRawWords(u8* dst, const u8* src, u32 wordCount) {
    for (u32 idx = 0u; idx < wordCount; ++idx) {
        copyRawU32(addGuestOffset(dst, idx * 4u), addGuestOffsetConst(src, idx * 4u));
    }
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename R, typename... Args>
inline R vcallAt(u8* obj, u32 vptrOffset, u32 slotOffset, Args&&... args) {
    const u32 vtblAddr = readU32(addGuestOffsetConst(obj, vptrOffset));
    const u32 fnAddr = readGuestU32(vtblAddr + slotOffset);
    return botw::abi::call<R>(fnAddr, obj, std::forward<Args>(args)...);
}

inline u8* getBufferElem(const u8* bufHeader, u32 index, u32 stride) {
    const u32 count = readU32(bufHeader);
    u8* const data = readPtr(addGuestOffsetConst(bufHeader, 0x04u));
    return index < count ? addGuestOffset(data, index * stride) : data;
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

inline f32 invSqrtOneHalf(f32 value, f32 oneConst, f32 halfConst) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estF = static_cast<f32>(est);
    const f32 estSq = estF * estF;
    const f32 refine = -std::fmaf(value, estSq, -oneConst);
    const f32 halfEst = estF * halfConst;
    return std::fmaf(refine, halfEst, estF);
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

inline std::array<f32, 4> readVec4(const u8* ptr) {
    return {
        readF32(addGuestOffsetConst(ptr, 0x00u)),
        readF32(addGuestOffsetConst(ptr, 0x04u)),
        readF32(addGuestOffsetConst(ptr, 0x08u)),
        readF32(addGuestOffsetConst(ptr, 0x0cu)),
    };
}

inline void writeVec4(u8* ptr, const std::array<f32, 4>& vec) {
    writeF32(addGuestOffset(ptr, 0x00u), vec[0]);
    writeF32(addGuestOffset(ptr, 0x04u), vec[1]);
    writeF32(addGuestOffset(ptr, 0x08u), vec[2]);
    writeF32(addGuestOffset(ptr, 0x0cu), vec[3]);
}

inline f32 dotVec3PsOrder(const u8* lhs, const u8* rhs) {
    const f32 lx = readF32(addGuestOffsetConst(lhs, 0x00u));
    const f32 ly = readF32(addGuestOffsetConst(lhs, 0x04u));
    const f32 lz = readF32(addGuestOffsetConst(lhs, 0x08u));
    const f32 rx = readF32(addGuestOffsetConst(rhs, 0x00u));
    const f32 ry = readF32(addGuestOffsetConst(rhs, 0x04u));
    const f32 rz = readF32(addGuestOffsetConst(rhs, 0x08u));
    const f32 dotXY = (lx * rx) + (ly * ry);
    return std::fmaf(lz, rz, dotXY);
}

inline void normalizeVec3Yxz(u8* vec, f32 zeroConst, f32 threeConst, f32 halfConst) {
    const f32 x = readF32(addGuestOffsetConst(vec, 0x00u));
    const f32 y = readF32(addGuestOffsetConst(vec, 0x04u));
    const f32 z = readF32(addGuestOffsetConst(vec, 0x08u));
    const f32 lenSq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (lenSq > zeroConst) {
        const f32 inv = invSqrt(lenSq, threeConst, halfConst);
        writeF32(addGuestOffset(vec, 0x00u), x * inv);
        writeF32(addGuestOffset(vec, 0x04u), y * inv);
        writeF32(addGuestOffset(vec, 0x08u), z * inv);
    }
}

inline std::array<f32, 4> hkRotateByQuat(const std::array<f32, 4>& quat,
                                         const std::array<f32, 4>& vec, f32 halfConst) {
    const f32 qx = quat[0];
    const f32 qy = quat[1];
    const f32 qz = quat[2];
    const f32 qw = quat[3];
    const f32 vx = vec[0];
    const f32 vy = vec[1];
    const f32 vz = vec[2];
    const f32 vw = vec[3];

    const f32 diag = (qw * qw) - halfConst;
    const f32 dot = std::fmaf(qz, vz, qx * vx) + (qy * vy);
    const f32 crossX = negF32Bits((vy * qz) - (qy * vz));
    const f32 crossY = (vx * qz) - (qx * vz);
    const f32 crossZ = (qx * vy) - (qy * vx);
    const f32 yxTerm = qy * vx;
    const f32 crossW = yxTerm - yxTerm;

    const f32 rx = std::fmaf(crossX, qw, std::fmaf(qx, dot, vx * diag));
    const f32 ry = std::fmaf(crossY, qw, std::fmaf(qy, dot, vy * diag));
    const f32 rz = std::fmaf(crossZ, qw, std::fmaf(qz, dot, vz * diag));
    const f32 rw = std::fmaf(crossW, qw, std::fmaf(qw, dot, vw * diag));
    return {rx + rx, ry + ry, rz + rz, rw + rw};
}

inline std::array<f32, 4> hkQuatMul(const std::array<f32, 4>& lhs, const std::array<f32, 4>& rhs) {
    const f32 lx = lhs[0];
    const f32 ly = lhs[1];
    const f32 lz = lhs[2];
    const f32 lw = lhs[3];
    const f32 rx = rhs[0];
    const f32 ry = rhs[1];
    const f32 rz = rhs[2];
    const f32 rw = rhs[3];

    const f32 crossX = negF32Bits((ry * lz) - (ly * rz));
    const f32 crossY = (rx * lz) - (lx * rz);
    const f32 crossZ = (lx * ry) - (ly * rx);
    const f32 dot = std::fmaf(lz, rz, lx * rx) + (ly * ry);

    const f32 outX = std::fmaf(lx, rw, std::fmaf(rx, lw, crossX));
    const f32 outY = std::fmaf(ly, rw, std::fmaf(ry, lw, crossY));
    const f32 outZ = std::fmaf(lz, rw, std::fmaf(rz, lw, crossZ));
    const f32 outW = (lw * rw) - dot;
    return {outX, outY, outZ, outW};
}

inline void hkQsSetMulInverseMul(u8* dst, const u8* lhs, const u8* rhs, f32 oneConst,
                                 f32 zeroConst) {
    const f32 hkHalf = readGuestF32(kHkHalfPairAddr);
    botw::GuestLocal<std::array<u8, 16>> rotatedInvT;
    callVoid(kFnRotateInvQuat, rotatedInvT.ptr()->data(), addGuestOffsetConst(lhs, 0x10u), lhs);

    const std::array<f32, 4> rotNegT = readVec4(rotatedInvT.ptr()->data());
    const std::array<f32, 4> invT = {
        negF32Bits(rotNegT[0]),
        negF32Bits(rotNegT[1]),
        negF32Bits(rotNegT[2]),
        negF32Bits(rotNegT[3]),
    };

    const std::array<f32, 4> lhsQ = readVec4(addGuestOffsetConst(lhs, 0x10u));
    const std::array<f32, 4> invQ = {
        negF32Bits(lhsQ[0]),
        negF32Bits(lhsQ[1]),
        negF32Bits(lhsQ[2]),
        lhsQ[3],
    };

    const std::array<f32, 4> lhsS = readVec4(addGuestOffsetConst(lhs, 0x20u));
    const std::array<f32, 4> invS = {
        reciprocalSingle(lhsS[0], oneConst),
        reciprocalSingle(lhsS[1], oneConst),
        reciprocalSingle(lhsS[2], oneConst),
        zeroConst,
    };

    const std::array<f32, 4> rhsT = readVec4(addGuestOffsetConst(rhs, 0x00u));
    const std::array<f32, 4> rhsQ = readVec4(addGuestOffsetConst(rhs, 0x10u));
    const std::array<f32, 4> rhsS = readVec4(addGuestOffsetConst(rhs, 0x20u));

    const std::array<f32, 4> rotRhsT = hkRotateByQuat(invQ, rhsT, hkHalf);
    const std::array<f32, 4> outT = {
        invT[0] + rotRhsT[0],
        invT[1] + rotRhsT[1],
        invT[2] + rotRhsT[2],
        invT[3] + rotRhsT[3],
    };
    const std::array<f32, 4> outQ = hkQuatMul(invQ, rhsQ);
    const std::array<f32, 4> outS = {
        invS[0] * rhsS[0],
        invS[1] * rhsS[1],
        invS[2] * rhsS[2],
        invS[3] * rhsS[3],
    };

    writeVec4(addGuestOffset(dst, 0x00u), outT);
    writeVec4(addGuestOffset(dst, 0x10u), outQ);
    writeVec4(addGuestOffset(dst, 0x20u), outS);
}

inline void hkQsSetMulMulInverse(u8* dst, const u8* lhs, const u8* rhs, f32 oneConst,
                                 f32 zeroConst) {
    const f32 hkHalf = readGuestF32(kHkHalfPairAddr);
    botw::GuestLocal<std::array<u8, 16>> rotatedInvT;
    callVoid(kFnRotateInvQuat, rotatedInvT.ptr()->data(), addGuestOffsetConst(rhs, 0x10u), rhs);

    const std::array<f32, 4> rotNegT = readVec4(rotatedInvT.ptr()->data());
    const std::array<f32, 4> invT = {
        negF32Bits(rotNegT[0]),
        negF32Bits(rotNegT[1]),
        negF32Bits(rotNegT[2]),
        negF32Bits(rotNegT[3]),
    };

    const std::array<f32, 4> rhsQ = readVec4(addGuestOffsetConst(rhs, 0x10u));
    const std::array<f32, 4> invQ = {
        negF32Bits(rhsQ[0]),
        negF32Bits(rhsQ[1]),
        negF32Bits(rhsQ[2]),
        rhsQ[3],
    };

    const std::array<f32, 4> rhsS = readVec4(addGuestOffsetConst(rhs, 0x20u));
    const std::array<f32, 4> invS = {
        reciprocalSingle(rhsS[0], oneConst),
        reciprocalSingle(rhsS[1], oneConst),
        reciprocalSingle(rhsS[2], oneConst),
        zeroConst,
    };

    const std::array<f32, 4> lhsT = readVec4(addGuestOffsetConst(lhs, 0x00u));
    const std::array<f32, 4> lhsQ = readVec4(addGuestOffsetConst(lhs, 0x10u));
    const std::array<f32, 4> lhsS = readVec4(addGuestOffsetConst(lhs, 0x20u));

    const std::array<f32, 4> rotInvT = hkRotateByQuat(lhsQ, invT, hkHalf);
    const std::array<f32, 4> outT = {
        lhsT[0] + rotInvT[0],
        lhsT[1] + rotInvT[1],
        lhsT[2] + rotInvT[2],
        lhsT[3] + rotInvT[3],
    };
    const std::array<f32, 4> outQ = hkQuatMul(lhsQ, invQ);
    const std::array<f32, 4> outS = {
        lhsS[0] * invS[0],
        lhsS[1] * invS[1],
        lhsS[2] * invS[2],
        lhsS[3] * invS[3],
    };

    writeVec4(addGuestOffset(dst, 0x00u), outT);
    writeVec4(addGuestOffset(dst, 0x10u), outQ);
    writeVec4(addGuestOffset(dst, 0x20u), outS);
}

inline void hkQsSetMul(u8* dst, const u8* lhs, const u8* rhs) {
    const f32 hkHalf = readGuestF32(kHkHalfPairAddr);
    const std::array<f32, 4> lhsT = readVec4(addGuestOffsetConst(lhs, 0x00u));
    const std::array<f32, 4> lhsQ = readVec4(addGuestOffsetConst(lhs, 0x10u));
    const std::array<f32, 4> lhsS = readVec4(addGuestOffsetConst(lhs, 0x20u));

    const std::array<f32, 4> rhsT = readVec4(addGuestOffsetConst(rhs, 0x00u));
    const std::array<f32, 4> rhsQ = readVec4(addGuestOffsetConst(rhs, 0x10u));
    const std::array<f32, 4> rhsS = readVec4(addGuestOffsetConst(rhs, 0x20u));

    const std::array<f32, 4> rotRhsT = hkRotateByQuat(lhsQ, rhsT, hkHalf);
    const std::array<f32, 4> outT = {
        lhsT[0] + rotRhsT[0],
        lhsT[1] + rotRhsT[1],
        lhsT[2] + rotRhsT[2],
        lhsT[3] + rotRhsT[3],
    };
    const std::array<f32, 4> outQ = hkQuatMul(lhsQ, rhsQ);
    const std::array<f32, 4> outS = {
        lhsS[0] * rhsS[0],
        lhsS[1] * rhsS[1],
        lhsS[2] * rhsS[2],
        lhsS[3] * rhsS[3],
    };

    writeVec4(addGuestOffset(dst, 0x00u), outT);
    writeVec4(addGuestOffset(dst, 0x10u), outQ);
    writeVec4(addGuestOffset(dst, 0x20u), outS);
}

inline void hkQsBlend(u8* dst, const u8* fromQs, const u8* toQs, f32 weight, f32 oneConst,
                      f32 negOneConst, f32 halfConst, f32 onePair) {
    const std::array<f32, 4> fromT = readVec4(addGuestOffsetConst(fromQs, 0x00u));
    const std::array<f32, 4> fromQ = readVec4(addGuestOffsetConst(fromQs, 0x10u));
    const std::array<f32, 4> fromS = readVec4(addGuestOffsetConst(fromQs, 0x20u));

    const std::array<f32, 4> toT = readVec4(addGuestOffsetConst(toQs, 0x00u));
    const std::array<f32, 4> toQ = readVec4(addGuestOffsetConst(toQs, 0x10u));
    const std::array<f32, 4> toS = readVec4(addGuestOffsetConst(toQs, 0x20u));

    const std::array<f32, 4> outS = {
        std::fmaf(toS[0] - fromS[0], weight, fromS[0]),
        std::fmaf(toS[1] - fromS[1], weight, fromS[1]),
        std::fmaf(toS[2] - fromS[2], weight, fromS[2]),
        std::fmaf(toS[3] - fromS[3], weight, fromS[3]),
    };
    const std::array<f32, 4> outT = {
        std::fmaf(toT[0] - fromT[0], weight, fromT[0]),
        std::fmaf(toT[1] - fromT[1], weight, fromT[1]),
        std::fmaf(toT[2] - fromT[2], weight, fromT[2]),
        std::fmaf(toT[3] - fromT[3], weight, fromT[3]),
    };

    const f32 dotX = fromQ[0] * toQ[0];
    const f32 dotY = fromQ[1] * toQ[1];
    const f32 dotXZ = std::fmaf(fromQ[2], toQ[2], dotX);
    const f32 dotYW = std::fmaf(fromQ[3], toQ[3], dotY);
    const f32 dot = dotXZ + dotYW;
    const f32 signFlip = dot >= 0.0f ? negOneConst : oneConst;
    const f32 toWeight = signFlip >= 0.0f ? negF32Bits(weight) : weight;
    const f32 fromWeight = onePair - weight;

    const f32 qx = std::fmaf(fromQ[0], fromWeight, toQ[0] * toWeight);
    const f32 qy = std::fmaf(fromQ[1], fromWeight, toQ[1] * toWeight);
    const f32 qz = std::fmaf(fromQ[2], fromWeight, toQ[2] * toWeight);
    const f32 qw = std::fmaf(fromQ[3], fromWeight, toQ[3] * toWeight);

    const f32 lenXZ = std::fmaf(qz, qz, qx * qx);
    const f32 lenYW = std::fmaf(qw, qw, qy * qy);
    const f32 inv = invSqrtOneHalf(lenXZ + lenYW, oneConst, halfConst);

    writeVec4(addGuestOffset(dst, 0x20u), outS);
    writeVec4(addGuestOffset(dst, 0x00u), outT);
    writeVec4(addGuestOffset(dst, 0x10u), {qx * inv, qy * inv, qz * inv, qw * inv});
}

inline void hkArrayEnsureCap(u8* arr, s32 needed, u32 elemSize) {
    const s32 cap = static_cast<s32>(readU32(addGuestOffsetConst(arr, 0x08u)) & kHkCapMask);
    if (cap < needed) {
        const s32 doubled = cap << 1;
        const s32 newCap = needed > doubled ? needed : doubled;
        callVoid(kFnHkArrayReserve, guestPtr(kHkMemoryRouterAddr), arr, newCap, elemSize);
    }
}

inline void hkArrayDestroy(u8* arr, u32 elemSize) {
    const u32 capAndFlags = readU32(addGuestOffsetConst(arr, 0x08u));
    writeU32(addGuestOffset(arr, 0x04u), 0u);
    if ((capAndFlags & kHkDontDeallocate) == 0u) {
        const u32 cap = capAndFlags & kHkCapMask;
        vcallAt<void>(guestPtr(kHkMemoryRouterAddr), 0x00u, 0x2cu, readPtr(arr), cap * elemSize);
    }
    writeU32(addGuestOffset(arr, 0x08u), kHkDontDeallocate);
    writeU32(addGuestOffset(arr, 0x00u), 0u);
}

inline u8* allocFromHeapOrCurrent(u8* heap, u32 size) {
    u8* allocHeap = heap;
    if (allocHeap == nullptr) {
        allocHeap = callPtr(kFnGetCurrentHeap, readGuestPtr(kHeapMgrInstanceAddr));
    }
    return vcallAt<u8*>(allocHeap, 0x0cu, 0x34u, size, 4u);
}

inline u8* tempStackAlloc(u8* tempAlloc, s32 allocSize) {
    const s32 maxBlock = readS32(addGuestOffsetConst(tempAlloc, 0x08u));
    const u32 curPtr = readU32(addGuestOffsetConst(tempAlloc, 0x0cu));
    const u32 nextPtr = curPtr + static_cast<u32>(allocSize);
    if (allocSize <= maxBlock) {
        const u32 endPtr = readU32(addGuestOffsetConst(tempAlloc, 0x10u));
        if (nextPtr <= endPtr) {
            writeU32(addGuestOffset(tempAlloc, 0x0cu), nextPtr);
            return guestPtr(curPtr);
        }
    }
    return callPtr(kFnTempAllocSlow, tempAlloc, allocSize);
}

inline void tempStackFree(u8* tempAlloc, u8* buf, s32 numBones) {
    const s32 rawBytes = numBones * 48;
    const s32 aligned128 = static_cast<s32>(static_cast<u32>(rawBytes + 127) & ~127u);
    const s32 freeSize = static_cast<s32>(static_cast<u32>(aligned128 + 15) & ~15u);
    const s32 maxBlock = readS32(addGuestOffsetConst(tempAlloc, 0x08u));
    const u32 bufAddr = toGuestAddr(buf);
    if (aligned128 <= maxBlock &&
        (bufAddr + static_cast<u32>(freeSize)) == readU32(addGuestOffsetConst(tempAlloc, 0x0cu)) &&
        readU32(addGuestOffsetConst(tempAlloc, 0x14u)) != bufAddr) {
        writeU32(addGuestOffset(tempAlloc, 0x0cu), bufAddr);
        return;
    }
    callVoid(kFnTempFreeSlow, tempAlloc, buf, freeSize);
}

} // namespace detail_03823984p3
#endif

namespace ksys {

bool setupRagdollSlot_03803014(u8* self, u32 slotIndex, u8* heap, u8* errString) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03823984p3;

    u8* const resObj = readPtr(addGuestOffsetConst(self, 0x04u));
    u8* const assetEntry = getBufferElem(addGuestOffsetConst(resObj, 0x18u), slotIndex, 0x0cu);
    u8* const assetPtr = readPtr(assetEntry);

    botw::GuestLocal<std::array<u8, 80>> initParam;
    callVoid(kFnInitRagdollParam, initParam.ptr()->data());
    u8* const instance = callPtr(kFnCreateRagdollInstance, assetPtr, initParam.ptr()->data());
    if (instance == nullptr) {
        if (errString != nullptr) {
            callVoid(kFnFormatSafeString, errString, guestPtr(kRagdollFmtSlotNullAddr), slotIndex);
        }
        return false;
    }

    const s32 partCount = readS32(addGuestOffsetConst(instance, 0x18u));
    u8* const slot = getBufferElem(addGuestOffsetConst(self, 0x0cu), slotIndex, 0x2cu);
    if (partCount > 0) {
        u8* const partBuf = allocFromHeapOrCurrent(heap, static_cast<u32>(partCount) << 4u);
        if (partBuf != nullptr) {
            for (s32 idx = 0; idx < partCount; ++idx) {
                u8* const part = addGuestOffset(partBuf, static_cast<u32>(idx) * 0x10u);
                if (part != nullptr) {
                    writeU32(addGuestOffset(part, 0x00u), 0u);
                    writeU32(addGuestOffset(part, 0x04u), 0u);
                    u8* sub = addGuestOffset(part, 0x08u);
                    if (sub == nullptr) {
                        sub = callPtr(kFnAllocDefault, 8u);
                    }
                    if (sub != nullptr) {
                        writeU32(addGuestOffset(sub, 0x04u), 0u);
                        writeU32(addGuestOffset(sub, 0x00u), 0u);
                    }
                    writeU32(addGuestOffset(part, 0x00u), 0xffffffffu);
                }
            }
            writePtr(addGuestOffset(slot, 0x08u), partBuf);
            writeS32(addGuestOffset(slot, 0x04u), partCount);
        }
    }

    for (s32 partIdx = 0; partIdx < partCount; ++partIdx) {
        u8* const partList = readPtr(addGuestOffsetConst(instance, 0x14u));
        u8* const partObj = readPtr(addGuestOffsetConst(partList, static_cast<u32>(partIdx) * 4u));
        u8* const partDesc = readPtr(addGuestOffsetConst(partObj, 0x08u));
        const s32 meshCount = readS32(addGuestOffsetConst(partDesc, 0x94u));
        s32 matchCount = 0;

        for (s32 meshIdx = 0; meshIdx < meshCount; ++meshIdx) {
            u8* const meshArr = readPtr(addGuestOffsetConst(partDesc, 0x90u));
            u8* const meshObj =
                readPtr(addGuestOffsetConst(meshArr, static_cast<u32>(meshIdx) * 4u));
            if (readS32(addGuestOffsetConst(meshObj, 0x0cu)) == 8) {
                u8* const curSlot =
                    getBufferElem(addGuestOffsetConst(self, 0x0cu), slotIndex, 0x2cu);
                u8* const curPart = getBufferElem(addGuestOffsetConst(curSlot, 0x04u),
                                                  static_cast<u32>(partIdx), 0x10u);
                const s32 mapCount = readS32(addGuestOffsetConst(partObj, 0x94u));
                u32 mappedVal = 0u;
                if (mapCount > 0) {
                    u8* const mapArr = readPtr(addGuestOffsetConst(partObj, 0x90u));
                    for (s32 mapIdx = 0; mapIdx < mapCount; ++mapIdx) {
                        u8* const mapElem = addGuestOffset(mapArr, static_cast<u32>(mapIdx) * 8u);
                        if (readU32(mapElem) == static_cast<u32>(meshIdx)) {
                            mappedVal = readU32(addGuestOffsetConst(mapElem, 0x04u));
                            break;
                        }
                    }
                }
                writeU32(addGuestOffset(curPart, 0x04u), mappedVal);
                u8* const curSlot2 =
                    getBufferElem(addGuestOffsetConst(self, 0x0cu), slotIndex, 0x2cu);
                u8* const curPart2 = getBufferElem(addGuestOffsetConst(curSlot2, 0x04u),
                                                   static_cast<u32>(partIdx), 0x10u);
                callVoid(kFnInitMeshPart, readPtr(addGuestOffsetConst(curPart2, 0x04u)));
                ++matchCount;
            }
        }

        if (matchCount != 1) {
            if (errString != nullptr) {
                callVoid(kFnFormatSafeString, errString, guestPtr(kRagdollFmtMeshCountAddr),
                         matchCount);
            }
            return false;
        }

        const s32 subCount = readS32(addGuestOffsetConst(partObj, 0xacu));
        if (subCount > 0) {
            u8* const curSlot = getBufferElem(addGuestOffsetConst(self, 0x0cu), slotIndex, 0x2cu);
            u8* const curPart = getBufferElem(addGuestOffsetConst(curSlot, 0x04u),
                                              static_cast<u32>(partIdx), 0x10u);
            u8* const subBuf = allocFromHeapOrCurrent(heap, static_cast<u32>(subCount) << 2u);
            if (subBuf != nullptr) {
                writePtr(addGuestOffset(curPart, 0x0cu), subBuf);
                writeS32(addGuestOffset(curPart, 0x08u), subCount);
            }
            for (s32 subIdx = 0; subIdx < subCount; ++subIdx) {
                u8* const s2 = getBufferElem(addGuestOffsetConst(self, 0x0cu), slotIndex, 0x2cu);
                u8* const p2 =
                    getBufferElem(addGuestOffsetConst(s2, 0x04u), static_cast<u32>(partIdx), 0x10u);
                u8* const dst =
                    getBufferElem(addGuestOffsetConst(p2, 0x08u), static_cast<u32>(subIdx), 4u);
                writeU32(dst, 0u);
            }
        }
    }

    botw::GuestLocal<std::array<u8, 80>> bindInput;
    botw::GuestLocal<std::array<u8, 16>> bindCtx;
    botw::GuestLocal<std::array<u8, 8>> bindScratch;
    copyRawWords(addGuestOffset(bindInput.ptr()->data(), 0x10u), guestPtr(kHkIdentityTransformAddr),
                 16u);
    writeU8(addGuestOffset(bindInput.ptr()->data(), 0x08u), 1u);
    writePtr(addGuestOffset(bindInput.ptr()->data(), 0x00u), instance);
    writeU32(addGuestOffset(bindInput.ptr()->data(), 0x04u), 0u);

    u8* const resObj2 = readPtr(addGuestOffsetConst(self, 0x04u));
    u8* const resContainer = readPtr(addGuestOffsetConst(resObj2, 0x24u));
    const u32 bindTypeKey = callU32(kFnReadFieldZeroU32, callU32(kFnGetBindingTypeAddr));
    u8* const foundBindContainer = callPtr(kFnFindTypedContainer, resContainer, bindTypeKey, 0u);
    writePtr(addGuestOffset(bindInput.ptr()->data(), 0x04u), foundBindContainer);

    callVoid(kFnBuildRagdollBindingCtx, bindCtx.ptr()->data(), bindInput.ptr()->data(),
             bindScratch.ptr()->data());
    callVoid(kFnFinalizeBindingCtx, bindCtx.ptr()->data());

    const s32 animCount = readS32(addGuestOffsetConst(assetPtr, 0x28u));
    if (animCount > 0) {
        u8* const tlsRouter = callPtr(kFnTlsGetAddr, guestPtr(kTlsRouterKeyAddr));
        const f32 zeroFloat = readGuestF32(kRagdollZeroFloatAddr);
        const f32 onePair = readGuestF32(kHkOnePairAddr);

        for (s32 animIdx = 0; animIdx < animCount; ++animIdx) {
            u8* const animList = readPtr(addGuestOffsetConst(assetPtr, 0x24u));
            u8* const anim = readPtr(addGuestOffsetConst(animList, static_cast<u32>(animIdx) * 4u));

            u8* const router = readPtr(tlsRouter);
            u8* const hkHeap = readPtr(addGuestOffsetConst(router, 0x2cu));
            u8* const binding = vcallAt<u8*>(hkHeap, 0x00u, 0x14u, 32u);
            if (binding != nullptr) {
                callVoid(kFnZeroMemory, binding, 32u);
                writeU32(addGuestOffset(binding, 0x04u), kHkRefCountInit);
                writeU32(addGuestOffset(binding, 0x00u), kAnimBindingVtblAddr);

                u8* arr1 = addGuestOffset(binding, 0x08u);
                if (arr1 == nullptr) {
                    u8* const r2 = readPtr(tlsRouter);
                    arr1 = vcallAt<u8*>(readPtr(addGuestOffsetConst(r2, 0x2cu)), 0x00u, 0x14u, 12u);
                }
                if (arr1 != nullptr) {
                    writeU32(addGuestOffset(arr1, 0x04u), 0u);
                    writeU32(addGuestOffset(arr1, 0x00u), 0u);
                    writeU32(addGuestOffset(arr1, 0x08u), kHkDontDeallocate);
                }

                u8* arr2 = addGuestOffset(binding, 0x14u);
                if (arr2 == nullptr) {
                    u8* const r2 = readPtr(tlsRouter);
                    arr2 = vcallAt<u8*>(readPtr(addGuestOffsetConst(r2, 0x2cu)), 0x00u, 0x14u, 12u);
                }
                if (arr2 != nullptr) {
                    writeU32(addGuestOffset(arr2, 0x04u), 0u);
                    writeU32(addGuestOffset(arr2, 0x00u), 0u);
                    writeU32(addGuestOffset(arr2, 0x08u), kHkDontDeallocate);
                }
            }

            const s32 boneCount1 = readS32(addGuestOffsetConst(anim, 0x10u));
            hkArrayEnsureCap(addGuestOffset(binding, 0x08u), boneCount1, 64u);
            writeS32(addGuestOffset(binding, 0x0cu), boneCount1);

            const s32 boneCount2 = readS32(addGuestOffsetConst(anim, 0x10u));
            hkArrayEnsureCap(addGuestOffset(binding, 0x14u), boneCount2, 64u);
            writeS32(addGuestOffset(binding, 0x18u), boneCount2);

            u8* const resObj3 = readPtr(addGuestOffsetConst(self, 0x04u));
            u8* const resContainer2 = readPtr(addGuestOffsetConst(resObj3, 0x24u));
            const u32 skelTypeKey = callU32(kFnReadFieldZeroU32, callU32(kFnGetSkeletonTypeAddr));
            u8* const skelContainer =
                callPtr(kFnFindTypedContainer, resContainer2, skelTypeKey, 0u);
            u8* const skel = callPtr(kFnFindSkeletonByName, skelContainer,
                                     readU32(addGuestOffsetConst(anim, 0x08u)) & 0xfffffffeu);

            botw::GuestLocal<std::array<u8, 56>> poseLocal;
            u8* const pose = poseLocal.ptr()->data();
            writePtr(addGuestOffset(pose, 0x00u), skel);
            writeU32(addGuestOffset(pose, 0x04u), 0u);
            writeU32(addGuestOffset(pose, 0x08u), 0u);
            writeU32(addGuestOffset(pose, 0x0cu), kHkDontDeallocate);
            writeU32(addGuestOffset(pose, 0x10u), 0u);
            writeU32(addGuestOffset(pose, 0x14u), 0u);
            writeU32(addGuestOffset(pose, 0x18u), kHkDontDeallocate);
            writeU32(addGuestOffset(pose, 0x1cu), 0u);
            writeU32(addGuestOffset(pose, 0x20u), 0u);
            writeU32(addGuestOffset(pose, 0x24u), kHkDontDeallocate);
            writeU8(addGuestOffset(pose, 0x28u), 0u);
            writeU8(addGuestOffset(pose, 0x29u), 0u);
            writeU32(addGuestOffset(pose, 0x2cu), 0u);
            writeU32(addGuestOffset(pose, 0x30u), 0u);
            writeU32(addGuestOffset(pose, 0x34u), kHkDontDeallocate);

            const s32 skelBones = readS32(addGuestOffsetConst(skel, 0x1cu));
            const s32 alignedBones = static_cast<s32>(static_cast<u32>(skelBones + 3) & ~3u);
            if (alignedBones > 0) {
                callVoid(kFnHkArrayReserve, guestPtr(kHkMemoryRouterAddr),
                         addGuestOffset(pose, 0x10u), alignedBones, 48u);
                if (static_cast<s32>(readU32(addGuestOffsetConst(pose, 0x0cu)) & kHkCapMask) <
                    alignedBones) {
                    callVoid(kFnHkArrayReserve, guestPtr(kHkMemoryRouterAddr),
                             addGuestOffset(pose, 0x04u), alignedBones, 48u);
                }
                if (static_cast<s32>(readU32(addGuestOffsetConst(pose, 0x24u)) & kHkCapMask) <
                    alignedBones) {
                    callVoid(kFnHkArrayReserve, guestPtr(kHkMemoryRouterAddr),
                             addGuestOffset(pose, 0x1cu), alignedBones, 4u);
                }
            }

            hkArrayEnsureCap(addGuestOffset(pose, 0x10u), skelBones, 48u);
            writeS32(addGuestOffset(pose, 0x14u), skelBones);
            hkArrayEnsureCap(addGuestOffset(pose, 0x04u), skelBones, 48u);
            writeS32(addGuestOffset(pose, 0x08u), skelBones);
            hkArrayEnsureCap(addGuestOffset(pose, 0x1cu), skelBones, 4u);
            writeS32(addGuestOffset(pose, 0x20u), skelBones);

            u8* const skelRef = readPtr(addGuestOffsetConst(pose, 0x00u));
            const s32 floatCount = readS32(addGuestOffsetConst(skelRef, 0x40u));
            const s32 alignedFloats = static_cast<s32>(static_cast<u32>(floatCount + 3) & ~3u);
            if (static_cast<s32>(readU32(addGuestOffsetConst(pose, 0x34u)) & kHkCapMask) <
                alignedFloats) {
                callVoid(kFnHkArrayReserve, guestPtr(kHkMemoryRouterAddr),
                         addGuestOffset(pose, 0x2cu), alignedFloats, 4u);
            }
            hkArrayEnsureCap(addGuestOffset(pose, 0x2cu), floatCount, 4u);

            const s32 oldFloatSize = readS32(addGuestOffsetConst(pose, 0x30u));
            u8* const floatData = readPtr(addGuestOffsetConst(pose, 0x2cu));
            for (s32 fIdx = oldFloatSize; fIdx < floatCount; ++fIdx) {
                writeF32(addGuestOffset(floatData, static_cast<u32>(fIdx) * 4u), zeroFloat);
            }
            writeS32(addGuestOffset(pose, 0x30u), floatCount);

            callVoid(kFnSetToReferencePose, pose);
            callVoid(kFnSyncPoseModelSpace, pose);

            const u32 animBoneCount = readU32(addGuestOffsetConst(anim, 0x10u));
            botw::GuestLocal<std::array<u8, 64>> mtxLocal;
            for (u32 boneIdx = 0u; boneIdx < animBoneCount; ++boneIdx) {
                u8* const flagsData = readPtr(addGuestOffsetConst(pose, 0x1cu));
                const u32 flagWord = readU32(addGuestOffsetConst(flagsData, boneIdx * 4u));
                if ((flagWord & 2u) == 0u) {
                    u8* const modelData = readPtr(addGuestOffsetConst(pose, 0x10u));
                    callVoid(kFnQsToMatrix4, addGuestOffset(modelData, boneIdx * 48u),
                             mtxLocal.ptr()->data());
                } else {
                    u8* const syncedQs = callPtr(kFnSyncBoneModelSpace, pose, boneIdx);
                    callVoid(kFnQsToMatrix4, syncedQs, mtxLocal.ptr()->data());
                }

                u8* const dstMtx =
                    addGuestOffset(readPtr(addGuestOffsetConst(binding, 0x08u)), boneIdx * 64u);
                copyRawWords(dstMtx, mtxLocal.ptr()->data(), 16u);
                writeF32(addGuestOffset(dstMtx, 0x1cu), zeroFloat);
                writeF32(addGuestOffset(dstMtx, 0x0cu), zeroFloat);
                writeF32(addGuestOffset(dstMtx, 0x2cu), zeroFloat);
                writeF32(addGuestOffset(dstMtx, 0x3cu), onePair);
            }

            callVoid(kFnFinalizeAnimBinding, binding);
            callVoid(kFnBindAnimToInstance, instance, animIdx, binding);

            const u32 rcWord = readU32(addGuestOffsetConst(binding, 0x04u));
            if ((rcWord >> 16u) != 0u) {
                const u32 newRc = (rcWord & 0xffff0000u) | ((rcWord - 1u) & 0xffffu);
                writeU32(addGuestOffset(binding, 0x04u), newRc);
                if ((newRc & 0xffffu) == 0u) {
                    vcallAt<void>(binding, 0x00u, 0x24u);
                }
            }

            hkArrayDestroy(addGuestOffset(pose, 0x2cu), 4u);
            hkArrayDestroy(addGuestOffset(pose, 0x1cu), 4u);
            hkArrayDestroy(addGuestOffset(pose, 0x10u), 48u);
            hkArrayDestroy(addGuestOffset(pose, 0x04u), 48u);
        }
    }

    u8* const finalSlot = getBufferElem(addGuestOffsetConst(self, 0x0cu), slotIndex, 0x2cu);
    writePtr(finalSlot, instance);
    return true;
#else
    (void)self;
    (void)slotIndex;
    (void)heap;
    (void)errString;
    return false;
#endif
}

bool initRagdollController_03803bd4(u8* self, u8* argA, u8* unusedArg, u8* argC, u8* heap,
                                    u8* errString) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03823984p3;
    (void)unusedArg;

    if (callU32(kFnCheckRagdollRes, readPtr(addGuestOffsetConst(self, 0x04u))) != 1u) {
        return false;
    }

    u8* auxObj = callPtr(kFnAllocAligned, 0x20u, heap, 4u);
    if (auxObj != nullptr) {
        auxObj = callPtr(kFnConstructRagdollAux, auxObj);
    }
    writePtr(addGuestOffset(self, 0x5cu), auxObj);

    botw::GuestLocal<std::array<u8, 140>> errBufLocal;
    u8* const errBuf = errBufLocal.ptr()->data();
    writePtr(addGuestOffset(errBuf, 0x00u), addGuestOffset(errBuf, 0x0cu));
    writeU32(addGuestOffset(errBuf, 0x04u), kBufferedSafeStringVtblAddr);
    writeU32(addGuestOffset(errBuf, 0x08u), 128u);
    callVoid(kFnAssureTermination, errBuf);
    writeU8(readPtr(errBuf), readGuestU8(kEmptyCharAddr));
    writeU32(addGuestOffset(errBuf, 0x04u), kFixedSafeString128VtblAddr);

    const u32 initOk = callU32(kFnInitRagdollAux, readPtr(addGuestOffsetConst(self, 0x5cu)), argA,
                               argC, readPtr(addGuestOffsetConst(self, 0x04u)),
                               readPtr(addGuestOffsetConst(self, 0x08u)), heap, errBuf);
    if (initOk == 0u) {
        return false;
    }

    const s32 slotCount =
        readS32(addGuestOffsetConst(readPtr(addGuestOffsetConst(self, 0x04u)), 0x18u));
    if (slotCount <= 0) {
        return false;
    }

    u8* const slots = allocFromHeapOrCurrent(heap, static_cast<u32>(slotCount) * 0x2cu);
    if (slots == nullptr) {
        return false;
    }

    const u32 defaultFloatA = readGuestU32(kRagdollDefaultFloatAAddr);
    const u32 zeroFloatBits = readGuestU32(kRagdollZeroFloatAddr);
    for (s32 idx = 0; idx < slotCount; ++idx) {
        u8* const slot = addGuestOffset(slots, static_cast<u32>(idx) * 0x2cu);
        if (slot != nullptr) {
            writeU32(addGuestOffset(slot, 0x00u), 0u);
            u8* sub4 = addGuestOffset(slot, 0x04u);
            if (sub4 == nullptr) {
                sub4 = callPtr(kFnAllocDefault, 8u);
            }
            if (sub4 != nullptr) {
                writeU32(addGuestOffset(sub4, 0x04u), 0u);
                writeU32(addGuestOffset(sub4, 0x00u), 0u);
            }
            u8* sub12 = addGuestOffset(slot, 0x0cu);
            if (sub12 == nullptr) {
                sub12 = callPtr(kFnAllocDefault, 4u);
            }
            if (sub12 != nullptr) {
                writeU32(addGuestOffset(sub12, 0x00u), 2u);
            }
            writeU32(addGuestOffset(slot, 0x10u), defaultFloatA);
            writeU32(addGuestOffset(slot, 0x18u), 0u);
            writeU32(addGuestOffset(slot, 0x14u), 0u);
            writeU32(addGuestOffset(slot, 0x20u), defaultFloatA);
            writeU32(addGuestOffset(slot, 0x1cu), 0u);
            writeU32(addGuestOffset(slot, 0x28u), zeroFloatBits);
            writeU32(addGuestOffset(slot, 0x24u), defaultFloatA);
        }
    }

    writeS32(addGuestOffset(self, 0x0cu), slotCount);
    writePtr(addGuestOffset(self, 0x10u), slots);

    for (s32 idx = 0; idx < slotCount; ++idx) {
        if (!setupRagdollSlot_03803014(self, static_cast<u32>(idx), heap, errString)) {
            return false;
        }
    }

    botw::GuestLocal<std::array<u8, 16>> groupCfgLocal;
    u8* const groupCfg = callPtr(kFnInitGroupConfig, groupCfgLocal.ptr()->data());
    u8* const groupObj = callPtr(kFnCreateRagdollGroup, 0u, groupCfg);
    writePtr(addGuestOffset(self, 0x18u), groupObj);

    botw::GuestLocal<std::array<u8, 8>> safeStrLocal;
    for (s32 idx = 0; idx < slotCount; ++idx) {
        const u32 uIdx = static_cast<u32>(idx);
        u8* slot = getBufferElem(addGuestOffsetConst(self, 0x0cu), uIdx, 0x2cu);
        u8* const inst = readPtr(slot);
        if (readS32(addGuestOffsetConst(readPtr(addGuestOffsetConst(inst, 0x08u)), 0x40u)) == 3) {
            callVoid(kFnSetInstanceMode, inst, 2u);
        }

        slot = getBufferElem(addGuestOffsetConst(self, 0x0cu), uIdx, 0x2cu);
        u8* stage = callPtr(kFnAllocAligned, 0x34u, heap, 4u);
        if (stage != nullptr) {
            stage = callPtr(kFnConstructRenderStage, stage, self, uIdx);
        }
        writePtr(addGuestOffset(slot, 0x14u), stage);

        slot = getBufferElem(addGuestOffsetConst(self, 0x0cu), uIdx, 0x2cu);
        callVoid(kFnInitStageHeap, addGuestOffset(readPtr(addGuestOffsetConst(slot, 0x14u)), 4u),
                 heap);

        slot = getBufferElem(addGuestOffsetConst(self, 0x0cu), uIdx, 0x2cu);
        callVoid(kFnSetStageFlag, addGuestOffset(readPtr(addGuestOffsetConst(slot, 0x14u)), 4u),
                 1u);

        slot = getBufferElem(addGuestOffsetConst(self, 0x0cu), uIdx, 0x2cu);
        writeU32(addGuestOffset(slot, 0x0cu), readU32(addGuestOffsetConst(slot, 0x0cu)) | 2u);

        slot = getBufferElem(addGuestOffsetConst(self, 0x0cu), uIdx, 0x2cu);
        u8* const paramContainer = readPtr(addGuestOffsetConst(self, 0x08u));
        if (paramContainer != nullptr) {
            u8* const curInst = readPtr(slot);
            const u32 namePtr =
                readU32(addGuestOffsetConst(readPtr(addGuestOffsetConst(curInst, 0x08u)), 0x08u)) &
                0xfffffffeu;
            writeU32(addGuestOffset(safeStrLocal.ptr()->data(), 0x00u), namePtr);
            writeU32(addGuestOffset(safeStrLocal.ptr()->data(), 0x04u), kSafeStringVtblAddr);
            u8* const foundParam =
                callPtr(kFnFindRagdollParam, paramContainer, safeStrLocal.ptr()->data(), 1u);
            writePtr(addGuestOffset(slot, 0x18u), foundParam);
        } else {
            writePtr(addGuestOffset(slot, 0x18u), nullptr);
        }

        slot = getBufferElem(addGuestOffsetConst(self, 0x0cu), uIdx, 0x2cu);
        if (readPtr(addGuestOffsetConst(slot, 0x18u)) != nullptr) {
            u8* s1 = getBufferElem(addGuestOffsetConst(self, 0x0cu), uIdx, 0x2cu);
            copyRawU32(addGuestOffset(s1, 0x24u),
                       addGuestOffsetConst(readPtr(addGuestOffsetConst(s1, 0x18u)), 0x68u));

            u8* s2 = getBufferElem(addGuestOffsetConst(self, 0x0cu), uIdx, 0x2cu);
            copyRawU32(addGuestOffset(s2, 0x28u),
                       addGuestOffsetConst(readPtr(addGuestOffsetConst(s2, 0x18u)), 0x78u));

            u8* s3 = getBufferElem(addGuestOffsetConst(self, 0x0cu), uIdx, 0x2cu);
            u32 flags = readU32(addGuestOffsetConst(s3, 0x0cu));
            if (readU8(addGuestOffsetConst(readPtr(addGuestOffsetConst(s3, 0x18u)), 0x98u)) != 0u) {
                flags |= 0x800u;
            } else {
                flags &= ~0x800u;
            }
            writeU32(addGuestOffset(s3, 0x0cu), flags);
        }

        slot = getBufferElem(addGuestOffsetConst(self, 0x0cu), uIdx, 0x2cu);
        callVoid(kFnAddInstanceToGroup, readPtr(addGuestOffsetConst(self, 0x18u)), readPtr(slot));
    }

    botw::GuestLocal<std::array<u8, 16>> driverVecLocal;
    writeU32(addGuestOffset(driverVecLocal.ptr()->data(), 0x00u), zeroFloatBits);
    writeU32(addGuestOffset(driverVecLocal.ptr()->data(), 0x04u), zeroFloatBits);
    writeU32(addGuestOffset(driverVecLocal.ptr()->data(), 0x08u), zeroFloatBits);
    copyRawU32(addGuestOffset(driverVecLocal.ptr()->data(), 0x0cu),
               guestPtr(kRagdollDriverInitWAddr));

    u8* const driverTarget = callPtr(kFnCreateDriverTarget, 0u, driverVecLocal.ptr()->data());
    writePtr(addGuestOffset(self, 0x20u), driverTarget);

    u8* const tlsRouter = callPtr(kFnTlsGetAddr, guestPtr(kTlsRouterKeyAddr));
    u8* const hkHeap = readPtr(addGuestOffsetConst(readPtr(tlsRouter), 0x2cu));
    u8* const driverObj = vcallAt<u8*>(hkHeap, 0x00u, 0x14u, 128u);
    if (driverObj != nullptr) {
        writeU32(addGuestOffset(driverObj, 0x04u), kHkRefCountInit);
        writeU32(addGuestOffset(driverObj, 0x00u), kRagdollDriverVtblAddr);
        callVoid(kFnInitDriverMember, addGuestOffset(driverObj, 0x08u));
        writePtr(addGuestOffset(driverObj, 0x78u), driverTarget);

        const u32 rcWord = readU32(addGuestOffsetConst(driverTarget, 0x04u));
        if ((rcWord >> 16u) != 0u) {
            const u32 newRc = (rcWord & 0xffff0000u) | ((rcWord + 1u) & 0xffffu);
            writeU32(addGuestOffset(driverTarget, 0x04u), newRc);
        }

        copyRawWords(addGuestOffset(driverObj, 0x10u), guestPtr(kHkIdentityTransformAddr), 12u);
        for (u32 wordIdx = 0u; wordIdx < 12u; ++wordIdx) {
            writeU32(addGuestOffset(driverObj, 0x40u + wordIdx * 4u), zeroFloatBits);
        }

        callVoid(kFnAssignTaggedStringPtr, addGuestOffset(driverObj, 0x08u), 0u);
        writeU8(addGuestOffset(driverObj, 0x71u), 0u);
        copyRawU32(addGuestOffset(driverObj, 0x74u), guestPtr(kRagdollDriverParamAddr));
        writeU8(addGuestOffset(driverObj, 0x70u), 0u);
    }

    writePtr(addGuestOffset(self, 0x1cu), driverObj);

    u8* const paramContainer2 = readPtr(addGuestOffsetConst(self, 0x08u));
    if (paramContainer2 != nullptr) {
        copyRawU32(addGuestOffset(self, 0x24u), addGuestOffsetConst(paramContainer2, 0xd8u));
        copyRawU32(addGuestOffset(self, 0x28u), addGuestOffsetConst(paramContainer2, 0xdcu));
        copyRawU32(addGuestOffset(self, 0x2cu), addGuestOffsetConst(paramContainer2, 0xe0u));
        u8* const paramContainer3 = readPtr(addGuestOffsetConst(self, 0x08u));
        copyRawU32(addGuestOffset(self, 0x30u), addGuestOffsetConst(paramContainer3, 0xf0u));
        copyRawU32(addGuestOffset(self, 0x34u), addGuestOffsetConst(paramContainer3, 0x100u));
    }

    u8* const finalized =
        callPtr(kFnFinalizeRagdollGroup, readPtr(addGuestOffsetConst(self, 0x18u)), 1u);
    writePtr(addGuestOffset(self, 0x14u), finalized);
    callVoid(kFnRegisterRagdollEntry, readGuestPtr(kRagdollGlobalMgrAddr),
             addGuestOffset(readPtr(addGuestOffsetConst(self, 0x5cu)), 0x18u), finalized);
    return true;
#else
    (void)self;
    (void)argA;
    (void)unusedArg;
    (void)argC;
    (void)heap;
    (void)errString;
    return false;
#endif
}

void computeBoneAlignedMatrix_038132f8(u8* outMtx, u8* self, u32 boneIdx, const u8* dirVec) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03823984p3;

    if (((readU32(addGuestOffsetConst(self, 0x64u)) >> 6u) & 1u) != 1u) {
        u8* const holder = readPtr(addGuestOffsetConst(self, 0x74u));
        const u32 isZero = callU32(kFnIsMatrixZero, addGuestOffset(holder, 0x34u)) & 0xffu;
        if (isZero != 0u) {
            copyRawWords(outMtx, guestPtr(kIdentityMtx34Addr), 12u);
        } else {
            copyRawWords(outMtx, addGuestOffsetConst(holder, 0x34u), 12u);
        }
        return;
    }

    u8* const bodyPtr = readPtr(getBufferElem(addGuestOffsetConst(self, 0x14u), boneIdx, 4u));
    botw::GuestLocal<std::array<u8, 48>> bodyMtxLocal;
    u8* const bodyMtx = bodyMtxLocal.ptr()->data();
    callVoid(kFnGetBodyMatrix, bodyMtx, bodyPtr);

    const f32 zeroConst = readGuestF32(kZeroFloatAddr);
    const f32 halfConst = readGuestF32(kHalfFloatAddr);
    const f32 threeConst = readGuestF32(kThreeFloatAddr);
    const f32 oneConst = readGuestF32(kOneFloatAddr);

    botw::GuestLocal<std::array<u8, 12>> axisYLocal;
    u8* const axisY = axisYLocal.ptr()->data();
    if (readF32(addGuestOffsetConst(bodyMtx, 0x14u)) > zeroConst) {
        copyRawWords(axisY, dirVec, 3u);
    } else {
        writeF32(addGuestOffset(axisY, 0x00u),
                 negF32Bits(readF32(addGuestOffsetConst(dirVec, 0x00u))));
        writeF32(addGuestOffset(axisY, 0x04u),
                 negF32Bits(readF32(addGuestOffsetConst(dirVec, 0x04u))));
        writeF32(addGuestOffset(axisY, 0x08u),
                 negF32Bits(readF32(addGuestOffsetConst(dirVec, 0x08u))));
    }
    normalizeVec3Yxz(axisY, zeroConst, threeConst, halfConst);

    botw::GuestLocal<std::array<u8, 12>> axisZLocal;
    u8* const axisZ = axisZLocal.ptr()->data();
    writeF32(addGuestOffset(axisZ, 0x00u), readF32(addGuestOffsetConst(bodyMtx, 0x08u)));
    writeF32(addGuestOffset(axisZ, 0x04u), readF32(addGuestOffsetConst(bodyMtx, 0x18u)));
    writeF32(addGuestOffset(axisZ, 0x08u), readF32(addGuestOffsetConst(bodyMtx, 0x28u)));
    normalizeVec3Yxz(axisZ, zeroConst, threeConst, halfConst);

    const f32 dotZY = dotVec3PsOrder(axisZ, axisY);
    if (!(std::fabs(dotZY) < oneConst)) {
        writeF32(addGuestOffset(axisZ, 0x00u), readF32(addGuestOffsetConst(bodyMtx, 0x00u)));
        writeF32(addGuestOffset(axisZ, 0x04u), readF32(addGuestOffsetConst(bodyMtx, 0x10u)));
        writeF32(addGuestOffset(axisZ, 0x08u), readF32(addGuestOffsetConst(bodyMtx, 0x20u)));
    }

    botw::GuestLocal<std::array<u8, 12>> crossTmpLocal;
    botw::GuestLocal<std::array<u8, 12>> axisXLocal;
    u8* const axisX = axisXLocal.ptr()->data();
    callVoid(kFnVec3Cross, axisY, axisZ, crossTmpLocal.ptr()->data());
    copyRawWords(axisX, crossTmpLocal.ptr()->data(), 3u);
    normalizeVec3Yxz(axisX, zeroConst, threeConst, halfConst);

    callVoid(kFnVec3Cross, axisX, axisY, crossTmpLocal.ptr()->data());
    copyRawWords(axisZ, crossTmpLocal.ptr()->data(), 3u);
    normalizeVec3Yxz(axisZ, zeroConst, threeConst, halfConst);

    copyRawU32(addGuestOffset(bodyMtx, 0x00u), addGuestOffsetConst(axisX, 0x00u));
    copyRawU32(addGuestOffset(bodyMtx, 0x10u), addGuestOffsetConst(axisX, 0x04u));
    copyRawU32(addGuestOffset(bodyMtx, 0x20u), addGuestOffsetConst(axisX, 0x08u));

    copyRawU32(addGuestOffset(bodyMtx, 0x04u), addGuestOffsetConst(axisY, 0x00u));
    copyRawU32(addGuestOffset(bodyMtx, 0x14u), addGuestOffsetConst(axisY, 0x04u));
    copyRawU32(addGuestOffset(bodyMtx, 0x24u), addGuestOffsetConst(axisY, 0x08u));

    copyRawU32(addGuestOffset(bodyMtx, 0x08u), addGuestOffsetConst(axisZ, 0x00u));
    copyRawU32(addGuestOffset(bodyMtx, 0x18u), addGuestOffsetConst(axisZ, 0x04u));
    copyRawU32(addGuestOffset(bodyMtx, 0x28u), addGuestOffsetConst(axisZ, 0x08u));

    botw::GuestLocal<std::array<u8, 48>> targetQsLocal;
    callVoid(kFnMtx34ToQsTransform, targetQsLocal.ptr()->data(), bodyMtx,
             guestPtr(kDefaultScaleVecAddr));

    u8* const boneQs = getBufferElem(addGuestOffsetConst(self, 0x54u), boneIdx, 0x30u);
    botw::GuestLocal<std::array<u8, 48>> relQsLocal;
    hkQsSetMulMulInverse(relQsLocal.ptr()->data(), targetQsLocal.ptr()->data(), boneQs, oneConst,
                         zeroConst);

    const f32 validEps = readGuestF32(kValidMatrixEpsAddr);
    callVoid(kFnIsValidMatrix3x4, targetQsLocal.ptr()->data(), validEps);
    callVoid(kFnIsValidMatrix3x4, getBufferElem(addGuestOffsetConst(self, 0x54u), boneIdx, 0x30u),
             validEps);
    callVoid(kFnIsValidMatrix3x4, relQsLocal.ptr()->data(), validEps);

    botw::GuestLocal<std::array<u8, 12>> scaleVecLocal;
    botw::GuestLocal<std::array<u8, 16>> quatVecLocal;
    botw::GuestLocal<std::array<u8, 12>> transVecLocal;
    botw::GuestLocal<std::array<u8, 48>> resultMtxLocal;
    copyRawWords(scaleVecLocal.ptr()->data(), addGuestOffsetConst(relQsLocal.ptr()->data(), 0x20u),
                 3u);
    copyRawWords(quatVecLocal.ptr()->data(), addGuestOffsetConst(relQsLocal.ptr()->data(), 0x10u),
                 4u);
    copyRawWords(transVecLocal.ptr()->data(), addGuestOffsetConst(relQsLocal.ptr()->data(), 0x00u),
                 3u);
    callVoid(kFnComposeMatrix34, resultMtxLocal.ptr()->data(), scaleVecLocal.ptr()->data(),
             quatVecLocal.ptr()->data(), transVecLocal.ptr()->data());
    copyRawWords(outMtx, resultMtxLocal.ptr()->data(), 12u);
#else
    (void)outMtx;
    (void)self;
    (void)boneIdx;
    (void)dirVec;
#endif
}

void blendRigPose_038118a8(u8* self, u8* skelHolder, const u8* rootQs) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03823984p3;

    copyRawWords(readPtr(addGuestOffsetConst(self, 0x40u)), rootQs, 12u);

    if (((readU32(addGuestOffsetConst(self, 0x64u)) >> 7u) & 1u) != 0u) {
        u8* const pose = callPtr(kFnGetPoseFromHolder, skelHolder);
        u8* const modelArr = callPtr(kFnAccessModelPose, pose);
        callVoid(kFnSampleRigModelSpace, readPtr(addGuestOffsetConst(self, 0x0cu)),
                 readPtr(modelArr), rootQs);
        return;
    }

    u8* const pose = callPtr(kFnGetPoseFromHolder, skelHolder);
    const s32 numBones = readS32(addGuestOffsetConst(readPtr(pose), 0x1cu));
    u8* const tlsRouter = callPtr(kFnTlsGetAddr, guestPtr(kTlsRouterKeyAddr));
    const f32 oneConst = readGuestF32(kOneFloatAddr);
    const f32 negOneConst = readGuestF32(kNegOneFloatAddr);
    const f32 halfConst = readGuestF32(kHalfFloatAddr);
    const f32 onePair = readGuestF32(kHkOnePairAddr);

    u8* const tempAlloc = readPtr(tlsRouter);
    const u8 useModelSpace = readGuestU8(kRigBlendModelSpaceFlagAddr);
    const s32 rawBytes = numBones * 48;
    const s32 aligned128 = static_cast<s32>(static_cast<u32>(rawBytes + 127) & ~127u);
    const s32 allocSize = static_cast<s32>(static_cast<u32>(aligned128 + 15) & ~15u);

    u8* const scratchBuf = tempStackAlloc(tempAlloc, allocSize);
    callVoid(kFnSampleRigModelSpace, readPtr(addGuestOffsetConst(self, 0x0cu)), scratchBuf, rootQs);

    if (useModelSpace != 0u) {
        u8* const srcArr =
            callPtr(kFnGetSyncedModelPose, callPtr(kFnGetPoseFromHolder, skelHolder));
        u8* const dstArr = callPtr(kFnAccessModelPose, callPtr(kFnGetPoseFromHolder, skelHolder));
        for (s32 idx = 0; idx < numBones; ++idx) {
            const u32 uIdx = static_cast<u32>(idx);
            const f32 weight = readF32(getBufferElem(addGuestOffsetConst(self, 0x44u), uIdx, 4u));
            u8* const fromQs = addGuestOffset(scratchBuf, uIdx * 48u);
            u8* const toQs = addGuestOffset(readPtr(srcArr), uIdx * 48u);
            u8* const outQs = addGuestOffset(readPtr(dstArr), uIdx * 48u);
            hkQsBlend(outQs, fromQs, toQs, weight, oneConst, negOneConst, halfConst, onePair);
        }
        tempStackFree(readPtr(tlsRouter), scratchBuf, numBones);
        return;
    }

    u8* const srcArr = callPtr(kFnGetSyncedLocalPose, callPtr(kFnGetPoseFromHolder, skelHolder));
    u8* const dstArr = callPtr(kFnAccessLocalPose, callPtr(kFnGetPoseFromHolder, skelHolder));
    if (numBones > 0) {
        const f32 zeroConst = readGuestF32(kZeroFloatAddr);
        botw::GuestLocal<std::array<u8, 48>> localChildQs;
        for (s32 idx = 0; idx < numBones; ++idx) {
            const u32 uIdx = static_cast<u32>(idx);
            u8* const rig = readPtr(addGuestOffsetConst(self, 0x0cu));
            u8* const skel = readPtr(addGuestOffsetConst(rig, 0x2cu));
            u8* const parentIndices = readPtr(addGuestOffsetConst(skel, 0x0cu));
            const s16 parentIdx = readS16(addGuestOffsetConst(parentIndices, uIdx * 2u));
            if (parentIdx == -1) {
                continue;
            }
            u8* const parentQs =
                addGuestOffset(scratchBuf, static_cast<u32>(static_cast<s32>(parentIdx) * 48));
            u8* const childQs = addGuestOffset(scratchBuf, uIdx * 48u);
            hkQsSetMulInverseMul(localChildQs.ptr()->data(), parentQs, childQs, oneConst,
                                 zeroConst);

            const f32 weight = readF32(getBufferElem(addGuestOffsetConst(self, 0x44u), uIdx, 4u));
            u8* const toQs = addGuestOffset(readPtr(srcArr), uIdx * 48u);
            u8* const outQs = addGuestOffset(readPtr(dstArr), uIdx * 48u);
            hkQsBlend(outQs, localChildQs.ptr()->data(), toQs, weight, oneConst, negOneConst,
                      halfConst, onePair);
        }
    }
    tempStackFree(readPtr(tlsRouter), scratchBuf, numBones);
#else
    (void)self;
    (void)skelHolder;
    (void)rootQs;
#endif
}

void updateBoneConstraints_03818fac(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03823984p3;

    u8* const buf = readPtr(addGuestOffsetConst(self, 0x1cu));
    if (buf == nullptr) {
        return;
    }

    if (((readU32(addGuestOffsetConst(self, 0x24u)) >> 1u) & 1u) != 1u) {
        callVoid(kFnDCZeroRange, buf, readU32(addGuestOffsetConst(self, 0x20u)));
        return;
    }

    const s32 count =
        readS32(addGuestOffsetConst(readPtr(addGuestOffsetConst(self, 0x08u)), 0x318u));
    if (count <= 0) {
        return;
    }

    const f32 zeroConst = readGuestF32(kConstraintZeroAddr);
    const f32 oneConst = readGuestF32(kConstraintOneAddr);

    botw::GuestLocal<std::array<u8, 16>> rotQuatLocal;
    botw::GuestLocal<std::array<u8, 48>> workQsLocal;

    for (s32 idx = 0; idx < count; ++idx) {
        const u32 uIdx = static_cast<u32>(idx);
        writeU8(addGuestOffset(getBufferElem(addGuestOffsetConst(self, 0x14u), uIdx, 28u), 0x18u),
                0u);
        writeU8(addGuestOffset(getBufferElem(addGuestOffsetConst(self, 0x14u), uIdx, 28u), 0x19u),
                0u);

        u8* const stateElem = getBufferElem(addGuestOffsetConst(self, 0x14u), uIdx, 28u);
        if (readU8(addGuestOffsetConst(stateElem, 0x1au)) == 0u) {
            continue;
        }

        u8* const paramContainer = readPtr(addGuestOffsetConst(self, 0x08u));
        u8* const paramElem =
            getBufferElem(addGuestOffsetConst(paramContainer, 0x340u), uIdx, 188u);
        u8* const targetBonePair = getBufferElem(
            addGuestOffsetConst(self, 0x0cu), readU32(addGuestOffsetConst(paramElem, 0x28u)), 4u);
        if (readS16(addGuestOffsetConst(targetBonePair, 0x00u)) == -1 ||
            readS16(addGuestOffsetConst(targetBonePair, 0x02u)) == -1) {
            continue;
        }

        const f32 posX = readF32(addGuestOffsetConst(stateElem, 0x0cu)) +
                         readF32(addGuestOffsetConst(paramElem, 0x94u));
        const f32 posY = readF32(addGuestOffsetConst(stateElem, 0x10u)) +
                         readF32(addGuestOffsetConst(paramElem, 0x98u));
        const f32 posZ = readF32(addGuestOffsetConst(stateElem, 0x14u)) +
                         readF32(addGuestOffsetConst(paramElem, 0x9cu));

        u8* const rotQuat = rotQuatLocal.ptr()->data();
        const u32 builtQuat =
            callU32(kFnEulerToQuat, rotQuat, stateElem, addGuestOffset(paramElem, 0x38u),
                    addGuestOffset(paramElem, 0x50u), addGuestOffset(paramElem, 0xb0u));
        if (builtQuat != 0u) {
            callVoid(kFnQuatMul, rotQuat, addGuestOffset(paramElem, 0x78u), rotQuat);
        } else {
            writeF32(addGuestOffset(rotQuat, 0x08u), zeroConst);
            writeF32(addGuestOffset(rotQuat, 0x00u), zeroConst);
            writeF32(addGuestOffset(rotQuat, 0x04u), zeroConst);
            writeF32(addGuestOffset(rotQuat, 0x0cu), oneConst);
        }

        const u32 parentMode = readU32(addGuestOffsetConst(paramElem, 0x68u));
        u8* const workQs = workQsLocal.ptr()->data();
        u8* const rigCtx = readPtr(addGuestOffsetConst(self, 0x04u));

        if (parentMode == 0xfffffffeu) {
            u8* const curLocal = callPtr(kFnGetBoneLocalTransform, rigCtx, targetBonePair);
            copyRawWords(workQs, curLocal, 12u);
            writeF32(addGuestOffset(workQs, 0x00u), posX);
            writeF32(addGuestOffset(workQs, 0x04u), posY);
            writeF32(addGuestOffset(workQs, 0x08u), posZ);
            writeF32(addGuestOffset(workQs, 0x0cu), zeroConst);
            copyRawWords(addGuestOffset(workQs, 0x10u), rotQuat, 4u);
            callVoid(kFnSetBoneLocalTransform, readPtr(addGuestOffsetConst(self, 0x04u)),
                     targetBonePair, workQs, 1u);
        } else if (parentMode > 0xfffffffeu) {
            u8* const curWorld = callPtr(kFnGetBoneWorldTransform, rigCtx, targetBonePair);
            copyRawWords(workQs, curWorld, 12u);
            writeF32(addGuestOffset(workQs, 0x00u), posX);
            writeF32(addGuestOffset(workQs, 0x04u), posY);
            writeF32(addGuestOffset(workQs, 0x08u), posZ);
            writeF32(addGuestOffset(workQs, 0x0cu), zeroConst);
            copyRawWords(addGuestOffset(workQs, 0x10u), rotQuat, 4u);
            callVoid(kFnSetBoneWorldTransform, readPtr(addGuestOffsetConst(self, 0x04u)),
                     targetBonePair, workQs);
        } else {
            u8* const parentBonePair =
                getBufferElem(addGuestOffsetConst(self, 0x0cu), parentMode, 4u);
            if (readS16(addGuestOffsetConst(parentBonePair, 0x00u)) == -1 ||
                readS16(addGuestOffsetConst(parentBonePair, 0x02u)) == -1) {
                continue;
            }
            u8* const parentQs = callPtr(kFnGetBoneLocalTransform, rigCtx, parentBonePair);
            u8* const targetQs = callPtr(kFnGetBoneLocalTransform,
                                         readPtr(addGuestOffsetConst(self, 0x04u)), targetBonePair);
            hkQsSetMulInverseMul(workQs, parentQs, targetQs, oneConst, zeroConst);
            writeF32(addGuestOffset(workQs, 0x00u), posX);
            writeF32(addGuestOffset(workQs, 0x04u), posY);
            writeF32(addGuestOffset(workQs, 0x08u), posZ);
            writeF32(addGuestOffset(workQs, 0x0cu), zeroConst);
            copyRawWords(addGuestOffset(workQs, 0x10u), rotQuat, 4u);

            u8* const parentQs2 =
                callPtr(kFnGetBoneLocalTransform, readPtr(addGuestOffsetConst(self, 0x04u)),
                        parentBonePair);
            hkQsSetMul(workQs, parentQs2, workQs);
            callVoid(kFnSetBoneLocalTransform, readPtr(addGuestOffsetConst(self, 0x04u)),
                     targetBonePair, workQs, 1u);
        }

        writeU8(addGuestOffset(getBufferElem(addGuestOffsetConst(self, 0x14u), uIdx, 28u), 0x18u),
                1u);
        writeU8(addGuestOffset(getBufferElem(addGuestOffsetConst(self, 0x14u), uIdx, 28u), 0x19u),
                1u);
    }
#else
    (void)self;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03803014, &ksys::setupRagdollSlot_03803014);
BOTW_EXPORT(0x03803bd4, &ksys::initRagdollController_03803bd4);
BOTW_EXPORT(0x038132f8, &ksys::computeBoneAlignedMatrix_038132f8);
BOTW_EXPORT(0x038118a8, &ksys::blendRigPose_038118a8);
BOTW_EXPORT(0x03818fac, &ksys::updateBoneConstraints_03818fac);
