#include "Game/Actor/AI/aiPracticeGuardianMiniNormal.h"

namespace uking::ai {

bool PracticeGuardianMiniNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d050u, 0x1048d054u, 0x1013754cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013753cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013752cu>>(type);
}

BOTW_EXPORT(0x027ea050, (&constructAiZero<PracticeGuardianMiniNormal, kAiCtor, 0x101375d0u>));
BOTW_EXPORT(0x027ea0bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027ea2d8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027ea314, &aiPostLeave);
BOTW_EXPORT(0x027ea320, &PracticeGuardianMiniNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
