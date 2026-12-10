// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSelfCamera.h"

#include "Game/Actor/Player/Action/playerActorView.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerSelfCamera::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    botw::abi::call<void>(0x02c64378u, this); // uking::action::PlayerAction::enter_
    auto* player = playerView(this);
    player->mFlagsC = static_cast<u32>(player->mFlagsC) | 0x1u;
    player->mFlagsA = static_cast<u32>(player->mFlagsA) | 0x1u;
    player->mFlagsB = static_cast<u32>(player->mFlagsB) | 0x4u;
    player->mFlagsB = static_cast<u32>(player->mFlagsB) | 0x80000u;
    player->mSpeedA = 0.0f;
    player->mSpeedB = 0.0f;
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), -1.0f, 0x101d6fb8u, 1);
    player = playerView(this);
    player->mStateFlagA = 1;
    botw::GuestLocal<be<u32>> out;
    botw::abi::call<void>(0x02e65d74u, out.ptr());
    u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
    playerView(this)->mMaskedFlags = (static_cast<u32>(*out.ptr()) + 0x80000000u) & mask;
}

bool PlayerSelfCamera::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fff0u, 0x10491090u, 0x101d6fa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d6f90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d6f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d6f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d6f30u>>(type);
}

BOTW_EXPORT(0x02cc9f8c, &PlayerSelfCamera::enter_);
BOTW_EXPORT(0x02ccaf00, &PlayerSelfCamera::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ccb040, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cc9f28, &constructActionWithPad<PlayerSelfCamera, 0x101d7014u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
