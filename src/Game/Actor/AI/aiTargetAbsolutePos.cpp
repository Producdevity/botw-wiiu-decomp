#include "Game/Actor/AI/aiTargetAbsolutePos.h"

namespace uking::ai {

bool TargetAbsolutePos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void TargetAbsolutePos::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetAbsolutePos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetAbsolutePos::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetAbsolutePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de14u, 0x1048de18u, 0x101644f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x101644e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101644d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101644c8u>>(type);
}

BOTW_EXPORT(0x02917dec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x02917e40, &TargetAbsolutePos::init_);
BOTW_EXPORT(0x02917e4c, &TargetAbsolutePos::leave_);
BOTW_EXPORT(0x02917f38, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02917f74, &aiPostLeave);
BOTW_EXPORT(0x02917f80, &TargetAbsolutePos::isFinished);
BOTW_EXPORT(0x02917fbc, &TargetAbsolutePos::isFailed);
BOTW_EXPORT(0x02917ff8, &TargetAbsolutePos::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
