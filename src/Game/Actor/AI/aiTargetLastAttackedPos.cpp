#include "Game/Actor/AI/aiTargetLastAttackedPos.h"

namespace uking::ai {

bool TargetLastAttackedPos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void TargetLastAttackedPos::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetLastAttackedPos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetLastAttackedPos::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetLastAttackedPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ded8u, 0x1048ded4u, 0x10166d88u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x10166d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10166d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10166d58u>>(type);
}

void TargetLastAttackedPos::loadParams_() { botw::abi::call<void>(0x02919b40u, this); }

BOTW_EXPORT(0x029245f0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x02924644, &TargetLastAttackedPos::init_);
BOTW_EXPORT(0x02924650, &TargetLastAttackedPos::leave_);
BOTW_EXPORT(0x02924b64, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02924ba0, &aiPostLeave);
BOTW_EXPORT(0x02924bac, &TargetLastAttackedPos::isFinished);
BOTW_EXPORT(0x02924be8, &TargetLastAttackedPos::isFailed);
BOTW_EXPORT(0x02924c24, &TargetLastAttackedPos::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02924654, &TargetLastAttackedPos::loadParams_);

} // namespace uking::ai
