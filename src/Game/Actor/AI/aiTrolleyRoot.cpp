// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTrolleyRoot.h"

namespace uking::ai {

bool TrolleyRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0e4u, 0x1048e0e0u, 0x1016c2f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016c2e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016c2d0u>>(type);
}

void TrolleyRoot::leave_() {}

void TrolleyRoot::loadParams_() {
    getStaticParam(&mNearGoalDist_s, "NearGoalDist");
    getStaticParam(&mNearGoalLimitSpd_s, "NearGoalLimitSpd");
    getStaticParam(&mNearGoalReduceRate_s, "NearGoalReduceRate");
}

BOTW_EXPORT(0x029444a8, &TrolleyRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0294361c, &TrolleyRoot::leave_);
BOTW_EXPORT(0x02943620, &TrolleyRoot::loadParams_);

} // namespace uking::ai
