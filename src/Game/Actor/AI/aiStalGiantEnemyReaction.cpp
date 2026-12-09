#include "Game/Actor/AI/aiStalGiantEnemyReaction.h"

namespace uking::ai {

bool StalGiantEnemyReaction::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02622058u, this, heap);
}

void StalGiantEnemyReaction::leave_() { botw::abi::call<void>(0x02622068u, this); }

void StalGiantEnemyReaction::loadParams_() { botw::abi::call<void>(0x0262206cu, this); }

BOTW_EXPORT(0x028f69c0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02622004u>);
BOTW_EXPORT(0x028f6a14, &StalGiantEnemyReaction::init_);
BOTW_EXPORT(0x028f6acc, &StalGiantEnemyReaction::leave_);
BOTW_EXPORT(0x028f6eb4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028f6ef0, &aiPostLeave);

BOTW_EXPORT(0x028f6ad0, &StalGiantEnemyReaction::loadParams_);

} // namespace uking::ai
