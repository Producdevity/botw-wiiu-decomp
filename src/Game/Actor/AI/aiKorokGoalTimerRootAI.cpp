// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokGoalTimerRootAI.h"

namespace uking::ai {

bool KorokGoalTimerRootAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c7f8u, 0x1048c7f4u, 0x10118254u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10118244u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10118234u>>(type);
}

bool KorokGoalTimerRootAI::init_(sead::Heap* heap) { return true; }

void KorokGoalTimerRootAI::leave_() {}

void KorokGoalTimerRootAI::loadParams_() { getMapUnitParam(&mGoalCountLimit_m, "GoalCountLimit"); }

BOTW_EXPORT(0x026ed020, &KorokGoalTimerRootAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026eab24, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026eab78, &KorokGoalTimerRootAI::init_);
BOTW_EXPORT(0x026ec574, &KorokGoalTimerRootAI::leave_);
BOTW_EXPORT(0x026ec578, &KorokGoalTimerRootAI::loadParams_);

} // namespace uking::ai
