#include "Game/Actor/AI/aiTargetTypeSelector.h"

namespace uking::ai {

bool TargetTypeSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dfb8u, 0x1048dfbcu, 0x1016993cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016992cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016991cu>>(type);
}

BOTW_EXPORT(0x02932754, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02932f90, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02932fcc, &aiPostLeave);
BOTW_EXPORT(0x02932fd8, &TargetTypeSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
