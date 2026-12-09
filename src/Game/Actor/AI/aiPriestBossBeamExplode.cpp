// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossBeamExplode.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossBeamExplode::loadParams_() {
    botw::abi::call<void>(0x0250cc00u, this); // base::loadParams_
    getStaticParam(&mMaxDistance_s, "MaxDistance");
    getStaticParam(&mMaxDistanceChangeableBorder_s, "MaxDistanceChangeableBorder");
    getStaticParam(&mMaxDistanceChangeableRevise_s, "MaxDistanceChangeableRevise");
}

bool PriestBossBeamExplode::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0250cbbcu, this, heap);
}

void PriestBossBeamExplode::leave_() { botw::abi::call<void>(0x0250cbfcu, this); }

BOTW_EXPORT(0x0280eab8, &PriestBossBeamExplode::loadParams_);

BOTW_EXPORT(0x0280e858, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0250cb68u>);
BOTW_EXPORT(0x0280e8ac, &PriestBossBeamExplode::init_);
BOTW_EXPORT(0x0280eab4, &PriestBossBeamExplode::leave_);
BOTW_EXPORT(0x0280ec80, &aiHandlePendingChildChange);

BOTW_EXPORT(0x0280e7cc, (&constructAiZero<PriestBossBeamExplode, 0x0250cafcu, 0x1013bf6cu, 0xcu>));

} // namespace uking::ai
