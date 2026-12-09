#include "Game/Actor/AI/aiPriestBossDamageTypeSelect.h"

namespace uking::ai {

bool PriestBossDamageTypeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d320u, 0x1048d324u, 0x1013cf70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013cf60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013cf50u>>(type);
}

BOTW_EXPORT(0x02814b3c, (&constructAiZero<PriestBossDamageTypeSelect, kAiCtor, 0x1013cf9cu>));
BOTW_EXPORT(0x02814ba0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02814e40, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02814e7c, &aiPostLeave);
BOTW_EXPORT(0x02814e88, &PriestBossDamageTypeSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
