#include "Game/Actor/AI/aiPriestBossGiantReaction.h"

namespace uking::ai {

bool PriestBossGiantReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d378u, 0x1048d37cu, 0x1013ec40u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x1013ec30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013ec20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013ec10u>>(type);
}

BOTW_EXPORT(0x02820c80, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02821078, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028210b4, &aiPostLeave);
BOTW_EXPORT(0x028210c8, &PriestBossGiantReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
