#include "Game/Actor/AI/aiEnemyMimicrySelect.h"

namespace uking::ai {

bool EnemyMimicrySelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd50u, 0x1048bd4cu, 0x100ecb00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ecaf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ecae0u>>(type);
}

bool EnemyMimicrySelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x025bb550, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025bc0f4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025bc130, &aiPostLeave);
BOTW_EXPORT(0x025bc13c, &EnemyMimicrySelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025bc1f8, &EnemyMimicrySelect::isChangeable);

} // namespace uking::ai
