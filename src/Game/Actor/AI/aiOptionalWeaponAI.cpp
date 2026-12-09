#include "Game/Actor/AI/aiOptionalWeaponAI.h"

namespace uking::ai {

bool OptionalWeaponAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901dcu, 0x10492958u, 0x1029cd6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1029cd5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029cd4cu>>(type);
}

BOTW_EXPORT(0x03272dd0, (&constructAiZero<OptionalWeaponAI, kAiCtor, 0x1029d014u>));
BOTW_EXPORT(0x03274054, &aiHandlePendingChildChange);
BOTW_EXPORT(0x03274090, &aiPostLeave);
BOTW_EXPORT(0x0327409c, &OptionalWeaponAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03274158, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
