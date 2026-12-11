#include "Game/Actor/AI/aiEnemyReturnSelect.h"

namespace uking::ai {

bool EnemyReturnSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be04u, 0x1048be08u, 0x100f0b98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f0b88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f0b78u>>(type);
}

bool EnemyReturnSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool EnemyReturnSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

void EnemyReturnSelect::loadParams_() {
    getStaticParam(&mNotReturnDist_s, "NotReturnDist");
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

BOTW_EXPORT(0x025e2a00, &EnemyReturnSelect::loadParams_);
BOTW_EXPORT(0x025e27a8, (&constructAiZero<EnemyReturnSelect, kAiCtor, 0x100f0bf0u>));
BOTW_EXPORT(0x025e2818, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025e2eec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025e2f28, &aiPostLeave);
BOTW_EXPORT(0x025e2f34, &EnemyReturnSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025e2ff0, &EnemyReturnSelect::isFinished);
BOTW_EXPORT(0x025e302c, &EnemyReturnSelect::isFailed);

} // namespace uking::ai
