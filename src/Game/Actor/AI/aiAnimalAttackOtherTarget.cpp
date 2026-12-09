#include "Game/Actor/AI/aiAnimalAttackOtherTarget.h"

namespace uking::ai {

bool AnimalAttackOtherTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b27cu, 0x1048b280u, 0x100c9434u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c9424u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c9414u>>(type);
}

BOTW_EXPORT(0x024cdea8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024ce360, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024ce39c, &aiPostLeave);
BOTW_EXPORT(0x024ce3a8, &AnimalAttackOtherTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
