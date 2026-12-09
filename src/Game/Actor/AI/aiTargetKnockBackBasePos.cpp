#include "Game/Actor/AI/aiTargetKnockBackBasePos.h"

namespace uking::ai {

bool TargetKnockBackBasePos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void TargetKnockBackBasePos::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetKnockBackBasePos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetKnockBackBasePos::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetKnockBackBasePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048deccu, 0x1048ded0u, 0x10166c1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x10166c0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10166bfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10166becu>>(type);
}

void TargetKnockBackBasePos::loadParams_() { botw::abi::call<void>(0x02919b40u, this); }

BOTW_EXPORT(0x029241f0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x02924244, &TargetKnockBackBasePos::init_);
BOTW_EXPORT(0x02924324, &TargetKnockBackBasePos::leave_);
BOTW_EXPORT(0x029243b4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029243f0, &aiPostLeave);
BOTW_EXPORT(0x029243fc, &TargetKnockBackBasePos::isFinished);
BOTW_EXPORT(0x02924438, &TargetKnockBackBasePos::isFailed);
BOTW_EXPORT(0x02924474, &TargetKnockBackBasePos::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02924328, &TargetKnockBackBasePos::loadParams_);

} // namespace uking::ai
