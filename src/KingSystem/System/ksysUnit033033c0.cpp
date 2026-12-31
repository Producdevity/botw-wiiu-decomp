#include <array>
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

namespace ksys {
namespace detail_ksysUnit033033c0 {

using botw::be;

inline u8 readU8(const u8* base, u32 off = 0u) { return base[off]; }

inline void writeU8(u8* base, u32 off, u8 val) { base[off] = val; }

inline u32 readU32(const u8* base, u32 off = 0u) {
    be<u32> val{};
    std::memcpy(&val, base + off, sizeof(val));
    return static_cast<u32>(val);
}

inline f32 readF32(const u8* base, u32 off = 0u) {
    be<f32> val{};
    std::memcpy(&val, base + off, sizeof(val));
    return static_cast<f32>(val);
}

inline void writeU32(u8* base, u32 off, u32 val) {
    be<u32> beVal(val);
    std::memcpy(base + off, &beVal, sizeof(beVal));
}

inline void writeF32(u8* base, u32 off, f32 val) {
    be<f32> beVal(val);
    std::memcpy(base + off, &beVal, sizeof(beVal));
}

inline u8* readPtr(const u8* base, u32 off = 0u) {
#if BOTW_GUEST_LAYOUT
    const u32 raw = readU32(base, off);
    return botw::guest_to_host<u8>(raw);
#else
    u8* ptr = nullptr;
    std::memcpy(&ptr, base + off, sizeof(ptr));
    return ptr;
#endif
}

inline u32 readGlobalU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    be<u32> val{};
    std::memcpy(&val, botw_guest_mem + addr, sizeof(val));
    return static_cast<u32>(val);
#else
    (void)addr;
    return 0u;
#endif
}

inline void writeGlobalU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    be<u32> beVal(val);
    std::memcpy(botw_guest_mem + addr, &beVal, sizeof(beVal));
#else
    (void)addr;
    (void)val;
#endif
}

inline f32 readGlobalF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    be<f32> val{};
    std::memcpy(&val, botw_guest_mem + addr, sizeof(val));
    return static_cast<f32>(val);
#else
    (void)addr;
    return 0.0f;
#endif
}

inline f64 readGlobalF64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    be<f64> val{};
    std::memcpy(&val, botw_guest_mem + addr, sizeof(val));
    return static_cast<f64>(val);
#else
    (void)addr;
    return 0.0;
#endif
}

inline u8* readGlobalPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(readGlobalU32(addr));
#else
    (void)addr;
    return nullptr;
#endif
}

inline f32 invSqrtNewton(f32 x, f32 three, f32 half) {
    if (std::isinf(x)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    const f32 refine = -std::fmaf(estSq, x, -three);
    return refine * halfEst;
}

inline f32 s32ToF32ViaBias(s32 value, f64 bias) {
    const u32 flipped = static_cast<u32>(value) ^ 0x80000000u;
    const u64 bits = (0x43300000ull << 32) | static_cast<u64>(flipped);
    return static_cast<f32>(std::bit_cast<f64>(bits) - bias);
}

inline s32 ppcFctiwz(f32 value) {
    const f64 d = static_cast<f64>(value);
    if (std::isnan(d) || d <= -2147483648.0) {
        return std::numeric_limits<s32>::min();
    }
    if (d >= 2147483647.0) {
        return std::numeric_limits<s32>::max();
    }
    return static_cast<s32>(d);
}

inline f32 ppcFsel(f32 cond, f32 geZero, f32 ltZero) { return (cond >= 0.0f) ? geZero : ltZero; }

inline void ensureNanSentinelInit() {
    if (readGlobalU32(0x10485d38u) == 0u) {
        writeGlobalU32(0x10485d38u, 1u);
        writeGlobalU32(0x10486b1cu, 0x7fc00000u);
    }
}

constexpr u32 kConstZeroAddr = 0x102acb08u;
constexpr u32 kConstOneAddr = 0x102acb0cu;
constexpr u32 kConstHalfAddr = 0x102acb10u;
constexpr u32 kConstThreeAddr = 0x102acb1cu;
constexpr u32 kConstInvalidDistAddr = 0x102acb80u;
constexpr u32 kConstIntToFloatBiasAddr = 0x102acba0u;
constexpr u32 kConstArcScaleXZAddr = 0x102acba8u;
constexpr u32 kConstArcScaleYAddr = 0x102acbacu;
constexpr u32 kConstMinMoveSpeedAddr = 0x102acbb8u;
constexpr u32 kConstRayExtraAddr = 0x102c8ce4u;
constexpr u32 kGlobalNavWorldPtrAddr = 0x1046fe50u;
constexpr u32 kGlobalVecZeroAddr = 0x10549dd0u;

constexpr u32 kFnNavHandleIsValid = 0x03473414u;
constexpr u32 kFnNavRaycast = 0x0347f1b4u;
constexpr u32 kFnNavHandleDestroy = 0x0347339cu;
constexpr u32 kFnNavCastSegment = 0x0347d11cu;
constexpr u32 kFnNavSnapPoint = 0x0347d69cu;
constexpr u32 kFnVec3Dist = 0x03c6fd44u;
constexpr u32 kFnCheckJumpTrajectory = 0x033021a4u;

} // namespace detail_ksysUnit033033c0

f32 calcJumpRunupDist_03302aa8(u8* self, u8* navAgent, u32 unusedArg, const u8* dirVec,
                               const u8* jumpInfo, u32 usePrimaryShape, u8* outRunDist,
                               u8* outSpeedRatio, u8* outDeltaY, f32 speed1, f32 speed2, f32 stride,
                               f32 minDist, f32 speedFactor, f32 maxSpeed, f32 extraDist) {
    using namespace detail_ksysUnit033033c0;
    (void)unusedArg;

    if (readU8(jumpInfo, 0x30u) != 0u) {
        return readGlobalF32(kConstInvalidDistAddr);
    }

    const f32 endX = readF32(jumpInfo, 0x24u);
    if (!(endX == endX)) {
        return readGlobalF32(kConstInvalidDistAddr);
    }
    const f32 endY = readF32(jumpInfo, 0x28u);
    if (!(endY == endY)) {
        return readGlobalF32(kConstInvalidDistAddr);
    }
    const f32 endZ = readF32(jumpInfo, 0x2cu);
    if (!(endZ == endZ)) {
        return readGlobalF32(kConstInvalidDistAddr);
    }

    const f32 startX = readF32(jumpInfo, 0x00u);
    const f32 startY = readF32(jumpInfo, 0x04u);
    const f32 startZ = readF32(jumpInfo, 0x08u);
    const f32 dirX = readF32(dirVec, 0x00u);
    const f32 dirY = readF32(dirVec, 0x04u);
    const f32 dirZ = readF32(dirVec, 0x08u);

    const f32 dotXY = ((endX - startX) * dirX) + ((endY - startY) * dirY);
    const f32 dot = std::fmaf(endZ - startZ, dirZ, dotXY);
    const f32 totalDist = (dot + extraDist) - readF32(self, 0x30u);
    const f32 agentRad = readF32(navAgent, 0x25cu) * readF32(navAgent, 0x260u);
    if (totalDist < agentRad) {
        return readGlobalF32(kConstInvalidDistAddr);
    }

    const f32 gravity = readF32(self, 0x10u) * readF32(self, 0x14u);
    const f32 speedMul = readF32(self, 0x28u);
    const f32 jumpVelBase = readF32(self, 0x18u);
    const f32 jumpVelY = readF32(self, 0x1cu);

    f32 jumpDist = (speed1 * speedMul) * (jumpVelBase / gravity);

    u8* navWorld = readPtr(navAgent, 0x0cu);
    if (navWorld == nullptr) {
        navWorld = readGlobalPtr(kGlobalNavWorldPtrAddr);
    }

    const f32 halfDist = (speed1 * jumpVelY) / gravity;
    const f32 arcX = readF32(dirVec, 0x00u) * halfDist;
    const f32 arcY = (jumpVelY * jumpVelY) / (gravity + gravity);
    const f32 arcZ = readF32(dirVec, 0x08u) * halfDist;

    botw::GuestLocal<std::array<u8, 12>> midPosBuf{};
    u8* const midPos = midPosBuf.ptr()->data();
    const f32 midX = endX + arcX;
    const f32 midY = endY + arcY;
    const f32 midZ = readF32(jumpInfo, 0x2cu) + arcZ;
    writeF32(midPos, 0x00u, midX);
    writeF32(midPos, 0x04u, midY);
    writeF32(midPos, 0x08u, midZ);

    const f32 scaleXZ = readGlobalF32(kConstArcScaleXZAddr);
    const f32 scaleY = readGlobalF32(kConstArcScaleYAddr);
    botw::GuestLocal<std::array<u8, 12>> endPosBuf{};
    u8* const endPos = endPosBuf.ptr()->data();
    writeF32(endPos, 0x00u, std::fmaf(arcX, scaleXZ, midX));
    writeF32(endPos, 0x04u, std::fmaf(arcY, scaleY, midY));
    writeF32(endPos, 0x08u, std::fmaf(arcZ, scaleXZ, midZ));

    botw::GuestLocal<std::array<u8, 12>> navHandleBuf{};
    u8* const navHandle = navHandleBuf.ptr()->data();
    botw::GuestLocal<std::array<u8, 12>> navHitPosBuf{};
    u8* const navHitPos = navHitPosBuf.ptr()->data();
    botw::abi::call<void>(kFnNavCastSegment, navWorld, navHandle, navHitPos, midPos, endPos);

    const u32 hasNavHit = botw::abi::call<u32>(kFnNavHandleIsValid, navHandle);
    botw::abi::call<void>(kFnNavHandleDestroy, navHandle, 2u);

    const f32 zero = readGlobalF32(kConstZeroAddr);
    const f32 half = readGlobalF32(kConstHalfAddr);

    bool useFallbackOffset = (hasNavHit == 0u);
    if (!useFallbackOffset) {
        const f32 negDirX = -readF32(dirVec, 0x00u);
        const f32 negDirY = -readF32(dirVec, 0x04u);
        const f32 negDirZ = -readF32(dirVec, 0x08u);

        ensureNanSentinelInit();
        const u32 nanBits = readGlobalU32(0x10486b1cu);
        botw::GuestLocal<std::array<u8, 52>> rayOutBuf{};
        u8* const rayOut = rayOutBuf.ptr()->data();
        for (u32 off = 0u; off < 48u; off += 4u) {
            writeU32(rayOut, off, nanBits);
        }
        writeU8(rayOut, 0x30u, 0u);
        writeU8(rayOut, 0x31u, 0u);

        const f32 hitDist = botw::abi::call<f32>(kFnVec3Dist, navHitPos, jumpInfo + 0x24u);

        ensureNanSentinelInit();
        const f32 rayExtra = readGlobalF32(kConstRayExtraAddr);

        botw::GuestLocal<std::array<u8, 52>> rayInfoBuf{};
        u8* const rayInfo = rayInfoBuf.ptr()->data();
        writeF32(rayInfo, 0x00u, readF32(navHitPos, 0x00u));
        writeF32(rayInfo, 0x04u, readF32(navHitPos, 0x04u));
        writeF32(rayInfo, 0x08u, readF32(navHitPos, 0x08u));
        writeF32(rayInfo, 0x0cu, readGlobalF32(kConstInvalidDistAddr));
        writeU32(rayInfo, 0x10u, readGlobalU32(kGlobalVecZeroAddr));
        writeU32(rayInfo, 0x14u, readGlobalU32(kGlobalVecZeroAddr + 4u));
        writeU32(rayInfo, 0x18u, readGlobalU32(kGlobalVecZeroAddr + 8u));
        writeF32(rayInfo, 0x1cu, negDirX);
        writeF32(rayInfo, 0x20u, negDirY);
        writeF32(rayInfo, 0x24u, negDirZ);
        writeF32(rayInfo, 0x28u, hitDist);
        writeF32(rayInfo, 0x2cu, rayExtra);
        writeU8(rayInfo, 0x30u, 0xffu);

        u8* navWorld2 = readPtr(navAgent, 0x0cu);
        if (navWorld2 == nullptr) {
            navWorld2 = readGlobalPtr(kGlobalNavWorldPtrAddr);
        }

        if (botw::abi::call<u32>(kFnNavRaycast, navWorld2, navAgent, rayInfo, rayOut) != 0u) {
            useFallbackOffset = true;
        } else {
            const f32 dz = readF32(rayOut, 0x2cu) - readF32(jumpInfo, 0x2cu);
            const f32 dx = readF32(rayOut, 0x24u) - readF32(jumpInfo, 0x24u);
            const f32 lenSq = std::fmaf(dx, dx, dz * dz);
            f32 len = 0.0f;
            if (lenSq > zero) {
                const f32 three = readGlobalF32(kConstThreeAddr);
                len = invSqrtNewton(lenSq, three, half) * lenSq;
            } else {
                len = zero * lenSq;
            }
            jumpDist = -std::fmaf(len, half, -jumpDist);
        }
    }

    if (useFallbackOffset) {
        jumpDist -= readF32(self, 0x2cu);
    }

    const f32 one = readGlobalF32(kConstOneAddr);
    if (stride > zero) {
        f32 rem = (totalDist - minDist) - jumpDist;
        const f32 q = rem / stride;
        const s32 qInt = (q < zero) ? ppcFctiwz(q - half) : ppcFctiwz(q + half);
        const f32 qRounded = s32ToF32ViaBias(qInt, readGlobalF64(kConstIntToFloatBiasAddr));

        const f32 runGap = totalDist - jumpDist;
        rem = -std::fmaf(qRounded, stride, -rem);
        const f32 targetRun = runGap - rem;
        const f32 maxShift = readF32(self, 0x50u) * jumpDist;

        if (!(targetRun > zero)) {
            writeF32(outSpeedRatio, 0x00u, one);
            jumpDist += rem;
        } else {
            const f32 negMaxShift = -maxShift;
            const f32 minMoveSpeed = readGlobalF32(kConstMinMoveSpeedAddr);
            if (rem < negMaxShift) {
                const f32 shiftedRun = (targetRun + rem) + maxShift;
                f32 estSpeed = shiftedRun / speed1;
                f32 limitRatio = 0.0f;
                if (estSpeed < minMoveSpeed) {
                    limitRatio = (maxSpeed * speedFactor) / minMoveSpeed;
                } else {
                    if (estSpeed > maxSpeed) {
                        estSpeed = maxSpeed;
                    }
                    limitRatio = (maxSpeed * speedFactor) / estSpeed;
                }
                const f32 ratio = targetRun / shiftedRun;
                if (ratio > limitRatio) {
                    const f32 adj = (shiftedRun - maxShift) - (targetRun / limitRatio);
                    writeF32(outSpeedRatio, 0x00u, limitRatio);
                    jumpDist += adj;
                } else {
                    writeF32(outSpeedRatio, 0x00u, ratio);
                    jumpDist += negMaxShift;
                }
            } else if (rem > maxShift) {
                const f32 shiftedRun = (targetRun + rem) - maxShift;
                f32 estSpeed = shiftedRun / speed1;
                f32 limitRatio = 0.0f;
                if (estSpeed < minMoveSpeed) {
                    limitRatio = minMoveSpeed / (maxSpeed * speedFactor);
                } else {
                    if (estSpeed > maxSpeed) {
                        estSpeed = maxSpeed;
                    }
                    limitRatio = estSpeed / (maxSpeed * speedFactor);
                }
                const f32 ratio = targetRun / shiftedRun;
                if (ratio < limitRatio) {
                    const f32 adj = (maxShift + shiftedRun) - (targetRun / limitRatio);
                    jumpDist += adj;
                    writeF32(outSpeedRatio, 0x00u, limitRatio);
                } else {
                    writeF32(outSpeedRatio, 0x00u, ratio);
                    jumpDist += maxShift;
                }
            } else {
                writeF32(outSpeedRatio, 0x00u, one);
                jumpDist += rem;
            }
        }
    }

    const f32 clampRad = readF32(navAgent, 0x25cu) * readF32(navAgent, 0x260u);
    if (jumpDist < clampRad) {
        jumpDist = clampRad;
    }

    botw::GuestLocal<std::array<u8, 12>> probePosBuf{};
    u8* const probePos = probePosBuf.ptr()->data();

    if (totalDist > jumpDist) {
        const f32 sX = readF32(jumpInfo, 0x00u);
        const f32 sY = readF32(jumpInfo, 0x04u);
        const f32 sZ = readF32(jumpInfo, 0x08u);
        f32 dX = readF32(jumpInfo, 0x24u) - sX;
        f32 dY = readF32(jumpInfo, 0x28u) - sY;
        f32 dZ = readF32(jumpInfo, 0x2cu) - sZ;

        const f32 lenSq = std::fmaf(dZ, dZ, std::fmaf(dX, dX, dY * dY));
        f32 len = lenSq;
        if (lenSq > zero) {
            const f32 inv = invSqrtNewton(lenSq, readGlobalF32(kConstThreeAddr), half);
            dX *= inv;
            dY *= inv;
            dZ *= inv;
            len = lenSq * inv;
        }
        if (len == zero) {
            dX = readF32(dirVec, 0x00u);
            dY = readF32(dirVec, 0x04u);
            dZ = readF32(dirVec, 0x08u);
        }

        const f32 runDist = totalDist - jumpDist;
        writeF32(probePos, 0x00u, (dX * runDist) + sX);
        writeF32(probePos, 0x04u, (dY * runDist) + sY);
        writeF32(probePos, 0x08u, std::fmaf(dZ, runDist, readF32(jumpInfo, 0x08u)));

        botw::GuestLocal<std::array<u8, 12>> snapHandleBuf{};
        u8* const snapHandle = snapHandleBuf.ptr()->data();
        botw::abi::call<void>(kFnNavSnapPoint, readGlobalPtr(kGlobalNavWorldPtrAddr), snapHandle,
                              probePos, probePos, one);
        botw::abi::call<void>(kFnNavHandleDestroy, snapHandle, 2u);

        const f32 px = readF32(probePos, 0x00u);
        writeF32(outRunDist, 0x00u, runDist);
        if (!(px == px)) {
            return readGlobalF32(kConstInvalidDistAddr);
        }
    } else {
        const f32 px = readF32(jumpInfo, 0x00u);
        const f32 py = readF32(jumpInfo, 0x04u);
        const f32 pz = readF32(jumpInfo, 0x08u);
        writeF32(outRunDist, 0x00u, zero);
        writeF32(probePos, 0x00u, px);
        writeF32(probePos, 0x04u, py);
        writeF32(probePos, 0x08u, pz);
        writeF32(outSpeedRatio, 0x00u, one);
        if (!(px == px)) {
            return readGlobalF32(kConstInvalidDistAddr);
        }
    }

    const f32 py = readF32(probePos, 0x04u);
    if (!(py == py)) {
        return readGlobalF32(kConstInvalidDistAddr);
    }
    const f32 pz = readF32(probePos, 0x08u);
    if (!(pz == pz)) {
        return readGlobalF32(kConstInvalidDistAddr);
    }

    if (botw::abi::call<u32>(kFnCheckJumpTrajectory, self, navAgent, probePos, dirVec, outDeltaY,
                             usePrimaryShape, speed2) == 0u) {
        return readGlobalF32(kConstInvalidDistAddr);
    }

    const f32 rem = totalDist - jumpDist;
    return ppcFsel(rem, rem, zero);
}

} // namespace ksys

BOTW_EXPORT(0x03302aa8, &ksys::calcJumpRunupDist_03302aa8);
