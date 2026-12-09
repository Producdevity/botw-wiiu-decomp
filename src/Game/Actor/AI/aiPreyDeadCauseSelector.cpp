#include "Game/Actor/AI/aiPreyDeadCauseSelector.h"

namespace uking::ai {

bool PreyDeadCauseSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d0a0u, 0x1048d0a4u, 0x10138494u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10138484u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10138474u>>(type);
}

BOTW_EXPORT(0x027ee268, (&constructAiZero<PreyDeadCauseSelector, kAiCtor, 0x101384bcu>));
BOTW_EXPORT(0x027ee2cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027ee4cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027ee508, &aiPostLeave);
BOTW_EXPORT(0x027ee514, &PreyDeadCauseSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
