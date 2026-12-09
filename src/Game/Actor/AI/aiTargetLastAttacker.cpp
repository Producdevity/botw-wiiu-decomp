#include "Game/Actor/AI/aiTargetLastAttacker.h"

namespace uking::ai {

bool TargetLastAttacker::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dedcu, 0x1048dee0u, 0x10166f3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10166f2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10166f1cu>>(type);
}

BOTW_EXPORT(0x02924d20, (&constructAiZero<TargetLastAttacker, kAiCtor, 0x10166fccu>));
BOTW_EXPORT(0x02924d8c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0292578c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029257c8, &aiPostLeave);
BOTW_EXPORT(0x029257d4, &TargetLastAttacker::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
