#include "Game/Actor/AI/aiPlayerSetTarget.h"

namespace uking::ai {

bool PlayerSetTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d020u, 0x1048d024u, 0x10137158u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10137148u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10137138u>>(type);
}

bool PlayerSetTarget::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool PlayerSetTarget::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x027e93b8, (&constructAiZero<PlayerSetTarget, kAiCtor, 0x10137184u>));
BOTW_EXPORT(0x027e941c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e978c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e97c8, &aiPostLeave);
BOTW_EXPORT(0x027e97d4, &PlayerSetTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027e9890, &PlayerSetTarget::isFinished);
BOTW_EXPORT(0x027e98cc, &PlayerSetTarget::isFailed);

} // namespace uking::ai
