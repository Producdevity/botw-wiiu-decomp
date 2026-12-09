// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCWander.h"

namespace uking::ai {

bool NPCWander::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf04u, 0x1048cf00u, 0x10133358u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ceb4u, 0x1048ceb0u, 0x10133318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10133308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101332f8u>>(type);
}

void NPCWander::leave_() { botw::abi::tail_call<void>(0x027c4c70u, this); }

void NPCWander::loadParams_() {
    botw::abi::call<void>(0x027c4c94u, this); // base::loadParams_
    getStaticParam(&mRainWaitTime_s, "RainWaitTime");
    getStaticParam(&mGoalDistance_s, "GoalDistance");
    getStaticParam(&mRailUpdateDistRate_s, "RailUpdateDistRate");
    getStaticParam(&mRainDestination_s, "RainDestination");
    getStaticParam(&mNormalASKeyName_s, "NormalASKeyName");
    getStaticParam(&mRainASKeyName_s, "RainASKeyName");
    getStaticParam(&mRailUniqueName_s, "RailUniqueName");
    getDynamicParam(&mIsPathRest_d, "IsPathRest");
}

BOTW_EXPORT(0x027d6464, &NPCWander::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027d1844, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027c4bd0u>);
BOTW_EXPORT(0x027d5c3c, &NPCWander::leave_);
BOTW_EXPORT(0x027d5c40, &NPCWander::loadParams_);

} // namespace uking::ai
