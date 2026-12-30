// Dual-mode Wii U / native layout. Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_0365b5a8 {

constexpr u32 kRandomMgrAddr = 0x1046c948u;
constexpr u32 kCameraMgrAddr = 0x1046d3acu;
constexpr u32 kEventFlagMgrAddr = 0x1046f428u;
constexpr u32 kWorldMgrAddr = 0x1047be88u;
constexpr u32 kTimeMgrAddr = 0x1047c258u;
constexpr u32 kCoreSlotTableAddr = 0x1054aba0u;

constexpr u32 kConstHalfAddr = 0x10300db0u;
constexpr u32 kConstOneAddr = 0x10300db8u;
constexpr u32 kConstZeroAddr = 0x10300dbcu;
constexpr u32 kConst45Addr = 0x10300dc8u;
constexpr u32 kConst330Addr = 0x10300dccu;
constexpr u32 kConstNegOneAddr = 0x10300dd0u;
constexpr u32 kConstDefaultDirXAddr = 0x10300dd4u;
constexpr u32 kConstDefaultDirYAddr = 0x10300dd8u;
constexpr u32 kConstDefaultDirZAddr = 0x10300ddcu;
constexpr u32 kConst045Addr = 0x10300e28u;
constexpr u32 kConst005Addr = 0x10300e44u;
constexpr u32 kConst001Addr = 0x10300e48u;
constexpr u32 kConstTwoPiAddr = 0x10300e78u;
constexpr u32 kConst090Addr = 0x10300e8cu;

constexpr u32 kConstNegZeroAddr = 0x103013b8u;
constexpr u32 kConst60Addr = 0x103013bcu;
constexpr u32 kConst360Addr = 0x103013c0u;
constexpr u32 kConst75Addr = 0x103013c4u;
constexpr u32 kConstPiAddr = 0x103013c8u;
constexpr u32 kConstSkyDistAddr = 0x103013d0u;
constexpr u32 kConst315Addr = 0x103013d4u;
constexpr u32 kConst255Addr = 0x103013d8u;
constexpr u32 kConst180Addr = 0x103013dcu;
constexpr u32 kConst90Addr = 0x103013e0u;
constexpr u32 kConstNeg180Addr = 0x103013e4u;
constexpr u32 kConstRadToDegAddr = 0x103013e8u;
constexpr u32 kConstNegHalfPiAddr = 0x103013ecu;
constexpr u32 kConstDegToRadAddr = 0x103013f0u;
constexpr u32 kConstThreeAddr = 0x103013f4u;
constexpr u32 kConstIndoorPitchAddr = 0x103013f8u;

constexpr u32 kConstCloudTargetE4Addr = 0x10301404u;
constexpr u32 kConstCloudBaseE4Addr = 0x10301408u;
constexpr u32 kConstCloudTarget14Addr = 0x1030140cu;
constexpr u32 kConstCloudTarget04Addr = 0x10301410u;
constexpr u32 kConstCloudTargetF4Addr = 0x10301414u;
constexpr u32 kConstCloudBaseF4Addr = 0x10301418u;

constexpr u32 kFnOSGetCoreId = 0x04005070u;
constexpr u32 kFnApproxSin = 0x04210514u;
constexpr u32 kFnPowScalar = 0x0421067cu;
constexpr u32 kFnApproxCos = 0x04210d48u;
constexpr u32 kFnAtan2Scalar = 0x04210e90u;
constexpr u32 kFnRandomGetU32 = 0x030c499cu;

constexpr u32 kFnMakeAxisAngleMat = 0x0203d528u;
constexpr u32 kFnIsCameraOverrideActive = 0x031ca674u;
constexpr u32 kFnSetEnvLightFactor = 0x03408770u;
constexpr u32 kFnNotifySunMode = 0x0340a000u;
constexpr u32 kFnGetWeatherBlendFactor = 0x0364bdacu;
constexpr u32 kFnGetWeatherType = 0x0364be24u;
constexpr u32 kFnSetFixedSunDir = 0x03656b50u;
constexpr u32 kFnGetTimePhase = 0x0365e34cu;
constexpr u32 kFnGetTimeOfDayDeg = 0x03661b00u;
constexpr u32 kFnGetWorldYawDeg = 0x03679d80u;

struct Vec3Bits {
    u32 x;
    u32 y;
    u32 z;
};

inline u8* guestPtr(u32 addr) { return botw::guest_to_host<u8>(addr); }

inline u8* guestAdd(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) { return std::bit_cast<f32>(readGuestU32(addr)); }

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    botw::be<u32> val{};
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline void writeU32(u8* ptr, u32 value) {
    const botw::be<u32> encoded(value);
    std::memcpy(ptr, &encoded, sizeof(encoded));
}

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline f32 ppcAddF32(f64 a, f64 b) {
    volatile f32 res = static_cast<f32>(a + b);
    return res;
}

inline f32 ppcSubF32(f64 a, f64 b) {
    volatile f32 res = static_cast<f32>(a - b);
    return res;
}

inline f32 ppcMulF32(f64 a, f64 b) {
    volatile f32 res = static_cast<f32>(a * b);
    return res;
}

inline f32 ppcDivF32(f64 a, f64 b) {
    volatile f32 res = static_cast<f32>(a / b);
    return res;
}

inline f32 ppcFmadds(f64 a, f64 c, f64 b) {
    volatile f32 res = static_cast<f32>(std::fma(a, c, b));
    return res;
}

inline f32 ppcFnmsubs(f64 a, f64 c, f64 b) {
    volatile f32 res = static_cast<f32>(-std::fma(a, c, -b));
    return res;
}

inline f32 invSqrtSingle(f32 lenSq, f32 halfVal, f32 threeVal) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(lenSq));
    if (std::isinf(est)) {
        return static_cast<f32>(est);
    }
    const f32 estSq = ppcMulF32(est, est);
    const f32 halfEst = ppcMulF32(est, static_cast<f64>(halfVal));
    const f32 corr =
        ppcFnmsubs(static_cast<f64>(estSq), static_cast<f64>(lenSq), static_cast<f64>(threeVal));
    return ppcMulF32(static_cast<f64>(corr), static_cast<f64>(halfEst));
}

inline f32 readCoreDeltaTime(u8* timeMgr) {
    const u32 coreId = botw::abi::call<u32>(kFnOSGetCoreId);
    const u32 slot = readGuestU32(kCoreSlotTableAddr + coreId * 4u);
    u8* dtPtrSlot = guestAdd(timeMgr, 0xc0u);
    if (slot < 3u) {
        dtPtrSlot = guestAdd(dtPtrSlot, slot * 4u);
    }
    return readF32(readPtr(dtPtrSlot));
}

inline f32 smoothApproachScalar(f32 curVal, f32 goalVal, f32 decayBase, f32 maxRate, f32 minRate,
                                f32 one, f32 zero, bool negCurDiff) {
    const f32 dt1 = readCoreDeltaTime(readGuestPtr(kTimeMgrAddr));
    const f64 powRes =
        botw::abi::call<f64>(kFnPowScalar, static_cast<f64>(decayBase), static_cast<f64>(dt1));
    const f32 alpha = ppcSubF32(static_cast<f64>(one), powRes);

    const f32 dt2 = readCoreDeltaTime(readGuestPtr(kTimeMgrAddr));
    const f32 maxStep = ppcMulF32(static_cast<f64>(maxRate), static_cast<f64>(dt2));

    const f32 dt3 = readCoreDeltaTime(readGuestPtr(kTimeMgrAddr));
    const f32 minStep = ppcMulF32(static_cast<f64>(minRate), static_cast<f64>(dt3));

    const f64 diff =
        negCurDiff
            ? -static_cast<f64>(curVal)
            : static_cast<f64>(ppcSubF32(static_cast<f64>(goalVal), static_cast<f64>(curVal)));
    const f64 absDiff = std::fabs(diff);

    if (!(absDiff > static_cast<f64>(minStep))) {
        return goalVal;
    }

    const f32 step = ppcMulF32(absDiff, static_cast<f64>(alpha));
    if (step > maxStep) {
        if (diff < static_cast<f64>(zero)) {
            return ppcSubF32(static_cast<f64>(curVal), static_cast<f64>(maxStep));
        }
        return ppcAddF32(static_cast<f64>(curVal), static_cast<f64>(maxStep));
    }
    if (step < minStep) {
        if (diff < static_cast<f64>(zero)) {
            return ppcSubF32(static_cast<f64>(curVal), static_cast<f64>(minStep));
        }
        return ppcAddF32(static_cast<f64>(curVal), static_cast<f64>(minStep));
    }
    return ppcFmadds(diff, static_cast<f64>(alpha), static_cast<f64>(curVal));
}

inline u8* getWorldSubEntry(u8* worldMgr, u32 index) {
    if (readU32(worldMgr + 0x45cu) > index) {
        return readPtr(guestAdd(readPtr(worldMgr + 0x464u), index * 4u));
    }
    return nullptr;
}

inline u8* getEnvTableEntry(u8* worldMgr, u32 envIdx) {
    u8* sub6 = getWorldSubEntry(worldMgr, 6u);
    const u32 entryOff = 0x3940cu + (envIdx < 59u ? envIdx * 0xccu : 0u);
    return guestAdd(sub6, entryOff);
}

inline void normalizeVec3Mem(u8* vecPtr, f32 zero, f32 half) {
    const f32 y = readF32(vecPtr + 0x04u);
    const f32 yy = ppcMulF32(static_cast<f64>(y), static_cast<f64>(y));
    const f32 x = readF32(vecPtr + 0x00u);
    const f32 xxyy = ppcFmadds(static_cast<f64>(x), static_cast<f64>(x), static_cast<f64>(yy));
    const f32 z = readF32(vecPtr + 0x08u);
    const f32 lenSq = ppcFmadds(static_cast<f64>(z), static_cast<f64>(z), static_cast<f64>(xxyy));
    if (lenSq > zero) {
        const f32 invLen = invSqrtSingle(lenSq, half, readGuestF32(kConstThreeAddr));
        const f32 curZ = readF32(vecPtr + 0x08u);
        const f32 curX = readF32(vecPtr + 0x00u);
        const f32 curY = readF32(vecPtr + 0x04u);
        writeF32(vecPtr + 0x08u, ppcMulF32(static_cast<f64>(curZ), static_cast<f64>(invLen)));
        writeF32(vecPtr + 0x00u, ppcMulF32(static_cast<f64>(curX), static_cast<f64>(invLen)));
        writeF32(vecPtr + 0x04u, ppcMulF32(static_cast<f64>(curY), static_cast<f64>(invLen)));
    }
}

inline void normalizeVec3Bits(Vec3Bits& v, f32 zero, f32 half) {
    const f32 y = std::bit_cast<f32>(v.y);
    const f32 yy = ppcMulF32(static_cast<f64>(y), static_cast<f64>(y));
    const f32 x = std::bit_cast<f32>(v.x);
    const f32 xxyy = ppcFmadds(static_cast<f64>(x), static_cast<f64>(x), static_cast<f64>(yy));
    const f32 z = std::bit_cast<f32>(v.z);
    const f32 lenSq = ppcFmadds(static_cast<f64>(z), static_cast<f64>(z), static_cast<f64>(xxyy));
    if (lenSq > zero) {
        const f32 invLen = invSqrtSingle(lenSq, half, readGuestF32(kConstThreeAddr));
        v.x = std::bit_cast<u32>(ppcMulF32(static_cast<f64>(x), static_cast<f64>(invLen)));
        v.y = std::bit_cast<u32>(ppcMulF32(static_cast<f64>(y), static_cast<f64>(invLen)));
        v.z = std::bit_cast<u32>(ppcMulF32(static_cast<f64>(z), static_cast<f64>(invLen)));
    }
}

inline f32 evalOscPair(u8* oscA, u8* oscB, u32 phaseOff, u32 rateOff, u32 hiOff, u32 loOff,
                       u32 flagOff, u32 fixedOff, u8* self, f32 dt, f32 one, f32 half, f32 twoPi) {
    const f64 sinA = botw::abi::call<f64>(kFnApproxSin, static_cast<f64>(readF32(oscA + phaseOff)));
    const f32 rateA = readF32(oscA + rateOff);
    const f32 speedA = readF32(self + 0x2148u);
    const f32 prevPhaseA = readF32(oscA + phaseOff);
    const f32 nextPhaseA =
        ppcFmadds(static_cast<f64>(ppcMulF32(static_cast<f64>(rateA), static_cast<f64>(speedA))),
                  static_cast<f64>(dt), static_cast<f64>(prevPhaseA));
    const f32 weightA =
        ppcMulF32(static_cast<f64>(ppcAddF32(sinA, static_cast<f64>(one))), static_cast<f64>(half));
    writeF32(oscA + phaseOff, (nextPhaseA > twoPi)
                                  ? ppcSubF32(static_cast<f64>(nextPhaseA), static_cast<f64>(twoPi))
                                  : nextPhaseA);

    const f64 sinB = botw::abi::call<f64>(kFnApproxSin, static_cast<f64>(readF32(oscB + phaseOff)));
    const f32 rateB = readF32(oscB + rateOff);
    const f32 speedB = readF32(self + 0x2148u);
    const f32 prevPhaseB = readF32(oscB + phaseOff);
    const f32 nextPhaseB =
        ppcFmadds(static_cast<f64>(ppcMulF32(static_cast<f64>(rateB), static_cast<f64>(speedB))),
                  static_cast<f64>(dt), static_cast<f64>(prevPhaseB));
    const f32 weightB =
        ppcMulF32(static_cast<f64>(ppcAddF32(sinB, static_cast<f64>(one))), static_cast<f64>(half));
    writeF32(oscB + phaseOff, (nextPhaseB > twoPi)
                                  ? ppcSubF32(static_cast<f64>(nextPhaseB), static_cast<f64>(twoPi))
                                  : nextPhaseB);

    const f32 loA = readF32(oscA + loOff);
    const f32 loB = readF32(oscB + loOff);
    const f32 hiA = readF32(oscA + hiOff);
    const f32 hiB = readF32(oscB + hiOff);
    f32 valA = ppcFmadds(static_cast<f64>(ppcSubF32(static_cast<f64>(hiA), static_cast<f64>(loA))),
                         static_cast<f64>(weightA), static_cast<f64>(loA));
    f32 valB = ppcFmadds(static_cast<f64>(ppcSubF32(static_cast<f64>(hiB), static_cast<f64>(loB))),
                         static_cast<f64>(weightB), static_cast<f64>(loB));
    if (readU8(oscA + flagOff) != 0u) {
        valA = readF32(oscA + fixedOff);
    }
    if (readU8(oscB + flagOff) != 0u) {
        valB = readF32(oscB + fixedOff);
    }
    const f32 blendT = readF32(self + 0x2120u);
    return ppcFmadds(static_cast<f64>(ppcSubF32(static_cast<f64>(valB), static_cast<f64>(valA))),
                     static_cast<f64>(blendT), static_cast<f64>(valA));
}

inline void applyOverrideAndBlend(u8* dstPtr, u8* self, u32 layer, u32 ovFieldOff,
                                  u32 blendFieldOff, bool doBlend, f32 zero) {
    const u32 ovIdx = readU32(self + 0x2188u);
    if (ovIdx != 0u) {
        const u32 idx = ovIdx - 1u;
        const u32 baseOff = (layer == 0u) ? 0x12ecu : 0x17ccu;
        u8* ovEntry = guestAdd(self, baseOff + (idx < 8u ? idx * 0x9cu : 0u));
        writeU32(dstPtr, readU32(ovEntry + ovFieldOff));
    }
    if (doBlend) {
        const f32 blendWeight = readF32(self + 0x204cu);
        if (blendWeight > zero) {
            const u32 blendIdx = readU32(self + 0x2048u);
            const u32 baseOff = (layer == 0u) ? 0x1cacu : 0x1e20u;
            u8* blendEntry = guestAdd(self, baseOff + (blendIdx < 3u ? blendIdx * 0x7cu : 0u));
            const f32 cur = readF32(dstPtr);
            const f32 target = readF32(blendEntry + blendFieldOff);
            writeF32(dstPtr, ppcFmadds(static_cast<f64>(ppcSubF32(static_cast<f64>(target),
                                                                  static_cast<f64>(cur))),
                                       static_cast<f64>(blendWeight), static_cast<f64>(cur)));
        }
    }
}

} // namespace detail_0365b5a8
#endif

void updateCloudLayers_0365867c(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0365b5a8;

    u8* worldMgr = readGuestPtr(kWorldMgrAddr);
    u8* initialTimeMgr = readGuestPtr(kTimeMgrAddr);
    const f32 frameDt = readCoreDeltaTime(initialTimeMgr);

    u8* eventMgr = readGuestPtr(kEventFlagMgrAddr);
    if (eventMgr == nullptr) {
        return;
    }
    if (readU32(eventMgr + 0xbcu) == 0u) {
        return;
    }
    if (readU32(readPtr(eventMgr + 0xc4u)) == 0u) {
        return;
    }
    const u32 holderAddr =
        (readU32(eventMgr + 0xbcu) != 0u) ? readU32(readPtr(eventMgr + 0xc4u)) : 0u;
    const u32 cloudParentAddr = holderAddr + 0x28d8u;
    if (cloudParentAddr == 0u) {
        return;
    }
    u8* cloudRenderObj = readPtr(guestPtr(cloudParentAddr) + 0x230u);
    if (cloudRenderObj == nullptr) {
        return;
    }

    u8* curWorldMgr = readGuestPtr(kWorldMgrAddr);
    const f32 one = readGuestF32(kConstOneAddr);
    f32 goalScale = one;
    f64 dirCos = static_cast<f64>(readF32(self + 0x20d0u));
    f64 dirSin = static_cast<f64>(readF32(self + 0x20c8u));

    u8* phaseArg =
        (readU32(curWorldMgr + 0x45cu) != 0u) ? readPtr(readPtr(curWorldMgr + 0x464u)) : nullptr;
    if (botw::abi::call<s32>(kFnGetTimePhase, phaseArg) == 4) {
        goalScale = readF32(self + 0x2158u);
    }

    const f32 zero = readGuestF32(kConstZeroAddr);
    const f32 rate001 = readGuestF32(kConst001Addr);
    const f32 decay090 = readGuestF32(kConst090Addr);
    const f32 curScale = readF32(self + 0x2154u);
    writeF32(self + 0x2154u, smoothApproachScalar(curScale, goalScale, decay090, rate001, rate001,
                                                  one, zero, false));
    if (readU32(worldMgr + 0x53cu) != 0u) {
        writeF32(self + 0x2154u, goalScale);
    }

    const f32 c045 = readGuestF32(kConst045Addr);
    const f32 cTargetF4 = readGuestF32(kConstCloudTargetF4Addr);
    const f32 cTwoPi = readGuestF32(kConstTwoPiAddr);
    const f32 cBaseF4 = readGuestF32(kConstCloudBaseF4Addr);
    const f32 cBaseE4 = readGuestF32(kConstCloudBaseE4Addr);
    const f32 cNegOne = readGuestF32(kConstNegOneAddr);
    const f32 cTarget14 = readGuestF32(kConstCloudTarget14Addr);
    const f32 cTargetE4 = readGuestF32(kConstCloudTargetE4Addr);
    const f32 cTarget04 = readGuestF32(kConstCloudTarget04Addr);
    const f32 cHalf = readGuestF32(kConstHalfAddr);

    for (u32 layer = 0u; layer < 3u; ++layer) {
        if (layer == 1u) {
            continue;
        }

        u8* layerTarget = guestAdd(cloudRenderObj, 0x15b0u + layer * 0x1070u);
        u8* layerCfg = guestAdd(self, 0x5cu + layer * 0x118u);

        const f64 baseAngle = botw::abi::call<f64>(kFnAtan2Scalar, dirSin, dirCos);
        const f32 rotatedAngle = ppcFmadds(static_cast<f64>(readF32(layerCfg + 0x94u)),
                                           static_cast<f64>(readF32(layerCfg + 0x98u)), baseAngle);
        dirSin = botw::abi::call<f64>(kFnApproxSin, static_cast<f64>(rotatedAngle));
        dirCos = botw::abi::call<f64>(kFnApproxCos, static_cast<f64>(rotatedAngle));

        if (layerTarget == nullptr) {
            continue;
        }

        const f32 speed44A = readF32(self + 0x2144u);
        writeF32(layerTarget + 0x4d4u,
                 ppcMulF32(static_cast<f64>(ppcMulF32(dirSin, static_cast<f64>(speed44A))),
                           static_cast<f64>(readF32(layerCfg + 0x0cu))));
        const f32 speed44B = readF32(self + 0x2144u);
        writeF32(layerTarget + 0x4e4u,
                 ppcMulF32(static_cast<f64>(ppcMulF32(dirCos, static_cast<f64>(speed44B))),
                           static_cast<f64>(readF32(layerCfg + 0x0cu))));

        writeF32(layerTarget + 0x2e4u,
                 ppcMulF32(
                     static_cast<f64>(ppcMulF32(dirSin, static_cast<f64>(readF32(self + 0x2148u)))),
                     static_cast<f64>(readF32(layerCfg + 0x1cu))));
        writeF32(layerTarget + 0x2e4u,
                 ppcFmadds(
                     static_cast<f64>(ppcMulF32(dirCos, static_cast<f64>(readF32(self + 0x2148u)))),
                     static_cast<f64>(readF32(layerCfg + 0x3cu)),
                     static_cast<f64>(readF32(layerTarget + 0x2e4u))));

        writeF32(layerTarget + 0x304u,
                 ppcMulF32(
                     static_cast<f64>(ppcMulF32(dirSin, static_cast<f64>(readF32(self + 0x2148u)))),
                     static_cast<f64>(readF32(layerCfg + 0x2cu))));
        writeF32(layerTarget + 0x304u,
                 ppcFmadds(
                     static_cast<f64>(ppcMulF32(dirCos, static_cast<f64>(readF32(self + 0x2148u)))),
                     static_cast<f64>(readF32(layerCfg + 0x4cu)),
                     static_cast<f64>(readF32(layerTarget + 0x304u))));

        writeF32(layerTarget + 0x2f4u,
                 ppcMulF32(
                     static_cast<f64>(ppcMulF32(dirCos, static_cast<f64>(readF32(self + 0x2148u)))),
                     static_cast<f64>(readF32(layerCfg + 0x1cu))));
        writeF32(layerTarget + 0x2f4u,
                 ppcFmadds(
                     static_cast<f64>(ppcMulF32(dirSin, static_cast<f64>(readF32(self + 0x2148u)))),
                     static_cast<f64>(readF32(layerCfg + 0x3cu)),
                     static_cast<f64>(readF32(layerTarget + 0x2f4u))));

        writeF32(layerTarget + 0x314u,
                 ppcMulF32(
                     static_cast<f64>(ppcMulF32(dirCos, static_cast<f64>(readF32(self + 0x2148u)))),
                     static_cast<f64>(readF32(layerCfg + 0x2cu))));
        writeF32(layerTarget + 0x314u,
                 ppcFmadds(
                     static_cast<f64>(ppcMulF32(dirCos, static_cast<f64>(readF32(self + 0x2148u)))),
                     static_cast<f64>(readF32(layerCfg + 0x4cu)),
                     static_cast<f64>(readF32(layerTarget + 0x314u))));

        writeU32(layerTarget + 0x604u, readU32(layerCfg + 0x5cu));

        const u8 fadeState = readU8(layerCfg + 0x84u);
        if (fadeState == 0u) {
            const u32 rA = botw::abi::call<u32>(kFnRandomGetU32, readGuestPtr(kRandomMgrAddr));
            const f32 unitA =
                ppcSubF32(static_cast<f64>(std::bit_cast<f32>((rA >> 9) | 0x3f800000u)),
                          static_cast<f64>(one));
            writeF32(layerTarget + 0x5e4u,
                     ppcAddF32(static_cast<f64>(
                                   ppcAddF32(static_cast<f64>(unitA), static_cast<f64>(unitA))),
                               static_cast<f64>(cNegOne)));

            const u32 rB = botw::abi::call<u32>(kFnRandomGetU32, readGuestPtr(kRandomMgrAddr));
            const f32 unitB =
                ppcSubF32(static_cast<f64>(std::bit_cast<f32>((rB >> 9) | 0x3f800000u)),
                          static_cast<f64>(one));
            writeF32(layerTarget + 0x5f4u,
                     ppcAddF32(static_cast<f64>(
                                   ppcAddF32(static_cast<f64>(unitB), static_cast<f64>(unitB))),
                               static_cast<f64>(cNegOne)));

            writeF32(layerCfg + 0x80u, zero);
            writeU8(layerCfg + 0x84u, static_cast<u8>(readU8(layerCfg + 0x84u) + 1u));
        }

        if (fadeState == 0u || fadeState == 1u) {
            const f32 rateA = readF32(layerCfg + 0x7cu);
            const f32 rateB = readF32(layerCfg + 0x7cu);
            const f32 curFade = readF32(layerCfg + 0x80u);
            writeF32(layerCfg + 0x80u,
                     smoothApproachScalar(curFade, one, zero, rateA, rateB, one, zero, false));
            if (!(readF32(layerCfg + 0x80u) < one)) {
                writeU8(layerCfg + 0x84u, static_cast<u8>(readU8(layerCfg + 0x84u) + 1u));
            }
        } else if (fadeState == 2u) {
            const f32 rateA = readF32(layerCfg + 0x7cu);
            const f32 rateB = readF32(layerCfg + 0x7cu);
            const f32 curFade = readF32(layerCfg + 0x80u);
            writeF32(layerCfg + 0x80u,
                     smoothApproachScalar(curFade, zero, zero, rateA, rateB, one, zero, true));
            if (!(readF32(layerCfg + 0x80u) > zero)) {
                writeU8(layerCfg + 0x84u, 0u);
            }
        }

        const u32 ovIdx = readU32(self + 0x2188u);
        if (ovIdx != 0u) {
            const u32 idx = ovIdx - 1u;
            const u32 baseOff = (layer == 0u) ? 0x12ecu : 0x17ccu;
            u8* ovEntry = guestAdd(self, baseOff + (idx < 8u ? idx * 0x9cu : 0u));
            writeU32(layerTarget + 0x614u, readU32(ovEntry + 0x0cu));
        } else {
            writeF32(layerTarget + 0x614u, ppcMulF32(static_cast<f64>(readF32(layerCfg + 0x6cu)),
                                                     static_cast<f64>(readF32(layerCfg + 0x80u))));
        }

        const f32 inv2134 =
            ppcSubF32(static_cast<f64>(one), static_cast<f64>(readF32(self + 0x2134u)));
        u8* sub6 = getWorldSubEntry(worldMgr, 6u);
        const f64 weatherFactor = botw::abi::call<f64>(kFnGetWeatherBlendFactor, sub6);

        {
            const f32 vF4 = readF32(layerTarget + 0x5f4u);
            const f32 v04 = readF32(layerTarget + 0x604u);
            const f32 vE4 = readF32(layerTarget + 0x5e4u);
            const f32 v14 = readF32(layerTarget + 0x614u);

            const f32 midF4 = ppcFnmsubs(
                static_cast<f64>(ppcSubF32(static_cast<f64>(vF4), static_cast<f64>(cBaseF4))),
                static_cast<f64>(inv2134), static_cast<f64>(vF4));
            const f32 mid04 = ppcFnmsubs(
                static_cast<f64>(ppcSubF32(static_cast<f64>(v04), static_cast<f64>(c045))),
                static_cast<f64>(inv2134), static_cast<f64>(v04));
            const f32 midE4 = ppcFnmsubs(
                static_cast<f64>(ppcSubF32(static_cast<f64>(vE4), static_cast<f64>(cBaseE4))),
                static_cast<f64>(inv2134), static_cast<f64>(vE4));
            const f32 mid14 = ppcFnmsubs(
                static_cast<f64>(ppcSubF32(static_cast<f64>(v14), static_cast<f64>(cNegOne))),
                static_cast<f64>(inv2134), static_cast<f64>(v14));

            writeF32(layerTarget + 0x5f4u,
                     ppcFnmsubs(static_cast<f64>(ppcSubF32(static_cast<f64>(midF4),
                                                           static_cast<f64>(cTargetF4))),
                                weatherFactor, static_cast<f64>(midF4)));
            writeF32(layerTarget + 0x5e4u,
                     ppcFnmsubs(static_cast<f64>(ppcSubF32(static_cast<f64>(midE4),
                                                           static_cast<f64>(cTargetE4))),
                                weatherFactor, static_cast<f64>(midE4)));
            writeF32(layerTarget + 0x604u,
                     ppcFnmsubs(static_cast<f64>(ppcSubF32(static_cast<f64>(mid04),
                                                           static_cast<f64>(cTarget04))),
                                weatherFactor, static_cast<f64>(mid04)));
            writeF32(layerTarget + 0x614u,
                     ppcFnmsubs(static_cast<f64>(ppcSubF32(static_cast<f64>(mid14),
                                                           static_cast<f64>(cTarget14))),
                                weatherFactor, static_cast<f64>(mid14)));
        }

        u8* oscA = guestAdd(self, 0x3a4u + layer * 0x518u);
        u8* oscB = guestAdd(oscA, 0x28cu);

        writeF32(layerTarget + 0x504u,
                 evalOscPair(oscA, oscB, 0x1d0u, 0x1ccu, 0x1acu, 0x1bcu, 0x1d4u, 0xbcu, self,
                             frameDt, one, cHalf, cTwoPi));
        applyOverrideAndBlend(layerTarget + 0x504u, self, layer, 0x1cu, 0x0cu, true, zero);

        writeF32(layerTarget + 0x2b4u,
                 evalOscPair(oscA, oscB, 0x160u, 0x15cu, 0x13cu, 0x14cu, 0x164u, 0x0cu, self,
                             frameDt, one, cHalf, cTwoPi));
        applyOverrideAndBlend(layerTarget + 0x2b4u, self, layer, 0x2cu, 0u, false, zero);

        writeF32(layerTarget + 0x2c4u, evalOscPair(oscA, oscB, 0xf0u, 0xecu, 0xccu, 0xdcu, 0xf4u,
                                                   0x1cu, self, frameDt, one, cHalf, cTwoPi));
        applyOverrideAndBlend(layerTarget + 0x2c4u, self, layer, 0x3cu, 0x2cu, true, zero);

        writeF32(layerTarget + 0x3c4u,
                 evalOscPair(oscA, oscB, 0x128u, 0x124u, 0x104u, 0x114u, 0x12cu, 0x2cu, self,
                             frameDt, one, cHalf, cTwoPi));
        applyOverrideAndBlend(layerTarget + 0x3c4u, self, layer, 0x4cu, 0x3cu, true, zero);
        writeF32(layerTarget + 0x3c4u, ppcMulF32(static_cast<f64>(readF32(layerTarget + 0x3c4u)),
                                                 static_cast<f64>(readF32(self + 0x2178u))));

        writeF32(layerTarget + 0x3d4u,
                 evalOscPair(oscA, oscB, 0x198u, 0x194u, 0x174u, 0x184u, 0x19cu, 0x3cu, self,
                             frameDt, one, cHalf, cTwoPi));
        applyOverrideAndBlend(layerTarget + 0x3d4u, self, layer, 0x5cu, 0x4cu, true, zero);
        {
            const f32 cur3d4 = readF32(layerTarget + 0x3d4u);
            const f32 scale2178 = readF32(self + 0x2178u);
            writeF32(
                layerTarget + 0x3d4u,
                ppcFmadds(
                    static_cast<f64>(ppcSubF32(static_cast<f64>(one), static_cast<f64>(cur3d4))),
                    static_cast<f64>(ppcSubF32(static_cast<f64>(one), static_cast<f64>(scale2178))),
                    static_cast<f64>(cur3d4)));
        }

        writeF32(layerTarget + 0x4c4u,
                 evalOscPair(oscA, oscB, 0x208u, 0x204u, 0x1e4u, 0x1f4u, 0x20cu, 0x4cu, self,
                             frameDt, one, cHalf, cTwoPi));
        applyOverrideAndBlend(layerTarget + 0x4c4u, self, layer, 0x6cu, 0u, false, zero);

        constexpr std::array<std::array<u32, 2>, 11> kLerpPairs = {{
            {0x5cu, 0x364u},
            {0x6cu, 0x374u},
            {0x7cu, 0x394u},
            {0x8cu, 0x384u},
            {0x9cu, 0x3a4u},
            {0xacu, 0x3b4u},
            {0x22cu, 0x410u},
            {0x23cu, 0x420u},
            {0x24cu, 0x430u},
            {0x25cu, 0x254u},
            {0x26cu, 0x264u},
        }};
        for (const auto& pair : kLerpPairs) {
            const f32 valB = readF32(oscB + pair[0]);
            const f32 valA = readF32(oscA + pair[0]);
            const f32 t = readF32(self + 0x2120u);
            writeF32(layerTarget + pair[1],
                     ppcFmadds(static_cast<f64>(
                                   ppcSubF32(static_cast<f64>(valB), static_cast<f64>(valA))),
                               static_cast<f64>(t), static_cast<f64>(valA)));
        }
    }
#else
    static_cast<void>(self);
#endif
}
BOTW_EXPORT(0x0365867c, &updateCloudLayers_0365867c);

void updateSunMoonDirection_03656be0(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0365b5a8;

    u8* worldMgr = readGuestPtr(kWorldMgrAddr);
    u8* timeArg0 =
        (readU32(worldMgr + 0x45cu) != 0u) ? readPtr(readPtr(worldMgr + 0x464u)) : nullptr;
    static_cast<void>(botw::abi::call<f64>(kFnGetTimeOfDayDeg, timeArg0));

    if (readU32(worldMgr + 0x534u) == 6u) {
        botw::abi::call<void>(kFnSetFixedSunDir, self);
        return;
    }

    const f32 zero = readGuestF32(kConstZeroAddr);
    const f32 half = readGuestF32(kConstHalfAddr);
    const u32 worldMode = readU32(worldMgr + 0x530u);

    if (worldMode != 1u && worldMode != 4u && worldMode != 3u) {
        if (worldMode == 2u) {
            const f64 yawDeg = botw::abi::call<f64>(kFnGetWorldYawDeg, worldMgr);
            const f32 pitch = readGuestF32(kConstIndoorPitchAddr);
            const f32 dirY =
                static_cast<f32>(-botw::abi::call<f64>(kFnApproxSin, static_cast<f64>(pitch)));
            const f64 cosPitch = botw::abi::call<f64>(kFnApproxCos, static_cast<f64>(pitch));
            const f32 yawRad = ppcDivF32(
                static_cast<f64>(ppcMulF32(yawDeg, static_cast<f64>(readGuestF32(kConstPiAddr)))),
                static_cast<f64>(readGuestF32(kConst180Addr)));
            const f32 dirX = static_cast<f32>(-static_cast<f64>(
                ppcMulF32(cosPitch, botw::abi::call<f64>(kFnApproxSin, static_cast<f64>(yawRad)))));
            const f32 dirZ = static_cast<f32>(-static_cast<f64>(
                ppcMulF32(cosPitch, botw::abi::call<f64>(kFnApproxCos, static_cast<f64>(yawRad)))));

            writeF32(self + 0x20ecu, dirX);
            writeF32(self + 0x20f0u, dirY);
            writeF32(self + 0x20f4u, dirZ);

            if (readU8(worldMgr + 0x64au) != 0u) {
                writeU32(self + 0x10u, readU32(worldMgr + 0x5a8u));
                writeU32(self + 0x14u, readU32(worldMgr + 0x5acu));
                writeU32(self + 0x18u, readU32(worldMgr + 0x5b0u));
                normalizeVec3Mem(self + 0x10u, zero, half);
                writeF32(self + 0x20f4u, dirZ);
                writeF32(self + 0x20f0u, dirY);
                writeF32(self + 0x20ecu, dirX);
            }
            return;
        }

        writeU32(self + 0x20f4u, readGuestU32(kConstDefaultDirZAddr));
        writeU32(self + 0x20ecu, readGuestU32(kConstDefaultDirXAddr));
        writeU32(self + 0x20f0u, readGuestU32(kConstDefaultDirYAddr));
        return;
    }

    u8* timeArg1 =
        (readU32(worldMgr + 0x45cu) != 0u) ? readPtr(readPtr(worldMgr + 0x464u)) : nullptr;
    const f64 timeDeg = botw::abi::call<f64>(kFnGetTimeOfDayDeg, timeArg1);

    u8* envSub = getWorldSubEntry(worldMgr, 6u);
    const u32 envIdx = readU32(guestAdd(envSub, 0x3940cu + 0x3ae8u));

    const f32 one = readGuestF32(kConstOneAddr);
    const f32 skyDist = readGuestF32(kConstSkyDistAddr);
    const f32 c45 = readGuestF32(kConst45Addr);
    const f32 c330 = readGuestF32(kConst330Addr);

    f32 sunX = 0.0f;
    f32 sunY = 0.0f;
    f32 sunZ = 0.0f;

    if (!(timeDeg < static_cast<f64>(c45)) && !(timeDeg > static_cast<f64>(c330))) {
        const f32 c60 = readGuestF32(kConst60Addr);
        if (timeDeg < static_cast<f64>(c60)) {
            writeF32(self + 0x2128u, zero);
            botw::abi::call<void>(kFnNotifySunMode, readGuestPtr(kEventFlagMgrAddr), 0xffffffffu);
        } else if (timeDeg > static_cast<f64>(readGuestF32(kConst315Addr))) {
            writeF32(self + 0x2128u, one);
            botw::abi::call<void>(kFnNotifySunMode, readGuestPtr(kEventFlagMgrAddr), 0xffffffffu);
        } else {
            const f32 frac = ppcDivF32(static_cast<f64>(ppcSubF32(timeDeg, static_cast<f64>(c60))),
                                       static_cast<f64>(readGuestF32(kConst255Addr)));
            writeF32(self + 0x2128u, frac);
            botw::abi::call<void>(kFnNotifySunMode, readGuestPtr(kEventFlagMgrAddr), 0u);
        }

        const f32 dayFrac = readF32(self + 0x2128u);
        const f32 c180 = readGuestF32(kConst180Addr);
        const f32 c90 = readGuestF32(kConst90Addr);
        const f32 elevDeg =
            ppcFmadds(static_cast<f64>(c180), static_cast<f64>(dayFrac), static_cast<f64>(c90));
        const f32 normFrac =
            ppcDivF32(static_cast<f64>(ppcSubF32(static_cast<f64>(elevDeg), static_cast<f64>(c90))),
                      static_cast<f64>(c180));
        const f32 angleRad =
            ppcDivF32(static_cast<f64>(ppcMulF32(static_cast<f64>(readGuestF32(kConstNeg180Addr)),
                                                 static_cast<f64>(normFrac))),
                      static_cast<f64>(readGuestF32(kConstRadToDegAddr)));

        const f64 cosA = botw::abi::call<f64>(kFnApproxCos, static_cast<f64>(angleRad));
        const f64 sinNegHalfPi =
            botw::abi::call<f64>(kFnApproxSin, static_cast<f64>(readGuestF32(kConstNegHalfPiAddr)));
        const f32 rawX = ppcMulF32(cosA, sinNegHalfPi);
        const f64 sinA = botw::abi::call<f64>(kFnApproxSin, static_cast<f64>(angleRad));

        sunY = ppcMulF32(sinA, static_cast<f64>(skyDist));
        sunX = ppcMulF32(static_cast<f64>(rawX), static_cast<f64>(skyDist));
        const f32 rawZ = ppcMulF32(sinA, static_cast<f64>(readF32(self + 0x205cu)));
        sunZ = ppcMulF32(static_cast<f64>(rawZ), static_cast<f64>(skyDist));

        if (readU8(self + 0x2190u) != 0u) {
            writeU8(self + 0x2190u, 0u);
            if (readU8(getEnvTableEntry(worldMgr, envIdx) + 0x0cu) == 0u) {
                writeF32(self + 0x2118u, one);
            }
        }
    } else {
        const f32 negZero = readGuestF32(kConstNegZeroAddr);
        const f32 c60 = readGuestF32(kConst60Addr);
        f64 adjDeg = timeDeg;
        if (adjDeg < static_cast<f64>(c60)) {
            adjDeg =
                static_cast<f64>(ppcAddF32(adjDeg, static_cast<f64>(readGuestF32(kConst360Addr))));
        }
        const f32 nightFrac = ppcDivF32(static_cast<f64>(ppcSubF32(adjDeg, static_cast<f64>(c330))),
                                        static_cast<f64>(readGuestF32(kConst75Addr)));
        writeF32(self + 0x2128u, nightFrac);
        const f32 negAngle = static_cast<f32>(-static_cast<f64>(
            ppcMulF32(static_cast<f64>(nightFrac), static_cast<f64>(readGuestF32(kConstPiAddr)))));

        botw::GuestLocal<std::array<u8, 48>> matBuf;
        u8* mat = matBuf.ptr()->data();
        botw::abi::call<void>(kFnMakeAxisAngleMat, mat, guestAdd(self, 0x20f8u), negAngle);

        const f32 vx = one;
        const f32 vy = negZero;
        const f32 vz = negZero;

        const f32 rx =
            ppcFmadds(static_cast<f64>(readF32(mat + 0x08u)), static_cast<f64>(vz),
                      static_cast<f64>(ppcFmadds(
                          static_cast<f64>(readF32(mat + 0x00u)), static_cast<f64>(vx),
                          static_cast<f64>(ppcMulF32(static_cast<f64>(readF32(mat + 0x04u)),
                                                     static_cast<f64>(vy))))));
        const f32 ry =
            ppcFmadds(static_cast<f64>(readF32(mat + 0x14u)), static_cast<f64>(vz),
                      static_cast<f64>(ppcFmadds(
                          static_cast<f64>(readF32(mat + 0x0cu)), static_cast<f64>(vx),
                          static_cast<f64>(ppcMulF32(static_cast<f64>(readF32(mat + 0x10u)),
                                                     static_cast<f64>(vy))))));
        const f32 rz =
            ppcFmadds(static_cast<f64>(readF32(mat + 0x20u)), static_cast<f64>(vz),
                      static_cast<f64>(ppcFmadds(
                          static_cast<f64>(readF32(mat + 0x18u)), static_cast<f64>(vx),
                          static_cast<f64>(ppcMulF32(static_cast<f64>(readF32(mat + 0x1cu)),
                                                     static_cast<f64>(vy))))));

        sunX = static_cast<f32>(
            -static_cast<f64>(ppcMulF32(static_cast<f64>(rx), static_cast<f64>(skyDist))));
        sunY = static_cast<f32>(
            -static_cast<f64>(ppcMulF32(static_cast<f64>(ry), static_cast<f64>(skyDist))));
        sunZ = static_cast<f32>(
            -static_cast<f64>(ppcMulF32(static_cast<f64>(rz), static_cast<f64>(skyDist))));

        if (readU8(self + 0x2190u) == 0u) {
            writeU8(self + 0x2190u, 1u);
            if (readU8(getEnvTableEntry(worldMgr, envIdx) + 0x0cu) == 0u) {
                writeF32(self + 0x2118u, one);
            }
        }
        botw::abi::call<void>(kFnNotifySunMode, readGuestPtr(kEventFlagMgrAddr), 0xffffffffu);
    }

    Vec3Bits outVec = {std::bit_cast<u32>(sunX), std::bit_cast<u32>(sunY),
                       std::bit_cast<u32>(sunZ)};
    bool skipClampAndWrite = false;

    if (readU8(worldMgr + 0x64au) != 0u) {
        writeF32(self + 0x20e4u, sunY);
        writeF32(self + 0x20e8u, sunZ);
        writeF32(self + 0x20e0u, sunX);
        writeF32(self + 0x2118u, zero);
    } else {
        bool doSmooth = false;
        if (readU8(getEnvTableEntry(worldMgr, envIdx) + 0x0cu) != 0u) {
            const f32 degToRad = readGuestF32(kConstDegToRadAddr);
            u8* entryA = getEnvTableEntry(worldMgr, envIdx);
            const f32 elevRad =
                ppcMulF32(static_cast<f64>(readF32(entryA + 0x1cu)), static_cast<f64>(degToRad));
            u8* entryB = getEnvTableEntry(worldMgr, envIdx);
            const f32 azimRad =
                ppcMulF32(static_cast<f64>(readF32(entryB + 0x2cu)), static_cast<f64>(degToRad));

            const f64 cosE1 = botw::abi::call<f64>(kFnApproxCos, static_cast<f64>(elevRad));
            const f64 sinAz = botw::abi::call<f64>(kFnApproxSin, static_cast<f64>(azimRad));
            const f32 oxBase = ppcMulF32(cosE1, sinAz);
            const f64 sinE = botw::abi::call<f64>(kFnApproxSin, static_cast<f64>(elevRad));
            const f64 cosE2 = botw::abi::call<f64>(kFnApproxCos, static_cast<f64>(elevRad));
            const f64 cosAz = botw::abi::call<f64>(kFnApproxCos, static_cast<f64>(azimRad));

            sunX = ppcMulF32(static_cast<f64>(oxBase), static_cast<f64>(skyDist));
            const f32 ozBase = ppcMulF32(cosE2, cosAz);
            sunY = ppcMulF32(sinE, static_cast<f64>(skyDist));
            sunZ = ppcMulF32(static_cast<f64>(ozBase), static_cast<f64>(skyDist));

            outVec = {std::bit_cast<u32>(sunX), std::bit_cast<u32>(sunY), std::bit_cast<u32>(sunZ)};

            if (readU8(self + 0x2192u) == 0u) {
                writeF32(self + 0x2118u, one);
                writeU8(self + 0x2192u, 1u);
                writeU8(self + 0x2195u, 1u);
                doSmooth = true;
            } else {
                doSmooth = (readU8(self + 0x2195u) != 0u);
            }
        } else {
            const u8 prev2192 = readU8(self + 0x2192u);
            const u8 prev2195 = readU8(self + 0x2195u);
            if (prev2192 != 0u) {
                writeF32(self + 0x2118u, one);
                writeU8(self + 0x2192u, 0u);
            }
            if (prev2195 != 0u) {
                if (!(readF32(self + 0x2118u) > zero) && !(readF32(self + 0x2114u) > zero)) {
                    writeU8(self + 0x2195u, 0u);
                } else {
                    doSmooth = true;
                }
            }
        }

        if (doSmooth) {
            Vec3Bits normTarget = outVec;
            normalizeVec3Bits(normTarget, zero, half);
            normalizeVec3Mem(self + 0x10u, zero, half);

            const f32 rate005 = readGuestF32(kConst005Addr);
            writeF32(self + 0x10u,
                     smoothApproachScalar(readF32(self + 0x10u), std::bit_cast<f32>(normTarget.x),
                                          half, rate005, rate005, one, zero, false));
            writeF32(self + 0x14u,
                     smoothApproachScalar(readF32(self + 0x14u), std::bit_cast<f32>(normTarget.y),
                                          half, rate005, rate005, one, zero, false));
            writeF32(self + 0x18u,
                     smoothApproachScalar(readF32(self + 0x18u), std::bit_cast<f32>(normTarget.z),
                                          half, rate005, rate005, one, zero, false));

            if (readF32(self + 0x2118u) > zero && readU32(worldMgr + 0x53cu) == 0u) {
                skipClampAndWrite = true;
            } else {
                writeU32(self + 0x10u, normTarget.x);
                writeU32(self + 0x14u, normTarget.y);
                writeU32(self + 0x18u, normTarget.z);

                if (readU8(worldMgr + 0x544u) != 0u) {
                    writeU32(self + 0x20e4u, outVec.y);
                    writeU32(self + 0x20e0u, outVec.x);
                    writeU32(self + 0x20e8u, outVec.z);
                    writeF32(self + 0x2118u, zero);
                } else if (readF32(self + 0x2118u) > zero) {
                    skipClampAndWrite = true;
                } else {
                    writeU32(self + 0x20e0u, outVec.x);
                    writeU32(self + 0x20e4u, outVec.y);
                    writeU32(self + 0x20e8u, outVec.z);
                }
            }
        } else {
            writeF32(self + 0x18u, sunZ);
            writeF32(self + 0x14u, sunY);
            writeF32(self + 0x10u, sunX);
            normalizeVec3Mem(self + 0x10u, zero, half);

            if (readF32(self + 0x2118u) > zero) {
                skipClampAndWrite = true;
            } else {
                writeU32(self + 0x20e0u, outVec.x);
                writeU32(self + 0x20e4u, outVec.y);
                writeU32(self + 0x20e8u, outVec.z);
            }
        }
    }

    if (!skipClampAndWrite) {
        const f32 maxY = readF32(self + 0x209cu);
        if (std::bit_cast<f32>(outVec.y) > maxY) {
            outVec.y = std::bit_cast<u32>(maxY);
        }

        u8* curWorldMgr = readGuestPtr(kWorldMgrAddr);
        bool isSpecialState = true;
        if (readU32(guestAdd(getWorldSubEntry(curWorldMgr, 3u), 0x34cu)) != 1u) {
            if (readU32(guestAdd(getWorldSubEntry(curWorldMgr, 3u), 0x34cu)) != 2u) {
                isSpecialState = false;
            }
        }

        if (!isSpecialState) {
            writeU32(self + 0x20d4u, outVec.x);
            writeU32(self + 0x20dcu, outVec.z);
            writeU32(self + 0x20d8u, outVec.y);
        } else {
            u8* sub3 = getWorldSubEntry(curWorldMgr, 3u);
            outVec.x = readU32(guestAdd(sub3, 0x29cu));
            outVec.y = readU32(guestAdd(sub3, 0x2a0u));
            outVec.z = readU32(guestAdd(sub3, 0x2a4u));
            writeU32(self + 0x20d8u, outVec.y);
            writeU32(self + 0x20dcu, outVec.z);
            writeU32(self + 0x20d4u, outVec.x);
        }

        if (readU8(self + 0x2192u) != 0u) {
            bool replaceFrom10 = true;
            if (isSpecialState) {
                const u32 weatherType =
                    botw::abi::call<u32>(kFnGetWeatherType, getWorldSubEntry(worldMgr, 6u));
                if ((weatherType - 36u) < 9u) {
                    replaceFrom10 = false;
                }
            }
            if (replaceFrom10) {
                outVec.x = readU32(self + 0x10u);
                outVec.y = readU32(self + 0x14u);
                outVec.z = readU32(self + 0x18u);
            }
        }

        if (readU8(worldMgr + 0x64au) != 0u) {
            outVec.x = readU32(worldMgr + 0x5a8u);
            outVec.y = readU32(worldMgr + 0x5acu);
            outVec.z = readU32(worldMgr + 0x5b0u);

            writeU32(self + 0x10u, readU32(worldMgr + 0x5b4u));
            writeU32(self + 0x14u, readU32(worldMgr + 0x5b8u));
            writeU32(self + 0x18u, readU32(worldMgr + 0x5bcu));
            normalizeVec3Mem(self + 0x10u, zero, half);
        }

        normalizeVec3Bits(outVec, zero, half);
        writeU32(self + 0x20f0u, outVec.y);
        writeU32(self + 0x20ecu, outVec.x);
        writeU32(self + 0x20f4u, outVec.z);
    }

    u8* sub0 = (readU32(worldMgr + 0x45cu) != 0u) ? readPtr(readPtr(worldMgr + 0x464u)) : nullptr;
    const f32 scaleB0 = readF32(guestAdd(sub0, 0xb0u));
    f32 blendVal = 0.0f;

    if (botw::abi::call<u32>(kFnIsCameraOverrideActive, readGuestPtr(kCameraMgrAddr)) != 0u) {
        blendVal = readF32(self + 0x2114u);
        if (!(blendVal < one)) {
            blendVal = readF32(self + 0x2114u);
            writeF32(self + 0x2118u, zero);
        }
    } else {
        const f32 rate =
            ppcMulF32(static_cast<f64>(readF32(self + 0x211cu)), static_cast<f64>(scaleB0));
        blendVal = smoothApproachScalar(readF32(self + 0x2114u), readF32(self + 0x2118u), zero,
                                        rate, rate, one, zero, false);
        writeF32(self + 0x2114u, blendVal);
        if (!(blendVal < one)) {
            blendVal = readF32(self + 0x2114u);
            writeF32(self + 0x2118u, zero);
        }
    }

    u8* curWorldMgr2 = readGuestPtr(kWorldMgrAddr);
    u8* sub3End = getWorldSubEntry(curWorldMgr2, 3u);
    f32 lightFactor =
        ppcAddF32(static_cast<f64>(blendVal), static_cast<f64>(readF32(guestAdd(sub3End, 0x2f0u))));
    if (lightFactor > one) {
        lightFactor = one;
    }
    botw::abi::call<void>(kFnSetEnvLightFactor, readGuestPtr(kEventFlagMgrAddr), lightFactor);

    writeU32(self + 0x1cu, outVec.x);
    writeU32(self + 0x20u, outVec.y);
    writeU32(self + 0x24u, outVec.z);

    u8* lightObj = readPtr(guestAdd(readGuestPtr(kEventFlagMgrAddr), 0x854u));
    if (lightObj != nullptr) {
        const f32 y = readF32(self + 0x14u);
        const f32 yy = ppcMulF32(static_cast<f64>(y), static_cast<f64>(y));
        const f32 x = readF32(self + 0x10u);
        const f32 xxyy = ppcFmadds(static_cast<f64>(x), static_cast<f64>(x), static_cast<f64>(yy));
        const f32 z = readF32(self + 0x18u);
        const f32 lenSq =
            ppcFmadds(static_cast<f64>(z), static_cast<f64>(z), static_cast<f64>(xxyy));
        if (lenSq > zero) {
            const f32 invLen = invSqrtSingle(lenSq, half, readGuestF32(kConstThreeAddr));
            writeF32(lightObj + 0x72cu,
                     ppcMulF32(static_cast<f64>(readF32(self + 0x10u)), static_cast<f64>(invLen)));
            writeF32(lightObj + 0x730u,
                     ppcMulF32(static_cast<f64>(readF32(self + 0x14u)), static_cast<f64>(invLen)));
            writeF32(lightObj + 0x734u,
                     ppcMulF32(static_cast<f64>(readF32(self + 0x18u)), static_cast<f64>(invLen)));
        }
    }
#else
    static_cast<void>(self);
#endif
}
BOTW_EXPORT(0x03656be0, &updateSunMoonDirection_03656be0);

} // namespace ksys
