#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_0365b5a8Part2 {

constexpr u32 kRandomMgrAddr = 0x1046c948u;
constexpr u32 kEventFlagMgrAddr = 0x1046f428u;
constexpr u32 kWorldMgrAddr = 0x1047be88u;
constexpr u32 kTimeMgrAddr = 0x1047c258u;
constexpr u32 kCoreSlotTableAddr = 0x1054aba0u;

constexpr u32 kConstHalfAddr = 0x10300db0u;
constexpr u32 kConstOneAddr = 0x10300db8u;
constexpr u32 kConstZeroAddr = 0x10300dbcu;
constexpr u32 kConstMinRateAddr = 0x10300dc4u;
constexpr u32 kConstTimeThreshAddr = 0x10300dccu;
constexpr u32 kConstNegOneAddr = 0x10300dd0u;
constexpr u32 kConstDecayDe4Addr = 0x10300de4u;
constexpr u32 kConstSpeedScaleAddr = 0x10300e08u;
constexpr u32 kConstRateE14Addr = 0x10300e14u;
constexpr u32 kConstMinRatioE24Addr = 0x10300e24u;
constexpr u32 kConstDecayE30Addr = 0x10300e30u;
constexpr u32 kConstRateE44Addr = 0x10300e44u;
constexpr u32 kConstRateE48Addr = 0x10300e48u;
constexpr u32 kConstDecayE8cAddr = 0x10300e8cu;
constexpr u32 kConstRate13a8Addr = 0x103013a8u;
constexpr u32 kConstWindNormAddr = 0x103013acu;
constexpr u32 kConstScrollScaleAddr = 0x103013b0u;
constexpr u32 kConstRate13b4Addr = 0x103013b4u;
constexpr u32 kConstDecay13fcAddr = 0x103013fcu;
constexpr u32 kConstMinRate1400Addr = 0x10301400u;

constexpr u32 kFnRandomGetU32 = 0x030c499cu;
constexpr u32 kFnSetEnvFogIntensity = 0x03408724u;
constexpr u32 kFnSetEnvFogParams = 0x03408948u;
constexpr u32 kFnGetWeatherBlendFactor = 0x0364bdacu;
constexpr u32 kFnGetWeatherType = 0x0364be24u;
constexpr u32 kFnIsNightSkyActive = 0x0365e2ecu;
constexpr u32 kFnGetTimeOfDayDeg = 0x03661b00u;
constexpr u32 kFnGetCurrentWeatherKind = 0x03672890u;
constexpr u32 kFnGetWindDirection = 0x03672ec8u;
constexpr u32 kFnGetWindSpeed = 0x03672fe8u;
constexpr u32 kFnIsIndoorEnv = 0x03677224u;
constexpr u32 kFnOSGetCoreId = 0x04005070u;
constexpr u32 kFnApproxSin = 0x04210514u;
constexpr u32 kFnPowScalar = 0x0421067cu;
constexpr u32 kFnApproxCos = 0x04210d48u;
constexpr u32 kFnAtan2Scalar = 0x04210e90u;

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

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
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline s32 readS32(const u8* ptr) { return static_cast<s32>(readU32(ptr)); }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline u8* readPtr(const u8* ptr) { return guestPtr(readU32(ptr)); }

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 addr, Args&&... args) {
    return botw::abi::call<s32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 addr, Args&&... args) {
    return botw::abi::call<u32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline f64 callF64(u32 addr, Args&&... args) {
    return botw::abi::call<f64>(addr, std::forward<Args>(args)...);
}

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

inline f32 readCoreDeltaTime(u8* timeMgr) {
    const u32 coreId = callU32(kFnOSGetCoreId);
    const u32 slot = readGuestU32(kCoreSlotTableAddr + coreId * 4u);
    u8* dtPtrSlot = guestAdd(timeMgr, 0xc0u);
    if (slot < 3u) {
        dtPtrSlot = guestAdd(dtPtrSlot, slot * 4u);
    }
    return readF32(readPtr(dtPtrSlot));
}

inline u8* getWorldSubEntry(u8* worldMgr, u32 index) {
    if (readU32(guestAdd(worldMgr, 0x45cu)) > index) {
        return readPtr(guestAdd(readPtr(guestAdd(worldMgr, 0x464u)), index * 4u));
    }
    return nullptr;
}

inline f32 smoothApproachF64Goal(f32 curVal, f64 goalVal, f32 decayBase, f32 maxRate, f32 minRate,
                                 f32 one, f32 zero, bool negCurDiff, bool* outSnapped = nullptr) {
    const f32 dt1 = readCoreDeltaTime(readGuestPtr(kTimeMgrAddr));
    const f64 powRes = callF64(kFnPowScalar, static_cast<f64>(decayBase), static_cast<f64>(dt1));
    const f32 alpha = ppcSubF32(static_cast<f64>(one), powRes);

    const f32 dt2 = readCoreDeltaTime(readGuestPtr(kTimeMgrAddr));
    const f32 maxStep = ppcMulF32(static_cast<f64>(maxRate), static_cast<f64>(dt2));

    const f32 dt3 = readCoreDeltaTime(readGuestPtr(kTimeMgrAddr));
    const f32 minStep = ppcMulF32(static_cast<f64>(minRate), static_cast<f64>(dt3));

    const f64 diff = negCurDiff ? -static_cast<f64>(curVal)
                                : static_cast<f64>(ppcSubF32(goalVal, static_cast<f64>(curVal)));
    const f64 absDiff = std::fabs(diff);

    if (!(absDiff > static_cast<f64>(minStep))) {
        if (outSnapped != nullptr) {
            *outSnapped = true;
        }
        return static_cast<f32>(goalVal);
    }

    if (outSnapped != nullptr) {
        *outSnapped = false;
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

} // namespace detail_0365b5a8Part2
#endif

namespace ksys {

void updateWindAndCloudScroll_03655de8(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0365b5a8Part2;

    u8* const worldMgr = readGuestPtr(kWorldMgrAddr);
    botw::GuestLocal<std::array<u8, 0x0c>> windDirA;
    botw::GuestLocal<std::array<u8, 0x0c>> windDirB;

    callVoid(kFnGetWindDirection, windDirA.ptr()->data(), worldMgr);
    const f32 windX = readF32(windDirA.ptr()->data());
    callVoid(kFnGetWindDirection, windDirB.ptr()->data(), worldMgr);
    const f32 windZ = readF32(guestAdd(windDirB.ptr()->data(), 0x08u));
    const f64 windAngle = callF64(kFnAtan2Scalar, static_cast<f64>(windX), static_cast<f64>(windZ));

    const f32 sub0Scale = readF32(guestAdd(getWorldSubEntry(worldMgr, 0u), 0xb0u));
    const f32 kZero = readGuestF32(kConstZeroAddr);
    const f32 kOne = readGuestF32(kConstOneAddr);
    f64 target474 = static_cast<f64>(kZero);

    const f32 frameDt = readCoreDeltaTime(readGuestPtr(kTimeMgrAddr));
    const f64 timeOfDay = callF64(kFnGetTimeOfDayDeg, getWorldSubEntry(worldMgr, 0u));

    u8* const env = guestAdd(self, 0x1cacu);
    f64 blendGoal = static_cast<f64>(kZero);
    if (callS32(kFnGetWeatherType, getWorldSubEntry(worldMgr, 6u)) == 16) {
        writeU32(guestAdd(self, 0x2048u), 0u);
        blendGoal = static_cast<f64>(readF32(guestAdd(getWorldSubEntry(worldMgr, 6u), 0x198u)));
    } else if (callS32(kFnGetWeatherType, getWorldSubEntry(worldMgr, 6u)) == 17) {
        writeU32(guestAdd(self, 0x2048u), 1u);
        blendGoal = static_cast<f64>(readF32(guestAdd(getWorldSubEntry(worldMgr, 6u), 0x198u)));
    } else {
        const f64 wBlend = callF64(kFnGetWeatherBlendFactor, getWorldSubEntry(worldMgr, 6u));
        if (wBlend > static_cast<f64>(kZero)) {
            writeU32(guestAdd(self, 0x2048u), 2u);
            blendGoal = callF64(kFnGetWeatherBlendFactor, getWorldSubEntry(worldMgr, 6u));
        }
    }

    const f32 rate13a8 = readGuestF32(kConstRate13a8Addr);
    bool snappedBlend = false;
    const f32 newBlend = smoothApproachF64Goal(readF32(guestAdd(env, 0x3a0u)), blendGoal,
                                               readGuestF32(kConstDecayE30Addr), rate13a8, rate13a8,
                                               kOne, kZero, false, &snappedBlend);
    writeF32(guestAdd(env, 0x3a0u), newBlend);
    if (snappedBlend) {
        if (!(blendGoal > static_cast<f64>(kZero))) {
            writeU32(guestAdd(env, 0x39cu), 0xffffffffu);
        }
    } else if (!(newBlend > kZero)) {
        writeU32(guestAdd(env, 0x39cu), 0xffffffffu);
    }

    f32 target4cc = kOne;
    if (!(blendGoal > static_cast<f64>(kZero)) &&
        timeOfDay > static_cast<f64>(readGuestF32(kConstTimeThreshAddr)) &&
        callS32(kFnIsNightSkyActive, getWorldSubEntry(worldMgr, 0u)) != 0) {
        target4cc = kZero;
    }

    const f32 rateE48 = readGuestF32(kConstRateE48Addr);
    const f32 minRateDc4 = readGuestF32(kConstMinRateAddr);
    const f32 new4cc = smoothApproachF64Goal(
        readF32(guestAdd(env, 0x4ccu)), static_cast<f64>(target4cc),
        readGuestF32(kConstDecayE8cAddr), rateE48, minRateDc4, kOne, kZero, false);
    writeF32(guestAdd(env, 0x4ccu), new4cc);

    const f32 newAngle = smoothApproachF64Goal(
        readF32(guestAdd(env, 0x480u)), windAngle, readGuestF32(kConstHalfAddr),
        readGuestF32(kConstRateE44Addr), rateE48, kOne, kZero, false);
    writeF32(guestAdd(env, 0x480u), newAngle);

    const f64 goalSpeed = callF64(kFnGetWindSpeed, worldMgr);
    const f32 rateE14 = readGuestF32(kConstRateE14Addr);
    const f32 newSpeed = smoothApproachF64Goal(readF32(guestAdd(env, 0x484u)), goalSpeed, kZero,
                                               rateE14, rateE14, kOne, kZero, false);
    writeF32(guestAdd(env, 0x484u), newSpeed);

    if (readU32(guestAdd(worldMgr, 0x53cu)) != 0u) {
        writeF32(guestAdd(env, 0x480u), static_cast<f32>(windAngle));
        writeF32(guestAdd(env, 0x484u), static_cast<f32>(callF64(kFnGetWindSpeed, worldMgr)));
    }

    const f64 sinVal = callF64(kFnApproxSin, static_cast<f64>(readF32(guestAdd(env, 0x480u))));
    writeF32(guestAdd(env, 0x41cu), static_cast<f32>(sinVal));
    const f64 cosVal = callF64(kFnApproxCos, static_cast<f64>(readF32(guestAdd(env, 0x480u))));
    writeF32(guestAdd(env, 0x424u), static_cast<f32>(cosVal));

    f32 speedNorm = ppcDivF32(static_cast<f64>(readF32(guestAdd(env, 0x484u))),
                              static_cast<f64>(readGuestF32(kConstWindNormAddr)));
    if (speedNorm > kOne) {
        speedNorm = kOne;
    }

    f32 scaledSpeed =
        ppcMulF32(static_cast<f64>(ppcMulF32(static_cast<f64>(speedNorm),
                                             static_cast<f64>(readGuestF32(kConstSpeedScaleAddr)))),
                  static_cast<f64>(sub0Scale));
    f32 out49c = scaledSpeed;
    const f32 blendCur = readF32(guestAdd(env, 0x3a0u));
    if (blendCur > kZero) {
        const u32 slot39c = readU32(guestAdd(env, 0x39cu));
        u8* const base2e8 = guestAdd(env, 0x2e8u);
        u8* const entry = (slot39c < 3u) ? guestAdd(base2e8, slot39c * 0x3cu) : base2e8;
        const f32 baseProd = ppcMulF32(static_cast<f64>(scaledSpeed), static_cast<f64>(minRateDc4));
        const f32 diff0c = ppcSubF32(static_cast<f64>(readF32(guestAdd(entry, 0x0cu))),
                                     static_cast<f64>(baseProd));
        out49c = ppcFmadds(static_cast<f64>(diff0c), static_cast<f64>(blendCur),
                           static_cast<f64>(scaledSpeed));
        const f32 diff1c = ppcSubF32(static_cast<f64>(readF32(guestAdd(entry, 0x1cu))),
                                     static_cast<f64>(baseProd));
        scaledSpeed = ppcFmadds(static_cast<f64>(diff1c), static_cast<f64>(blendCur),
                                static_cast<f64>(scaledSpeed));
    }

    const f32 out498 = ppcMulF32(static_cast<f64>(scaledSpeed), static_cast<f64>(minRateDc4));
    writeF32(guestAdd(env, 0x49cu), out49c);
    writeF32(guestAdd(env, 0x498u), out498);

    const f32 scrollStep =
        ppcMulF32(static_cast<f64>(out498), static_cast<f64>(readGuestF32(kConstScrollScaleAddr)));
    f32 posX = readF32(guestAdd(env, 0x458u));
    if (readS32(guestAdd(env, 0x4d8u)) > 0) {
        posX = ppcFmadds(static_cast<f64>(readF32(guestAdd(env, 0x460u))),
                         static_cast<f64>(frameDt), static_cast<f64>(posX));
        const f32 posY =
            ppcFmadds(static_cast<f64>(readF32(guestAdd(env, 0x464u))), static_cast<f64>(frameDt),
                      static_cast<f64>(readF32(guestAdd(env, 0x45cu))));
        writeF32(guestAdd(env, 0x458u), posX);
        writeF32(guestAdd(env, 0x45cu), posY);
    } else {
        const f32 vx = ppcMulF32(static_cast<f64>(readF32(guestAdd(env, 0x41cu))),
                                 static_cast<f64>(scrollStep));
        const f32 vz = ppcMulF32(static_cast<f64>(readF32(guestAdd(env, 0x424u))),
                                 static_cast<f64>(scrollStep));
        posX = ppcFmadds(static_cast<f64>(vx), static_cast<f64>(frameDt), static_cast<f64>(posX));
        const f32 posY = ppcFmadds(static_cast<f64>(vz), static_cast<f64>(frameDt),
                                   static_cast<f64>(readF32(guestAdd(env, 0x45cu))));
        writeF32(guestAdd(env, 0x458u), posX);
        writeF32(guestAdd(env, 0x45cu), posY);
    }

    if ((readU32(guestAdd(worldMgr, 0x538u)) & 0x1fu) == 0u) {
        const u32 rnd = callU32(kFnRandomGetU32, readGuestPtr(kRandomMgrAddr));
        const f32 rf = ppcSubF32(static_cast<f64>(std::bit_cast<f32>((rnd >> 9u) | 0x3f800000u)),
                                 static_cast<f64>(kOne));
        writeF32(guestAdd(env, 0x478u), rf);
    }

    if (callS32(kFnGetCurrentWeatherKind, worldMgr) != 0 &&
        callS32(kFnGetCurrentWeatherKind, worldMgr) != 8) {
        target474 = static_cast<f64>(kOne);
    }

    f32 rateBase = readGuestF32(kConstRate13b4Addr);
    if (readS32(guestAdd(worldMgr, 0x610u)) != -1) {
        rateBase = rateE48;
    }

    if ((readU8(guestAdd(worldMgr, 0x649u)) != 0xffu && readU8(guestAdd(worldMgr, 0x64du)) == 0u) ||
        readU32(guestAdd(worldMgr, 0x53cu)) != 0u) {
        writeF32(guestAdd(env, 0x474u), static_cast<f32>(target474));
    }

    const f32 maxRate5 = ppcMulF32(static_cast<f64>(rateBase), static_cast<f64>(sub0Scale));
    const f32 minRate5 = ppcMulF32(
        static_cast<f64>(ppcMulF32(static_cast<f64>(rateBase),
                                   static_cast<f64>(readGuestF32(kConstMinRatioE24Addr)))),
        static_cast<f64>(sub0Scale));
    const f32 new474 = smoothApproachF64Goal(readF32(guestAdd(env, 0x474u)), target474, kZero,
                                             maxRate5, minRate5, kOne, kZero, false);
    writeF32(guestAdd(env, 0x474u), new474);
#else
    (void)self;
#endif
}

void updateEnvFogAndWeatherWeights_03657fac(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0365b5a8Part2;

    u8* const evMgr = readGuestPtr(kEventFlagMgrAddr);
    u8* const worldMgr = readGuestPtr(kWorldMgrAddr);

    u8* entry0 = nullptr;
    if (readU32(guestAdd(evMgr, 0xbcu)) != 0u) {
        entry0 = readPtr(readPtr(guestAdd(evMgr, 0xc4u)));
    }

    const f32 kZero = readGuestF32(kConstZeroAddr);
    u8* const sub1240 = guestAdd(entry0, 0x1240u);
    u8* const targetObj = (sub1240 != nullptr) ? readPtr(guestAdd(sub1240, 0x1440u)) : nullptr;
    if (targetObj != nullptr) {
        const f32 kOne = readGuestF32(kConstOneAddr);
        const f32 kNegOne = readGuestF32(kConstNegOneAddr);

        f32 uv0 = readF32(guestAdd(self, 0x2104u));
        if (uv0 > kOne) {
            uv0 = ppcSubF32(static_cast<f64>(uv0), static_cast<f64>(kOne));
            writeF32(guestAdd(self, 0x2104u), uv0);
        }
        if (uv0 < kNegOne) {
            uv0 = ppcAddF32(static_cast<f64>(uv0), static_cast<f64>(kOne));
            writeF32(guestAdd(self, 0x2104u), uv0);
        }

        f32 uv1 = readF32(guestAdd(self, 0x2108u));
        if (uv1 > kOne) {
            uv1 = ppcSubF32(static_cast<f64>(uv1), static_cast<f64>(kOne));
            writeF32(guestAdd(self, 0x2108u), uv1);
        }
        if (uv1 < kNegOne) {
            uv1 = ppcAddF32(static_cast<f64>(uv1), static_cast<f64>(kOne));
            writeF32(guestAdd(self, 0x2108u), uv1);
        }

        writeU32(guestAdd(targetObj, 0x3e0u), readU32(guestAdd(self, 0x2104u)));
        writeU32(guestAdd(targetObj, 0x3e4u), readU32(guestAdd(self, 0x2108u)));
        writeU32(guestAdd(targetObj, 0x398u), readGuestU32(kConstZeroAddr));
        writeU32(guestAdd(targetObj, 0x39cu), readGuestU32(kConstZeroAddr));

        const f32 intensity = readF32(guestAdd(self, 0x214cu));
        const f32 goal2150 = (callS32(kFnIsIndoorEnv, worldMgr) != 0) ? kZero : kOne;

        const f32 rateE48 = readGuestF32(kConstRateE48Addr);
        const f32 val2150 = smoothApproachF64Goal(
            readF32(guestAdd(self, 0x2150u)), static_cast<f64>(goal2150),
            readGuestF32(kConstDecayDe4Addr), rateE48, rateE48, kOne, kZero, false);
        writeF32(guestAdd(self, 0x2150u), val2150);

        const f32 scaledIntensity =
            ppcMulF32(static_cast<f64>(intensity), static_cast<f64>(val2150));
        u8* const curWorldA = readGuestPtr(kWorldMgrAddr);
        if (readU32(guestAdd(getWorldSubEntry(curWorldA, 3u), 0x34cu)) != 0u) {
            const f32 factor = ppcSubF32(
                static_cast<f64>(kOne),
                static_cast<f64>(readF32(guestAdd(getWorldSubEntry(curWorldA, 3u), 0x2f0u))));
            const f32 eff = ppcMulF32(
                static_cast<f64>(scaledIntensity),
                static_cast<f64>(ppcMulF32(static_cast<f64>(factor),
                                           static_cast<f64>(readF32(guestAdd(self, 0x2134u))))));
            writeF32(guestAdd(self, 0x213cu), eff);
            callVoid(kFnSetEnvFogIntensity, readGuestPtr(kEventFlagMgrAddr), eff);
        } else {
            const f32 eff = ppcMulF32(static_cast<f64>(scaledIntensity),
                                      static_cast<f64>(readF32(guestAdd(self, 0x2134u))));
            writeF32(guestAdd(self, 0x213cu), eff);
            callVoid(kFnSetEnvFogIntensity, readGuestPtr(kEventFlagMgrAddr), eff);
        }

        u8* const curWorldB = readGuestPtr(kWorldMgrAddr);
        f32 param2140 = kOne;
        if (readS32(guestAdd(getWorldSubEntry(curWorldB, 3u), 0x34cu)) == 3) {
            param2140 = ppcSubF32(
                static_cast<f64>(kOne),
                static_cast<f64>(readF32(guestAdd(getWorldSubEntry(curWorldB, 3u), 0x2f0u))));
        }

        f32 weatherWeight = kZero;
        switch (callU32(kFnGetCurrentWeatherKind, worldMgr)) {
        case 0u:
        case 1u:
        case 8u:
            weatherWeight = readF32(guestAdd(self, 0x215cu));
            break;
        case 2u:
            weatherWeight = readF32(guestAdd(self, 0x2160u));
            break;
        case 3u:
            weatherWeight = readF32(guestAdd(self, 0x2164u));
            break;
        case 4u:
            weatherWeight = readF32(guestAdd(self, 0x216cu));
            break;
        case 5u:
            weatherWeight = readF32(guestAdd(self, 0x2170u));
            break;
        case 7u:
            weatherWeight = readF32(guestAdd(self, 0x2168u));
            break;
        default:
            break;
        }

        const f32 goal2174 = ppcMulF32(static_cast<f64>(weatherWeight),
                                       static_cast<f64>(readF32(guestAdd(self, 0x2120u))));
        f32 cur2174 = smoothApproachF64Goal(
            readF32(guestAdd(self, 0x2174u)), static_cast<f64>(goal2174),
            readGuestF32(kConstDecay13fcAddr), readGuestF32(kConstMinRateAddr),
            readGuestF32(kConstMinRate1400Addr), kOne, kZero, false);
        writeF32(guestAdd(self, 0x2174u), cur2174);

        if (readU32(guestAdd(worldMgr, 0x53cu)) != 0u) {
            cur2174 = goal2174;
            writeF32(guestAdd(self, 0x2174u), cur2174);
        }

        u8* const curWorldC = readGuestPtr(kWorldMgrAddr);
        const f32 factor2 =
            ppcSubF32(static_cast<f64>(kOne),
                      static_cast<f64>(readF32(guestAdd(getWorldSubEntry(curWorldC, 3u), 0x2f0u))));
        writeF32(guestAdd(self, 0x2140u), param2140);
        const f32 fogScale = ppcMulF32(static_cast<f64>(cur2174), static_cast<f64>(factor2));
        callVoid(kFnSetEnvFogParams, readGuestPtr(kEventFlagMgrAddr), param2140, fogScale);
    }

    if (readU32(guestAdd(self, 0x2180u)) != 0u) {
        callVoid(kFnSetEnvFogIntensity, readGuestPtr(kEventFlagMgrAddr), kZero);
        writeF32(guestAdd(self, 0x213cu), kZero);
        writeU32(guestAdd(self, 0x2180u), readU32(guestAdd(self, 0x2180u)) - 1u);
    }
#else
    (void)self;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03655de8, &ksys::updateWindAndCloudScroll_03655de8);
BOTW_EXPORT(0x03657fac, &ksys::updateEnvFogAndWeatherWeights_03657fac);
