#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_037d29dc {

constexpr u32 kConstAngleEpsAddr = 0x1031ca24u;
constexpr u32 kConstAxisNormEpsAddr = 0x1031ca34u;
constexpr u32 kGlobalVecZeroAddr = 0x10549dd0u;
constexpr u32 kGlobalVecEyAddr = 0x10549de8u;

inline u32 loadU32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<u32>>(botw::host_to_guest(base) + offset)->get();
}

inline void storeU32(u8* base, u32 offset, u32 value) {
    botw::guest_to_host<botw::be<u32>>(botw::host_to_guest(base) + offset)->set(value);
}

inline f32 loadF32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<f32>>(botw::host_to_guest(base) + offset)->get();
}

inline void storeF32(u8* base, u32 offset, f32 value) {
    botw::guest_to_host<botw::be<f32>>(botw::host_to_guest(base) + offset)->set(value);
}

inline f32 loadConstF32(u32 addr) { return botw::guest_to_host<const botw::be<f32>>(addr)->get(); }

inline u32 loadGlobalU32(u32 addr) { return botw::guest_to_host<const botw::be<u32>>(addr)->get(); }

inline f32 clearSignBit(f32 value) {
    return std::bit_cast<f32>(std::bit_cast<u32>(value) & 0x7fffffffu);
}

inline f32 flipSignBit(f32 value) {
    return std::bit_cast<f32>(std::bit_cast<u32>(value) ^ 0x80000000u);
}

inline f32 fnmsubF32(f32 a, f32 b, f32 c) { return flipSignBit(std::fma(a, b, -c)); }

inline f32 invSqrt(f32 value) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * 0.5);
    const f32 nr = fnmsubF32(estSq, value, 3.0f);
    return nr * halfEst;
}

inline f32 scaledInvSqrt(f32 value, f32 scale) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 scaled = static_cast<f32>(est * static_cast<f64>(scale));
    const f32 nr = fnmsubF32(estSq, value, 3.0f);
    const f32 halfScaled = scaled * 0.5f;
    return nr * halfScaled;
}

inline void copyVec3Bits(u8* dst, const u8* src) {
    storeU32(dst, 0u, loadU32(src, 0u));
    storeU32(dst, 4u, loadU32(src, 4u));
    storeU32(dst, 8u, loadU32(src, 8u));
}

inline void copyGlobalVec3Bits(u8* dst, u32 globalAddr) {
    storeU32(dst, 0u, loadGlobalU32(globalAddr));
    storeU32(dst, 4u, loadGlobalU32(globalAddr + 4u));
    storeU32(dst, 8u, loadGlobalU32(globalAddr + 8u));
}

inline void extractAxisAngleFromRotation33(u8* outAxis, u8* outAngle, f32 m00, f32 m01, f32 m02,
                                           f32 m10, f32 m11, f32 m12, f32 m20, f32 m21, f32 m22,
                                           const u8* defaultAxis) {
    const f32 sum01 = m00 + m11;
    const f32 sum012 = sum01 + m22;
    const f32 sum20 = m22 + m00;
    const f32 sum12 = m11 + m22;

    const f32 tr = 0.25f * (sum012 + 1.0f);
    const f32 dx = fnmsubF32(0.5f, sum12, tr);
    const f32 dy = fnmsubF32(0.5f, sum20, tr);
    const f32 dz = fnmsubF32(0.5f, sum01, tr);

    s32 dominant = 3;
    if (tr > dx) {
        if (tr > dy) {
            dominant = (tr > dz) ? 0 : 3;
        } else {
            dominant = (dy > dz) ? 2 : 3;
        }
    } else if (dx > dy) {
        dominant = (dx > dz) ? 1 : 3;
    } else {
        dominant = (dy > dz) ? 2 : 3;
    }

    f32 qx = 0.0f;
    f32 qy = 0.0f;
    f32 qz = 0.0f;
    f32 qw = 0.0f;

    if (dominant == 0) {
        const f32 inv = (tr > 0.0f) ? invSqrt(tr) : 0.0f;
        qw = tr * inv;
        const f32 scale = inv * 0.25f;
        qx = (m21 - m12) * scale;
        qy = (m02 - m20) * scale;
        qz = (m10 - m01) * scale;
    } else if (dominant == 1) {
        const f32 inv = (dx > 0.0f) ? invSqrt(dx) : 0.0f;
        qx = dx * inv;
        const f32 scale = inv * 0.25f;
        qw = (m21 - m12) * scale;
        qy = (m01 + m10) * scale;
        qz = (m02 + m20) * scale;
    } else if (dominant == 2) {
        const f32 inv = (dy > 0.0f) ? invSqrt(dy) : 0.0f;
        qy = dy * inv;
        const f32 scale = inv * 0.25f;
        qw = (m02 - m20) * scale;
        qz = (m12 + m21) * scale;
        qx = (m10 + m01) * scale;
    } else {
        const f32 inv = (dz > 0.0f) ? invSqrt(dz) : 0.0f;
        qz = dz * inv;
        const f32 scale = inv * 0.25f;
        qw = (m10 - m01) * scale;
        qx = (m20 + m02) * scale;
        qy = (m21 + m12) * scale;
    }

    botw::GuestLocal<std::array<u8, 16>> quatBuf;
    u8* quatPtr = quatBuf.ptr()->data();
    storeF32(quatPtr, 0u, qx);
    storeF32(quatPtr, 4u, qy);
    storeF32(quatPtr, 8u, qz);
    storeF32(quatPtr, 12u, qw);

    const f32 quatLenSq = botw::abi::call<f32>(0x0208dcd4u, quatPtr);
    if (quatLenSq > 0.0f) {
        const f32 inv = invSqrt(quatLenSq);
        storeF32(quatPtr, 0u, loadF32(quatPtr, 0u) * inv);
        storeF32(quatPtr, 4u, loadF32(quatPtr, 4u) * inv);
        storeF32(quatPtr, 8u, loadF32(quatPtr, 8u) * inv);
        storeF32(quatPtr, 12u, loadF32(quatPtr, 12u) * inv);
        qx = loadF32(quatPtr, 0u);
        qy = loadF32(quatPtr, 4u);
        qz = loadF32(quatPtr, 8u);
        qw = loadF32(quatPtr, 12u);
    }

    const f32 axisLenSq = std::fma(qz, qz, std::fma(qx, qx, qy * qy));
    storeF32(outAxis, 8u, qz);
    storeF32(outAxis, 4u, qy);
    storeF32(outAxis, 0u, qx);
    if (axisLenSq > 0.0f) {
        const f32 inv = invSqrt(axisLenSq);
        const f32 ax = loadF32(outAxis, 0u) * inv;
        const f32 ay = loadF32(outAxis, 4u) * inv;
        const f32 az = loadF32(outAxis, 8u) * inv;
        storeF32(outAxis, 8u, az);
        storeF32(outAxis, 0u, ax);
        storeF32(outAxis, 4u, ay);
    }

    if (qw < 0.0f) {
        const f32 ax = loadF32(outAxis, 0u) * -1.0f;
        const f32 ay = loadF32(outAxis, 4u) * -1.0f;
        const f32 az = flipSignBit(loadF32(outAxis, 8u));
        storeF32(outAxis, 8u, az);
        storeF32(outAxis, 0u, ax);
        storeF32(outAxis, 4u, ay);
    }

    const f32 ax = loadF32(outAxis, 0u);
    const f32 ay = loadF32(outAxis, 4u);
    const f32 az = loadF32(outAxis, 8u);
    f32 axisNorm = std::fma(az, az, std::fma(ax, ax, ay * ay));
    if (axisNorm > 0.0f) {
        const f32 inv = invSqrt(axisNorm);
        storeF32(outAxis, 0u, loadF32(outAxis, 0u) * inv);
        storeF32(outAxis, 4u, loadF32(outAxis, 4u) * inv);
        storeF32(outAxis, 8u, loadF32(outAxis, 8u) * inv);
        axisNorm = axisNorm * inv;
    }

    if (axisNorm > loadConstF32(kConstAxisNormEpsAddr)) {
        f32 clampedW = clearSignBit(qw);
        if (clampedW > 1.0f)
            clampedW = 1.0f;
        const f32 halfAngle = botw::abi::call<f32>(0x04211114u, clampedW);
        storeF32(outAngle, 0u, halfAngle + halfAngle);
    } else {
        copyVec3Bits(outAxis, defaultAxis);
        storeF32(outAngle, 0u, 0.0f);
    }
}

} // namespace detail_037d29dc
#endif

bool approachVector3(u8* curVec, const u8* targetVec, f32 ratio, f32 maxStep, f32 minStep) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_037d29dc;

    if (ratio < 0.0f || ratio > 1.0f)
        return false;

    botw::GuestLocal<std::array<u8, 12>> normCurBuf;
    botw::GuestLocal<std::array<u8, 12>> normTargetBuf;
    u8* normCur = normCurBuf.ptr()->data();
    u8* normTarget = normTargetBuf.ptr()->data();

    copyVec3Bits(normCur, curVec);
    copyVec3Bits(normTarget, targetVec);

    const f32 cx = loadF32(normCur, 0u);
    const f32 cy = loadF32(normCur, 4u);
    const f32 cz = loadF32(normCur, 8u);
    f32 curLen = std::fma(cz, cz, std::fma(cx, cx, cy * cy));
    if (curLen > 0.0f) {
        const f32 inv = invSqrt(curLen);
        storeF32(normCur, 0u, loadF32(normCur, 0u) * inv);
        storeF32(normCur, 4u, loadF32(normCur, 4u) * inv);
        storeF32(normCur, 8u, loadF32(normCur, 8u) * inv);
        curLen = curLen * inv;
    }

    const f32 tx = loadF32(normTarget, 0u);
    const f32 ty = loadF32(normTarget, 4u);
    const f32 tz = loadF32(normTarget, 8u);
    f32 targetLen = std::fma(tz, tz, std::fma(tx, tx, ty * ty));
    if (targetLen > 0.0f) {
        const f32 inv = invSqrt(targetLen);
        storeF32(normTarget, 0u, loadF32(normTarget, 0u) * inv);
        storeF32(normTarget, 4u, loadF32(normTarget, 4u) * inv);
        storeF32(normTarget, 8u, loadF32(normTarget, 8u) * inv);
        targetLen = targetLen * inv;
    }

    botw::GuestLocal<std::array<u8, 12>> rotAxisBuf;
    botw::GuestLocal<botw::be<f32>> rotAngleLocal;
    botw::abi::call<void>(0x037cd9b8u, rotAxisBuf.ptr()->data(), rotAngleLocal.ptr(), curVec,
                          targetVec, botw::guest_to_host<const u8>(kGlobalVecEyAddr));

    const f32 angle = rotAngleLocal.ptr()->get();
    if (angle < loadConstF32(kConstAngleEpsAddr)) {
        botw::GuestLocal<std::array<u8, 12>> diffBuf;
        u8* diff = diffBuf.ptr()->data();
        storeF32(diff, 0u, loadF32(targetVec, 0u) - loadF32(curVec, 0u));
        storeF32(diff, 4u, loadF32(targetVec, 4u) - loadF32(curVec, 4u));
        storeF32(diff, 8u, loadF32(targetVec, 8u) - loadF32(curVec, 8u));

        const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, diff);
        if (!(dist > minStep)) {
            copyVec3Bits(curVec, targetVec);
            return true;
        }

        const f32 distRepeat = botw::abi::call<f32>(0x03c6fcf0u, diff);
        const f32 step = distRepeat * ratio;
        f32 sx = loadF32(diff, 0u);
        f32 sy = loadF32(diff, 4u);
        f32 sz = loadF32(diff, 8u);

        if (step > maxStep) {
            const f32 diffLenSq = std::fma(sz, sz, std::fma(sx, sx, sy * sy));
            if (diffLenSq > 0.0f) {
                const f32 scale = scaledInvSqrt(diffLenSq, maxStep);
                sx *= scale;
                sy *= scale;
                sz *= scale;
            }
        } else if (step < minStep) {
            const f32 diffLenSq = std::fma(sz, sz, std::fma(sx, sx, sy * sy));
            if (diffLenSq > 0.0f) {
                const f32 scale = scaledInvSqrt(diffLenSq, minStep);
                sx *= scale;
                sy *= scale;
                sz *= scale;
            }
        } else {
            sx *= ratio;
            sy *= ratio;
            sz *= ratio;
        }

        storeF32(curVec, 0u, loadF32(curVec, 0u) + sx);
        storeF32(curVec, 4u, loadF32(curVec, 4u) + sy);
        storeF32(curVec, 8u, loadF32(curVec, 8u) + sz);
        return false;
    }

    f32 stepAngle = angle * ratio;
    if (stepAngle < minStep) {
        copyVec3Bits(curVec, targetVec);
        return true;
    }

    f32 effRatio = ratio;
    if (stepAngle > maxStep) {
        stepAngle = maxStep;
        effRatio = maxStep / angle;
    }

    storeF32(curVec, 4u, loadF32(normCur, 4u));
    storeF32(curVec, 8u, loadF32(normCur, 8u));
    storeF32(curVec, 0u, loadF32(normCur, 0u));

    botw::GuestLocal<std::array<u8, 36>> rotMtxBuf;
    u8* rotMtx = rotMtxBuf.ptr()->data();
    botw::abi::call<void>(0x0203d528u, rotMtx, rotAxisBuf.ptr()->data(), stepAngle);

    const f32 vx = loadF32(curVec, 0u);
    const f32 vy = loadF32(curVec, 4u);
    const f32 vz = loadF32(curVec, 8u);
    const f32 nx = std::fma(loadF32(rotMtx, 8u), vz,
                            std::fma(loadF32(rotMtx, 0u), vx, loadF32(rotMtx, 4u) * vy));
    const f32 ny = std::fma(loadF32(rotMtx, 20u), vz,
                            std::fma(loadF32(rotMtx, 12u), vx, loadF32(rotMtx, 16u) * vy));
    const f32 nz = std::fma(loadF32(rotMtx, 32u), vz,
                            std::fma(loadF32(rotMtx, 24u), vx, loadF32(rotMtx, 28u) * vy));

    const f32 rotLenSq = std::fma(nz, nz, std::fma(nx, nx, ny * ny));
    storeF32(curVec, 0u, nx);
    storeF32(curVec, 8u, nz);
    storeF32(curVec, 4u, ny);

    if (rotLenSq > 0.0f) {
        const f32 inv = invSqrt(rotLenSq);
        storeF32(curVec, 8u, loadF32(curVec, 8u) * inv);
        storeF32(curVec, 0u, loadF32(curVec, 0u) * inv);
        storeF32(curVec, 4u, loadF32(curVec, 4u) * inv);
    }

    const f32 finalLen = std::fma(curLen, 1.0f - effRatio, targetLen * effRatio);
    storeF32(curVec, 0u, loadF32(curVec, 0u) * finalLen);
    storeF32(curVec, 4u, loadF32(curVec, 4u) * finalLen);
    storeF32(curVec, 8u, loadF32(curVec, 8u) * finalLen);
    return false;
#else
    (void)curVec;
    (void)targetVec;
    (void)ratio;
    (void)maxStep;
    (void)minStep;
    return false;
#endif
}

void calcMatrix33DiffAxisAngle(u8* outAxis, u8* outAngle, const u8* mtxA, const u8* mtxB,
                               const u8* defaultAxis) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_037d29dc;

    botw::GuestLocal<std::array<u8, 36>> invABuf;
    u8* invA = invABuf.ptr()->data();
    botw::abi::call<void>(0x020dbe78u, invA, mtxA);

    const f32 b0 = loadF32(mtxB, 0u);
    const f32 b1 = loadF32(mtxB, 4u);
    const f32 b2 = loadF32(mtxB, 8u);
    const f32 b3 = loadF32(mtxB, 12u);
    const f32 b4 = loadF32(mtxB, 16u);
    const f32 b5 = loadF32(mtxB, 20u);
    const f32 b6 = loadF32(mtxB, 24u);
    const f32 b7 = loadF32(mtxB, 28u);
    const f32 b8 = loadF32(mtxB, 32u);

    const f32 a0 = loadF32(invA, 0u);
    const f32 a1 = loadF32(invA, 4u);
    const f32 a2 = loadF32(invA, 8u);
    const f32 a3 = loadF32(invA, 12u);
    const f32 a4 = loadF32(invA, 16u);
    const f32 a5 = loadF32(invA, 20u);
    const f32 a6 = loadF32(invA, 24u);
    const f32 a7 = loadF32(invA, 28u);
    const f32 a8 = loadF32(invA, 32u);

    const f32 m00 = std::fma(b6, a2, std::fma(b3, a1, b0 * a0));
    const f32 m01 = std::fma(b7, a2, std::fma(b4, a1, b1 * a0));
    const f32 m02 = std::fma(a2, b8, std::fma(a0, b2, a1 * b5));

    const f32 m10 = std::fma(b6, a5, std::fma(b3, a4, b0 * a3));
    const f32 m11 = std::fma(b7, a5, std::fma(b4, a4, b1 * a3));
    const f32 m12 = std::fma(a5, b8, std::fma(a3, b2, a4 * b5));

    const f32 m20 = std::fma(b6, a8, std::fma(b3, a7, b0 * a6));
    const f32 m21 = std::fma(b7, a8, std::fma(b4, a7, b1 * a6));
    const f32 m22 = std::fma(a8, b8, std::fma(a6, b2, a7 * b5));

    extractAxisAngleFromRotation33(outAxis, outAngle, m00, m01, m02, m10, m11, m12, m20, m21, m22,
                                   defaultAxis);
#else
    (void)outAxis;
    (void)outAngle;
    (void)mtxA;
    (void)mtxB;
    (void)defaultAxis;
#endif
}

void calcMatrix34DiffAxisAngleLeft(u8* outAxis, u8* outAngle, const u8* mtxA, const u8* mtxB,
                                   const u8* defaultAxis) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_037d29dc;

    botw::GuestLocal<std::array<u8, 48>> tmpMtxBuf;
    u8* tmpMtx = tmpMtxBuf.ptr()->data();
    botw::abi::call<void>(0x03c6ff74u, mtxA, tmpMtx);
    botw::abi::call<void>(0x03c6fe90u, tmpMtx, mtxB, tmpMtx);

    extractAxisAngleFromRotation33(outAxis, outAngle, loadF32(tmpMtx, 0u), loadF32(tmpMtx, 4u),
                                   loadF32(tmpMtx, 8u), loadF32(tmpMtx, 16u), loadF32(tmpMtx, 20u),
                                   loadF32(tmpMtx, 24u), loadF32(tmpMtx, 32u), loadF32(tmpMtx, 36u),
                                   loadF32(tmpMtx, 40u), defaultAxis);
#else
    (void)outAxis;
    (void)outAngle;
    (void)mtxA;
    (void)mtxB;
    (void)defaultAxis;
#endif
}

void calcMatrix34DiffAxisAngleRight(u8* outAxis, u8* outAngle, const u8* mtxA, const u8* mtxB,
                                    const u8* defaultAxis) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_037d29dc;

    botw::GuestLocal<std::array<u8, 48>> tmpMtxBuf;
    u8* tmpMtx = tmpMtxBuf.ptr()->data();
    botw::abi::call<void>(0x03c6ff74u, mtxA, tmpMtx);
    botw::abi::call<void>(0x03c6fe90u, mtxB, tmpMtx, tmpMtx);

    extractAxisAngleFromRotation33(outAxis, outAngle, loadF32(tmpMtx, 0u), loadF32(tmpMtx, 4u),
                                   loadF32(tmpMtx, 8u), loadF32(tmpMtx, 16u), loadF32(tmpMtx, 20u),
                                   loadF32(tmpMtx, 24u), loadF32(tmpMtx, 32u), loadF32(tmpMtx, 36u),
                                   loadF32(tmpMtx, 40u), defaultAxis);
#else
    (void)outAxis;
    (void)outAngle;
    (void)mtxA;
    (void)mtxB;
    (void)defaultAxis;
#endif
}

bool approachMatrix34(u8* outMtx, const u8* curMtx, const u8* targetMtx, f32 ratio, f32 maxAngle,
                      f32 minAngle, f32 maxPosStep, f32 minPosStep) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_037d29dc;

    const f32 targetPosY = loadF32(targetMtx, 28u);
    const f32 targetPosX = loadF32(targetMtx, 12u);
    const f32 curPosZ = loadF32(curMtx, 44u);
    const f32 targetPosZ = loadF32(targetMtx, 44u);
    const f32 curPosY = loadF32(curMtx, 28u);
    const f32 curPosX = loadF32(curMtx, 12u);

    botw::GuestLocal<std::array<u8, 12>> posDiffBuf;
    u8* posDiff = posDiffBuf.ptr()->data();
    storeF32(posDiff, 0u, targetPosX - curPosX);
    storeF32(posDiff, 4u, targetPosY - curPosY);
    storeF32(posDiff, 8u, targetPosZ - curPosZ);

    f32 newPosX = targetPosX;
    f32 newPosY = targetPosY;
    f32 newPosZ = targetPosZ;

    const f32 posDist = botw::abi::call<f32>(0x03c6fcf0u, posDiff);
    if (posDist > minPosStep) {
        const f32 posDistRepeat = botw::abi::call<f32>(0x03c6fcf0u, posDiff);
        const f32 posStep = posDistRepeat * ratio;
        f32 dx = loadF32(posDiff, 0u);
        f32 dy = loadF32(posDiff, 4u);
        f32 dz = loadF32(posDiff, 8u);

        if (posStep > maxPosStep) {
            const f32 diffLenSq = std::fma(dz, dz, std::fma(dx, dx, dy * dy));
            if (diffLenSq > 0.0f) {
                const f32 scale = scaledInvSqrt(diffLenSq, maxPosStep);
                dx *= scale;
                dy *= scale;
                dz *= scale;
            }
        } else if (posStep < minPosStep) {
            const f32 diffLenSq = std::fma(dz, dz, std::fma(dx, dx, dy * dy));
            if (diffLenSq > 0.0f) {
                const f32 scale = scaledInvSqrt(diffLenSq, minPosStep);
                dx *= scale;
                dy *= scale;
                dz *= scale;
            }
        } else {
            dx *= ratio;
            dy *= ratio;
            dz *= ratio;
        }

        newPosX = curPosX + dx;
        newPosY = curPosY + dy;
        newPosZ = curPosZ + dz;
    }

    botw::GuestLocal<std::array<u8, 12>> rotAxisBuf;
    botw::GuestLocal<std::array<u8, 12>> rotVecBuf;
    u8* rotAxis = rotAxisBuf.ptr()->data();
    u8* rotVec = rotVecBuf.ptr()->data();
    copyGlobalVec3Bits(rotAxis, kGlobalVecEyAddr);
    copyGlobalVec3Bits(rotVec, kGlobalVecZeroAddr);

    botw::abi::call<void>(0x037cf558u, rotVec, curMtx, targetMtx,
                          botw::guest_to_host<const u8>(kGlobalVecEyAddr));

    const f32 rx = loadF32(rotVec, 0u);
    const f32 ry = loadF32(rotVec, 4u);
    const f32 rz = loadF32(rotVec, 8u);
    storeF32(rotAxis, 0u, rx);
    storeF32(rotAxis, 4u, ry);
    storeF32(rotAxis, 8u, rz);

    f32 rotAngle = std::fma(rz, rz, std::fma(rx, rx, ry * ry));
    if (rotAngle > 0.0f) {
        const f32 inv = invSqrt(rotAngle);
        storeF32(rotAxis, 0u, loadF32(rotAxis, 0u) * inv);
        storeF32(rotAxis, 4u, loadF32(rotAxis, 4u) * inv);
        storeF32(rotAxis, 8u, loadF32(rotAxis, 8u) * inv);
        rotAngle = rotAngle * inv;
    }

    const f32 signF = (rotAngle > 0.0f) ? 1.0f : -1.0f;
    if (rotAngle < minAngle) {
        botw::abi::call<void>(0x03c6fe5cu, targetMtx, outMtx);
        return true;
    }

    f32 absScaled = clearSignBit(rotAngle * ratio);
    f32 stepAngle = 0.0f;
    if (absScaled < minAngle) {
        stepAngle = signF * minAngle;
    } else {
        if (absScaled > maxAngle)
            absScaled = maxAngle;
        stepAngle = signF * absScaled;
    }

    botw::GuestLocal<std::array<u8, 36>> rotMtxBuf;
    u8* rotMtx = rotMtxBuf.ptr()->data();
    botw::abi::call<void>(0x0203d528u, rotMtx, rotAxis, stepAngle);

    const f32 r00 = loadF32(rotMtx, 0u);
    const f32 r01 = loadF32(rotMtx, 4u);
    const f32 r02 = loadF32(rotMtx, 8u);
    const f32 r10 = loadF32(rotMtx, 12u);
    const f32 r11 = loadF32(rotMtx, 16u);
    const f32 r12 = loadF32(rotMtx, 20u);
    const f32 r20 = loadF32(rotMtx, 24u);
    const f32 r21 = loadF32(rotMtx, 28u);
    const f32 r22 = loadF32(rotMtx, 32u);

    const f32 c00 = loadF32(curMtx, 0u);
    const f32 c01 = loadF32(curMtx, 4u);
    const f32 c02 = loadF32(curMtx, 8u);
    const u32 c03Bits = loadU32(curMtx, 12u);
    storeF32(outMtx, 8u, std::fma(c02, r22, std::fma(c00, r02, c01 * r12)));
    storeU32(outMtx, 12u, c03Bits);
    storeF32(outMtx, 0u, std::fma(r20, c02, std::fma(r10, c01, r00 * c00)));
    storeF32(outMtx, 4u, std::fma(r21, c02, std::fma(r11, c01, r01 * c00)));

    const f32 c10 = loadF32(curMtx, 16u);
    const f32 c11 = loadF32(curMtx, 20u);
    const f32 c12 = loadF32(curMtx, 24u);
    const u32 c13Bits = loadU32(curMtx, 28u);
    storeF32(outMtx, 24u, std::fma(c12, r22, std::fma(c10, r02, c11 * r12)));
    storeF32(outMtx, 16u, std::fma(r20, c12, std::fma(r10, c11, r00 * c10)));
    storeF32(outMtx, 20u, std::fma(r21, c12, std::fma(r11, c11, r01 * c10)));
    storeU32(outMtx, 28u, c13Bits);

    const f32 c20 = loadF32(curMtx, 32u);
    const f32 c21 = loadF32(curMtx, 36u);
    const f32 c22 = loadF32(curMtx, 40u);
    storeF32(outMtx, 32u, std::fma(r20, c22, std::fma(r10, c21, r00 * c20)));
    storeF32(outMtx, 36u, std::fma(r21, c22, std::fma(r11, c21, r01 * c20)));
    storeF32(outMtx, 40u, std::fma(c22, r22, std::fma(c20, r02, c21 * r12)));

    storeF32(outMtx, 12u, newPosX);
    storeF32(outMtx, 28u, newPosY);
    storeF32(outMtx, 44u, newPosZ);
    return false;
#else
    (void)outMtx;
    (void)curMtx;
    (void)targetMtx;
    (void)ratio;
    (void)maxAngle;
    (void)minAngle;
    (void)maxPosStep;
    (void)minPosStep;
    return false;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x037cdb00, &ksys::approachVector3);
BOTW_EXPORT(0x037ce6d0, &ksys::calcMatrix33DiffAxisAngle);
BOTW_EXPORT(0x037cee90, &ksys::calcMatrix34DiffAxisAngleLeft);
BOTW_EXPORT(0x037cf5b0, &ksys::calcMatrix34DiffAxisAngleRight);
BOTW_EXPORT(0x037d0604, &ksys::approachMatrix34);
