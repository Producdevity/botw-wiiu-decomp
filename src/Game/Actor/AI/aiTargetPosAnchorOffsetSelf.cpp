#include "Game/Actor/AI/aiTargetPosAnchorOffsetSelf.h"

namespace uking::ai {

bool TargetPosAnchorOffsetSelf::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void TargetPosAnchorOffsetSelf::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetPosAnchorOffsetSelf::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetPosAnchorOffsetSelf::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetPosAnchorOffsetSelf::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df38u, 0x1048df34u, 0x101680b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x101680a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10168094u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10168084u>>(type);
}

BOTW_EXPORT(0x02929f80, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x02929fd4, &TargetPosAnchorOffsetSelf::init_);
BOTW_EXPORT(0x02929fe0, &TargetPosAnchorOffsetSelf::leave_);
BOTW_EXPORT(0x0292a3fc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0292a438, &aiPostLeave);
BOTW_EXPORT(0x0292a444, &TargetPosAnchorOffsetSelf::isFinished);
BOTW_EXPORT(0x0292a480, &TargetPosAnchorOffsetSelf::isFailed);
BOTW_EXPORT(0x0292a4bc, &TargetPosAnchorOffsetSelf::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
