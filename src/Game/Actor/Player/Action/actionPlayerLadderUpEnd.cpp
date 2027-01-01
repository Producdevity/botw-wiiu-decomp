// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderUpEnd.h"

#include "Game/Actor/Action/actionMath.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Player/Action/playerActorView.h"
#include "Game/Actor/Player/Action/playerLadder.h"

namespace uking::action {

void PlayerLadderUpEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    auto* player = playerView(this);
    player->mFlagsB = static_cast<u32>(player->mFlagsB) | 0x00200000u;
    player->mFlagsB = static_cast<u32>(player->mFlagsB) | 0x200u;
    botw::abi::call<void>(0x02d69d08u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), -1.0f, 0x101d2be0u, 1);
    player = playerView(this);
    player->mLadderOffset = detail::nmsub(0.5f, 4.0f, static_cast<f32>(player->mBaseHeight));
}

void PlayerLadderUpEnd::calc_() {
    botw::GuestLocal<sead::Vector3f> motion;
    ladder::getRootMotion(this, motion.ptr());
    ladder::applyMotion(this, *motion);
    ladder::setPosition(this);
    detail::vcallAt<void>(this, 0x0c, 0x104);
}

bool PlayerLadderUpEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff90u, 0x10491030u, 0x101d2bc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2bb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2ba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d2b98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2b88u>>(type);
}

bool PlayerLadderUpEnd::isChangeable() const { return mChangeableFlag != 0; }

BOTW_EXPORT(0x02ca72cc, &PlayerLadderUpEnd::enter_);
BOTW_EXPORT(0x02ca735c, &PlayerLadderUpEnd::calc_);
BOTW_EXPORT(0x02ca7974, &PlayerLadderUpEnd::isChangeable);
BOTW_EXPORT(0x02ca77e0, &PlayerLadderUpEnd::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca7920, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca7268, &constructActionWithPad<PlayerLadderUpEnd, 0x101d2c04u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
