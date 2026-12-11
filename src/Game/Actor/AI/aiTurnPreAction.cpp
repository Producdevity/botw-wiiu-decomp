#include "Game/Actor/AI/aiTurnPreAction.h"

namespace uking::ai {

bool TurnPreAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0f0u, 0x1048e0f4u, 0x1016c710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016c700u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016c6f0u>>(type);
}

void TurnPreAction::loadParams_() {
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x029454f0, &TurnPreAction::loadParams_);
BOTW_EXPORT(0x02944f58, (&constructAiZero<TurnPreAction, kAiCtor, 0x1016c790u>));
BOTW_EXPORT(0x02944fc8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02945bb0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02945bec, &aiPostLeave);
BOTW_EXPORT(0x02945bf8, &TurnPreAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
