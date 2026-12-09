#include "Game/Actor/AI/aiTargetHomePos.h"

namespace uking::ai {

bool TargetHomePos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void TargetHomePos::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetHomePos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetHomePos::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetHomePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de9cu, 0x1048dea0u, 0x10166364u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x10166354u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10166344u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10166334u>>(type);
}

void TargetHomePos::loadParams_() { botw::abi::call<void>(0x02919b40u, this); }

BOTW_EXPORT(0x02921900, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x02921954, &TargetHomePos::init_);
BOTW_EXPORT(0x02921960, &TargetHomePos::leave_);
BOTW_EXPORT(0x029219e4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02921a20, &aiPostLeave);
BOTW_EXPORT(0x02921a2c, &TargetHomePos::isFinished);
BOTW_EXPORT(0x02921a68, &TargetHomePos::isFailed);
BOTW_EXPORT(0x02921aa4, &TargetHomePos::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02921964, &TargetHomePos::loadParams_);

} // namespace uking::ai
