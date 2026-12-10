// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGuardJust.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerGuardJust::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff2cu, 0x10490fccu, 0x101cfd6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cfd5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cfd4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cfd3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cfd2cu>>(type);
}

void PlayerGuardJust::loadParams_() { getStaticParam(&mForceSlowTime_s, "ForceSlowTime"); }

BOTW_EXPORT(0x02c94138, &PlayerGuardJust::loadParams_);
BOTW_EXPORT(0x02c9443c, &PlayerGuardJust::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c9457c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c93d14, &constructActionWithPad<PlayerGuardJust, 0x101cfdb0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
