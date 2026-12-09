#include "Game/Actor/AI/aiMasquaradeSubTargetSelect.h"

namespace uking::ai {

bool MasquaradeSubTargetSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc00u, 0x1048cc04u, 0x101263e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101263d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101263c0u>>(type);
}

bool MasquaradeSubTargetSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool MasquaradeSubTargetSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0275df54, (&constructAiZero<MasquaradeSubTargetSelect, kAiCtor, 0x10126468u>));
BOTW_EXPORT(0x0275dfc0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0275e8d0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0275e90c, &aiPostLeave);
BOTW_EXPORT(0x0275e918, &MasquaradeSubTargetSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0275e9d4, &MasquaradeSubTargetSelect::isFinished);
BOTW_EXPORT(0x0275ea10, &MasquaradeSubTargetSelect::isFailed);

} // namespace uking::ai
