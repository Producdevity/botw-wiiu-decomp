#include "Game/Actor/AI/aiLynelRepeatAttack.h"

namespace uking::ai {

bool LynelRepeatAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb3cu, 0x1048cb40u, 0x10123a00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101239f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101239e0u>>(type);
}

bool LynelRepeatAttack::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool LynelRepeatAttack::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0274d0a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0274d490, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0274d4cc, &aiPostLeave);
BOTW_EXPORT(0x0274d4d8, &LynelRepeatAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0274d594, &LynelRepeatAttack::isFinished);

BOTW_EXPORT(0x0274d5d0, &LynelRepeatAttack::isFailed);

} // namespace uking::ai
