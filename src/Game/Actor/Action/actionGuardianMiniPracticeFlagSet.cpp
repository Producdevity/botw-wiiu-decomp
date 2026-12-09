// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniPracticeFlagSet.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void GuardianMiniPracticeFlagSet::loadParams_() {
    getAITreeVariable(&mGuardianMiniPracticeState_a, "GuardianMiniPracticeState");
}

bool GuardianMiniPracticeFlagSet::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489330u, 0x10489334u, 0x10069714u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10069704u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100696f4u>>(type);
}

BOTW_EXPORT(0x02274310, &constructAction<GuardianMiniPracticeFlagSet, 0x10069748u>);
BOTW_EXPORT(0x0227437c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02274510, &GuardianMiniPracticeFlagSet::loadParams_);
BOTW_EXPORT(0x02274630, &GuardianMiniPracticeFlagSet::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
