#include "Game/Actor/AI/aiSpotBgmTrigger.h"

namespace uking::ai {

bool SpotBgmTrigger::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490250u, 0x104940e8u, 0x102d43b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102d43a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d4390u>>(type);
}

BOTW_EXPORT(0x0350fa80, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0350fde0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0350fe1c, &aiPostLeave);
BOTW_EXPORT(0x0350fe28, &SpotBgmTrigger::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
