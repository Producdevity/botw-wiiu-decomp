#include "Game/Actor/AI/aiStalGiantSleepNormal.h"

namespace uking::ai {

bool StalGiantSleepNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc64u, 0x1048dc68u, 0x1015e3bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015e3acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015e39cu>>(type);
}

BOTW_EXPORT(0x028faee4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028faf20, &aiPostLeave);
BOTW_EXPORT(0x028faf30, &StalGiantSleepNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
