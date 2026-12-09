#include "Game/Actor/AI/aiAmbushableWeaponShoot.h"

namespace uking::ai {

bool AmbushableWeaponShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b238u, 0x1048b234u, 0x100c8d64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c8d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c8d44u>>(type);
}

BOTW_EXPORT(0x024cb378, (&constructAiZero<AmbushableWeaponShoot, kAiCtor, 0x100c8de0u>));
BOTW_EXPORT(0x024cb3e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024cbd80, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024cbdbc, &aiPostLeave);
BOTW_EXPORT(0x024cbdc8, &AmbushableWeaponShoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
