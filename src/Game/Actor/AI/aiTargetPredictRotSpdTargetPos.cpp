#include "Game/Actor/AI/aiTargetPredictRotSpdTargetPos.h"

namespace uking::ai {

bool TargetPredictRotSpdTargetPos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void TargetPredictRotSpdTargetPos::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetPredictRotSpdTargetPos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetPredictRotSpdTargetPos::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetPredictRotSpdTargetPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df88u, 0x1048df84u, 0x101690e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x101690d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101690c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101690b4u>>(type);
}

BOTW_EXPORT(0x02930064, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x029300b8, &TargetPredictRotSpdTargetPos::init_);
BOTW_EXPORT(0x029300c4, &TargetPredictRotSpdTargetPos::leave_);
BOTW_EXPORT(0x029304f4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02930530, &aiPostLeave);
BOTW_EXPORT(0x0293053c, &TargetPredictRotSpdTargetPos::isFinished);
BOTW_EXPORT(0x02930578, &TargetPredictRotSpdTargetPos::isFailed);
BOTW_EXPORT(0x029305b4, &TargetPredictRotSpdTargetPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
