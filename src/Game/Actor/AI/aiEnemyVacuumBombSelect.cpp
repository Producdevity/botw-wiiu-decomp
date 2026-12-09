#include "Game/Actor/AI/aiEnemyVacuumBombSelect.h"

namespace uking::ai {

bool EnemyVacuumBombSelect::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025fd2dcu, this, heap);
}

void EnemyVacuumBombSelect::leave_() { botw::abi::call<void>(0x025fd484u, this); }

bool EnemyVacuumBombSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool EnemyVacuumBombSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool EnemyVacuumBombSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048beacu, 0x1048beb0u, 0x100f3c54u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bea4u, 0x1048bea8u, 0x100f3c44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f3c34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f3c24u>>(type);
}

void EnemyVacuumBombSelect::loadParams_() { botw::abi::call<void>(0x025fd488u, this); }

BOTW_EXPORT(0x025fcbb8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025fd268u>);
BOTW_EXPORT(0x025fcc0c, &EnemyVacuumBombSelect::init_);
BOTW_EXPORT(0x025fcc18, &EnemyVacuumBombSelect::leave_);
BOTW_EXPORT(0x025fccb0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025fccec, &aiPostLeave);
BOTW_EXPORT(0x025fccf8, &EnemyVacuumBombSelect::isFinished);
BOTW_EXPORT(0x025fcd34, &EnemyVacuumBombSelect::isFailed);
BOTW_EXPORT(0x025fcd70, &EnemyVacuumBombSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x025fcc1c, &EnemyVacuumBombSelect::loadParams_);

} // namespace uking::ai
