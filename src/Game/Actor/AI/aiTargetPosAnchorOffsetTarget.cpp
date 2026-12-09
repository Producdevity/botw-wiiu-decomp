#include "Game/Actor/AI/aiTargetPosAnchorOffsetTarget.h"

namespace uking::ai {

bool TargetPosAnchorOffsetTarget::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void TargetPosAnchorOffsetTarget::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetPosAnchorOffsetTarget::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetPosAnchorOffsetTarget::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetPosAnchorOffsetTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df3cu, 0x1048df40u, 0x1016823cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x1016822cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016821cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016820cu>>(type);
}

BOTW_EXPORT(0x0292a658, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x0292a6ac, &TargetPosAnchorOffsetTarget::init_);
BOTW_EXPORT(0x0292a6b8, &TargetPosAnchorOffsetTarget::leave_);
BOTW_EXPORT(0x0292a7dc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0292a818, &aiPostLeave);
BOTW_EXPORT(0x0292a824, &TargetPosAnchorOffsetTarget::isFinished);
BOTW_EXPORT(0x0292a860, &TargetPosAnchorOffsetTarget::isFailed);
BOTW_EXPORT(0x0292a89c, &TargetPosAnchorOffsetTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
