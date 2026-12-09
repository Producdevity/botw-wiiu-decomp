#include "Game/Actor/AI/aiStunBossReaction.h"

namespace uking::ai {

bool StunBossReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dcecu, 0x1048dcf0u, 0x10160424u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10160414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10160404u>>(type);
}

BOTW_EXPORT(0x0290470c, (&constructAiZero<StunBossReaction, kAiCtor, 0x10160498u>));
BOTW_EXPORT(0x02904770, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02904dc8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02904e04, &aiPostLeave);
BOTW_EXPORT(0x02904e10, &StunBossReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
