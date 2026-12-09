#include "Game/Actor/AI/aiDynTargetStoneShootEnemyBattle.h"

namespace uking::ai {

bool DynTargetStoneShootEnemyBattle::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02902308u, this, heap);
}

void DynTargetStoneShootEnemyBattle::leave_() { botw::abi::call<void>(0x029024f8u, this); }

bool DynTargetStoneShootEnemyBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x0258bd58, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029022acu>);
BOTW_EXPORT(0x0258bdac, &DynTargetStoneShootEnemyBattle::init_);
BOTW_EXPORT(0x0258bdb8, &DynTargetStoneShootEnemyBattle::leave_);
BOTW_EXPORT(0x0258c188, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0258c1c4, &aiPostLeave);
BOTW_EXPORT(0x0258c1d0, &DynTargetStoneShootEnemyBattle::isChangeable);

} // namespace uking::ai
