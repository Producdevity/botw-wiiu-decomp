// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <utility>

namespace {

constexpr u32 kZeroAddrC944 = 0x1006cbdcu;
constexpr u32 kSignedBiasDoubleAddrC944 = 0x1006cbe0u;
constexpr u32 kTwoPiAddrC944 = 0x1006cbe8u;
constexpr u32 kStepFAddrC944 = 0x1006ce50u;
constexpr u32 kOneAddrC944 = 0x1006ce58u;
constexpr u32 kThreeAddrC944 = 0x1006ce5cu;
constexpr u32 kNegOneAddrC944 = 0x1006ce78u;
constexpr u32 kBestDistInitAddrC944 = 0x1006ce7cu;
constexpr u32 kHalfAddrC944 = 0x1006ce84u;
constexpr u32 kRadToIdxScaleAddrC944 = 0x1006ce8cu;
constexpr u32 kInv2Pow24AddrC944 = 0x1006ce94u;
constexpr u32 kUnsignedBiasDoubleAddrC944 = 0x1006ce98u;
constexpr u32 kPiAddrC944 = 0x1006ced8u;
constexpr u32 kRailSearchCooldownAddrC944 = 0x1006cefcu;
constexpr u32 kMaxDistAddrC944 = 0x1006cf08u;
constexpr u32 kMaxLookaheadStepAddrC944 = 0x1006cf4cu;
constexpr u32 kSteerMinAddrC944 = 0x1006cf50u;
constexpr u32 kSteerMaxAddrC944 = 0x1006cf54u;

constexpr u32 kSinCosTblAddrC944 = 0x10261368u;
constexpr u32 kGameDataMgrAddrC944 = 0x1046d5b0u;
constexpr u32 kRailMgrAddrC944 = 0x1047c318u;
constexpr u32 kDefaultTargetDirAddrC944 = 0x10549dd0u;
constexpr u32 kRailSearchTagAddrC944 = 0x10549fecu;
constexpr u32 kDefaultNumAddrC944 = 0x1054d580u;
constexpr u32 kDefaultDenAddrC944 = 0x1054d584u;

inline u8 readU8C944(const u8* ptr) { return *ptr; }

inline u32 readU32C944(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(ptr));
}

inline s32 readS32C944(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(ptr));
}

inline f32 readF32C944(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(ptr));
}

inline u8* readPtrC944(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(ptr));
}

inline void writeU32C944(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }

inline void writeF32C944(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

inline u32 readGuestU32C944(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readGuestF32C944(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline f64 readGuestF64C944(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

inline u8* guestPtrC944(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

inline u8* readGuestPtrC944(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

template <typename... Args> inline u8* callPtrC944(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline u32 callU32C944(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline u64 callU64C944(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline f32 callF32C944(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args> inline void callVoidC944(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

inline f32 negateF32C944(f32 val) {
    return std::bit_cast<f32>(std::bit_cast<u32>(val) ^ 0x80000000u);
}

inline f32 invSqrtC944(f32 value, f32 half, f32 three) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    return std::fmaf(-estSq, value, three) * halfEst;
}

inline f32 fnmsubsC944(f32 a, f32 c, f32 b) {
    return static_cast<f32>(
        -std::fma(static_cast<f64>(a), static_cast<f64>(c), -static_cast<f64>(b)));
}

inline f32 dot2dPsC944(f32 ax, f32 az, f32 bx, f32 bz) {
    const f32 px = ax * bx;
    const f32 pz = az * bz;
    return px + pz;
}

inline s32 ppcFloatToS32C944(f32 val) {
    const f64 d = static_cast<f64>(val);
    if (std::isnan(d) || d <= -2147483648.0) {
        return std::numeric_limits<s32>::min();
    }
    if (d >= 2147483647.0) {
        return std::numeric_limits<s32>::max();
    }
    return static_cast<s32>(d);
}

inline f32 convertSignedU32ToF32C944(u32 rawVal) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (rawVal ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - readGuestF64C944(kSignedBiasDoubleAddrC944));
}

inline f32 convertUnsignedU32ToF32C944(u32 rawVal) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | rawVal;
    return static_cast<f32>(std::bit_cast<f64>(bits) -
                            readGuestF64C944(kUnsignedBiasDoubleAddrC944));
}

inline f32 lookupParamPairC944(const u8* param, s32 slotIdx, bool second) {
    const u8* const table = readPtrC944(param + 0xf4u);
    const f32 scale = readF32C944(param + 0xecu);
    if (slotIdx == 0 || table == nullptr) {
        const u32 defAddr = second ? kDefaultDenAddrC944 : kDefaultNumAddrC944;
        return readGuestF32C944(defAddr) * scale;
    }
    const std::ptrdiff_t byteOff = static_cast<std::ptrdiff_t>(slotIdx) * 8 - (second ? 0 : 4);
    return readF32C944(table + byteOff) * scale;
}

inline f32 lerpAngleC944(f32 fromAng, f32 toAng, f32 weight, f32 zeroF, f32 piF, f32 twoPiF) {
    const f32 diff = toAng - fromAng;
    f32 wrapDiff = diff;
    if (wrapDiff < zeroF) {
        wrapDiff += twoPiF;
    }
    f32 signedWeight = weight;
    if (wrapDiff > piF) {
        signedWeight = negateF32C944(signedWeight);
    }
    f32 result = 0.0f;
    if (!(signedWeight < zeroF)) {
        if (fromAng > toAng) {
            const f32 delta = (toAng + twoPiF) - fromAng;
            result = std::fmaf(delta, signedWeight, fromAng);
            if (!(result < twoPiF)) {
                result -= twoPiF;
            }
        } else {
            result = std::fmaf(diff, signedWeight, fromAng);
        }
    } else {
        if (toAng > fromAng) {
            const f32 fromPlus = fromAng + twoPiF;
            const f32 delta = toAng - fromPlus;
            result = fnmsubsC944(delta, signedWeight, fromPlus);
            if (!(result < twoPiF)) {
                result -= twoPiF;
            }
        } else {
            result = fnmsubsC944(diff, signedWeight, fromAng);
        }
    }
    return result;
}

inline void evalSinCosIdxC944(f32 angle, f32 radToIdxScale, f32 inv2Pow24, f32& outSin,
                              f32& outCos) {
    const u64 raw64 = callU64C944(0x0421184cu, angle * radToIdxScale);
    const u32 rawIdx = static_cast<u32>(raw64 & 0xffffffffu);
    const u32 frac = rawIdx & 0x00ffffffu;
    const u32 idxOff = ((rawIdx >> 24) & 0xffu) << 4;
    const u32 entryAddr = kSinCosTblAddrC944 + idxOff;
    const f32 t = convertUnsignedU32ToF32C944(frac) * inv2Pow24;
    const f32 sinBase = readGuestF32C944(entryAddr + 0x00u);
    const f32 sinDelta = readGuestF32C944(entryAddr + 0x04u);
    const f32 cosBase = readGuestF32C944(entryAddr + 0x08u);
    const f32 cosDelta = readGuestF32C944(entryAddr + 0x0cu);
    outSin = std::fmaf(sinDelta, t, sinBase);
    outCos = std::fmaf(cosDelta, t, cosBase);
}

inline void resetRailSteeringStateC944(u8* self, f32 zeroF) {
    writeF32C944(self + 0x158u, zeroF);
    writeF32C944(self + 0x154u, zeroF);
    writeF32C944(self + 0x150u, zeroF);
    writeF32C944(self + 0x160u, zeroF);
}

inline f32 clampAcosInputC944(f32 val, f32 negOneF, f32 oneF) {
    if (val < negOneF) {
        return negOneF;
    }
    if (val > oneF) {
        return oneF;
    }
    return val;
}

inline f32 clampSteeringC944(f32 val) {
    const f32 minSteer = readGuestF32C944(kSteerMinAddrC944);
    if (val < minSteer) {
        return minSteer;
    }
    const f32 maxSteer = readGuestF32C944(kSteerMaxAddrC944);
    if (val > maxSteer) {
        return maxSteer;
    }
    return val;
}

struct BestRailSegmentC944 {
    u8* rail = nullptr;
    s32 idxA = 0;
    s32 idxB = 0;
    f32 dirX = 0.0f;
    f32 dirZ = 0.0f;
    f32 dist = 0.0f;
};

inline void evaluateRailSegmentC944(u8* rail, s32 idx0, s32 idx1, u8* pos2d, f32 zeroF, f32 halfF,
                                    f32 threeF, BestRailSegmentC944& best) {
    const u8* const p0xPtr =
        callPtrC944(0x0314d6a0u, callPtrC944(0x0314daf0u, rail, static_cast<u32>(idx0)));
    const f32 p0x = readF32C944(p0xPtr + 0x00u);
    const u8* const p0zPtr =
        callPtrC944(0x0314d6a0u, callPtrC944(0x0314daf0u, rail, static_cast<u32>(idx0)));
    const f32 p0z = readF32C944(p0zPtr + 0x08u);
    const u8* const p1xPtr =
        callPtrC944(0x0314d6a0u, callPtrC944(0x0314daf0u, rail, static_cast<u32>(idx1)));
    const f32 p1x = readF32C944(p1xPtr + 0x00u);
    const u8* const p1zPtr =
        callPtrC944(0x0314d6a0u, callPtrC944(0x0314daf0u, rail, static_cast<u32>(idx1)));
    const f32 p1z = readF32C944(p1zPtr + 0x08u);

    f32 dx = p1x - p0x;
    f32 dz = p1z - p0z;
    f32 segLen = std::fmaf(dx, dx, dz * dz);
    if (segLen > zeroF) {
        const f32 inv = invSqrtC944(segLen, halfF, threeF);
        dx *= inv;
        dz *= inv;
        segLen *= inv;
    }
    if (segLen == zeroF) {
        return;
    }

    botw::GuestLocal<std::array<u8, 0x10>> line2d;
    writeF32C944(line2d.ptr()->data() + 0x00u, p0x);
    writeF32C944(line2d.ptr()->data() + 0x04u, p0z);
    writeF32C944(line2d.ptr()->data() + 0x08u, dx);
    writeF32C944(line2d.ptr()->data() + 0x0cu, dz);

    botw::GuestLocal<be<f32>> projT;
    const f32 dist = callF32C944(0x030c4a04u, pos2d, line2d.ptr()->data(), projT.ptr());
    const f32 tVal = static_cast<f32>(*projT.ptr());
    if (!(zeroF > tVal) && !(tVal > segLen) && dist < best.dist) {
        best.rail = rail;
        best.idxA = idx0;
        best.idxB = idx1;
        best.dirX = dx;
        best.dirZ = dz;
        best.dist = dist;
    }
}

struct RingBuf3F384 {
    gptr<u8> buf;
    be<s32> capacity;
    be<s32> head;
    be<u32> count;
    std::array<u8, 48> storage;
};
BOTW_CHECK_SIZE(RingBuf3F384, 0x40);
BOTW_CHECK_OFFSET(RingBuf3F384, buf, 0x00);
BOTW_CHECK_OFFSET(RingBuf3F384, capacity, 0x04);
BOTW_CHECK_OFFSET(RingBuf3F384, head, 0x08);
BOTW_CHECK_OFFSET(RingBuf3F384, count, 0x0c);
BOTW_CHECK_OFFSET(RingBuf3F384, storage, 0x10);

constexpr u32 kF384ZeroAddr = 0x1006cbdcu;
constexpr u32 kF384SteerScaleTableAddr = 0x1006cda4u;
constexpr u32 kF384TurnRateTableAddr = 0x1006cdb8u;
constexpr u32 kF384OneAddr = 0x1006ce58u;
constexpr u32 kF384ThreeAddr = 0x1006ce5cu;
constexpr u32 kF384ConstCe60Addr = 0x1006ce60u;
constexpr u32 kF384ConstCe68Addr = 0x1006ce68u;
constexpr u32 kF384ConstCe74Addr = 0x1006ce74u;
constexpr u32 kF384NegOneAddr = 0x1006ce78u;
constexpr u32 kF384ConstCe7cAddr = 0x1006ce7cu;
constexpr u32 kF384HalfAddr = 0x1006ce84u;
constexpr u32 kF384UnsignedBiasDoubleAddr = 0x1006ce98u;
constexpr u32 kF384ConstCedcAddr = 0x1006cedcu;
constexpr u32 kF384ConstCee0Addr = 0x1006cee0u;
constexpr u32 kF384ConstCee4Addr = 0x1006cee4u;
constexpr u32 kF384ConstCf5cAddr = 0x1006cf5cu;
constexpr u32 kF384ConstCf68Addr = 0x1006cf68u;
constexpr u32 kF384ConstCf6cAddr = 0x1006cf6cu;
constexpr u32 kF384ConstCf70Addr = 0x1006cf70u;
constexpr u32 kF384ConstCf74Addr = 0x1006cf74u;
constexpr u32 kF384ConstCf78Addr = 0x1006cf78u;
constexpr u32 kF384ConstCf7cAddr = 0x1006cf7cu;
constexpr u32 kF384ConstCf80Addr = 0x1006cf80u;

constexpr u32 kF384ModeTableInnerGuardAddr = 0x104862f4u;
constexpr u32 kF384ModeTableGuardAddr = 0x104862f8u;
constexpr u32 kF384ModeTableValuesAddr = 0x10489458u;
constexpr u32 kF384ModeTableCountAddr = 0x10489470u;
constexpr u32 kF384ModeTablePtrAddr = 0x10489474u;
constexpr u32 kF384SpreadAngleAddr = 0x104b28f4u;
constexpr u32 kF384DefaultNumAddr = 0x1054d580u;
constexpr u32 kF384DefaultDenAddr = 0x1054d584u;

inline u8 readU8F384(const u8* ptr) { return *ptr; }

inline u32 readU32F384(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(ptr));
}

inline s32 readS32F384(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(ptr));
}

inline f32 readF32F384(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(ptr));
}

inline u8* readPtrF384(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(ptr));
}

inline void writeU8F384(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32F384(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }

inline void writeF32F384(u8* ptr, f32 val) { *reinterpret_cast<be<f32>*>(ptr) = val; }

inline u32 readGuestU32F384(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readGuestF32F384(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline f64 readGuestF64F384(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f64>(*botw::guest_to_host<be<f64>>(addr));
#else
    (void)addr;
    return 0.0;
#endif
}

inline void writeGuestU32F384(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline s32 readModeTableEntryF384(u32 idx) {
#if BOTW_GUEST_LAYOUT
    const u32 count = readGuestU32F384(kF384ModeTableCountAddr);
    const u32 ptrAddr = readGuestU32F384(kF384ModeTablePtrAddr);
    const u8* const tbl = botw::guest_to_host<u8>(ptrAddr);
    return readS32F384(idx < count ? (tbl + idx * 4u) : tbl);
#else
    (void)idx;
    return 0;
#endif
}

template <typename... Args> inline u8* callPtrF384(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline f32 callF32F384(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0f;
#endif
}

template <typename... Args> inline f64 callF64F384(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<f64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0.0;
#endif
}

template <typename... Args> inline void callVoidF384(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

inline f32 negateF32F384(f32 val) {
    return std::bit_cast<f32>(std::bit_cast<u32>(val) ^ 0x80000000u);
}

inline f32 fselF384(f32 cond, f32 ifGeZero, f32 ifLtZero) {
    return cond >= 0.0f ? ifGeZero : ifLtZero;
}

inline f32 invSqrtF384(f32 value, f32 half, f32 three) {
    if (std::isinf(value)) {
        return std::bit_cast<f32>(0x7fc00000u);
    }
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(value));
    const f32 estSq = static_cast<f32>(est * est);
    const f32 halfEst = static_cast<f32>(est * static_cast<f64>(half));
    return std::fmaf(-estSq, value, three) * halfEst;
}

inline f32 convertUnsignedU32ToF32F384(u32 rawVal) {
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | rawVal;
    return static_cast<f32>(std::bit_cast<f64>(bits) -
                            readGuestF64F384(kF384UnsignedBiasDoubleAddr));
}

inline void ensureModeTableF384() {
    if (readGuestU32F384(kF384ModeTableGuardAddr) != 0u) {
        return;
    }
    writeGuestU32F384(kF384ModeTableCountAddr, 0u);
    writeGuestU32F384(kF384ModeTablePtrAddr, 0u);
    writeGuestU32F384(kF384ModeTableGuardAddr, 1u);
    u8* const lockObj = callPtrF384(0x030ac77cu);
    callVoidF384(0x030bb668u, lockObj);
    if (readGuestU32F384(kF384ModeTablePtrAddr) == 0u) {
        if (readGuestU32F384(kF384ModeTableInnerGuardAddr) == 0u) {
            constexpr std::array<u32, 6> kModeValues = {
                0u, 1u, 3u, 0xffffffffu, 0xfffffffcu, 0xfffffffeu,
            };
            for (u32 idx = 0u; idx < kModeValues.size(); ++idx) {
                writeGuestU32F384(kF384ModeTableValuesAddr + idx * 4u, kModeValues[idx]);
            }
            writeGuestU32F384(kF384ModeTableInnerGuardAddr, 1u);
        }
        writeGuestU32F384(kF384ModeTableCountAddr, 6u);
        writeGuestU32F384(kF384ModeTablePtrAddr, kF384ModeTableValuesAddr);
    }
    callVoidF384(0x030bb69cu, lockObj);
}

inline f32 lookupParamPairF384(const u8* param, s32 slotIdx, bool second) {
    const u8* const table = (slotIdx != 0) ? readPtrF384(param + 0xf4u) : nullptr;
    if (slotIdx == 0 || table == nullptr) {
        const f32 scale = readF32F384(param + 0xecu);
        const u32 defAddr = second ? kF384DefaultDenAddr : kF384DefaultNumAddr;
        return readGuestF32F384(defAddr) * scale;
    }
    (void)readU32F384(param + 0xf8u);
    const f32 scale = readF32F384(param + 0xecu);
    const std::ptrdiff_t byteOff = static_cast<std::ptrdiff_t>(slotIdx) * 8 - (second ? 0 : 4);
    return readF32F384(table + byteOff) * scale;
}

inline f32 readRingSpanF32F384(const u8* base, s32 head, s32 cap, u32 idx, u32 fieldOff) {
    s32 slot = static_cast<s32>(static_cast<u32>(head) + idx);
    if (slot >= cap) {
        slot = static_cast<s32>(static_cast<u32>(slot) - static_cast<u32>(cap));
    }
    return readF32F384(base + static_cast<u32>(slot) * 0x10u + fieldOff);
}

constexpr u32 kZeroAddrD68 = 0x1006cbdcu;
constexpr u32 kEventPairCbecAddrD68 = 0x1006cbecu;
constexpr u32 kEventPairCbf0AddrD68 = 0x1006cbf0u;
constexpr u32 kEventPairCbf4AddrD68 = 0x1006cbf4u;
constexpr u32 kEventPairCbf8AddrD68 = 0x1006cbf8u;
constexpr u32 kConstCe54AddrD68 = 0x1006ce54u;
constexpr u32 kConstCe78AddrD68 = 0x1006ce78u;
constexpr u32 kHalfAddrD68 = 0x1006ce84u;
constexpr u32 kConstCf1cAddrD68 = 0x1006cf1cu;
constexpr u32 kConstCf84AddrD68 = 0x1006cf84u;

#if BOTW_GUEST_LAYOUT
constexpr u32 kEmptyStringAddrD68 = 0x10263a00u;
#endif

constexpr u32 kModeTableInnerGuardAddrD68 = 0x104862f4u;
constexpr u32 kModeTableGuardAddrD68 = 0x104862f8u;
constexpr u32 kModeTableValuesAddrD68 = 0x10489458u;
constexpr u32 kModeTableCountAddrD68 = 0x10489470u;
constexpr u32 kModeTablePtrAddrD68 = 0x10489474u;

constexpr u32 kStrD5f0AddrD68 = 0x1054d5f0u;
constexpr u32 kStrD5f8AddrD68 = 0x1054d5f8u;
constexpr u32 kStrD608AddrD68 = 0x1054d608u;
constexpr u32 kStrD610AddrD68 = 0x1054d610u;
constexpr u32 kStrD618AddrD68 = 0x1054d618u;
constexpr u32 kStrD620AddrD68 = 0x1054d620u;
constexpr u32 kStrD638AddrD68 = 0x1054d638u;
constexpr u32 kStrD658AddrD68 = 0x1054d658u;
constexpr u32 kStrD660AddrD68 = 0x1054d660u;
constexpr u32 kStrD668AddrD68 = 0x1054d668u;
constexpr u32 kStrD670AddrD68 = 0x1054d670u;
constexpr u32 kStrD698AddrD68 = 0x1054d698u;
constexpr u32 kStrD6a0AddrD68 = 0x1054d6a0u;
constexpr u32 kStrD6d0AddrD68 = 0x1054d6d0u;
constexpr u32 kStrD6f0AddrD68 = 0x1054d6f0u;

inline u8 readU8D68(const u8* ptr) { return *ptr; }

inline u32 readU32D68(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(ptr));
}

inline s32 readS32D68(const u8* ptr) {
    return static_cast<s32>(*reinterpret_cast<const be<s32>*>(ptr));
}

inline f32 readF32D68(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(ptr));
}

inline u8* readPtrD68(const u8* ptr) {
    return static_cast<u8*>(*reinterpret_cast<const gptr<u8>*>(ptr));
}

inline void writeU32D68(u8* ptr, u32 val) { *reinterpret_cast<be<u32>*>(ptr) = val; }

#if BOTW_GUEST_LAYOUT
inline u8 readGuestU8D68(u32 addr) { return *botw::guest_to_host<u8>(addr); }
#endif

inline u32 readGuestU32D68(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

inline f32 readGuestF32D68(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

inline void writeGuestU32D68(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

inline u8* guestPtrD68(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return nullptr;
#endif
}

#if BOTW_GUEST_LAYOUT
inline u8* readGuestPtrD68(u32 addr) {
    const u32 target = static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}
#endif

template <typename... Args> inline u8* callPtrD68(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline u32 callU32D68(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline void callVoidD68(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

inline f32 negateF32D68(f32 val) {
    return std::bit_cast<f32>(std::bit_cast<u32>(val) ^ 0x80000000u);
}

inline bool safeStringsEqualGuestD68(u8* lhs, u32 rhsAddr) {
#if BOTW_GUEST_LAYOUT
    u8* const rhs = botw::guest_to_host<u8>(rhsAddr);
    callVoidD68(readU32D68(readPtrD68(lhs + 0x04u) + 0x1cu), lhs);
    callVoidD68(readU32D68(readPtrD68(lhs + 0x04u) + 0x1cu), lhs);
    const u32 lhsGuestBefore = readU32D68(lhs + 0x00u);
    callVoidD68(readU32D68(readPtrD68(rhs + 0x04u) + 0x1cu), rhs);
    const u32 rhsGuestAfter = readU32D68(rhs + 0x00u);
    if (lhsGuestBefore == rhsGuestAfter) {
        return true;
    }
    const u8* const lhsStr = readPtrD68(lhs + 0x00u);
    const u8* const rhsStr = readPtrD68(rhs + 0x00u);
    const u8 term = readGuestU8D68(kEmptyStringAddrD68);
    for (u32 idx = 0u; idx < 0x80001u; ++idx) {
        const u8 chA = readU8D68(lhsStr + idx);
        const u8 chB = readU8D68(rhsStr + idx);
        if (chA != chB) {
            return false;
        }
        if (chA == term) {
            return true;
        }
    }
    return false;
#else
    (void)lhs;
    (void)rhsAddr;
    return false;
#endif
}

inline void ensureModeTableD68() {
    if (readGuestU32D68(kModeTableGuardAddrD68) != 0u) {
        return;
    }
    writeGuestU32D68(kModeTableGuardAddrD68, 1u);
    writeGuestU32D68(kModeTableCountAddrD68, 0u);
    writeGuestU32D68(kModeTablePtrAddrD68, 0u);
    u8* const lockObj = callPtrD68(0x030ac77cu);
    callVoidD68(0x030bb668u, lockObj);
    if (readGuestU32D68(kModeTablePtrAddrD68) == 0u) {
        if (readGuestU32D68(kModeTableInnerGuardAddrD68) == 0u) {
            writeGuestU32D68(kModeTableInnerGuardAddrD68, 1u);
            constexpr std::array<u32, 6> kModeValues = {
                0u, 1u, 3u, 0xffffffffu, 0xfffffffcu, 0xfffffffeu,
            };
            for (u32 idx = 0u; idx < kModeValues.size(); ++idx) {
                writeGuestU32D68(kModeTableValuesAddrD68 + idx * 4u, kModeValues[idx]);
            }
        }
        writeGuestU32D68(kModeTableCountAddrD68, 6u);
        writeGuestU32D68(kModeTablePtrAddrD68, kModeTableValuesAddrD68);
    }
    callVoidD68(0x030bb69cu, lockObj);
}

inline s32 lookupModeTableD68(u32 modeIdx) {
#if BOTW_GUEST_LAYOUT
    const u32 count = readGuestU32D68(kModeTableCountAddrD68);
    const u8* arr = readGuestPtrD68(kModeTablePtrAddrD68);
    if (modeIdx < count) {
        arr += static_cast<std::ptrdiff_t>(modeIdx) * 4;
    }
    return readS32D68(arr);
#else
    (void)modeIdx;
    return 0;
#endif
}

inline bool checkEventPairD68(u8* animCtrl) {
    botw::GuestLocal<std::array<be<u32>, 2>> pair;
    (*pair.ptr())[0] = readGuestU32D68(kEventPairCbf4AddrD68);
    (*pair.ptr())[1] = readGuestU32D68(kEventPairCbf8AddrD68);
    return callU32D68(0x0370f324u, animCtrl, 0x16u, 0u, 0u, 0u, pair.ptr(), 1u) != 0u;
}

} // namespace

namespace uking {

u32 updateRailFollowSteering0228c944(u8* self, u8* outSteering, u8* ctx) {
    u8* const paramInit = readPtrC944(ctx + 0x00u);
    const u32 paramDistFn = readU32C944(readPtrC944(paramInit + 0xfcu) + 0xfcu);
    const f32 paramDist = callF32C944(paramDistFn, paramInit);
    const f32 minDist = readF32C944(readPtrC944(self + 0x5cu));
    if (paramDist < minDist) {
        return 0u;
    }

    u8* const railMgr = readGuestPtrC944(kRailMgrAddrC944);
    if (railMgr == nullptr) {
        return 0u;
    }

    bool abortRail = ((readU32C944(self + 0x28cu) >> 12) & 1u) != 0u;
    if (!abortRail) {
        u8* const gdt = readGuestPtrC944(kGameDataMgrAddrC944);
        botw::GuestLocal<u8> flagOut;
        *flagOut.ptr() = 0u;
        const u32 flagHandle = readU32C944(self + 0x248u);
        if (((readU32C944(gdt + 0x730u) >> 15) & 1u) == 0u && flagHandle != 0xffffffffu) {
            callVoidC944(0x0320f994u, readPtrC944(readPtrC944(gdt + 0x710u)), flagOut.ptr(),
                         flagHandle, readU8C944(gdt + 0x714u));
            abortRail = *flagOut.ptr() != 0u;
        } else if ((flagHandle >> 24) == readU32C944(gdt + 0x740u)) {
            callVoidC944(0x0320f994u, readPtrC944(readPtrC944(gdt + 0x710u)), flagOut.ptr(),
                         flagHandle & 0x00ffffffu, readU8C944(gdt + 0x714u));
            abortRail = *flagOut.ptr() != 0u;
        }
    }
    if (abortRail) {
        callVoidC944(0x033a7118u, self + 0x98u);
        callVoidC944(0x033a7118u, self + 0xe8u);
        return 0u;
    }

    botw::GuestLocal<std::array<u8, 0x0c>> rawPos;
    callVoidC944(0x0344c0b8u, readPtrC944(ctx + 0x04u), rawPos.ptr()->data());
    botw::GuestLocal<std::array<u8, 0x0c>> bodyPos;
    writeU32C944(bodyPos.ptr()->data() + 0x00u, readU32C944(rawPos.ptr()->data() + 0x00u));
    writeU32C944(bodyPos.ptr()->data() + 0x04u, readU32C944(rawPos.ptr()->data() + 0x04u));
    writeU32C944(bodyPos.ptr()->data() + 0x08u, readU32C944(rawPos.ptr()->data() + 0x08u));

    const f32 posX = readF32C944(bodyPos.ptr()->data() + 0x00u);
    const f32 posZ = readF32C944(bodyPos.ptr()->data() + 0x08u);
    botw::GuestLocal<std::array<u8, 0x08>> pos2d;
    writeF32C944(pos2d.ptr()->data() + 0x00u, posX);
    writeF32C944(pos2d.ptr()->data() + 0x04u, posZ);

    u8* const body = readPtrC944(ctx + 0x04u);
    u8* const fwdVec3 = body + 0x34u;
    const f32 zeroF = readGuestF32C944(kZeroAddrC944);
    const f32 threeF = readGuestF32C944(kThreeAddrC944);
    const f32 halfF = readGuestF32C944(kHalfAddrC944);

    f32 fwd2dX = readF32C944(body + 0x34u);
    f32 fwd2dZ = readF32C944(body + 0x3cu);
    const f32 fwdSq = std::fmaf(fwd2dX, fwd2dX, fwd2dZ * fwd2dZ);
    if (fwdSq > zeroF) {
        const f32 inv = invSqrtC944(fwdSq, halfF, threeF);
        fwd2dX *= inv;
        fwd2dZ *= inv;
    }

    const s32 slotIdx = readS32C944(ctx + 0x2cu);
    const f32 speedParam = lookupParamPairC944(readPtrC944(ctx + 0x00u), slotIdx, false);

    if (callU32C944(0x033a5e98u, self + 0x98u) == 0u) {
        if (readF32C944(self + 0x210u) < readGuestF32C944(kRailSearchCooldownAddrC944)) {
            return 0u;
        }
        writeF32C944(self + 0x210u, zeroF);
        u8* const railPoint = callPtrC944(0x037c6878u, railMgr, bodyPos.ptr()->data(),
                                          guestPtrC944(kRailSearchTagAddrC944));
        if (railPoint == nullptr) {
            return 0u;
        }
        u8* const rail = callPtrC944(0x0314e9f4u, railPoint);
        if (callU32C944(0x0314eeacu, rail) == 0u) {
            return 0u;
        }

        BestRailSegmentC944 best;
        best.dist = readGuestF32C944(kBestDistInitAddrC944);

        const s32 ptIdx = static_cast<s32>(callU32C944(0x033a6a50u, railPoint));
        if (ptIdx > 0) {
            evaluateRailSegmentC944(rail, ptIdx, ptIdx - 1, pos2d.ptr()->data(), zeroF, halfF,
                                    threeF, best);
        }
        const s32 lastIdx = static_cast<s32>(callU32C944(0x0314dae8u, rail) - 1u);
        if (ptIdx < lastIdx) {
            evaluateRailSegmentC944(rail, ptIdx, ptIdx + 1, pos2d.ptr()->data(), zeroF, halfF,
                                    threeF, best);
        }

        u8* connList = callPtrC944(0x0314e9fcu, railPoint);
        if (connList != nullptr) {
            while (true) {
                u8* const connPt = readPtrC944(connList);
                if (connPt == nullptr) {
                    break;
                }
                u8* const connRail = callPtrC944(0x0314e9f4u, connPt);
                if (callU32C944(0x0314eeacu, connRail) != 0u) {
                    if (callPtrC944(0x0314daf0u, connRail, 0u) == connPt) {
                        evaluateRailSegmentC944(connRail, 0, 1, pos2d.ptr()->data(), zeroF, halfF,
                                                threeF, best);
                    } else {
                        const s32 idxA = static_cast<s32>(callU32C944(0x0314dae8u, connRail) - 1u);
                        const s32 idxB = static_cast<s32>(callU32C944(0x0314dae8u, connRail) - 2u);
                        evaluateRailSegmentC944(connRail, idxA, idxB, pos2d.ptr()->data(), zeroF,
                                                halfF, threeF, best);
                    }
                }
                connList += 4u;
            }
        }

        if (best.rail == nullptr) {
            return 0u;
        }

        const f32 alignDot = dot2dPsC944(best.dirX, best.dirZ, fwd2dX, fwd2dZ);
        const s32 startIdx = alignDot < zeroF ? best.idxB : best.idxA;
        const s32 endIdx = alignDot < zeroF ? best.idxA : best.idxB;
        callVoidC944(0x033a613cu, self + 0x98u, best.rail,
                     convertSignedU32ToF32C944(static_cast<u32>(startIdx)));
        const f32 stepDirF =
            convertSignedU32ToF32C944(static_cast<u32>(endIdx) - static_cast<u32>(startIdx));
        callVoidC944(0x033a6174u, self + 0x98u, static_cast<u32>(ppcFloatToS32C944(stepDirF)));

        const u32 initStepFn = readU32C944(readPtrC944(self + 0xdcu) + 0x24u);
        callVoidC944(initStepFn, self + 0x98u, fwdVec3, 0u, readGuestF32C944(kStepFAddrC944));

        const s32 curPtIdx = ppcFloatToS32C944(readF32C944(self + 0xd0u));
        u8* const curPt =
            callPtrC944(0x0314daf0u, readPtrC944(self + 0xd4u), static_cast<u32>(curPtIdx));
        if (curPt == nullptr) {
            return 0u;
        }

        const f32 maxAdvance = callF32C944(0x0314d6c8u, curPt);
        f32 advanced = zeroF;
        const f32 stepF = readGuestF32C944(kStepFAddrC944);
        while (advanced < maxAdvance) {
            const u8* const ptA0 = callPtrC944(0x033a6198u, self + 0x98u);
            const u8* const ptA1 = callPtrC944(0x033a6198u, self + 0x98u);
            const f32 ax = readF32C944(ptA0 + 0x00u);
            const f32 az = readF32C944(ptA1 + 0x08u);
            const u8* const ptB0 = callPtrC944(0x033a6198u, self + 0xb8u);
            const u8* const ptB1 = callPtrC944(0x033a6198u, self + 0xb8u);
            const f32 bx = readF32C944(ptB0 + 0x00u);
            const f32 bz = readF32C944(ptB1 + 0x08u);
            if (!(dot2dPsC944(bx - ax, bz - az, bx - posX, bz - posZ) < zeroF)) {
                break;
            }
            const u32 stepFn = readU32C944(readPtrC944(self + 0xdcu) + 0x24u);
            callVoidC944(stepFn, self + 0x98u, fwdVec3, 0u, stepF);
            advanced += stepF;
        }
        if (!(advanced < maxAdvance)) {
            callVoidC944(0x033a7118u, self + 0x98u);
            return 0u;
        }
        callVoidC944(0x033a7118u, self + 0xe8u);
    }

    const f32 inv2Pow24 = readGuestF32C944(kInv2Pow24AddrC944);
    const f32 maxDist = readGuestF32C944(kMaxDistAddrC944);
    const f32 twoPiF = readGuestF32C944(kTwoPiAddrC944);
    const f32 stepF = readGuestF32C944(kStepFAddrC944);
    const f32 radToIdxScale = readGuestF32C944(kRadToIdxScaleAddrC944);
    const f32 piF = readGuestF32C944(kPiAddrC944);
    const f32 oneF = readGuestF32C944(kOneAddrC944);

    bool steppedOnce = false;
    f32 distToSeg = 0.0f;
    f32 dir2dX = 0.0f;
    f32 dir2dZ = 0.0f;

    while (true) {
        const u8* const pt0 = callPtrC944(0x033a6198u, self + 0x98u);
        const u8* const pt1 = callPtrC944(0x033a6198u, self + 0xb8u);
        const f32 segX0 = readF32C944(pt0 + 0x00u);
        const f32 segZ0 = readF32C944(pt0 + 0x08u);
        const f32 segX1 = readF32C944(pt1 + 0x00u);
        const f32 segZ1 = readF32C944(pt1 + 0x08u);

        botw::GuestLocal<std::array<u8, 0x0c>> tanA;
        botw::GuestLocal<std::array<u8, 0x0c>> tanB;
        callVoidC944(0x033a619cu, self + 0x98u, tanA.ptr()->data());
        callVoidC944(0x033a624cu, self + 0x98u, tanB.ptr()->data());

        botw::GuestLocal<std::array<u8, 0x10>> seg2d;
        writeF32C944(seg2d.ptr()->data() + 0x00u, segX0);
        writeF32C944(seg2d.ptr()->data() + 0x04u, segZ0);
        writeF32C944(seg2d.ptr()->data() + 0x08u, segX1);
        writeF32C944(seg2d.ptr()->data() + 0x0cu, segZ1);

        botw::GuestLocal<be<f32>> segT;
        *segT.ptr() = oneF;
        distToSeg = callF32C944(0x030c4a08u, pos2d.ptr()->data(), seg2d.ptr()->data(), segT.ptr());

        const f32 angA = callF32C944(
            0x0204ee68u, callF32C944(0x04210e90u, readF32C944(tanA.ptr()->data() + 0x00u),
                                     readF32C944(tanA.ptr()->data() + 0x08u)));
        const f32 angB = callF32C944(
            0x0204ee68u, callF32C944(0x04210e90u, readF32C944(tanB.ptr()->data() + 0x00u),
                                     readF32C944(tanB.ptr()->data() + 0x08u)));
        const f32 tVal = static_cast<f32>(*segT.ptr());
        const f32 interpAng = lerpAngleC944(angA, angB, tVal, zeroF, piF, twoPiF);
        evalSinCosIdxC944(interpAng, radToIdxScale, inv2Pow24, dir2dX, dir2dZ);

        if (distToSeg > maxDist || dot2dPsC944(dir2dX, dir2dZ, fwd2dX, fwd2dZ) < halfF) {
            callVoidC944(0x033a7118u, self + 0x98u);
            resetRailSteeringStateC944(self, zeroF);
            return 0u;
        }
        if (steppedOnce || tVal < oneF) {
            break;
        }
        if (callU32C944(0x0228c770u, self + 0x98u, fwdVec3, stepF) == 0u) {
            callVoidC944(0x033a7118u, self + 0x98u);
            resetRailSteeringStateC944(self, zeroF);
            return 0u;
        }
        callVoidC944(0x033a7118u, self + 0xe8u);
        steppedOnce = true;
    }

    if (callU32C944(0x033a5e98u, self + 0xe8u) == 0u) {
        callVoidC944(0x033a613cu, self + 0xe8u, readPtrC944(self + 0xd4u),
                     readF32C944(self + 0xd0u));
        const s32 dirInit = static_cast<s32>(static_cast<s8>(readU8C944(self + 0xd8u)));
        callVoidC944(0x033a6174u, self + 0xe8u, static_cast<u32>(dirInit));

        const s32 dirSign = static_cast<s32>(static_cast<s8>(readU8C944(self + 0xd8u)));
        const f32 curParam = readF32C944(self + 0xd0u);
        botw::GuestLocal<std::array<u8, 0x0c>> railPos;
        botw::GuestLocal<std::array<u8, 0x0c>> railTan;
        if (dirSign < 0) {
            s32 truncIdx = ppcFloatToS32C944(curParam);
            const f32 truncF = convertSignedU32ToF32C944(static_cast<u32>(truncIdx));
            if (truncF != curParam && curParam < zeroF) {
                truncIdx = static_cast<s32>(static_cast<u32>(truncIdx) - 1u);
            }
            const f32 evalParam = convertSignedU32ToF32C944(static_cast<u32>(truncIdx));
            callVoidC944(0x0314dd84u, readPtrC944(self + 0xd4u), railPos.ptr()->data(),
                         railTan.ptr()->data(), evalParam);
            writeF32C944(railTan.ptr()->data() + 0x08u,
                         negateF32C944(readF32C944(railTan.ptr()->data() + 0x08u)));
            writeF32C944(railTan.ptr()->data() + 0x00u,
                         negateF32C944(readF32C944(railTan.ptr()->data() + 0x00u)));
            writeF32C944(railTan.ptr()->data() + 0x04u,
                         negateF32C944(readF32C944(railTan.ptr()->data() + 0x04u)));
        } else {
            s32 truncIdx = ppcFloatToS32C944(curParam);
            const f32 truncF = convertSignedU32ToF32C944(static_cast<u32>(truncIdx));
            if (truncF != curParam && !(curParam < zeroF)) {
                truncIdx = static_cast<s32>(static_cast<u32>(truncIdx) + 1u);
            }
            const f32 evalParam = convertSignedU32ToF32C944(static_cast<u32>(truncIdx));
            callVoidC944(0x0314dd84u, readPtrC944(self + 0xd4u), railPos.ptr()->data(),
                         railTan.ptr()->data(), evalParam);
        }
        f32 lookaheadDist = speedParam + speedParam;
        const f32 maxLookahead = readGuestF32C944(kMaxLookaheadStepAddrC944);
        if (lookaheadDist > maxLookahead) {
            lookaheadDist = maxLookahead;
        }
        callU32C944(0x0228c770u, self + 0xe8u, railTan.ptr()->data(), lookaheadDist);
    }

    const u8* const aheadPt = callPtrC944(0x033a6198u, self + 0x108u);
    const f32 aheadX = readF32C944(aheadPt + 0x00u);
    const f32 aheadZ = readF32C944(aheadPt + 0x08u);
    botw::GuestLocal<std::array<u8, 0x0c>> aheadTan3;
    callVoidC944(0x033a624cu, self + 0xe8u, aheadTan3.ptr()->data());
    f32 aheadTanX = readF32C944(aheadTan3.ptr()->data() + 0x00u);
    f32 aheadTanZ = readF32C944(aheadTan3.ptr()->data() + 0x08u);
    const f32 aheadTanSq = std::fmaf(aheadTanX, aheadTanX, aheadTanZ * aheadTanZ);
    if (aheadTanSq > zeroF) {
        const f32 inv = invSqrtC944(aheadTanSq, halfF, threeF);
        aheadTanX *= inv;
        aheadTanZ *= inv;
    }

    if (readF32C944(self + 0x1e8u) < readGuestF32C944(kMaxDistAddrC944)) {
        const f32 baseSteer = callF32C944(0x032f5b9cu, self + 0x138u, zeroF);
        const f32 filtered = callF32C944(0x032f6114u, self + 0x15cu, baseSteer);
        writeF32C944(outSteering, clampSteeringC944(filtered));
        return 1u;
    }

    const f32 deltaX = posX - aheadX;
    const f32 deltaZ = posZ - aheadZ;
    const f32 deltaDot = dot2dPsC944(deltaX, deltaZ, aheadTanX, aheadTanZ);
    const f32 deltaSq = std::fmaf(deltaX, deltaX, deltaZ * deltaZ);
    const f32 arcScale = deltaSq / (deltaDot + deltaDot);
    f32 aimX = std::fmaf(aheadTanX, arcScale, aheadX) - posX;
    f32 aimZ = std::fmaf(aheadTanZ, arcScale, aheadZ) - posZ;
    const f32 aimSq = std::fmaf(aimX, aimX, aimZ * aimZ);
    if (aimSq > zeroF) {
        const f32 inv = invSqrtC944(aimSq, halfF, threeF);
        aimX *= inv;
        aimZ *= inv;
    }

    const f32 curAng = callF32C944(0x0204ee68u, callF32C944(0x04210e90u, dir2dZ, dir2dX));
    const f32 tgtAng = callF32C944(0x0204ee68u, callF32C944(0x04210e90u, aimZ, aimX));
    const f32 ratio = distToSeg / readGuestF32C944(kMaxDistAddrC944);
    f32 blendW = ratio > zeroF ? invSqrtC944(ratio, halfF, threeF) * ratio : zeroF * ratio;
    if (blendW > oneF) {
        blendW = oneF;
    }
    const f32 blendAng = lerpAngleC944(curAng, tgtAng, blendW, zeroF, piF, twoPiF);

    botw::GuestLocal<std::array<u8, 0x0c>> targetDir;
    writeU32C944(targetDir.ptr()->data() + 0x00u, readGuestU32C944(kDefaultTargetDirAddrC944));
    writeU32C944(targetDir.ptr()->data() + 0x04u,
                 readGuestU32C944(kDefaultTargetDirAddrC944 + 0x04u));
    writeU32C944(targetDir.ptr()->data() + 0x08u,
                 readGuestU32C944(kDefaultTargetDirAddrC944 + 0x08u));

    f32 outSin = 0.0f;
    f32 outCos = 0.0f;
    evalSinCosIdxC944(blendAng, readGuestF32C944(kRadToIdxScaleAddrC944),
                      readGuestF32C944(kInv2Pow24AddrC944), outSin, outCos);
    writeF32C944(targetDir.ptr()->data() + 0x08u, outSin);
    writeF32C944(targetDir.ptr()->data() + 0x00u, outCos);

    const s32 denSlotIdx = readS32C944(ctx + 0x2cu);
    const f32 denVal = lookupParamPairC944(readPtrC944(ctx + 0x00u), denSlotIdx, true);
    if (callU32C944(0x03309e20u, outSteering, self + 0x138u, targetDir.ptr()->data(),
                    readPtrC944(ctx + 0x04u), denVal) == 0u) {
        resetRailSteeringStateC944(self, zeroF);
        return 0u;
    }

    const f32 negOneF = readGuestF32C944(kNegOneAddrC944);
    callVoidC944(0x04211114u, clampAcosInputC944(readF32C944(fwdVec3 + 0x04u), negOneF, oneF));
    callVoidC944(0x04211114u,
                 clampAcosInputC944(readF32C944(targetDir.ptr()->data() + 0x08u), negOneF, oneF));

    const f32 rawSteer = readF32C944(outSteering);
    const f32 filtered = callF32C944(0x032f6114u, self + 0x15cu, rawSteer);
    writeF32C944(outSteering, clampSteeringC944(filtered));
    return 1u;
}

void updateRideSteeringAndSpeed0228f384(u8* self, u8* ctx) {
    const f32 zeroF = readGuestF32F384(kF384ZeroAddr);
    const f32 threshCf5c = readGuestF32F384(kF384ConstCf5cAddr);
    const f32 oneF = readGuestF32F384(kF384OneAddr);

    if (readF32F384(self + 0x1f4u) < zeroF) {
        callVoidF384(0x03713060u, readPtrF384(readPtrF384(self + 0x00u) + 0x394u), 0x0eu, 0u, oneF);
    } else if (readS32F384(ctx + 0x2cu) == 0) {
        u8* const paramObj = readPtrF384(ctx + 0x00u);
        const u32 fnAddr = readU32F384(readPtrF384(paramObj + 0xfcu) + 0xfcu);
        const f32 curVal = callF32F384(fnAddr, paramObj);
        if (curVal < readF32F384(readPtrF384(self + 0x64u))) {
            callVoidF384(0x03713060u, readPtrF384(readPtrF384(self + 0x00u) + 0x394u), 0x0eu, 0u,
                         oneF);
        }
    }

    if (readS32F384(ctx + 0x2cu) == 0) {
        callVoidF384(0x02289f94u, self, readPtrF384(ctx + 0x00u));
        u8* const animCtrl = readPtrF384(readPtrF384(self + 0x00u) + 0x394u);
        const f32 steerFiltered = callF32F384(0x032f62a8u, self + 0x190u, readF32F384(ctx + 0x0cu));
        callVoidF384(0x03713060u, animCtrl, 1u, 0u, steerFiltered);

        const u32 brakeFlag = readU32F384(ctx + 0x28u);
        u8* const paramObj = readPtrF384(ctx + 0x00u);
        if (brakeFlag != 0u) {
            f32 clamped = readF32F384(ctx + 0x10u) + oneF;
            if (clamped > oneF) {
                clamped = oneF;
            }
            writeF32F384(paramObj + 0xdcu, std::fmaf(readGuestF32F384(kF384ConstCf6cAddr), clamped,
                                                     readGuestF32F384(kF384ConstCf68Addr)));
            writeU32F384(self + 0x28cu, readU32F384(self + 0x28cu) & ~0x00100000u);
            callVoidF384(0x03713060u, readPtrF384(readPtrF384(self + 0x00u) + 0x394u), 2u, 0u,
                         zeroF);
            callVoidF384(0x0228a088u, self, ctx);
            writeF32F384(self + 0x218u, zeroF);
            return;
        }

        writeF32F384(paramObj + 0xdcu, oneF);
        if (readF32F384(ctx + 0x10u) < threshCf5c && readU32F384(ctx + 0x224u) == 2u &&
            readU8F384(ctx + 0x1ecu) != 0u) {
            writeU32F384(self + 0x28cu, readU32F384(self + 0x28cu) | 0x00100000u);
            callVoidF384(0x03713060u, readPtrF384(readPtrF384(self + 0x00u) + 0x394u), 2u, 0u,
                         readF32F384(ctx + 0x10u));
        } else {
            writeU32F384(self + 0x28cu, readU32F384(self + 0x28cu) & ~0x00100000u);
            callVoidF384(0x03713060u, readPtrF384(readPtrF384(self + 0x00u) + 0x394u), 2u, 0u,
                         zeroF);
        }
        callVoidF384(0x0228a088u, self, ctx);
        writeF32F384(self + 0x218u, zeroF);
        return;
    }

    writeU32F384(self + 0x28cu, readU32F384(self + 0x28cu) & 0xffe2ffffu);

    if (readS32F384(ctx + 0x2cu) == 4 && readF32F384(readPtrF384(self + 0x4cu)) > zeroF) {
        ensureModeTableF384();
        const s32 modeVal = readModeTableEntryF384(readU32F384(ctx + 0x20u));
        if (modeVal > 0) {
            writeF32F384(self + 0x218u, oneF);
            callVoidF384(0x03713060u, readPtrF384(readPtrF384(self + 0x00u) + 0x394u), 0x12u, 0u,
                         oneF);
        } else {
            const f32 totalLen = callF32F384(0x032fdeacu, readPtrF384(ctx + 0x00u) + 0x08u);
            u8* const paramObj = readPtrF384(ctx + 0x00u);
            const f32 curLen = callF32F384(0x032fdf34u, paramObj + 0x08u);
            const f32 step = ((readGuestF32F384(kF384NegOneAddr) / totalLen) *
                              (curLen * readF32F384(paramObj + 0xecu))) /
                             readF32F384(readPtrF384(self + 0x4cu));
            callVoidF384(0x0379241cu, self + 0x218u, step);
            const f32 timerVal = readF32F384(self + 0x218u);
            callVoidF384(0x03713060u, readPtrF384(readPtrF384(self + 0x00u) + 0x394u), 0x12u, 0u,
                         fselF384(timerVal, timerVal, zeroF));
        }
    } else {
        writeF32F384(self + 0x218u, zeroF);
        callVoidF384(0x03713060u, readPtrF384(readPtrF384(self + 0x00u) + 0x394u), 0x12u, 0u,
                     zeroF);
    }

    u8* const paramObjPost = readPtrF384(ctx + 0x00u);
    if (((readU32F384(paramObjPost + 0x00u) >> 2) & 1u) != 0u) {
        callVoidF384(0x02289f94u, self, paramObjPost);
        writeF32F384(self + 0x198u, zeroF);
        callVoidF384(0x03713060u, readPtrF384(readPtrF384(self + 0x00u) + 0x394u), 1u, 0u, zeroF);
        callVoidF384(0x03713060u, readPtrF384(readPtrF384(self + 0x00u) + 0x394u), 2u, 0u, oneF);
        writeF32F384(readPtrF384(ctx + 0x00u) + 0xdcu, oneF);
        return;
    }

    f32 obstacleScale = oneF;
    const u32 selfFlags = readU32F384(self + 0x28cu);
    if (((selfFlags >> 11) & 1u) == 0u || ((selfFlags >> 12) & 1u) != 0u) {
        botw::GuestLocal<u8> avoidFlag;
        *avoidFlag.ptr() = 1u;
        obstacleScale = callF32F384(0x0228ac4cu, self, ctx, avoidFlag.ptr());
        if ((readU32F384(readPtrF384(ctx + 0x04u) + 0xe8u) & 1u) != 0u) {
            callVoidF384(0x02289f94u, self, readPtrF384(ctx + 0x00u));
            writeF32F384(self + 0x198u, zeroF);
            callVoidF384(0x03713060u, readPtrF384(readPtrF384(self + 0x00u) + 0x394u), 1u, 0u,
                         zeroF);
            callVoidF384(0x03713060u, readPtrF384(readPtrF384(self + 0x00u) + 0x394u), 2u, 0u,
                         oneF);
            writeF32F384(readPtrF384(ctx + 0x00u) + 0xdcu, oneF);
            return;
        }
        u32 curFlags = readU32F384(self + 0x28cu);
        if (obstacleScale == oneF) {
            if (((curFlags >> 13) & 1u) != 0u) {
                obstacleScale = zeroF;
                curFlags |= 0x00400000u;
            }
            writeU32F384(self + 0x28cu, curFlags & 0xffffcfffu);
        } else {
            curFlags |= 0x1000u;
            writeU32F384(self + 0x28cu, curFlags);
            if (*avoidFlag.ptr() == 0u) {
                writeU32F384(self + 0x28cu, curFlags | 0x2000u);
            }
        }
    } else {
        writeU32F384(self + 0x22cu, 0u);
    }

    const s32 gearInit = readS32F384(ctx + 0x2cu);
    const f32 baseSpeed = lookupParamPairF384(readPtrF384(ctx + 0x00u), gearInit, false);

    const f32 leftA = readF32F384(ctx + 0x1f4u);
    const f32 leftB = readF32F384(ctx + 0x1fcu);
    const f32 rightA = readF32F384(ctx + 0x1f8u);
    const f32 rightB = readF32F384(ctx + 0x200u);
    const f32 leftMin = fselF384(leftB - leftA, leftA, leftB);
    const f32 rightMin = fselF384(rightB - rightA, rightA, rightB);
    const f32 centerClear = readF32F384(ctx + 0x1f0u);

    f32 leftLimit = zeroF;
    if (leftMin > readF32F384(ctx + 0x218u)) {
        const f32 lo = readF32F384(ctx + 0x218u);
        const f32 hi = readF32F384(ctx + 0x210u);
        leftLimit = negateF32F384((leftMin - lo) / (hi - lo));
    }

    const s32 gearForScale = readS32F384(ctx + 0x2cu);
    f32 rightLimit = zeroF;
    if (rightMin > readF32F384(ctx + 0x21cu)) {
        const f32 lo = readF32F384(ctx + 0x21cu);
        const f32 hi = readF32F384(ctx + 0x210u);
        rightLimit = (rightMin - lo) / (hi - lo);
    }

    const f32 leftLimit2 = leftLimit + leftLimit;
    const f32 rightLimit2 = rightLimit + rightLimit;

    botw::GuestLocal<be<f32>> localVert;
    botw::GuestLocal<be<f32>> localSteer;
    botw::GuestLocal<be<f32>> localAux;
    *localSteer.ptr() = zeroF;
    *localAux.ptr() = zeroF;
    *localVert.ptr() =
        readF32F384(ctx + 0x0cu) *
        readGuestF32F384(kF384SteerScaleTableAddr + static_cast<u32>(gearForScale) * 4u);

    callVoidF384(0x0228b89cu, self, localSteer.ptr(), localVert.ptr(), ctx);
    callVoidF384(0x0228c944u, self, localAux.ptr(), ctx);

    f32 steerCmd = static_cast<f32>(*localVert.ptr());
    f32 avoidSteer = static_cast<f32>(*localSteer.ptr());
    if (avoidSteer < leftLimit) {
        avoidSteer = leftLimit;
    } else if (avoidSteer > rightLimit) {
        avoidSteer = rightLimit;
    }
    if ((avoidSteer < steerCmd && steerCmd < readGuestF32F384(kF384ConstCe60Addr)) ||
        (threshCf5c < steerCmd && steerCmd < avoidSteer)) {
        steerCmd = avoidSteer;
    }

    f32 auxSteer = static_cast<f32>(*localAux.ptr());
    if (auxSteer < leftLimit2) {
        auxSteer = leftLimit2;
    } else if (auxSteer > rightLimit2) {
        auxSteer = rightLimit2;
    }
    if ((auxSteer < steerCmd && steerCmd < readGuestF32F384(kF384ConstCe60Addr)) ||
        (threshCf5c < steerCmd && steerCmd < auxSteer)) {
        steerCmd = auxSteer;
        writeU8F384(self + 0x28bu, readU8F384(self + 0x28bu) | 1u);
    } else {
        writeU8F384(self + 0x28bu, readU8F384(self + 0x28bu) & static_cast<u8>(~1u));
    }

    const f32 halfF = readGuestF32F384(kF384HalfAddr);
    f32 chosenAngle = zeroF;
    u32 steerOverridden = 0u;
    u32 centerBlocked = 0u;

    if (readS32F384(ctx + 0x2cu) == 4) {
        const f32 c210 = readF32F384(ctx + 0x210u);
        const f32 c214 = readF32F384(ctx + 0x214u);
        const f32 thresh = std::fmaf(c214 - c210, std::fabs(steerCmd), c210);
        centerBlocked = centerClear < thresh ? 1u : 0u;
    } else {
        botw::GuestLocal<RingBuf3F384> ringBuf;
        ringBuf->buf = ringBuf->storage.data();
        ringBuf->capacity = 3;
        ringBuf->head = 0;
        ringBuf->count = 0u;

        const u8* const ctx8 = readPtrF384(ctx + 0x08u);
        const f32 spanRadius = readF32F384(ctx8 + 0x25cu) * readF32F384(ctx8 + 0x260u);
        callVoidF384(0x0228e5ecu, self, ringBuf.ptr(), ctx, static_cast<s32>(-1), spanRadius);

        const u32 spanCount = static_cast<u32>(ringBuf->count);
        bool evaluatedThresh = false;

        if (spanCount != 0u) {
            const f32 spreadF = convertUnsignedU32ToF32F384(readGuestU32F384(kF384SpreadAngleAddr));
            const f32 angThresh =
                negateF32F384(std::fmaf(spreadF, readGuestF32F384(kF384ConstCf70Addr),
                                        negateF32F384(readGuestF32F384(kF384ConstCee4Addr))));
            f32 bestDepth = readGuestF32F384(kF384ConstCe7cAddr);

            if (static_cast<s32>(spanCount) >= 0) {
                const s32 rbHead = static_cast<s32>(ringBuf->head);
                const s32 rbCap = static_cast<s32>(ringBuf->capacity);
                const u8* const rbBase = ringBuf->buf;
                const f32 defaultDepth = readGuestF32F384(kF384ConstCe7cAddr);
                const f32 angScale = readGuestF32F384(kF384ConstCee0Addr);

                for (u32 idx = 0u; idx <= spanCount; ++idx) {
                    const u32 prevIdx = idx - 1u;
                    f32 candDepth = defaultDepth;
                    f32 candAng = zeroF;

                    if (idx == 0u) {
                        const f32 start0 = readRingSpanF32F384(rbBase, rbHead, rbCap, 0u, 0x00u);
                        if (start0 < zeroF) {
                            chosenAngle =
                                readRingSpanF32F384(rbBase, rbHead, rbCap, 0u, 0x00u) * angScale;
                            bestDepth = readRingSpanF32F384(rbBase, rbHead, rbCap, 0u, 0x08u);
                            continue;
                        }
                        bestDepth = candDepth;
                        chosenAngle = zeroF;
                        continue;
                    }

                    if (idx == spanCount) {
                        const f32 endPrev =
                            readRingSpanF32F384(rbBase, rbHead, rbCap, prevIdx, 0x04u);
                        if (endPrev > zeroF) {
                            candAng = readRingSpanF32F384(rbBase, rbHead, rbCap, prevIdx, 0x04u) *
                                      angScale;
                            candDepth = readRingSpanF32F384(rbBase, rbHead, rbCap, prevIdx, 0x0cu);
                        }
                    } else {
                        const f32 curStart = readRingSpanF32F384(rbBase, rbHead, rbCap, idx, 0x00u);
                        const f32 prevEnd =
                            readRingSpanF32F384(rbBase, rbHead, rbCap, prevIdx, 0x04u);
                        candAng = ((curStart + prevEnd) * halfF) * angScale;
                        if (candAng < zeroF) {
                            candDepth = readRingSpanF32F384(rbBase, rbHead, rbCap, idx, 0x08u);
                        } else if (candAng > zeroF) {
                            candDepth = readRingSpanF32F384(rbBase, rbHead, rbCap, prevIdx, 0x0cu);
                        }
                    }

                    const f32 absCand = std::fabs(candAng);
                    const f32 absBest = std::fabs(chosenAngle);
                    bool takeCand = false;
                    if (absCand < angThresh) {
                        if (!(absBest < angThresh)) {
                            takeCand = true;
                        } else {
                            const f32 prevAng = readF32F384(self + 0x220u);
                            if (std::fabs(candAng - prevAng) < std::fabs(chosenAngle - prevAng)) {
                                takeCand = true;
                            }
                        }
                    } else if (!(absBest < angThresh)) {
                        const f32 prevAng = readF32F384(self + 0x220u);
                        if (std::fabs(candAng - prevAng) < std::fabs(chosenAngle - prevAng)) {
                            takeCand = true;
                        }
                    }
                    if (takeCand) {
                        bestDepth = candDepth;
                        chosenAngle = candAng;
                    }
                }
            }

            const u32 dirFlags = readU32F384(self + 0x28cu);
            bool usedPrevAngle = false;
            if (((dirFlags >> 30) & 1u) != 0u) {
                const f32 prevAng = readF32F384(self + 0x220u);
                if (prevAng > zeroF && chosenAngle < zeroF) {
                    chosenAngle = prevAng;
                    usedPrevAngle = true;
                }
            }
            if (!usedPrevAngle && ((dirFlags >> 31) & 1u) != 0u) {
                const f32 prevAng = readF32F384(self + 0x220u);
                if (prevAng < zeroF && chosenAngle > zeroF) {
                    chosenAngle = prevAng;
                    usedPrevAngle = true;
                }
            }
            if (!usedPrevAngle) {
                const f32 loAng = readGuestF32F384(kF384ConstCf74Addr);
                if (chosenAngle < loAng) {
                    chosenAngle = loAng;
                } else {
                    const f32 hiAng = readGuestF32F384(kF384ConstCf78Addr);
                    if (chosenAngle > hiAng) {
                        chosenAngle = hiAng;
                    }
                }
            }

            if (chosenAngle != zeroF && obstacleScale == oneF) {
                const s32 gearCur = readS32F384(ctx + 0x2cu);
                const u8* const p0Cur = readPtrF384(ctx + 0x00u);
                const f32 numVal = lookupParamPairF384(p0Cur, gearCur, false);
                const f32 denVal = lookupParamPairF384(p0Cur, gearCur, true);
                const u8* const actor = readPtrF384(self + 0x00u);
                botw::GuestLocal<std::array<be<u32>, 3>> actorPos;
                (*actorPos.ptr())[0] = readU32F384(actor + 0x204u);
                (*actorPos.ptr())[1] = readU32F384(actor + 0x214u);
                (*actorPos.ptr())[2] = readU32F384(actor + 0x224u);

                const f32 turnRate = readGuestF32F384(
                    kF384TurnRateTableAddr + static_cast<u32>(readS32F384(ctx + 0x2cu)) * 4u);
                const f32 turnRadius = (numVal / denVal) / turnRate;
                const f32 distSq = callF32F384(0x03c6fcc8u, actorPos.ptr(), ctx + 0x16cu);

                f32 chordDist = zeroF;
                if (bestDepth > zeroF) {
                    const f32 threeF = readGuestF32F384(kF384ThreeAddr);
                    f32 distVal = zeroF * distSq;
                    if (distSq > zeroF) {
                        distVal = invSqrtF384(distSq, halfF, threeF) * distSq;
                    }
                    const f32 radSq =
                        std::fmaf(bestDepth, bestDepth, (distVal + distVal) * bestDepth);
                    if (radSq > zeroF) {
                        chordDist = invSqrtF384(radSq, halfF, threeF) * radSq;
                    } else {
                        chordDist = zeroF * radSq;
                    }
                }

                bool hasCandidate = false;
                f32 candidateSteer = 0.0f;
                f32 c210 = 0.0f;
                if (readGuestF32F384(kF384ConstCe74Addr) < std::fabs(bestDepth)) {
                    const f32 sinArg =
                        std::fabs(chosenAngle) * readGuestF32F384(kF384ConstCedcAddr);
                    const f64 sinVal = callF64F384(0x04210514u, sinArg);
                    c210 = readF32F384(ctx + 0x210u);
                    f32 ratio = turnRadius / (c210 / static_cast<f32>(sinVal + sinVal));
                    if (ratio > oneF) {
                        ratio = oneF;
                    }
                    const f32 rateNow = readGuestF32F384(
                        kF384TurnRateTableAddr + static_cast<u32>(readS32F384(ctx + 0x2cu)) * 4u);
                    const f32 blend = std::fmaf(ratio, readGuestF32F384(kF384ConstCf7cAddr),
                                                readGuestF32F384(kF384ConstCe68Addr));
                    const f32 sign = fselF384(chosenAngle, oneF, readGuestF32F384(kF384NegOneAddr));
                    candidateSteer = (rateNow * blend) * sign;
                    hasCandidate = true;
                } else if (!(chordDist < turnRadius)) {
                    const f32 ratio = turnRadius / chordDist;
                    const f32 rateNow = readGuestF32F384(
                        kF384TurnRateTableAddr + static_cast<u32>(readS32F384(ctx + 0x2cu)) * 4u);
                    const f32 blend = std::fmaf(ratio, readGuestF32F384(kF384ConstCf7cAddr),
                                                readGuestF32F384(kF384ConstCe68Addr));
                    const f32 sign = fselF384(chosenAngle, oneF, readGuestF32F384(kF384NegOneAddr));
                    candidateSteer = (rateNow * blend) * sign;
                    c210 = readF32F384(ctx + 0x210u);
                    hasCandidate = true;
                }

                if (hasCandidate) {
                    if ((candidateSteer < steerCmd &&
                         steerCmd < readGuestF32F384(kF384ConstCe60Addr)) ||
                        (threshCf5c < steerCmd && steerCmd < candidateSteer)) {
                        steerCmd = candidateSteer;
                        const f32 c214 = readF32F384(ctx + 0x214u);
                        const f32 thresh = std::fmaf(c214 - c210, std::fabs(steerCmd), c210);
                        centerBlocked = centerClear < thresh ? 1u : 0u;
                        steerOverridden = 1u;
                    } else {
                        const f32 c214 = readF32F384(ctx + 0x214u);
                        const f32 thresh = std::fmaf(c214 - c210, std::fabs(steerCmd), c210);
                        centerBlocked = centerClear < thresh ? 1u : 0u;
                        steerOverridden = 0u;
                    }
                    evaluatedThresh = true;
                }
            }
        }

        if (!evaluatedThresh) {
            const f32 c210 = readF32F384(ctx + 0x210u);
            const f32 c214 = readF32F384(ctx + 0x214u);
            const f32 thresh = std::fmaf(c214 - c210, std::fabs(steerCmd), c210);
            centerBlocked = centerClear < thresh ? 1u : 0u;
        }
    }

    if (centerBlocked != 0u) {
        writeU32F384(self + 0x28cu, readU32F384(self + 0x28cu) | 0x04000000u);
    } else {
        writeU32F384(self + 0x28cu, readU32F384(self + 0x28cu) & ~0x04000000u);
    }

    if (readU8F384(ctx + 0x221u) != 0u) {
        writeF32F384(self + 0x1ccu, zeroF);
    } else if (readU8F384(ctx + 0x220u) != 0u) {
        callVoidF384(0x032f6540u, self + 0x1c4u,
                     negateF32F384(centerClear / readF32F384(ctx + 0x214u)));
    } else {
        callVoidF384(0x032f6540u, self + 0x1c4u, readGuestF32F384(kF384NegOneAddr));
    }

    if (readU8F384(ctx + 0x222u) != 0u) {
        writeF32F384(self + 0x1c0u, zeroF);
    } else if (readU8F384(ctx + 0x220u) != 0u) {
        callVoidF384(0x032f6540u, self + 0x1b8u, centerClear / readF32F384(ctx + 0x214u));
    } else {
        callVoidF384(0x032f6540u, self + 0x1b8u, oneF);
    }

    if (steerOverridden == 0u) {
        const f32 loLimit = readF32F384(self + 0x1ccu);
        const f32 hiLimit = readF32F384(self + 0x1c0u);
        if (steerCmd < loLimit) {
            steerCmd = loLimit;
        } else if (steerCmd > hiLimit) {
            steerCmd = hiLimit;
        }
    }

    f32 applyAngle = zeroF;
    u32 applyFlag = 0u;
    if (obstacleScale == oneF &&
        (centerBlocked != 0u || readU8F384(ctx + 0x221u) != 0u || readU8F384(ctx + 0x222u) != 0u)) {
        applyAngle = chosenAngle;
        if (readU8F384(ctx + 0x220u) == 0u &&
            ((!(steerCmd > zeroF) && readU8F384(ctx + 0x221u) == 0u) ||
             (!(steerCmd < zeroF) && readU8F384(ctx + 0x222u) == 0u))) {
            const bool sameDir =
                (!(chosenAngle > zeroF) && !(steerCmd > zeroF) && readU8F384(ctx + 0x221u) == 0u) ||
                (!(chosenAngle < zeroF) && !(steerCmd < zeroF) && readU8F384(ctx + 0x222u) == 0u);
            if (sameDir) {
                if (steerOverridden != 0u) {
                    applyAngle = chosenAngle;
                    applyFlag = 1u;
                } else {
                    f32 denom = oneF - std::fabs(steerCmd);
                    if (denom < halfF) {
                        denom = halfF;
                    }
                    applyAngle = chosenAngle / denom;
                }
            } else {
                f32 boost = (std::fabs(steerCmd) / readGuestF32F384(kF384ConstCf80Addr)) + oneF;
                boost = fselF384(boost, boost, zeroF);
                applyAngle = chosenAngle * boost;
            }
        }
    }

    botw::GuestLocal<be<f32>> steerLocal;
    botw::GuestLocal<be<s32>> gearLocal;
    *steerLocal.ptr() = steerCmd;
    *gearLocal.ptr() = readS32F384(ctx + 0x2cu);
    const f32 speedOut =
        callF32F384(0x0228f060u, self, steerLocal.ptr(), gearLocal.ptr(), applyAngle, baseSpeed);
    const f32 scaledSteer = static_cast<f32>(*steerLocal.ptr()) * obstacleScale;
    *steerLocal.ptr() = scaledSteer;
    u8* const animCtrlFinal = readPtrF384(readPtrF384(self + 0x00u) + 0x394u);
    const f32 filteredFinal = callF32F384(0x032f62a8u, self + 0x190u, scaledSteer);
    callVoidF384(0x03713060u, animCtrlFinal, 1u, 0u, filteredFinal);
    callVoidF384(0x03713060u, readPtrF384(readPtrF384(self + 0x00u) + 0x394u), 2u, 0u, oneF);
    callVoidF384(0x0228f250u, self, readPtrF384(ctx + 0x00u), applyFlag, speedOut,
                 readF32F384(self + 0x198u));

    f32 finalArg = readF32F384(ctx + 0x10u) + oneF;
    u8* const finalParam = readPtrF384(ctx + 0x00u);
    if (finalArg > oneF) {
        finalArg = oneF;
    }
    writeF32F384(finalParam + 0xdcu, std::fmaf(readGuestF32F384(kF384ConstCf6cAddr), finalArg,
                                               readGuestF32F384(kF384ConstCf68Addr)));
}

void updateMotionAnimationState02290d68(u8* self, u8* ctx) {
    u8* const animCtrl = readPtrD68(readPtrD68(self + 0x00u) + 0x394u);
    u8* const str0 = callPtrD68(0x0370e458u, animCtrl, 0u, 0u);
    u8* const str1 = callPtrD68(0x0370e458u, animCtrl, 1u, 0u);

    if (((readU32D68(self + 0x28cu) >> 15) & 1u) != 0u) {
        callVoidD68(0x032fe034u, readPtrD68(ctx + 0x00u) + 0x08u, guestPtrD68(kStrD638AddrD68), 0u);
        return;
    }

    if (safeStringsEqualGuestD68(str0, kStrD638AddrD68)) {
        return;
    }

    if (readS32D68(ctx + 0x2cu) == 0 && readS32D68(ctx + 0x28u) >= 3 &&
        readU8D68(ctx + 0x25u) == 0u) {
        if (callU32D68(0x032fe034u, readPtrD68(ctx + 0x00u) + 0x08u, guestPtrD68(kStrD620AddrD68),
                       0u) != 0u) {
            return;
        }
    }

    if (safeStringsEqualGuestD68(str0, kStrD620AddrD68)) {
        return;
    }

    if (readS32D68(ctx + 0x2cu) == 0 && ((readU32D68(self + 0x28cu) >> 16) & 1u) == 0u &&
        readF32D68(self + 0x1fcu) < readGuestF32D68(kConstCf1cAddrD68)) {
        if (!safeStringsEqualGuestD68(str0, kStrD660AddrD68)) {
            callVoidD68(0x032fe034u, readPtrD68(ctx + 0x00u) + 0x08u, guestPtrD68(kStrD660AddrD68),
                        0u);
            return;
        }
    }

    if (safeStringsEqualGuestD68(str0, kStrD660AddrD68)) {
        return;
    }

    bool useAltHeight = true;
    if (readS32D68(ctx + 0x2cu) <= 0) {
        if (!safeStringsEqualGuestD68(str0, kStrD608AddrD68) &&
            !safeStringsEqualGuestD68(str0, kStrD610AddrD68)) {
            useAltHeight = false;
        }
    }

    const u8* const ctxObj = readPtrD68(ctx + 0x00u);
    const f32 negOneF = readGuestF32D68(kConstCe78AddrD68);

    bool runRaycast = false;
    bool checkGroundFlag = true;
    f32 zeroF = 0.0f;
    if (((readU32D68(ctxObj + 0x00u) >> 2) & 1u) == 0u) {
        zeroF = readGuestF32D68(kZeroAddrD68);
        const f32 heightThresh = readF32D68(readPtrD68(self + (useAltHeight ? 0x54u : 0x50u)));
        if (heightThresh > zeroF && readF32D68(readPtrD68(self + 0x00u) + 0x214u) <
                                        readF32D68(ctxObj + 0x1c0u) - heightThresh) {
            checkGroundFlag = false;
            if (((readU32D68(self + 0x28cu) >> 23) & 1u) != 0u) {
                runRaycast = true;
            }
        }
    }

    if (runRaycast) {
        botw::GuestLocal<std::array<u8, 0x98>> rayObj;
        botw::GuestLocal<std::array<be<u32>, 4>> masks;
        botw::GuestLocal<std::array<be<f32>, 3>> vecStart;
        botw::GuestLocal<std::array<be<f32>, 3>> vecDir;
        botw::GuestLocal<std::array<u8, 0x30>> mtx;

        (*masks.ptr())[0] = 0xfu;
        callVoidD68(0x034cc1f8u, rayObj.ptr()->data(), 0u, &(*masks.ptr())[0]);
        (*masks.ptr())[1] = 8u;
        callVoidD68(0x034c9b4cu, rayObj.ptr()->data(), &(*masks.ptr())[1]);
        (*masks.ptr())[2] = 9u;
        callVoidD68(0x034c9b4cu, rayObj.ptr()->data(), &(*masks.ptr())[2]);
        (*masks.ptr())[3] = 12u;
        callVoidD68(0x034c9b4cu, rayObj.ptr()->data(), &(*masks.ptr())[3]);

        if (callU32D68(0x0330cb1cu, readPtrD68(ctx + 0x04u), 0u, 0u, vecStart.ptr()) == 0u) {
            (*vecStart.ptr())[2] = zeroF;
            (*vecStart.ptr())[1] = zeroF;
            (*vecStart.ptr())[0] = zeroF;
        }
        callVoidD68(0x0344e6a0u, readPtrD68(ctx + 0x04u), mtx.ptr()->data());
        callVoidD68(0x03c6fdb4u, mtx.ptr()->data(), vecStart.ptr(), vecStart.ptr());
        (*vecStart.ptr())[1] =
            static_cast<f32>((*vecStart.ptr())[1]) + readGuestF32D68(kHalfAddrD68);
        (*vecDir.ptr())[0] = zeroF;
        (*vecDir.ptr())[1] = negOneF;
        (*vecDir.ptr())[2] = zeroF;

        const f32 rayLen = readF32D68(readPtrD68(self + 0x58u));
        callVoidD68(0x034c9e7cu, rayObj.ptr()->data(), vecStart.ptr(), vecDir.ptr(), rayLen);
        if (callU32D68(0x034cc2ccu, rayObj.ptr()->data(), 0u) == 0u) {
            callVoidD68(0x032fe034u, readPtrD68(ctx + 0x00u) + 0x08u, guestPtrD68(kStrD658AddrD68),
                        0u);
            callVoidD68(0x034cc278u, rayObj.ptr()->data(), 2u);
            return;
        }
        callVoidD68(0x034cc278u, rayObj.ptr()->data(), 2u);
    } else if (checkGroundFlag) {
        if (callU32D68(0x0344a538u, readPtrD68(ctx + 0x04u), 0u) != 0u) {
            writeU32D68(self + 0x28cu, readU32D68(self + 0x28cu) | 0x800000u);
        }
    }

    if (safeStringsEqualGuestD68(str0, kStrD658AddrD68)) {
        if (callU32D68(0x0344a538u, readPtrD68(ctx + 0x04u), 0u) == 0u) {
            return;
        }
    }

    u8* const actor0 = readPtrD68(self + 0x00u);
    u8* const subObj0 = callPtrD68(readU32D68(readPtrD68(actor0 + 0xe8u) + 0x3fcu), actor0);
    const u32 subState = callU32D68(readU32D68(readPtrD68(subObj0 + 0x1cu) + 0x24u), subObj0);
    const bool subStatePositive = static_cast<s32>(subState) > 0;

    if (subStatePositive) {
        bool triggerD670 = true;
        if (readS32D68(ctx + 0x2cu) != 0) {
            u8* const actor1 = readPtrD68(self + 0x00u);
            u8* const subObj1 = callPtrD68(readU32D68(readPtrD68(actor1 + 0xe8u) + 0x3fcu), actor1);
            if (callU32D68(readU32D68(readPtrD68(subObj1 + 0x1cu) + 0x44u), subObj1) != 0u) {
                triggerD670 = false;
            }
        }
        if (triggerD670) {
            callVoidD68(0x032fe034u, readPtrD68(ctx + 0x00u) + 0x08u, guestPtrD68(kStrD670AddrD68),
                        0u);
            return;
        }
    }

    if (safeStringsEqualGuestD68(str0, kStrD670AddrD68)) {
        return;
    }

    bool fallbackAnim = false;
    if (readS32D68(ctx + 0x28u) < readS32D68(ctx + 0x2cu)) {
        fallbackAnim = true;
    } else {
        ensureModeTableD68();
        if (lookupModeTableD68(readU32D68(ctx + 0x20u)) <= 0) {
            fallbackAnim = true;
        } else if (readS32D68(ctx + 0x2cu) != 4) {
            if (callU32D68(0x032e1328u, readPtrD68(ctx + 0x00u)) == 3u) {
                callVoidD68(0x032ffb5cu, readPtrD68(ctx + 0x00u) + 0x08u);
            }
            const f32 negThreshold = negateF32D68(readF32D68(readPtrD68(self + 0x44u)));
            if (readF32D68(self + 0x208u) > negThreshold) {
                if (!safeStringsEqualGuestD68(str1, kStrD660AddrD68) &&
                    !safeStringsEqualGuestD68(str1, kStrD668AddrD68)) {
                    callVoidD68(0x0370dcf8u, animCtrl, guestPtrD68(kStrD660AddrD68), 1u, 0u, 1u,
                                negOneF, negOneF);
                }
            } else {
                callVoidD68(0x0370dcf8u, animCtrl, guestPtrD68(kStrD668AddrD68), 1u, 0u, 1u,
                            negOneF, negOneF);
            }
        }
    }

    if (fallbackAnim) {
        if (subStatePositive) {
            callVoidD68(0x0370dcf8u, animCtrl, guestPtrD68(kStrD670AddrD68), 1u, 0u, 1u, negOneF,
                        negOneF);
        } else {
            botw::GuestLocal<std::array<be<u32>, 2>> pair;
            (*pair.ptr())[0] = readGuestU32D68(kEventPairCbecAddrD68);
            (*pair.ptr())[1] = readGuestU32D68(kEventPairCbf0AddrD68);
            if (callU32D68(0x03712d8cu, animCtrl, 1u, 0u, pair.ptr()) != 0u &&
                callU32D68(0x0370e3bcu, animCtrl, 1u, 0u) != 0u) {
                callVoidD68(0x0370d910u, animCtrl, 1u, 0u, 1u);
            }
        }
    }

    if (readS32D68(ctx + 0x2cu) != 0) {
        if (safeStringsEqualGuestD68(str0, kStrD610AddrD68) ||
            callU32D68(0x02294918u, str0, guestPtrD68(kStrD5f0AddrD68)) != 0u ||
            callU32D68(0x02294918u, str0, guestPtrD68(kStrD5f8AddrD68)) != 0u ||
            callU32D68(0x02294918u, str0, guestPtrD68(kStrD658AddrD68)) != 0u ||
            callU32D68(0x02294918u, str0, guestPtrD68(kStrD608AddrD68)) != 0u ||
            callU32D68(0x02294918u, str0, guestPtrD68(kStrD6f0AddrD68)) != 0u ||
            callU32D68(0x02294918u, str0, guestPtrD68(kStrD6d0AddrD68)) != 0u) {
            callVoidD68(0x032fdfbcu, readPtrD68(ctx + 0x00u) + 0x08u, 0u);
        }
        return;
    }

    if (safeStringsEqualGuestD68(str0, kStrD698AddrD68)) {
        return;
    }
    if (safeStringsEqualGuestD68(str0, kStrD6a0AddrD68)) {
        return;
    }

    const u32 flags = readU32D68(self + 0x28cu);
    if (((flags >> 17) & 1u) != 0u) {
        if (safeStringsEqualGuestD68(str0, kStrD618AddrD68) &&
            callU32D68(0x0370e3bcu, animCtrl, 0u, 0u) == 0u) {
            return;
        }
        callVoidD68(0x032fe034u, readPtrD68(ctx + 0x00u) + 0x08u, guestPtrD68(kStrD618AddrD68), 0u);
        return;
    }

    if (((flags >> 16) & 1u) != 0u) {
        if ((safeStringsEqualGuestD68(str0, kStrD610AddrD68) ||
             safeStringsEqualGuestD68(str0, kStrD618AddrD68)) &&
            callU32D68(0x0370e3bcu, animCtrl, 0u, 0u) == 0u) {
            return;
        }
        callVoidD68(0x032fe034u, readPtrD68(ctx + 0x00u) + 0x08u, guestPtrD68(kStrD610AddrD68), 0u);
        return;
    }

    const f32 turnVal = readF32D68(ctx + 0x14u);
    if (turnVal < readGuestF32D68(kConstCf84AddrD68)) {
        if (safeStringsEqualGuestD68(str0, kStrD5f0AddrD68) &&
            callU32D68(0x0370e3bcu, animCtrl, 0u, 0u) == 0u) {
            return;
        }
        if (safeStringsEqualGuestD68(str0, kStrD5f8AddrD68) && checkEventPairD68(animCtrl)) {
            return;
        }
        callVoidD68(0x032fe034u, readPtrD68(ctx + 0x00u) + 0x08u, guestPtrD68(kStrD5f0AddrD68), 0u);
        return;
    }

    if (turnVal > readGuestF32D68(kConstCe54AddrD68)) {
        if (safeStringsEqualGuestD68(str0, kStrD5f8AddrD68) &&
            callU32D68(0x0370e3bcu, animCtrl, 0u, 0u) == 0u) {
            return;
        }
        if (safeStringsEqualGuestD68(str0, kStrD5f0AddrD68) && checkEventPairD68(animCtrl)) {
            return;
        }
        callVoidD68(0x032fe034u, readPtrD68(ctx + 0x00u) + 0x08u, guestPtrD68(kStrD5f8AddrD68), 0u);
        return;
    }

    if (((flags >> 20) & 1u) != 0u) {
        if (safeStringsEqualGuestD68(str0, kStrD608AddrD68) &&
            callU32D68(0x0370e3bcu, animCtrl, 0u, 0u) == 0u) {
            return;
        }
        if (safeStringsEqualGuestD68(str0, kStrD5f8AddrD68) && checkEventPairD68(animCtrl)) {
            return;
        }
        if (safeStringsEqualGuestD68(str0, kStrD5f0AddrD68) && checkEventPairD68(animCtrl)) {
            return;
        }
        callVoidD68(0x032fe034u, readPtrD68(ctx + 0x00u) + 0x08u, guestPtrD68(kStrD608AddrD68), 0u);
        return;
    }

    if (safeStringsEqualGuestD68(str0, kStrD610AddrD68) ||
        safeStringsEqualGuestD68(str0, kStrD5f0AddrD68) ||
        safeStringsEqualGuestD68(str0, kStrD5f8AddrD68) ||
        safeStringsEqualGuestD68(str0, kStrD658AddrD68) ||
        safeStringsEqualGuestD68(str0, kStrD608AddrD68)) {
        if (!checkEventPairD68(animCtrl)) {
            callVoidD68(0x032fdfbcu, readPtrD68(ctx + 0x00u) + 0x08u, 0u);
        }
    }
}

BOTW_EXPORT(0x0228c944, &uking::updateRailFollowSteering0228c944);
BOTW_EXPORT(0x0228f384, &uking::updateRideSteeringAndSpeed0228f384);
BOTW_EXPORT(0x02290d68, &uking::updateMotionAnimationState02290d68);

} // namespace uking
