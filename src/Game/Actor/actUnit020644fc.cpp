#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <limits>

namespace uking {

#if BOTW_GUEST_LAYOUT
namespace detail_020644fc {

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

constexpr u32 kConstOneAddr = 0x10009f80u;
constexpr u32 kConstZeroAddr = 0x10009f84u;
constexpr u32 kConstSinCosScaleAddr = 0x10009f88u;
constexpr u32 kConstHalfAddr = 0x1000a214u;
constexpr u32 kConstThreeAddr = 0x1000a218u;
constexpr u32 kConstCounterImpulseScaleAddr = 0x1000a21cu;
constexpr u32 kConstBlendRateActiveAddr = 0x1000a25cu;
constexpr u32 kConstBlendRateIdleAddr = 0x1000a260u;
constexpr u32 kConstTwoPow31Addr = 0x1000a268u;
constexpr u32 kConstDebugFallbackF64Addr = 0x1000a270u;
constexpr u32 kConstPhaseFmtAddr = 0x1000a278u;
constexpr u32 kConstSwingFmtAddr = 0x1000a29cu;
constexpr u32 kConstAngVelDampAddr = 0x1000a2a0u;
constexpr u32 kConstPullbackScaleAddr = 0x1000a2a4u;
constexpr u32 kConstWeightFmtAddr = 0x1000a2a8u;
constexpr u32 kConstCollinearThreshAddr = 0x1000a2acu;
constexpr u32 kConstTwoPiAddr = 0x1000a2b0u;
constexpr u32 kConstLegDebugFmtAddr = 0x1000a2b4u;
constexpr u32 kSinCosTableAddr = 0x10261368u;

constexpr u32 kParamReachMinAddr = 0x10462d84u;
constexpr u32 kParamReachMaxAddr = 0x10462d88u;
constexpr u32 kParamHeightMinAddr = 0x10462d8cu;
constexpr u32 kParamHeightMaxAddr = 0x10462d90u;
constexpr u32 kParamDirBlendAddr = 0x10462d94u;
constexpr u32 kParamStepNoiseRangeAddr = 0x10462db8u;
constexpr u32 kParamLinGainAddr = 0x10462e24u;
constexpr u32 kParamAngGainAddr = 0x10462e28u;
constexpr u32 kParamMaxStretchAddr = 0x10462e58u;
constexpr u32 kParamMaxLinSpeedAddr = 0x10462e5cu;
constexpr u32 kParamMaxAngSpeedAddr = 0x10462e60u;

constexpr u32 kGlobalRngPtrAddr = 0x1046c948u;
constexpr u32 kGlobalWorldMgrPtrAddr = 0x1046dd70u;
constexpr u32 kGlobalTerrainMgrPtrAddr = 0x1047c210u;
constexpr u32 kGlobalStepMgrPtrAddr = 0x1047c258u;
constexpr u32 kGlobalMatMgrPtrAddr = 0x1047c6e0u;
constexpr u32 kDefaultUpVecAddr = 0x10549de8u;
constexpr u32 kEffectScaleVecAddr = 0x10549e00u;
constexpr u32 kTimeSlotTableAddr = 0x1054aba0u;

constexpr u32 kEffectKeyAAddr = 0x1000a2c0u;
constexpr u32 kEffectKeyBAddr = 0x1000a2ccu;

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u8 loadU8(const u8* base, u32 offset) { return *addOffset(base, offset); }

inline u16 loadU16(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<u16>>(botw::host_to_guest(base) + offset)->get();
}

inline void storeU16(u8* base, u32 offset, u16 value) {
    botw::guest_to_host<botw::be<u16>>(botw::host_to_guest(base) + offset)->set(value);
}

inline u32 loadU32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<u32>>(botw::host_to_guest(base) + offset)->get();
}

inline s32 loadS32(const u8* base, u32 offset) {
    return botw::guest_to_host<const botw::be<s32>>(botw::host_to_guest(base) + offset)->get();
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

inline u8* loadPtr(const u8* base, u32 offset) {
    const u32 addr = loadU32(base, offset);
    return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr;
}

inline u8* loadGlobalPtr(u32 addr) {
    const u32 ptr = botw::guest_to_host<const botw::be<u32>>(addr)->get();
    return ptr != 0u ? botw::guest_to_host<u8>(ptr) : nullptr;
}

inline u32 loadConstU32(u32 addr) { return botw::guest_to_host<const botw::be<u32>>(addr)->get(); }

inline f32 loadConstF32(u32 addr) { return botw::guest_to_host<const botw::be<f32>>(addr)->get(); }

inline f64 loadConstF64(u32 addr) { return botw::guest_to_host<const botw::be<f64>>(addr)->get(); }

inline Vec3 loadVec3(const u8* base, u32 offset) {
    return {loadF32(base, offset), loadF32(base, offset + 4u), loadF32(base, offset + 8u)};
}

inline void storeVec3(u8* base, u32 offset, const Vec3& v) {
    storeF32(base, offset, v.x);
    storeF32(base, offset + 4u, v.y);
    storeF32(base, offset + 8u, v.z);
}

inline f32 addF32(f32 a, f32 b) {
    volatile f32 lhs = a;
    return lhs + b;
}

inline f32 addScaledF32(f32 base, f32 v, f32 s) {
    volatile f32 prod = v * s;
    return base + prod;
}

inline f32 subScaledF32(f32 base, f32 v, f32 s) {
    volatile f32 prod = v * s;
    return base - prod;
}

inline f32 fselF32(f32 cond, f32 geVal, f32 ltVal) { return (cond >= 0.0f) ? geVal : ltVal; }

inline f32 invSqrtF32(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(loadConstF32(kConstHalfAddr)));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 refine = std::fma(-estSq, x, loadConstF32(kConstThreeAddr));
    return refine * halfEst;
}

inline f32 vecLenSq(const Vec3& v) { return std::fma(v.z, v.z, std::fma(v.x, v.x, v.y * v.y)); }

inline u32 fctiwzToU32(f32 v) {
    if (std::isnan(v))
        return 0x80000000u;
    if (v >= 2147483647.0f)
        return 0x7fffffffu;
    if (v <= -2147483648.0f)
        return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(v));
}

inline s32 ppcDivS32(s32 a, s32 b) {
    if (b == 0 || (a == std::numeric_limits<s32>::min() && b == -1))
        return 0;
    return a / b;
}

inline u8* getLegAnchorPosPtr(u8* ctx, u32 legIdx) {
    u32 offset = 352u;
    if (legIdx < 6u)
        offset += legIdx * 12u;
    return addOffset(ctx, offset);
}

inline void storeMtx34(u8* dst, const Vec3& c0, const Vec3& c1, const Vec3& c2, const Vec3& c3) {
    storeF32(dst, 0u, c0.x);
    storeF32(dst, 4u, c1.x);
    storeF32(dst, 8u, c2.x);
    storeF32(dst, 12u, c3.x);
    storeF32(dst, 16u, c0.y);
    storeF32(dst, 20u, c1.y);
    storeF32(dst, 24u, c2.y);
    storeF32(dst, 28u, c3.y);
    storeF32(dst, 32u, c0.z);
    storeF32(dst, 36u, c1.z);
    storeF32(dst, 40u, c2.z);
    storeF32(dst, 44u, c3.z);
}

} // namespace detail_020644fc
#endif

void updateLegStepPhase(u8* leg, u8* ctx, u32 unusedParam, u32 stepIndex) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_020644fc;
    (void)unusedParam;

    const s32 legCount = loadS32(ctx, 324u);
    const s32 halfCount = legCount / 2;
    s32 legIdx = loadS32(ctx, 520u);
    const u32 isSecondHalf = (legIdx < halfCount) ? 0u : 1u;
    if (isSecondHalf != 0u)
        legIdx = (legCount - legIdx) - 1;

    const f32 legIdxF = static_cast<f32>(static_cast<f64>(legIdx));
    const f32 halfF = static_cast<f32>(static_cast<f64>(static_cast<s32>(isSecondHalf)));
    const f32 halfConst = loadConstF32(kConstHalfAddr);
    const f32 zero = loadConstF32(kConstZeroAddr);
    const f32 one = loadConstF32(kConstOneAddr);

    f32 phase = std::fma(loadF32(ctx, 312u) - legIdxF, loadF32(ctx, 320u), halfConst * halfF);
    if (phase < zero) {
        phase += one;
        if (phase < zero) {
            phase += one;
            if (phase < zero)
                phase += one;
        }
    }
    if (one < phase)
        phase -= one;

    const f32 invCycle = loadF32(ctx, 316u);
    const f32 duty = loadF32(ctx, 320u);
    f32 stepT = std::fma(-(one - duty), halfConst, phase) * invCycle;

    storeF32(ctx, 524u, one);
    storeF32(ctx, 528u, zero);
    storeF32(ctx, 532u, zero);

    if (stepT < zero) {
        stepT = zero;
    } else if (stepT > one) {
        stepT = one;
    }
    storeF32(ctx, 532u, stepT);
    storeF32(leg, 84u, stepT);

    const f32 clampedT = loadF32(ctx, 532u);
    const f32 scale2p31 = loadConstF32(kConstTwoPow31Addr);
    const f32 scaled = scale2p31 * clampedT;
    u32 angleIdx = 0u;
    if (scaled < scale2p31)
        angleIdx = fctiwzToU32(scaled);
    else
        angleIdx = fctiwzToU32(scaled - scale2p31) + 0x80000000u;

    const f32 frac = static_cast<f32>(static_cast<f64>(angleIdx & 0x00ffffffu));
    const u32 tableAddr = kSinCosTableAddr + ((angleIdx >> 20) & 0xff0u);
    const f32 fracScaled = frac * loadConstF32(kConstSinCosScaleAddr);
    storeF32(ctx, 528u,
             std::fma(loadConstF32(tableAddr + 4u), fracScaled, loadConstF32(tableAddr)));
    storeF32(ctx, 524u,
             std::fma(loadConstF32(tableAddr + 12u), fracScaled, loadConstF32(tableAddr + 8u)));

    const u32 activeFlag = botw::abi::call<u32>(0x02041e60u, loadPtr(ctx, 336u));
    u8* stepMgr = loadGlobalPtr(kGlobalStepMgrPtrAddr);
    const u32 timeIdx = botw::abi::call<u32>(0x020077c4u);
    const u32 timeSlot = loadConstU32(kTimeSlotTableAddr + (timeIdx << 2));
    u8* slotEntry = addOffset(stepMgr, 192u + (timeSlot < 3u ? (timeSlot << 2) : 0u));
    const f32 dt = loadF32(loadPtr(slotEntry, 0u), 0u);
    if (activeFlag != 0u) {
        botw::abi::call<void>(0x02034490u, addOffset(leg, 148u), one,
                              loadConstF32(kConstBlendRateActiveAddr) * dt);
    } else {
        botw::abi::call<void>(0x02034490u, addOffset(leg, 148u), zero,
                              loadConstF32(kConstBlendRateIdleAddr) * dt);
    }

    const f32 curT = loadF32(ctx, 532u);
    u32 legFlags = loadU32(leg, 128u);
    if (zero < curT && curT < one) {
        const u32 wasInactive = (legFlags & 1u) ^ 1u;
        legFlags &= ~4u;
        if (wasInactive != 0u)
            legFlags |= 3u;
        else
            legFlags = (legFlags & ~2u) | 1u;
    } else {
        storeU32(leg, 132u, stepIndex);
        if ((legFlags & 1u) != 0u)
            legFlags = (legFlags | 4u) & ~2u;
        else
            legFlags &= ~6u;
        legFlags &= ~1u;
    }

    f32 progress = 0.0f;
    bool skipClampCheck = false;
    if ((legFlags & 4u) != 0u) {
        legFlags &= ~0xa0u;
        storeU32(leg, 128u, legFlags);

        const f32 noiseRange = loadConstF32(kParamStepNoiseRangeAddr);
        const f32 negNoise = -noiseRange;
        const f32 noiseSpan = noiseRange - negNoise;
        const u32 rnd = botw::abi::call<u32>(0x030c499cu, loadGlobalPtr(kGlobalRngPtrAddr));
        const f32 unitRand = std::bit_cast<f32>(0x3f800000u | (rnd >> 9)) - one;
        storeF32(leg, 92u, std::fma(unitRand, noiseSpan, negNoise));

        const u32 updatedFlags = loadU32(leg, 128u);
        if ((updatedFlags & 0x400u) == 0u) {
            progress = loadF32(leg, 28u);
            if (one > progress) {
                skipClampCheck = true;
            } else {
                botw::abi::call<void>(0x03487a04u, loadPtr(leg, 124u), 1u);
                storeU32(leg, 128u, loadU32(leg, 128u) | 0x400u);
                botw::abi::call<void>(0x0348cfa4u, loadPtr(leg, 124u), one);
                progress = loadF32(leg, 28u);
            }
        } else {
            progress = loadF32(leg, 28u);
        }
    } else {
        storeU32(leg, 128u, legFlags);
        progress = loadF32(leg, 28u);
    }

    if (skipClampCheck || progress < one) {
        progress = loadF32(ctx, 532u);
        storeF32(leg, 28u, progress);
    } else {
        progress = one;
        storeF32(leg, 28u, progress);
    }

    if ((loadU32(ctx, 548u) & 0x10u) != 0u) {
        botw::GuestLocal<std::array<u8, 64>> fmtBuf;
        const f32 s = loadF32(ctx, 532u);
        const f64 secondArg =
            (s > zero) ? static_cast<f64>(s) : loadConstF64(kConstDebugFallbackF64Addr);
        botw::abi::call<void>(0x02065198u, fmtBuf.ptr()->data(),
                              botw::guest_to_host<const u8>(kConstPhaseFmtAddr), loadU32(ctx, 520u),
                              static_cast<f64>(phase), secondArg, static_cast<f64>(progress));
    }
#else
    (void)leg;
    (void)ctx;
    (void)unusedParam;
    (void)stepIndex;
#endif
}

void updateSwingLegTarget(u8* leg, u8* ctx, const u8* cfg) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_020644fc;

    storeVec3(leg, 60u, loadVec3(ctx, 208u));
    botw::abi::call<void>(0x0205e978u, leg, ctx, cfg);

    if ((loadU32(leg, 128u) & 0x100u) == 0u) {
        const u8* anchor = getLegAnchorPosPtr(ctx, loadU32(ctx, 520u));
        storeVec3(leg, 48u, loadVec3(anchor, 0u));
        if ((loadU32(ctx, 548u) & 0x400u) != 0u) {
            botw::GuestLocal<std::array<u8, 64>> fmtBuf;
            botw::abi::call<void>(0x02065330u, fmtBuf.ptr()->data(),
                                  botw::guest_to_host<const u8>(kConstSwingFmtAddr),
                                  loadU32(ctx, 520u));
        }
        return;
    }

    const Vec3 startPos = loadVec3(leg, 0u);
    const Vec3 endPos = loadVec3(ctx, 508u);
    storeVec3(leg, 16u, endPos);

    Vec3 delta = {endPos.x - startPos.x, endPos.y - startPos.y, endPos.z - startPos.z};
    f32 dist = vecLenSq(delta);
    const f32 zero = loadConstF32(kConstZeroAddr);
    const f32 halfConst = loadConstF32(kConstHalfAddr);
    const f32 one = loadConstF32(kConstOneAddr);

    if (dist > zero) {
        const f32 invLen = invSqrtF32(dist);
        dist *= invLen;
        delta.x *= invLen;
        delta.y *= invLen;
        delta.z *= invLen;
    }

    const f32 horizScale = ((one - loadF32(ctx, 524u)) * halfConst) * dist;
    Vec3 interpPos = {
        addScaledF32(startPos.x, delta.x, horizScale),
        addScaledF32(startPos.y, delta.y, horizScale),
        addScaledF32(startPos.z, delta.z, horizScale),
    };

    const f32 minDist = loadF32(cfg, 40u);
    const f32 maxDist = loadF32(cfg, 36u);
    f32 ratio = (dist - minDist) / (maxDist - minDist);
    if (ratio < zero)
        ratio = zero;
    else if (ratio > one)
        ratio = one;

    const u32 legFlags = loadU32(leg, 128u);
    f32 liftHeight = 0.0f;
    if ((legFlags & 2u) != 0u) {
        const f32 maxLift = loadF32(cfg, 28u);
        const f32 minLift = loadF32(cfg, 32u);
        const f32 noise = std::fabs(loadF32(leg, 92u));
        liftHeight = std::fma(maxLift - minLift, ratio, minLift) + noise;
        storeF32(leg, 96u, liftHeight);
    } else {
        liftHeight = loadF32(leg, 96u);
    }

    const Vec3 upDir = loadVec3(ctx, 196u);
    const f32 sinVal = loadF32(ctx, 528u);
    const f32 archBias = std::fma(sinVal - one, loadF32(cfg, 0u), one);
    const Vec3 upSin = {upDir.x * sinVal, upDir.y * sinVal, upDir.z * sinVal};
    const Vec3 upArch = {upSin.x * archBias, upSin.y * archBias, upSin.z * archBias};
    interpPos.x = addScaledF32(interpPos.x, upArch.x, liftHeight);
    interpPos.y = addScaledF32(interpPos.y, upArch.y, liftHeight);
    interpPos.z = addScaledF32(interpPos.z, upArch.z, liftHeight);

    const Vec3 anchorPos = loadVec3(getLegAnchorPosPtr(ctx, loadU32(ctx, 520u)), 0u);
    const f32 blend = loadF32(leg, 148u);
    storeF32(leg, 48u, std::fma(anchorPos.x - interpPos.x, blend, interpPos.x));
    storeF32(leg, 52u, std::fma(anchorPos.y - interpPos.y, blend, interpPos.y));
    storeF32(leg, 56u, std::fma(anchorPos.z - interpPos.z, blend, interpPos.z));

    for (u32 i = 0u; i < 4u; ++i) {
        if ((loadU32(ctx, 548u) & 0x400u) == 0u)
            break;
        botw::GuestLocal<std::array<u8, 64>> fmtBuf;
        botw::abi::call<void>(0x02065330u, fmtBuf.ptr()->data(),
                              botw::guest_to_host<const u8>(kConstSwingFmtAddr),
                              loadU32(ctx, 520u));
    }

    if ((loadU32(leg, 128u) & 2u) != 0u) {
        botw::abi::call<void>(0x03487a04u, loadPtr(leg, 124u), 0u);
        botw::abi::call<void>(0x0348cfa4u, loadPtr(leg, 124u), zero);
    }
#else
    (void)leg;
    (void)ctx;
    (void)cfg;
#endif
}

void updateStanceLegTarget(u8* leg, u8* ctx, const u8* cfg) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_020644fc;

    const Vec3 initialAnchor = loadVec3(getLegAnchorPosPtr(ctx, loadU32(ctx, 520u)), 0u);
    storeVec3(leg, 0u, initialAnchor);

    const f32 velScale = loadF32(ctx, 24u);
    const Vec3 baseVel = loadVec3(ctx, 12u);
    const f32 one = loadConstF32(kConstOneAddr);
    const f32 invDt = one / loadF32(ctx, 296u);
    const Vec3 scaledVel = {baseVel.x * velScale, baseVel.y * velScale, baseVel.z * velScale};
    storeF32(leg, 136u, scaledVel.x * invDt);
    storeF32(leg, 140u, scaledVel.y * invDt);
    storeF32(leg, 144u, scaledVel.z * invDt);

    botw::abi::call<void>(0x0205e978u, leg, ctx, cfg);

    const f32 zero = loadConstF32(kConstZeroAddr);
    const Vec3 footTarget = loadVec3(ctx, 508u);
    storeVec3(leg, 16u, footTarget);

    u32 legFlags = loadU32(leg, 128u);
    if (zero < loadF32(leg, 44u) || loadF32(leg, 28u) < one) {
        if ((legFlags & 0x80u) == 0u)
            legFlags |= 0x100u;
        else
            legFlags &= ~0x100u;
    } else {
        legFlags &= ~0x100u;
    }
    storeU32(leg, 128u, legFlags);

    const Vec3 anchorPos = loadVec3(getLegAnchorPosPtr(ctx, loadU32(ctx, 520u)), 0u);
    storeVec3(leg, 48u, anchorPos);

    Vec3 fromFoot = {anchorPos.x - footTarget.x, anchorPos.y - footTarget.y,
                     anchorPos.z - footTarget.z};
    f32 fromFootLen = vecLenSq(fromFoot);
    if (fromFootLen > zero) {
        const f32 invLen = invSqrtF32(fromFootLen);
        fromFootLen *= invLen;
        fromFoot.x *= invLen;
        fromFoot.y *= invLen;
        fromFoot.z *= invLen;
    }

    const f32 maxFootDist = loadF32(cfg, 20u);
    const f32 clampedFootDist =
        fselF32(maxFootDist - fromFootLen, fromFootLen, maxFootDist) + loadF32(leg, 92u);
    Vec3 clampedPos = {
        addScaledF32(footTarget.x, fromFoot.x, clampedFootDist),
        addScaledF32(footTarget.y, fromFoot.y, clampedFootDist),
        addScaledF32(footTarget.z, fromFoot.z, clampedFootDist),
    };
    storeVec3(leg, 48u, clampedPos);

    const Vec3 pivotPos = loadVec3(ctx, 536u);
    Vec3 fromPivot = {clampedPos.x - pivotPos.x, clampedPos.y - pivotPos.y,
                      clampedPos.z - pivotPos.z};
    f32 fromPivotLen = vecLenSq(fromPivot);
    if (fromPivotLen > zero) {
        const f32 invLen = invSqrtF32(fromPivotLen);
        fromPivotLen *= invLen;
        fromPivot.x *= invLen;
        fromPivot.y *= invLen;
        fromPivot.z *= invLen;
    }

    const f32 minPivotDist = loadF32(cfg, 16u);
    const f32 maxPivotDist = loadF32(cfg, 12u);
    f32 pivotDist = fromPivotLen;
    if (pivotDist < minPivotDist)
        pivotDist = minPivotDist;
    else if (pivotDist > maxPivotDist)
        pivotDist = maxPivotDist;

    const f32 finalPivotDist = pivotDist + loadF32(leg, 92u);
    storeF32(leg, 48u, addScaledF32(pivotPos.x, fromPivot.x, finalPivotDist));
    storeF32(leg, 52u, addScaledF32(pivotPos.y, fromPivot.y, finalPivotDist));
    storeF32(leg, 56u, addScaledF32(pivotPos.z, fromPivot.z, finalPivotDist));

    if ((loadU32(leg, 128u) & 4u) != 0u) {
        botw::abi::call<void>(0x03487a04u, loadPtr(leg, 124u), 1u);
        botw::abi::call<void>(0x0348cfa4u, loadPtr(leg, 124u), one);
    }
#else
    (void)leg;
    (void)ctx;
    (void)cfg;
#endif
}

void applyLegPhysicsImpulse(u8* leg, u8* ctx, const u8* cfg) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_020644fc;

    botw::GuestLocal<std::array<u8, 12>> outA;
    botw::GuestLocal<std::array<u8, 12>> outB;
    botw::abi::call<void>(0x03491490u, loadPtr(leg, 124u), outB.ptr()->data(), outA.ptr()->data());

    const f32 one = loadConstF32(kConstOneAddr);
    const f32 minWeight = loadConstF32(kConstBlendRateActiveAddr);
    f32 weight = one - loadF32(leg, 148u);
    weight = fselF32(minWeight - weight, minWeight, weight);

    u8* actor = loadPtr(ctx, 336u);
    const u32 cfgFlags = loadU32(cfg, 44u);
    const bool isForceMode = ((cfgFlags & 2u) != 0u) || ((cfgFlags & 4u) != 0u);
    u8* vtable = loadPtr(actor, 232u);
    const u32 vfn = loadU32(vtable, 700u);
    u8* statePtr = botw::abi::call<u8*>(vfn, actor);

    const f32 halfConst = loadConstF32(kConstHalfAddr);
    const bool specialBranch = (statePtr != nullptr && loadS32(statePtr, 0u) <= 0) || isForceMode;
    if (specialBranch) {
        if ((loadU32(cfg, 44u) & 2u) != 0u) {
            weight = loadF32(ctx, 200u);
            if (weight < minWeight)
                weight = minWeight;
            else if (weight > halfConst)
                weight = halfConst;
        } else {
            weight = minWeight;
        }
    }

    if ((loadU32(ctx, 548u) & 0x1000u) != 0u) {
        botw::GuestLocal<std::array<u8, 64>> fmtBuf;
        botw::abi::call<void>(0x02065198u, fmtBuf.ptr()->data(),
                              botw::guest_to_host<const u8>(kConstWeightFmtAddr),
                              static_cast<f64>(weight));
    }

    const Vec3 defaultUp = {
        loadConstF32(kDefaultUpVecAddr),
        loadConstF32(kDefaultUpVecAddr + 4u),
        loadConstF32(kDefaultUpVecAddr + 8u),
    };
    u8* actorNow = loadPtr(ctx, 336u);
    if (loadS32(actorNow, 3740u) == 12) {
        botw::abi::call<void>(0x03489294u, loadPtr(leg, 124u), 1u);
        return;
    }
    botw::abi::call<void>(0x03489294u, loadPtr(leg, 124u), 0u);

    const f32 zero = loadConstF32(kConstZeroAddr);
    const Vec3 targetPos = loadVec3(leg, 48u);
    const Vec3 kneePos = loadVec3(leg, 100u);
    Vec3 axisX = {kneePos.x - targetPos.x, kneePos.y - targetPos.y, kneePos.z - targetPos.z};
    const f32 axisXLenSq = vecLenSq(axisX);
    if (axisXLenSq > zero) {
        const f32 invLen = invSqrtF32(axisXLenSq);
        axisX.x *= invLen;
        axisX.y *= invLen;
        axisX.z *= invLen;
    }

    const Vec3 pivotPos = loadVec3(ctx, 536u);
    Vec3 axisY = {kneePos.x - pivotPos.x, kneePos.y - pivotPos.y, kneePos.z - pivotPos.z};
    const f32 axisYLenSq = vecLenSq(axisY);
    if (axisYLenSq > zero) {
        const f32 invLen = invSqrtF32(axisYLenSq);
        axisY.x = addScaledF32(defaultUp.x, axisY.x, invLen) * halfConst;
        axisY.y = addScaledF32(defaultUp.y, axisY.y, invLen) * halfConst;
        axisY.z = std::fma(axisY.z, invLen, defaultUp.z) * halfConst;
    } else {
        axisY.x = (axisY.x + defaultUp.x) * halfConst;
        axisY.y = (axisY.y + defaultUp.y) * halfConst;
        axisY.z = (axisY.z + defaultUp.z) * halfConst;
    }

    const f32 axisYNormSq = vecLenSq(axisY);
    if (axisYNormSq > zero) {
        const f32 invLen = invSqrtF32(axisYNormSq);
        axisY.x *= invLen;
        axisY.y *= invLen;
        axisY.z *= invLen;
    }

    botw::GuestLocal<std::array<u8, 12>> vecXBuf;
    botw::GuestLocal<std::array<u8, 12>> vecYBuf;
    botw::GuestLocal<std::array<u8, 12>> vecZBuf;
    storeVec3(vecXBuf.ptr()->data(), 0u, axisX);
    storeVec3(vecYBuf.ptr()->data(), 0u, axisY);
    botw::abi::call<void>(0x03c6fc8cu, vecXBuf.ptr()->data(), vecYBuf.ptr()->data(),
                          vecZBuf.ptr()->data());

    Vec3 axisZ = loadVec3(vecZBuf.ptr()->data(), 0u);
    const f32 axisZLenSq = vecLenSq(axisZ);
    if (axisZLenSq > zero) {
        const f32 invLen = invSqrtF32(axisZLenSq);
        axisZ.x *= invLen;
        axisZ.y *= invLen;
        axisZ.z *= invLen;
        storeVec3(vecZBuf.ptr()->data(), 0u, axisZ);
    }

    botw::abi::call<void>(0x03c6fc8cu, vecZBuf.ptr()->data(), vecXBuf.ptr()->data(),
                          vecYBuf.ptr()->data());
    axisY = loadVec3(vecYBuf.ptr()->data(), 0u);
    const f32 axisYOrthoSq = vecLenSq(axisY);
    if (axisYOrthoSq > zero) {
        const f32 invLen = invSqrtF32(axisYOrthoSq);
        axisY.x *= invLen;
        axisY.y *= invLen;
        axisY.z *= invLen;
    }

    botw::GuestLocal<std::array<u8, 48>> mtxBuf;
    botw::GuestLocal<std::array<u8, 12>> linVelBuf;
    botw::GuestLocal<std::array<u8, 12>> angVelBuf;
    storeMtx34(mtxBuf.ptr()->data(), axisX, axisY, axisZ, targetPos);
    botw::abi::call<void>(0x0348b00cu, loadPtr(leg, 124u), linVelBuf.ptr()->data(),
                          angVelBuf.ptr()->data(), mtxBuf.ptr()->data());

    const s32 skipLeg = static_cast<s32>(static_cast<s8>(loadU8(loadPtr(ctx, 336u), 3730u)));
    if (static_cast<u32>(skipLeg) != loadU32(ctx, 520u)) {
        botw::GuestLocal<std::array<u8, 12>> curLinVelBuf;
        botw::abi::call<void>(0x034aaad0u, addOffset(loadPtr(leg, 124u), 112u),
                              curLinVelBuf.ptr()->data());
        const Vec3 desiredLin = loadVec3(linVelBuf.ptr()->data(), 0u);
        const Vec3 curLin = loadVec3(curLinVelBuf.ptr()->data(), 0u);
        Vec3 linDiff = {desiredLin.x - curLin.x, desiredLin.y - curLin.y, desiredLin.z - curLin.z};
        f32 linDiffLen = vecLenSq(linDiff);
        if (linDiffLen > zero) {
            const f32 invLen = invSqrtF32(linDiffLen);
            linDiffLen *= invLen;
            linDiff.x *= invLen;
            linDiff.y *= invLen;
            linDiff.z *= invLen;
        }
        const f32 maxLin = loadConstF32(kParamMaxLinSpeedAddr);
        const f32 clampedLin = fselF32(maxLin - linDiffLen, linDiffLen, maxLin);
        const f32 linGain = (weight * loadConstF32(kParamLinGainAddr)) * one;
        const Vec3 linScaled = {
            (linDiff.x * clampedLin) * linGain,
            (linDiff.y * clampedLin) * linGain,
            (linDiff.z * clampedLin) * linGain,
        };
        const f32 mass = botw::abi::call<f32>(0x0348cd20u, loadPtr(leg, 124u));
        const Vec3 linImpulse = {linScaled.x * mass, linScaled.y * mass, linScaled.z * mass};
        if (linImpulse.x == linImpulse.x && linImpulse.y == linImpulse.y &&
            linImpulse.z == linImpulse.z) {
            botw::GuestLocal<std::array<u8, 12>> impulseBuf;
            storeVec3(impulseBuf.ptr()->data(), 0u, linImpulse);
            botw::abi::call<void>(0x0348ca28u, loadPtr(leg, 124u), impulseBuf.ptr()->data());
        }
    }

    botw::GuestLocal<std::array<u8, 12>> curAngVelBuf;
    botw::abi::call<void>(0x034aaafcu, addOffset(loadPtr(leg, 124u), 112u),
                          curAngVelBuf.ptr()->data());
    const Vec3 desiredAng = loadVec3(angVelBuf.ptr()->data(), 0u);
    const Vec3 curAng = loadVec3(curAngVelBuf.ptr()->data(), 0u);
    Vec3 angDiff = {desiredAng.x - curAng.x, desiredAng.y - curAng.y, desiredAng.z - curAng.z};
    f32 angDiffLen = vecLenSq(angDiff);
    if (angDiffLen > zero) {
        const f32 invLen = invSqrtF32(angDiffLen);
        angDiffLen *= invLen;
        angDiff.x *= invLen;
        angDiff.y *= invLen;
        angDiff.z *= invLen;
    }
    const f32 maxAng = loadConstF32(kParamMaxAngSpeedAddr);
    const f32 clampedAng = fselF32(maxAng - angDiffLen, angDiffLen, maxAng);
    const Vec3 angDelta = {angDiff.x * clampedAng, angDiff.y * clampedAng, angDiff.z * clampedAng};

    botw::GuestLocal<std::array<u8, 12>> bodyAngVelBuf;
    botw::abi::call<void>(0x03488be0u, bodyAngVelBuf.ptr()->data(), loadPtr(leg, 124u));
    const Vec3 bodyAngVel = loadVec3(bodyAngVelBuf.ptr()->data(), 0u);
    const f32 angGain = loadConstF32(kParamAngGainAddr);
    botw::GuestLocal<std::array<u8, 12>> nextAngVelBuf;
    storeF32(nextAngVelBuf.ptr()->data(), 0u, addScaledF32(bodyAngVel.x, angDelta.x, angGain));
    storeF32(nextAngVelBuf.ptr()->data(), 4u, addScaledF32(bodyAngVel.y, angDelta.y, angGain));
    storeF32(nextAngVelBuf.ptr()->data(), 8u, addScaledF32(bodyAngVel.z, angDelta.z, angGain));
    botw::abi::call<void>(0x03489868u, loadPtr(leg, 124u), nextAngVelBuf.ptr()->data(),
                          loadConstF32(kConstAngVelDampAddr));

    const u32 cfgFlags2 = loadU32(cfg, 44u);
    if ((cfgFlags2 & 2u) == 0u && (cfgFlags2 & 1u) != 0u) {
        botw::GuestLocal<std::array<u8, 12>> velAtPivotBuf;
        botw::abi::call<void>(0x034899ccu, loadPtr(loadPtr(ctx, 336u), 244u),
                              velAtPivotBuf.ptr()->data(), addOffset(ctx, 536u));
        const f32 mass = botw::abi::call<f32>(0x0348cd20u, loadPtr(leg, 124u));
        const Vec3 pivotVel = loadVec3(velAtPivotBuf.ptr()->data(), 0u);
        const f32 counterScale = loadConstF32(kConstCounterImpulseScaleAddr);
        botw::GuestLocal<std::array<u8, 12>> counterImpulseBuf;
        storeF32(counterImpulseBuf.ptr()->data(), 0u, (pivotVel.x * mass) * counterScale);
        storeF32(counterImpulseBuf.ptr()->data(), 4u, (pivotVel.y * mass) * counterScale);
        storeF32(counterImpulseBuf.ptr()->data(), 8u, (pivotVel.z * mass) * counterScale);
        botw::abi::call<void>(0x0348ca28u, loadPtr(leg, 124u), counterImpulseBuf.ptr()->data());
    }

    u8* actor2 = loadPtr(ctx, 336u);
    u8* vtable2 = loadPtr(actor2, 232u);
    const u32 vfn2 = loadU32(vtable2, 700u);
    u8* statePtr2 = botw::abi::call<u8*>(vfn2, actor2);
    if ((statePtr2 != nullptr && loadS32(statePtr2, 0u) <= 0) || isForceMode || (weight < one)) {
        botw::abi::call<void>(0x03487a04u, loadPtr(leg, 124u), 1u);
        botw::abi::call<void>(0x0348ce64u, loadPtr(leg, 124u), one);
        botw::abi::call<void>(0x0348cf04u, loadPtr(leg, 124u), one);
    }

    botw::GuestLocal<std::array<u8, 12>> bodyPosBuf;
    botw::abi::call<void>(0x034895d0u, bodyPosBuf.ptr()->data(), loadPtr(leg, 124u));
    const Vec3 bodyPos = loadVec3(bodyPosBuf.ptr()->data(), 0u);
    const Vec3 hipPos = loadVec3(ctx, 208u);
    Vec3 toHip = {hipPos.x - bodyPos.x, hipPos.y - bodyPos.y, hipPos.z - bodyPos.z};
    f32 stretchLen = vecLenSq(toHip);
    if (stretchLen > zero) {
        const f32 invLen = invSqrtF32(stretchLen);
        stretchLen *= invLen;
        toHip.x *= invLen;
        toHip.y *= invLen;
        toHip.z *= invLen;
    }

    const f32 maxStretch = loadConstF32(kParamMaxStretchAddr);
    if ((stretchLen - maxStretch) > zero && toHip.x == toHip.x && toHip.y == toHip.y &&
        toHip.z == toHip.z) {
        botw::GuestLocal<botw::be<u32>> motionType;
        motionType.ptr()->set(19u);
        botw::abi::call<void>(0x03487360u, loadPtr(leg, 124u), motionType.ptr());

        const f32 pullbackDist = loadConstF32(kParamMaxStretchAddr);
        const f32 pullbackScale = loadConstF32(kConstPullbackScaleAddr);
        const Vec3 scaledDir = {toHip.x * pullbackDist, toHip.y * pullbackDist,
                                toHip.z * pullbackDist};
        botw::GuestLocal<std::array<u8, 12>> newPosBuf;
        storeF32(newPosBuf.ptr()->data(), 0u, subScaledF32(hipPos.x, scaledDir.x, pullbackScale));
        storeF32(newPosBuf.ptr()->data(), 4u, subScaledF32(hipPos.y, scaledDir.y, pullbackScale));
        storeF32(newPosBuf.ptr()->data(), 8u, subScaledF32(hipPos.z, scaledDir.z, pullbackScale));
        botw::abi::call<void>(0x03486d80u, loadPtr(leg, 124u), newPosBuf.ptr()->data(), 1u);
        return;
    }

    botw::GuestLocal<botw::be<u32>> motionType;
    motionType.ptr()->set(13u);
    botw::abi::call<void>(0x03487360u, loadPtr(leg, 124u), motionType.ptr());
#else
    (void)leg;
    (void)ctx;
    (void)cfg;
#endif
}

void updateLegController(u8* leg, u8* ctx, const u8* cfg) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_020644fc;

    const u32 initLegIdx = loadU32(ctx, 520u);
    const u32 activeMask = loadU32(ctx, 340u);
    const u32 bitShift = initLegIdx & 0x3fu;
    const u32 legBit = (bitShift < 32u) ? (1u << bitShift) : 0u;
    if ((activeMask & legBit) == 0u)
        return;

    botw::GuestLocal<botw::be<u32>> motionType;
    const u32 actorStateFlags = loadU32(loadPtr(ctx, 336u), 3724u);
    motionType.ptr()->set((actorStateFlags & 2u) != 0u ? 13u : 19u);
    botw::abi::call<void>(0x03487360u, loadPtr(leg, 124u), motionType.ptr());

    u8* rigidBody = loadPtr(leg, 124u);
    const u32 prevContactFlag = (loadU32(leg, 128u) >> 4) & 1u;
    const s32 legCount = loadS32(ctx, 324u);
    u32 curContactFlag = 0u;
    u8* contactList = loadPtr(rigidBody, 100u);
    if (contactList != nullptr && loadU32(contactList, 8u) != 0u) {
        botw::GuestLocal<std::array<u8, 20>> contactOut;
        botw::abi::call<void>(0x034cefacu, contactOut.ptr()->data(), addOffset(contactList, 52u),
                              loadU32(contactList, 8u));
        const u32 first = loadU32(contactOut.ptr()->data(), 0u);
        const u32 second = loadU32(contactOut.ptr()->data(), 8u);
        if (first != second)
            curContactFlag = 1u;
    }

    const f32 zero = loadConstF32(kConstZeroAddr);
    const f32 one = loadConstF32(kConstOneAddr);
    if (prevContactFlag != curContactFlag) {
        u32 flags = loadU32(leg, 128u);
        if (curContactFlag != 0u) {
            storeU32(leg, 128u, flags | 0x10u);
            botw::GuestLocal<std::array<u8, 16>> handleA;
            storeU32(handleA.ptr()->data(), 0u, 0u);
            storeU32(handleA.ptr()->data(), 4u, 0u);
            storeU32(handleA.ptr()->data(), 8u, 0u);
            storeU32(handleA.ptr()->data(), 12u, 0u);
            botw::abi::call<void>(0x0383e968u, loadPtr(ctx, 336u),
                                  botw::guest_to_host<const u8>(kEffectKeyAAddr), 1u,
                                  handleA.ptr()->data());

            const u32 effLegIdx = loadU32(ctx, 520u);
            u8* effAnchor = getLegAnchorPosPtr(ctx, effLegIdx);
            u8* effObjA = loadPtr(handleA.ptr()->data(), 8u);
            if (effObjA != nullptr &&
                loadU32(effObjA, 12u) == loadU32(handleA.ptr()->data(), 12u)) {
                storeVec3(effObjA, 124u, loadVec3(effAnchor, 0u));
                storeU16(effObjA, 84u, static_cast<u16>(loadU16(effObjA, 84u) | 256u));
                storeU16(effObjA, 86u, static_cast<u16>(loadU16(effObjA, 86u) | 256u));
            }

            u8* worldActor = loadPtr(loadGlobalPtr(kGlobalWorldMgrPtrAddr), 20u);
            u8* queryAnchor = getLegAnchorPosPtr(ctx, loadU32(ctx, 520u));
            botw::GuestLocal<std::array<u8, 12>> queryPos;
            storeVec3(queryPos.ptr()->data(), 0u, loadVec3(queryAnchor, 0u));
            botw::GuestLocal<botw::be<u32>> outTri;
            botw::GuestLocal<botw::be<f32>> outHeight;
            botw::GuestLocal<botw::be<u32>> outMat;
            botw::GuestLocal<botw::be<u32>> outSubMat;
            const u32 hit = botw::abi::call<u32>(
                0x03780028u, loadGlobalPtr(kGlobalTerrainMgrPtrAddr), queryPos.ptr()->data(),
                outTri.ptr(), outHeight.ptr(), outMat.ptr(), outSubMat.ptr(), 0u, 0u);
            if (hit != 0u) {
                storeF32(queryPos.ptr()->data(), 4u, outHeight.ptr()->get());
                u8* effectMgr = loadPtr(loadPtr(worldActor, 920u), 64u);
                if (effectMgr != nullptr) {
                    botw::abi::call<void>(0x03b9fc80u, effectMgr, 0u, outMat.ptr()->get());
                    const u32 matTag =
                        botw::abi::call<u32>(0x0383a3a0u, loadGlobalPtr(kGlobalMatMgrPtrAddr),
                                             outMat.ptr()->get(), outSubMat.ptr()->get());
                    botw::abi::call<void>(0x03b9fc80u, effectMgr, 1u, matTag);
                }

                botw::GuestLocal<std::array<u8, 16>> handleB;
                storeU32(handleB.ptr()->data(), 0u, 0u);
                storeU32(handleB.ptr()->data(), 4u, 0u);
                storeU32(handleB.ptr()->data(), 8u, 0u);
                storeU32(handleB.ptr()->data(), 12u, 0u);
                botw::abi::call<void>(0x0383e968u, worldActor,
                                      botw::guest_to_host<const u8>(kEffectKeyBAddr), 0u,
                                      handleB.ptr()->data());
                u8* effObjB = loadPtr(handleB.ptr()->data(), 0u);
                if (effObjB != nullptr &&
                    loadU32(effObjB, 12u) == loadU32(handleB.ptr()->data(), 4u)) {
                    botw::GuestLocal<std::array<u8, 12>> upBuf;
                    botw::GuestLocal<std::array<u8, 12>> fwdBuf;
                    botw::GuestLocal<std::array<u8, 12>> rightBuf;
                    botw::GuestLocal<std::array<u8, 12>> crossTmp;
                    storeVec3(upBuf.ptr()->data(), 0u, {zero, one, zero});
                    const f32 dot = addF32(zero * zero, one * zero) + zero;
                    if (std::fabs(dot) > loadConstF32(kConstCollinearThreshAddr))
                        storeVec3(fwdBuf.ptr()->data(), 0u, {one, zero, zero});
                    else
                        storeVec3(fwdBuf.ptr()->data(), 0u, {zero, zero, one});

                    botw::abi::call<void>(0x03c6fc8cu, upBuf.ptr()->data(), fwdBuf.ptr()->data(),
                                          crossTmp.ptr()->data());
                    Vec3 rightVec = loadVec3(crossTmp.ptr()->data(), 0u);
                    const f32 rightLenSq = vecLenSq(rightVec);
                    if (rightLenSq > zero) {
                        const f32 invLen = invSqrtF32(rightLenSq);
                        rightVec.x *= invLen;
                        rightVec.y *= invLen;
                        rightVec.z *= invLen;
                    }
                    storeVec3(rightBuf.ptr()->data(), 0u, rightVec);

                    botw::abi::call<void>(0x03c6fc8cu, rightBuf.ptr()->data(), upBuf.ptr()->data(),
                                          crossTmp.ptr()->data());
                    Vec3 fwdVec = loadVec3(crossTmp.ptr()->data(), 0u);
                    const f32 fwdLenSq = vecLenSq(fwdVec);
                    if (fwdLenSq > zero) {
                        const f32 invLen = invSqrtF32(fwdLenSq);
                        fwdVec.x *= invLen;
                        fwdVec.y *= invLen;
                        fwdVec.z *= invLen;
                    }

                    botw::GuestLocal<std::array<u8, 48>> effMtx;
                    const Vec3 upVec = loadVec3(upBuf.ptr()->data(), 0u);
                    const Vec3 posVec = loadVec3(queryPos.ptr()->data(), 0u);
                    storeMtx34(effMtx.ptr()->data(), rightVec, upVec, fwdVec, posVec);
                    botw::abi::call<void>(0x03c6fe5cu, effMtx.ptr()->data(),
                                          addOffset(effObjB, 124u));
                    storeF32(effObjB, 112u, loadConstF32(kEffectScaleVecAddr));
                    storeF32(effObjB, 116u, loadConstF32(kEffectScaleVecAddr + 4u));
                    storeF32(effObjB, 120u, loadConstF32(kEffectScaleVecAddr + 8u));
                    storeU32(effObjB, 312u, loadU32(effObjB, 312u) | 8u);
                }
            }
        } else {
            storeU32(leg, 128u, flags & ~0x10u);
        }
    }

    const s32 halfCount = legCount / 2;
    const s32 stepIdx = loadS32(leg, 132u);
    const Vec3 fwdBase = loadVec3(ctx, 232u);
    if (halfCount > stepIdx) {
        storeVec3(ctx, 496u, fwdBase);
    } else {
        storeF32(ctx, 496u, -fwdBase.x);
        storeF32(ctx, 500u, -fwdBase.y);
        storeF32(ctx, 504u, -fwdBase.z);
    }

    const f32 countF = static_cast<f32>(static_cast<f64>(legCount));
    const f32 sectorAngle = loadConstF32(kConstTwoPiAddr) / countF;
    const s32 remHalf = stepIdx - ppcDivS32(stepIdx, halfCount) * halfCount;
    const s32 shifted = (loadS32(ctx, 520u) - remHalf) + legCount;
    const s32 wrapped = shifted - ppcDivS32(shifted, legCount) * legCount;
    const f32 wrappedF = static_cast<f32>(static_cast<f64>(wrapped));
    const f32 yawAngle = sectorAngle * ((wrappedF + wrappedF) + one);
    botw::abi::call<void>(0x02065bb4u, addOffset(ctx, 496u), yawAngle);
    botw::abi::call<void>(0x03c6fe08u, addOffset(ctx, 76u), addOffset(ctx, 496u),
                          addOffset(ctx, 496u));

    botw::GuestLocal<std::array<u8, 12>> bodyPosBuf;
    botw::abi::call<void>(0x034895d0u, bodyPosBuf.ptr()->data(), loadPtr(leg, 124u));
    const Vec3 hipPos = loadVec3(ctx, 208u);
    const Vec3 bodyPos = loadVec3(bodyPosBuf.ptr()->data(), 0u);
    Vec3 hipToBody = {hipPos.x - bodyPos.x, hipPos.y - bodyPos.y, hipPos.z - bodyPos.z};
    f32 stretchDist = vecLenSq(hipToBody);
    if (stretchDist > zero) {
        const f32 invLen = invSqrtF32(stretchDist);
        stretchDist *= invLen;
    }

    u32 legFlags = loadU32(leg, 128u);
    if ((stretchDist - loadConstF32(kParamMaxStretchAddr)) > zero)
        legFlags |= 0x1000u;
    else
        legFlags &= ~0x1000u;
    storeU32(leg, 128u, legFlags);

    if (botw::abi::call<u32>(0x02041e60u, loadPtr(ctx, 336u)) != 0u) {
        botw::abi::call<void>(0x0205fbc0u, leg, ctx, cfg);
    } else if ((loadU32(leg, 128u) & 1u) != 0u) {
        updateSwingLegTarget(leg, ctx, cfg);
    } else {
        updateStanceLegTarget(leg, ctx, cfg);
    }

    u8* actor = loadPtr(ctx, 336u);
    f32 blendT = loadF32(ctx, 200u);
    if (blendT < zero)
        blendT = zero;
    else if (blendT > one)
        blendT = one;
    if ((loadU32(actor, 3724u) & 0x10000u) != 0u)
        blendT = zero;

    const f32 reachMin = loadConstF32(kParamReachMinAddr);
    const f32 reachMax = loadConstF32(kParamReachMaxAddr);
    const f32 heightMin = loadConstF32(kParamHeightMinAddr);
    const f32 heightMax = loadConstF32(kParamHeightMaxAddr);
    const f32 reach = std::fma(reachMin - reachMax, blendT, reachMax);
    const f32 height = std::fma(heightMin - heightMax, blendT, heightMax);

    const u32 arrCount = loadU32(actor, 3904u);
    u8* arrPtr = loadPtr(actor, 3908u);
    const u32 legIdx = loadU32(ctx, 520u);
    if (legIdx < arrCount)
        arrPtr = addOffset(arrPtr, legIdx << 3);

    botw::GuestLocal<std::array<u8, 12>> baseDirBuf;
    storeF32(baseDirBuf.ptr()->data(), 0u, loadF32(arrPtr, 0u));
    storeF32(baseDirBuf.ptr()->data(), 4u, zero);
    storeF32(baseDirBuf.ptr()->data(), 8u, loadF32(arrPtr, 4u));
    botw::abi::call<void>(0x03c6fe08u, addOffset(ctx, 76u), baseDirBuf.ptr()->data(),
                          baseDirBuf.ptr()->data());

    const Vec3 footPos = loadVec3(leg, 48u);
    const Vec3 hipNow = loadVec3(ctx, 208u);
    Vec3 legDir = {footPos.x - hipNow.x, footPos.y - hipNow.y, footPos.z - hipNow.z};
    const f32 legDirLenSq = vecLenSq(legDir);
    if (legDirLenSq > zero) {
        const f32 invLen = invSqrtF32(legDirLenSq);
        legDir.x *= invLen;
        legDir.y *= invLen;
        legDir.z *= invLen;
    }

    const Vec3 upDir = loadVec3(ctx, 196u);
    const f32 upDot = std::fma(legDir.z, upDir.z, addF32(legDir.x * upDir.x, legDir.y * upDir.y));
    legDir.x = subScaledF32(legDir.x, upDir.x, upDot);
    legDir.y = subScaledF32(legDir.y, upDir.y, upDot);
    legDir.z = subScaledF32(legDir.z, upDir.z, upDot);

    const f32 horizLenSq = vecLenSq(legDir);
    if (horizLenSq > zero) {
        const f32 invLen = invSqrtF32(horizLenSq);
        legDir.x *= invLen;
        legDir.y *= invLen;
        legDir.z *= invLen;
    }

    const Vec3 baseDir = loadVec3(baseDirBuf.ptr()->data(), 0u);
    const f32 dirBlend = loadConstF32(kParamDirBlendAddr);
    Vec3 blendedDir = {
        std::fma(legDir.x - baseDir.x, dirBlend, baseDir.x),
        std::fma(legDir.y - baseDir.y, dirBlend, baseDir.y),
        std::fma(legDir.z - baseDir.z, dirBlend, baseDir.z),
    };
    const f32 blendedLenSq = vecLenSq(blendedDir);
    if (blendedLenSq > zero) {
        const f32 invLen = invSqrtF32(blendedLenSq);
        blendedDir.x *= invLen;
        blendedDir.y *= invLen;
        blendedDir.z *= invLen;
    }

    const Vec3 kneeOffset = {blendedDir.x * reach, blendedDir.y * reach, blendedDir.z * reach};
    const Vec3 hipFinal = loadVec3(ctx, 208u);
    const Vec3 upFinal = loadVec3(ctx, 196u);
    const Vec3 kneePos = {
        addScaledF32(kneeOffset.x + hipFinal.x, upFinal.x, height),
        addScaledF32(kneeOffset.y + hipFinal.y, upFinal.y, height),
        addScaledF32(kneeOffset.z + hipFinal.z, upFinal.z, height),
    };
    if (kneePos.x == kneePos.x && kneePos.y == kneePos.y && kneePos.z == kneePos.z)
        storeVec3(leg, 100u, kneePos);

    applyLegPhysicsImpulse(leg, ctx, cfg);

    if ((loadU32(ctx, 548u) & 0x80u) != 0u) {
        botw::GuestLocal<std::array<u8, 64>> fmtBuf;
        botw::abi::call<void>(0x02065198u, fmtBuf.ptr()->data(),
                              botw::guest_to_host<const u8>(kConstLegDebugFmtAddr),
                              loadU32(ctx, 520u), static_cast<f64>(loadF32(leg, 88u)));
    }
#else
    (void)leg;
    (void)ctx;
    (void)cfg;
#endif
}

} // namespace uking

BOTW_EXPORT(0x0205e434, &uking::updateLegStepPhase);
BOTW_EXPORT(0x0205fc24, &uking::updateSwingLegTarget);
BOTW_EXPORT(0x02060114, &uking::updateStanceLegTarget);
BOTW_EXPORT(0x02060680, &uking::applyLegPhysicsImpulse);
BOTW_EXPORT(0x02061360, &uking::updateLegController);
