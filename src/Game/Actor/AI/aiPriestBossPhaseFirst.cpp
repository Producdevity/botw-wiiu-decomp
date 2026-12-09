#include "Game/Actor/AI/aiPriestBossPhaseFirst.h"

namespace uking::ai {

bool PriestBossPhaseFirst::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02834c04u, this, heap);
}

void PriestBossPhaseFirst::loadParams_() { botw::abi::call<void>(0x028354c8u, this); }

BOTW_EXPORT(0x028376cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02834298u>);
BOTW_EXPORT(0x02837ae4, &PriestBossPhaseFirst::init_);
BOTW_EXPORT(0x02837f78, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02837fb4, &aiPostLeave);

BOTW_EXPORT(0x02837ee8, &PriestBossPhaseFirst::loadParams_);

} // namespace uking::ai
