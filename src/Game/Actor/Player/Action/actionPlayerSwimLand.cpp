// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSwimLand.h"

#include "Game/Actor/Player/Action/playerActorView.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerSwimLand::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    botw::abi::call<void>(0x02c64378u, this); // uking::action::PlayerAction::enter_
    auto* player = playerView(this);
    player->mFlagsA = static_cast<u32>(player->mFlagsA) | 0x400u;
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), -1.0f, 0x101da7e0u, 1);
    player = playerView(this);
    player->mSpeedA = 0.30000001192092896f;
    player->mSpeedB = 0.30000001192092896f;
    player->mSwimParamA = 15.0f;
    player->mSwimParamB = 15.0f;
    player->mSwimParamC = -1.0f;
}

bool PlayerSwimLand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490070u, 0x1049110cu, 0x101da7c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101da7b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101da7a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101da794u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101da784u>>(type);
}

BOTW_EXPORT(0x02ce2de0, &PlayerSwimLand::enter_);
BOTW_EXPORT(0x02ce32cc, &PlayerSwimLand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce340c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ce2d7c, &constructActionWithPad<PlayerSwimLand, 0x101da804u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
