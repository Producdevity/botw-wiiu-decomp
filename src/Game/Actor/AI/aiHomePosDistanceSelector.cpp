#include "Game/Actor/AI/aiHomePosDistanceSelector.h"

namespace uking::ai {

bool HomePosDistanceSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5a0u, 0x1048c59cu, 0x1010ede0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010edd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010edc0u>>(type);
}

bool HomePosDistanceSelector::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool HomePosDistanceSelector::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool HomePosDistanceSelector::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x026af5f0, (&constructAiZero<HomePosDistanceSelector, kAiCtor, 0x1010ee38u>));
BOTW_EXPORT(0x026af65c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026af874, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026af8b0, &aiPostLeave);
BOTW_EXPORT(0x026af8bc, &HomePosDistanceSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026af978, &HomePosDistanceSelector::isChangeable);
BOTW_EXPORT(0x026af9b4, &HomePosDistanceSelector::isFinished);
BOTW_EXPORT(0x026af9f0, &HomePosDistanceSelector::isFailed);

} // namespace uking::ai
