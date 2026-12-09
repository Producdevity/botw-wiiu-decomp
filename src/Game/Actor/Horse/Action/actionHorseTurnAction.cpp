// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseTurnAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HorseTurnAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdf8u, 0x10492d0cu, 0x102a945cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a944cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a943cu>>(type);
}

bool HorseTurnAction::init_(sead::Heap* heap) { return true; }

void HorseTurnAction::loadParams_() {
    getStaticParam(&mGoalDegToleranceAtEnter_s, "GoalDegToleranceAtEnter");
    getStaticParam(&mGoalDegTolerance_s, "GoalDegTolerance");
    getDynamicParam(&mTargetDirection_d, "TargetDirection");
}

BOTW_EXPORT(0x032d349c, &HorseTurnAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d2750, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032d27a4, &HorseTurnAction::init_);
BOTW_EXPORT(0x032d3044, &HorseTurnAction::loadParams_);

BOTW_EXPORT(0x032d26c4, &constructAction<HorseTurnAction, 0x102a94c8u>);

} // namespace uking::action
