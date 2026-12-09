#include "Game/Actor/AI/aiWeaponEquipedAI.h"

namespace uking::ai {

bool WeaponEquipedAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490254u, 0x10492964u, 0x1029da10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1029d998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029d988u>>(type);
}

BOTW_EXPORT(0x0327a460, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0327a49c, &aiPostLeave);
BOTW_EXPORT(0x0327a4a8, &WeaponEquipedAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
