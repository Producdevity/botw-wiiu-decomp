#include "Game/Actor/AI/aiSwitchElectric.h"

namespace uking::ai {

bool SwitchElectric::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd84u, 0x1048dd88u, 0x10162ef4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10162ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10162ed4u>>(type);
}

BOTW_EXPORT(0x029136e0, (&constructAiZero<SwitchElectric, kAiCtor, 0x10162f40u>));
BOTW_EXPORT(0x02913a84, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02913ac0, &aiPostLeave);
BOTW_EXPORT(0x02913acc, &SwitchElectric::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02913b88, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
