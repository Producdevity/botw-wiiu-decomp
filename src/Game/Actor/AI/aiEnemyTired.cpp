#include "Game/Actor/AI/aiEnemyTired.h"

namespace uking::ai {

bool EnemyTired::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be8cu, 0x1048be90u, 0x100f37fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f37ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f37dcu>>(type);
}

BOTW_EXPORT(0x025faed0, (&constructAiZero<EnemyTired, kAiCtor, 0x100f3840u>));
BOTW_EXPORT(0x025fb2c0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025fb2fc, &aiPostLeave);
BOTW_EXPORT(0x025fb308, &EnemyTired::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025fb3c4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
