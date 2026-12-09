#include "Game/Actor/AI/aiEnemySittingTogether.h"

namespace uking::ai {

bool EnemySittingTogether::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be4cu, 0x1048be50u, 0x100f2620u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f2610u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f2600u>>(type);
}

BOTW_EXPORT(0x025f452c, (&constructAiZero<EnemySittingTogether, kAiCtor, 0x100f268cu>));
BOTW_EXPORT(0x025f4f64, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025f4fa0, &aiPostLeave);
BOTW_EXPORT(0x025f4fac, &EnemySittingTogether::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025f5068, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
