#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_03823984p2 {

constexpr u32 kRayRadiusAddr = 0x1047c42cu;
constexpr u32 kHkMemoryRouterAddr = 0x105baf54u;
constexpr u32 kHkHalfPairAddr = 0x105bb210u;

constexpr u32 kBasisZeroAddr = 0x10321d80u;
constexpr u32 kBasisHalfAddr = 0x10321d8cu;
constexpr u32 kBasisThreeAddr = 0x10321d90u;

constexpr u32 kConstraintOneAddr = 0x103222fcu;
constexpr u32 kConstraintZeroAddr = 0x10322300u;
constexpr u32 kConstraintHalfAddr = 0x10322464u;
constexpr u32 kConstraintThreeAddr = 0x10322468u;

constexpr u32 kDecompZeroAddr = 0x10322fa4u;
constexpr u32 kDecompHalfAddr = 0x10322fa8u;
constexpr u32 kDecompThreeAddr = 0x10322facu;
constexpr u32 kDecompOneAddr = 0x10322fb0u;
constexpr u32 kDecompMinOnePlusDotAddr = 0x10322fb4u;
constexpr u32 kDecompQuarterAddr = 0x10322fb8u;
constexpr u32 kDecompNegOneAddr = 0x10322fbcu;
constexpr u32 kDecompNegPiAddr = 0x10322fc0u;
constexpr u32 kDecompTwoPiAddr = 0x10322fc4u;
constexpr u32 kDecompPiAddr = 0x10322fc8u;

constexpr u32 kFnVec4LenSq = 0x0208dcd4u;
constexpr u32 kFnQuatMul = 0x020aeda8u;
constexpr u32 kFnGetBodyKind = 0x03487148u;
constexpr u32 kFnGetBodyPos = 0x034898ecu;
constexpr u32 kFnInitBoneCtx = 0x03489980u;
constexpr u32 kFnRayQueryReset = 0x034c9a48u;
constexpr u32 kFnRayQueryAddMask = 0x034c9b4cu;
constexpr u32 kFnRayQuerySetMode = 0x034c9d94u;
constexpr u32 kFnRayQuerySetFlag = 0x034c9da8u;
constexpr u32 kFnRayQuerySetSeg = 0x034c9df4u;
constexpr u32 kFnRayQueryGetHitPos = 0x034c9f68u;
constexpr u32 kFnRayQueryGetNormalFallback = 0x034ca034u;
constexpr u32 kFnRayQueryGetNormal = 0x034ca23cu;
constexpr u32 kFnRayQueryInit = 0x034cc1f8u;
constexpr u32 kFnRayQueryDtor = 0x034cc278u;
constexpr u32 kFnRayQueryCast = 0x034cc2ccu;
constexpr u32 kFnCanTestBonePair = 0x0380fe7cu;
constexpr u32 kFnEvalConstraintChannel = 0x0381a914u;
constexpr u32 kFnEulerToQuat = 0x0381ed28u;
constexpr u32 kFnGetSkelFromHolder = 0x038222dcu;
constexpr u32 kFnSetBoneWorldTransform = 0x03822438u;
constexpr u32 kFnGetBoneWorldTransform = 0x0382282cu;
constexpr u32 kFnSetBoneLocalTransform = 0x03822b28u;
constexpr u32 kFnGetBoneLocalTransform = 0x03822fecu;
constexpr u32 kFnRemoveBodyTag = 0x038d5354u;
constexpr u32 kFnQuatInverse = 0x03c6fc24u;
constexpr u32 kFnVec3Cross = 0x03c6fc8cu;
constexpr u32 kFnMtxRotateVec = 0x03c6fe08u;
constexpr u32 kFnQuatSlerp = 0x03c7012cu;
constexpr u32 kFnCollectChildBones = 0x03e64c44u;
constexpr u32 kFnRotateInvQuat = 0x03fa2facu;
constexpr u32 kFnAtan2f = 0x04210e90u;
constexpr u32 kFnAcosf = 0x04211114u;

constexpr u32 kHkDontDeallocate = 0x80000000u;
constexpr u32 kHkCapMask = 0x3fffffffu;

struct HkArrayS16 {
    botw::gptr<u8> data;
    botw::be<s32> size;
    botw::be<u32> capAndFlags;
};
BOTW_CHECK_SIZE(HkArrayS16, 0x0c);
BOTW_CHECK_OFFSET(HkArrayS16, size, 0x04);
BOTW_CHECK_OFFSET(HkArrayS16, capAndFlags, 0x08);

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

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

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

inline void writeU16(u8* ptr, u16 value) { *reinterpret_cast<botw::be<u16>*>(ptr) = value; }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writeF32(u8* ptr, f32 value) { *reinterpret_cast<botw::be<f32>*>(ptr) = value; }

inline void copyRawU32(u8* dst, const u8* src) { writeU32(dst, readU32(src)); }

inline void copyRawWords(u8* dst, const u8* src, u32 wordCount) {
    for (u32 idx = 0u; idx < wordCount; ++idx) {
        copyRawU32(addGuestOffset(dst, idx * 4u), addGuestOffsetConst(src, idx * 4u));
    }
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline f32 callF32(u32 target, Args&&... args) {
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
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

    const f32 diag = std::fmaf(qw, qw, -halfConst);
    const f32 dot = std::fmaf(qz, vz, qx * vx) + (qy * vy);
    const f32 crossX = (qy * vz) - (qz * vy);
    const f32 crossY = (qz * vx) - (qx * vz);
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

    const f32 crossX = (ly * rz) - (lz * ry);
    const f32 crossY = (lz * rx) - (lx * rz);
    const f32 crossZ = (lx * ry) - (ly * rx);
    const f32 dot = std::fmaf(lz, rz, lx * rx) + (ly * ry);

    const f32 outX = std::fmaf(lx, rw, std::fmaf(rx, lw, crossX));
    const f32 outY = std::fmaf(ly, rw, std::fmaf(ry, lw, crossY));
    const f32 outZ = std::fmaf(lz, rw, std::fmaf(rz, lw, crossZ));
    const f32 outW = std::fmaf(lw, rw, -dot);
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
                      f32 negOneConst, f32 halfConst) {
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
    const f32 fromWeight = oneConst - weight;

    const f32 qx = std::fmaf(fromQ[0], fromWeight, toQ[0] * toWeight);
    const f32 qy = std::fmaf(fromQ[1], fromWeight, toQ[1] * toWeight);
    const f32 qz = std::fmaf(fromQ[2], fromWeight, toQ[2] * toWeight);
    const f32 qw = std::fmaf(fromQ[3], fromWeight, toQ[3] * toWeight);
    const f32 lenSq = std::fmaf(qz, qz, qx * qx) + std::fmaf(qw, qw, qy * qy);
    const f32 invLen = invSqrtOneHalf(lenSq, oneConst, halfConst);

    writeVec4(addGuestOffset(dst, 0x20u), outS);
    writeVec4(addGuestOffset(dst, 0x00u), outT);
    writeVec4(addGuestOffset(dst, 0x10u), {qx * invLen, qy * invLen, qz * invLen, qw * invLen});
}

inline void writeQueryFlag(u8* query, u32 fnAddr, u32 value) {
    botw::GuestLocal<botw::be<u32>> arg;
    *arg.ptr() = value;
    callVoid(fnAddr, query, arg.ptr());
}

} // namespace detail_03823984p2
#endif

namespace ksys {

u32 decomposeMatrixToAngles_0381e3fc(u8* outAngles, const u8* matrix, const u8* axisA,
                                     const u8* axisB, const u8* axisC) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03823984p2;

    botw::GuestLocal<std::array<u8, 12>> rotatedVec;
    botw::GuestLocal<std::array<u8, 12>> crossVec;
    botw::GuestLocal<std::array<u8, 16>> baseQuat;
    botw::GuestLocal<std::array<u8, 16>> swingQuat;
    botw::GuestLocal<std::array<u8, 16>> swingInvQuat;
    botw::GuestLocal<std::array<u8, 16>> twistQuat;

    callVoid(kFnMtxRotateVec, matrix, axisA, rotatedVec.ptr()->data());

    const f32 zeroConst = readGuestF32(kDecompZeroAddr);
    const f32 halfConst = readGuestF32(kDecompHalfAddr);
    const f32 threeConst = readGuestF32(kDecompThreeAddr);
    const f32 oneConst = readGuestF32(kDecompOneAddr);
    const f32 minOnePlusDot = readGuestF32(kDecompMinOnePlusDotAddr);
    const f32 quarterConst = readGuestF32(kDecompQuarterAddr);
    const f32 negOneConst = readGuestF32(kDecompNegOneAddr);
    const f32 negPiConst = readGuestF32(kDecompNegPiAddr);
    const f32 twoPiConst = readGuestF32(kDecompTwoPiAddr);
    const f32 piConst = readGuestF32(kDecompPiAddr);

    normalizeVec3Yxz(rotatedVec.ptr()->data(), zeroConst, threeConst, halfConst);
    callVoid(kFnVec3Cross, axisA, rotatedVec.ptr()->data(), crossVec.ptr()->data());

    const f32 dotA = dotVec3PsOrder(axisA, rotatedVec.ptr()->data());
    const f32 onePlusDot = dotA + oneConst;
    if (!(onePlusDot > minOnePlusDot)) {
        writeF32(addGuestOffset(outAngles, 0x04u), zeroConst);
        writeF32(addGuestOffset(outAngles, 0x00u), zeroConst);
        writeF32(addGuestOffset(outAngles, 0x08u), zeroConst);
        return 0u;
    }

    const f32 twoPlusTwoDot = onePlusDot + onePlusDot;
    const f32 swingScale =
        twoPlusTwoDot > zeroConst ? invSqrt(twoPlusTwoDot, threeConst, halfConst) : zeroConst;
    const f32 dotC = dotVec3PsOrder(axisC, rotatedVec.ptr()->data());
    const f32 swingX = readF32(addGuestOffsetConst(crossVec.ptr()->data(), 0x00u)) * swingScale;
    const f32 swingY = readF32(addGuestOffsetConst(crossVec.ptr()->data(), 0x04u)) * swingScale;
    const f32 swingZ = readF32(addGuestOffsetConst(crossVec.ptr()->data(), 0x08u)) * swingScale;
    const f32 swingW = (twoPlusTwoDot * swingScale) * halfConst;
    writeVec4(swingQuat.ptr()->data(), {swingX, swingY, swingZ, swingW});

    const f32 angle0Half = callF32(kFnAtan2f, negF32Bits(dotC), onePlusDot);
    writeF32(addGuestOffset(outAngles, 0x00u), angle0Half + angle0Half);

    const f32 dotB = dotVec3PsOrder(axisB, rotatedVec.ptr()->data());
    const f32 angle1Half = callF32(kFnAtan2f, dotB, onePlusDot);
    writeF32(addGuestOffset(outAngles, 0x04u), angle1Half + angle1Half);

    const f32 m00 = readF32(addGuestOffsetConst(matrix, 0x00u));
    const f32 m11 = readF32(addGuestOffsetConst(matrix, 0x14u));
    const f32 m22 = readF32(addGuestOffsetConst(matrix, 0x28u));
    const f32 diagW = quarterConst * (((m00 + m11) + m22) + oneConst);
    const f32 diagX = std::fmaf(-halfConst, m11 + m22, diagW);
    const f32 diagY = std::fmaf(-halfConst, m22 + m00, diagW);
    const f32 diagZ = std::fmaf(-halfConst, m00 + m11, diagW);

    u32 maxAxis = 3u;
    if (diagW > diagX) {
        if (diagW > diagY) {
            maxAxis = diagW > diagZ ? 0u : 3u;
        } else if (diagY > diagZ) {
            maxAxis = 2u;
        }
    } else if (diagX > diagY) {
        maxAxis = diagX > diagZ ? 1u : 3u;
    } else if (diagY > diagZ) {
        maxAxis = 2u;
    }

    const f32 m01 = readF32(addGuestOffsetConst(matrix, 0x04u));
    const f32 m02 = readF32(addGuestOffsetConst(matrix, 0x08u));
    const f32 m10 = readF32(addGuestOffsetConst(matrix, 0x10u));
    const f32 m12 = readF32(addGuestOffsetConst(matrix, 0x18u));
    const f32 m20 = readF32(addGuestOffsetConst(matrix, 0x20u));
    const f32 m21 = readF32(addGuestOffsetConst(matrix, 0x24u));

    if (maxAxis == 0u) {
        const f32 inv = diagW > zeroConst ? invSqrt(diagW, threeConst, halfConst) : zeroConst;
        const f32 recip = inv * quarterConst;
        writeVec4(baseQuat.ptr()->data(),
                  {(m21 - m12) * recip, (m02 - m20) * recip, (m10 - m01) * recip, diagW * inv});
    } else if (maxAxis == 1u) {
        const f32 inv = diagX > zeroConst ? invSqrt(diagX, threeConst, halfConst) : zeroConst;
        const f32 recip = inv * quarterConst;
        writeVec4(baseQuat.ptr()->data(),
                  {diagX * inv, (m01 + m10) * recip, (m02 + m20) * recip, (m21 - m12) * recip});
    } else if (maxAxis == 2u) {
        const f32 inv = diagY > zeroConst ? invSqrt(diagY, threeConst, halfConst) : zeroConst;
        const f32 recip = inv * quarterConst;
        writeVec4(baseQuat.ptr()->data(),
                  {(m01 + m10) * recip, diagY * inv, (m12 + m21) * recip, (m02 - m20) * recip});
    } else {
        const f32 inv = diagZ > zeroConst ? invSqrt(diagZ, threeConst, halfConst) : zeroConst;
        const f32 recip = inv * quarterConst;
        writeVec4(baseQuat.ptr()->data(),
                  {(m20 + m02) * recip, (m21 + m12) * recip, diagZ * inv, (m10 - m01) * recip});
    }

    callVoid(kFnQuatInverse, swingQuat.ptr()->data(), swingInvQuat.ptr()->data());
    callVoid(kFnQuatMul, twistQuat.ptr()->data(), swingInvQuat.ptr()->data(),
             baseQuat.ptr()->data());

    f32 twistW = readF32(addGuestOffsetConst(twistQuat.ptr()->data(), 0x0cu));
    if (twistW < negOneConst) {
        twistW = negOneConst;
    } else if (twistW > oneConst) {
        twistW = oneConst;
    }

    const f32 angle2Half = callF32(kFnAcosf, twistW);
    f32 angle2 = angle2Half + angle2Half;
    writeF32(addGuestOffset(outAngles, 0x08u), angle2);

    const f32 twistAxisDot = dotVec3PsOrder(axisA, twistQuat.ptr()->data());
    if (twistAxisDot < zeroConst) {
        angle2 = negF32Bits(angle2);
        writeF32(addGuestOffset(outAngles, 0x08u), angle2);
    }
    if (angle2 < negPiConst) {
        angle2 += twoPiConst;
        writeF32(addGuestOffset(outAngles, 0x08u), angle2);
    }
    if (angle2 > piConst) {
        writeF32(addGuestOffset(outAngles, 0x08u), angle2 - twoPiConst);
    }
    return 1u;
#else
    (void)outAngles;
    (void)matrix;
    (void)axisA;
    (void)axisB;
    (void)axisC;
    return 0u;
#endif
}

u32 collectBoneRayHits_0380ffb0(u8* self, u8* rigHolder) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03823984p2;

    if (((readU32(addGuestOffsetConst(self, 0x64u)) >> 3u) & 1u) != 0u) {
        return 0u;
    }

    writeU8(addGuestOffset(self, 0x82u), 0u);
    u8* const skel = callPtr(kFnGetSkelFromHolder, rigHolder);

    botw::GuestLocal<std::array<u8, 0x98>> query;
    botw::GuestLocal<std::array<u8, 0x48>> boneCtx;
    botw::GuestLocal<std::array<u8, 12>> parentPos;
    botw::GuestLocal<std::array<u8, 12>> childPos;
    botw::GuestLocal<std::array<u8, 12>> segStart;
    botw::GuestLocal<std::array<u8, 12>> segEnd;
    botw::GuestLocal<HkArrayS16> childBones;
    botw::GuestLocal<botw::be<u32>> queryArg;

    *queryArg.ptr() = 15u;
    callVoid(kFnRayQueryInit, query.ptr()->data(), readPtr(addGuestOffsetConst(self, 0x10u)),
             queryArg.ptr());
    writeQueryFlag(query.ptr()->data(), kFnRayQuerySetMode, 2u);
    writeQueryFlag(query.ptr()->data(), kFnRayQueryAddMask, 8u);
    writeQueryFlag(query.ptr()->data(), kFnRayQueryAddMask, 10u);
    writeQueryFlag(query.ptr()->data(), kFnRayQueryAddMask, 9u);
    writeQueryFlag(query.ptr()->data(), kFnRayQueryAddMask, 12u);
    writeQueryFlag(query.ptr()->data(), kFnRayQueryAddMask, 2u);
    writeQueryFlag(query.ptr()->data(), kFnRayQueryAddMask, 0u);
    writeU32(addGuestOffset(query.ptr()->data(), 0x54u), 2u);
    writeQueryFlag(query.ptr()->data(), kFnRayQuerySetFlag, 1u);

    u8* rootBone = readPtr(addGuestOffsetConst(self, 0x7cu));
    if (rootBone == nullptr) {
        rootBone = readPtr(readPtr(addGuestOffsetConst(self, 0x18u)));
    }
    callVoid(kFnInitBoneCtx, boneCtx.ptr()->data(), rootBone);

    const u32 initStateCount = readU32(addGuestOffsetConst(self, 0x24u));
    u8* const initStateArr = readPtr(addGuestOffsetConst(self, 0x28u));
    for (u32 idx = 0u; idx < initStateCount; ++idx) {
        writeU32(addGuestOffset(initStateArr, idx * 4u), 0u);
    }

    const s32 startIdx = readPtr(addGuestOffsetConst(self, 0x7cu)) == nullptr ? 1 : 0;
    const s32 boneCount = readS32(addGuestOffsetConst(self, 0x14u));

    if (startIdx < boneCount) {
        const f32 zeroConst = readGuestF32(kBasisZeroAddr);
        const f32 halfConst = readGuestF32(kBasisHalfAddr);
        const f32 threeConst = readGuestF32(kBasisThreeAddr);

        for (s32 boneIdxSigned = startIdx; boneIdxSigned < boneCount; ++boneIdxSigned) {
            const u32 boneIdx = static_cast<u32>(boneIdxSigned);
            u8* const stateEntry = getBufferElem(addGuestOffsetConst(self, 0x24u), boneIdx, 4u);
            if (readU32(stateEntry) == 2u) {
                continue;
            }

            u16 parentIdx = 0u;
            u8* parentBody = nullptr;
            u8* childBody = nullptr;
            if (boneIdx == 0u && readPtr(addGuestOffsetConst(self, 0x7cu)) != nullptr) {
                parentBody = readPtr(addGuestOffsetConst(self, 0x7cu));
                childBody = readPtr(readPtr(addGuestOffsetConst(self, 0x18u)));
                if (childBody == nullptr) {
                    continue;
                }
            } else {
                const u8* const parentIndices = readPtr(addGuestOffsetConst(skel, 0x0cu));
                parentIdx = readU16(addGuestOffsetConst(parentIndices, boneIdx * 2u));
                parentBody = readPtr(getBufferElem(addGuestOffsetConst(self, 0x14u),
                                                   static_cast<u32>(parentIdx), 4u));
                childBody = readPtr(getBufferElem(addGuestOffsetConst(self, 0x14u), boneIdx, 4u));
                if (parentBody == nullptr || childBody == nullptr) {
                    continue;
                }
            }

            if (callU32(kFnGetBodyKind, childBody) == 19u) {
                continue;
            }

            callVoid(kFnGetBodyPos, parentBody, parentPos.ptr()->data());
            callVoid(kFnGetBodyPos, childBody, childPos.ptr()->data());
            if (callU32(kFnCanTestBonePair, self, parentBody, childBody) == 0u) {
                continue;
            }

            const f32 px = readF32(addGuestOffsetConst(parentPos.ptr()->data(), 0x00u));
            const f32 py = readF32(addGuestOffsetConst(parentPos.ptr()->data(), 0x04u));
            const f32 pz = readF32(addGuestOffsetConst(parentPos.ptr()->data(), 0x08u));
            const f32 cx = readF32(addGuestOffsetConst(childPos.ptr()->data(), 0x00u));
            const f32 cy = readF32(addGuestOffsetConst(childPos.ptr()->data(), 0x04u));
            const f32 cz = readF32(addGuestOffsetConst(childPos.ptr()->data(), 0x08u));

            f32 dx = cx - px;
            f32 dy = cy - py;
            f32 dz = cz - pz;
            const f32 lenSq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
            if (lenSq > zeroConst) {
                const f32 inv = invSqrt(lenSq, threeConst, halfConst);
                dx *= inv;
                dy *= inv;
                dz *= inv;
            }

            const f32 rayRadius = readGuestF32(kRayRadiusAddr);
            const f32 offX = dx * rayRadius;
            const f32 offY = dy * rayRadius;
            const f32 offZ = dz * rayRadius;

            writeF32(addGuestOffset(segStart.ptr()->data(), 0x00u), px - offX);
            writeF32(addGuestOffset(segStart.ptr()->data(), 0x04u), py - offY);
            writeF32(addGuestOffset(segStart.ptr()->data(), 0x08u), pz - offZ);
            writeF32(addGuestOffset(segEnd.ptr()->data(), 0x00u), cx + offX);
            writeF32(addGuestOffset(segEnd.ptr()->data(), 0x04u), cy + offY);
            writeF32(addGuestOffset(segEnd.ptr()->data(), 0x08u), cz + offZ);

            callVoid(kFnRayQuerySetSeg, query.ptr()->data(), segStart.ptr()->data(),
                     segEnd.ptr()->data());
            callVoid(kFnRayQueryReset, query.ptr()->data());
            callVoid(kFnRayQueryCast, query.ptr()->data(), 0u);

            if (readU8(addGuestOffsetConst(query.ptr()->data(), 0x20u)) == 0u) {
                continue;
            }

            const u32 hitIdx = static_cast<u32>(readU8(addGuestOffsetConst(self, 0x82u)));
            u8* const hitEntry = getBufferElem(addGuestOffsetConst(self, 0x1cu), hitIdx, 28u);
            callVoid(kFnRayQueryGetHitPos, query.ptr()->data(), hitEntry);

            u8* const hitNormal = addGuestOffset(hitEntry, 0x0cu);
            if (callU32(kFnRayQueryGetNormal, query.ptr()->data(), hitNormal) != 0u) {
                normalizeVec3Yxz(hitNormal, zeroConst, threeConst, halfConst);
            } else {
                callVoid(kFnRayQueryGetNormalFallback, query.ptr()->data(), hitNormal);
            }

            bool hasNan = false;
            for (u32 comp = 0u; comp < 6u; ++comp) {
                if (std::isnan(readF32(addGuestOffsetConst(hitEntry, comp * 4u)))) {
                    hasNan = true;
                    break;
                }
            }
            if (hasNan) {
                continue;
            }

            writeU16(addGuestOffset(hitEntry, 0x1au), static_cast<u16>(boneIdx));
            writeU16(addGuestOffset(hitEntry, 0x18u), parentIdx);
            writeU8(addGuestOffset(self, 0x82u),
                    static_cast<u8>(readU8(addGuestOffsetConst(self, 0x82u)) + 1u));
            writeU32(getBufferElem(addGuestOffsetConst(self, 0x24u), boneIdx, 4u), 1u);

            childBones.ptr()->data = nullptr;
            childBones.ptr()->size = 0;
            childBones.ptr()->capAndFlags = kHkDontDeallocate;

            callVoid(kFnCollectChildBones, skel, static_cast<s32>(static_cast<s16>(boneIdx)),
                     childBones.ptr(), 0u);

            const s32 childCount = static_cast<s32>(childBones.ptr()->size);
            if (childCount > 0) {
                const u8* const childData = static_cast<u8*>(childBones.ptr()->data);
                for (s32 childPos = 0; childPos < childCount; ++childPos) {
                    const u32 childIdx = static_cast<u32>(static_cast<s32>(
                        readS16(addGuestOffsetConst(childData, static_cast<u32>(childPos) * 2u))));
                    u8* const childState =
                        getBufferElem(addGuestOffsetConst(self, 0x24u), childIdx, 4u);
                    if (readU32(childState) != 2u) {
                        writeU32(childState, 2u);
                    }
                }
            }

            const u32 capAndFlags = static_cast<u32>(childBones.ptr()->capAndFlags);
            childBones.ptr()->size = 0;
            if ((capAndFlags & kHkDontDeallocate) == 0u) {
                u8* const childData = static_cast<u8*>(childBones.ptr()->data);
                u8* const memRouter = guestPtr(kHkMemoryRouterAddr);
                vcallAt<void>(memRouter, 0x00u, 0x2cu, childData, (capAndFlags & kHkCapMask) * 2u);
            }
        }
    }

    if (readU8(addGuestOffsetConst(self, 0x82u)) != 0u) {
        callVoid(kFnRayQueryDtor, query.ptr()->data(), 2u);
        return 1u;
    }

    const u32 stateCount = readU32(addGuestOffsetConst(self, 0x24u));
    u8* const stateArr = readPtr(addGuestOffsetConst(self, 0x28u));
    constexpr std::array<u32, 4> kClearTags = {8u, 10u, 2u, 0u};
    for (u32 idx = 0u; idx < stateCount; ++idx) {
        writeU32(addGuestOffset(stateArr, idx * 4u), 0u);
        for (const u32 tag : kClearTags) {
            u8* const body = readPtr(getBufferElem(addGuestOffsetConst(self, 0x14u), idx, 4u));
            *queryArg.ptr() = tag;
            callVoid(kFnRemoveBodyTag, body, queryArg.ptr(), 1u);
        }
    }

    writeU32(addGuestOffset(self, 0x64u), readU32(addGuestOffsetConst(self, 0x64u)) | 8u);
    callVoid(kFnRayQueryDtor, query.ptr()->data(), 2u);
    return 0u;
#else
    (void)self;
    (void)rigHolder;
    return 0u;
#endif
}

void applyBonePoseConstraint_0381a93c(u8* self, u8* constraint, f32 blendWeight) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_03823984p2;

    const u32 boneIdx = readU32(addGuestOffsetConst(constraint, 0x28u));
    const u32 entryCount = readU32(addGuestOffsetConst(self, 0x0cu));
    u8* const entries = readPtr(addGuestOffsetConst(self, 0x10u));
    u8* const targetEntry = boneIdx < entryCount ? addGuestOffset(entries, boneIdx * 4u) : entries;

    if (readS16(addGuestOffsetConst(targetEntry, 0x00u)) == -1 ||
        readS16(addGuestOffsetConst(targetEntry, 0x02u)) == -1) {
        return;
    }

    const f32 oneConst = readGuestF32(kConstraintOneAddr);
    const f32 zeroConst = readGuestF32(kConstraintZeroAddr);
    const u32 refIdx = readU32(addGuestOffsetConst(constraint, 0x68u));

    botw::GuestLocal<std::array<u8, 48>> curTransform;
    botw::GuestLocal<std::array<u8, 16>> targetQuat;
    botw::GuestLocal<std::array<u8, 12>> eulerAngles;
    botw::GuestLocal<std::array<u8, 16>> curQuatCopy;
    botw::GuestLocal<std::array<u8, 16>> slerpQuat;

    u8* const rigCtx = readPtr(addGuestOffsetConst(self, 0x04u));
    if (refIdx > 0xfffffffeu) {
        const u8* const src = callPtr(kFnGetBoneWorldTransform, rigCtx, targetEntry);
        copyRawWords(curTransform.ptr()->data(), src, 12u);
    } else if (refIdx == 0xfffffffeu) {
        const u8* const src = callPtr(kFnGetBoneLocalTransform, rigCtx, targetEntry);
        copyRawWords(curTransform.ptr()->data(), src, 12u);
    } else {
        u8* const refEntry = refIdx < entryCount ? addGuestOffset(entries, refIdx * 4u) : entries;
        if (readS16(addGuestOffsetConst(refEntry, 0x00u)) == -1 ||
            readS16(addGuestOffsetConst(refEntry, 0x02u)) == -1) {
            return;
        }
        const u8* const refPose = callPtr(kFnGetBoneLocalTransform, rigCtx, refEntry);
        const u8* const targetPose = callPtr(kFnGetBoneLocalTransform, rigCtx, targetEntry);
        hkQsSetMulInverseMul(curTransform.ptr()->data(), refPose, targetPose, oneConst, zeroConst);
    }

    const std::array<f32, 4> basePos = readVec4(curTransform.ptr()->data());
    std::array<f32, 4> desiredPos = basePos;
    const u8* const posOffsets = addGuestOffsetConst(constraint, 0x94u);

    if (readS32(addGuestOffsetConst(constraint, 0xf8u)) != -1) {
        const f32 delta = callF32(kFnEvalConstraintChannel, self,
                                  readU32(addGuestOffsetConst(constraint, 0xf8u)));
        desiredPos[0] = delta + readF32(addGuestOffsetConst(posOffsets, 0x00u));
    }
    if (readS32(addGuestOffsetConst(constraint, 0x108u)) != -1) {
        const f32 delta = callF32(kFnEvalConstraintChannel, self,
                                  readU32(addGuestOffsetConst(constraint, 0x108u)));
        desiredPos[1] = delta + readF32(addGuestOffsetConst(posOffsets, 0x04u));
    }
    if (readS32(addGuestOffsetConst(constraint, 0x118u)) != -1) {
        const f32 delta = callF32(kFnEvalConstraintChannel, self,
                                  readU32(addGuestOffsetConst(constraint, 0x118u)));
        desiredPos[2] = delta + readF32(addGuestOffsetConst(posOffsets, 0x08u));
    }

    if (blendWeight == oneConst) {
        writeVec4(curTransform.ptr()->data(), desiredPos);
    } else {
        writeVec4(curTransform.ptr()->data(),
                  {
                      std::fmaf(desiredPos[0] - basePos[0], blendWeight, basePos[0]),
                      std::fmaf(desiredPos[1] - basePos[1], blendWeight, basePos[1]),
                      std::fmaf(desiredPos[2] - basePos[2], blendWeight, basePos[2]),
                      std::fmaf(desiredPos[3] - basePos[3], blendWeight, basePos[3]),
                  });
    }

    if (readS32(addGuestOffsetConst(constraint, 0xc8u)) != -1) {
        const f32 angleX = callF32(kFnEvalConstraintChannel, self,
                                   readU32(addGuestOffsetConst(constraint, 0xc8u)));
        const f32 angleY = callF32(kFnEvalConstraintChannel, self,
                                   readU32(addGuestOffsetConst(constraint, 0xd8u)));
        const f32 angleZ = callF32(kFnEvalConstraintChannel, self,
                                   readU32(addGuestOffsetConst(constraint, 0xe8u)));
        writeF32(addGuestOffset(eulerAngles.ptr()->data(), 0x00u), angleX);
        writeF32(addGuestOffset(eulerAngles.ptr()->data(), 0x04u), angleY);
        writeF32(addGuestOffset(eulerAngles.ptr()->data(), 0x08u), angleZ);

        const u32 built =
            callU32(kFnEulerToQuat, targetQuat.ptr()->data(), eulerAngles.ptr()->data(),
                    addGuestOffset(constraint, 0x38u), addGuestOffset(constraint, 0x50u),
                    addGuestOffset(constraint, 0xb0u));
        if (built != 0u) {
            callVoid(kFnQuatMul, targetQuat.ptr()->data(), addGuestOffset(constraint, 0x78u),
                     targetQuat.ptr()->data());
            const f32 lenSq = callF32(kFnVec4LenSq, targetQuat.ptr()->data());
            if (lenSq > zeroConst) {
                const f32 halfConst = readGuestF32(kConstraintHalfAddr);
                const f32 threeConst = readGuestF32(kConstraintThreeAddr);
                const f32 inv = invSqrt(lenSq, threeConst, halfConst);
                const std::array<f32, 4> rawQ = readVec4(targetQuat.ptr()->data());
                writeVec4(targetQuat.ptr()->data(),
                          {rawQ[0] * inv, rawQ[1] * inv, rawQ[2] * inv, rawQ[3] * inv});
            }

            if (blendWeight == oneConst) {
                copyRawWords(addGuestOffset(curTransform.ptr()->data(), 0x10u),
                             targetQuat.ptr()->data(), 4u);
            } else {
                copyRawWords(curQuatCopy.ptr()->data(),
                             addGuestOffsetConst(curTransform.ptr()->data(), 0x10u), 4u);
                callVoid(kFnQuatSlerp, curQuatCopy.ptr()->data(), targetQuat.ptr()->data(),
                         slerpQuat.ptr()->data(), blendWeight);
                copyRawWords(addGuestOffset(curTransform.ptr()->data(), 0x10u),
                             slerpQuat.ptr()->data(), 4u);
            }
        }
    }

    if (refIdx > 0xfffffffeu) {
        callVoid(kFnSetBoneWorldTransform, rigCtx, targetEntry, curTransform.ptr()->data());
    } else if (refIdx == 0xfffffffeu) {
        callVoid(kFnSetBoneLocalTransform, rigCtx, targetEntry, curTransform.ptr()->data(), 1u);
    } else {
        u8* const refEntry = refIdx < entryCount ? addGuestOffset(entries, refIdx * 4u) : entries;
        const u8* const refPose = callPtr(kFnGetBoneLocalTransform, rigCtx, refEntry);
        hkQsSetMul(curTransform.ptr()->data(), refPose, curTransform.ptr()->data());
        callVoid(kFnSetBoneLocalTransform, rigCtx, targetEntry, curTransform.ptr()->data(), 1u);
    }
#else
    (void)self;
    (void)constraint;
    (void)blendWeight;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x0381e3fc, &ksys::decomposeMatrixToAngles_0381e3fc);
BOTW_EXPORT(0x0380ffb0, &ksys::collectBoneRayHits_0380ffb0);
BOTW_EXPORT(0x0381a93c, &ksys::applyBonePoseConstraint_0381a93c);
