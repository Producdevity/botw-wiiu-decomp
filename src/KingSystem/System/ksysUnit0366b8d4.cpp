#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <bit>
#include <cmath>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_0366b8d4 {

constexpr u32 kSafeStringVtblAddr = 0x10263910u;

constexpr u32 kOneFloatAddr = 0x103020fcu;
constexpr u32 kZeroFloatAddr = 0x10302100u;
constexpr u32 kInitFloat2fcAddr = 0x10302104u;
constexpr u32 kInitFloat300Addr = 0x10302108u;

constexpr u32 kGdtSaveDay1StrAddr = 0x1030210cu;
constexpr u32 kGdtSaveDay2StrAddr = 0x1030211cu;
constexpr u32 kGdtSaveDay0StrAddr = 0x1030212cu;

constexpr u32 kRandBaseFloatAddr = 0x10302140u;
constexpr u32 kRandScaleFloatAddr = 0x10302144u;
constexpr u32 kHourThresh0Addr = 0x10302160u;
constexpr u32 kHourRangeMinAddr = 0x10302164u;
constexpr u32 kHourThresh3Addr = 0x10302190u;
constexpr u32 kHourThresh2Addr = 0x10302194u;
constexpr u32 kHourThresh1Addr = 0x10302198u;
constexpr u32 kHourThresh1bAddr = 0x1030219cu;
constexpr u32 kHourThresh4Addr = 0x103021a0u;
constexpr u32 kHourRangeMaxAddr = 0x103021a4u;

constexpr u32 kResetColorRAddr = 0x103021e8u;
constexpr u32 kResetColorGAddr = 0x103021ecu;
constexpr u32 kResetColorBAddr = 0x103021f0u;
constexpr u32 kResetFloat2f4Addr = 0x103021f4u;

constexpr u32 kGdtLoadDay1StrAddr = 0x103021f8u;
constexpr u32 kGdtLoadDay2StrAddr = 0x10302208u;
constexpr u32 kGdtLoadDay0StrAddr = 0x10302218u;
constexpr u32 kGdtInitBoolStrAddr = 0x10302228u;

constexpr u32 kWeatherVtblCAddr = 0x1030227cu;
constexpr u32 kWeatherVtbl8Addr = 0x1030228cu;

constexpr u32 kRandomGlobalAddr = 0x1046c948u;
constexpr u32 kGdtMgrGlobalAddr = 0x1046d5b0u;
constexpr u32 kEnvEffectGlobalAddr = 0x1046f428u;
constexpr u32 kWorldMgrGlobalAddr = 0x1047be88u;

constexpr u32 kFnAllocDefault = 0x0308e578u;
constexpr u32 kFnRandomGetU32 = 0x030c499cu;
constexpr u32 kFnSetGdtParam1Bool = 0x03203b7cu;
constexpr u32 kFnSetGdtParam1S32Array = 0x03203f40u;
constexpr u32 kFnGetGdtBool = 0x0320fa14u;
constexpr u32 kFnGetGdtS32Array = 0x0320fe64u;
constexpr u32 kFnResetEnvEffect = 0x034087bcu;
constexpr u32 kFnCheckAreaStormOverride = 0x0364c1d4u;
constexpr u32 kFnSelectWeightedOutcome = 0x036651c4u;
constexpr u32 kFnGetForecastWeather = 0x03669d94u;
constexpr u32 kFnCtorWeatherBase = 0x03670ef0u;
constexpr u32 kFnGetAreaOverrideWeather = 0x03672318u;
constexpr u32 kFnGetForcedWeather = 0x03672320u;
constexpr u32 kFnCheckDayWeatherLock = 0x03672340u;
constexpr u32 kFnCheckNightWeatherLock = 0x03672360u;
constexpr u32 kFnGetCurrentAreaIdx = 0x036723a0u;

struct SafeStringLocal {
    botw::be<u32> cstrAddr;
    botw::be<u32> vtblAddr;
};
BOTW_CHECK_SIZE(SafeStringLocal, 0x08);
BOTW_CHECK_OFFSET(SafeStringLocal, cstrAddr, 0x00);
BOTW_CHECK_OFFSET(SafeStringLocal, vtblAddr, 0x04);

inline u8* guestPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addGuestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* addGuestOffsetConst(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return guestPtr(readGuestU32(addr)); }

inline u8 readU8(const u8* ptr) { return *ptr; }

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

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u32 callU32(u32 addr, Args&&... args) {
    return botw::abi::call<u32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 addr, Args&&... args) {
    return botw::abi::call<s32>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 addr, Args&&... args) {
    return botw::abi::call<u8*>(addr, std::forward<Args>(args)...);
}

inline u32 packSixNibbles(const u8* base) {
    return ((static_cast<u32>(base[0]) & 0xfu) << 20) | ((static_cast<u32>(base[1]) & 0xfu) << 16) |
           ((static_cast<u32>(base[2]) & 0xfu) << 12) | ((static_cast<u32>(base[3]) & 0xfu) << 8) |
           ((static_cast<u32>(base[4]) & 0xfu) << 4) | (static_cast<u32>(base[5]) & 0xfu);
}

inline void unpackSixNibbles(u8* dst, u32 packed) {
    dst[0] = static_cast<u8>((packed >> 20) & 0xfu);
    dst[1] = static_cast<u8>((packed >> 16) & 0xfu);
    dst[2] = static_cast<u8>((packed >> 12) & 0xfu);
    dst[3] = static_cast<u8>((packed >> 8) & 0xfu);
    dst[4] = static_cast<u8>((packed >> 4) & 0xfu);
    dst[5] = static_cast<u8>(packed & 0xfu);
}

} // namespace detail_0366b8d4
#endif

namespace ksys {

u8* constructWeatherMgr_03664acc(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0366b8d4;

    if (self == nullptr) {
        self = callPtr(kFnAllocDefault, 0x388u);
        if (self == nullptr) {
            return nullptr;
        }
    }

    callVoid(kFnCtorWeatherBase, self);

    const u32 zeroBits = readGuestU32(kZeroFloatAddr);
    const u32 oneBits = readGuestU32(kOneFloatAddr);

    writeU8(addGuestOffset(self, 0x18u), 0u);
    writeU8(addGuestOffset(self, 0x19u), 0u);
    writeU32(addGuestOffset(self, 0x0cu), kWeatherVtblCAddr);
    writeU32(addGuestOffset(self, 0x08u), kWeatherVtbl8Addr);
    writeU32(addGuestOffset(self, 0x14u), oneBits);

    for (u32 off = 0x27cu; off < 0x29cu; off += 4u) {
        writeU32(addGuestOffset(self, off), zeroBits);
    }

    writeU32(addGuestOffset(self, 0x29cu), zeroBits);
    writeU32(addGuestOffset(self, 0x2a0u), oneBits);
    writeU32(addGuestOffset(self, 0x2a4u), zeroBits);

    writeU32(addGuestOffset(self, 0x2b4u), zeroBits);
    writeU32(addGuestOffset(self, 0x2b8u), zeroBits);
    writeU32(addGuestOffset(self, 0x2bcu), zeroBits);

    for (u32 off = 0x2c0u; off <= 0x2f8u; off += 4u) {
        writeU32(addGuestOffset(self, off), zeroBits);
    }

    writeU32(addGuestOffset(self, 0x2fcu), readGuestU32(kInitFloat2fcAddr));
    writeU32(addGuestOffset(self, 0x300u), readGuestU32(kInitFloat300Addr));
    writeU32(addGuestOffset(self, 0x304u), 1u);
    writeU32(addGuestOffset(self, 0x308u), 0u);
    writeU32(addGuestOffset(self, 0x30cu), 0u);
    writeU32(addGuestOffset(self, 0x310u), 0u);
    writeU32(addGuestOffset(self, 0x314u), 0u);
    writeU32(addGuestOffset(self, 0x318u), 0u);
    writeU32(addGuestOffset(self, 0x31cu), 0u);
    writeU32(addGuestOffset(self, 0x320u), 0u);
    writeU32(addGuestOffset(self, 0x324u), 0u);
    writeU32(addGuestOffset(self, 0x328u), 0u);
    writeU32(addGuestOffset(self, 0x32cu), 0u);
    writeU32(addGuestOffset(self, 0x330u), 0u);
    writeU32(addGuestOffset(self, 0x334u), 0u);
    writeU32(addGuestOffset(self, 0x338u), 0u);
    writeU32(addGuestOffset(self, 0x33cu), 0u);
    writeU32(addGuestOffset(self, 0x340u), 0u);
    writeU32(addGuestOffset(self, 0x344u), 10u);
    writeU32(addGuestOffset(self, 0x348u), 8u);
    writeU32(addGuestOffset(self, 0x34cu), 0u);
    writeU32(addGuestOffset(self, 0x350u), 0u);
    writeU32(addGuestOffset(self, 0x354u), 0u);
    writeU32(addGuestOffset(self, 0x358u), 0u);
    writeU32(addGuestOffset(self, 0x35cu), 0u);
    writeU32(addGuestOffset(self, 0x360u), 0u);
    writeU32(addGuestOffset(self, 0x364u), 0u);
    writeU32(addGuestOffset(self, 0x368u), 0xffu);
    writeU32(addGuestOffset(self, 0x36cu), 5u);
    writeU32(addGuestOffset(self, 0x370u), 0u);
    writeU32(addGuestOffset(self, 0x374u), 0u);
    writeU32(addGuestOffset(self, 0x378u), 100u);
    writeU32(addGuestOffset(self, 0x37cu), 0x4bu);

    writeU8(addGuestOffset(self, 0x10u), 0u);
    writeU8(addGuestOffset(self, 0x381u), 0u);
    writeU8(addGuestOffset(self, 0x383u), 0u);
    writeU8(addGuestOffset(self, 0x384u), 0u);
    writeU8(addGuestOffset(self, 0x385u), 0u);

    for (u32 areaIdx = 0u; areaIdx < 20u; ++areaIdx) {
        u8* const row = addGuestOffset(self, 0x1au + areaIdx * 0x12u);
        for (u32 slot = 0u; slot < 0x12u; ++slot) {
            writeU8(addGuestOffset(row, slot), 0u);
        }
    }

    for (u32 areaIdx = 0u; areaIdx < 20u; ++areaIdx) {
        const u32 off = areaIdx * 4u;
        writeU32(addGuestOffset(self, 0x184u + off), 0u);
        writeU32(addGuestOffset(self, 0x1d4u + off), 0u);
        writeU32(addGuestOffset(self, 0x224u + off), 0u);
    }

    writeU8(addGuestOffset(self, 0x382u), 0xffu);
    for (u32 slot = 0u; slot < 6u; ++slot) {
        writeU8(addGuestOffset(self, 0x274u + slot), 0u);
    }
    writeU8(addGuestOffset(self, 0x380u), 0u);

    return self;
#else
    return self;
#endif
}

void saveWeatherForecastToGdt_0366531c(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0366b8d4;

    u8* const gdtMgr = readGuestPtr(kGdtMgrGlobalAddr);
    botw::GuestLocal<SafeStringLocal> keyStr{};

    for (u32 areaIdx = 0u; areaIdx < 20u; ++areaIdx) {
        const u8* const row = addGuestOffsetConst(self, 0x1au + areaIdx * 0x12u);
        const u32 off = areaIdx * 4u;

        const u32 day0 = packSixNibbles(row);
        const u32 day1 = packSixNibbles(addGuestOffsetConst(row, 6u));
        const u32 day2 = packSixNibbles(addGuestOffsetConst(row, 12u));

        writeU32(addGuestOffset(self, 0x184u + off), day0);
        writeU32(addGuestOffset(self, 0x1d4u + off), day1);
        writeU32(addGuestOffset(self, 0x224u + off), day2);

        keyStr->cstrAddr = kGdtSaveDay0StrAddr;
        keyStr->vtblAddr = kSafeStringVtblAddr;
        callVoid(kFnSetGdtParam1S32Array, gdtMgr, day0, keyStr.ptr(), areaIdx);

        keyStr->cstrAddr = kGdtSaveDay1StrAddr;
        keyStr->vtblAddr = kSafeStringVtblAddr;
        callVoid(kFnSetGdtParam1S32Array, gdtMgr, day1, keyStr.ptr(), areaIdx);

        keyStr->cstrAddr = kGdtSaveDay2StrAddr;
        keyStr->vtblAddr = kSafeStringVtblAddr;
        callVoid(kFnSetGdtParam1S32Array, gdtMgr, day2, keyStr.ptr(), areaIdx);
    }
#else
    (void)self;
#endif
}

void advanceWeatherDay_03665ac0(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0366b8d4;

    if (readS32(addGuestOffsetConst(readGuestPtr(kWorldMgrGlobalAddr), 0x530u)) == 3) {
        return;
    }

    for (u32 areaIdx = 0u; areaIdx < 20u; ++areaIdx) {
        u8* const row = addGuestOffset(self, 0x1au + areaIdx * 0x12u);
        for (u32 slot = 0u; slot < 12u; ++slot) {
            writeU8(addGuestOffset(row, slot), readU8(addGuestOffsetConst(row, slot + 6u)));
        }
        for (u32 slot = 0u; slot < 6u; ++slot) {
            const u8 nextWeather =
                static_cast<u8>(callU32(kFnSelectWeightedOutcome, self, areaIdx));
            writeU8(addGuestOffset(row, 12u + slot), nextWeather);
        }
    }

    saveWeatherForecastToGdt_0366531c(self);
#else
    (void)self;
#endif
}

void updateForecastPreview_0366774c(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0366b8d4;

    u8* const worldMgr = readGuestPtr(kWorldMgrGlobalAddr);
    u8* timeMgr = nullptr;
    if (readU32(addGuestOffsetConst(worldMgr, 0x45cu)) != 0u) {
        timeMgr = readPtr(readPtr(addGuestOffsetConst(worldMgr, 0x464u)));
    }
    const f32 hour = readF32(addGuestOffsetConst(timeMgr, 0x98u));
    const u32 areaIdx = callU32(kFnGetCurrentAreaIdx, worldMgr);

    const s32 worldMode = readS32(addGuestOffsetConst(worldMgr, 0x530u));
    if ((worldMode != 1 && worldMode != 4) || readS32(addGuestOffsetConst(worldMgr, 0x638u)) == 1) {
        return;
    }

    writeU8(addGuestOffset(self, 0x380u), 0u);

    const f32 t0 = readGuestF32(kHourThresh0Addr);
    const f32 t1 = readGuestF32(kHourThresh1Addr);
    const f32 t1b = readGuestF32(kHourThresh1bAddr);
    const f32 t2 = readGuestF32(kHourThresh2Addr);
    const f32 t3 = readGuestF32(kHourThresh3Addr);
    const f32 t4 = readGuestF32(kHourThresh4Addr);

    s32 slotIdx = 0;
    if (!(hour < t1)) {
        if (hour < t1b) {
            slotIdx = 2;
        } else if (hour < t2) {
            slotIdx = 3;
        } else if (hour < t3) {
            slotIdx = 4;
        } else if (hour < t4) {
            slotIdx = 5;
        }
    } else if (!(hour < t0)) {
        slotIdx = 1;
    } else if (!(hour < t1b) && hour < t2) {
        slotIdx = 3;
    } else if (!(hour < t2) && hour < t3) {
        slotIdx = 4;
    } else if (!(hour < t3) && hour < t4) {
        slotIdx = 5;
    }

    const f32 rangeMin = readGuestF32(kHourRangeMinAddr);
    const f32 rangeMax = readGuestF32(kHourRangeMaxAddr);
    u32 overrideWeather = 0u;

    if (callS32(kFnCheckDayWeatherLock, worldMgr, areaIdx) != 0 && !(hour < rangeMin) &&
        !(hour > rangeMax)) {
        overrideWeather = 0u;
        writeU8(addGuestOffset(self, 0x380u), 3u);
    }
    if (callS32(kFnCheckNightWeatherLock, worldMgr, areaIdx) != 0 &&
        (hour < rangeMin || hour > rangeMax)) {
        overrideWeather = 0u;
        writeU8(addGuestOffset(self, 0x380u), 3u);
    }

    if (callU32(kFnGetAreaOverrideWeather, worldMgr) != 0xffu) {
        overrideWeather = callU32(kFnGetAreaOverrideWeather, worldMgr);
        u8 toggle = readU8(addGuestOffsetConst(self, 0x385u));
        if (overrideWeather != readU32(addGuestOffsetConst(self, 0x374u))) {
            toggle = static_cast<u8>(toggle ^ 1u);
            writeU32(addGuestOffset(self, 0x374u), overrideWeather);
            writeU8(addGuestOffset(self, 0x385u), toggle);
        }
        writeU8(addGuestOffset(self, 0x380u), toggle == 0u ? 1u : 2u);
    }

    u8* stormMgr = nullptr;
    if (readU32(addGuestOffsetConst(worldMgr, 0x45cu)) > 6u) {
        stormMgr =
            readPtr(addGuestOffsetConst(readPtr(addGuestOffsetConst(worldMgr, 0x464u)), 0x18u));
    }
    if (callS32(kFnCheckAreaStormOverride, stormMgr, areaIdx) != 0 &&
        (overrideWeather == 0u || overrideWeather == 8u)) {
        overrideWeather = 2u;
        writeU8(addGuestOffset(self, 0x380u), 4u);
    }

    if (readS32(addGuestOffsetConst(worldMgr, 0x530u)) == 4 &&
        readU8(addGuestOffsetConst(worldMgr, 0x653u)) == 0u) {
        overrideWeather = 0u;
        writeU8(addGuestOffset(self, 0x380u), 5u);
    }

    if (readS32(addGuestOffsetConst(worldMgr, 0x610u)) != -1) {
        overrideWeather = callU32(kFnGetForcedWeather, worldMgr);
        writeU8(addGuestOffset(self, 0x380u), 6u);
    }

    const u32 areaOffset = areaIdx < 20u ? (areaIdx * 0x12u) : 0u;
    s32 dayOffset = 0;
    u32 curWeather = 0u;
    for (u32 step = 0u; step < 6u; ++step) {
        if (slotIdx >= 0 && slotIdx <= 5) {
            const u32 tableCol =
                static_cast<u32>(slotIdx == 0 ? 5 : (slotIdx - 1)) + (dayOffset != 0 ? 6u : 0u);
            curWeather = readU8(addGuestOffsetConst(self, 0x1au + areaOffset + tableCol));
        }
        const u8 outVal = readU8(addGuestOffsetConst(self, 0x380u)) != 0u
                              ? static_cast<u8>(overrideWeather)
                              : static_cast<u8>(curWeather);
        writeU8(addGuestOffset(self, 0x274u + step), outVal);

        ++slotIdx;
        if (slotIdx > 5) {
            ++dayOffset;
            slotIdx = 0;
        }
    }
#else
    (void)self;
#endif
}

void resetWeatherMgr_03669dbc(u8* self) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0366b8d4;

    u8* const worldMgr = readGuestPtr(kWorldMgrGlobalAddr);
    u8* const gdtMgr = readGuestPtr(kGdtMgrGlobalAddr);

    u8* timeMgr = nullptr;
    if (readU32(addGuestOffsetConst(worldMgr, 0x45cu)) != 0u) {
        timeMgr = readPtr(readPtr(addGuestOffsetConst(worldMgr, 0x464u)));
    }
    const f32 hour = readF32(addGuestOffsetConst(timeMgr, 0x98u));

    const f32 cZero = readGuestF32(kZeroFloatAddr);
    const f32 cOne = readGuestF32(kOneFloatAddr);

    writeU8(addGuestOffset(self, 0x19u), 0u);
    writeU8(addGuestOffset(self, 0x18u), 0u);
    writeF32(addGuestOffset(self, 0x14u), cOne);
    writeF32(addGuestOffset(self, 0x2c0u), cZero);
    writeF32(addGuestOffset(self, 0x2c4u), cZero);
    writeF32(addGuestOffset(self, 0x2c8u), cZero);

    botw::GuestLocal<SafeStringLocal> keyStr{};
    for (u32 areaIdx = 0u; areaIdx < 20u; ++areaIdx) {
        const u32 off = areaIdx * 4u;
        keyStr->cstrAddr = kGdtLoadDay0StrAddr;
        keyStr->vtblAddr = kSafeStringVtblAddr;
        callVoid(kFnGetGdtS32Array, readPtr(readPtr(addGuestOffsetConst(gdtMgr, 0x700u))),
                 addGuestOffset(self, 0x184u + off), keyStr.ptr(), areaIdx,
                 static_cast<u32>(readU8(addGuestOffsetConst(gdtMgr, 0x704u))), 1u);

        keyStr->cstrAddr = kGdtLoadDay1StrAddr;
        keyStr->vtblAddr = kSafeStringVtblAddr;
        callVoid(kFnGetGdtS32Array, readPtr(readPtr(addGuestOffsetConst(gdtMgr, 0x700u))),
                 addGuestOffset(self, 0x1d4u + off), keyStr.ptr(), areaIdx,
                 static_cast<u32>(readU8(addGuestOffsetConst(gdtMgr, 0x704u))), 1u);

        keyStr->cstrAddr = kGdtLoadDay2StrAddr;
        keyStr->vtblAddr = kSafeStringVtblAddr;
        callVoid(kFnGetGdtS32Array, readPtr(readPtr(addGuestOffsetConst(gdtMgr, 0x700u))),
                 addGuestOffset(self, 0x224u + off), keyStr.ptr(), areaIdx,
                 static_cast<u32>(readU8(addGuestOffsetConst(gdtMgr, 0x704u))), 1u);
    }

    const f32 t0 = readGuestF32(kHourThresh0Addr);
    const f32 t1 = readGuestF32(kHourThresh1Addr);
    const f32 t1b = readGuestF32(kHourThresh1bAddr);
    const f32 t2 = readGuestF32(kHourThresh2Addr);
    const f32 t3 = readGuestF32(kHourThresh3Addr);
    const f32 t4 = readGuestF32(kHourThresh4Addr);

    u32 timeSlot = 5u;
    if (!(hour < t1)) {
        if (hour < t1b) {
            timeSlot = 1u;
        } else if (hour < t2) {
            timeSlot = 2u;
        } else if (hour < t3) {
            timeSlot = 3u;
        } else if (hour < t4) {
            timeSlot = 4u;
        }
    } else if (!(hour < t0)) {
        timeSlot = 0u;
    } else if (!(hour < t1b) && hour < t2) {
        timeSlot = 2u;
    } else if (!(hour < t2) && hour < t3) {
        timeSlot = 3u;
    } else if (!(hour < t3) && hour < t4) {
        timeSlot = 4u;
    }
    writeU32(addGuestOffset(self, 0x308u), timeSlot);

    u8* timeMgr2 = nullptr;
    if (readU32(addGuestOffsetConst(worldMgr, 0x45cu)) != 0u) {
        timeMgr2 = readPtr(readPtr(addGuestOffsetConst(worldMgr, 0x464u)));
    }
    const s32 dayCount = readS32(addGuestOffsetConst(timeMgr2, 0x11cu));
    writeU32(addGuestOffset(self, 0x30cu), static_cast<u32>(dayCount % 7) & 0xffu);

    const u32 randBits = callU32(kFnRandomGetU32, readGuestPtr(kRandomGlobalAddr));
    const f32 randUnit = std::bit_cast<f32>((randBits >> 9) | 0x3f800000u);
    const f32 randTimer = std::fma(readGuestF32(kRandScaleFloatAddr), randUnit - cOne,
                                   readGuestF32(kRandBaseFloatAddr));

    botw::GuestLocal<u8> hasSavedLocal{};
    keyStr->cstrAddr = kGdtInitBoolStrAddr;
    keyStr->vtblAddr = kSafeStringVtblAddr;
    callVoid(kFnGetGdtBool, readPtr(readPtr(addGuestOffsetConst(gdtMgr, 0x700u))),
             hasSavedLocal.ptr(), keyStr.ptr(),
             static_cast<u32>(readU8(addGuestOffsetConst(gdtMgr, 0x704u))), 1u);

    for (u32 areaIdx = 0u; areaIdx < 20u; ++areaIdx) {
        u8* envBase = readPtr(addGuestOffsetConst(worldMgr, 0x1e8u));
        if (areaIdx < readU32(addGuestOffsetConst(worldMgr, 0x1e4u))) {
            envBase = addGuestOffset(envBase, areaIdx * 0x310u);
        }
        writeU32(addGuestOffset(envBase, 0x22cu), 0u);

        u8* envBase2 = readPtr(addGuestOffsetConst(worldMgr, 0x1e8u));
        if (areaIdx < readU32(addGuestOffsetConst(worldMgr, 0x1e4u))) {
            envBase2 = addGuestOffset(envBase2, areaIdx * 0x310u);
        }
        writeF32(addGuestOffset(envBase2, 0x230u), randTimer);

        u8* const row = addGuestOffset(self, 0x1au + areaIdx * 0x12u);
        if (*hasSavedLocal.ptr() == 0u) {
            for (u32 slot = 0u; slot < 0x12u; ++slot) {
                writeU8(addGuestOffset(row, slot),
                        static_cast<u8>(callU32(kFnSelectWeightedOutcome, self, areaIdx)));
            }
            if (areaIdx == 0u) {
                for (u32 slot = 0u; slot < 6u; ++slot) {
                    writeU8(addGuestOffset(self, 0x1au + slot), 0u);
                }
            }
        } else {
            const u32 off = areaIdx * 4u;
            unpackSixNibbles(row, readU32(addGuestOffsetConst(self, 0x184u + off)));
            unpackSixNibbles(addGuestOffset(row, 6u),
                             readU32(addGuestOffsetConst(self, 0x1d4u + off)));
            unpackSixNibbles(addGuestOffset(row, 12u),
                             readU32(addGuestOffsetConst(self, 0x224u + off)));
        }
    }

    if (*hasSavedLocal.ptr() == 0u) {
        saveWeatherForecastToGdt_0366531c(self);
        keyStr->cstrAddr = kGdtInitBoolStrAddr;
        keyStr->vtblAddr = kSafeStringVtblAddr;
        callVoid(kFnSetGdtParam1Bool, gdtMgr, 1u, keyStr.ptr());
    }

    writeU32(addGuestOffset(self, 0x27cu), readGuestU32(kResetColorRAddr));
    writeU32(addGuestOffset(self, 0x280u), readGuestU32(kResetColorGAddr));
    writeU32(addGuestOffset(self, 0x284u), readGuestU32(kResetColorBAddr));
    writeF32(addGuestOffset(self, 0x288u), cZero);
    writeF32(addGuestOffset(self, 0x28cu), cZero);
    writeF32(addGuestOffset(self, 0x290u), cZero);
    writeF32(addGuestOffset(self, 0x294u), cZero);
    writeF32(addGuestOffset(self, 0x298u), cZero);
    writeF32(addGuestOffset(self, 0x29cu), cZero);
    writeF32(addGuestOffset(self, 0x2a0u), cOne);
    writeF32(addGuestOffset(self, 0x2a4u), cZero);
    writeF32(addGuestOffset(self, 0x2a8u), cZero);
    writeF32(addGuestOffset(self, 0x2acu), cZero);
    writeF32(addGuestOffset(self, 0x2b0u), cZero);
    writeF32(addGuestOffset(self, 0x2b4u), cZero);
    writeF32(addGuestOffset(self, 0x2b8u), cZero);
    writeF32(addGuestOffset(self, 0x2bcu), cZero);

    for (u32 off = 0x2ccu; off <= 0x2f0u; off += 4u) {
        writeF32(addGuestOffset(self, off), cZero);
    }
    writeU32(addGuestOffset(self, 0x2f4u), readGuestU32(kResetFloat2f4Addr));
    writeF32(addGuestOffset(self, 0x2f8u), cZero);
    writeU32(addGuestOffset(self, 0x2fcu), readGuestU32(kInitFloat2fcAddr));

    writeU32(addGuestOffset(self, 0x310u), 0u);
    writeU32(addGuestOffset(self, 0x314u), 0u);
    writeU32(addGuestOffset(self, 0x31cu), 0u);
    writeU32(addGuestOffset(self, 0x320u), 0u);
    writeU32(addGuestOffset(self, 0x324u), 0u);
    writeU32(addGuestOffset(self, 0x328u), 0u);
    writeU32(addGuestOffset(self, 0x32cu), 0u);
    writeU32(addGuestOffset(self, 0x330u), 0u);
    writeU32(addGuestOffset(self, 0x334u), 0u);
    writeU32(addGuestOffset(self, 0x338u), 0u);
    writeU32(addGuestOffset(self, 0x33cu), 0u);
    writeU32(addGuestOffset(self, 0x340u), 0u);
    writeU32(addGuestOffset(self, 0x34cu), 0u);
    writeU32(addGuestOffset(self, 0x350u), 0u);
    writeU32(addGuestOffset(self, 0x354u), 0u);
    writeU8(addGuestOffset(self, 0x382u), 0xffu);

    u8* const envEffect = readGuestPtr(kEnvEffectGlobalAddr);
    if (envEffect != nullptr) {
        callVoid(kFnResetEnvEffect, envEffect, cZero, cZero);
    }

    writeU32(addGuestOffset(self, 0x300u), readGuestU32(kInitFloat300Addr));
    writeU32(addGuestOffset(self, 0x304u), 1u);
    writeU32(addGuestOffset(self, 0x318u), 0u);
    writeU32(addGuestOffset(self, 0x358u), 0u);
    writeU32(addGuestOffset(self, 0x35cu), 0u);
    writeU32(addGuestOffset(self, 0x360u), 0u);
    writeU32(addGuestOffset(self, 0x364u), 0u);
    writeU32(addGuestOffset(self, 0x368u), 0xffu);
    writeU32(addGuestOffset(self, 0x36cu), 5u);
    writeU32(addGuestOffset(self, 0x370u), 0u);
    writeU8(addGuestOffset(self, 0x381u), 0u);
    writeU8(addGuestOffset(self, 0x383u), 0u);
    writeU8(addGuestOffset(self, 0x384u), 0u);

    updateForecastPreview_0366774c(self);

    if (readS32(addGuestOffsetConst(worldMgr, 0x530u)) == 1) {
        const s32 weather = callS32(kFnGetForecastWeather, self, 0u);
        if (weather == 2 || weather == 8 || weather == 4 || weather == 3 || weather == 7 ||
            weather == 5) {
            writeF32(addGuestOffset(self, 0x2ccu), cOne);
        }
    }
#else
    (void)self;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x03664acc, &ksys::constructWeatherMgr_03664acc);
BOTW_EXPORT(0x0366531c, &ksys::saveWeatherForecastToGdt_0366531c);
BOTW_EXPORT(0x03665ac0, &ksys::advanceWeatherDay_03665ac0);
BOTW_EXPORT(0x0366774c, &ksys::updateForecastPreview_0366774c);
BOTW_EXPORT(0x03669dbc, &ksys::resetWeatherMgr_03669dbc);
