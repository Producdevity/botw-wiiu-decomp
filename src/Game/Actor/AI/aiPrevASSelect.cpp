#include "Game/Actor/AI/aiPrevASSelect.h"

namespace uking::ai {

bool PrevASSelect::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d070u, 0x1048d074u, 0x10137b90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10137b80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10137b70u>>(type);
}

bool PrevASSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool PrevASSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x027ebacc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027ebcf0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027ebd2c, &aiPostLeave);
BOTW_EXPORT(0x027ebd38, &PrevASSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ebdf4, &PrevASSelect::isFinished);
BOTW_EXPORT(0x027ebe30, &PrevASSelect::isFailed);

} // namespace uking::ai
