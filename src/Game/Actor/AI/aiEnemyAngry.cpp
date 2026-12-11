#include "Game/Actor/AI/aiEnemyAngry.h"

namespace uking::ai {

bool EnemyAngry::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc08u, 0x1048bc0cu, 0x100e76f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e76e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e76d8u>>(type);
}

void EnemyAngry::loadParams_() {
    getStaticParam(&mTurnAng_s, "TurnAng");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0258ee0c, &EnemyAngry::loadParams_);
BOTW_EXPORT(0x0258e9c8, (&constructAiZero<EnemyAngry, kAiCtor, 0x100e7768u>));
BOTW_EXPORT(0x0258f4d0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0258f50c, &aiPostLeave);
BOTW_EXPORT(0x0258f518, &EnemyAngry::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0258f5d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
