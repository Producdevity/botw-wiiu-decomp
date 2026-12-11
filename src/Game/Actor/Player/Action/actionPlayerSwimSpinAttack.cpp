// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSwimSpinAttack.h"

#include "Game/Actor/Player/Action/playerActorView.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerSwimSpinAttack::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    botw::abi::call<void>(0x02c64378u, this); // uking::action::PlayerAction::enter_
    auto* player = playerView(this);
    player->mFlagsA = static_cast<u32>(player->mFlagsA) | 0x400u;
    player->mFlagsA = static_cast<u32>(player->mFlagsA) | 0x800u;
    player->mFlagsC = static_cast<u32>(player->mFlagsC) | 0x80u;
    player->mFlagsC = static_cast<u32>(player->mFlagsC) | 0x80000000u;
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), -1.0f, 0x101dabb0u, 1);
    void* actor = detail::ptrOf(mActor);
    f32 scale = botw::abi::call<f32>(0x02d72cb4u, actor);
    botw::abi::call<void>(0x02d908b4u, actor, static_cast<f32>(*mEnergyDash_s) * scale);
    player = playerView(this);
    player->mStateFlagA = 0;
    player->mStateFlagB = 0;
}

bool PlayerSwimSpinAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490078u, 0x10491114u, 0x101dab9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dab8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dab7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dab6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dab5cu>>(type);
}

void PlayerSwimSpinAttack::loadParams_() { getStaticParam(&mEnergyDash_s, "EnergyDash"); }

bool PlayerSwimSpinAttack::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ce5070, &PlayerSwimSpinAttack::enter_);
BOTW_EXPORT(0x02ce5938, &PlayerSwimSpinAttack::isChangeable);
BOTW_EXPORT(0x02ce54a0, &PlayerSwimSpinAttack::loadParams_);
BOTW_EXPORT(0x02ce57a4, &PlayerSwimSpinAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce58e4, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ce5004,
            &constructActionWithPad<PlayerSwimSpinAttack, 0x101dabfcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
