#include "Game/Actor/AI/aiWeaponTrueFormSelect.h"

namespace uking::ai {

bool WeaponTrueFormSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e27cu, 0x1048e280u, 0x10171bb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10171ba0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10171b90u>>(type);
}

BOTW_EXPORT(0x0297370c, (&constructAiZero<WeaponTrueFormSelect, kAiCtor, 0x10171c34u>));
BOTW_EXPORT(0x02973770, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02973c60, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02973c9c, &aiPostLeave);
BOTW_EXPORT(0x02973ca8, &WeaponTrueFormSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
