// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossPhaseThird.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossPhaseThird::loadParams_() {
    botw::abi::call<void>(0x028354c8u, this); // uking::ai::PriestBossPhase::loadParams_
    getStaticParam(&mBreakIronBallCount_s, "BreakIronBallCount");
}

bool PriestBossPhaseThird::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02834c04u, this, heap);
}

void PriestBossPhaseThird::leave_() { botw::abi::call<void>(0x02835490u, this); }

BOTW_EXPORT(0x0283b754, &PriestBossPhaseThird::loadParams_);

BOTW_EXPORT(0x0283b260, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02834298u>);
BOTW_EXPORT(0x0283b610, &PriestBossPhaseThird::init_);
BOTW_EXPORT(0x0283b750, &PriestBossPhaseThird::leave_);
BOTW_EXPORT(0x0283b834, &aiHandlePendingChildChange);

} // namespace uking::ai
