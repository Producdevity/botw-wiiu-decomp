// Helpers that several player actions share. Verified against Wii U v208.
#pragma once

#include "Game/Actor/Action/actionCommon.h"
#include "prim/seadSafeString.h"

namespace uking::player {

enum class Rune : u32 {
    RemoteBomb = 1,
    MagnetGlove = 5,
};

/// Whether the player has selected a rune.
inline bool isRuneSelected(const void* player, Rune rune) {
    constexpr u32 kGetRuneName = 0x02d331b4u;
    constexpr s32 kSelectedRune = 0x91c;
    const auto* name =
        botw::abi::call<const sead::SafeString*>(kGetRuneName, player, static_cast<u32>(rune));
    return action::detail::fieldPtr<const sead::SafeString>(player, kSelectedRune)->isEqual(*name);
}

/// Attack settings of an equipped weapon. A new object has the values that end an attack.
struct WeaponAttackArg {
    be<s32> mField00{1};
    be<s32> mField04{0};
    be<f32> mField08{1.0f};
    be<f32> mField0c{1.0f};
    be<s32> mField10{-1};
    u8 mField14{0};
    BOTW_PAD(0x15, 0x03);
    be<s32> mField18{1};
    be<s32> mField1c{1};
    be<s32> mField20{0};
    be<s32> mField24{1};
    u8 mField28{0};
    BOTW_PAD(0x29, 0x03);
};
BOTW_CHECK_SIZE(WeaponAttackArg, 0x2c);

/// Ends the attack of the weapon that the player holds.
inline void endWeaponAttack(void* player) {
    constexpr u32 kGetWeaponIdx = 0x02da588cu;
    constexpr u32 kSetWeaponAttack = 0x0294cbccu;
    const s32 weapon_idx = botw::abi::call<s32>(kGetWeaponIdx, player);
    botw::GuestLocal<WeaponAttackArg> arg;
    botw::abi::call<void>(kSetWeaponAttack, player, weapon_idx, arg.ptr());
}

/// Puts the remote bomb away, unless the player still needs it.
inline void putRemoteBombAway(const gptr<ksys::act::Actor>& actor) {
    constexpr u32 kHasRemoteBomb = 0x02d955e8u;
    constexpr u32 kPutRemoteBombAway = 0x02d98a3cu;
    constexpr s32 kRemoteBombLock = 0x914;
    if (botw::abi::call<u32>(kHasRemoteBomb, action::detail::ptrOf(actor)) == 0u ||
        !isRuneSelected(action::detail::ptrOf(actor), Rune::RemoteBomb)) {
        return;
    }
    auto* player = action::detail::ptrOf(actor);
    if (action::detail::readField<u32>(player, kRemoteBombLock) == 0u)
        botw::abi::call<void>(kPutRemoteBombAway, player);
}

} // namespace uking::player
