#include "Game/Actor/AI/aiEnemyEscape.h"

namespace uking::ai {

bool EnemyEscape::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyEscape::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc98u, 0x1048bc9cu, 0x100ea008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e9ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e9fe8u>>(type);
}

BOTW_EXPORT(0x025a3b28, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025a3b7c, &EnemyEscape::isChangeable);
BOTW_EXPORT(0x025a4c94, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025a4cd0, &aiPostLeave);
BOTW_EXPORT(0x025a4cdc, &EnemyEscape::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
