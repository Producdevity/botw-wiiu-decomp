#include "Game/Actor/AI/aiHorsePrevRiddenStatusSelector.h"

namespace uking::ai {

bool HorsePrevRiddenStatusSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5ccu, 0x1048c5d0u, 0x10110288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10110278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10110268u>>(type);
}

BOTW_EXPORT(0x026bcfec, (&constructAiZero<HorsePrevRiddenStatusSelector, kAiCtor, 0x10110320u>));
BOTW_EXPORT(0x026bd050, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026bd3d8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026bd414, &aiPostLeave);
BOTW_EXPORT(0x026bd420, &HorsePrevRiddenStatusSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
