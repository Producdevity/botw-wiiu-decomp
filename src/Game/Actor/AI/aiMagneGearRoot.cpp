#include "Game/Actor/AI/aiMagneGearRoot.h"

namespace uking::ai {

bool MagneGearRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bed4u, 0x1048bed8u, 0x10124fb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10124fa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10124f90u>>(type);
}

BOTW_EXPORT(0x02757af8, (&constructAiZero<MagneGearRoot, kAiCtor, 0x10125008u>));
BOTW_EXPORT(0x02757b64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02757ed8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02757f14, &aiPostLeave);
BOTW_EXPORT(0x02757f20, &MagneGearRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
