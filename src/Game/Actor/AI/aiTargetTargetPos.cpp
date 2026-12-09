#include "Game/Actor/AI/aiTargetTargetPos.h"

namespace uking::ai {

bool TargetTargetPos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void TargetTargetPos::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetTargetPos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetTargetPos::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetTargetPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dfb0u, 0x1048dfb4u, 0x101697d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x101697c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101697b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101697a8u>>(type);
}

BOTW_EXPORT(0x02932330, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x02932384, &TargetTargetPos::init_);
BOTW_EXPORT(0x02932390, &TargetTargetPos::leave_);
BOTW_EXPORT(0x02932524, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02932560, &aiPostLeave);
BOTW_EXPORT(0x0293256c, &TargetTargetPos::isFinished);
BOTW_EXPORT(0x029325a8, &TargetTargetPos::isFailed);
BOTW_EXPORT(0x029325e4, &TargetTargetPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
