// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiForestGiantStoneShootBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ForestGiantStoneShootBattle::loadParams_() {
    botw::abi::call<void>(0x02902538u, this); // uking::ai::StoneShootEnemyBattle::loadParams_
    getStaticParam(&mShootItemRate1_s, "ShootItemRate1");
    getStaticParam(&mForceAttackArea_s, "ForceAttackArea");
    getStaticParam(&mShootItemName2_s, "ShootItemName2");
}

bool ForestGiantStoneShootBattle::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02902308u, this, heap);
}

void ForestGiantStoneShootBattle::leave_() { botw::abi::call<void>(0x029024f8u, this); }

BOTW_EXPORT(0x02627d80, &ForestGiantStoneShootBattle::loadParams_);

BOTW_EXPORT(0x02627a54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029022acu>);
BOTW_EXPORT(0x02627aa8, &ForestGiantStoneShootBattle::init_);
BOTW_EXPORT(0x02627d7c, &ForestGiantStoneShootBattle::leave_);
BOTW_EXPORT(0x026280f4, &aiHandlePendingChildChange);

} // namespace uking::ai
