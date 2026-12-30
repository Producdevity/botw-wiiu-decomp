#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <cmath>
#include <cstring>
#include <utility>

namespace uking {

#if BOTW_GUEST_LAYOUT

namespace detail_02d9ed94_part2 {

constexpr u32 kFnRefreshExtraHearts = 0x02d378a8u;
constexpr u32 kFnRefreshExtraStamina = 0x02d37bc8u;
constexpr u32 kFnFinalizeStatusEffects = 0x02d37f68u;
constexpr u32 kFnGetHudHeartCapacity = 0x02d498f4u;
constexpr u32 kFnGetHudHeartCount = 0x02d49994u;
constexpr u32 kFnSyncEffectVisuals = 0x02d58c54u;
constexpr u32 kFnRefreshEffectSlot7 = 0x02d8fee4u;
constexpr u32 kFnRefreshEffectSlot8 = 0x02d8ff34u;
constexpr u32 kFnRefreshEffectSlot5 = 0x02d900f4u;
constexpr u32 kFnApplyIntStatusEffect = 0x02d9d2f8u;
constexpr u32 kFnApplyFloatStatusEffect = 0x02d9d314u;

constexpr u32 kAddrFloatZero = 0x101e7e64u;
constexpr u32 kAddrHudHeartMgrPtr = 0x10463f38u;

inline u8* offsetPtr(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u32 readBeU32(const u8* ptr) {
    botw::be<u32> val;
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<u32>(val);
}

inline s32 readBeS32(const u8* ptr) { return static_cast<s32>(readBeU32(ptr)); }

inline f32 readBeF32(const u8* ptr) {
    botw::be<f32> val;
    std::memcpy(&val, ptr, sizeof(val));
    return static_cast<f32>(val);
}

inline u32 readGlobalU32(u32 addr) { return readBeU32(botw::guest_to_host<const u8>(addr)); }

inline f32 readGlobalF32(u32 addr) { return readBeF32(botw::guest_to_host<const u8>(addr)); }

template <typename... Args> inline void callVoid(u32 addr, Args&&... args) {
    botw::abi::call<void>(addr, std::forward<Args>(args)...);
}

template <typename... Args> inline s32 callS32(u32 addr, Args&&... args) {
    return botw::abi::call<s32>(addr, std::forward<Args>(args)...);
}

inline s32 ppcFctiwz(f32 value) {
    if (std::isnan(value) || value <= -2147483648.0f)
        return static_cast<s32>(0x80000000u);
    if (value >= 2147483648.0f)
        return 0x7fffffff;
    return static_cast<s32>(value);
}

inline void updateIntEffectSlot(u8* player, u8* effectData, u32 dataOff, u32 levelOff, u32 timerOff,
                                s32 defaultLevel, bool anyActive, f32 zeroVal) {
    const s32 level = readBeS32(effectData + dataOff);
    if (level != 0) {
        callVoid(kFnApplyIntStatusEffect, player, level, offsetPtr(player, levelOff),
                 offsetPtr(player, timerOff), readBeF32(effectData + dataOff + 4u));
    } else if (anyActive) {
        callVoid(kFnApplyIntStatusEffect, player, defaultLevel, offsetPtr(player, levelOff),
                 offsetPtr(player, timerOff), zeroVal);
    }
}

} // namespace detail_02d9ed94_part2

#endif

void updatePlayerStatusEffects(u8* player, u32 resetAll) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_02d9ed94_part2;
    u8* const effectData = offsetPtr(player, 3292u);
    const f32 zeroVal = readGlobalF32(kAddrFloatZero);

    bool anyActive = (resetAll != 0u);
    if (!anyActive) {
        for (u32 i = 0; i < 14u; ++i) {
            if (!(readBeF32(effectData + 4u + i * 8u) == zeroVal)) {
                anyActive = true;
                break;
            }
        }
    }

    for (u32 k = 0; k < 3u; ++k) {
        const f32 levelF = readBeF32(effectData + k * 8u);
        if (!(levelF == zeroVal)) {
            callVoid(kFnApplyIntStatusEffect, player, ppcFctiwz(levelF),
                     offsetPtr(player, 6680u + k * 4u), offsetPtr(player, 6404u + k * 12u),
                     readBeF32(effectData + k * 8u + 4u));
        } else if (anyActive) {
            callVoid(kFnApplyIntStatusEffect, player, 0, offsetPtr(player, 6680u + k * 4u),
                     offsetPtr(player, 6404u + k * 12u), zeroVal);
        }
    }

    if (readBeS32(effectData + 24) != 0) {
        const s32 baseHearts = callS32(kFnGetHudHeartCount, readGlobalU32(kAddrHudHeartMgrPtr));
        const s32 extraHearts = readBeS32(effectData + 24);
        if (extraHearts > readBeS32(player + 6692)) {
            callVoid(kFnApplyIntStatusEffect, player, extraHearts, offsetPtr(player, 6692u),
                     offsetPtr(player, 6440u), zeroVal);
            const s32 appliedHearts = readBeS32(player + 6692);
            callVoid(kFnGetHudHeartCapacity, readGlobalU32(kAddrHudHeartMgrPtr),
                     baseHearts + appliedHearts);
            callVoid(kFnRefreshExtraHearts, player);
        }
    } else if (resetAll != 0u) {
        callVoid(kFnApplyIntStatusEffect, player, 0, offsetPtr(player, 6692u),
                 offsetPtr(player, 6440u), zeroVal);
        const u32 hudMgr = readGlobalU32(kAddrHudHeartMgrPtr);
        const s32 baseHearts = callS32(kFnGetHudHeartCount, hudMgr);
        callVoid(kFnGetHudHeartCapacity, hudMgr, baseHearts);
    }

    const f32 extraStamina = readBeF32(effectData + 32);
    if (!(extraStamina == zeroVal)) {
        const f32 delta = extraStamina - readBeF32(player + 6696);
        if (delta > zeroVal) {
            callVoid(kFnRefreshExtraStamina, player);
            callVoid(kFnApplyFloatStatusEffect, player, offsetPtr(player, 6696u),
                     offsetPtr(player, 6452u), readBeF32(effectData + 32), zeroVal);
        } else {
            callVoid(kFnRefreshExtraStamina, player);
        }
    } else if (resetAll != 0u) {
        callVoid(kFnApplyFloatStatusEffect, player, offsetPtr(player, 6696u),
                 offsetPtr(player, 6452u), zeroVal, zeroVal);
    }

    updateIntEffectSlot(player, effectData, 40u, 6700u, 6464u, 1, anyActive, zeroVal);
    callVoid(kFnRefreshEffectSlot5, player);
    updateIntEffectSlot(player, effectData, 48u, 6704u, 6476u, 1, anyActive, zeroVal);
    updateIntEffectSlot(player, effectData, 56u, 6708u, 6488u, 0, anyActive, zeroVal);
    callVoid(kFnRefreshEffectSlot7, player);
    updateIntEffectSlot(player, effectData, 64u, 6712u, 6500u, 0, anyActive, zeroVal);
    callVoid(kFnRefreshEffectSlot8, player);
    updateIntEffectSlot(player, effectData, 72u, 6716u, 6512u, 0, anyActive, zeroVal);
    updateIntEffectSlot(player, effectData, 80u, 6720u, 6524u, 0, anyActive, zeroVal);
    updateIntEffectSlot(player, effectData, 88u, 6724u, 6536u, 0, anyActive, zeroVal);
    updateIntEffectSlot(player, effectData, 96u, 6728u, 6548u, 0, anyActive, zeroVal);
    updateIntEffectSlot(player, effectData, 104u, 6732u, 6560u, 1, anyActive, zeroVal);

    callVoid(kFnSyncEffectVisuals, player);
    callVoid(kFnFinalizeStatusEffects, player, 0u);
#else
    (void)player;
    (void)resetAll;
#endif
}

BOTW_EXPORT(0x02d9d330, &updatePlayerStatusEffects);

} // namespace uking
