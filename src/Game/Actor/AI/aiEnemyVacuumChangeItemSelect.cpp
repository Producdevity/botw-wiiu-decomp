#include "Game/Actor/AI/aiEnemyVacuumChangeItemSelect.h"

namespace uking::ai {

bool EnemyVacuumChangeItemSelect::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025fcc0cu, this, heap);
}

void EnemyVacuumChangeItemSelect::leave_() { botw::abi::call<void>(0x025fcc18u, this); }

bool EnemyVacuumChangeItemSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool EnemyVacuumChangeItemSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

void EnemyVacuumChangeItemSelect::loadParams_() { botw::abi::call<void>(0x025fcc1cu, this); }

BOTW_EXPORT(0x025fced0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025fcbb8u>);
BOTW_EXPORT(0x025fcf24, &EnemyVacuumChangeItemSelect::init_);
BOTW_EXPORT(0x025fcf30, &EnemyVacuumChangeItemSelect::leave_);
BOTW_EXPORT(0x025fcfec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025fd028, &aiPostLeave);
BOTW_EXPORT(0x025fd034, &EnemyVacuumChangeItemSelect::isFinished);
BOTW_EXPORT(0x025fd070, &EnemyVacuumChangeItemSelect::isFailed);

BOTW_EXPORT(0x025fcf34, &EnemyVacuumChangeItemSelect::loadParams_);

} // namespace uking::ai
