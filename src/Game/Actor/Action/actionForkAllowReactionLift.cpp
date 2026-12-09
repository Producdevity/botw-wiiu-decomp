// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAllowReactionLift.h"

namespace uking::action {

void ForkAllowReactionLift::loadParams_() {
    getAITreeVariable(&mIsAllowReactionLift_a, "IsAllowReactionLift");
}

bool ForkAllowReactionLift::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887dcu, 0x104887e0u, 0x1004afdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004afccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004afbcu>>(type);
}

BOTW_EXPORT(0x021e3760, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e38d4, &ForkAllowReactionLift::loadParams_);
BOTW_EXPORT(0x021e39f4, &ForkAllowReactionLift::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
