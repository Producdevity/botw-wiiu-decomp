#include "Game/Actor/AI/aiWeaponSubTypeSelect.h"

namespace uking::ai {

bool WeaponSubTypeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e26cu, 0x1048e270u, 0x10171878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10171868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10171858u>>(type);
}

bool WeaponSubTypeSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool WeaponSubTypeSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x029729cc, (&constructAiZero<WeaponSubTypeSelect, kAiCtor, 0x101718c8u>));
BOTW_EXPORT(0x02972a38, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02972fd0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0297300c, &aiPostLeave);
BOTW_EXPORT(0x02973018, &WeaponSubTypeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029730d4, &WeaponSubTypeSelect::isFinished);
BOTW_EXPORT(0x02973110, &WeaponSubTypeSelect::isFailed);

} // namespace uking::ai
