#include "Game/Actor/AI/aiPriestBossActorPhaseSecondStart.h"

namespace uking::ai {

bool PriestBossActorPhaseSecondStart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d2a8u, 0x1048d2acu, 0x1013b570u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013b560u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013b550u>>(type);
}

BOTW_EXPORT(0x0280bb7c, (&constructAiZero<PriestBossActorPhaseSecondStart, kAiCtor, 0x1013b5f0u>));
BOTW_EXPORT(0x0280bbec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0280c25c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0280c298, &aiPostLeave);
BOTW_EXPORT(0x0280c2a4, &PriestBossActorPhaseSecondStart::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
