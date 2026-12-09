#include "Game/Actor/AI/aiTargetExistSelect.h"

namespace uking::ai {

bool TargetExistSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de8cu, 0x1048de90u, 0x10165f00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10165ef0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10165ee0u>>(type);
}

bool TargetExistSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool TargetExistSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetExistSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02920c04, (&constructAiZero<TargetExistSelect, kAiCtor, 0x10165f2cu>));
BOTW_EXPORT(0x02920c68, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02920df4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02920e30, &aiPostLeave);
BOTW_EXPORT(0x02920e3c, &TargetExistSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02920ef8, &TargetExistSelect::isChangeable);
BOTW_EXPORT(0x02920f34, &TargetExistSelect::isFinished);
BOTW_EXPORT(0x02920f70, &TargetExistSelect::isFailed);

} // namespace uking::ai
