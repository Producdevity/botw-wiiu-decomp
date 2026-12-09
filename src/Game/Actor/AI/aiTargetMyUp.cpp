#include "Game/Actor/AI/aiTargetMyUp.h"

namespace uking::ai {

bool TargetMyUp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df04u, 0x1048df08u, 0x101676f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101676e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101676d4u>>(type);
}

BOTW_EXPORT(0x029270a4, (&constructAiZero<TargetMyUp, kAiCtor, 0x10167744u>));
BOTW_EXPORT(0x02927110, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029275d0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0292760c, &aiPostLeave);
BOTW_EXPORT(0x02927618, &TargetMyUp::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
