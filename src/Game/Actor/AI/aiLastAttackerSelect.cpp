#include "Game/Actor/AI/aiLastAttackerSelect.h"

namespace uking::ai {

bool LastAttackerSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c88cu, 0x1048c890u, 0x1011be10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011be00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011bdf0u>>(type);
}

bool LastAttackerSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool LastAttackerSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02715d20, (&constructAiZero<LastAttackerSelect, kAiCtor, 0x1011bea0u>));
BOTW_EXPORT(0x02715d84, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02716510, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0271654c, &aiPostLeave);
BOTW_EXPORT(0x02716558, &LastAttackerSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02716614, &LastAttackerSelect::isFinished);
BOTW_EXPORT(0x02716650, &LastAttackerSelect::isFailed);

} // namespace uking::ai
