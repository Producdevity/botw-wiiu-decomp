#include "Game/Actor/AI/aiExplodeCheck.h"

namespace uking::ai {

bool ExplodeCheck::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf54u, 0x1048bf58u, 0x100f6120u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f6110u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f6100u>>(type);
}

bool ExplodeCheck::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool ExplodeCheck::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0260a584, (&constructAiZero<ExplodeCheck, kAiCtor, 0x100f6158u>));
BOTW_EXPORT(0x0260a5e8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0260a83c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0260a878, &aiPostLeave);
BOTW_EXPORT(0x0260a884, &ExplodeCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0260a940, &ExplodeCheck::isFinished);
BOTW_EXPORT(0x0260a97c, &ExplodeCheck::isFailed);

} // namespace uking::ai
