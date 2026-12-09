#include "Game/Actor/AI/aiWeaponSelector.h"

namespace uking::ai {

bool WeaponSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e264u, 0x1048e268u, 0x10171690u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10171680u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10171670u>>(type);
}

bool WeaponSelector::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool WeaponSelector::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool WeaponSelector::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x029722d0, (&constructAiZero<WeaponSelector, kAiCtor, 0x10171748u>));
BOTW_EXPORT(0x029727c0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029727fc, &aiPostLeave);
BOTW_EXPORT(0x02972808, &WeaponSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029728c4, &WeaponSelector::isChangeable);
BOTW_EXPORT(0x02972900, &WeaponSelector::isFinished);
BOTW_EXPORT(0x0297293c, &WeaponSelector::isFailed);
BOTW_EXPORT(0x02972978, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
