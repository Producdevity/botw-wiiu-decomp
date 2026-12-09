#include "Game/Actor/AI/aiNPCHorseRideWait.h"

namespace uking::ai {

bool NPCHorseRideWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce64u, 0x1048ce60u, 0x1012f28cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012f27cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012f26cu>>(type);
}

BOTW_EXPORT(0x027a5e70, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027a5eac, &aiPostLeave);
BOTW_EXPORT(0x027a5eb8, &NPCHorseRideWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
