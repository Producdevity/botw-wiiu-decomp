#include "Game/Actor/AI/aiTargetLastAttackerPos.h"

namespace uking::ai {

bool TargetLastAttackerPos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void TargetLastAttackerPos::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetLastAttackerPos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetLastAttackerPos::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetLastAttackerPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dee4u, 0x1048dee8u, 0x1016710cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x101670fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101670ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101670dcu>>(type);
}

void TargetLastAttackerPos::loadParams_() { botw::abi::call<void>(0x02919b40u, this); }

BOTW_EXPORT(0x029258f4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x02925948, &TargetLastAttackerPos::init_);
BOTW_EXPORT(0x02925954, &TargetLastAttackerPos::leave_);
BOTW_EXPORT(0x02925dc4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02925e00, &aiPostLeave);
BOTW_EXPORT(0x02925e0c, &TargetLastAttackerPos::isFinished);
BOTW_EXPORT(0x02925e48, &TargetLastAttackerPos::isFailed);
BOTW_EXPORT(0x02925e84, &TargetLastAttackerPos::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02925958, &TargetLastAttackerPos::loadParams_);

} // namespace uking::ai
