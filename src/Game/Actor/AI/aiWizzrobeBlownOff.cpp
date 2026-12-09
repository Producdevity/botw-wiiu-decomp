#include "Game/Actor/AI/aiWizzrobeBlownOff.h"

namespace uking::ai {

bool WizzrobeBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e2e0u, 0x1048e2e4u, 0x10173738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10173728u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10173718u>>(type);
}

BOTW_EXPORT(0x0297e5e8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0297f680, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0297f6bc, &aiPostLeave);
BOTW_EXPORT(0x0297f6c8, &WizzrobeBlownOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
