// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerFrontRoll.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerFrontRoll::loadParams_() {
    getStaticParam(&mEnergyDec_s, "EnergyDec");
    getStaticParam(&mSpeedDecByAngle_s, "SpeedDecByAngle");
}

bool PlayerFrontRoll::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff08u, 0x10490fa8u, 0x101ceee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ceed8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ceec8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ceeb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ceea8u>>(type);
}

BOTW_EXPORT(0x02c8f920, &PlayerFrontRoll::loadParams_);

BOTW_EXPORT(0x02c8fc68, &PlayerFrontRoll::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c8fda8, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c8e9d8, &constructActionWithPad<PlayerFrontRoll, 0x101cef54u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
