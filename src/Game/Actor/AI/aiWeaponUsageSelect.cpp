#include "Game/Actor/AI/aiWeaponUsageSelect.h"

namespace uking::ai {

bool WeaponUsageSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e284u, 0x1048e288u, 0x10171d64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10171d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10171d44u>>(type);
}

bool WeaponUsageSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool WeaponUsageSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool WeaponUsageSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02973d64, (&constructAiZero<WeaponUsageSelect, kAiCtor, 0x10171dc8u>));
BOTW_EXPORT(0x02973f68, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02973fa4, &aiPostLeave);
BOTW_EXPORT(0x02973fb0, &WeaponUsageSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0297406c, &WeaponUsageSelect::isChangeable);
BOTW_EXPORT(0x029740a8, &WeaponUsageSelect::isFinished);
BOTW_EXPORT(0x029740e4, &WeaponUsageSelect::isFailed);
BOTW_EXPORT(0x02974120, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
