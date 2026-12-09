#include "Game/Actor/AI/aiPriestBossGiantDeadSelector.h"

namespace uking::ai {

bool PriestBossGiantDeadSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d360u, 0x1048d364u, 0x1013e338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013e328u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013e318u>>(type);
}

BOTW_EXPORT(0x0281cfd8, (&constructAiZero<PriestBossGiantDeadSelector, kAiCtor, 0x1013e38cu>));
BOTW_EXPORT(0x0281d044, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0281d2b4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0281d2f0, &aiPostLeave);
BOTW_EXPORT(0x0281d2fc, &PriestBossGiantDeadSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
