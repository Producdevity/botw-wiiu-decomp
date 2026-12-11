// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderUpEnd.h"

#include "Game/Actor/Player/Action/playerActorView.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerLadderUpEnd::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    botw::abi::call<void>(0x02c64378u, this); // uking::action::PlayerAction::enter_
    auto* player = playerView(this);
    player->mFlagsB = static_cast<u32>(player->mFlagsB) | 0x00200000u;
    player->mFlagsB = static_cast<u32>(player->mFlagsB) | 0x200u;
    botw::abi::call<void>(0x02d69d08u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), -1.0f, 0x101d2be0u, 1);
    player = playerView(this);
    player->mLadderOffset = static_cast<f32>(player->mBaseHeight) - 0.5f * 4.0f;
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

bool PlayerLadderUpEnd::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ca72cc, &PlayerLadderUpEnd::enter_);
BOTW_EXPORT(0x02ca7974, &PlayerLadderUpEnd::isChangeable);
BOTW_EXPORT(0x02ca77e0, &PlayerLadderUpEnd::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca7920, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca7268, &constructActionWithPad<PlayerLadderUpEnd, 0x101d2c04u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
