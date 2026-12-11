// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSwimJump.h"

#include "Game/Actor/Player/Action/playerActorView.h"

namespace uking::action {

void PlayerSwimJump::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    botw::abi::call<void>(0x02c64378u, this); // uking::action::PlayerAction::enter_
    auto* player = playerView(this);
    player->mFlagsA = static_cast<u32>(player->mFlagsA) | 0x400u;
    player->mFlagsA = static_cast<u32>(player->mFlagsA) | 0x1000u;
    player->mFlagsC = static_cast<u32>(player->mFlagsC) | 0x80u;
    player->mFlagsC = static_cast<u32>(player->mFlagsC) | 0x100000u;
    player->mFlagsC = static_cast<u32>(player->mFlagsC) | 0x800000u;
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), -1.0f, 0x101da60cu, 1);
    void* actor = detail::ptrOf(mActor);
    f32 scale = botw::abi::call<f32>(0x02d72cb4u, actor);
    botw::abi::call<void>(0x02d908b4u, actor, static_cast<f32>(*mEnergyJump_s) * scale);
    player = playerView(this);
    botw::GuestLocal<be<u32>> out;
    botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), out.ptr());
    player->mJumpFlags = static_cast<u32>(*out.ptr());
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

bool PlayerSwimJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049006cu, 0x10491108u, 0x101da5f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101da5e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101da5d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101da5c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101da5b8u>>(type);
}

void PlayerSwimJump::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mEnergyJump_s, "EnergyJump");
}

BOTW_EXPORT(0x02ce24b4, &PlayerSwimJump::enter_);
BOTW_EXPORT(0x02ce2884, &PlayerSwimJump::loadParams_);
BOTW_EXPORT(0x02ce2bdc, &PlayerSwimJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce2d1c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
