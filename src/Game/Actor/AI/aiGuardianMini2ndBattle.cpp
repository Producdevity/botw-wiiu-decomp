// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMini2ndBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GuardianMini2ndBattle::loadParams_() {
    botw::abi::call<void>(0x026812d0u, this); // uking::ai::GuardianMiniBattle::loadParams_
    getStaticParam(&mAttackHitNum_s, "AttackHitNum");
    getStaticParam(&mCounterStopTime_s, "CounterStopTime");
}

void GuardianMini2ndBattle::leave_() { botw::abi::call<void>(0x02681214u, this); }

BOTW_EXPORT(0x0267c84c, &GuardianMini2ndBattle::loadParams_);

BOTW_EXPORT(0x0267c608, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0267e344u>);
BOTW_EXPORT(0x0267c848, &GuardianMini2ndBattle::leave_);
BOTW_EXPORT(0x0267ca94, &aiHandlePendingChildChange);

} // namespace uking::ai
