#include "Game/Actor/AI/aiTargetPlayerPos.h"

namespace uking::ai {

bool TargetPlayerPos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void TargetPlayerPos::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetPlayerPos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetPlayerPos::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetPlayerPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df2cu, 0x1048df30u, 0x10167f4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x10167f3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10167f2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10167f1cu>>(type);
}

void TargetPlayerPos::loadParams_() { botw::abi::call<void>(0x02919b40u, this); }

BOTW_EXPORT(0x02929bf0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x02929c44, &TargetPlayerPos::init_);
BOTW_EXPORT(0x02929c50, &TargetPlayerPos::leave_);
BOTW_EXPORT(0x02929d24, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02929d60, &aiPostLeave);
BOTW_EXPORT(0x02929d6c, &TargetPlayerPos::isFinished);
BOTW_EXPORT(0x02929da8, &TargetPlayerPos::isFailed);
BOTW_EXPORT(0x02929de4, &TargetPlayerPos::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02929c54, &TargetPlayerPos::loadParams_);

} // namespace uking::ai
