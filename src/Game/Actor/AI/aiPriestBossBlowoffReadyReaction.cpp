#include "Game/Actor/AI/aiPriestBossBlowoffReadyReaction.h"

namespace uking::ai {

bool PriestBossBlowoffReadyReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d2e8u, 0x1048d2ecu, 0x1013c29cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013c28cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013c27cu>>(type);
}

BOTW_EXPORT(0x0280f944, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0280f980, &aiPostLeave);
BOTW_EXPORT(0x0280f994, &PriestBossBlowoffReadyReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
