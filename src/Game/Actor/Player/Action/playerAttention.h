#pragma once

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action::attention {

struct Player {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x83c - 0x398);
    be<u32> mFlags83c{};
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x850 - 0x844);
    be<u32> mFlags850{};
    BOTW_PAD(0x854, 0x8dc - 0x854);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x900 - 0x8e8);
    u8 mState900{};
    u8 mState901{};
    BOTW_PAD(0x902, 0x91c - 0x902);
    sead::BufferedSafeString mSelectedRune{};
    BOTW_PAD(0x928, 0x1298 - 0x928);
    gptr<void> mEquipment{};
    BOTW_PAD(0x129c, 0x12aa - 0x129c);
    u8 mTurning{};
    BOTW_PAD(0x12ab, 0x12c8 - 0x12ab);
    sead::Vector3f mGroundNormal{};
    BOTW_PAD(0x12d4, 0x16a0 - 0x12d4);
    be<u32> mTargetYaw{};
    BOTW_PAD(0x16a4, 0x17fc - 0x16a4);
    be<f32> mTimer17fc{};
    be<f32> mTimer1800{};
    be<f32> mTimer1804{};
    BOTW_PAD(0x1808, 0x1898 - 0x1808);
    be<f32> mTimer1898{};
    be<f32> mTimer189c{};
    BOTW_PAD(0x18a0, 0x1ac4 - 0x18a0);
    be<f32> mSwimDepth{};
    BOTW_PAD(0x1ac8, 0x1ae4 - 0x1ac8);
    be<f32> mSpeed1ae4{};
};
BOTW_CHECK_SIZE(Player, 0x1ae8);
BOTW_CHECK_OFFSET(Player, mSub394, 0x394);
BOTW_CHECK_OFFSET(Player, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(Player, mFlags840, 0x840);
BOTW_CHECK_OFFSET(Player, mFlags850, 0x850);
BOTW_CHECK_OFFSET(Player, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(Player, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(Player, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(Player, mState900, 0x900);
BOTW_CHECK_OFFSET(Player, mState901, 0x901);
BOTW_CHECK_OFFSET(Player, mSelectedRune, 0x91c);
BOTW_CHECK_OFFSET(Player, mEquipment, 0x1298);
BOTW_CHECK_OFFSET(Player, mTurning, 0x12aa);
BOTW_CHECK_OFFSET(Player, mGroundNormal, 0x12c8);
BOTW_CHECK_OFFSET(Player, mTargetYaw, 0x16a0);
BOTW_CHECK_OFFSET(Player, mTimer17fc, 0x17fc);
BOTW_CHECK_OFFSET(Player, mTimer1898, 0x1898);
BOTW_CHECK_OFFSET(Player, mSwimDepth, 0x1ac4);
BOTW_CHECK_OFFSET(Player, mSpeed1ae4, 0x1ae4);

inline Player* getPlayer(ksys::act::ai::Action* action) {
    return reinterpret_cast<Player*>(detail::ptrOf(action->mActor));
}

inline void updateTimer(ksys::act::ai::Action* action, f32 threshold) {
    auto* player = getPlayer(action);
    if (!(static_cast<f32>(player->mTimer1898) > threshold))
        return;

    botw::abi::call<void>(0x037924b4u, &player->mTimer1898);
    player = getPlayer(action);
    if (detail::vcallAt<u32>(player, 0xe8, 0xb3c) == 0 &&
        detail::vcallAt<u32>(player, 0xe8, 0x59c) != 0 &&
        (static_cast<u32>(player->mFlags83c) & 0x40000000u) == 0)
        return;

    if (botw::abi::call<u32>(0x02d8a680u, getPlayer(action)) != 0)
        return;
    player = getPlayer(action);
    if ((static_cast<u32>(player->mFlags840) & 0x100u) != 0 && player->mState901 == 0)
        return;
    if (botw::abi::call<u32>(0x02d33b84u, player) != 0 &&
        botw::abi::call<u32>(0x02d35a20u, player) != 0)
        return;
    if (botw::abi::call<u32>(0x02d95b7cu, getPlayer(action)) != 0)
        return;
    player = getPlayer(action);
    if (player->mState900 == 0)
        botw::abi::call<void>(0x02d4e044u, player);
}

inline bool hasRune(Player* player, u32 index) {
    const auto* name = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, index);
    return player->mSelectedRune.isEqual(*name);
}

inline void updateRunes(ksys::act::ai::Action* action) {
    botw::abi::call<void>(0x02da383cu, getPlayer(action));
    if (hasRune(getPlayer(action), 3u))
        botw::abi::call<void>(0x02d8ba7cu, getPlayer(action), 0u);
    if (hasRune(getPlayer(action), 6u))
        botw::abi::call<void>(0x02d9e5a4u, getPlayer(action));
}

inline void updateGroundNormal(ksys::act::ai::Action* action) {
    if (auto* body = botw::abi::call<void*>(0x037966a8u, getPlayer(action))) {
        botw::GuestLocal<sead::Vector3f> normal;
        if (botw::abi::call<u32>(0x0344a538u, body, normal.ptr()) != 0)
            getPlayer(action)->mGroundNormal = *normal;
        auto* player = getPlayer(action);
        botw::abi::call<void>(0x02d89598u, player, 0u, static_cast<f32>(player->mGroundNormal.y));
    }
    botw::abi::call<void>(0x02d6b514u, getPlayer(action));
}

} // namespace uking::action::attention
