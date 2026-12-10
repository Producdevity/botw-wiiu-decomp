// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSwimWait.h"

#include "Game/Actor/Player/Action/playerActorView.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSwimWait::isFinished() const {
    auto* player = reinterpret_cast<const PlayerActorView*>(detail::ptrOf(mActor));
    return static_cast<f32>(player->mSwimDepth) > 0.05000000074505806f;
}

void PlayerSwimWait::loadParams_() {
    getStaticParam(&mEnergyWait_s, "EnergyWait");
    getStaticParam(&mDecSpeedRate_s, "DecSpeedRate");
}

bool PlayerSwimWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049007cu, 0x10491118u, 0x101dad48u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dad38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dad28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dad18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dad08u>>(type);
}

bool PlayerSwimWait::isChangeable() const { return true; }

void PlayerSwimWait::leave_() {}

BOTW_EXPORT(0x02ce59b0, &PlayerSwimWait::isFinished);
BOTW_EXPORT(0x02ce6798, &PlayerSwimWait::loadParams_);

BOTW_EXPORT(0x02ce6ac4, &PlayerSwimWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce6c04, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02ce6c58, &PlayerSwimWait::isChangeable);
BOTW_EXPORT(0x02ce6c60, &PlayerSwimWait::leave_);

BOTW_EXPORT(0x02ce5940, &constructActionWithPad<PlayerSwimWait, 0x101dadc0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
