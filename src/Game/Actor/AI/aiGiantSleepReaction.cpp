#include "Game/Actor/AI/aiGiantSleepReaction.h"

namespace uking::ai {

bool GiantSleepReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c228u, 0x1048c22cu, 0x1010178cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010177cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010176cu>>(type);
}

BOTW_EXPORT(0x026582ec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02658664, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026586a0, &aiPostLeave);
BOTW_EXPORT(0x026586ac, &GiantSleepReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
