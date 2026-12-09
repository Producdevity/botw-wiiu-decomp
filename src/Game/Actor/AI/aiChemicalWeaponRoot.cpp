#include "Game/Actor/AI/aiChemicalWeaponRoot.h"

namespace uking::ai {

bool ChemicalWeaponRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b7c0u, 0x1048b7c4u, 0x100d9c40u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b520u, 0x1048b524u, 0x100d9c30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d9c20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d9c10u>>(type);
}

BOTW_EXPORT(0x0253ddd4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0327a840u>);
BOTW_EXPORT(0x0253ed7c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0253edb8, &aiPostLeave);
BOTW_EXPORT(0x0253ede0, &ChemicalWeaponRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
