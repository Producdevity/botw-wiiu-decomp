#include "Game/Actor/AI/aiHaveNoWeaponSelector.h"

namespace uking::ai {

bool HaveNoWeaponSelector::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool HaveNoWeaponSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c55cu, 0x1048c560u, 0x1010d9b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bef4u, 0x1048bef8u, 0x1010d9a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010d994u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010d984u>>(type);
}

BOTW_EXPORT(0x026a6d68, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02604a14u>);
BOTW_EXPORT(0x026a6e64, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026a6ea0, &aiPostLeave);
BOTW_EXPORT(0x026a6eac, &HaveNoWeaponSelector::isChangeable);
BOTW_EXPORT(0x026a6ee8, &HaveNoWeaponSelector::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026a6d04, (&constructAiZero<HaveNoWeaponSelector, 0x026049a4u, 0x1010d9ccu, 0x0u>));

} // namespace uking::ai
