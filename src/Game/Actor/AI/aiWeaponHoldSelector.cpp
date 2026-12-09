#include "Game/Actor/AI/aiWeaponHoldSelector.h"

namespace uking::ai {

bool WeaponHoldSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e244u, 0x1048e248u, 0x1017105cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1017104cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1017103cu>>(type);
}

BOTW_EXPORT(0x029707dc, (&constructAiZero<WeaponHoldSelector, kAiCtor, 0x101710a0u>));
BOTW_EXPORT(0x02970848, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02970c40, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02970c7c, &aiPostLeave);
BOTW_EXPORT(0x02970c88, &WeaponHoldSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
