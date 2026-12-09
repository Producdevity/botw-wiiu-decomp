#include "Game/Actor/AI/aiTargetBeatCheck.h"

namespace uking::ai {

bool TargetBeatCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de54u, 0x1048de58u, 0x1016522cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016521cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016520cu>>(type);
}

BOTW_EXPORT(0x0291c55c, (&constructAiZero<TargetBeatCheck, kAiCtor, 0x10165298u>));
BOTW_EXPORT(0x0291c5c0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0291cf44, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0291cf80, &aiPostLeave);
BOTW_EXPORT(0x0291cf8c, &TargetBeatCheck::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
