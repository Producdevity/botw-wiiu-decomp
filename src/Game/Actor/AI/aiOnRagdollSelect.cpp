#include "Game/Actor/AI/aiOnRagdollSelect.h"

namespace uking::ai {

bool OnRagdollSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf9cu, 0x1048cfa0u, 0x10135e10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10135e00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10135df0u>>(type);
}

bool OnRagdollSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool OnRagdollSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x027e440c, (&constructAiZero<OnRagdollSelect, kAiCtor, 0x10135e64u>));
BOTW_EXPORT(0x027e4470, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e4634, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e4670, &aiPostLeave);
BOTW_EXPORT(0x027e467c, &OnRagdollSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027e4738, &OnRagdollSelect::isFinished);
BOTW_EXPORT(0x027e479c, &OnRagdollSelect::isFailed);

} // namespace uking::ai
