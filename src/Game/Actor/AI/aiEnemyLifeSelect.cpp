#include "Game/Actor/AI/aiEnemyLifeSelect.h"

namespace uking::ai {

bool EnemyLifeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd28u, 0x1048bd2cu, 0x100ec318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ec308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ec2f8u>>(type);
}

bool EnemyLifeSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool EnemyLifeSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x025b76b0, (&constructAiZero<EnemyLifeSelect, kAiCtor, 0x100ec364u>));
BOTW_EXPORT(0x025b771c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025b7878, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025b78b4, &aiPostLeave);
BOTW_EXPORT(0x025b78c0, &EnemyLifeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025b797c, &EnemyLifeSelect::isFinished);
BOTW_EXPORT(0x025b79b8, &EnemyLifeSelect::isFailed);

} // namespace uking::ai
