#include "Game/Actor/AI/aiTargetHomeDir.h"

namespace uking::ai {

bool TargetHomeDir::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void TargetHomeDir::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetHomeDir::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetHomeDir::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetHomeDir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de94u, 0x1048de98u, 0x101661f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x101661e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101661d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101661c8u>>(type);
}

void TargetHomeDir::loadParams_() { botw::abi::call<void>(0x02919b40u, this); }

BOTW_EXPORT(0x02921518, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x0292156c, &TargetHomeDir::init_);
BOTW_EXPORT(0x02921578, &TargetHomeDir::leave_);
BOTW_EXPORT(0x029216e0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0292171c, &aiPostLeave);
BOTW_EXPORT(0x02921728, &TargetHomeDir::isFinished);
BOTW_EXPORT(0x02921764, &TargetHomeDir::isFailed);
BOTW_EXPORT(0x029217a0, &TargetHomeDir::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0292157c, &TargetHomeDir::loadParams_);

} // namespace uking::ai
