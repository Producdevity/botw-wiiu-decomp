#include "Game/Actor/AI/aiWeaponThrowerSelector.h"

namespace uking::ai {

bool WeaponThrowerSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e274u, 0x1048e278u, 0x101719f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101719e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101719d8u>>(type);
}

bool WeaponThrowerSelector::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool WeaponThrowerSelector::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool WeaponThrowerSelector::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0297314c, (&constructAiZero<WeaponThrowerSelector, kAiCtor, 0x10171a80u>));
BOTW_EXPORT(0x029731b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02973554, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02973590, &aiPostLeave);
BOTW_EXPORT(0x0297359c, &WeaponThrowerSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02973658, &WeaponThrowerSelector::isChangeable);
BOTW_EXPORT(0x02973694, &WeaponThrowerSelector::isFinished);
BOTW_EXPORT(0x029736d0, &WeaponThrowerSelector::isFailed);

} // namespace uking::ai
