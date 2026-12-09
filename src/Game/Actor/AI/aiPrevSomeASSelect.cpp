#include "Game/Actor/AI/aiPrevSomeASSelect.h"

namespace uking::ai {

bool PrevSomeASSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d080u, 0x1048d084u, 0x10137e70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10137e60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10137e50u>>(type);
}

bool PrevSomeASSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool PrevSomeASSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x027ec9bc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027ec9f8, &aiPostLeave);
BOTW_EXPORT(0x027eca04, &PrevSomeASSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ecac0, &PrevSomeASSelect::isFinished);
BOTW_EXPORT(0x027ecafc, &PrevSomeASSelect::isFailed);

} // namespace uking::ai
