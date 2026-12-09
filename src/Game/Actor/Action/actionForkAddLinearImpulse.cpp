// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAddLinearImpulse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkAddLinearImpulse::loadParams_() {
    getStaticParam(&mPower_s, "Power");
    getStaticParam(&mDirection_s, "Direction");
}

bool ForkAddLinearImpulse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887b4u, 0x104887b8u, 0x1004ab58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004ab48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004ab38u>>(type);
}

BOTW_EXPORT(0x021e2828, &constructAction<ForkAddLinearImpulse, 0x1004ab84u>);
BOTW_EXPORT(0x021e2898, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e2984, &ForkAddLinearImpulse::loadParams_);
BOTW_EXPORT(0x021e2ad8, &ForkAddLinearImpulse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
