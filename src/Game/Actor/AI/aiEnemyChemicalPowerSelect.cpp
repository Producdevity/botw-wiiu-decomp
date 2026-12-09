#include "Game/Actor/AI/aiEnemyChemicalPowerSelect.h"

namespace uking::ai {

bool EnemyChemicalPowerSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc58u, 0x1048bc5cu, 0x100e8f1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e8f0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e8efcu>>(type);
}

bool EnemyChemicalPowerSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool EnemyChemicalPowerSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0259cdcc, (&constructAiZero<EnemyChemicalPowerSelect, kAiCtor, 0x100e8f5cu>));
BOTW_EXPORT(0x0259ce30, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0259cf7c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0259cfb8, &aiPostLeave);
BOTW_EXPORT(0x0259cfc4, &EnemyChemicalPowerSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0259d080, &EnemyChemicalPowerSelect::isFinished);
BOTW_EXPORT(0x0259d0e4, &EnemyChemicalPowerSelect::isFailed);

} // namespace uking::ai
