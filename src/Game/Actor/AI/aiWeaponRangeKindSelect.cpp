#include "Game/Actor/AI/aiWeaponRangeKindSelect.h"

namespace uking::ai {

bool WeaponRangeKindSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e25cu, 0x1048e260u, 0x101714ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101714bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101714acu>>(type);
}

bool WeaponRangeKindSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool WeaponRangeKindSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool WeaponRangeKindSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02971d14, (&constructAiZero<WeaponRangeKindSelect, kAiCtor, 0x10171560u>));
BOTW_EXPORT(0x029720c4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02972100, &aiPostLeave);
BOTW_EXPORT(0x0297210c, &WeaponRangeKindSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029721c8, &WeaponRangeKindSelect::isChangeable);
BOTW_EXPORT(0x02972204, &WeaponRangeKindSelect::isFinished);
BOTW_EXPORT(0x02972240, &WeaponRangeKindSelect::isFailed);
BOTW_EXPORT(0x0297227c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
