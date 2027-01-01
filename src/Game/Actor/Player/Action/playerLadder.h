#pragma once

#include "Game/Actor/Action/actionVector.h"

namespace uking::action::ladder {

struct Player {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mModel{};
    BOTW_PAD(0x398, 0x8dc - 0x398);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    BOTW_PAD(0x8e4, 0x1238 - 0x8e4);
    sead::Vector3f mPosition{};
    BOTW_PAD(0x1244, 0x12a8 - 0x1244);
    u8 mAligned{};
    BOTW_PAD(0x12a9, 0x12c8 - 0x12a9);
    sead::Vector3f mTarget{};
    sead::Vector3f mCurrent{};
    BOTW_PAD(0x12e0, 0x1568 - 0x12e0);
    be<f32> mTransform[3][4]{};
    BOTW_PAD(0x1598, 0x1694 - 0x1598);
    be<u32> mYaw{};
    BOTW_PAD(0x1698, 0x16b0 - 0x1698);
    be<u32> mLadderYaw{};
    BOTW_PAD(0x16b4, 0x1cfc - 0x16b4);
    sead::Vector3f mLadderOrigin{};
};
BOTW_CHECK_SIZE(Player, 0x1d08);
BOTW_CHECK_OFFSET(Player, mModel, 0x394);
BOTW_CHECK_OFFSET(Player, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(Player, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(Player, mPosition, 0x1238);
BOTW_CHECK_OFFSET(Player, mAligned, 0x12a8);
BOTW_CHECK_OFFSET(Player, mTarget, 0x12c8);
BOTW_CHECK_OFFSET(Player, mCurrent, 0x12d4);
BOTW_CHECK_OFFSET(Player, mTransform, 0x1568);
BOTW_CHECK_OFFSET(Player, mYaw, 0x1694);
BOTW_CHECK_OFFSET(Player, mLadderYaw, 0x16b0);
BOTW_CHECK_OFFSET(Player, mLadderOrigin, 0x1cfc);

inline Player* getPlayer(ksys::act::ai::Action* action) {
    return reinterpret_cast<Player*>(detail::ptrOf(action->mActor));
}

inline void getRootMotion(ksys::act::ai::Action* action, sead::Vector3f* motion) {
    const auto* player = getPlayer(action);
    sead::Vector3f front{player->mTransform[0][2], player->mTransform[1][2],
                         player->mTransform[2][2]};
    detail::normalize(front);
    const f32 yaw =
        botw::abi::call<f32>(0x04210e90u, static_cast<f32>(front.x), static_cast<f32>(front.z));
    *motion = *botw::abi::call<const sead::Vector3f*>(0x0370eda4u,
                                                      detail::ptrOf(getPlayer(action)->mModel));
    botw::abi::call<void>(0x037ce568u, motion, yaw);
}

inline void applyMotion(ksys::act::ai::Action* action, const sead::Vector3f& motion) {
    auto& pos = getPlayer(action)->mCurrent;
    const f32 dt = detail::getWorldDelta();
    const f32 dx = motion.x * dt;
    const f32 dy = motion.y * dt;
    const f32 dz = motion.z * dt;
    pos.x = pos.x + dx;
    pos.y = pos.y + dy;
    pos.z = pos.z + dz;
}

inline void setPosition(ksys::act::ai::Action* action) {
    auto* player = getPlayer(action);
    botw::abi::call<void>(0x02da1fc4u, player, &player->mCurrent);
}

} // namespace uking::action::ladder
