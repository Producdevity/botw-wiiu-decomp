// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMini2ndBattle.h"

namespace uking::ai {

void GuardianMini2ndBattle::loadParams_() {
    botw::abi::call<void>(0x026812d0u, this); // uking::ai::GuardianMiniBattle::loadParams_
    getStaticParam(&mAttackHitNum_s, "AttackHitNum");
    getStaticParam(&mCounterStopTime_s, "CounterStopTime");
}

BOTW_EXPORT(0x0267c84c, &GuardianMini2ndBattle::loadParams_);

} // namespace uking::ai
