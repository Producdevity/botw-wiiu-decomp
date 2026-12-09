#include "Game/Actor/AI/aiWeaponPrepareSelect.h"

namespace uking::ai {

bool WeaponPrepareSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e254u, 0x1048e258u, 0x10171368u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10171358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10171348u>>(type);
}

bool WeaponPrepareSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool WeaponPrepareSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool WeaponPrepareSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02971950, (&constructAiZero<WeaponPrepareSelect, kAiCtor, 0x1017139cu>));
BOTW_EXPORT(0x029719bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02971b5c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02971b98, &aiPostLeave);
BOTW_EXPORT(0x02971ba4, &WeaponPrepareSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02971c60, &WeaponPrepareSelect::isChangeable);
BOTW_EXPORT(0x02971c9c, &WeaponPrepareSelect::isFinished);
BOTW_EXPORT(0x02971cd8, &WeaponPrepareSelect::isFailed);

} // namespace uking::ai
