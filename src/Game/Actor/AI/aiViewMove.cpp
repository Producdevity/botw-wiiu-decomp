#include "Game/Actor/AI/aiViewMove.h"

namespace uking::ai {

bool ViewMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e15cu, 0x1048e158u, 0x1016e1a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016e190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016e180u>>(type);
}

bool ViewMove::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

void ViewMove::loadParams_() {
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getStaticParam(&mCheckOnce_s, "CheckOnce");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0295e7cc, &ViewMove::loadParams_);
BOTW_EXPORT(0x0295e350, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0295f354, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0295f390, &aiPostLeave);
BOTW_EXPORT(0x0295f39c, &ViewMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0295f500, &ViewMove::isFailed);

} // namespace uking::ai
