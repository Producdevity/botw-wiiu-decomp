#include "Game/Actor/AI/aiSwitchTimeLimited.h"

namespace uking::ai {

bool SwitchTimeLimited::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ddbcu, 0x1048ddc0u, 0x10163a58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10163a48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10163a38u>>(type);
}

BOTW_EXPORT(0x029159f0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02915cd0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02915d0c, &aiPostLeave);
BOTW_EXPORT(0x02915d18, &SwitchTimeLimited::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
