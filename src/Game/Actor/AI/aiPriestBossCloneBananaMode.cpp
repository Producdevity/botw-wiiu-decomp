#include "Game/Actor/AI/aiPriestBossCloneBananaMode.h"

namespace uking::ai {

bool PriestBossCloneBananaMode::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0280d1a8u, this, heap);
}

void PriestBossCloneBananaMode::leave_() { botw::abi::call<void>(0x0280dfd8u, this); }

void PriestBossCloneBananaMode::loadParams_() { botw::abi::call<void>(0x0280e084u, this); }

BOTW_EXPORT(0x02812510, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0280d134u>);
BOTW_EXPORT(0x02812564, &PriestBossCloneBananaMode::init_);
BOTW_EXPORT(0x02812c4c, &PriestBossCloneBananaMode::leave_);
BOTW_EXPORT(0x028130e4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02813120, &aiPostLeave);

BOTW_EXPORT(0x02812c50, &PriestBossCloneBananaMode::loadParams_);

} // namespace uking::ai
