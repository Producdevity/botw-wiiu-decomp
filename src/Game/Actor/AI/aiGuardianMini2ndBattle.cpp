// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMini2ndBattle.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GuardianMini2ndBattle::loadParams_() {
    botw::abi::call<void>(0x026812d0u, this); // uking::ai::GuardianMiniBattle::loadParams_
    getStaticParam(&mAttackHitNum_s, "AttackHitNum");
    getStaticParam(&mCounterStopTime_s, "CounterStopTime");
}

bool GuardianMini2ndBattle::handleMessage_(const ksys::Message& message) {
    auto* msg_type = virtualCall<const be<u32>*>(&message, 0x0u, 3u);
    if (static_cast<u32>(*msg_type) == 0x08000043u)
        mHitCount = static_cast<s32>(mHitCount) + 1;
    return botw::abi::call<bool>(0x0268154cu, this, &message);
}

void GuardianMini2ndBattle::leave_() { botw::abi::call<void>(0x02681214u, this); }

BOTW_EXPORT(0x0267c84c, &GuardianMini2ndBattle::loadParams_);

BOTW_EXPORT(0x0267c608, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0267e344u>);
BOTW_EXPORT(0x0267c848, &GuardianMini2ndBattle::leave_);
BOTW_EXPORT(0x0267c8c8, &GuardianMini2ndBattle::handleMessage_);
BOTW_EXPORT(0x0267ca94, &aiHandlePendingChildChange);

} // namespace uking::ai
