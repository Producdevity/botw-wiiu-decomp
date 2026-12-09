// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossPhaseFinish.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossPhaseFinish::loadParams_() {
    botw::abi::call<void>(0x028354c8u, this); // uking::ai::PriestBossPhase::loadParams_
    getStaticParam(&mStartDemoDelayFrames_s, "StartDemoDelayFrames");
    getMapUnitParam(&mPriestBossStartPhase_m, "PriestBossStartPhase");
}

bool PriestBossPhaseFinish::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02834c04u, this, heap);
}

void PriestBossPhaseFinish::leave_() { botw::abi::call<void>(0x02835490u, this); }

BOTW_EXPORT(0x02836a0c, &PriestBossPhaseFinish::loadParams_);

BOTW_EXPORT(0x02836618, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02834298u>);
BOTW_EXPORT(0x0283666c, &PriestBossPhaseFinish::init_);
BOTW_EXPORT(0x02836a08, &PriestBossPhaseFinish::leave_);
BOTW_EXPORT(0x02837480, &aiHandlePendingChildChange);

} // namespace uking::ai
